#include "rs3d_decls.h"

/* sfx_obj.c: parts that break off a model, such as those of a power generator or a World Devastator, and
   fall and bounce over the ground. A part is an object of its own that takes its node out of the parent's
   model; it moves by itself, but is drawn only when the parent passes MSG_DETACH_DRAW on, and tells the
   parent with MSG_DETACH_END when its time or its bounces are used up; one with a lifetime of 0, like the
   head of an AT-AT, is gone at the first update. The module also loads what the special effects of
   sfx_holger.c and sfx_jens.c need, for a level, a cut scene and the title's show of the craft. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10 /* an index into group_ids */
#endif

#ifndef MSG_NEW
#define MSG_NEW 1 /* data: what the creator passed */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DETACH_DRAW
#define MSG_DETACH_DRAW 14 /* to a detached part; data: DRAW_MSG, or NULL to set its matrix only */
#endif
#ifndef MSG_DETACH_END
#define MSG_DETACH_END 15 /* from a detached part to its parent; data: SFX_DETACH_END_MSG */
#endif

/* Stores in out the world matrix of a model's node: its own under those of all its parents, up to the root's,
   which places the model in the world. */
void __cdecl sfx_obj_GetNodeMatrix(hal_node *node, hal_matrix *out)
{
    hal_matrix scratch[2]; /* the products on the way up, in turn */
    hal_matrix *src;
    hal_matrix *dst;
    uint depth;

    depth = 0;
    if (node->parent == NULL) {
        gsys_memcpy(out, &node->matrix, sizeof(hal_matrix));
    } else {
        src = &node->matrix;
        while ((node = node->parent) != NULL) {
            if (node->parent == NULL) {
                dst = out;
            } else {
                depth++;
                dst = &scratch[depth & 1];
            }
            hal_mtx_Multiply(&node->matrix, src, dst);
            src = dst;
        }
    }
}

/* Stores in dir a random unit vector less than max_angle degrees, in whole degrees, from straight up, which is
   -y. max_angle must not be 0. */
void __cdecl sfx_obj_GetRandomDir(hal_vec3 *dir, short max_angle)
{
    hal_matrix rot;

    hal_mtx_SetRotateX(&rot, (float)(rand() % max_angle));
    hal_mtx_RotateY(&rot, (float)rand());
    dir->x = -rot.rot[1];
    dir->y = -rot.rot[4];
    dir->z = -rot.rot[7];
}

/* Object handler of a part broken off its parent's model. MSG_NEW takes an SFX_DETACH_NEW_MSG, whose node_name
   must name a part of the parent's model, and unlinks that node from the model. MSG_UPDATE moves and spins the
   part and bounces it off the ground until its lifetime is over: a lifetime of 0 or more is the seconds left, a
   negative one counts the bounces left. Then the parent gets MSG_DETACH_END, and the part is deleted, unless the
   parent has set the message's id to NODE_NIL: then it stays, without moving any more, until the parent deletes
   it or is gone itself. A part whose parent is gone is deleted without a message. The part is drawn on
   MSG_DETACH_DRAW only. Always returns 1. */
int __cdecl sfx_obj_DetachHandler(message_obj *obj, ushort msg, void *data)
{
    SFX_DETACH_VARS *dv;
    SFX_DETACH_NEW_MSG *new_msg;
    SFX_DETACH_END_MSG end_msg;
    DRAW_MSG *draw;
    message_obj *parent;
    ushort parent_id;
    hal_node *tnode;
    hal_matrix mtx;
    hal_vec3 pos;
    ray_hit ground; /* the point on the ground, and the normal there */
    hal_vec3 dir;
    hal_quat spin_rot;
    float dt;
    float ground_y;
    float speed;
    float impact; /* twice the part of the direction that goes into the ground */

    dv = obj->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        if (obj->flags & OBJ_UMEM_SMALL) {
            if (!(sizeof(SFX_DETACH_VARS) <= OBJ_UMEM_SMALL_SIZE)) {
                _assert("sizeof(SFX_DETACH_VARS) <= OBJ_UMEM_SMALL_SIZE",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\sfx_obj.c", 98);
            }
        }
        parent = message_GetObject(new_msg->parent);
        dv->tnode = object_FindTNode(parent->inst, new_msg->node_name, NULL);
        dv->watch_group = message_CreateWatchGroup(obj->id, new_msg->parent);
        sfx_obj_GetNodeMatrix(dv->tnode, &dv->matrix);
        dv->offset = new_msg->offset;
        dv->common.pos.x = dv->matrix.pos[0];
        dv->common.pos.y = dv->matrix.pos[1];
        dv->common.pos.z = dv->matrix.pos[2];
        dv->matrix.pos[0] = -dv->offset.x;
        dv->matrix.pos[1] = -dv->offset.y;
        dv->matrix.pos[2] = -dv->offset.z;
        dv->common.vel = new_msg->vel;
        dv->common.dir.x = dv->common.dir.y = 0.0f;
        dv->common.dir.z = 1.0f;
        dv->common.down.x = dv->common.down.z = 0.0f;
        dv->common.down.y = 1.0f;
        /* the axis lies flat, across the way it flies */
        dv->axis.x = -dv->common.vel.z;
        dv->axis.y = 0.0f;
        dv->axis.z = dv->common.vel.x;
        if (dv->axis.x == 0.0f && dv->axis.z == 0.0f) {
            dv->axis.x = 1.0f;
        }
        hal_vec_Normalize(&dv->axis);
        dv->spin = new_msg->spin;
        dv->gravity = new_msg->gravity;
        dv->lifetime = new_msg->lifetime;
        dv->bounce = new_msg->bounce;
        dv->bounce_time = 0.0f;

        if (dv->tnode->prev == NULL) {
            if (dv->tnode->next != NULL) {
                dv->tnode->next->prev = NULL;
                dv->tnode->parent->child = dv->tnode->next;
            } else {
                dv->tnode->parent->child = NULL;
            }
        } else {
            dv->tnode->prev->next = dv->tnode->next;
            if (dv->tnode->prev->next != NULL) {
                dv->tnode->next->prev = dv->tnode->prev;
            }
        }
        dv->tnode->next = dv->tnode->prev = dv->tnode->parent = NULL;

        obj->common = &dv->common;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        message_Send(obj->id, MSG_DETACH_DRAW, NULL);
        break;

    case MSG_DELETE:
        message_FreeGroup(dv->watch_group);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        parent_id = message_GetWatchedObject(dv->watch_group);
        if (parent_id == NODE_NIL) {
            message_DeleteObject(obj->id);
            break;
        }
        if (obj->common == NULL) { /* its parent has kept it */
            break;
        }
        if (dv->lifetime >= 0.0f) {
            dv->lifetime -= dt;
            if (dv->lifetime < 0.0f) {
                parent_id = message_GetWatchedObject(dv->watch_group);
                if (parent_id != NODE_NIL) {
                    end_msg.id = obj->id;
                    end_msg.pos.x = dv->common.pos.x + dv->offset.x;
                    end_msg.pos.y = dv->common.pos.y + dv->offset.y;
                    end_msg.pos.z = dv->common.pos.z + dv->offset.z;
                    message_Send(parent_id, MSG_DETACH_END, &end_msg);
                    if (end_msg.id == NODE_NIL) {
                        obj->common = NULL;
                    }
                }
                if (obj->common != NULL) {
                    message_DeleteObject(obj->id);
                }
                break;
            }
        }

        dv->bounce_time += dt;
        ground_y = hmap_GetHeight(dv->common.pos.x + dv->offset.x, dv->common.pos.z + dv->offset.z, &hmap_reserved,
                                  &ground);
        if (dv->common.pos.y + dv->offset.y + 0.0f > ground_y) { /* y points down: it is below the ground */
            speed = hal_vec_NormalizeCopy(&dir, &dv->common.vel);
            impact = (dir.x * ground.normal.x + dir.y * ground.normal.y + dir.z * ground.normal.z) * 2.0f;
            if (impact > 0.0f) {
                /* hardly any way over the ground, and soon after the last bounce: it comes to rest */
                if (dv->bounce_time < 0.25f
                    && dv->common.vel.x * dv->common.vel.x + dv->common.vel.z * dv->common.vel.z < 0.2f * 0.2f) {
                    speed = 0.0f;
                }
                dv->bounce_time = 0.0f;
                speed *= dv->bounce;
                if (speed < 0.01f) {
                    /* note: this bounce is not counted, so a part at rest whose lifetime counts bounces does not
                       come to its end */
                    dv->common.vel.x = dv->common.vel.y = dv->common.vel.z = 0.0f;
                    dv->spin = 0.0f;
                } else {
                    if (dv->lifetime < 0.0f) {
                        dv->lifetime += 1.0f;
                        if (dv->lifetime >= 0.0f) { /* the last bounce: the next update ends it */
                            dv->lifetime = 0.0f;
                            break;
                        }
                    }
                    dv->common.vel.x = (dir.x - impact * ground.normal.x) * speed;
                    dv->common.vel.y = (dir.y - impact * ground.normal.y) * speed;
                    dv->common.vel.z = (dir.z - impact * ground.normal.z) * speed;
                    dv->axis.x = -dv->common.vel.z;
                    dv->axis.y = 0.0f;
                    dv->axis.z = dv->common.vel.x;
                    if (dv->axis.x == 0.0f && dv->axis.z == 0.0f) {
                        dv->axis.x = 1.0f;
                    }
                    hal_vec_Normalize(&dv->axis);
                    dv->spin *= dv->bounce;
                }
            }
        }

        dv->common.pos.x += dv->common.vel.x * dt;
        dv->common.pos.y += dv->common.vel.y * dt;
        dv->common.pos.z += dv->common.vel.z * dt;
        dv->common.vel.y += dv->gravity * dt;
        hal_quat_SetAxisAngle(&spin_rot, &dv->axis, dv->spin * dt);
        dir = dv->common.dir;
        hal_quat_RotateVector(&spin_rot, &dir, &dv->common.dir);
        dir = dv->common.down;
        hal_quat_RotateVector(&spin_rot, &dir, &dv->common.down);
        obj_common_Orthonormalize(&dv->common);
        break;

    case MSG_DETACH_DRAW:
        draw = data;
        tnode = dv->tnode;
        obj_common_MakeMatrix(&mtx, &dv->common, 1.0f);
        hal_mtx_Translate(&mtx, dv->offset.x, dv->offset.y, dv->offset.z);
        hal_mtx_Multiply(&mtx, &dv->matrix, &tnode->matrix);
        if (draw != NULL) {
            pos.x = dv->common.pos.x + dv->offset.x;
            pos.y = dv->common.pos.y + dv->offset.y;
            pos.z = dv->common.pos.z + dv->offset.z;
            if (hal_IsSphereVisible(draw->view, NULL, &pos, 5.0f, NULL)) {
                tnode->next = draw->view->nodes;
                if (tnode->next != NULL) {
                    tnode->next->prev = tnode;
                }
                draw->view->nodes = tnode;
            }
        }
        break;
    }
    return 1;
}

/* Fills msg with the usual way to break off: at speed 4 in a random direction less than 45 degrees from straight
   up, one turn a second, its lifetime over at the second bounce. The parent and the part's name are left to
   sfx_obj_CreateDetach; a caller changes what it wants otherwise in between. */
void __cdecl sfx_obj_InitDetachMsg(SFX_DETACH_NEW_MSG *msg)
{
    sfx_obj_GetRandomDir(&msg->vel, 45);
    msg->vel.x *= 4.0f;
    msg->vel.y *= 4.0f;
    msg->vel.z *= 4.0f;
    msg->gravity = 8.0f;
    msg->spin = 360.0f;
    msg->bounce = 0.5f;
    msg->lifetime = -2.0f;
    msg->offset.x = 0.0f;
    msg->offset.y = -0.05f;
    msg->offset.z = 0.0f;
}

/* Breaks the part node_name off parent's model: stores both in new_msg, whose other members the caller has filled,
   and creates the part's object, one priority above the parent. The model must have a part of the name. Returns
   the object's id. */
ushort __cdecl sfx_obj_CreateDetach(SFX_DETACH_NEW_MSG *new_msg, message_obj *parent, char *node_name)
{
    new_msg->parent = parent->id;
    new_msg->node_name = node_name;
    return message_CreateObject(sfx_obj_DetachHandler, new_msg, OBJ_UMEM_LARGE, parent->priority + 1);
}

/* Loads what the special effects of sfx_holger.c and sfx_jens.c need. */
void __cdecl sfx_obj_Init(void)
{
    sfx_holger_Init();
    sfx_jens_InitWaterSpray();
}
