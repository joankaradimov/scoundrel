#include "rs3d_decls.h"

/* atpt.c: the AT-PT, a small walker with one pair of guns, as an object of a level. It follows a spline with
   a walking animation, stops and starts again with the waits of the spline, and turns its guns to its AI's
   target. When its health is used up it explodes and is gone, with a mark left on the ground. A friendly one
   that survives a hit by the player has a line of speech queued, at most one in 20 seconds; the time for
   that is the only state the module keeps outside the objects. */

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
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for a generated object; data: OBJGEN_NEW_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif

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

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1 /* message_obj.flags: a slot of OBJ_UMEM_SMALL_SIZE bytes */
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* message_obj.flags: made for an object generator */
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
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

#ifndef SIDE_FRIENDLY
#define SIDE_FRIENDLY 0
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif

/* ATPT_OBJECT_VARS.State */
#ifndef ATPT_STATE_START
#define ATPT_STATE_START 0 /* until the first update */
#endif
#ifndef ATPT_STATE_ACTIVE
#define ATPT_STATE_ACTIVE 1
#endif
#ifndef ATPT_STATE_EXPLODING
#define ATPT_STATE_EXPLODING 2 /* explodes and is deleted in the next update */
#endif
#ifndef ATPT_STATE_DESTROYED
#define ATPT_STATE_DESTROYED 3 /* neither walks nor aims; one created without health has it too */
#endif

/* ATPT_OBJECT_VARS.AnimationIndex, an index into AnimationData */
#ifndef ANIM_TYPE_WALK
#define ANIM_TYPE_WALK 0
#endif
#ifndef ANIM_TYPE_START
#define ANIM_TYPE_START 1
#endif
#ifndef ANIM_TYPE_STOP
#define ANIM_TYPE_STOP 2
#endif

/* ATPT_OBJECT_VARS.AnimationRequest */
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

/* Cycles of an animation for each unit of the way, at a scale of 1. */
#ifndef ATPT_WALK_RATE
#define ATPT_WALK_RATE 0.06f
#endif
#ifndef ATPT_START_RATE
#define ATPT_START_RATE 0.074999996f
#endif
#ifndef ATPT_STOP_RATE
#define ATPT_STOP_RATE 0.144f
#endif

#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1 /* sends the object AI_EVENT_SPEED_CHANGED while its speed eases */
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2 /* sends the object AI_EVENT_WAIT_OVER */
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MOVE_FLAG_ALIGN_TO_GROUND
#define MOVE_FLAG_ALIGN_TO_GROUND 0x10 /* tilts the object with the terrain's normal */
#endif

#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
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

#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_ION_EXPLOSION
#define SHOCK_ION_EXPLOSION 3
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000
#endif
#ifndef SHADOW_TYPE_ATST
#define SHADOW_TYPE_ATST 10 /* the AT-ST's shadow, which the AT-PT has too */
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif

#ifndef LEVEL_FEST
#define LEVEL_FEST 11 /* game_level: the escape from Fest */
#endif

#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0 /* MISSILE_MSG.Type */
#endif
#ifndef ATPT_SHOT_SPEED
#define ATPT_SHOT_SPEED 10.0f
#endif
#ifndef ATPT_MAX_GUN_ANGLE
#define ATPT_MAX_GUN_ANGLE 25.0f /* degrees to each side, up and down */
#endif

#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef SPEECH_WE00R63
#define SPEECH_WE00R63 535 /* the clip for a player who hits a friendly vehicle, the convoy's or an AT-PT */
#endif

/* sound effects */
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_ATPT_STEP_A
#define FX_ATPT_STEP_A 0x62
#endif
#ifndef FX_ATPT_STEP_B
#define FX_ATPT_STEP_B 0x63
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_WE00R29
#define SPEECH_WE00R29 496
#endif

/* Clears the time before which a hit on a friendly AT-PT queues no speech. */
void __cdecl atpt_Reset(void)
{
    atpt_next_speech_time = 0.0f;
}

/* The AT-PT's message handler; obj->data has to be memory for an ATPT_OBJECT_VARS. It always
   returns 1.
   - MSG_NEW: sets the AT-PT up from its level record data, an l3d_atpt, whose address it keeps.
     It goes on the spline the record names, unless that name starts with '-'.
   - MSG_NEW_CLONE: the same from an OBJGEN_NEW_MSG; the place, and the spline, are those of its
     AppearObj if that is a spline, else the AT-PT stands at the origin.
   - MSG_DELETE: gives back what the AT-PT holds, and its level record.
   - MSG_UPDATE: moves it, runs its animation and aims and fires its guns. One that MSG_DAMAGE has
     destroyed explodes and is deleted instead. One whose record has OnMapGrid is deleted too when it
     has been out of range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row, and any whose AI
     asks for it (Remove), as at the end of its path.
   - MSG_DRAW: poses the guns and draws the model and its shadow.
   - MSG_DAMAGE: takes the damage off the health, if there is any left, and deletes the shot in any
     case. With none left the AT-PT leaves its groups, and the flag and counters of its DestroyEvent
     change.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   - MSG_AI_EVENT: a wait of the spline, its end, a new speed or a new side.
   Any other message does nothing. */
int __cdecl atpt_Handler(message_obj *obj, ushort msg, void *data)
{
    ATPT_OBJECT_VARS *atpt;

    atpt = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_atpt *l3dParam;
        OBJGEN_NEW_MSG *create_msg;
        char *spline_name;
        float inv_scale;

        l3dParam = data;
        create_msg = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(ATPT_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(ATPT_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 668);
        }
        if (!(obj->flags & OBJ_CLONE)) {
            atpt->l3dParam = l3dParam;
            atpt->common.pos.x = l3dParam->position.x;
            atpt->common.pos.y = l3dParam->position.y;
            atpt->common.pos.z = l3dParam->position.z;
            /* the offset counts from the start of the record */
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            l3d_object *appear_obj;

            l3dParam = create_msg->l3dCloneParam;
            atpt->l3dParam = l3dParam;
            appear_obj = create_msg->AppearObj;
            switch (appear_obj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                atpt->common.pos = *create_msg->AppearPos;
                spline_name = create_msg->AppearName;
                break;
            default:
                atpt->common.pos.x = 0.0f;
                atpt->common.pos.y = 0.0f;
                atpt->common.pos.z = 0.0f;
                spline_name = "-";
                break;
            }
        }

        atpt->inst = object_CreateInstance("atpt_imp");
        if (atpt->inst == NULL) {
            _assert("atpt->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 699);
        }
        atpt->inst->lod_dists = atpt_lod_dists;
        obj_common_SetAngles(&atpt->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        atpt->common.vel.x = atpt->common.vel.y = atpt->common.vel.z = 0.0f;
        inv_scale = 1.0f / atpt->inst->obj->scale;
        atpt->Scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&atpt->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&atpt->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&atpt->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&atpt->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&atpt->inst->parts[0].matrix, atpt->common.pos.x, atpt->common.pos.y,
                          atpt->common.pos.z);
        obj->common = &atpt->common;
        obj->inst = atpt->inst;

        atpt->HitGroupNode = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        atpt->RadarGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        atpt->tnode_Guns = object_FindTNode(atpt->inst, "rohr_tra", &atpt->node_Guns);
        if (atpt->tnode_Guns == NULL) {
            _assert("atpt->tnode_Guns != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 724);
        }
        atpt->tnode_Barrels = object_FindTNode(atpt->inst, "barrel_t", &atpt->node_Barrels);
        if (atpt->tnode_Barrels == NULL) {
            _assert("atpt->tnode_Barrels != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 726);
        }
        atpt->SideGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            atpt->Class5GroupNode = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            atpt->Class5GroupNode = NODE_NIL;
        }

        atpt->Radius = atpt->inst->obj->radius * atpt->Scale;
        atpt->GunYaw = 0.0f;
        atpt->GunPitch = 0.0f;
        atpt->OutOfRangeCount = 0;
        atpt->shadow = shadows_Create(6.0f * atpt->Scale, 10.0f * atpt->Scale, SHADOW_TYPE_ATST);
        atpt->shadow->fade_dist = 1.0f;
        atpt->shadow->dir_offset = 0.0f * atpt->Scale;
        atpt->shadow->light_shift = 0.0f;
        atpt->shadow->opacity = 0.6f;
        ai_sys_Create(&atpt->ai, 0, obj, atpt_InitAI, msg != MSG_NEW ? create_msg : NULL);

        if (*spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 758);
            }
            ai_movement_StartSpline(atpt->ai, Spline, atpt->l3dParam->SplineSpeed, atpt->l3dParam->SplineStartTime,
                                    atpt->l3dParam->SplineOffset, atpt->l3dParam->SplineOffsetAngle, 0.0f);
            ai_movement_SetFlags(atpt->ai,
                                 MOVE_FLAG_SEND_SPEED | MOVE_FLAG_SEND_WAIT_OVER | MOVE_FLAG_ON_GROUND |
                                     MOVE_FLAG_ALIGN_TO_GROUND,
                                 0);
        }

        atpt->AnimationIndex = ANIM_TYPE_WALK;
        atpt->AnimationRate = ATPT_WALK_RATE / atpt->Scale;
        atpt->StepPhase = 0.0f;
        atpt->NextStepTime = atpt_step_times_0[0];
        atpt->StepIndex = 0;
        atpt->AnimationRequest = ANIM_REQUEST_NONE;
        atpt->AnimationData[ANIM_TYPE_WALK] = anim_Load("reb_stuff/atpt_walk");
        if (atpt->AnimationData[ANIM_TYPE_WALK] == NULL) {
            _assert("atpt->AnimationData[ANIM_TYPE_WALK] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 773);
        }
        atpt->AnimationData[ANIM_TYPE_START] = anim_Load("reb_stuff/atpt_start");
        if (atpt->AnimationData[ANIM_TYPE_START] == NULL) {
            _assert("atpt->AnimationData[ANIM_TYPE_START] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 775);
        }
        atpt->AnimationData[ANIM_TYPE_STOP] = anim_Load("reb_stuff/atpt_stop");
        if (atpt->AnimationData[ANIM_TYPE_STOP] == NULL) {
            _assert("atpt->AnimationData[ANIM_TYPE_STOP] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 777);
        }
        atpt->AnimationObjectHandle =
            hal_anim_Attach(atpt->inst->parts[0].child, atpt->AnimationData[atpt->AnimationIndex]);
        if (atpt->AnimationObjectHandle == 0) {
            _assert("atpt->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 779);
        }
        atpt->AnimationHandle = hal_anim_Start(atpt->AnimationObjectHandle, 0);
        if (atpt->AnimationHandle == 0) {
            _assert("atpt->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 781);
        }
        /* a random place in the walk, so that AT-PTs do not walk in step */
        atpt->AnimationPhase = (float)fabs(((float)(rand() & 0x7f) - 64.0f) / 64.0f);
        if (atpt->l3dParam->SplineSpeed == 0.0f) {
            _assert("atpt->l3dParam->SplineSpeed != 0.0f",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 783);
        }
        atpt->AnimationDuration = 1.0f / (atpt->l3dParam->SplineSpeed * atpt->AnimationRate);
        hal_anim_SetDuration(atpt->AnimationObjectHandle, atpt->AnimationDuration);
        hal_anim_SetTime(atpt->AnimationObjectHandle, 0.0f);
        break;
    }

    case MSG_DELETE: {
        l3d_atpt *l3dParam;
        int health;

        if (atpt->AnimationData[ANIM_TYPE_WALK] != NULL) {
            atpt->AnimationData[ANIM_TYPE_WALK] = NULL;
            hal_anim_Stop(atpt->AnimationHandle);
            hal_anim_Free(atpt->AnimationObjectHandle);
        }
        gsys_free(atpt->shadow);
        l3dParam = atpt->l3dParam;
        health = ai_GetHealth(atpt->ai);
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(atpt->ai, health <= 0, (l3d_object *)l3dParam, false, &l3dParam->DestroyEvent);
        ai_sys_Destroy(&atpt->ai);
        object_FreeInstance(atpt->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        atpt_UpdateRecoil(atpt, dt * 4.0f);
        switch (atpt->State) {
        case ATPT_STATE_START:
            atpt->State = ATPT_STATE_ACTIVE;
            /* fall through */
        case ATPT_STATE_ACTIVE:
            switch (atpt->AnimationIndex) {
            case ANIM_TYPE_WALK:
                trigger_UpdateSpheres(&atpt->common, dt, atpt->l3dParam->Spheres);
                ai_movement_Update(atpt->ai, dt);
                atpt->AnimationPhase = dt / atpt->AnimationDuration + atpt->AnimationPhase;
                if (atpt->AnimationPhase >= 1.0f) {
                    atpt->AnimationPhase -= 1.0f;
                    if (atpt->AnimationRequest != ANIM_REQUEST_NONE) {
                        atpt_ChangeAnimation(atpt);
                    }
                }
                atpt_UpdateSteps(atpt, dt, false);
                break;

            case ANIM_TYPE_START:
                trigger_UpdateSpheres(&atpt->common, dt, atpt->l3dParam->Spheres);
                ai_movement_Update(atpt->ai, dt);
                atpt->AnimationPhase = dt / atpt->AnimationDuration + atpt->AnimationPhase;
                if (atpt->AnimationPhase >= 1.0f) {
                    atpt->AnimationPhase -= 1.0f;
                    /* note: a stop requested since the start is lost */
                    atpt->AnimationRequest = ANIM_REQUEST_WALK;
                    atpt_ChangeAnimation(atpt);
                }
                atpt_UpdateSteps(atpt, dt, false);
                break;

            case ANIM_TYPE_STOP:
                if (atpt->AnimationPhase < 1.0f) {
                    atpt->AnimationPhase = dt / atpt->AnimationDuration + atpt->AnimationPhase;
                    if (atpt->AnimationPhase >= 1.0f) {
                        atpt->AnimationPhase = 1.0f;
                        ai_movement_SetWait(atpt->ai, atpt->WaitTime, atpt->WaitFlag, atpt->WaitFlagValue,
                                            atpt->WaitCounter, atpt->WaitCount);
                    } else {
                        trigger_UpdateSpheres(&atpt->common, dt, atpt->l3dParam->Spheres);
                        ai_movement_Update(atpt->ai, dt);
                        atpt_UpdateSteps(atpt, dt, false);
                    }
                } else {
                    /* it stands; the wait is a part of its movement */
                    ai_movement_Update(atpt->ai, dt);
                    if (atpt->AnimationRequest != ANIM_REQUEST_NONE) {
                        atpt_ChangeAnimation(atpt);
                    }
                }
                break;
            }
            hal_anim_SetTime(atpt->AnimationObjectHandle, atpt->AnimationPhase * atpt->AnimationDuration);
            atpt_UpdateTarget(atpt, dt);
            atpt_AimGuns(atpt, dt);
            if (atpt_IsTargetInGunCone(atpt) == true) {
                ai_UpdateGun(atpt->ai, dt, 0, 0);
            }
            break;

        case ATPT_STATE_EXPLODING: {
            hal_rgba color;
            float blast_size;
            hal_vec3 center;
            int count;
            int i;
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            float debris_life;
            float debris_size;
            float debris_rate;

            color.r = 0x9c;
            color.g = 0x52;
            color.b = 0x10;
            color.a = 0xff;
            blast_size = atpt->Scale * 13.333f;
            bound_GetWorldCenter(atpt->inst, &center);
            explosions_CreateExplosion(&center, atpt->Radius * 3.0f);
            weapons_CreateExplosionLight(&atpt->common.pos);
            atpt_PlayExplosionSound(atpt);
            /* note: the program has the two shocks under a condition that is always true; the other way,
               which is never taken, is a switch on game_level that leaves them out in some levels */
            sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &center, NULL, NULL, 0.75f * blast_size,
                                   1.2f * blast_size, 1.0f, 0.6f);
            sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_ION_EXPLOSION, &center, NULL, &color, 0.6f * blast_size,
                                   1.0f * blast_size, 1.0f, 0.6f);
            sfx_jens_CreateSmoke(&atpt->common.pos, NODE_NIL, 1.6f, 1.6f * blast_size, 1.4f, 1.0f);
            count = rand() % 3 + 4;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, atpt->Radius / 2.0f, 60, 0, 0);
                debris_pos.x += center.x;
                debris_pos.y += center.y;
                debris_pos.z += center.z;
                sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                debris_life = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 320.0f) + 0.2f);
                debris_size = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 128.0f) + 1.4f);
                debris_rate = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 12.8f) + 12.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, debris_rate, debris_size, debris_life);
            }
            shadows_CreateMark(&atpt->common, 14.400001f * atpt->Scale, 20.0f * atpt->Scale, SHADOW_TYPE_MARK);
            atpt->State = ATPT_STATE_DESTROYED;
            message_DeleteObject(obj->id);
            return 1;
        }
        }

        if (atpt->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&atpt->common)) {
            atpt->OutOfRangeCount = 0;
        } else {
            atpt->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (atpt->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(atpt->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (object_IsInstanceVisible(draw->view, atpt->inst, &atpt->common.pos, atpt->Radius)) {
            if (atpt->State != ATPT_STATE_DESTROYED) {
                hal_vec3 top;
                hal_vec3 cam_pos;
                hal_vec3 ray;
                hal_matrix *mtx;
                hob_tnode *node;

                /* the animation poses the model only when the ground does not hide the AT-PT's top from the camera */
                top.x = atpt->common.pos.x - atpt->common.dir.x * atpt->Scale * 0.3f;
                top.y = atpt->common.pos.y - atpt->Scale * 20.0f;
                top.z = atpt->common.pos.z - atpt->common.dir.z * atpt->Scale * 0.3f;
                mtx = &viewports[0].cam->matrix;
                cam_pos.x = mtx->pos[0];
                cam_pos.y = mtx->pos[1];
                cam_pos.z = mtx->pos[2];
                ray.x = top.x - cam_pos.x;
                ray.y = top.y - cam_pos.y;
                ray.z = top.z - cam_pos.z;
                if (!hmap_CastRay(&cam_pos, &ray, &hmap_reserved, NULL)) {
                    hal_anim_UpdateMatrices(atpt->AnimationObjectHandle);
                }

                /* note: the turn goes on top of what the matrix holds; where the animation has not written it
                   anew, that is the turn of the last frame */
                mtx = &atpt->tnode_Guns->matrix;
                node = atpt->node_Guns;
                hal_mtx_Translate(mtx, -node->pivot.x, -node->pivot.y, -node->pivot.z);
                hal_mtx_RotateX(mtx, atpt->GunPitch);
                hal_mtx_RotateY(mtx, atpt->GunYaw);
                hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);

                /* the barrels, moved back by the recoil */
                mtx = &atpt->tnode_Barrels->matrix;
                node = atpt->node_Barrels;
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
                hal_mtx_Translate(mtx, 0.0f, 0.0f, atpt->RecoilAmount * -2.0f);
                if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                                      node->offset.z + node->pivot.z);
                } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x, node->offset.y, node->offset.z);
                } else if (node->flags & HOB_TNODE_PIVOT) {
                    hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);
                }
            }
            obj_common_MakeMatrix(&atpt->inst->parts[0].matrix, &atpt->common, atpt->Scale);
            object_DrawInstance(draw->view, atpt->inst, &atpt->common.pos, atpt->Radius);
        } else {
            object_FreeBoundSphereSlot(atpt->inst);
            obj_common_MakeMatrix(&atpt->inst->parts[0].matrix, &atpt->common, atpt->Scale);
        }
        if (atpt->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &atpt->common, atpt->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(atpt->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            atpt_PlayHitSound(atpt);
            if (ai_ApplyDamage(atpt->ai, hit->Damage) <= 0) {
                atpt->State = ATPT_STATE_EXPLODING;
                message_LeaveGroup(atpt->HitGroupNode, obj);
                message_LeaveGroup(atpt->RadarGroupNode, obj);
                message_LeaveGroup(atpt->SideGroupNode, obj);
                if (atpt->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(atpt->Class5GroupNode, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    atpt->l3dParam->DestroyEvent.SetFlag, atpt->l3dParam->DestroyEvent.SetFlag_to,
                    atpt->l3dParam->DestroyEvent.ModCount, atpt->l3dParam->DestroyEvent.ModAmount,
                    atpt->l3dParam->DestroyEvent_ModCount2, atpt->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(atpt->ai);
                ai_MakeUntargetable(obj);
            } else if (hit->ShooterID != NODE_NIL && ai_GetSide(atpt->ai) == SIDE_FRIENDLY &&
                       hit->ShooterID == add_craft_GetPlayerID(0) && atpt_next_speech_time < game_time) {
                /* the player has hit a friend: a line of speech, but not twice within 20 seconds */
                atpt_next_speech_time = game_time + 20.0f;
                if (game_level == LEVEL_FEST) {
                    SpeechQueueLine((rand() & 1) != 0 ? SPEECH_WE00R29 : SPEECH_WE00R63, CRAFT_SPEECH_VOLUME, 0.0f, 0);
                } else {
                    SpeechQueueLine(SPEECH_WE00R63, CRAFT_SPEECH_VOLUME, 0.0f, 0);
                }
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
            /* the wait itself starts at the end of the stop animation */
            atpt->WaitFlag = ev->Kind.Wait.Flag;
            atpt->WaitFlagValue = ev->Kind.Wait.FlagValue;
            atpt->WaitCounter = ev->Kind.Wait.Counter;
            atpt->WaitCount = ev->Kind.Wait.Count;
            atpt->WaitTime = ev->Kind.Wait.Time;
            atpt->AnimationRequest = ANIM_REQUEST_STOP;
            break;

        case AI_EVENT_SPEED_CHANGED:
            if (ev->Kind.Speed.Now == 0.0f) {
                _assert("ev->Kind.Speed.Now != 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 1150);
            }
            atpt->AnimationDuration = 1.0f / (ev->Kind.Speed.Now * atpt->AnimationRate);
            hal_anim_SetDuration(atpt->AnimationObjectHandle, atpt->AnimationDuration);
            break;

        case AI_EVENT_WAIT_OVER:
            atpt->AnimationRequest = ANIM_REQUEST_START;
            break;

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(atpt->ai) > 0) {
                message_LeaveGroup(atpt->RadarGroupNode, obj);
                atpt->RadarGroupNode = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(atpt->SideGroupNode, obj);
                atpt->SideGroupNode = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (atpt->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(atpt->Class5GroupNode, obj);
                    if (atpt->l3dParam->Class5Target != 0) {
                        atpt->Class5GroupNode = message_JoinGroup(
                            group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(atpt->ai, ev->Kind.Data[0]);
            }
            break;
        }
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}

/* Sets up the AI's part of an AT-PT, for ai_sys_Create: the health and, if there is any, the state, the
   guns, the search for targets and the side. Without health the AT-PT is taken for destroyed. vars and
   data are not read. */
void __cdecl atpt_InitAI(message_obj *obj, void *vars, void *data)
{
    ATPT_OBJECT_VARS *atpt;

    atpt = obj->data;
    if (ai_SetupHealth(atpt->ai, atpt->l3dParam->Health, atpt->l3dParam) > 0) {
        l3d_atpt *l3dParam;

        l3dParam = atpt->l3dParam;
        atpt->State = ATPT_STATE_START;
        atpt->RecoilTime = 1.0f;
        atpt->RecoilAmount = 0.0f;
        atpt->field_0x6e = 0;
        atpt->TrackingSpeed = atpt->l3dParam->TrackingSpeed[game_difficulty];
        atpt->TrackingSpeed *= 10.0f;
        if (atpt->TrackingSpeed <= 0.0f) {
            _assert("atpt->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 212);
        }
        ai_SetupTargeting(atpt->ai, atpt->l3dParam->ViewAngle[game_difficulty],
                          atpt->l3dParam->ViewRange[game_difficulty], atpt->l3dParam->FireAngle[game_difficulty],
                          atpt->l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(atpt->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    atpt_FireGun, 0, ATPT_SHOT_SPEED, 15.0f, 0.0f);
        ai_SetSide(atpt->ai, atpt->l3dParam->Side);
    } else {
        atpt->State = ATPT_STATE_DESTROYED;
    }
}

/* Plays the sound of the AT-PT's explosion where it stands. */
void __cdecl atpt_PlayExplosionSound(ATPT_OBJECT_VARS *atpt)
{
    sndAddEmitter(NULL, &atpt->common.pos.x, &atpt->common.vel.x, 24.0f, 0.7f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
}

/* Plays the sound of a hit where the AT-PT stands. */
void __cdecl atpt_PlayHitSound(ATPT_OBJECT_VARS *atpt)
{
    sndAddEmitter(NULL, &atpt->common.pos.x, &atpt->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 125, 80);
}

/* Moves the phase of the steps on by dt seconds and, unless silent, plays the sound of the next step when
   its time in the current animation has come. A phase that passes 1 is set to the animation's own, and
   the steps start again from the first. */
void __cdecl atpt_UpdateSteps(ATPT_OBJECT_VARS *atpt, float dt, bool silent)
{
    float *step_times; /* phases; the last, 2.0, is never reached */
    char *step_sounds; /* 0: step sound A, else B */

    switch (atpt->AnimationIndex) {
    case ANIM_TYPE_WALK:
        step_times = atpt_step_times_0;
        step_sounds = atpt_step_sounds_0;
        break;
    case ANIM_TYPE_START:
        step_times = atpt_step_times_1;
        step_sounds = atpt_step_sounds_1;
        break;
    case ANIM_TYPE_STOP:
        step_times = atpt_step_times_2;
        step_sounds = atpt_step_sounds_2;
        break;
    default:
        return;
    }
    atpt->StepPhase = dt / atpt->AnimationDuration + atpt->StepPhase;
    if (atpt->StepPhase > 1.0f) {
        atpt->StepPhase = atpt->AnimationPhase;
        atpt->StepIndex = 0;
        atpt->NextStepTime = step_times[atpt->StepIndex];
    } else if (!silent && atpt->StepPhase >= atpt->NextStepTime) {
        if (step_sounds[atpt->StepIndex++] == 0) {
            atpt_PlayStepSoundA(atpt);
        } else {
            atpt_PlayStepSoundB(atpt);
        }
        atpt->NextStepTime = step_times[atpt->StepIndex];
    }
}

/* Plays the first of the two step sounds where the AT-PT stands. */
void __cdecl atpt_PlayStepSoundA(ATPT_OBJECT_VARS *atpt)
{
    sndAddEmitter(NULL, &atpt->common.pos.x, &atpt->common.vel.x, 12.0f, 0.3f, 0, FX_ATPT_STEP_A, 120, 40);
}

/* Plays the second of the two step sounds where the AT-PT stands. */
void __cdecl atpt_PlayStepSoundB(ATPT_OBJECT_VARS *atpt)
{
    sndAddEmitter(NULL, &atpt->common.pos.x, &atpt->common.vel.x, 12.0f, 0.3f, 0, FX_ATPT_STEP_B, 120, 40);
}

/* The AI gun's fire function: fires from the model's point number shot of the group "a_b" when the line of
   fire is clear, and tells the shot its target. Shot 0 also queues shot 1, a fifteenth of a second later,
   and starts the recoil, clear or not. Always returns 0. */
int __cdecl atpt_FireGun(message_obj *obj, int shot)
{
    ATPT_OBJECT_VARS *atpt;
    obj_common muzzle;

    atpt = obj->data;
    object_GetPoint(atpt->inst, "a_b", shot, &muzzle, NULL, 0);
    if (shot == 0) {
        ai_QueueGunShot(atpt->ai, 0.06666667f, 0);
        atpt->RecoilTime = 0.0f;
    }
    if (ai_IsLineOfFireClear(atpt->ai, &muzzle, 0, NULL) == true) {
        MISSILE_MSG weapon_msg;
        ushort weapon;

        weapon_msg.Type = WEAPON_SET_TARGET;
        weapon_msg.TargetID = ai_GetTargetID(atpt->ai);
        weapon_msg.MaxSpeed = 5.0f;
        weapon_msg.TurnRate = atpt->l3dParam->TurnRate[game_difficulty];
        weapon = ai_FireWeapon(atpt->ai, 4, &muzzle, &atpt_shot_scale, 1, ATPT_SHOT_SPEED, -1.0f);
        message_Send(weapon, MSG_WEAPON_SET, &weapon_msg);
        sndAddEmitter(NULL, &atpt->common.pos.x, &atpt->common.vel.x, 20.0f, 0.4f, 0, FX_VEHICLE_LASER, 120, 40);
    }
    return 0;
}

/* Has the AI look for a target of the level record's two classes, when it is time for a search. A target
   found makes the AT-PT active, which it is already when atpt_Handler calls this. */
void __cdecl atpt_UpdateTarget(ATPT_OBJECT_VARS *atpt, float dt)
{
    bool found;

    found = ai_UpdateTarget(atpt->ai, atpt->l3dParam->TargetClass, atpt->l3dParam->TargetClass2, dt);
    if (found) {
        atpt->State = ATPT_STATE_ACTIVE;
    }
}

/* Returns whether the AI has a target and it is in the fire cone around the direction the guns point in. */
bool __cdecl atpt_IsTargetInGunCone(ATPT_OBJECT_VARS *atpt)
{
    bool target_in_cone;

    target_in_cone = false;
    if (ai_HasTarget(atpt->ai) == true) {
        obj_common saved;
        hal_matrix gun_rot;

        /* the AI tests the cone along the object's own direction, which is the guns' for the call.
           note: the guns' angles are turned about the world's axes here, not the object's */
        saved = atpt->common;
        hal_mtx_SetRotateX(&gun_rot, atpt->GunPitch);
        hal_mtx_RotateY(&gun_rot, atpt->GunYaw);
        hal_mtx_TransformPoint(&gun_rot, &saved.dir, &atpt->common.dir);
        hal_mtx_TransformPoint(&gun_rot, &saved.down, &atpt->common.down);
        if (ai_IsTargetInFireCone(atpt->ai) == true) {
            target_in_cone = true;
        }
        atpt->common = saved;
    }
    return target_in_cone;
}

/* Turns the guns for a time step of dt seconds. With a target in the AI's view they turn towards the place
   where a shot meets it, by TrackingSpeed degrees a second at most, and stay within ATPT_MAX_GUN_ANGLE of
   straight ahead in yaw and in pitch. Without one they turn back to straight ahead, 30 times as fast. */
void __cdecl atpt_AimGuns(ATPT_OBJECT_VARS *atpt, float dt)
{
    if (ai_HasTarget(atpt->ai) == true && ai_IsTargetInView(atpt->ai) == true) {
        float angle;
        hal_vec3 aim_pos;
        obj_common target_copy;
        obj_common *target;
        hal_matrix inv_mtx;
        hal_vec3 cur_dir;    /* first the target's place seen from the guns */
        hal_vec3 target_dir; /* then the guns' new direction */
        hal_matrix mtx;
        hal_quat rot;
        hal_vec3 axis; /* then the direction without its height, and without its yaw */

        target = ai_GetTargetCommon(atpt->ai, &target_copy);
        ai_LeadTarget(&atpt->common, target, ATPT_SHOT_SPEED, &aim_pos);

        /* the direction to it from the guns, in the object's own axes */
        obj_common_MakeMatrix(&mtx, &atpt->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &aim_pos, &cur_dir);
        cur_dir.x += -0.033912f * atpt->Scale;
        cur_dir.y += 13.6147f * atpt->Scale;
        cur_dir.z += -6.70809f * atpt->Scale;
        hal_vec_NormalizeCopy(&target_dir, &cur_dir);

        hal_mtx_SetRotateX(&mtx, atpt->GunPitch);
        hal_mtx_RotateY(&mtx, atpt->GunYaw);
        hal_mtx_TransformPoint(&mtx, &atpt_forward, &cur_dir);
        angle = hal_Acos(hal_vec_Dot(&cur_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (atpt->TrackingSpeed * dt < angle) {
                angle = atpt->TrackingSpeed * dt;
            }
            hal_vec_Cross(&axis, &cur_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &cur_dir, &target_dir);

            /* the new direction as a yaw and a pitch */
            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = atpt_GetYaw(&atpt_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            atpt->GunYaw = angle;
            atpt->GunPitch = atpt_GetPitch(&atpt_forward, &axis);
            if (atpt->GunYaw > ATPT_MAX_GUN_ANGLE) {
                atpt->GunYaw = ATPT_MAX_GUN_ANGLE;
            } else if (atpt->GunYaw < -ATPT_MAX_GUN_ANGLE) {
                atpt->GunYaw = -ATPT_MAX_GUN_ANGLE;
            }
            if (atpt->GunPitch > ATPT_MAX_GUN_ANGLE) {
                atpt->GunPitch = ATPT_MAX_GUN_ANGLE;
            } else if (atpt->GunPitch < -ATPT_MAX_GUN_ANGLE) {
                atpt->GunPitch = -ATPT_MAX_GUN_ANGLE;
            }
        }
    } else {
        float angle;
        hal_vec3 cur_dir;
        hal_vec3 new_dir;
        hal_matrix mtx;
        hal_quat rot;
        hal_vec3 axis; /* then the direction without its height, and without its yaw */

        hal_mtx_SetRotateX(&mtx, atpt->GunPitch);
        hal_mtx_RotateY(&mtx, atpt->GunYaw);
        hal_mtx_TransformPoint(&mtx, &atpt_forward, &cur_dir);
        angle = hal_Acos(hal_vec_Dot(&atpt_forward, &cur_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (dt * 30.0f * atpt->TrackingSpeed < angle) {
                angle = dt * 30.0f * atpt->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &cur_dir, &atpt_forward);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &cur_dir, &new_dir);

            axis.x = new_dir.x;
            axis.y = 0.0f;
            axis.z = new_dir.z;
            angle = atpt_GetYaw(&atpt_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &new_dir, &axis);
            axis.x = 0.0f;
            atpt->GunYaw = angle;
            atpt->GunPitch = atpt_GetPitch(&atpt_forward, &axis);
        }
    }
}

/* Returns the angle between ref and dir in degrees, negative when the turn about Y from ref to dir is a
   negative one. Neither vector may have a length of 0. note: the heights of the two count for the angle,
   though not for its sign; the callers here pass vectors without a height. */
float __cdecl atpt_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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
    return cross.y >= 0.0f ? angle : -angle;
}

/* Returns the angle between ref and dir in degrees, negative when dir points down (its y is above 0).
   Neither vector may have a length of 0. */
float __cdecl atpt_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float ref_len;
    float angle;

    dot = hal_vec_Dot(ref, dir);
    ref_len = hal_vec_Length(ref);
    angle = dot / (hal_vec_Length(dir) * ref_len);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    return dir->y <= 0.0f ? angle : -angle;
}

/* Moves the guns' recoil on by dt. RecoilTime runs from 0, where a shot sets it, to 1, where the recoil is
   over; RecoilAmount rises to 1 in the first fifth of that and falls back to 0 in the rest. */
void __cdecl atpt_UpdateRecoil(ATPT_OBJECT_VARS *atpt, float dt)
{
    if (atpt->RecoilTime < 1.0f) {
        atpt->RecoilTime += dt;
        if (atpt->RecoilTime > 1.0f) {
            atpt->RecoilTime = 1.0f;
            atpt->RecoilAmount = 0.0f;
        } else if (atpt->RecoilTime < 0.2f) {
            atpt->RecoilAmount = atpt->RecoilTime * 5.0f;
        } else {
            atpt->RecoilAmount = 1.0f - (atpt->RecoilTime - 0.2f) * 1.25f;
        }
    }
}

/* Changes to the animation that AnimationRequest asks for and clears the request. The new duration keeps
   the speed over the ground that the old one stood for. With no request, or an unknown one, the old
   animation is freed all the same and none takes its place. */
void __cdecl atpt_ChangeAnimation(ATPT_OBJECT_VARS *atpt)
{
    hal_anim_Stop(atpt->AnimationHandle);
    hal_anim_Free(atpt->AnimationObjectHandle);
    switch (atpt->AnimationRequest) {
    case ANIM_REQUEST_STOP:
        atpt->AnimationIndex = ANIM_TYPE_STOP;
        /* the speed, until the new duration is worked out below */
        atpt->AnimationDuration = 1.0f / (atpt->AnimationDuration * atpt->AnimationRate);
        atpt->AnimationRate = ATPT_STOP_RATE / atpt->Scale;
        break;
    case ANIM_REQUEST_START:
        atpt->AnimationPhase = 0.0f;
        atpt->AnimationIndex = ANIM_TYPE_START;
        atpt->AnimationDuration = 1.0f / (atpt->AnimationDuration * atpt->AnimationRate);
        atpt->AnimationRate = ATPT_START_RATE / atpt->Scale;
        break;
    case ANIM_REQUEST_WALK:
        atpt->AnimationIndex = ANIM_TYPE_WALK;
        atpt->AnimationDuration = 1.0f / (atpt->AnimationDuration * atpt->AnimationRate);
        atpt->AnimationRate = ATPT_WALK_RATE / atpt->Scale;
        break;
    default:
        return;
    }
    atpt->AnimationDuration = 1.0f / (atpt->AnimationDuration * atpt->AnimationRate);
    atpt->AnimationObjectHandle =
        hal_anim_Attach(atpt->inst->parts[0].child, atpt->AnimationData[atpt->AnimationIndex]);
    if (atpt->AnimationObjectHandle == 0) {
        _assert("atpt->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 632);
    }
    atpt->AnimationHandle = hal_anim_Start(atpt->AnimationObjectHandle, 0);
    if (atpt->AnimationHandle == 0) {
        _assert("atpt->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATPT.c", 634);
    }
    hal_anim_SetDuration(atpt->AnimationObjectHandle, atpt->AnimationDuration);
    /* ten seconds: takes the steps back to the first of the new animation, if a cycle of it is shorter */
    atpt_UpdateSteps(atpt, 10.0f, true);
    atpt->AnimationRequest = ANIM_REQUEST_NONE;
}
