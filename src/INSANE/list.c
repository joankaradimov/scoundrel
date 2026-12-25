#include "rs3d_decls.h"

/* list: INSANE's doubly linked lists. A list_header holds two sentinels, a head and a tail, so a record is
   linked and unlinked without a case for the ends. A list_node, the next and the previous record, sits in
   the caller's own record, mostly at its start; the links and the arguments are void pointers to it, and the
   caller owns the records. */

/* Empties a list: the tail sentinel's next is NULL and its prev the head sentinel; the head's next is the tail. */
void __cdecl list_init(list_header *list)
{
    list->tail.next = NULL;
    list->tail.prev = &list->head;
    list->head.next = &list->tail;
    list->head.prev = NULL;
}

/* Links node into the list ref belongs to: after ref when after is non-zero, before it when after is 0. */
void __cdecl list_insert(void *node, void *ref, int after)
{
    list_node *item = node;
    list_node *anchor = ref;

    if (after != 0) {
        item->prev = ref;
        item->next = anchor->next;
        if (anchor->next != NULL) {
            list_node *following = anchor->next;
            following->prev = node;
        }
        anchor->next = node;
    }
    else {
        item->next = ref;
        item->prev = anchor->prev;
        if (anchor->prev != NULL) {
            list_node *preceding = anchor->prev;
            preceding->next = node;
        }
        anchor->prev = node;
    }
}

/* Unlinks node from its list, joining its neighbours; node's own next and prev are left as they were. */
void __cdecl list_remove(void *node)
{
    list_node *item = node;

    if (item->next != NULL) {
        list_node *following = item->next;
        following->prev = item->prev;
    }
    if (item->prev != NULL) {
        list_node *preceding = item->prev;
        preceding->next = item->next;
    }
}
