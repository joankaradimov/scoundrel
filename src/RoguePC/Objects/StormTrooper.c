#include "rs3d_decls.h"

/* stormtrooper.c: the people who walk about in a level: stormtroopers, rebel pilots, civilians and black
   soldiers. They follow a spline, wander in a box or a sphere, or stay where they are, with the texture
   animations of worldobjects_tex_anims, which all people of a type share. Only the stormtroopers fight: one
   that has a target ahead of its aim finishes its step, stops, shoots and runs on. An AT-AT can crush any of
   them under its feet. */

#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the level record */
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
#ifndef MSG_DAMAGE_REQUEST
#define MSG_DAMAGE_REQUEST 7 /* data: DAMAGE_REQUEST_MSG */
#endif
#ifndef MSG_NEW_CLONE
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for an object of message_CreateClone; data: OBJGEN_NEW_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif
#ifndef AI_EVENT_CRUSHED
#define AI_EVENT_CRUSHED 9 /* no data; from atat_CrushTroopers, to what is under a foot */
#endif

/* message_obj.flags */
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* worldobjects_CreateClone made the object, for an object generator */
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* indexes into group_ids */
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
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
#ifndef GROUP_STORMTROOPERS
#define GROUP_STORMTROOPERS 17 /* index into group_ids: what atat_CrushTroopers looks for under a foot */
#endif
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif

#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif

#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif

/* the category of a level record */
#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3
#endif
#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif
#ifndef L3D_CAT_TYPE_SPHERE
#define L3D_CAT_TYPE_SPHERE 7
#endif

/* l3d_trooper.BaseType; any other value is a civilian */
#ifndef L3D_TYPE_STORMTROOPER
#define L3D_TYPE_STORMTROOPER 0x3b
#endif
#ifndef L3D_TYPE_REBEL_PILOT
#define L3D_TYPE_REBEL_PILOT 0x3c
#endif
#ifndef L3D_TYPE_BLACK_SOLDIER
#define L3D_TYPE_BLACK_SOLDIER 0x50
#endif

/* TROOPER_OBJECT_VARS.Type; the running animation of a type is worldobjects_tex_anims[Type * 2] */
#ifndef TROOPER_STORMTROOPER
#define TROOPER_STORMTROOPER 0 /* the only one that shoots */
#endif
#ifndef TROOPER_REBEL_PILOT
#define TROOPER_REBEL_PILOT 1
#endif
#ifndef TROOPER_CIVILIAN
#define TROOPER_CIVILIAN 2
#endif
#ifndef TROOPER_BLACK_SOLDIER
#define TROOPER_BLACK_SOLDIER 3
#endif

/* TROOPER_OBJECT_VARS.State */
#ifndef TROOPER_STATE_START
#define TROOPER_STATE_START 0
#endif
#ifndef TROOPER_STATE_RUNNING
#define TROOPER_STATE_RUNNING 1
#endif
#ifndef TROOPER_STATE_KILLED
#define TROOPER_STATE_KILLED 2 /* the next update deletes it */
#endif
#ifndef TROOPER_STATE_STOPPING
#define TROOPER_STATE_STOPPING 3 /* runs on until the running animation is at frame 0 */
#endif
#ifndef TROOPER_STATE_SHOOTING
#define TROOPER_STATE_SHOOTING 4
#endif

#ifndef STORMTROOPER_RUN_ANIM
#define STORMTROOPER_RUN_ANIM 0 /* index into worldobjects_tex_anims */
#endif
#ifndef STORMTROOPER_SHOOT_ANIM
#define STORMTROOPER_SHOOT_ANIM 1 /* index into worldobjects_tex_anims */
#endif
#ifndef STORMTROOPER_SHOOT_FRAME
#define STORMTROOPER_SHOOT_FRAME 4 /* of the shooting animation */
#endif

#ifndef TROOPER_SHADOW_SIZE
#define TROOPER_SHADOW_SIZE 1.0f /* half the side of the shadow of a trooper of scale 1 */
#endif
#ifndef SHADOW_TYPE_ATST
#define SHADOW_TYPE_ATST 10 /* the AT-ST's shadow, which the troopers have too */
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif

#ifndef TROOPER_SHOT_SPEED
#define TROOPER_SHOT_SPEED 10.0f
#endif
#ifndef TROOPER_GUN_RANGE
#define TROOPER_GUN_RANGE 15.0f
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

/* sound effects */
#ifndef FX_IMPACT
#define FX_IMPACT 0xc /* a craft on the ground; a shot in a building, a pillar or a trooper */
#endif
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns: of the attack craft, the probe droid, the troopers and others */
#endif
#ifndef FX_TROOPER_DEATH
#define FX_TROOPER_DEATH 0x4e
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* A random number from -range to just under range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* The message handler of a walking person: a stormtrooper, a rebel pilot, a civilian or a black soldier,
   by the level record's BaseType. It follows the spline, or wanders in the box or the sphere, that the
   record or the object generator names; without one ("-") it stays where it is. Only a stormtrooper looks
   for targets: with one in its fire cone it finishes its step, stands, shoots and runs on. Returns 1. */
int __cdecl stormtrooper_Handler(message_obj *obj, ushort msg, void *data)
{
    TROOPER_OBJECT_VARS *trooper;

    trooper = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_trooper *l3dParam;
        OBJGEN_NEW_MSG *gen_msg;
        char *link_name;
        char *model;
        float anim_rate;
        float inv_scale;

        l3dParam = data;
        gen_msg = data;
        obj->flags |= OBJ_NO_AUTO_AIM;
        anim_rate = 12.0f; /* frames a second at a speed of 1 */
        if ((obj->flags & OBJ_CLONE) == 0) {
            trooper->l3dParam = l3dParam;
            trooper->common.pos.x = l3dParam->position.x;
            trooper->common.pos.y = l3dParam->position.y;
            trooper->common.pos.z = l3dParam->position.z;
            link_name = (char *)l3dParam + l3dParam->LinkNameOffset;
        } else {
            l3dParam = gen_msg->l3dCloneParam;
            trooper->l3dParam = l3dParam;
            switch (gen_msg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
            case L3D_CAT_TYPE_BOX:
            case L3D_CAT_TYPE_SPHERE:
                trooper->common.pos = *gen_msg->AppearPos;
                link_name = gen_msg->AppearName;
                break;
            default:
                trooper->common.pos.x = 0.0f;
                trooper->common.pos.y = 0.0f;
                trooper->common.pos.z = 0.0f;
                link_name = "-";
                break;
            }
        }

        /* note: the animations are shared, so the last one created sets the speed for all of its type */
        switch (l3dParam->BaseType) {
        case L3D_TYPE_STORMTROOPER:
            model = "gt_strun";
            trooper->Type = TROOPER_STORMTROOPER;
            tex_anim_SetSpeed(worldobjects_tex_anims[STORMTROOPER_RUN_ANIM], anim_rate * l3dParam->MoveSpeed);
            tex_anim_SetSpeed(worldobjects_tex_anims[STORMTROOPER_SHOOT_ANIM], anim_rate * l3dParam->MoveSpeed);
            break;
        case L3D_TYPE_REBEL_PILOT:
            model = "gt_rprun";
            trooper->Type = TROOPER_REBEL_PILOT;
            tex_anim_SetSpeed(worldobjects_tex_anims[TROOPER_REBEL_PILOT * 2], anim_rate * l3dParam->MoveSpeed);
            break;
        default:
            model = "gt_civrun";
            trooper->Type = TROOPER_CIVILIAN;
            tex_anim_SetSpeed(worldobjects_tex_anims[TROOPER_CIVILIAN * 2], anim_rate * l3dParam->MoveSpeed);
            break;
        case L3D_TYPE_BLACK_SOLDIER:
            model = "gt_iburun";
            trooper->Type = TROOPER_BLACK_SOLDIER;
            tex_anim_SetSpeed(worldobjects_tex_anims[TROOPER_BLACK_SOLDIER * 2], anim_rate * l3dParam->MoveSpeed);
            break;
        }

        trooper->inst = object_CreateInstance(model);
        if (trooper->inst == NULL) {
            _assert("trooper->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\StormTrooper.c", 529);
        }
        obj_common_SetAngles(&trooper->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        trooper->common.vel.x = trooper->common.vel.y = trooper->common.vel.z = 0.0f;
        inv_scale = 1.0f / trooper->inst->obj->scale;
        trooper->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&trooper->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&trooper->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&trooper->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&trooper->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&trooper->inst->parts[0].matrix, trooper->common.pos.x, trooper->common.pos.y,
                          trooper->common.pos.z);
        obj->common = &trooper->common;
        obj->inst = trooper->inst;

        trooper->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        trooper->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        trooper->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            trooper->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            trooper->class5_node = NODE_NIL;
        }
        message_JoinGroup(group_ids[GROUP_STORMTROOPERS], obj);

        trooper->radius = trooper->inst->obj->radius * trooper->scale;
        trooper->Yaw = 0.0f;
        trooper->Pitch = 0.0f;
        trooper->AnimFrame = 0;
        trooper->OutOfRangeCount = 0;
        trooper->TargetTimer = 0.0f;
        ai_sys_Create(&trooper->ai, 0, obj, stormtrooper_InitAI, msg == MSG_NEW ? NULL : gen_msg);

        if (*link_name != '-') {
            void *LinkObj;

            LinkObj = l3d_Find(link_name);
            if (LinkObj == NULL) {
                _assert("LinkObj != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\StormTrooper.c", 578);
            }
            switch (((l3d_object *)LinkObj)->Cat) {
            case L3D_CAT_TYPE_SPLINE: {
                l3d_spline *spline;

                spline = LinkObj;
                ai_movement_StartSpline(trooper->ai, spline, trooper->MoveSpeed, trooper->l3dParam->SplineStartTime,
                                        trooper->l3dParam->SplineOffset, trooper->l3dParam->SplineOffsetAngle, 0.0f);
                ai_movement_SetFlags(trooper->ai, MOVE_FLAG_ON_GROUND, 0);
                break;
            }

            case L3D_CAT_TYPE_SPHERE: {
                l3d_sphere *sphere;

                sphere = LinkObj;
                ai_movement_StartWanderSphere(trooper->ai, sphere, trooper->MoveSpeed, 5.0f);
                ai_movement_SetWanderSphereTurns(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                if ((obj->flags & OBJ_CLONE) != 0) {
                    /* a random place in the sphere, on the ground, and a random direction */
                    hal_vec3 offset;
                    float dist;

                    trooper->common.pos.x = RANDOM_PLUS_MINUS(sphere->Radius) + sphere->Pos.x;
                    trooper->common.pos.y = sphere->Pos.y;
                    trooper->common.pos.z = RANDOM_PLUS_MINUS(sphere->Radius) + sphere->Pos.z;
                    offset.x = trooper->common.pos.x - sphere->Pos.x;
                    offset.y = trooper->common.pos.y - sphere->Pos.y;
                    offset.z = trooper->common.pos.z - sphere->Pos.z;
                    dist = hal_vec_Length(&offset);
                    if (dist > sphere->Radius) {
                        trooper->common.pos.x = sphere->Radius / dist * offset.x + sphere->Pos.x;
                        trooper->common.pos.z = sphere->Radius / dist * offset.z + sphere->Pos.z;
                    }
                    trooper->common.pos.y =
                        hmap_GetHeight(trooper->common.pos.x, trooper->common.pos.z, &hmap_reserved, NULL);
                    trooper->common.dir.x = RANDOM_PLUS_MINUS(1.0f);
                    trooper->common.dir.y = 0.0f;
                    trooper->common.dir.z = RANDOM_PLUS_MINUS(1.0f);
                    hal_vec_Normalize(&trooper->common.dir);
                }
                break;
            }

            case L3D_CAT_TYPE_BOX: {
                l3d_object *box;

                box = LinkObj;
                ai_movement_StartWanderBox(trooper->ai, box, trooper->MoveSpeed, 5.0f);
                ai_movement_SetWanderBoxTurns(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                if ((obj->flags & OBJ_CLONE) != 0) {
                    /* a random place in the box, on the ground, and a random direction */
                    trooper->common.pos.x = (float)(box->position.x + fabs(RANDOM_PLUS_MINUS(box->scaling.x)));
                    trooper->common.pos.z = (float)(box->position.z + fabs(RANDOM_PLUS_MINUS(box->scaling.z)));
                    trooper->common.pos.y =
                        hmap_GetHeight(trooper->common.pos.x, trooper->common.pos.z, &hmap_reserved, NULL);
                    trooper->common.dir.x = RANDOM_PLUS_MINUS(1.0f);
                    trooper->common.dir.y = 0.0f;
                    trooper->common.dir.z = RANDOM_PLUS_MINUS(1.0f);
                    hal_vec_Normalize(&trooper->common.dir);
                }
                break;
            }

            default:
                _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\StormTrooper.c", 644);
                break;
            }
            ai_movement_SetFlags(trooper->ai, MOVE_FLAG_ON_GROUND, 0);
        }

        trooper->shadow = shadows_Create(TROOPER_SHADOW_SIZE * trooper->scale, TROOPER_SHADOW_SIZE * trooper->scale,
                                         SHADOW_TYPE_ATST);
        trooper->shadow->fade_dist = 1.0f;
        trooper->shadow->light_shift = 0.0f;
        trooper->shadow->opacity = 0.8f;
        break;
    }

    case MSG_DELETE: {
        l3d_trooper *l3dParam;

        if (trooper->shadow != NULL) {
            gsys_free(trooper->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = trooper->l3dParam;
        ai_ReleaseL3DParam(trooper->ai, ai_GetHealth(trooper->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&trooper->ai);
        object_FreeInstance(trooper->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        switch (trooper->State) {
        case TROOPER_STATE_START:
            trooper->State = TROOPER_STATE_RUNNING;
            /* fall through */
        case TROOPER_STATE_RUNNING:
            trooper->AnimFrame = (short)tex_anim_GetFrame(worldobjects_tex_anims[trooper->Type * 2]);
            trigger_UpdateSpheres(&trooper->common, dt, trooper->l3dParam->Spheres);
            ai_movement_Update(trooper->ai, dt);
            if (trooper->Type == TROOPER_STORMTROOPER) {
                /* note: the code has another way here, behind an if (1): the same three calls once a second,
                   timed with TargetTimer */
                if (trooper->AnimFrame > 1) {
                    stormtrooper_UpdateTarget(trooper, dt);
                    stormtrooper_AimGun(trooper, dt);
                    stormtrooper_CheckFireCone(trooper, dt);
                }
            }
            break;

        case TROOPER_STATE_STOPPING:
            trooper->AnimFrame = (short)tex_anim_GetFrame(worldobjects_tex_anims[STORMTROOPER_RUN_ANIM]);
            if (trooper->AnimFrame == 0) {
                stormtrooper_SwitchInst(trooper, false);
                trooper->State = TROOPER_STATE_SHOOTING;
                trooper->ShotDone = false;
            } else {
                trigger_UpdateSpheres(&trooper->common, dt, trooper->l3dParam->Spheres);
                ai_movement_Update(trooper->ai, dt);
            }
            break;

        case TROOPER_STATE_SHOOTING:
            trooper->AnimFrame = (short)tex_anim_GetFrame(worldobjects_tex_anims[STORMTROOPER_SHOOT_ANIM]);
            if (trooper->AnimFrame == 0 && trooper->ShotDone == true) {
                stormtrooper_SwitchInst(trooper, true);
                trooper->State = TROOPER_STATE_RUNNING;
            } else if (trooper->AnimFrame == STORMTROOPER_SHOOT_FRAME) {
                /* note: in every update that finds the animation at this frame, not in the first alone */
                stormtrooper_UpdateGuns(trooper, dt);
                trooper->ShotDone = true;
            }
            break;

        case TROOPER_STATE_KILLED:
            explosions_CreateExplosion(&trooper->common.pos, trooper->radius * 3.0f);
            stormtrooper_PlayDeathSound(trooper);
            message_DeleteObject(obj->id);
            return 1;
        }

        if (trooper->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&trooper->common)) {
            trooper->OutOfRangeCount = 0;
        } else {
            trooper->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (trooper->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(trooper->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        obj_common_MakeMatrix(&trooper->inst->parts[0].matrix, &trooper->common, trooper->scale);
        object_DrawInstance(draw->view, trooper->inst, &trooper->common.pos, trooper->radius);
        if (trooper->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &trooper->common, trooper->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(trooper->ai) > 0) {
            stormtrooper_PlayHitSound(trooper);
            if (ai_GetSide(trooper->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(trooper->ai, hit->Damage) <= 0) {
                trooper->State = TROOPER_STATE_KILLED;
                message_LeaveGroup(trooper->hit_node, obj);
                message_LeaveGroup(trooper->radar_node, obj);
                message_LeaveGroup(trooper->side_node, obj);
                if (trooper->class5_node != NODE_NIL) {
                    message_LeaveGroup(trooper->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    trooper->l3dParam->DestroyEvent.SetFlag, trooper->l3dParam->DestroyEvent.SetFlag_to,
                    trooper->l3dParam->DestroyEvent.ModCount, trooper->l3dParam->DestroyEvent.ModAmount,
                    trooper->l3dParam->DestroyEvent_ModCount2, trooper->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(trooper->ai);
                ai_MakeUntargetable(obj);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_AI_EVENT: {
        AI_EVENT_MSG *event;

        event = data;
        switch (event->Type) {
        case AI_EVENT_START_WAIT:
            ai_movement_SetWait(trooper->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(trooper->ai) > 0) {
                message_LeaveGroup(trooper->radar_node, obj);
                trooper->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(trooper->side_node, obj);
                trooper->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (trooper->class5_node != NODE_NIL) {
                    message_LeaveGroup(trooper->class5_node, obj);
                    if (trooper->l3dParam->Class5Target != 0) {
                        trooper->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(trooper->ai, event->Kind.Data[0]);
            }
            break;

        case AI_EVENT_CRUSHED:
            /* note: the health stays as it is, so MSG_DELETE does not take a living trooper for killed,
               and ai_CountKill is not called */
            stormtrooper_PlayDeathSound(trooper);
            worldobjects_SetFlagAndModCounters(
                trooper->l3dParam->DestroyEvent.SetFlag, trooper->l3dParam->DestroyEvent.SetFlag_to,
                trooper->l3dParam->DestroyEvent.ModCount, trooper->l3dParam->DestroyEvent.ModAmount,
                trooper->l3dParam->DestroyEvent_ModCount2, trooper->l3dParam->DestroyEvent_ModAmount2);
            shadows_CreateMark(&trooper->common, TROOPER_SHADOW_SIZE * trooper->scale,
                               TROOPER_SHADOW_SIZE * trooper->scale, SHADOW_TYPE_MARK);
            message_DeleteObject(obj->id);
            return 1;
        }
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}

/* Sets up the AI that ai_sys_Create has made for a trooper, from its level record and Type, which have to
   be set: state, speeds, health and side, and for a stormtrooper the targeting and gun 0. vars and data
   are not read. */
void __cdecl stormtrooper_InitAI(message_obj *obj, void *vars, void *data)
{
    TROOPER_OBJECT_VARS *trooper;

    trooper = obj->data;
    trooper->State = TROOPER_STATE_START;
    trooper->MoveSpeed = trooper->l3dParam->MoveSpeed;
    if (!(trooper->MoveSpeed > 0.0f)) {
        _assert("trooper->MoveSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\StormTrooper.c", 154);
    }
    trooper->TrackingSpeed = 10.0f;
    ai_SetupHealth(trooper->ai, trooper->l3dParam->Health, trooper->l3dParam);
    ai_SetSide(trooper->ai, trooper->l3dParam->Side);
    if (trooper->Type == TROOPER_STORMTROOPER) {
        ai_SetupTargeting(trooper->ai, trooper->l3dParam->ViewAngle[game_difficulty],
                          trooper->l3dParam->ViewRange[game_difficulty], trooper->l3dParam->FireAngle[game_difficulty],
                          trooper->l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(trooper->ai, 1.0f, 0.0f, 1.0f, 0.0f, stormtrooper_FireGun, 0, TROOPER_SHOT_SPEED,
                    TROOPER_GUN_RANGE, 0.0f);
    }
}

/* Plays the sound of a trooper's death at its position. */
void __cdecl stormtrooper_PlayDeathSound(TROOPER_OBJECT_VARS *trooper)
{
    sndAddEmitter(NULL, &trooper->common.pos.x, &trooper->common.vel.x, 24.0f, 0.5f, 0, FX_TROOPER_DEATH, 120, 60);
}

/* Plays the sound of a hit on a trooper at its position. */
void __cdecl stormtrooper_PlayHitSound(TROOPER_OBJECT_VARS *trooper)
{
    sndAddEmitter(NULL, &trooper->common.pos.x, &trooper->common.vel.x, 24.0f, 0.5f, 0, FX_IMPACT, 120, 60);
}

/* The fire function of a stormtrooper's gun: from a point above its position, by 2.4 times its scale,
   fires at the AI's target, which it has to have, turned toward it by at most 45 degrees. Nothing is fired
   when the line of fire is not clear. shot is not read. Returns 0, which keeps the gun working. */
int __cdecl stormtrooper_FireGun(message_obj *obj, int shot)
{
    TROOPER_OBJECT_VARS *trooper;
    obj_common muzzle;
    float block_dist;

    trooper = obj->data;
    muzzle = trooper->common;
    muzzle.pos.y -= 2.4f * trooper->scale;
    ai_TurnToTarget(trooper->ai, &muzzle, TROOPER_SHOT_SPEED, 45.0f);
    if (ai_IsLineOfFireClear(trooper->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(trooper->ai, 6, &muzzle, &stormtrooper_shot_scale, 1, TROOPER_SHOT_SPEED, block_dist);
        sndAddEmitter(NULL, &trooper->common.pos.x, &trooper->common.vel.x, 12.0f, 0.8f, 0, FX_BLASTER, 110, 40);
    }
    return 0;
}

/* Runs the search for a target of the level record's TargetClass, and sets the state to running when it
   links one, which it is already where the handler calls this. */
void __cdecl stormtrooper_UpdateTarget(TROOPER_OBJECT_VARS *trooper, float dt)
{
    bool found;

    found = ai_UpdateTarget(trooper->ai, trooper->l3dParam->TargetClass, TARGET_CLASS_NONE, dt);
    if (!found) {
        return;
    }
    trooper->State = TROOPER_STATE_RUNNING;
}

/* Runs gun 0 for dt seconds if the AI has a target in its fire cone. The gun is set up anew each time and
   so is ready: every such call comes to stormtrooper_FireGun. */
void __cdecl stormtrooper_UpdateGuns(TROOPER_OBJECT_VARS *trooper, float dt)
{
    if (ai_HasTarget(trooper->ai) == true && ai_IsTargetInFireCone(trooper->ai) == true) {
        ai_SetupGun(trooper->ai, 1.0f, 0.0f, 1.0f, 0.0f, stormtrooper_FireGun, 0, TROOPER_SHOT_SPEED,
                    TROOPER_GUN_RANGE, 0.0f);
        ai_UpdateGun(trooper->ai, dt, 0, 0);
    }
}

/* Has a stormtrooper stop to shoot if its target is in the fire cone along the aim: the trooper's dir and
   down turned by Pitch and Yaw, which they are for the test only. dt is not read. */
void __cdecl stormtrooper_CheckFireCone(TROOPER_OBJECT_VARS *trooper, float dt)
{
    if (ai_HasTarget(trooper->ai) == true) {
        obj_common saved;
        hal_matrix aim_mtx;

        saved = trooper->common;
        /* note: turns about the world's axes, while stormtrooper_AimGun measures both angles in the
           trooper's own frame. For a trooper that stands upright Yaw comes to the same, but Pitch only where
           it faces along +z; one that faces along -z is pitched the other way */
        hal_mtx_SetRotateX(&aim_mtx, trooper->Pitch);
        hal_mtx_RotateY(&aim_mtx, trooper->Yaw);
        hal_mtx_TransformPoint(&aim_mtx, &saved.dir, &trooper->common.dir);
        hal_mtx_TransformPoint(&aim_mtx, &saved.down, &trooper->common.down);
        if (ai_IsTargetInFireCone(trooper->ai) == true) {
            /* note: the code has another way here, behind an if (1): stormtrooper_UpdateGuns at once, in the
               run, for which dt was passed */
            trooper->State = TROOPER_STATE_STOPPING;
        }
        trooper->common = saved;
    }
}

/* Turns the aim, Yaw and Pitch in the trooper's own frame, toward the AI's target, by at most
   TrackingSpeed degrees in a thirtieth of a second. Without a target in the view cone it turns back to
   straight ahead. An angle of a thousandth of a degree or less is left. */
void __cdecl stormtrooper_AimGun(TROOPER_OBJECT_VARS *trooper, float dt)
{
    if (ai_HasTarget(trooper->ai) == true && ai_IsTargetInView(trooper->ai) == true) {
        obj_common target_buf;
        obj_common *target;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_quat rot;
        hal_vec3 aim_dir;    /* first the target's place in the trooper's frame */
        hal_vec3 target_dir; /* then the new aim */
        hal_vec3 axis;       /* then the new aim's parts for the two angles */
        float angle;

        target = ai_GetTargetCommon(trooper->ai, &target_buf);
        obj_common_MakeMatrix(&mtx, &trooper->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &target->pos, &aim_dir);
        hal_vec_NormalizeCopy(&target_dir, &aim_dir);
        hal_mtx_SetRotateX(&mtx, trooper->Pitch);
        hal_mtx_RotateY(&mtx, trooper->Yaw);
        hal_mtx_TransformPoint(&mtx, &stormtrooper_forward, &aim_dir);
        angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (dt * 30.0f * trooper->TrackingSpeed < angle) {
                angle = dt * 30.0f * trooper->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &aim_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &aim_dir, &target_dir);
            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = stormtrooper_GetYaw(&stormtrooper_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            trooper->Yaw = angle;
            trooper->Pitch = stormtrooper_GetPitch(&stormtrooper_forward, &axis);
        }
    } else {
        hal_matrix mtx;
        hal_quat rot;
        hal_vec3 aim_dir;
        hal_vec3 new_dir;
        hal_vec3 axis; /* then the new aim's parts for the two angles */
        float angle;

        hal_mtx_SetRotateX(&mtx, trooper->Pitch);
        hal_mtx_RotateY(&mtx, trooper->Yaw);
        hal_mtx_TransformPoint(&mtx, &stormtrooper_forward, &aim_dir);
        angle = hal_Acos(hal_vec_Dot(&stormtrooper_forward, &aim_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (dt * 30.0f * trooper->TrackingSpeed < angle) {
                angle = dt * 30.0f * trooper->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &aim_dir, &stormtrooper_forward);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &aim_dir, &new_dir);
            axis.x = new_dir.x;
            axis.y = 0.0f;
            axis.z = new_dir.z;
            angle = stormtrooper_GetYaw(&stormtrooper_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &new_dir, &axis);
            axis.x = 0.0f;
            trooper->Yaw = angle;
            trooper->Pitch = stormtrooper_GetPitch(&stormtrooper_forward, &axis);
        }
    }
}

/* Returns the angle between ref and dir in degrees, negative when the cross product of the two, taken
   without their y, points to negative y. Neither may have a length of 0. */
float __cdecl stormtrooper_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float ref_len;
    float angle;
    hal_vec3 flat_ref;
    hal_vec3 flat_dir;
    hal_vec3 cross;

    dot = hal_vec_Dot(ref, dir);
    ref_len = hal_vec_Length(ref);
    angle = dot / (hal_vec_Length(dir) * ref_len);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    flat_ref = *ref;
    flat_ref.y = 0.0f;
    flat_dir = *dir;
    flat_dir.y = 0.0f;
    hal_vec_Cross(&cross, &flat_ref, &flat_dir);
    return cross.y < 0.0f ? -angle : angle;
}

/* Returns the angle between ref and dir in degrees, negative when dir's y is above 0. Neither may have a
   length of 0. */
float __cdecl stormtrooper_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float ref_len;
    float angle;

    dot = hal_vec_Dot(ref, dir);
    ref_len = hal_vec_Length(ref);
    angle = dot / (hal_vec_Length(dir) * ref_len);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    return dir->y > 0.0f ? -angle : angle;
}

/* Replaces a stormtrooper's instance, and that of its message object, by one of the running model or, with
   running 0, of the shooting model. */
void __cdecl stormtrooper_SwitchInst(TROOPER_OBJECT_VARS *trooper, int running)
{
    message_obj *obj;

    object_FreeInstance(trooper->inst);
    trooper->inst = object_CreateInstance(running != 0 ? "gt_strun" : "gt_stsht");
    if (trooper->inst == NULL) {
        _assert("trooper->inst", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\StormTrooper.c", 427);
    }
    obj = message_GetObject(trooper->ai->Common_MyID);
    obj->inst = trooper->inst;
    obj_common_MakeMatrix(&trooper->inst->parts[0].matrix, &trooper->common, trooper->scale);
}
