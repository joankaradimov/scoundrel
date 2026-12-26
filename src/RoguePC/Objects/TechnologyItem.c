#include "rs3d_decls.h"

/* technologyitem.c: the items that the player collects by flying through them, each an upgrade or a homing
   weapon for his craft. The turning part of an item bobs all the time, and one with a RiseHeight in its
   level record first rises as a whole; when the first player's craft comes within its radius, the item sets
   the bit of its upgrade in the options of current_game, counts as a bonus of the level, sets off the event
   of its level record, and shrinks away. */

#ifndef MSG_NEW
#define MSG_NEW 1  /* data: the level record */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3  /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4  /* data: DRAW_MSG */
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UNTARGETABLE
#define OBJ_UNTARGETABLE 0x10
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100  /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Y
#define OBJECT_INST_LARGEST_SCALE_Y 0x400
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Z
#define OBJECT_INST_LARGEST_SCALE_Z 0x800
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10  /* an index into group_ids */
#endif
#ifndef FX_HANGAR_ACCEPT
#define FX_HANGAR_ACCEPT 0x18  /* the sound of a choice in the hangar; here of an item picked up */
#endif
#ifndef OPTION_LASER_UPGRADE
#define OPTION_LASER_UPGRADE 0x400  /* current_game.Options */
#endif
#ifndef OPTION_MISSILE_UPGRADE
#define OPTION_MISSILE_UPGRADE 0x800
#endif
#ifndef OPTION_HOMING_MISSILE
#define OPTION_HOMING_MISSILE 0x1000
#endif
#ifndef OPTION_TORPEDO_UPGRADE
#define OPTION_TORPEDO_UPGRADE 0x2000
#endif
#ifndef OPTION_HOMING_TORPEDO
#define OPTION_HOMING_TORPEDO 0x4000
#endif
#ifndef OPTION_HOMING_CLUSTER_MISSILE
#define OPTION_HOMING_CLUSTER_MISSILE 0x8000
#endif
#ifndef OPTION_BOMB_UPGRADE
#define OPTION_BOMB_UPGRADE 0x10000
#endif
#ifndef OPTION_SHIELD_UPGRADE
#define OPTION_SHIELD_UPGRADE 0x20000
#endif
#ifndef HOB_TNODE_PIVOT
#define HOB_TNODE_PIVOT 0x1
#endif
#ifndef HOB_TNODE_SCALE
#define HOB_TNODE_SCALE 0x2
#endif
#ifndef HOB_TNODE_ROTATION
#define HOB_TNODE_ROTATION 0x4
#endif
#ifndef HOB_TNODE_OFFSET
#define HOB_TNODE_OFFSET 0x8
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef PI
#define PI 3.1415927f
#endif

/* Object handler of a technology item, which gives the player an upgrade or a secondary weapon when the
   first player's craft comes within the item's radius of it; obj->data has to be memory for an
   ITEM_OBJECT_VARS. It always returns 1.
   MSG_NEW: sets the item up from its level record data, an l3d_techitem, whose address it keeps.
   MSG_DELETE: clears the object's id in the level record and, unless the item was picked up, puts the
   record back on the map grid; frees the model.
   MSG_UPDATE: an item with a RiseHeight first rises by a quarter of it, then bobs up and down; one without
   stays where it is. Picking it up adds to the level's bonus count, sets the bit of its Upgrade in the
   options, and changes the flag and the counter of its PickupEvent; the item then shrinks away in two
   updates and is deleted. One out of range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row is
   deleted too.
   MSG_DRAW: poses the turning part, "rot_a", and draws the model.
   Any other message does nothing. */
int __cdecl technologyitem_Handler(message_obj *obj, ushort msg, void *data)
{
    ITEM_OBJECT_VARS *item = obj->data;

    switch (msg) {
    case MSG_NEW: {
        l3d_techitem *l3dParam = data;
        float scale;

        obj->flags |= OBJ_UNTARGETABLE | OBJ_NO_AUTO_AIM;
        obj->common = &item->common;
        obj_common_SetAngles(&item->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        item->common.pos.x = l3dParam->position.x;
        item->common.pos.y = l3dParam->position.y;
        item->common.pos.z = l3dParam->position.z;
        item->common.vel.x = item->common.vel.y = item->common.vel.z = 0.0f;
        item->OutOfRangeCount = 0;
        item->l3dParam = l3dParam;
        item->inst = object_CreateInstance("r_pow");
        if (item->inst == NULL) {
            _assert("item->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\TechnologyItem.c", 114);
        }
        scale = 1.0f;
        item->scale = scale * l3dParam->scaling.x;
        item->riseHeight = l3dParam->RiseHeight * 0.25f;
        item->risePhase = 0.0f;
        item->riseSpeed = l3dParam->RiseSpeed;
        item->riseOffset = 0.0f;
        item->bobPhase = 0.0f;
        item->bobSpeed = 0.0f;
        item->spinAngle = 0.0f;
        item->wavePhase = 0.0f;
        item->pickedUp = 0;
        obj_common_MakeMatrix(&item->inst->parts[0].matrix, &item->common, item->scale);
        obj->inst = item->inst;

        /* the largest of the three scales, for the radius */
        if (item->l3dParam->scaling.y > item->l3dParam->scaling.x) {
            if (item->l3dParam->scaling.y > item->l3dParam->scaling.z) {
                item->inst->flags |= OBJECT_INST_LARGEST_SCALE_Y;
                scale = item->l3dParam->scaling.y;
            } else {
                item->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
                scale = item->l3dParam->scaling.z;
            }
        } else if (item->l3dParam->scaling.z > item->l3dParam->scaling.x) {
            item->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
            scale = item->l3dParam->scaling.z;
        } else {
            scale = item->l3dParam->scaling.x;
        }
        item->radius = item->inst->obj->radius * scale;
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);

        item->tnode_Krypton = object_FindTNode(item->inst, "rot_a", &item->tmpl_Krypton);
        if (item->tnode_Krypton == NULL) {
            _assert("item->tnode_Krypton != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\TechnologyItem.c", 139);
        }
        break;
    }

    case MSG_DELETE:
        item->l3dParam->ID = NODE_NIL;
        if (!item->pickedUp) {
            l3d_AddMapNode(item->l3dParam, &item->l3dParam->position);
        }
        object_FreeInstance(item->inst);
        break;

    case MSG_UPDATE: {
        float dt = *(float *)data;

        if (!item->pickedUp) {
            float height = 0.0f;
            obj_common *player;
            float dx;
            float dy;
            float dz;

            if (item->riseHeight != 0.0f) {
                item->risePhase += dt * item->riseSpeed;
                if (item->risePhase > 1.0f) {
                    item->risePhase = 1.0f;
                    item->bobSpeed = item->l3dParam->BobSpeed;
                }
                item->riseOffset = (float)((1.0 - cos(item->risePhase * PI / 2.0f)) * item->riseHeight);
                height += item->riseOffset;
            }
            item->bobPhase += dt * item->bobSpeed;
            if (item->bobPhase > 1.0f) {
                item->bobPhase -= 2.0f;
            }
            height = (float)(height + sin(item->bobPhase * PI) * (item->l3dParam->BobHeight * 0.25f));
            /* y points down */
            item->common.pos.y = item->l3dParam->position.y - height;

            player = add_craft_GetPlayerPos(0);
            dx = player->pos.x - item->common.pos.x;
            dy = player->pos.y - item->common.pos.y;
            dz = player->pos.z - item->common.pos.z;
            if (dx * dx + dy * dy + dz * dz <= item->radius * item->radius) {
                current_level_stats.Bonus++;
                sndAddEmitter(NULL, &item->common.pos.x, &item->common.vel.x, 18.0f, 0.5f, 0, FX_HANGAR_ACCEPT, 80,
                              20);
                switch (item->l3dParam->Upgrade) {
                case 0:
                    current_game.Options[0] |= OPTION_LASER_UPGRADE;
                    break;
                case 1:
                    current_game.Options[0] |= OPTION_HOMING_MISSILE;
                    break;
                case 2:
                    current_game.Options[0] |= OPTION_HOMING_TORPEDO;
                    break;
                case 3:
                    current_game.Options[0] |= OPTION_HOMING_CLUSTER_MISSILE;
                    break;
                case 4:
                    current_game.Options[0] |= OPTION_SHIELD_UPGRADE;
                    break;
                case 5:
                    current_game.Options[0] |= OPTION_MISSILE_UPGRADE;
                    break;
                case 6:
                    current_game.Options[0] |= OPTION_TORPEDO_UPGRADE;
                    break;
                case 7:
                    current_game.Options[0] |= OPTION_BOMB_UPGRADE;
                    break;
                }
                item->pickedUp = 1;
                item->shrinkStep = item->scale / 2.0f;
                worldobjects_SetFlagAndModCounters(item->l3dParam->PickupEvent.SetFlag,
                                                   item->l3dParam->PickupEvent.SetFlag_to,
                                                   item->l3dParam->PickupEvent.ModCount,
                                                   item->l3dParam->PickupEvent.ModAmount, 0, 0);
            }
        } else {
            item->scale -= item->shrinkStep * frame_time_Frames(dt); /* the original: a whole step in each update */
            if (item->scale <= 0.0f) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }

        /* degrees; a turn takes 4 seconds */
        item->spinAngle += 90.0f * dt;
        item->spinAngle = (float)fmod(item->spinAngle, 360.0);
        item->wavePhase += dt;
        if (item->wavePhase >= 1.0f) {
            item->wavePhase = 0.0f;
        }

        if (l3d_IsObjectInRange(&item->common)) {
            item->OutOfRangeCount = 0;
        } else {
            item->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (item->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw = data;
        hal_matrix *m = &item->tnode_Krypton->matrix;
        hob_tnode *tmpl = item->tmpl_Krypton;
        float wave;

        hal_mtx_SetIdentity(m);
        if (tmpl->flags & HOB_TNODE_PIVOT) {
            hal_mtx_Translate(m, -tmpl->pivot.x, -tmpl->pivot.y, -tmpl->pivot.z);
        }
        if (tmpl->flags & HOB_TNODE_SCALE) {
            hal_mtx_Scale(m, tmpl->scale.x, tmpl->scale.y, tmpl->scale.z);
        }
        if (tmpl->flags & HOB_TNODE_ROTATION) {
            hal_mtx_RotateQuat(m, &tmpl->rot);
        }
        hal_mtx_RotateY(m, item->spinAngle);
        wave = (float)(sin(item->wavePhase * 2.0f * PI) * 0.5);
        hal_mtx_Translate(m, 0.0f, wave, 0.0f);
        if ((tmpl->flags & HOB_TNODE_OFFSET) && (tmpl->flags & HOB_TNODE_PIVOT)) {
            hal_mtx_Translate(m, tmpl->offset.x + tmpl->pivot.x, tmpl->offset.y + tmpl->pivot.y,
                              tmpl->offset.z + tmpl->pivot.z);
        } else if ((tmpl->flags & HOB_TNODE_OFFSET) && !(tmpl->flags & HOB_TNODE_PIVOT)) {
            hal_mtx_Translate(m, tmpl->offset.x, tmpl->offset.y, tmpl->offset.z);
        } else if (tmpl->flags & HOB_TNODE_PIVOT) {
            hal_mtx_Translate(m, tmpl->pivot.x, tmpl->pivot.y, tmpl->pivot.z);
        }
        obj_common_MakeMatrix(&item->inst->parts[0].matrix, &item->common, item->scale);
        object_DrawInstance(draw->view, item->inst, &item->common.pos, item->radius);
        break;
    }
    }
    return 1;
}
