#include "rs3d_decls.h"

/* message.c: the game's objects and the messages between them. An object is a handler function with memory
   of its own, and does everything in answer to messages (MSG_NEW, MSG_UPDATE, MSG_DRAW, ...). A node is a
   link in a list, and its number serves as an id: an object's id is a node of its own, and a group is a node
   without an object that starts a list of members in the order of their priority, so message_Send reaches
   one object or a whole group in the same way. Objects and nodes come from fixed pools; when no object is
   free, one of the lowest priority is deleted. An object that is deleted while its handler runs goes only
   when the handler has returned. A module that wants to know whether another object still exists keeps a
   watch group, which is empty once the object is gone. The end of the source has invisible objects that
   follow a parent. */

/* No node: the end of a list, and the id every function here returns for "none". */
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MAX_GROUPS_MEMBER
#define MAX_GROUPS_MEMBER 16
#endif

#ifndef MAX_NODES
#define MAX_NODES 2048
#endif
#ifndef MAX_OBJECTS
#define MAX_OBJECTS 192
#endif

/* The two fixed nodes, the ends of the list of all objects; neither has an object. */
#ifndef NODE_ALL_HEAD
#define NODE_ALL_HEAD 0
#endif
#ifndef NODE_ALL_TAIL
#define NODE_ALL_TAIL 1
#endif
#ifndef NODE_FIRST_FREE
#define NODE_FIRST_FREE 2
#endif

/* message_obj.flags: where the object's user memory comes from, and its deletion */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1 /* a slot of OBJ_UMEM_SMALL_SIZE bytes */
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2 /* a slot of OBJ_UMEM_LARGE_SIZE bytes; what an object without a flag gets too */
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4 /* no slot: data is left to the handler */
#endif
#ifndef OBJ_DELETE_PENDING
#define OBJ_DELETE_PENDING 0x8 /* to be deleted when its handler has returned */
#endif

#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef OBJ_UMEM_LARGE_SIZE
#define OBJ_UMEM_LARGE_SIZE 256
#endif
#ifndef OMEM_SMALL_SLOTS
#define OMEM_SMALL_SLOTS 64
#endif
#ifndef OMEM_LARGE_SLOTS
#define OMEM_LARGE_SLOTS 32
#endif

/* the messages this file sends or handles */
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: what the creator passed */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2 /* data: NULL */
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_NEW_CLONE
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for an object of message_CreateClone */
#endif

/* message_attach_vars.kind: what an attached object follows */
#ifndef ATTACH_RIGID
#define ATTACH_RIGID 0 /* the parent, at the placement relative to it that it was created with */
#endif
#ifndef ATTACH_NODE
#define ATTACH_NODE 1 /* a point group of the parent's model */
#endif
#ifndef ATTACH_POINT
#define ATTACH_POINT 2 /* a point in the parent's frame */
#endif
/* message_attach_vars.flags */
#ifndef ATTACH_HAS_OFFSET
#define ATTACH_HAS_OFFSET 0x1 /* ATTACH_NODE: offset is set and added */
#endif

/* the entry of group_ids that attached objects join */
#ifndef GROUP_ATTACHED
#define GROUP_ATTACHED 31
#endif

/* Allocates the node pool, links nodes 0 and 1 as the empty list of all objects and chains the
   others into the free list. */
void __cdecl message_InitNodes(void)
{
    int node;

    nodes_pool = gsys_malloc(MAX_NODES * sizeof(message_node), 0);
    if (nodes_pool == NULL) {
        _assert("nodes_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 100);
    }
    for (node = 0; node < MAX_NODES; node++) {
        nodes_pool[node].obj = NULL;
        nodes_pool[node].prev = (ushort)(node - 1);
        nodes_pool[node].next = (ushort)(node + 1);
    }
    nodes_pool[NODE_ALL_HEAD].prev = NODE_NIL;
    nodes_pool[NODE_ALL_HEAD].next = NODE_ALL_TAIL;
    nodes_pool[NODE_ALL_TAIL].prev = NODE_ALL_HEAD;
    nodes_pool[NODE_ALL_TAIL].next = NODE_NIL;
    /* note: the tail is written twice, and the second time its prev loses the head; the first
       object that joins the list sets it again */
    nodes_pool[NODE_ALL_TAIL].next = NODE_NIL;
    nodes_pool[NODE_ALL_TAIL].prev = NODE_NIL;
    nodes_pool[NODE_FIRST_FREE].prev = NODE_NIL;
    nodes_pool[MAX_NODES - 1].next = NODE_NIL;
    message_free_node = NODE_FIRST_FREE;
}

/* Frees the node pool. */
void __cdecl message_ExitNodes(void)
{
    gsys_free(nodes_pool);
    nodes_pool = NULL;
}

/* Takes a node from the free list and returns it, alone in its list and without an object, or
   NODE_NIL when none is free. With an obj, the node is entered in its groups_member, so that it is
   freed with the object; the node's own obj stays NULL for the caller to set. */
ushort __cdecl message_AllocNode(message_obj *obj)
{
    ushort node;

    node = message_free_node;
    if (node == NODE_NIL) {
        return NODE_NIL;
    }
    message_free_node = nodes_pool[node].next;
    if (message_free_node != NODE_NIL) {
        nodes_pool[message_free_node].prev = NODE_NIL;
    }
    nodes_pool[node].prev = NODE_NIL;
    nodes_pool[node].next = NODE_NIL;
    nodes_pool[node].obj = NULL;
    if (obj != NULL) {
        if (obj->num_groups_member >= MAX_GROUPS_MEMBER) {
            _assert("obj->num_groups_member < MAX_GROUPS_MEMBER",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 153);
        }
        obj->groups_member[obj->num_groups_member] = node;
        obj->num_groups_member++;
    }
    return node;
}

/* Adds obj to the list that starts at group_id, which must not be NODE_NIL: behind the members of
   a higher priority, before those of its own or a lower one. Returns the new node, which
   message_LeaveGroup takes, or NODE_NIL when obj has MAX_GROUPS_MEMBER nodes already (its id and
   its place in the list of all objects are two of them) or no node is free. A NULL obj adds a node
   without an object, at priority 0. */
ushort __cdecl message_JoinGroup(ushort group_id, message_obj *obj)
{
    ushort node;
    ushort prev;
    ushort cur;
    char priority;

    if (obj != NULL && obj->num_groups_member >= MAX_GROUPS_MEMBER) {
        return NODE_NIL;
    }
    priority = obj != NULL ? obj->priority : 0;
    if (group_id == NODE_NIL) {
        _assert("group_id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 173);
    }
    node = message_free_node;
    if (node == NODE_NIL) {
        return NODE_NIL;
    }
    message_free_node = nodes_pool[node].next;
    if (message_free_node != NODE_NIL) {
        nodes_pool[message_free_node].prev = NODE_NIL;
    }

    prev = group_id;
    for (cur = prev; cur != NODE_NIL; cur = nodes_pool[cur].next) {
        if (nodes_pool[cur].obj != NULL) {
            if (nodes_pool[cur].obj->priority <= priority) {
                break;
            }
            prev = cur;
        }
    }

    nodes_pool[node].next = nodes_pool[prev].next;
    if (nodes_pool[node].next != NODE_NIL) {
        nodes_pool[nodes_pool[node].next].prev = node;
    }
    nodes_pool[node].prev = prev;
    nodes_pool[prev].next = node;
    nodes_pool[node].obj = obj;
    if (obj != NULL) {
        obj->groups_member[obj->num_groups_member] = node;
        obj->num_groups_member++;
    }
    return node;
}

/* Takes obj out of the list its node (a result of message_JoinGroup) is in, and frees the node.
   Nothing happens when the node is not one of obj's. */
void __cdecl message_LeaveGroup(ushort node, message_obj *obj)
{
    int i;

    for (i = obj->num_groups_member - 1; i >= 0; i--) {
        if (obj->groups_member[i] == node) {
            obj->num_groups_member--;
            for (; i < obj->num_groups_member; i++) {
                obj->groups_member[i] = obj->groups_member[i + 1];
            }
            if (nodes_pool[node].next != NODE_NIL) {
                nodes_pool[nodes_pool[node].next].prev = nodes_pool[node].prev;
            }
            if (nodes_pool[node].prev != NODE_NIL) {
                nodes_pool[nodes_pool[node].prev].next = nodes_pool[node].next;
            }
            nodes_pool[node].next = message_free_node;
            if (message_free_node != NODE_NIL) {
                nodes_pool[message_free_node].prev = node;
            }
            nodes_pool[node].prev = NODE_NIL;
            message_free_node = node;
            return;
        }
    }
}

/* Calls the handler of each object in the list from node on with msg and param: node is a group,
   or an object's id for that object alone. A handler that returns 0 ends the round. Objects that
   wait for their deletion are passed over, and one is deleted here once no handler call on it is
   left. The handlers may change the list: when the node just handled has another predecessor
   afterwards, the round goes on with the node that followed it only if that one has taken its
   place, and else ends. Always returns 1. */
int __cdecl message_Send(ushort node, ushort msg, void *param)
{
    ushort next;
    ushort prev;
    message_obj *obj;

    for (; node != NODE_NIL; node = next) {
        if (nodes_pool[node].obj != NULL) {
            obj = nodes_pool[node].obj;
            obj->lock++;
            if ((obj->flags & OBJ_DELETE_PENDING) == 0) {
                prev = nodes_pool[node].prev;
                next = nodes_pool[node].next;
                if (obj->handler(obj, msg, param) != 0) {
                    if (nodes_pool[node].prev == prev) {
                        next = nodes_pool[node].next;
                    } else if (next != NODE_NIL && nodes_pool[next].prev != prev) {
                        next = NODE_NIL;
                    }
                } else {
                    next = NODE_NIL;
                }
            } else {
                next = nodes_pool[node].next;
            }
            obj->lock--;
            if (obj->lock == 0 && (obj->flags & OBJ_DELETE_PENDING) != 0) {
                message_DeleteObject(node);
            }
        } else {
            next = nodes_pool[node].next;
        }
    }
    return 1;
}

/* Allocates the object pool and the stack of its free objects, all of them free, and starts
   without user memory blocks. */
void __cdecl message_InitObjects(void)
{
    int i;

    obj_pool = gsys_malloc(MAX_OBJECTS * sizeof(message_obj), 0);
    if (obj_pool == NULL) {
        _assert("obj_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 354);
    }
    free_obj = gsys_malloc(MAX_OBJECTS * sizeof(message_obj *), 0);
    if (free_obj == NULL) {
        _assert("free_obj != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 356);
    }
    for (i = 0; i < MAX_OBJECTS; i++) {
        free_obj[i] = &obj_pool[i];
    }
    next_free_obj = MAX_OBJECTS - 1;
    message_omem_large = NULL;
    message_omem_small = NULL;
}

/* Deletes every object, then frees the user memory blocks and the object pool. It needs the node
   pool, so it comes before message_ExitNodes. */
void __cdecl message_ExitObjects(void)
{
    message_omem *omem;

    /* note: never ends if an object is left that message_EvictObject cannot delete */
    while (next_free_obj < MAX_OBJECTS - 1) {
        message_EvictObject();
    }
    while ((omem = message_omem_small) != NULL) {
        message_omem_small = omem->next;
        gsys_free(omem);
    }
    while ((omem = message_omem_large) != NULL) {
        message_omem_large = omem->next;
        gsys_free(omem);
    }
    gsys_free(free_obj);
    gsys_free(obj_pool);
    free_obj = NULL;
    obj_pool = NULL;
}

/* Deletes one object to make room: of those whose handler is not running, the one of the lowest
   priority, and of several the oldest. Nothing happens when there is none. */
void __cdecl message_EvictObject(void)
{
    ushort node;

    for (node = nodes_pool[NODE_ALL_TAIL].prev; node != NODE_NIL; node = nodes_pool[node].prev) {
        if (nodes_pool[node].obj != NULL && nodes_pool[node].obj->lock == 0) {
            message_DeleteObject(node);
            return;
        }
    }
}

/* Creates an object and sends it MSG_NEW with param. flags says where its user memory (obj->data)
   comes from, OBJ_UMEM_SMALL, OBJ_UMEM_LARGE or OBJ_UMEM_OWN, and is kept whole in obj->flags, where
   other modules have bits of their own; priority is its place in every list it joins, the higher
   the earlier, and a low one is evicted first when the pool is empty. Returns the object's id, also
   when its handler deleted it on MSG_NEW. */
ushort __cdecl message_CreateObject(message_handler_fn handler, void *param, ushort flags, char priority)
{
    message_obj *obj;

    if (next_free_obj < 0) {
        message_EvictObject();
        if (next_free_obj < 0) {
            _assert("next_free_obj >= 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 622);
        }
    }
    obj = free_obj[next_free_obj];
    next_free_obj--;
    obj->data = NULL;
    obj->common = NULL;
    obj->inst = NULL;
    obj->handler = handler;
    obj->ai = NULL;
    obj->flags = flags;
    obj->num_groups_member = 0;
    obj->lock = 0;
    obj->priority = priority;
    obj->id = message_AllocNode(obj);
    if (obj->id == NODE_NIL) {
        _assert("obj->id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 639);
    }
    nodes_pool[obj->id].obj = obj;
    message_JoinGroup(NODE_ALL_HEAD, obj);
    message_AllocUmem(obj);
    message_Send(obj->id, MSG_NEW, param);
    return obj->id;
}

/* Gives the object its user memory: a slot of the first block of its size, from a new block when
   there is none, and nothing with OBJ_UMEM_OWN. The memory is not cleared. A list holds only
   blocks with a free slot, those with few before those with many as far as moves by one place
   keep them so; a block that is full leaves it. */
void __cdecl message_AllocUmem(message_obj *obj)
{
    message_omem **list;
    message_omem *omem;
    byte *data;
    int slot;

    if ((obj->flags & OBJ_UMEM_OWN) != 0) {
        return;
    }
    list = (obj->flags & OBJ_UMEM_SMALL) != 0 ? &message_omem_small : &message_omem_large;
    omem = *list;
    if (omem == NULL) {
        omem = gsys_malloc(sizeof(message_omem), 0);
        if (omem == NULL) {
            _assert("omem != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 423);
        }
        omem->prev = NULL;
        omem->next = NULL;
        for (slot = 0; slot < OMEM_SMALL_SLOTS; slot++) {
            omem->free_slots[slot] = (sbyte)slot;
        }
        omem->top = (obj->flags & OBJ_UMEM_SMALL) != 0 ? OMEM_SMALL_SLOTS - 1 : OMEM_LARGE_SLOTS - 1;
        *list = omem;
    }

    obj->umem_slot = omem->free_slots[omem->top];
    if ((obj->flags & OBJ_UMEM_SMALL) != 0) {
        data = &omem->data[omem->free_slots[omem->top] * OBJ_UMEM_SMALL_SIZE];
        omem->top--;
    } else {
        data = &omem->data[omem->free_slots[omem->top] * OBJ_UMEM_LARGE_SIZE];
        omem->top--;
    }
    obj->data = data;

    if (omem->top < 0) {
        if (omem->prev != NULL) {
            omem->prev->next = omem->next;
        } else {
            *list = omem->next;
        }
        if (omem->next != NULL) {
            omem->next->prev = omem->prev;
        }
        omem->prev = NULL;
        omem->next = NULL;
    } else if (omem->prev != NULL && omem->prev->top > omem->top) {
        /* one place forward */
        if (omem->next != NULL) {
            omem->next->prev = omem->prev;
        }
        omem->prev->next = omem->next;
        omem->next = omem->prev;
        if (omem->prev->prev != NULL) {
            omem->prev->prev->next = omem;
        } else {
            *list = omem;
        }
        omem->prev = omem->prev->prev;
        omem->next->prev = omem;
    }
}

/* Creates an object as message_CreateObject does, but sends it MSG_NEW_CLONE in the place of
   MSG_NEW. */
ushort __cdecl message_CreateClone(message_handler_fn handler, void *param, ushort flags, char priority)
{
    message_obj *obj;

    if (next_free_obj < 0) {
        message_EvictObject();
        if (next_free_obj < 0) {
            _assert("next_free_obj >= 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 670);
        }
    }
    obj = free_obj[next_free_obj];
    next_free_obj--;
    obj->data = NULL;
    obj->common = NULL;
    obj->inst = NULL;
    obj->handler = handler;
    obj->ai = NULL;
    obj->flags = flags;
    obj->num_groups_member = 0;
    obj->lock = 0;
    obj->priority = priority;
    obj->id = message_AllocNode(obj);
    if (obj->id == NODE_NIL) {
        _assert("obj->id != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\message.c", 687);
    }
    nodes_pool[obj->id].obj = obj;
    message_JoinGroup(NODE_ALL_HEAD, obj);
    message_AllocUmem(obj);
    message_Send(obj->id, MSG_NEW_CLONE, param);
    return obj->id;
}

/* Deletes the object of node id, its own or one of a group: sends it MSG_DELETE, with obj->common
   NULL by then, frees its user memory and all its nodes, and returns it to the pool. While its
   handler is running it is only marked, and message_Send deletes it afterwards. Nothing happens
   when the node has no object.
   note: the freed nodes keep their obj, so a second call with the same id, before the node is in
   use again, goes through the deletion of the freed object once more; data is NULL by then if it
   was a slot. */
void __cdecl message_DeleteObject(ushort id)
{
    message_obj *obj;
    int i;

    obj = nodes_pool[id].obj;
    if (obj == NULL) {
        return;
    }
    if (obj->lock > 0) {
        obj->flags |= OBJ_DELETE_PENDING;
        return;
    }
    obj->common = NULL;
    obj->lock++;
    if (obj->handler != NULL) {
        obj->handler(obj, MSG_DELETE, NULL);
    }
    obj->lock--;
    message_FreeUmem(obj);
    for (i = obj->num_groups_member - 1; i >= 0; i--) {
        if (nodes_pool[obj->groups_member[i]].next != NODE_NIL) {
            nodes_pool[nodes_pool[obj->groups_member[i]].next].prev = nodes_pool[obj->groups_member[i]].prev;
        }
        if (nodes_pool[obj->groups_member[i]].prev != NODE_NIL) {
            nodes_pool[nodes_pool[obj->groups_member[i]].prev].next = nodes_pool[obj->groups_member[i]].next;
        }
        nodes_pool[obj->groups_member[i]].next = message_free_node;
        if (message_free_node != NODE_NIL) {
            nodes_pool[message_free_node].prev = obj->groups_member[i];
        }
        nodes_pool[obj->groups_member[i]].prev = NODE_NIL;
        message_free_node = obj->groups_member[i];
    }
    next_free_obj++;
    free_obj[next_free_obj] = obj;
}

/* Gives the object's user memory back: with OBJ_UMEM_OWN frees obj->data unless it is NULL, else
   returns the slot to its block. A block that was full goes to the head of its list again, and one
   with more free slots than the next changes places with it. */
void __cdecl message_FreeUmem(message_obj *obj)
{
    message_omem **list;
    message_omem *omem;

    if ((obj->flags & OBJ_UMEM_OWN) != 0) {
        if (obj->data != NULL) {
            gsys_free(obj->data);
        }
        return;
    }
    list = (obj->flags & OBJ_UMEM_SMALL) != 0 ? &message_omem_small : &message_omem_large;
    /* the block that the slot lies in */
    if ((obj->flags & OBJ_UMEM_SMALL) != 0) {
        omem = (message_omem *)((byte *)obj->data
                                - (offsetof(message_omem, data) + obj->umem_slot * OBJ_UMEM_SMALL_SIZE));
    } else {
        omem = (message_omem *)((byte *)obj->data
                                - (offsetof(message_omem, data) + obj->umem_slot * OBJ_UMEM_LARGE_SIZE));
    }
    omem->top++;
    omem->free_slots[omem->top] = obj->umem_slot;

    if (omem->next == NULL && omem->prev == NULL && omem->top == 0) {
        omem->next = *list;
        if (omem->next != NULL) {
            omem->next->prev = omem;
        }
        *list = omem;
    } else if (omem->next != NULL && omem->next->top < omem->top) {
        /* one place back */
        if (omem->prev != NULL) {
            omem->prev->next = omem->next;
        } else {
            *list = omem->next;
        }
        omem->next->prev = omem->prev;
        if (omem->next->next != NULL) {
            omem->next->next->prev = omem;
        }
        omem->prev = omem->next;
        omem->next = omem->prev->next;
        omem->prev->next = omem;
    }
    obj->data = NULL;
    obj->flags &= 0xffff & ~(OBJ_UMEM_SMALL | OBJ_UMEM_LARGE);
}

/* Returns the object of a node, its id or a node in a group, and NULL for a group's own node. id
   must not be NODE_NIL.
   note: the id of a deleted object still gives its old record until the node is in use again. */
message_obj *__cdecl message_GetObject(ushort id)
{
    return nodes_pool[id].obj;
}

/* Returns the placement of node id's object, or NULL when the node has no object or the object no
   placement. id must not be NODE_NIL. */
obj_common *__cdecl message_GetCommon(ushort id)
{
    return nodes_pool[id].obj != NULL ? nodes_pool[id].obj->common : NULL;
}

/* Returns the id of the first object in a group, or NODE_NIL when the group is empty or NODE_NIL.
   Fills iter, which may be NULL, for message_GetNextObject; it is left alone when there is no
   object. */
ushort __cdecl message_GetFirstObject(ushort group, message_iter *iter)
{
    for (; group != NODE_NIL; group = nodes_pool[group].next) {
        if (nodes_pool[group].obj != NULL) {
            if (iter != NULL) {
                iter->node = group;
                iter->next = nodes_pool[group].next;
                if (iter->next != NODE_NIL) {
                    iter->next2 = nodes_pool[iter->next].next;
                } else {
                    iter->next2 = NODE_NIL;
                }
            }
            return nodes_pool[group].obj->id;
        }
    }
    return NODE_NIL;
}

/* Returns the id of the next object of the walk that message_GetFirstObject began, and advances
   iter; NODE_NIL at the end. The current object may have left the group since: the walk then goes on
   if the two nodes that followed it are still linked to each other, and else ends early. */
ushort __cdecl message_GetNextObject(message_iter *iter)
{
    ushort node;

    node = iter->next;
    if (node == nodes_pool[iter->node].next
        || (node != NODE_NIL && iter->next2 == nodes_pool[node].next
            && (iter->next2 == NODE_NIL || node == nodes_pool[iter->next2].prev))) {
        for (; node != NODE_NIL; node = nodes_pool[node].next) {
            if (nodes_pool[node].obj != NULL) {
                iter->node = node;
                iter->next = nodes_pool[node].next;
                if (iter->next != NODE_NIL) {
                    iter->next2 = nodes_pool[iter->next].next;
                } else {
                    iter->next2 = NODE_NIL;
                }
                return nodes_pool[node].obj->id;
            }
        }
    }
    return NODE_NIL;
}

/* As message_GetFirstObject, but passes over objects without a placement and returns the
   placement, NULL when there is none. Nothing calls it. */
obj_common *__cdecl message_GetFirstCommon(ushort group, message_iter *iter)
{
    message_obj *obj;

    for (; group != NODE_NIL; group = nodes_pool[group].next) {
        obj = nodes_pool[group].obj;
        if (obj != NULL && obj->common != NULL) {
            if (iter != NULL) {
                iter->node = group;
                iter->next = nodes_pool[group].next;
                if (iter->next != NODE_NIL) {
                    iter->next2 = nodes_pool[iter->next].next;
                } else {
                    iter->next2 = NODE_NIL;
                }
            }
            return obj->common;
        }
    }
    return NULL;
}

/* As message_GetNextObject, for a walk that message_GetFirstCommon began; NULL at the end. Nothing
   calls it. */
obj_common *__cdecl message_GetNextCommon(message_iter *iter)
{
    message_obj *obj;
    ushort node;

    node = iter->next;
    if (node == nodes_pool[iter->node].next
        || (node != NODE_NIL && iter->next2 == nodes_pool[node].next
            && (iter->next2 == NODE_NIL || node == nodes_pool[iter->next2].prev))) {
        for (; node != NODE_NIL; node = nodes_pool[node].next) {
            obj = nodes_pool[node].obj;
            if (obj != NULL && obj->common != NULL) {
                iter->node = node;
                iter->next = nodes_pool[node].next;
                if (iter->next != NODE_NIL) {
                    iter->next2 = nodes_pool[iter->next].next;
                } else {
                    iter->next2 = NODE_NIL;
                }
                return obj->common;
            }
        }
    }
    return NULL;
}

/* Makes a group with object id as its only member: message_GetWatchedObject tells from it whether
   the object still exists, and message_FreeGroup frees it. Returns the group, or NODE_NIL when id
   is NODE_NIL or has no object, or no node is free. When the object cannot join, the group comes
   back empty, as if the object were gone. owner is not used. */
ushort __cdecl message_CreateWatchGroup(ushort owner, ushort id)
{
    ushort group;

    (void)owner;
    group = NODE_NIL;
    if (id != NODE_NIL && nodes_pool[id].obj != NULL) {
        group = message_AllocNode(NULL);
        if (group != NODE_NIL) {
            message_JoinGroup(group, nodes_pool[id].obj);
        }
    }
    return group;
}

/* Frees a group: its objects leave it, and its own node is free again. Nothing happens for
   NODE_NIL. */
void __cdecl message_FreeGroup(ushort group)
{
    ushort next;

    for (; group != NODE_NIL; group = next) {
        next = nodes_pool[group].next;
        if (nodes_pool[group].obj != NULL) {
            message_LeaveGroup(group, nodes_pool[group].obj);
        } else {
            if (nodes_pool[group].next != NODE_NIL) {
                nodes_pool[nodes_pool[group].next].prev = nodes_pool[group].prev;
            }
            if (nodes_pool[group].prev != NODE_NIL) {
                nodes_pool[nodes_pool[group].prev].next = nodes_pool[group].next;
            }
            nodes_pool[group].next = message_free_node;
            if (message_free_node != NODE_NIL) {
                nodes_pool[message_free_node].prev = group;
            }
            nodes_pool[group].prev = NODE_NIL;
            message_free_node = group;
        }
    }
}

/* Returns the id of the object that a group of message_CreateWatchGroup watches, or NODE_NIL when
   the object is gone or group is NODE_NIL. */
ushort __cdecl message_GetWatchedObject(ushort group)
{
    if (group == NODE_NIL || nodes_pool[group].next == NODE_NIL) {
        return NODE_NIL;
    }
    return nodes_pool[nodes_pool[group].next].obj->id;
}

/* Returns the node behind this one in its list, NODE_NIL at the end and for NODE_NIL. Nothing
   calls it. */
ushort __cdecl message_GetNextNode(ushort node)
{
    return node != NODE_NIL ? nodes_pool[node].next : NODE_NIL;
}

/* Creates an object that stays at the point offset of parent's frame and turns and moves with
   parent, placed there before the call returns. Returns its id. parent must be the id of an object
   with a placement. */
ushort __cdecl message_CreateAttachedPoint(ushort parent, hal_vec3 *offset)
{
    message_attach_new_msg msg;
    ushort id;
    float dt;

    /* note: msg.inst and msg.group are not set; the handler copies them and does not use them */
    msg.kind = ATTACH_POINT;
    msg.offset = offset;
    msg.parent = parent;
    msg.flags = 0;
    msg.common = NULL;
    id = message_CreateObject(message_AttachHandler, &msg, OBJ_UMEM_SMALL, message_GetObject(parent)->priority + 1);
    if (id != NODE_NIL) {
        dt = 1.0f / 30.0f;
        message_Send(id, MSG_UPDATE, &dt);
    }
    return id;
}

/* Handler of an attached object, an invisible one whose placement follows its parent's. MSG_NEW
   takes a message_attach_new_msg: common, the first placement, must be set for ATTACH_RIGID and
   offset for ATTACH_POINT and with ATTACH_HAS_OFFSET. MSG_UPDATE places it again, with the
   parent's velocity, and deletes it when the parent is gone. Always returns 1. */
int __cdecl message_AttachHandler(message_obj *obj, ushort msg, void *data)
{
    message_attach_vars *vars;
    message_attach_new_msg *new_msg;
    obj_common *parent_common;
    obj_common *parent_now;
    obj_common rel_common;
    hal_matrix parent_rot;
    hal_matrix inv_parent_rot;
    hal_matrix parent_mtx;
    hal_matrix obj_mtx;
    hal_vec3 rel_pos;
    int group;
    float dt;

    vars = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        if (new_msg->common != NULL) {
            gsys_memcpy(&vars->common, new_msg->common, sizeof(obj_common));
        }
        vars->common.vel.x = vars->common.vel.y = vars->common.vel.z = 0.0f;
        obj->common = &vars->common;
        obj->inst = NULL;
        message_JoinGroup(group_ids[GROUP_ATTACHED], obj);
        vars->flags = new_msg->flags;
        vars->kind = new_msg->kind;
        vars->inst = new_msg->inst;
        vars->group = (short)new_msg->group;
        vars->parent = new_msg->parent;
        switch (vars->kind) {
        case ATTACH_RIGID:
            /* the placement in the parent's frame */
            parent_common = message_GetCommon(new_msg->parent);
            obj_common_MakeMatrix(&parent_rot, parent_common, 1.0f);
            parent_rot.pos[0] = parent_rot.pos[1] = parent_rot.pos[2] = 0.0f;
            hal_mtx_Invert(&inv_parent_rot, &parent_rot);
            rel_pos.x = vars->common.pos.x - parent_common->pos.x;
            rel_pos.y = vars->common.pos.y - parent_common->pos.y;
            rel_pos.z = vars->common.pos.z - parent_common->pos.z;
            hal_mtx_TransformPoint(&inv_parent_rot, &rel_pos, &rel_common.pos);
            hal_mtx_TransformPoint(&inv_parent_rot, &vars->common.dir, &rel_common.dir);
            hal_mtx_TransformPoint(&inv_parent_rot, &vars->common.down, &rel_common.down);
            obj_common_MakeMatrix(&vars->rel, &rel_common, 1.0f);
            break;
        case ATTACH_NODE:
            if ((vars->flags & ATTACH_HAS_OFFSET) != 0) {
                vars->offset = *new_msg->offset;
            }
            break;
        case ATTACH_POINT:
            parent_common = message_GetCommon(new_msg->parent);
            gsys_memcpy(&vars->common, parent_common, sizeof(obj_common));
            vars->offset = *new_msg->offset;
            break;
        }
        vars->watch_group = message_CreateWatchGroup(obj->id, vars->parent);
        break;

    case MSG_DELETE:
        if (vars->watch_group != NODE_NIL) {
            message_FreeGroup(vars->watch_group);
        }
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        (void)dt; /* note: read and not used */
        if (vars->watch_group != NODE_NIL && message_GetWatchedObject(vars->watch_group) == vars->parent) {
            switch (vars->kind) {
            case ATTACH_RIGID:
                parent_now = message_GetCommon(vars->parent);
                obj_common_MakeMatrix(&parent_mtx, parent_now, 1.0f);
                hal_mtx_Multiply(&parent_mtx, &vars->rel, &obj_mtx);
                obj_common_SetFromMatrix(&vars->common, &obj_mtx);
                vars->common.vel = parent_now->vel;
                break;
            case ATTACH_NODE:
                /* fills pos, dir and down */
                group = vars->group;
                object_GetGroupPoint(vars->inst, NULL, 0, &group, &vars->common, NULL, 0);
                if ((vars->flags & ATTACH_HAS_OFFSET) != 0) {
                    /* note: each axis of the offset scales the same axis of dir */
                    vars->common.pos.x += vars->common.dir.x * vars->offset.x;
                    vars->common.pos.y += vars->common.dir.y * vars->offset.y;
                    vars->common.pos.z += vars->common.dir.z * vars->offset.z;
                }
                parent_now = message_GetCommon(vars->parent);
                vars->common.vel = parent_now->vel;
                break;
            case ATTACH_POINT:
                parent_now = message_GetCommon(vars->parent);
                obj_common_MakeMatrix(&parent_mtx, parent_now, 1.0f);
                hal_mtx_TransformPoint(&parent_mtx, &vars->offset, &vars->common.pos);
                vars->common.dir = parent_now->dir;
                vars->common.down = parent_now->down;
                vars->common.vel = parent_now->vel;
                break;
            }
        } else {
            message_DeleteObject(obj->id);
            return 1;
        }
        break;
    }
    return 1;
}

/* Creates an object at the placement common that keeps its position and direction relative to
   parent. Returns its id. parent must be the id of an object with a placement. */
ushort __cdecl message_CreateAttached(ushort parent, obj_common *common)
{
    message_attach_new_msg msg;
    ushort id;
    float dt;

    /* note: msg.offset, msg.inst and msg.group are not set; the handler does not use them */
    msg.kind = ATTACH_RIGID;
    msg.common = common;
    msg.parent = parent;
    msg.flags = 0;
    id = message_CreateObject(message_AttachHandler, &msg, OBJ_UMEM_SMALL, message_GetObject(parent)->priority + 1);
    if (id != NODE_NIL) {
        dt = 1.0f / 30.0f;
        message_Send(id, MSG_UPDATE, &dt);
    }
    return id;
}

/* Creates an object that follows the first point of the point group name of parent's model; with
   an offset, which may be NULL, the point's direction times it, axis by axis, is added to the
   position. Returns its id. parent must be the id of an object with a model and a placement.
   note: a model without the group is not noticed, and the group's number is then not set. */
ushort __cdecl message_CreateAttachedNode(ushort parent, char *name, hal_vec3 *offset)
{
    message_attach_new_msg msg;
    message_obj *parent_obj;
    obj_common common;
    int group;
    ushort id;
    float dt;

    parent_obj = message_GetObject(parent);
    object_GetGroupPoint(parent_obj->inst, name, 0, &group, &common, NULL, 0);
    msg.kind = ATTACH_NODE;
    msg.parent = parent;
    msg.inst = parent_obj->inst;
    msg.group = group;
    msg.common = &common;
    if (offset != NULL) {
        msg.flags = ATTACH_HAS_OFFSET;
        msg.offset = offset;
    } else {
        msg.flags = 0;
    }
    id = message_CreateObject(message_AttachHandler, &msg, OBJ_UMEM_SMALL, parent_obj->priority + 1);
    if (id != NODE_NIL) {
        dt = 1.0f / 30.0f;
        message_Send(id, MSG_UPDATE, &dt);
    }
    return id;
}
