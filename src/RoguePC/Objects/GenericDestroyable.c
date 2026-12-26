#include "rs3d_decls.h"

/* genericdestroyable.c: buildings and other things of a level that only stand there and can be destroyed.
   The model comes from the level record, and so does what is left after the explosion: one of a few ruins,
   the same model again, or nothing. The health is counted down in the level record itself, so that an object
   that was deleted out of range is as damaged as before when it is created again; these objects have no AI. */

#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the l3d_gend */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* data: DAMAGE_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif

#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef SIDE_FRIENDLY
#define SIDE_FRIENDLY 0
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif
#ifndef OBJ_SIDE_SHIFT
#define OBJ_SIDE_SHIFT 6 /* message_obj.flags: the two bits from here on hold 3 - the object's side */
#endif
#ifndef L3D_TYPE_GENERIC_DESTROYABLE
#define L3D_TYPE_GENERIC_DESTROYABLE 0x14
#endif

#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6 /* indexes into group_ids, as are the next */
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_FRIENDLY_BUILDINGS
#define GROUP_FRIENDLY_BUILDINGS 8
#endif
#ifndef GROUP_FRIENDLY_VEHICLES
#define GROUP_FRIENDLY_VEHICLES 9
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
#ifndef GROUP_FRIENDLY_CLASS5
#define GROUP_FRIENDLY_CLASS5 12
#endif
#ifndef GROUP_ENEMY_CLASS5
#define GROUP_ENEMY_CLASS5 13
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_RADAR_ENEMY_BUILDINGS
#define GROUP_RADAR_ENEMY_BUILDINGS 19
#endif
#ifndef GROUP_RADAR_FRIENDLY_BUILDINGS
#define GROUP_RADAR_FRIENDLY_BUILDINGS 20
#endif
#ifndef GROUP_RADAR_OTHER_BUILDINGS
#define GROUP_RADAR_OTHER_BUILDINGS 21
#endif
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

#ifndef OBJECT_INST_KEEP_SPHERE
#define OBJECT_INST_KEEP_SPHERE 0x20
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Y
#define OBJECT_INST_LARGEST_SCALE_Y 0x400
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Z
#define OBJECT_INST_LARGEST_SCALE_Z 0x800
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20 /* the updates the object survives out of range */
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff /* sfx_glow.kind */
#endif

#ifndef WEAPON_BOMB
#define WEAPON_BOMB 8
#endif
#ifndef WEAPON_TIE_BOMB
#define WEAPON_TIE_BOMB 9
#endif
#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef WEAPON_CLUSTER_MISSILE
#define WEAPON_CLUSTER_MISSILE 14
#endif

/* game_level */
#ifndef LEVEL_CORELLIA
#define LEVEL_CORELLIA 3
#endif
#ifndef LEVEL_CONSTRUCTION_YARDS
#define LEVEL_CONSTRUCTION_YARDS 6
#endif
#ifndef LEVEL_KESSEL_2
#define LEVEL_KESSEL_2 9 /* the second of the two levels called Kessel */
#endif
#ifndef LEVEL_SULLUST
#define LEVEL_SULLUST 13
#endif

#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 0xc /* a craft on the ground; a shot in a building, a pillar or a trooper */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle, a building or the combat vehicle */
#endif

#ifndef DESTROYED_MODEL_BLD_A
#define DESTROYED_MODEL_BLD_A 1 /* l3d_gend.DestroyedModel */
#endif
#ifndef DESTROYED_MODEL_BLD_B
#define DESTROYED_MODEL_BLD_B 2
#endif
#ifndef DESTROYED_MODEL_BLD_C
#define DESTROYED_MODEL_BLD_C 3
#endif
#ifndef DESTROYED_MODEL_FUEL_TANK
#define DESTROYED_MODEL_FUEL_TANK 4
#endif
#ifndef DESTROYED_MODEL_NONE
#define DESTROYED_MODEL_NONE 5 /* nothing is left of the object */
#endif
#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif

/* Message handler of a generic destroyable: a building or another thing that stands still, takes hits and
   leaves another model, or nothing, behind when it is destroyed. obj->data has to be memory for a
   GENERIC_OBJECT_VARS. It always returns 1.
   - MSG_NEW: sets the object up from its level record data, an l3d_gend, whose address it keeps. It starts
     destroyed when it has no health or, in a cutscene, whatever its health, when cutscene_GetDestroyedModel
     has a destroyed model for it.
   - MSG_DELETE: gives back what the object holds, and puts its level record back on the map grid, unless the
     object was destroyed and left nothing.
   - MSG_UPDATE: makes the glows blink while the object is seen. One out of range for more than
     MAX_UPDATES_OUT_OF_RANGE updates in a row is deleted.
   - MSG_DRAW: draws the model and its glows.
   - MSG_DAMAGE: takes the damage off the health in the level record, if there is any left, but not the
     player's where the record has NoPlayerDamage set, and deletes the shot in any case. When that leaves no
     health the object explodes, leaves its groups, changes the flag and counters of its DestroyEvent,
     unless a cutscene plays, and gets its destroyed model or is deleted.
   - MSG_AI_EVENT: AI_EVENT_SET_SIDE moves an object with health to the groups of the new side.
   - MSG_GET_TYPE: answers with the base type and the health.
   Any other message does nothing. */
int __cdecl genericdestroyable_Handler(message_obj *obj, ushort msg, void *data)
{
    GENERIC_OBJECT_VARS *generic = obj->data;

    switch (msg) {
    case MSG_NEW: {
        l3d_gend *l3dParam = data;
        float max_scale;
        bool destroyed;

        obj->common = &generic->common;
        generic->l3dParam = l3dParam;
        generic->common.pos.x = l3dParam->position.x;
        generic->common.pos.y = l3dParam->position.y;
        generic->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&generic->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        generic->common.vel.x = generic->common.vel.y = generic->common.vel.z = 0.0f;
        generic->OutOfRangeCount = 0;
        generic->Gone = 0;
        generic->inst = object_CreateInstance(l3dParam->ModelName);
        if (generic->inst == NULL) {
            _assert("generic->inst != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericDestroyable.c", 156);
        }

        if (generic->l3dParam->scaling.x < generic->l3dParam->scaling.y) {
            if (generic->l3dParam->scaling.z < generic->l3dParam->scaling.y) {
                generic->inst->flags |= OBJECT_INST_LARGEST_SCALE_Y;
                max_scale = generic->l3dParam->scaling.y;
            } else {
                generic->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
                max_scale = generic->l3dParam->scaling.z;
            }
        } else if (generic->l3dParam->scaling.x < generic->l3dParam->scaling.z) {
            generic->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
            max_scale = generic->l3dParam->scaling.z;
        } else {
            max_scale = generic->l3dParam->scaling.x;
        }
        generic->radius = generic->inst->obj->radius * max_scale;

        if (cutscene_playing) {
            destroyed = cutscene_GetDestroyedModel(l3dParam->ModelName, NULL, &l3dParam->position,
                                                   (uchar)generic->l3dParam->DestroyedModel);
        } else {
            destroyed = generic->l3dParam->Health[game_difficulty] <= 0;
        }

        if (!destroyed) {
            obj_common_MakeMatrixPerAxis(&generic->inst->parts[0].matrix, &generic->common, &l3dParam->scaling);
            generic->side_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_BUILDINGS : GROUP_FRIENDLY_BUILDINGS], obj);
            if (l3dParam->NoRadar == 0) {
                generic->radar_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY      ? GROUP_RADAR_ENEMY_BUILDINGS
                              : l3dParam->Side != SIDE_FRIENDLY ? GROUP_RADAR_OTHER_BUILDINGS
                                                                : GROUP_RADAR_FRIENDLY_BUILDINGS],
                    obj);
            } else {
                generic->radar_node = NODE_NIL;
                obj->flags |= OBJ_NO_AUTO_AIM;
            }
            if (l3dParam->Class5Target != 0) {
                generic->class5_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
            } else {
                generic->class5_node = NODE_NIL;
            }
            generic->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            obj->inst = generic->inst;
            generic->inst->flags |= OBJECT_INST_KEEP_SPHERE;
        } else {
            /* note: one with DESTROYED_MODEL_NONE has no instance after this, which sfx_holger_InitGlows reads
               without a test */
            genericdestroyable_CreateDestroyedInstance(obj, generic);
        }
        sfx_holger_InitGlows(&generic->glow, generic->inst);
        generic->Visible = 1;
        break;
    }

    case MSG_DELETE:
        generic->l3dParam->ID = NODE_NIL;
        if (generic->Gone == 0) {
            l3d_AddMapNode(generic->l3dParam, &generic->l3dParam->position);
        }
        sfx_holger_FreeGlows(&generic->glow, generic->inst);
        if (generic->inst != NULL) {
            object_FreeInstance(generic->inst);
        }
        break;

    case MSG_UPDATE:
        if (l3d_IsObjectInRange(&generic->common) != 0) {
            generic->OutOfRangeCount = 0;
        } else {
            generic->OutOfRangeCount += (char)frame_time_Count(*(float *)data); /* the original counts each update */
            if (generic->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (generic->Visible != 0 && generic->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&generic->glow, generic->inst, *(float *)data);
        }
        break;

    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        generic->Visible =
            (uchar)object_DrawInstance(draw->view, generic->inst, &generic->common.pos, generic->radius);
        if (generic->Visible != 0 && generic->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&generic->glow, generic->inst, draw);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;
        int *health = generic->l3dParam->Health;
        hal_vec3 hit_pos;
        bool throws_debris;
        hal_vec3 debris_pos;
        hal_vec3 debris_vel;
        float debris_life;
        float debris_size;
        float debris_rate;
        hal_vec3 pos;
        obj_common shock_common;
        float size;
        float half_size;
        float clamped_size;
        float count_scale;
        int count;
        int i;
        float smoke_size;
        float smoke_time;

        if (health[game_difficulty] > 0) {
            if (generic->l3dParam->NoPlayerDamage == 0 || hit->ShooterID != add_craft_GetPlayerID(0)) {
                health[game_difficulty] -= hit->Damage;
            }

            if (hit->Hit != NULL) {
                throws_debris = false;
                if (!cutscene_playing) {
                    if (game_loop_state == GAME_LOOP_PLAYING) {
                        sfx_jens_GetPosInFront(hit->Hit, 0, &hit_pos, 0.2f);
                    } else {
                        hit_pos = hit->Hit->pos;
                    }
                } else {
                    hit_pos = hit->Hit->pos;
                }
                switch (hit->Weapon) {
                case WEAPON_ION:
                    sfx_jens_CreateIonEffect(&hit_pos, NODE_NIL, 0.4f, false);
                    break;
                case WEAPON_BOMB:
                case WEAPON_TIE_BOMB:
                    break;
                case WEAPON_MISSILE:
                case WEAPON_ENEMY_MISSILE:
                case WEAPON_TORPEDO:
                case WEAPON_CLUSTER_MISSILE:
                    explosions_CreateExplosion(&hit_pos, 0.6f);
                    throws_debris = true;
                    break;
                default:
                    explosions_CreateExplosion(&hit_pos, 0.2f);
                    sfx_jens_CreateSparks(&hit_pos, 0.05f, 0.2f);
                    throws_debris = true;
                    break;
                }
                /* one such hit in twenty throws a piece of debris */
                if (throws_debris && rand() % 100 < 5) {
                    sfx_jens_GetCameraTiltDir(NULL, &debris_vel, 0.0f, 20, 5, true);
                    sfx_holger_ScaleRandom(&debris_vel, -0.7f, -1.5f);
                    debris_life = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 320.0f) + 0.2f);
                    debris_size = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 128.0f) + 0.6f);
                    debris_rate = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 12.8f) + 12.0f);
                    sfx_holger_CreateDebris(&hit_pos, &debris_vel, debris_rate, debris_size, debris_life);
                }
            }
            genericdestroyable_PlaySound(generic, FX_IMPACT);

            if (health[game_difficulty] <= 0) {
                size = (float)sqrt(generic->inst->obj->bound_radius2);
                bound_GetWorldCenter(generic->inst, &pos);
                explosions_CreateExplosion(&pos, size);

                /* down to the smoke, size is the volume of what was hit, 1 where the message does not say; what
                   follows the shock wave takes it as 6 at most */
                if (hit->Hit != NULL) {
                    size = hit->Hit->volume;
                } else {
                    size = 1.0f;
                }
                if (size > 3.0f) {
                    /* the shock wave has the proportions of the model's box */
                    gsys_memcpy(&shock_common, &generic->common, sizeof(obj_common));
                    sfx_jens_GetObjectBox(obj->id, &shock_common.vel, NULL);
                    sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock_common, NULL, 0.8f, 1.0f, 0.4f);
                }
                if (size > 6.0f) {
                    size = 6.0f;
                }
                clamped_size = size > 3.0f ? 3.0f : (size < 1.0f ? 1.0f : size);
                half_size = size / 2.0f;
                count_scale = size < 1.0f ? 1.0f : size;

                count = rand() % 3 + 4;
                count = (int)((float)count * count_scale);
                /* note: disabled in the program too, by a constant 0 */
                if ((game_level == LEVEL_CORELLIA || game_level == LEVEL_CONSTRUCTION_YARDS
                     || game_level == LEVEL_KESSEL_2 || game_level == LEVEL_SULLUST)
                    && false && count > 12) {
                    count = 12;
                }
                for (i = 0; i < count; i++) {
                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, generic->radius / 2.0f, 60, 0, 0);
                    debris_pos.x += generic->common.pos.x;
                    debris_pos.y += generic->common.pos.y;
                    debris_pos.z += generic->common.pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 2.0f, 3.5f);
                    debris_life =
                        (float)((fabs(((float)(rand() & 0x7f) - 64.0f) / 320.0f) + 0.2f) * half_size);
                    debris_size =
                        (float)((fabs(((float)(rand() & 0x7f) - 64.0f) / 128.0f) + 1.0f) * clamped_size);
                    debris_rate = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 12.8f) + 12.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, debris_rate, debris_size, debris_life);
                }

                /* smoke from the ground below the center */
                size = 2.5f * half_size;
                if (size < 1.0f) {
                    size = 1.0f;
                }
                if (size > 3.0f) {
                    size = 3.0f;
                }
                bound_GetWorldCenter(generic->inst, &pos);
                pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
                smoke_size = (current_game.Flags & GAME_FLAG_HIGH_RES) != 0 ? size / 1.5f : size;
                smoke_time = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 64.0f) + 1.5f);
                sfx_jens_CreateSmoke(&pos, NODE_NIL, smoke_size, 0.8f * clamped_size, 0.8f * clamped_size,
                                     smoke_time);
                genericdestroyable_PlaySound(generic, FX_EXPLOSION);

                message_LeaveGroup(generic->hit_node, obj);
                message_LeaveGroup(generic->side_node, obj);
                if (generic->class5_node != NODE_NIL) {
                    message_LeaveGroup(generic->class5_node, obj);
                }
                if (generic->radar_node != NODE_NIL) {
                    message_LeaveGroup(generic->radar_node, obj);
                }
                if (!cutscene_playing) {
                    worldobjects_SetFlagAndModCounters(generic->l3dParam->DestroyEvent.SetFlag,
                                                       generic->l3dParam->DestroyEvent.SetFlag_to,
                                                       generic->l3dParam->DestroyEvent.ModCount,
                                                       generic->l3dParam->DestroyEvent.ModAmount,
                                                       generic->l3dParam->DestroyEvent_ModCount2,
                                                       generic->l3dParam->DestroyEvent_ModAmount2);
                    ai_CountKill(obj);
                    ai_MakeUntargetable(obj);
                }
                if (!genericdestroyable_CreateDestroyedInstance(obj, generic)) {
                    generic->Gone = 1;
                    if (hit->ShotID != NODE_NIL) {
                        message_DeleteObject(hit->ShotID);
                    }
                    message_DeleteObject(obj->id);
                    return 1;
                }
                /* note: a glow without a list stays set, so it is still drawn on the destroyed model, and
                   MSG_DELETE gives its slot, if it has one, back a second time */
                sfx_holger_FreeGlows(&generic->glow, generic->inst);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_AI_EVENT: {
        AI_EVENT_MSG *event = data;

        switch (event->Type) {
        case AI_EVENT_SET_SIDE:
            if (generic->l3dParam->Health[game_difficulty] > 0) {
                if (generic->radar_node != NODE_NIL) {
                    message_LeaveGroup(generic->radar_node, obj);
                }
                /* note: the groups of the units and vehicles, while MSG_NEW joins the buildings' */
                if (generic->l3dParam->NoRadar == 0) {
                    generic->radar_node = message_JoinGroup(
                        group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS
                                                                    : GROUP_RADAR_FRIENDLY_UNITS],
                        obj);
                }
                message_LeaveGroup(generic->side_node, obj);
                generic->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES],
                    obj);
                if (generic->class5_node != NODE_NIL) {
                    message_LeaveGroup(generic->class5_node, obj);
                    if (generic->l3dParam->Class5Target != 0) {
                        generic->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                /* note: the bits of the old side are not cleared first */
                obj->flags |= (3 - event->Kind.Data[0]) << OBJ_SIDE_SHIFT;
            }
            break;
        }
    }
        /* fall through */
        /* note: an event is no OBJECT_TYPE_MSG, but gets the answer written into its Kind */
    case MSG_GET_TYPE: {
        OBJECT_TYPE_MSG *answer = data;

        answer->Type = L3D_TYPE_GENERIC_DESTROYABLE;
        answer->Health = generic->l3dParam->Health[game_difficulty];
        return 1;
    }
    }
    return 1;
}

/* Plays the sound effect fx_id at the object. */
void __cdecl genericdestroyable_PlaySound(GENERIC_OBJECT_VARS *generic, ushort fx_id)
{
    sndAddEmitter(NULL, &generic->common.pos.x, &generic->common.vel.x, 24.0f, 0.8f, 0, fx_id, MAX_VOLUME, 80);
}

/* Frees the object's instance and makes the one that shows it destroyed: the model that DestroyedModel in the
   level record stands for, or the object's own again for a number that stands for none. Its scale is
   DestroyedScale in quarters or, on an axis where that is 0, the record's scaling times the scale of the
   freed instance's model. The object joins GROUP_EFFECTS, and obj->inst becomes NULL. Returns false for
   DESTROYED_MODEL_NONE, with generic->inst NULL. */
bool __cdecl genericdestroyable_CreateDestroyedInstance(message_obj *obj, GENERIC_OBJECT_VARS *generic)
{
    float model_scale;
    char *model_name;
    float scale_x;
    float scale_y;
    float scale_z;

    model_scale = generic->inst->obj->scale;
    object_FreeInstance(generic->inst);
    switch (generic->l3dParam->DestroyedModel) {
    default:
        model_name = generic->l3dParam->ModelName;
        break;
    case DESTROYED_MODEL_BLD_A:
        model_name = "bld_a_dst";
        break;
    case DESTROYED_MODEL_BLD_B:
        model_name = "bld_b_dst";
        break;
    case DESTROYED_MODEL_BLD_C:
        model_name = "bld_c_dst";
        break;
    case DESTROYED_MODEL_FUEL_TANK:
        model_name = "fueltnk_dst";
        break;
    case DESTROYED_MODEL_NONE:
        /* note: obj->inst keeps the address of the freed instance, where it had one */
        generic->inst = NULL;
        return false;
    }

    obj->inst = NULL;
    generic->inst = object_CreateInstance(model_name);
    if (generic->inst == NULL) {
        _assert("generic->inst != NULL",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericDestroyable.c", 91);
    }

    if (generic->l3dParam->DestroyedScale.z != 0.0f) {
        scale_z = generic->l3dParam->DestroyedScale.z * 0.25f;
    } else {
        scale_z = 1.0f * generic->l3dParam->scaling.z * model_scale;
    }
    if (generic->l3dParam->DestroyedScale.y != 0.0f) {
        scale_y = generic->l3dParam->DestroyedScale.y * 0.25f;
    } else {
        scale_y = 1.0f * generic->l3dParam->scaling.y * model_scale;
    }
    if (generic->l3dParam->DestroyedScale.x != 0.0f) {
        scale_x = generic->l3dParam->DestroyedScale.x * 0.25f;
    } else {
        scale_x = 1.0f * generic->l3dParam->scaling.x * model_scale;
    }

    hal_mtx_SetScale(&generic->inst->parts[0].matrix, scale_x, scale_y, scale_z);
    hal_mtx_RotateX(&generic->inst->parts[0].matrix, generic->l3dParam->rotation.x);
    hal_mtx_RotateY(&generic->inst->parts[0].matrix, generic->l3dParam->rotation.y);
    hal_mtx_RotateZ(&generic->inst->parts[0].matrix, generic->l3dParam->rotation.z);
    hal_mtx_Translate(&generic->inst->parts[0].matrix, generic->common.pos.x, generic->common.pos.y,
                      generic->common.pos.z);
    message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
    return true;
}
