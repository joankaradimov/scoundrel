#include "rs3d_decls.h"

/* atst.c: the AT-ST, the two-legged walker, as an object of a level; the one the player walks in with a
   cheat is in rsmath.c. It follows a spline, stops and starts again with the waits of the spline, turns its
   body to its AI's target and fires its two guns in turn. When its health is used up it explodes, and its
   level record says whether the wreck's model stays in its place, a mark on the ground, or nothing. One
   whose record has no health left for the difficulty is the wreck from the start: damage counts in the
   record itself, so a walker destroyed earlier, whose wreck went out of range, comes back as its wreck. */

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* worldobjects_CreateClone made it for an object generator */
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* messages */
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
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for a clone; data: OBJGEN_NEW_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_SPEED_CHANGED
#define AI_EVENT_SPEED_CHANGED 2 /* Kind.Speed */
#endif
#ifndef AI_EVENT_WAIT_OVER
#define AI_EVENT_WAIT_OVER 3 /* no data */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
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
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3 /* the category of a level record */
#endif

/* AI_VARS.MoveFlags */
#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1 /* sends the object AI_EVENT_SPEED_CHANGED while its speed eases */
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2 /* sends the object AI_EVENT_WAIT_OVER */
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif

/* hob_tnode.flags */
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

/* ATST_OBJECT_VARS.State */
#ifndef ATST_STATE_START
#define ATST_STATE_START 0 /* until the first update */
#endif
#ifndef ATST_STATE_ACTIVE
#define ATST_STATE_ACTIVE 1
#endif
#ifndef ATST_STATE_DESTROYED
#define ATST_STATE_DESTROYED 2 /* shown by the wreck's model */
#endif
#ifndef ATST_STATE_REMOVE
#define ATST_STATE_REMOVE 3 /* destroyed, and deleted by the next update */
#endif

/* ATST_OBJECT_VARS.AnimationData, AnimationIndex */
#ifndef ANIM_TYPE_WALK
#define ANIM_TYPE_WALK 0
#endif
#ifndef ANIM_TYPE_START
#define ANIM_TYPE_START 1 /* from standing to walking */
#endif
#ifndef ANIM_TYPE_STOP
#define ANIM_TYPE_STOP 2 /* from walking to standing */
#endif

/* ATST_OBJECT_VARS.AnimationRequest: the animation atst_ChangeAnimation is to change to */
#ifndef ANIM_REQUEST_NONE
#define ANIM_REQUEST_NONE 0
#endif
#ifndef ANIM_REQUEST_STOP
#define ANIM_REQUEST_STOP 1
#endif
#ifndef ANIM_REQUEST_START
#define ANIM_REQUEST_START 2
#endif
#ifndef ANIM_REQUEST_WALK
#define ANIM_REQUEST_WALK 3
#endif

/* The animations' cycles for each unit the walker moves, at a scale of 1. */
#ifndef WALK_CYCLES_PER_UNIT
#define WALK_CYCLES_PER_UNIT 0.5f
#endif
#ifndef START_CYCLES_PER_UNIT
#define START_CYCLES_PER_UNIT 1.6818181f
#endif
#ifndef STOP_CYCLES_PER_UNIT
#define STOP_CYCLES_PER_UNIT 0.35576922f
#endif

/* l3d_atst.RemoveOnDeath; with any other value nothing stays behind */
#ifndef ON_DEATH_LEAVE_WRECK
#define ON_DEATH_LEAVE_WRECK 0
#endif
#ifndef ON_DEATH_LEAVE_MARK
#define ON_DEATH_LEAVE_MARK 1 /* a mark on the ground */
#endif

/* kinds of shock wave */
#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000
#endif

#ifndef SHADOW_TYPE_ATST
#define SHADOW_TYPE_ATST 10
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif

#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif

/* sound effects */
#ifndef FX_ATST_STEP_A
#define FX_ATST_STEP_A 0x5
#endif
#ifndef FX_ATST_STEP_B
#define FX_ATST_STEP_B 0x6
#endif
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs; a hit on the AT-ST plays it too */
#endif
#ifndef FX_WALKER_MOTOR
#define FX_WALKER_MOTOR 0x49 /* turns the AT-AT's head and the AT-ST's body */
#endif
#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x1
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x2
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x4
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* the speed the walker's shots fly at */
#ifndef ATST_LASER_SPEED
#define ATST_LASER_SPEED 10.0f
#endif

/* RecoilTime at which the guns are all the way back; at 1 they are in place again */
#ifndef RECOIL_BACK_TIME
#define RECOIL_BACK_TIME 0.2f
#endif

/* What atst_AimBody holds the yaw and the pitch of an aimed body to, in degrees either way. The yaw,
   an angle of atst_GetYaw, never gets that far. */
#ifndef MAX_BODY_YAW
#define MAX_BODY_YAW 360.0f
#endif
#ifndef MAX_BODY_PITCH
#define MAX_BODY_PITCH 20.0f
#endif

/* A random number from -range up to range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* The message handler of an AT-ST, the two-legged walker; obj->data has to be memory for an
   ATST_OBJECT_VARS. Always returns 1.
   - MSG_NEW sets the walker up from its level record, whose address it keeps; MSG_NEW_CLONE does so
     for an object generator, on the spline the generator sends it to, or at the origin when AppearObj
     is no spline. With no health left in the record for the difficulty it is the wreck.
   - MSG_DELETE gives back what the walker holds, and its level record.
   - MSG_UPDATE walks, aims and fires, unless the walker is destroyed. One on the map grid that is out
     of range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row is deleted, and so is one that
     atst_Explode left in ATST_STATE_REMOVE.
   - MSG_DAMAGE takes the damage off the health, if there is any left, and deletes the shot in any
     case. When that uses the health up the walker explodes and leaves the groups of the radar and of
     the target classes, and the flag and the counters of its DestroyEvent change.
   - MSG_AI_EVENT stops the walker for a wait, starts it again, fits the animation to a new speed, or
     changes the side. */
int __cdecl atst_Handler(message_obj *obj, ushort msg, void *data)
{
    ATST_OBJECT_VARS *atst;

    atst = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_atst *l3dParam;
        OBJGEN_NEW_MSG *genMsg;
        char *spline_name;
        int health;
        char *model;
        float inv_scale;

        l3dParam = data;
        genMsg = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(ATST_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(ATST_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 790);
        }
        obj->flags |= OBJ_NO_AUTO_AIM;
        if (!(obj->flags & OBJ_CLONE)) {
            atst->l3dParam = l3dParam;
            atst->common.pos.x = l3dParam->position.x;
            atst->common.pos.y = l3dParam->position.y;
            atst->common.pos.z = l3dParam->position.z;
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            l3dParam = genMsg->l3dCloneParam;
            atst->l3dParam = l3dParam;
            switch (genMsg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                atst->common.pos = *genMsg->AppearPos;
                spline_name = genMsg->AppearName;
                break;
            default:
                atst->common.pos.x = 0.0f;
                atst->common.pos.y = 0.0f;
                atst->common.pos.z = 0.0f;
                spline_name = "-";
                break;
            }
        }
        health = atst->l3dParam->Health[game_difficulty];
        model = health > 0 ? "atst" : "atstdest";
        atst->inst = object_CreateInstance(model);
        if (atst->inst == NULL) {
            _assert("atst->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 825);
        }
        atst->inst->lod_dists = atst_lod_dists;
        obj_common_SetAngles(&atst->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        atst->common.vel.x = atst->common.vel.y = atst->common.vel.z = 0.0f;
        inv_scale = 1.0f / atst->inst->obj->scale;
        atst->scale = inv_scale * l3dParam->scaling.x;
        atst->muzzle_y = atst->scale / 0.25f * -0.520477f;
        hal_mtx_SetScale(&atst->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&atst->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&atst->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&atst->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&atst->inst->parts[0].matrix, atst->common.pos.x, atst->common.pos.y,
                          atst->common.pos.z);
        obj->common = &atst->common;
        obj->inst = atst->inst;

        if (health > 0) {
            hal_vec3 offset;

            atst->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            atst->radar_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                obj);
            atst->tnode_Body = object_FindTNode(atst->inst, "atst_hed", &atst->body_node);
            if (atst->tnode_Body == NULL) {
                _assert("atst->tnode_Body != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 853);
            }
            atst->tnode_Guns = object_FindTNode(atst->inst, "atst_chn", &atst->guns_node);
            if (atst->tnode_Guns == NULL) {
                _assert("atst->tnode_Guns != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 855);
            }
            atst->side_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
            if (l3dParam->Class5Target != 0) {
                atst->class5_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
            } else {
                atst->class5_node = NODE_NIL;
            }
            /* what homing missiles lock on to in the place of the walker, which OBJ_NO_AUTO_AIM takes out of
               their search: a point above its place */
            offset.x = 0.0f * atst->scale;
            offset.y = -1.8f * atst->scale;
            offset.z = 0.0f * atst->scale;
            atst->attached_id = message_CreateAttachedPoint(obj->id, &offset);
        } else {
            message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
            atst->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            atst->attached_id = NODE_NIL;
        }

        atst->radius = atst->inst->obj->radius * atst->scale;
        atst->BodyYaw = 0.0f;
        atst->BodyPitch = 0.0f;
        atst->updates_out_of_range = 0;
        atst->snd_on = 0;
        atst->shadow = shadows_Create(0.7f * atst->scale, 0.9f * atst->scale, SHADOW_TYPE_ATST);
        atst->shadow->fade_dist = 1.0f;
        atst->shadow->dir_offset = -0.65f * atst->scale;
        atst->shadow->light_shift = 0.0f;
        atst->shadow->opacity = 0.6f;
        ai_sys_Create(&atst->ai, 0, obj, atst_InitAI, msg == MSG_NEW ? NULL : genMsg);

        if (health > 0) {
            if (*spline_name != '-') {
                l3d_spline *Spline;

                Spline = l3d_Find(spline_name);
                if (Spline == NULL) {
                    _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 903);
                }
                ai_movement_StartSpline(atst->ai, Spline, atst->l3dParam->SplineSpeed,
                                        atst->l3dParam->SplineStartTime, atst->l3dParam->SplineOffset,
                                        atst->l3dParam->SplineOffsetAngle, 0.0f);
                ai_movement_SetFlags(atst->ai,
                                     MOVE_FLAG_SEND_SPEED | MOVE_FLAG_SEND_WAIT_OVER | MOVE_FLAG_ON_GROUND, 0);
            }
            atst->AnimationIndex = ANIM_TYPE_WALK;
            atst->AnimationRate = WALK_CYCLES_PER_UNIT / atst->scale;
            atst->step_phase = 0.0f;
            atst->next_step_phase = atst_step_times_0[0];
            atst->step_index = 0;
            atst->AnimationRequest = ANIM_REQUEST_NONE;
            atst->AnimationData[ANIM_TYPE_WALK] = anim_Load("imp_stuff/atst_walk");
            if (atst->AnimationData[ANIM_TYPE_WALK] == NULL) {
                _assert("atst->AnimationData[ANIM_TYPE_WALK] != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 918);
            }
            atst->AnimationData[ANIM_TYPE_START] = anim_Load("imp_stuff/atst_start");
            if (atst->AnimationData[ANIM_TYPE_START] == NULL) {
                _assert("atst->AnimationData[ANIM_TYPE_START] != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 920);
            }
            atst->AnimationData[ANIM_TYPE_STOP] = anim_Load("imp_stuff/atst_stop");
            if (atst->AnimationData[ANIM_TYPE_STOP] == NULL) {
                _assert("atst->AnimationData[ANIM_TYPE_STOP] != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 922);
            }
            atst->AnimationObjectHandle =
                hal_anim_Attach(atst->inst->parts[0].child, atst->AnimationData[atst->AnimationIndex]);
            if (atst->AnimationObjectHandle == 0) {
                _assert("atst->AnimationObjectHandle != 0",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 924);
            }
            atst->AnimationHandle = hal_anim_Start(atst->AnimationObjectHandle, 0);
            if (atst->AnimationHandle == 0) {
                _assert("atst->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c",
                        926);
            }
            atst->AnimationPhase = (float)fabs(RANDOM_PLUS_MINUS(1.0f));
            if (atst->l3dParam->SplineSpeed == 0.0f) {
                _assert("atst->l3dParam->SplineSpeed != 0.0f",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 928);
            }
            atst->AnimationDuration = 1.0f / (atst->l3dParam->SplineSpeed * atst->AnimationRate);
            hal_anim_SetDuration(atst->AnimationObjectHandle, atst->AnimationDuration);
            hal_anim_SetTime(atst->AnimationObjectHandle, 0.0f);
        } else {
            atst->AnimationData[ANIM_TYPE_WALK] = atst->AnimationData[ANIM_TYPE_START] =
                atst->AnimationData[ANIM_TYPE_STOP] = NULL;
        }
        break;
    }

    case MSG_DELETE:
        if (atst->AnimationData[ANIM_TYPE_WALK] != NULL) {
            atst->AnimationData[ANIM_TYPE_WALK] = NULL;
            hal_anim_Stop(atst->AnimationHandle);
            hal_anim_Free(atst->AnimationObjectHandle);
        }
        atst_StopBodySound(atst);
        if (atst->shadow != NULL) {
            gsys_free(atst->shadow);
        }
        if (atst->attached_id != NODE_NIL) {
            message_DeleteObject(atst->attached_id);
            atst->attached_id = NODE_NIL;
        }
        /* note: a placed walker's record goes back on the map grid by RemoveOnDeath alone, not by its health:
           with ON_DEATH_LEAVE_WRECK the walker or its wreck comes back when it is in range again, with any
           other value even a walker that is deleted alive, for being out of range, never does. DestroyEvent
           starts with its counter, where ai_ReleaseL3DParam takes a flag */
        if (!(obj->flags & OBJ_CLONE)) {
            ai_ReleaseL3DParam(atst->ai, atst->l3dParam->RemoveOnDeath != ON_DEATH_LEAVE_WRECK,
                               (l3d_object *)atst->l3dParam, false, &atst->l3dParam->DestroyEvent);
        } else {
            l3d_atst *l3dParam;

            l3dParam = atst->l3dParam;
            ai_ReleaseL3DParam(atst->ai, ai_GetHealth(atst->ai) <= 0, (l3d_object *)l3dParam, false,
                               &l3dParam->DestroyEvent);
        }
        ai_sys_Destroy(&atst->ai);
        object_FreeInstance(atst->inst);
        break;

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        atst_UpdateRecoil(atst, dt * 4.0f);
        switch (atst->State) {
        case ATST_STATE_START:
            atst->State = ATST_STATE_ACTIVE;
            /* fall through */
        case ATST_STATE_ACTIVE:
            switch (atst->AnimationIndex) {
            case ANIM_TYPE_WALK:
                trigger_UpdateSpheres(&atst->common, dt, atst->l3dParam->Spheres);
                ai_movement_Update(atst->ai, dt);
                atst->AnimationPhase += dt / atst->AnimationDuration;
                if (atst->AnimationPhase > 1.0f) {
                    atst->AnimationPhase -= 1.0f;
                    if (atst->AnimationRequest != ANIM_REQUEST_NONE) {
                        atst_ChangeAnimation(atst);
                    }
                }
                atst_UpdateSteps(atst, dt, false);
                break;
            case ANIM_TYPE_START:
                trigger_UpdateSpheres(&atst->common, dt, atst->l3dParam->Spheres);
                ai_movement_Update(atst->ai, dt);
                atst->AnimationPhase += dt / atst->AnimationDuration;
                if (atst->AnimationPhase > 1.0f) {
                    atst->AnimationPhase -= 1.0f;
                    /* note: this drops a request that came while the walker was starting */
                    atst->AnimationRequest = ANIM_REQUEST_WALK;
                    atst_ChangeAnimation(atst);
                }
                atst_UpdateSteps(atst, dt, false);
                break;
            case ANIM_TYPE_STOP:
                if (atst->AnimationPhase < 1.0f) {
                    atst->AnimationPhase += dt / atst->AnimationDuration;
                    if (atst->AnimationPhase >= 1.0f) {
                        atst->AnimationPhase = 1.0f;
                        ai_movement_SetWait(atst->ai, atst->wait_time, atst->wait_flag,
                                            atst->wait_flag_value, atst->wait_counter, atst->wait_count);
                    } else if (atst->AnimationPhase < 0.25f) {
                        /* it still moves over the first quarter of the animation */
                        trigger_UpdateSpheres(&atst->common, dt, atst->l3dParam->Spheres);
                        ai_movement_Update(atst->ai, dt);
                        atst_UpdateSteps(atst, dt, false);
                    }
                } else {
                    ai_movement_Update(atst->ai, dt);
                    if (atst->AnimationRequest != ANIM_REQUEST_NONE) {
                        atst_ChangeAnimation(atst);
                    }
                }
                break;
            }
            hal_anim_SetTime(atst->AnimationObjectHandle, atst->AnimationPhase * atst->AnimationDuration);
            atst_UpdateTarget(atst, dt);
            atst_AimBody(atst, dt);
            if (atst_IsTargetInGunCone(atst) == true) {
                ai_UpdateGun(atst->ai, dt, 0, 0);
            }
            break;
        case ATST_STATE_REMOVE:
            message_DeleteObject(obj->id);
            return 1;
        }

        if (atst->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&atst->common) != 0) {
            atst->updates_out_of_range = 0;
        } else {
            atst->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (atst->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(atst->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (object_IsInstanceVisible(draw->view, atst->inst, &atst->common.pos, atst->radius) != 0) {
            if (atst->State != ATST_STATE_DESTROYED) {
                hal_vec3 back_pos;
                hal_vec3 cam_pos;
                hal_vec3 ray;
                hal_matrix *mtx;
                hob_tnode *node;
                hal_matrix body_rot;
                hal_matrix body_mtx;

                /* the animation moves the model only while no ground lies between the camera and a point
                   above the walker, a little behind it */
                back_pos.x = atst->common.pos.x - atst->common.dir.x * atst->scale * 0.3f;
                back_pos.y = atst->common.pos.y - atst->scale * 2.6f;
                back_pos.z = atst->common.pos.z - atst->common.dir.z * atst->scale * 0.3f;
                mtx = &viewports[0].cam->matrix;
                cam_pos.x = mtx->pos[0];
                cam_pos.y = mtx->pos[1];
                cam_pos.z = mtx->pos[2];
                ray.x = back_pos.x - cam_pos.x;
                ray.y = back_pos.y - cam_pos.y;
                ray.z = back_pos.z - cam_pos.z;
                if (hmap_CastRay(&cam_pos, &ray, &hmap_reserved, NULL) == 0) {
                    hal_anim_UpdateMatrices(atst->AnimationObjectHandle);
                }

                /* note: the turn goes onto what the part's matrix holds. When hal_anim_UpdateMatrices
                   was not called, that is the last drawn frame's, which has a turn already. */
                mtx = &atst->tnode_Body->matrix;
                node = atst->body_node;
                hal_mtx_SetRotateX(&body_rot, -atst->BodyPitch);
                hal_mtx_RotateY(&body_rot, atst->BodyYaw);
                gsys_memcpy(&body_mtx, mtx, sizeof(hal_matrix));
                hal_mtx_Multiply(&body_mtx, &body_rot, mtx);

                mtx = &atst->tnode_Guns->matrix;
                node = atst->guns_node;
                hal_mtx_SetIdentity(mtx);
                if (node->flags & HOB_TNODE_PIVOT) {
                    hal_mtx_Translate(mtx, -node->pivot.x, -node->pivot.y, -node->pivot.z);
                }
                if (node->flags & HOB_TNODE_SCALE) {
                    hal_mtx_Scale(mtx, node->scale.x, node->scale.y, node->scale.z);
                }
                if (node->flags & HOB_TNODE_ROTATION) {
                    hal_mtx_RotateQuat(mtx, &node->rot);
                }
                hal_mtx_Translate(mtx, 0.0f, 0.0f, atst->RecoilAmount * 8.0f);
                if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                                      node->offset.z + node->pivot.z);
                } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x, node->offset.y, node->offset.z);
                } else if (node->flags & HOB_TNODE_PIVOT) {
                    hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);
                }
            }
            if (atst->snd_on) {
                sndUpdateEmitter(&atst->loop_snd, &atst->common.pos.x, &atst->common.vel.x, 100);
            }
            obj_common_MakeMatrix(&atst->inst->parts[0].matrix, &atst->common, atst->scale);
            object_DrawInstance(draw->view, atst->inst, &atst->common.pos, atst->radius);
        } else {
            if (atst->snd_on) {
                sndUpdateEmitter(&atst->loop_snd, &atst->common.pos.x, &atst->common.vel.x, 100);
            }
            object_FreeBoundSphereSlot(atst->inst);
            obj_common_MakeMatrix(&atst->inst->parts[0].matrix, &atst->common, atst->scale);
        }
        if (atst->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &atst->common, atst->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (atst->State == ATST_STATE_DESTROYED) {
            if (hit->Hit != NULL) {
                float size;

                /* note: the state is ATST_STATE_DESTROYED here, so neither the 0.4 nor the sparks
                   are ever used */
                size = atst->State != ATST_STATE_DESTROYED ? 0.4f : 0.15f;
                if (hit->Weapon != WEAPON_ION) {
                    if (atst->State != ATST_STATE_DESTROYED) {
                        hal_vec3 hit_pos;

                        sfx_jens_GetPosInFront(hit->Hit, 0, &hit_pos, 0.2f);
                        sfx_jens_CreateSparks(&hit_pos, 0.05f, 0.2f);
                        explosions_CreateExplosion(&hit_pos, 0.2f);
                    } else {
                        explosions_CreateExplosion(&hit->Hit->pos, size);
                    }
                } else {
                    sfx_jens_CreateIonEffect(&hit->Hit->pos, NODE_NIL, size, false);
                }
            }
        } else {
            sfx_jens_CreateHitEffect(hit);
        }
        if (ai_GetHealth(atst->ai) > 0) {
            atst_PlayHitSound(atst);
            if (ai_GetSide(atst->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(atst->ai, hit->Damage) <= 0) {
                atst_Explode(atst);
                if (atst->shadow != NULL) {
                    gsys_free(atst->shadow);
                }
                atst->shadow = NULL;
                message_LeaveGroup(atst->radar_node, obj);
                message_LeaveGroup(atst->side_node, obj);
                if (atst->class5_node != NODE_NIL) {
                    message_LeaveGroup(atst->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    atst->l3dParam->DestroyEvent.SetFlag, atst->l3dParam->DestroyEvent.SetFlag_to,
                    atst->l3dParam->DestroyEvent.ModCount, atst->l3dParam->DestroyEvent.ModAmount,
                    atst->l3dParam->DestroyEvent_ModCount2, atst->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(atst->ai);
                ai_MakeUntargetable(obj);
                if (atst->attached_id != NODE_NIL) {
                    message_DeleteObject(atst->attached_id);
                    atst->attached_id = NODE_NIL;
                }
                atst_StopBodySound(atst);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_AI_EVENT: {
        AI_EVENT_MSG *ev;

        ev = data;
        switch (ev->Type) {
        case AI_EVENT_START_WAIT:
            /* the wait itself starts at the end of the stopping animation */
            atst->wait_flag = ev->Kind.Wait.Flag;
            atst->wait_flag_value = ev->Kind.Wait.FlagValue;
            atst->wait_counter = ev->Kind.Wait.Counter;
            atst->wait_count = ev->Kind.Wait.Count;
            atst->wait_time = ev->Kind.Wait.Time;
            atst->AnimationRequest = ANIM_REQUEST_STOP;
            break;
        case AI_EVENT_SPEED_CHANGED:
            if (ev->Kind.Speed.Now == 0.0f) {
                _assert("ev->Kind.Speed.Now != 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c",
                        1290);
            }
            atst->AnimationDuration = 1.0f / (ev->Kind.Speed.Now * atst->AnimationRate);
            hal_anim_SetDuration(atst->AnimationObjectHandle, atst->AnimationDuration);
            break;
        case AI_EVENT_WAIT_OVER:
            atst->AnimationRequest = ANIM_REQUEST_START;
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(atst->ai) > 0) {
                message_LeaveGroup(atst->radar_node, obj);
                atst->radar_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(atst->side_node, obj);
                atst->side_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (atst->class5_node != NODE_NIL) {
                    message_LeaveGroup(atst->class5_node, obj);
                    if (atst->l3dParam->Class5Target != 0) {
                        atst->class5_node = message_JoinGroup(
                            group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(atst->ai, ev->Kind.Data[0]);
            }
            break;
        }
        break;
    }

    case MSG_DAMAGE_REQUEST: {
        DAMAGE_REQUEST_MSG *request;

        request = data;
        ai_HandleDamageRequest(obj, request);
        break;
    }
    }
    return 1;
}

/* Sets up the AI of an AT-ST for ai_sys_Create from its level record: the health for the difficulty,
   and, unless that is used up, the targeting for the difficulty, the gun and the side. Without health
   the state is ATST_STATE_DESTROYED. The walker's l3dParam and ai have to be set. vars and data are
   not read. */
void __cdecl atst_InitAI(message_obj *obj, void *vars, void *data)
{
    ATST_OBJECT_VARS *atst;
    l3d_atst *l3dParam;

    atst = obj->data;
    l3dParam = atst->l3dParam;
    atst->RecoilTime = 1.0f;
    atst->RecoilAmount = 0.0f;
    if (ai_SetupHealth(atst->ai, l3dParam->Health, l3dParam) > 0) {
        atst->State = ATST_STATE_START;
        atst->field_0x7c = 0;
        atst->TrackingSpeed = l3dParam->TrackingSpeed[game_difficulty];
        if (atst->TrackingSpeed <= 0.0f) {
            _assert("atst->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 218);
        }
        ai_SetupTargeting(atst->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                          l3dParam->FireAngle[game_difficulty], l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(atst->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    atst_FireGun, 0, ATST_LASER_SPEED, 15.0f, 0.0f);
        ai_SetSide(atst->ai, l3dParam->Side);
    } else {
        atst->State = ATST_STATE_DESTROYED;
    }
}

/* Plays the sound of a hit at the walker. */
void __cdecl atst_PlayHitSound(ATST_OBJECT_VARS *atst)
{
    sndAddEmitter(NULL, &atst->common.pos.x, &atst->common.vel.x, 24.0f, 0.5f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
}

/* Stops the sound of the turning body, if it is on. */
void __cdecl atst_StopBodySound(ATST_OBJECT_VARS *atst)
{
    if (atst->snd_on == 1) {
        atst->snd_on = 0;
        sndRemoveEmitter(&atst->loop_snd);
    }
}

/* Moves the phase of the step sounds on by dt seconds and plays the next sound of the current
   animation when its time has come, at most one a call. Past the end of the animation it starts over,
   at the animation's own phase. With silent set no sound is played or passed over. */
void __cdecl atst_UpdateSteps(ATST_OBJECT_VARS *atst, float dt, bool silent)
{
    float *step_times;
    char *step_sounds;

    /* each table of times ends with 2.0, which no phase reaches */
    switch (atst->AnimationIndex) {
    case ANIM_TYPE_WALK:
        step_times = atst_step_times_0;
        step_sounds = atst_step_sounds_0;
        break;
    case ANIM_TYPE_START:
        step_times = atst_step_times_1;
        step_sounds = atst_step_sounds_1;
        break;
    case ANIM_TYPE_STOP:
        step_times = atst_step_times_2;
        step_sounds = atst_step_sounds_2;
        break;
    default:
        return;
    }
    atst->step_phase += dt / atst->AnimationDuration;
    if (atst->step_phase > 1.0f) {
        atst->step_phase = atst->AnimationPhase;
        atst->step_index = 0;
        atst->next_step_phase = step_times[atst->step_index];
    }
    if (!silent && atst->step_phase >= atst->next_step_phase) {
        if (step_sounds[atst->step_index++] == 0) {
            atst_PlayStepSoundA(atst);
        } else {
            atst_PlayStepSoundB(atst);
        }
        atst->next_step_phase = step_times[atst->step_index];
    }
}

/* Plays the step sound that the tables of step sounds have as 0. */
void __cdecl atst_PlayStepSoundA(ATST_OBJECT_VARS *atst)
{
    sndAddEmitter(NULL, &atst->common.pos.x, &atst->common.vel.x, 18.0f, 0.6f, 0, FX_ATST_STEP_A, 120, 50);
}

/* Plays the step sound that the tables of step sounds have as 1. */
void __cdecl atst_PlayStepSoundB(ATST_OBJECT_VARS *atst)
{
    sndAddEmitter(NULL, &atst->common.pos.x, &atst->common.vel.x, 16.0f, 0.5f, 0, FX_ATST_STEP_B, 120, 50);
}

/* The fire function of the walker's gun: fires a laser from the model's point "a" for shot 0, which
   also queues shot 1 a fifteenth of a second later and starts the recoil, and from point "b" for any
   other. Nothing is fired when something other than a target is in the way. The AI has to have a
   target when the level record's MaxTurn is not 0. Always returns 0. */
int __cdecl atst_FireGun(message_obj *obj, int shot)
{
    ATST_OBJECT_VARS *atst;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    atst = obj->data;
    if (shot == 0) {
        object_GetPoint(atst->inst, "a", 0, &muzzle, NULL, 0);
        ai_QueueGunShot(atst->ai, 0.06666667f, 0);
        atst->muzzle_y = muzzle.pos.y - atst->common.pos.y;
        atst->RecoilTime = 0.0f;
    } else {
        object_GetPoint(atst->inst, "b", 0, &muzzle, NULL, 0);
    }
    max_turn = atst->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(atst->ai, &muzzle, ATST_LASER_SPEED, max_turn);
    }
    ai_ApplySpread(atst->ai, &muzzle, false);
    if (ai_IsLineOfFireClear(atst->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(atst->ai, 3, &muzzle, &atst_shot_scale, 1, ATST_LASER_SPEED, block_dist);
        sndAddEmitter(NULL, &atst->common.pos.x, &atst->common.vel.x, 20.0f, 0.4f, 0, FX_VEHICLE_LASER, 120, 40);
    }
    return 0;
}

/* Has the AI look for a target of the level record's two classes; dt is the time step in seconds. A target
   found makes the walker ATST_STATE_ACTIVE, which it is already when atst_Handler calls this. */
void __cdecl atst_UpdateTarget(ATST_OBJECT_VARS *atst, float dt)
{
    bool found;

    found = ai_UpdateTarget(atst->ai, atst->l3dParam->TargetClass, atst->l3dParam->TargetClass2, dt);
    if (found) {
        atst->State = ATST_STATE_ACTIVE;
    }
}

/* Returns whether the walker has a target and it is in the AI's fire cone, taken along the direction
   the body is turned to. */
bool __cdecl atst_IsTargetInGunCone(ATST_OBJECT_VARS *atst)
{
    bool in_cone;
    obj_common saved;
    hal_matrix body_rot;

    in_cone = false;
    if (ai_HasTarget(atst->ai) == true) {
        /* the AI tests its cone along dir, which takes the body's direction for the call
           note: the turn is about the world's axes, not the walker's own */
        saved = atst->common;
        hal_mtx_SetRotateX(&body_rot, atst->BodyPitch);
        hal_mtx_RotateY(&body_rot, atst->BodyYaw);
        hal_mtx_TransformPoint(&body_rot, &saved.dir, &atst->common.dir);
        hal_mtx_TransformPoint(&body_rot, &saved.down, &atst->common.down);
        if (ai_IsTargetInFireCone(atst->ai) == true) {
            in_cone = true;
        }
        atst->common = saved;
    }
    return in_cone;
}

/* Turns the body toward the target, or back to straight ahead when there is none in view, by at most
   30 * TrackingSpeed degrees a second; dt is the time step in seconds. The body's sound starts when
   more than 5 degrees are left and stops when a thousandth of a degree or less is. */
void __cdecl atst_AimBody(ATST_OBJECT_VARS *atst, float dt)
{
    if (ai_HasTarget(atst->ai) == true && ai_IsTargetInView(atst->ai) == true) {
        obj_common target_buf;
        obj_common *target;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_vec3 cur_dir;    /* first the target's place seen from the guns' height */
        hal_vec3 target_dir; /* then the body's new direction */
        hal_vec3 axis;       /* then the new direction for each of the two angles */
        hal_quat rot;
        float angle;

        /* the target's direction from the height of the guns, in the walker's own frame */
        target = ai_GetTargetCommon(atst->ai, &target_buf);
        obj_common_MakeMatrix(&mtx, &atst->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &target->pos, &cur_dir);
        cur_dir.y -= atst->muzzle_y;
        hal_vec_NormalizeCopy(&target_dir, &cur_dir);

        hal_mtx_SetRotateX(&mtx, atst->BodyPitch);
        hal_mtx_RotateY(&mtx, atst->BodyYaw);
        hal_mtx_TransformPoint(&mtx, &atst_forward, &cur_dir);
        angle = hal_Acos(hal_vec_Dot(&cur_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (angle > 5.0f) {
                atst_StartBodySound(atst);
            }
            if (dt * 30.0f * atst->TrackingSpeed < angle) {
                angle = dt * 30.0f * atst->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &cur_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &cur_dir, &target_dir);

            /* the new direction's yaw, and its pitch with the yaw taken out */
            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = atst_GetYaw(&atst_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            atst->BodyYaw = angle;
            atst->BodyPitch = atst_GetPitch(&atst_forward, &axis);
            if (atst->BodyYaw > MAX_BODY_YAW) {
                atst->BodyYaw = MAX_BODY_YAW;
            } else if (atst->BodyYaw < -MAX_BODY_YAW) {
                atst->BodyYaw = -MAX_BODY_YAW;
            }
            if (atst->BodyPitch > MAX_BODY_PITCH) {
                atst->BodyPitch = MAX_BODY_PITCH;
            } else if (atst->BodyPitch < -MAX_BODY_PITCH) {
                atst->BodyPitch = -MAX_BODY_PITCH;
            }
        } else {
            atst_StopBodySound(atst);
        }
    } else {
        hal_matrix mtx;
        hal_vec3 cur_dir;
        hal_vec3 new_dir;
        hal_vec3 axis;
        hal_quat rot;
        float angle;

        hal_mtx_SetRotateX(&mtx, atst->BodyPitch);
        hal_mtx_RotateY(&mtx, atst->BodyYaw);
        hal_mtx_TransformPoint(&mtx, &atst_forward, &cur_dir);
        angle = hal_Acos(hal_vec_Dot(&atst_forward, &cur_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (angle > 5.0f) {
                atst_StartBodySound(atst);
            }
            if (dt * 30.0f * atst->TrackingSpeed < angle) {
                angle = dt * 30.0f * atst->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &cur_dir, &atst_forward);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &cur_dir, &new_dir);

            axis.x = new_dir.x;
            axis.y = 0.0f;
            axis.z = new_dir.z;
            angle = atst_GetYaw(&atst_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &new_dir, &axis);
            axis.x = 0.0f;
            atst->BodyYaw = angle;
            atst->BodyPitch = atst_GetPitch(&atst_forward, &axis);
        } else {
            atst_StopBodySound(atst);
        }
    }
}

/* Returns the angle between ref and dir in degrees, negative when the turn from ref to dir, seen in
   the XZ plane, has a cross product with a negative y. Neither vector may have the length 0. */
float __cdecl atst_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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
    if (cross.y < 0.0f) {
        return -angle;
    }
    return angle;
}

/* Returns the angle between ref and dir in degrees, negative when dir points down (its y is above 0).
   Neither vector may have the length 0. */
float __cdecl atst_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float ref_len;
    float angle;

    dot = hal_vec_Dot(ref, dir);
    ref_len = hal_vec_Length(ref);
    angle = dot / (hal_vec_Length(dir) * ref_len);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    if (dir->y > 0.0f) {
        return -angle;
    }
    return angle;
}

/* Starts the sound of the turning body, unless it is on. */
void __cdecl atst_StartBodySound(ATST_OBJECT_VARS *atst)
{
    if (atst->snd_on == 0) {
        atst->snd_on = 1;
        sndAddEmitterEx(&atst->loop_snd, &atst->common.pos.x, &atst->common.vel.x, 8.0f, 0.5f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_WALKER_MOTOR,
                        1, 110, 40);
    }
}

/* Blows the walker up, with an explosion, its light and sound, two shock waves, smoke and five to
   seven pieces of debris. With ON_DEATH_LEAVE_WRECK in the level record the wreck's model takes the
   walker's place and the state becomes ATST_STATE_DESTROYED; with any other value it becomes
   ATST_STATE_REMOVE, and ON_DEATH_LEAVE_MARK leaves a mark on the ground. */
void __cdecl atst_Explode(ATST_OBJECT_VARS *atst)
{
    hal_rgba color = {0x9c, 0x52, 0x10, 0xff};
    hal_vec3 pos;
    float shock_size;
    int count;
    int i;

    if (atst->AnimationData[ANIM_TYPE_WALK] != NULL) {
        atst->AnimationData[ANIM_TYPE_WALK] = NULL;
        hal_anim_Stop(atst->AnimationHandle);
        hal_anim_Free(atst->AnimationObjectHandle);
    }
    pos = atst->common.pos;
    if (atst->l3dParam->RemoveOnDeath == ON_DEATH_LEAVE_WRECK) {
        bound_GetWorldCenter(atst->inst, &pos);
    }
    shock_size = atst->scale * 2.0f;
    explosions_CreateExplosion(&pos, atst->radius * 4.0f);
    weapons_CreateExplosionLight(&atst->common.pos);
    atst_PlayExplosionSound(atst);
    /* note: the program has the two waves under a test of the constant 1. Behind it is a switch over
       game_level that no way reaches, which skips the waves in some levels. */
    sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &pos, NULL, NULL, 0.75f * shock_size,
                           1.2f * shock_size, 1.0f, 0.6f);
    sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_BIG, &pos, NULL, &color, 0.75f * shock_size,
                           0.9f * shock_size, 1.0f, 0.4f);
    sfx_jens_CreateSmoke(&pos, NODE_NIL, 1.6f, 0.5f * shock_size, 1.5f, 1.0f);

    count = rand() % 3 + 5;
    for (i = 0; i < count; i++) {
        hal_vec3 debris_pos;
        hal_vec3 debris_vel;
        float life;
        float size;
        float rate;

        sfx_holger_GetRandomDir(&debris_pos, &debris_vel, atst->radius / 2.0f, 60, 0, 0);
        debris_pos.x += pos.x;
        debris_pos.y += pos.y;
        debris_pos.z += pos.z;
        sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
        life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
        size = (float)(fabs(RANDOM_PLUS_MINUS(0.5f)) + 1.8f);
        rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
        sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
    }

    switch (atst->l3dParam->RemoveOnDeath) {
    case ON_DEATH_LEAVE_WRECK:
        object_FreeInstance(atst->inst);
        atst->inst = object_CreateInstance("atstdest");
        if (atst->inst == NULL) {
            _assert("atst->inst", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 668);
        }
        obj_common_MakeMatrix(&atst->inst->parts[0].matrix, &atst->common, atst->scale);
        message_GetObject(atst->ai->Common_MyID)->inst = atst->inst;
        atst->State = ATST_STATE_DESTROYED;
        ai_SaveL3DPosition(atst->ai, (l3d_object *)atst->l3dParam);
        break;
    case ON_DEATH_LEAVE_MARK:
        shadows_CreateMark(&atst->common, 1.75f * atst->scale, 2.25f * atst->scale, SHADOW_TYPE_MARK);
        /* fall through */
    default:
        atst->State = ATST_STATE_REMOVE;
        break;
    }
}

/* Plays the sound of the walker's explosion, the same one as a hit's. */
void __cdecl atst_PlayExplosionSound(ATST_OBJECT_VARS *atst)
{
    sndAddEmitter(NULL, &atst->common.pos.x, &atst->common.vel.x, 24.0f, 0.7f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
}

/* Moves the guns' recoil on by dt, a time of its own that atst_Handler runs at four times the
   seconds: RecoilAmount rises to 1 until RECOIL_BACK_TIME and falls to 0 at 1, where the recoil ends.
   atst_FireGun starts one by setting RecoilTime to 0. */
void __cdecl atst_UpdateRecoil(ATST_OBJECT_VARS *atst, float dt)
{
    if (atst->RecoilTime < 1.0f) {
        atst->RecoilTime += dt;
        if (atst->RecoilTime > 1.0f) {
            atst->RecoilTime = 1.0f;
            atst->RecoilAmount = 0.0f;
        } else if (atst->RecoilTime < RECOIL_BACK_TIME) {
            atst->RecoilAmount = atst->RecoilTime * 5.0f;
        } else {
            atst->RecoilAmount = 1.0f - (atst->RecoilTime - RECOIL_BACK_TIME) * 1.25f;
        }
    }
}

/* Changes to the animation AnimationRequest asks for, at a duration that fits the speed of the one
   before, and clears the request. The starting animation begins at phase 0; the others go on at the
   phase there is.
   note: with no request, or one it does not know, the current animation is stopped and freed all the
   same, and its handles stay. */
void __cdecl atst_ChangeAnimation(ATST_OBJECT_VARS *atst)
{
    hal_anim_Stop(atst->AnimationHandle);
    hal_anim_Free(atst->AnimationObjectHandle);
    /* each case turns AnimationDuration into the speed, and the line behind the switch turns that
       into the new animation's duration */
    switch (atst->AnimationRequest) {
    case ANIM_REQUEST_STOP:
        atst->AnimationIndex = ANIM_TYPE_STOP;
        atst->AnimationDuration = 1.0f / (atst->AnimationDuration * atst->AnimationRate);
        atst->AnimationRate = STOP_CYCLES_PER_UNIT / atst->scale;
        break;
    case ANIM_REQUEST_START:
        atst->AnimationPhase = 0.0f;
        atst->AnimationIndex = ANIM_TYPE_START;
        atst->AnimationDuration = 1.0f / (atst->AnimationDuration * atst->AnimationRate);
        atst->AnimationRate = START_CYCLES_PER_UNIT / atst->scale;
        break;
    case ANIM_REQUEST_WALK:
        atst->AnimationIndex = ANIM_TYPE_WALK;
        atst->AnimationDuration = 1.0f / (atst->AnimationDuration * atst->AnimationRate);
        atst->AnimationRate = WALK_CYCLES_PER_UNIT / atst->scale;
        break;
    default:
        return;
    }
    atst->AnimationDuration = 1.0f / (atst->AnimationDuration * atst->AnimationRate);
    atst->AnimationObjectHandle =
        hal_anim_Attach(atst->inst->parts[0].child, atst->AnimationData[atst->AnimationIndex]);
    if (atst->AnimationObjectHandle == 0) {
        _assert("atst->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 753);
    }
    atst->AnimationHandle = hal_anim_Start(atst->AnimationObjectHandle, 0);
    if (atst->AnimationHandle == 0) {
        _assert("atst->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATST.c", 755);
    }
    hal_anim_SetDuration(atst->AnimationObjectHandle, atst->AnimationDuration);
    /* a step this long starts the step sounds over at any duration below ten seconds */
    atst_UpdateSteps(atst, 10.0f, true);
    atst->AnimationRequest = ANIM_REQUEST_NONE;
}
