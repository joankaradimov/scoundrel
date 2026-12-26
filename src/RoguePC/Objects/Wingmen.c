#include "rs3d_decls.h"

/* wingmen.c: the player's wingmen, craft of the player's kinds that an AI flies along a spline and that
   shoot at the targets it finds, each kind from its own gun points (the TIE fires nothing); one without a
   spline stands still and does not shoot. A wingman can have one of seven voices, in which he speaks over
   the radio, above all when he is hit or shot down. When he is shot down he falls with a trail of smoke,
   slides over the ground and stays there as a wreck; a level record without health makes a wingman that is a
   wreck from the start. */

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1 /* message_obj.flags */
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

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
#ifndef MSG_COLLISION
#define MSG_COLLISION 6 /* data: COLLISION_MSG */
#endif
#ifndef MSG_DAMAGE_REQUEST
#define MSG_DAMAGE_REQUEST 7 /* data: DAMAGE_REQUEST_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_USER_PARAMS
#define AI_EVENT_USER_PARAMS 0 /* Kind.User */
#endif
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_SET_WEAPON
#define AI_EVENT_SET_WEAPON 4 /* Kind.Weapon */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif
#ifndef AI_EVENT_PLAYER_HIT
#define AI_EVENT_PLAYER_HIT 11 /* no data */
#endif

/* AI_EVENT_USER.Event, as a wingman takes it */
#ifndef WINGMAN_EVENT_WINGS
#define WINGMAN_EVENT_WINGS 2 /* Param1, without its fraction: 0 closes an X-wing's wings, else they open */
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef L3D_TYPE_WINGMAN
#define L3D_TYPE_WINGMAN 0x27 /* l3d_wingman.BaseType */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

/* indexes into group_ids */
#ifndef GROUP_FRIENDLY_FLYERS
#define GROUP_FRIENDLY_FLYERS 0
#endif
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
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
#ifndef GROUP_WINGMEN
#define GROUP_WINGMEN 15
#endif
#ifndef GROUP_RADAR_WINGMEN
#define GROUP_RADAR_WINGMEN 18 /* in radar_blip_groups, as are the next two */
#endif
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

/* l3d_wingman.CraftType, WINGMAN_OBJECT_VARS.Type */
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif

/* the types of shadows_Create: each craft's own image */
#ifndef SHADOW_TYPE_AWING
#define SHADOW_TYPE_AWING 0
#endif
#ifndef SHADOW_TYPE_VWING
#define SHADOW_TYPE_VWING 1
#endif
#ifndef SHADOW_TYPE_XWING
#define SHADOW_TYPE_XWING 2
#endif
#ifndef SHADOW_TYPE_YWING
#define SHADOW_TYPE_YWING 3
#endif
#ifndef SHADOW_TYPE_SPEEDER
#define SHADOW_TYPE_SPEEDER 4
#endif
#ifndef SHADOW_TYPE_T16
#define SHADOW_TYPE_T16 6
#endif

/* WINGMAN_OBJECT_VARS.State */
#ifndef WINGMAN_STATE_STILL
#define WINGMAN_STATE_STILL 0 /* no spline to follow */
#endif
#ifndef WINGMAN_STATE_FLYING
#define WINGMAN_STATE_FLYING 1
#endif
#ifndef WINGMAN_STATE_FALLING
#define WINGMAN_STATE_FALLING 2 /* shot down; wingmen_UpdateCrash moves it, in the next state too */
#endif
#ifndef WINGMAN_STATE_SLIDING
#define WINGMAN_STATE_SLIDING 3 /* along the ground */
#endif
#ifndef WINGMAN_STATE_WRECK
#define WINGMAN_STATE_WRECK 4
#endif

/* the event of wingmen_PlaySpeech */
#ifndef WINGMAN_SPEECH_HIT
#define WINGMAN_SPEECH_HIT 0
#endif
#ifndef WINGMAN_SPEECH_FLYING
#define WINGMAN_SPEECH_FLYING 2 /* in each update */
#endif
#ifndef WINGMAN_SPEECH_SHOT_DOWN
#define WINGMAN_SPEECH_SHOT_DOWN 3
#endif
#ifndef WINGMAN_SPEECH_WRECK
#define WINGMAN_SPEECH_WRECK 4 /* in each update */
#endif
#ifndef WINGMAN_SPEECH_PLAYER_HIT
#define WINGMAN_SPEECH_PLAYER_HIT 5 /* it has no clip for this one */
#endif

/* WINGMAN_OBJECT_VARS.Weapon */
#ifndef WINGMAN_WEAPON_LASER
#define WINGMAN_WEAPON_LASER 0
#endif
#ifndef WINGMAN_WEAPON_ION
#define WINGMAN_WEAPON_ION 1
#endif
#ifndef WINGMAN_WEAPON_MISSILE
#define WINGMAN_WEAPON_MISSILE 2
#endif
#ifndef WINGMAN_WEAPON_HOMING_MISSILE
#define WINGMAN_WEAPON_HOMING_MISSILE 3 /* a missile that is told the AI's target */
#endif
#ifndef WINGMAN_WEAPON_BOMB
#define WINGMAN_WEAPON_BOMB 4
#endif
#ifndef WINGMAN_WEAPON_TORPEDO
#define WINGMAN_WEAPON_TORPEDO 5
#endif

/* the types of ai_FireWeapon */
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef WEAPON_BOMB
#define WEAPON_BOMB 8
#endif
#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif

/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif

#ifndef WINGMAN_GUN_RANGE
#define WINGMAN_GUN_RANGE 15.0f
#endif
#ifndef WINGMAN_MISSILE_SPEED
#define WINGMAN_MISSILE_SPEED 6.0f /* a torpedo's too */
#endif
#ifndef WINGMAN_OPEN_WING_ANGLE
#define WINGMAN_OPEN_WING_ANGLE 10.0f /* degrees */
#endif
#ifndef WINGMAN_ENGINE_SOUNDS
#define WINGMAN_ENGINE_SOUNDS 9 /* the wingmen's first entry in craft_engine_sounds, that of the X-wing */
#endif

/* sound effects */
#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 0x2
#endif
#ifndef FX_CRAFT_HIT
#define FX_CRAFT_HIT 27
#endif
#ifndef FX_WINGS_OPEN
#define FX_WINGS_OPEN 0x1f /* of an X-wing, the player's or a wingman's */
#endif
#ifndef FX_WINGS_CLOSE
#define FX_WINGS_CLOSE 0x20
#endif
#ifndef FX_FALCON_LASER
#define FX_FALCON_LASER 0x2f
#endif
#ifndef FX_T16_LASER
#define FX_T16_LASER 0x31 /* the T-16's laser */
#endif
#ifndef FX_WINGMAN_ION
#define FX_WINGMAN_ION 0x34
#endif
#ifndef FX_CRAFT_HIT_OBJECT
#define FX_CRAFT_HIT_OBJECT 62
#endif
#ifndef FX_WINGMAN_MISSILE
#define FX_WINGMAN_MISSILE 0x46 /* a torpedo's too */
#endif
#ifndef FX_WINGMAN_BOMB
#define FX_WINGMAN_BOMB 0x47
#endif

#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x0008 /* queued only while the queue is empty */
#endif
#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef WINGMAN_VOICE_NONE
#define WINGMAN_VOICE_NONE 7 /* l3d_wingman.Voice: says nothing */
#endif
#ifndef HIT_LINE_DELAY
#define HIT_LINE_DELAY 30.0f /* seconds from the first line about a hit to the second */
#endif
#ifndef HIT_LINE_NEVER
#define HIT_LINE_NEVER 1000000.0f /* over eleven days: there is no third line */
#endif
#ifndef PARTICLE_TRANSPARENT
#define PARTICLE_TRANSPARENT 0x1
#endif
#ifndef PARTICLE_FOLLOW_DIR
#define PARTICLE_FOLLOW_DIR 0x2
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16 /* colors of one ramp in particle_colors */
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes */
#endif
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef CARDINAL_AXIS_Z
#define CARDINAL_AXIS_Z 2
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 12 /* a craft on the ground; a shot in a building, a pillar or a trooper */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 34 /* of a craft, a shuttle, a building or the combat vehicle */
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_DA00R13a
#define SPEECH_DA00R13a 30
#endif
#ifndef SPEECH_DA00R17
#define SPEECH_DA00R17 35
#endif
#ifndef SPEECH_DA00R18
#define SPEECH_DA00R18 36
#endif
#ifndef SPEECH_DA00R20
#define SPEECH_DA00R20 38
#endif
#ifndef SPEECH_DA00R23
#define SPEECH_DA00R23 41
#endif
#ifndef SPEECH_FE00R01
#define SPEECH_FE00R01 59
#endif
#ifndef SPEECH_FE00R02
#define SPEECH_FE00R02 60
#endif
#ifndef SPEECH_FE00R04
#define SPEECH_FE00R04 62
#endif
#ifndef SPEECH_FE00R07
#define SPEECH_FE00R07 65
#endif
#ifndef SPEECH_FE00R13
#define SPEECH_FE00R13 71
#endif
#ifndef SPEECH_JA00R01
#define SPEECH_JA00R01 147
#endif
#ifndef SPEECH_JA00R02
#define SPEECH_JA00R02 148
#endif
#ifndef SPEECH_JA00R04
#define SPEECH_JA00R04 150
#endif
#ifndef SPEECH_JA00R07
#define SPEECH_JA00R07 153
#endif
#ifndef SPEECH_JA00R13a
#define SPEECH_JA00R13a 159
#endif
#ifndef SPEECH_KM00R14
#define SPEECH_KM00R14 181
#endif
#ifndef SPEECH_KM00R20
#define SPEECH_KM00R20 187
#endif
#ifndef SPEECH_KM00R21
#define SPEECH_KM00R21 188
#endif
#ifndef SPEECH_KM00R36
#define SPEECH_KM00R36 203
#endif
#ifndef SPEECH_KM00R37
#define SPEECH_KM00R37 204
#endif
#ifndef SPEECH_KM00R42A
#define SPEECH_KM00R42A 209
#endif
#ifndef SPEECH_M100R01
#define SPEECH_M100R01 428
#endif
#ifndef SPEECH_M100R02
#define SPEECH_M100R02 429
#endif
#ifndef SPEECH_M100R04
#define SPEECH_M100R04 431
#endif
#ifndef SPEECH_M100R07
#define SPEECH_M100R07 434
#endif
#ifndef SPEECH_M100R13a
#define SPEECH_M100R13a 440
#endif
#ifndef SPEECH_WE00R17
#define SPEECH_WE00R17 484
#endif
#ifndef SPEECH_WE00R20
#define SPEECH_WE00R20 487
#endif
#ifndef SPEECH_WE00R23
#define SPEECH_WE00R23 490
#endif
#ifndef SPEECH_WE00R27
#define SPEECH_WE00R27 494
#endif
#ifndef SPEECH_WE00R42a
#define SPEECH_WE00R42a 509
#endif
#ifndef SPEECH_WE00R73
#define SPEECH_WE00R73 545
#endif
#ifndef SPEECH_ZE00R01
#define SPEECH_ZE00R01 596
#endif
#ifndef SPEECH_ZE00R02
#define SPEECH_ZE00R02 597
#endif
#ifndef SPEECH_ZE00R04
#define SPEECH_ZE00R04 599
#endif
#ifndef SPEECH_ZE00R07
#define SPEECH_ZE00R07 602
#endif
#ifndef SPEECH_ZE00R13a
#define SPEECH_ZE00R13a 608
#endif

/* The message handler of a wingman, a craft an AI flies beside the player. A new one takes its craft, its place
   and its spline from the level record; a spline name that starts with '-' is none, and such a wingman stands
   still. One that starts without health is a wreck. A hit that takes the last of its health has it fall and
   crash. Always returns 1. */
int __cdecl wingmen_Handler(message_obj *obj, ushort msg, void *data)
{
    WINGMAN_OBJECT_VARS *wman;

    wman = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_wingman *l3dParam;
        void *create_data;
        char *model_name;
        float inv_scale;

        l3dParam = data;
        create_data = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(WINGMAN_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(WINGMAN_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Wingmen.c", 1452);
        }
        switch (l3dParam->CraftType) {
        default:
            model_name = "wmxwng";
            break;
        case CRAFT_YWING:
            model_name = "wmywng";
            break;
        case CRAFT_AWING:
            model_name = "wmawng";
            break;
        case CRAFT_VWING:
            model_name = "wmvwng";
            break;
        case CRAFT_SPEEDER:
            model_name = "wmspdr";
            break;
        case CRAFT_FALCON:
            model_name = "wmfalc";
            break;
        case CRAFT_TIE_INTER:
            model_name = "tie";
            break;
        case CRAFT_T16:
            model_name = "t16";
            break;
        }
        wman->inst = object_CreateInstance(model_name);
        if (wman->inst == NULL) {
            _assert("wman->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Wingmen.c", 1467);
        }
        wman->l3dParam = l3dParam;
        wman->common.pos.x = l3dParam->position.x;
        wman->common.pos.y = l3dParam->position.y;
        wman->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&wman->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        wman->common.vel.x = wman->common.vel.y = wman->common.vel.z = 0.0f;
        inv_scale = 1.0f / wman->inst->obj->scale;
        wman->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&wman->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&wman->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&wman->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&wman->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&wman->inst->parts[0].matrix, wman->common.pos.x, wman->common.pos.y,
                          wman->common.pos.z);
        obj->common = &wman->common;
        obj->inst = wman->inst;
        wman->radius = wman->inst->obj->radius * wman->l3dParam->scaling.x;
        /* note: always NULL, since MSG_NEW alone comes here */
        ai_sys_Create(&wman->ai, 0, obj, wingmen_InitAI, msg == MSG_NEW ? NULL : create_data);
        wman->Type = (uchar)l3dParam->CraftType;
        wingmen_SetupGun(wman);
        if (wman->State != WINGMAN_STATE_WRECK) {
            char *spline_name;
            ushort sound_params[2]; /* the craft's object id, its index in craft_engine_sounds */

            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
            if (*spline_name != '-') {
                l3d_spline *Spline;

                Spline = l3d_Find(spline_name);
                if (Spline == NULL) {
                    _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Wingmen.c", 1510);
                }
                ai_movement_StartSpline(wman->ai, Spline, wman->l3dParam->SplineSpeed,
                                        wman->l3dParam->SplineStartTime, wman->l3dParam->SplineOffset,
                                        wman->l3dParam->SplineOffsetAngle, 1.5f);
                ai_movement_SetVariance(wman->ai, wman->l3dParam->SplineVariance, 2.0f, 10.0f);
                wman->State = WINGMAN_STATE_FLYING;
            }
            wman->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            wman->radar_node = message_JoinGroup(group_ids[GROUP_RADAR_WINGMEN], obj);
            wman->side_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_FLYERS : GROUP_FRIENDLY_FLYERS], obj);
            message_JoinGroup(group_ids[GROUP_WINGMEN], obj);
            if (l3dParam->Class5Target != 0) {
                wman->class5_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
            } else {
                wman->class5_node = NODE_NIL;
            }
            sound_params[0] = obj->id;
            sound_params[1] = (ushort)(wman->Type + WINGMAN_ENGINE_SOUNDS);
            wman->engine_sound = message_CreateObject(craft_EngineSoundHandler, sound_params, OBJ_UMEM_SMALL, 100);
        } else {
            message_JoinGroup(group_ids[GROUP_RADAR_WINGMEN], obj);
            wman->engine_sound = NODE_NIL;
        }
        switch (wman->Type) {
        case CRAFT_XWING:
            wman->shadow = shadows_Create(0.25f, 0.25f, SHADOW_TYPE_XWING);
            break;
        case CRAFT_YWING:
            wman->shadow = shadows_Create(0.15f, 0.3f, SHADOW_TYPE_YWING);
            break;
        case CRAFT_AWING:
            wman->shadow = shadows_Create(0.125f, 0.125f, SHADOW_TYPE_AWING);
            break;
        case CRAFT_VWING:
            wman->shadow = shadows_Create(0.2f, 0.15f, SHADOW_TYPE_VWING);
            break;
        case CRAFT_SPEEDER:
            wman->shadow = shadows_Create(0.125f, 0.125f, SHADOW_TYPE_SPEEDER);
            break;
        case CRAFT_FALCON:
            wman->shadow = NULL;
            break;
        case CRAFT_TIE_INTER:
            wman->shadow = NULL;
            break;
        case CRAFT_T16:
            wman->shadow = shadows_Create(0.25f, 0.25f, SHADOW_TYPE_T16);
            break;
        }
        wman->updates_out_of_range = 0;
        break;
    }

    case MSG_DELETE:
        wingmen_StopWingSound(wman);
        if (wman->shadow != NULL) {
            gsys_free(wman->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(wman->ai, false, (l3d_object *)wman->l3dParam, false, &wman->l3dParam->DestroyEvent);
        ai_sys_Destroy(&wman->ai);
        object_FreeInstance(wman->inst);
        break;

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        /* deleted by an update that finds its flag clear or its counter below the count */
        if ((wman->l3dParam->ValidateFlag != 0 && game_flags[wman->l3dParam->ValidateFlag] == 0) ||
            (wman->l3dParam->ValidateCounter != 0 &&
             game_counters[wman->l3dParam->ValidateCounter] < wman->l3dParam->ValidateCount)) {
            message_DeleteObject(obj->id);
            return 1;
        }
        trigger_UpdateSpheres(&wman->common, dt, wman->l3dParam->Spheres);
        switch (wman->State) {
        case WINGMAN_STATE_STILL:
            break;
        case WINGMAN_STATE_FLYING:
            ai_movement_Update(wman->ai, dt);
            if (wman->Type == CRAFT_XWING) {
                wingmen_UpdateWings(wman, dt);
            }
            obj_common_MakeMatrix(&wman->inst->parts[0].matrix, &wman->common, wman->scale);
            ai_UpdateTarget(wman->ai, wman->l3dParam->TargetClass, wman->l3dParam->TargetClass2, dt);
            if (ai_IsTargetInFireCone(wman->ai) == true) {
                ai_UpdateGun(wman->ai, dt, 0, 0);
            }
            wingmen_PlaySpeech(wman, dt, WINGMAN_SPEECH_FLYING);
            break;
        case WINGMAN_STATE_FALLING:
        case WINGMAN_STATE_SLIDING:
            wingmen_UpdateCrash(wman, dt);
            break;
        case WINGMAN_STATE_WRECK:
            wingmen_PlaySpeech(wman, dt, WINGMAN_SPEECH_WRECK);
            break;
        }
        if (wman->l3dParam->OnMapGrid != 0) {
            if (wman->State == WINGMAN_STATE_FLYING || wman->State == WINGMAN_STATE_WRECK) {
                if (l3d_IsObjectInRange(&wman->common)) {
                    wman->updates_out_of_range = 0;
                } else {
                    wman->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
                    if (wman->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                        message_DeleteObject(obj->id);
                        return 1;
                    }
                }
                ai_sys_CheckRemove(wman->ai);
            }
        } else {
            wman->updates_out_of_range = 0;
            ai_sys_CheckRemove(wman->ai);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        object_DrawInstance(draw->view, wman->inst, &wman->common.pos, wman->radius);
        if (wman->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &wman->common, wman->shadow);
        }
        break;
    }

    case MSG_COLLISION: {
        COLLISION_MSG *collision;

        collision = data;
        if (collision->ObjectID != NODE_NIL) {
            obj_common *other;
            hal_vec3 push;
            float dist;

            /* a push of half a unit away from the other object */
            other = message_GetCommon(collision->ObjectID);
            push.x = wman->common.pos.x - other->pos.x;
            push.y = wman->common.pos.y - other->pos.y;
            push.z = wman->common.pos.z - other->pos.z;
            dist = hal_vec_Length(&push);
            if (dist > 0.0f) {
                push.x = push.x / dist * 0.5f;
                push.y = push.y / dist * 0.5f;
                push.z = push.z / dist * 0.5f;
                ai_movement_Push(wman->ai, &push);
            }
        }
        wman->collided = true;
        wingmen_PlayCollisionSound(wman);
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(wman->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            /* the first damage after a collision goes without the hit sound */
            if (!wman->collided) {
                wingmen_PlayHitSound(wman);
            }
            wman->collided = false;
            if (hit->ShotID != NODE_NIL && hit->ShooterID != add_craft_GetPlayerID(0)) {
                wingmen_PlaySpeech(wman, 0.0f, WINGMAN_SPEECH_HIT);
            }
            if (ai_ApplyDamage(wman->ai, hit->Damage) <= 0) {
                obj_common belly;

                object_GetPoint(wman->inst, "zb", 0, &belly, NULL, 0);
                wman->ground_offset = belly.pos.y - wman->common.pos.y;
                wman->State = WINGMAN_STATE_FALLING;
                wingmen_PlaySpeech(wman, 0.0f, WINGMAN_SPEECH_SHOT_DOWN);
                wingmen_CreateCrashSmoke(wman);
                message_LeaveGroup(wman->hit_node, obj);
                message_LeaveGroup(wman->radar_node, obj);
                message_LeaveGroup(wman->side_node, obj);
                if (wman->class5_node != NODE_NIL) {
                    message_LeaveGroup(wman->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    wman->l3dParam->DestroyEvent.SetFlag, wman->l3dParam->DestroyEvent.SetFlag_to,
                    wman->l3dParam->DestroyEvent.ModCount, wman->l3dParam->DestroyEvent.ModAmount,
                    wman->l3dParam->DestroyEvent_ModCount2, wman->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_MakeUntargetable(obj);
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
        case AI_EVENT_PLAYER_HIT:
            wingmen_PlaySpeech(wman, 0.0f, WINGMAN_SPEECH_PLAYER_HIT);
            break;

        case AI_EVENT_START_WAIT:
            ai_movement_SetWait(wman->ai, ev->Kind.Wait.Time, ev->Kind.Wait.Flag, ev->Kind.Wait.FlagValue,
                                ev->Kind.Wait.Counter, ev->Kind.Wait.Count);
            break;

        case AI_EVENT_SET_WEAPON:
            wman->Weapon = (uchar)ev->Kind.Weapon.Weapon;
            break;

        case AI_EVENT_USER_PARAMS:
            if (ev->Kind.User.Event == WINGMAN_EVENT_WINGS && wman->Type == CRAFT_XWING) {
                if ((int)ev->Kind.User.Param1 == 0) {
                    wman->WingSpeed = -1.0f;
                    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.0f, 0,
                                  FX_WINGS_CLOSE, 90, 0);
                } else {
                    wman->WingSpeed = 1.0f;
                    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.0f, 0,
                                  FX_WINGS_OPEN, 90, 0);
                }
            }
            break;

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(wman->ai) > 0) {
                /* note: the groups of the vehicles, and the radar groups that vehicles, TIEs and turrets share,
                   while a new wingman joins those of the flyers and of the wingmen */
                message_LeaveGroup(wman->radar_node, obj);
                wman->radar_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(wman->side_node, obj);
                wman->side_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (wman->class5_node != NODE_NIL) {
                    message_LeaveGroup(wman->class5_node, obj);
                    if (wman->l3dParam->Class5Target != 0) {
                        wman->class5_node = message_JoinGroup(
                            group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(wman->ai, ev->Kind.Data[0]);
            }
            break;
        }
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;

    case MSG_GET_TYPE: {
        OBJECT_TYPE_MSG *answer;

        answer = data;
        answer->Type = L3D_TYPE_WINGMAN;
        return 1;
    }
    }
    return 1;
}

/* Sets up the AI that ai_sys_Create has made for a wingman, from the wingman's level record: health, targeting,
   side and state, and an X-wing's wings. A wingman without health is a wreck, which has neither targeting nor
   side and says nothing. vars and data are not read. */
void __cdecl wingmen_InitAI(message_obj *obj, void *vars, void *data)
{
    WINGMAN_OBJECT_VARS *wman;
    l3d_wingman *l3dParam;

    wman = obj->data;
    l3dParam = wman->l3dParam;
    memset(&wman->speech, 0, sizeof(wman->speech));
    if (ai_SetupHealth(wman->ai, l3dParam->Health, l3dParam) > 0) {
        ai_SetupTargeting(wman->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                          l3dParam->FireAngle[game_difficulty], l3dParam->FireRange[game_difficulty]);
        ai_SetSide(wman->ai, l3dParam->Side);
        wman->State = WINGMAN_STATE_STILL;
    } else {
        wman->State = WINGMAN_STATE_WRECK;
        wman->speech.WreckSaid = true;
    }
    wman->Weapon = WINGMAN_WEAPON_LASER;
    wman->collided = false;
    switch (l3dParam->CraftType) {
    case CRAFT_XWING:
        if (l3dParam->WingsOpen == 0) {
            wman->WingAngle = 0.0f;
            wman->WingPos = 0.0f;
        } else {
            wman->WingAngle = WINGMAN_OPEN_WING_ANGLE;
            wman->WingPos = 1.0f;
        }
        wman->WingSpeed = 0.0f;
        wman->tnode_Wing1 = object_FindTNode(wman->inst, "wngrot_a", NULL);
        wman->tnode_Wing2 = object_FindTNode(wman->inst, "wngrot_b", NULL);
        wman->snd_on = false;
        break;
    }
}

/* Sets up the first of the AI's own guns for the wingman's Type, with the times of its level record, and sets
   GunIndex back to 0. Another Type gets no gun. */
void __cdecl wingmen_SetupGun(WINGMAN_OBJECT_VARS *wman)
{
    l3d_wingman *l3dParam;

    l3dParam = wman->l3dParam;
    wman->GunIndex = 0;
    wman->field_0x5f = 0;
    switch (wman->Type) {
    case CRAFT_XWING:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireXwing, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_YWING:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireYwing, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_AWING:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireAwing, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_VWING:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireVwing, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_SPEEDER:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireSpeeder, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_FALCON:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireFalcon, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_TIE_INTER:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireTie, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    case CRAFT_T16:
        ai_SetupGun(wman->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    wingmen_FireT16, 0, wingmen_shot_speeds[wman->Type], WINGMAN_GUN_RANGE, 0.0f);
        break;
    }
}

/* Plays the sound of a hit at the wingman. */
void __cdecl wingmen_PlayHitSound(WINGMAN_OBJECT_VARS *wman)
{
    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 14.0f, 0.4f, 0, FX_CRAFT_HIT, 126, 90);
}

/* Plays the sound of a collision at the wingman. */
void __cdecl wingmen_PlayCollisionSound(WINGMAN_OBJECT_VARS *wman)
{
    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 14.0f, 0.4f, 0, FX_CRAFT_HIT_OBJECT, 126, 90);
}

/* The gun function of an X-wing: fires a missile or a torpedo from the two "scnd" points in turn, anything else
   from the four gun points in turn, with a sound when the shot was fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireXwing(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    int point_index;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    point_index = 0;
    switch (wman->Weapon) {
    default:
        switch (wman->GunIndex) {
        case 0:
            point_name = "a";
            point_index = 0;
            break;
        case 1:
            point_name = "a";
            point_index = 1;
            break;
        case 2:
            point_name = "b";
            point_index = 0;
            break;
        case 3:
            point_name = "b";
            point_index = 1;
            break;
        }
        wman->GunIndex = (wman->GunIndex + 1) & 3;
        object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
        fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
        if (fired == true) {
            if (wman->Weapon == WINGMAN_WEAPON_ION) {
                sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_WINGMAN_ION, 120,
                              60);
            } else {
                sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90,
                              40);
            }
        }
        break;

    case WINGMAN_WEAPON_MISSILE:
    case WINGMAN_WEAPON_HOMING_MISSILE:
    case WINGMAN_WEAPON_TORPEDO:
        /* wingmen_FireWeapon plays their sound */
        point_name = "scnd";
        wman->GunIndex = (wman->GunIndex & 1) ^ 1;
        point_index = wman->GunIndex;
        object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
        wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
        break;
    }
    return 0;
}

/* Fires a WINGMAN_WEAPON_ weapon from from, which it first turns toward the AI's target by up to the level
   record's MaxTurn degrees; any other number fires the laser. Nothing is fired where something that is no target
   is in the way, and the result is false. Missiles, bombs and torpedoes get their sound here, the laser's and the
   ion cannon's are left to the caller. A bomb starts with from's velocity, which no other weapon reads. unused is
   not read. */
bool __cdecl wingmen_FireWeapon(WINGMAN_OBJECT_VARS *wman, obj_common *from, int unused, int weapon)
{
    bool fired;
    float max_turn;
    float ground_dist;

    fired = false;
    max_turn = wman->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(wman->ai, from, wingmen_shot_speeds[wman->Type], max_turn);
    }
    if (ai_IsLineOfFireClear(wman->ai, from, 0, &ground_dist) == true) {
        fired = true;
        switch (weapon) {
        default:
            ai_FireWeapon(wman->ai, weapon == WINGMAN_WEAPON_ION ? WEAPON_ION : WEAPON_LASER, from,
                          &wingmen_shot_scales[wman->Type], 1, wingmen_shot_speeds[wman->Type], ground_dist);
            break;

        case WINGMAN_WEAPON_MISSILE:
            ai_FireWeapon(wman->ai, WEAPON_MISSILE, from, NULL, 0, WINGMAN_MISSILE_SPEED, ground_dist);
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 18.0f, 0.2f, 0, FX_WINGMAN_MISSILE, 120,
                          0);
            break;

        case WINGMAN_WEAPON_HOMING_MISSILE: {
            MISSILE_MSG homing;
            ushort missile;

            homing.Type = WEAPON_SET_TARGET;
            homing.TargetID = ai_GetTargetID(wman->ai);
            homing.SteerInterval = 0.0f;
            homing.MaxActiveTime = 10.0f;
            homing.MaxSpeed = WINGMAN_MISSILE_SPEED;
            homing.TurnRate = -1.0f;
            homing.AvoidGround = false;
            missile = ai_FireWeapon(wman->ai, WEAPON_MISSILE, from, NULL, 1, WINGMAN_MISSILE_SPEED, 0.0f);
            if (missile != NODE_NIL) {
                message_Send(missile, MSG_WEAPON_SET, &homing);
            }
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 18.0f, 0.2f, 0, FX_WINGMAN_MISSILE, 120,
                          0);
            break;
        }

        case WINGMAN_WEAPON_BOMB:
            ai_FireWeapon(wman->ai, WEAPON_BOMB, from, NULL, 0, 0.0f, 0.0f);
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 18.0f, 0.2f, 0, FX_WINGMAN_BOMB, 120, 0);
            break;

        case WINGMAN_WEAPON_TORPEDO:
            ai_FireWeapon(wman->ai, WEAPON_TORPEDO, from, NULL, 1, WINGMAN_MISSILE_SPEED, ground_dist);
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 18.0f, 0.2f, 0, FX_WINGMAN_MISSILE, 120,
                          0);
            break;
        }
    }
    return fired;
}

/* The gun function of a Y-wing: the ion cannon fires from "scnd", a bomb falls from "zb", and any other weapon
   fires from the two "a" points in turn, where a regular shot (shot 0) asks for one more a thirtieth of a second
   later. Returns 0. */
int __cdecl wingmen_FireYwing(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    int point_index;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    point_index = 0;
    switch (wman->Weapon) {
    default:
        switch (wman->GunIndex) {
        case 0:
            point_name = "a";
            point_index = 0;
            break;
        case 1:
            point_name = "a";
            point_index = 1;
            break;
        }
        wman->GunIndex ^= 1;
        object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
        fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
        if (shot == 0) {
            ai_QueueGunShot(wman->ai, 0.033333335f, 0);
        }
        if (fired == true) {
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
        }
        break;

    case WINGMAN_WEAPON_ION:
        /* note: where the lasers have left GunIndex at 1, object_GetPoint gets a NULL name, which it reads */
        switch (wman->GunIndex) {
        case 0:
            point_name = "scnd";
            point_index = 0;
            break;
        }
        object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
        fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
        if (fired == true) {
            sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_WINGMAN_ION, 120, 60);
        }
        break;

    case WINGMAN_WEAPON_BOMB:
        point_name = "zb";
        point_index = 0;
        object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
        muzzle.vel.x = wman->common.vel.x;
        muzzle.vel.y = wman->common.vel.y + 4.0f; /* down */
        muzzle.vel.z = wman->common.vel.z;
        wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
        break;
    }
    return 0;
}

/* The gun function of an A-wing: fires its weapon from "a" and "b" in turn, with the laser's sound when the shot
   was fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireAwing(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    int point_index;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    point_index = 0;
    switch (wman->GunIndex) {
    case 0:
        point_name = "a";
        point_index = 0;
        break;
    case 1:
        point_name = "b";
        point_index = 0;
        break;
    }
    wman->GunIndex ^= 1;
    object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
    fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    if (fired == true) {
        sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
    }
    return 0;
}

/* The gun function of a V-wing: fires its weapon from the two "a_b" points in turn, with the laser's sound when
   the shot was fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireVwing(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    int point_index;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    point_index = 0;
    switch (wman->GunIndex) {
    case 0:
        point_name = "a_b";
        point_index = 0;
        break;
    case 1:
        point_name = "a_b";
        point_index = 1;
        break;
    }
    wman->GunIndex ^= 1;
    object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
    fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    if (fired == true) {
        sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
    }
    return 0;
}

/* The gun function of a speeder: fires its weapon from both "ab" points at once, with one laser sound when either
   shot was fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireSpeeder(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    object_GetPoint(wman->inst, "ab", 0, &muzzle, NULL, 0);
    fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    object_GetPoint(wman->inst, "ab", 1, &muzzle, NULL, 0);
    fired |= wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    if (fired == true) {
        sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
    }
    return 0;
}

/* The gun function of the Falcon: fires its weapon from both points of "a_b" at once, the next time from both of
   "c_d", with one sound when either shot was fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireFalcon(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    switch (wman->GunIndex) {
    case 0:
        point_name = "a_b";
        break;
    case 1:
        point_name = "c_d";
        break;
    }
    wman->GunIndex ^= 1;
    object_GetPoint(wman->inst, point_name, 0, &muzzle, NULL, 0);
    fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    object_GetPoint(wman->inst, point_name, 1, &muzzle, NULL, 0);
    fired |= wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    if (fired == true) {
        sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_FALCON_LASER, 110, 60);
    }
    return 0;
}

/* The gun function of a TIE: fires nothing. Returns 1, after which the AI does not call it again. */
int __cdecl wingmen_FireTie(message_obj *obj, int shot)
{
    return 1;
}

/* The gun function of a T-16: fires its weapon from the two "a_b" points in turn, with a sound when the shot was
   fired. shot is not read. Returns 0. */
int __cdecl wingmen_FireT16(message_obj *obj, int shot)
{
    WINGMAN_OBJECT_VARS *wman;
    char *point_name;
    int point_index;
    obj_common muzzle;
    bool fired;

    wman = obj->data;
    point_name = NULL;
    point_index = 0;
    switch (wman->GunIndex) {
    case 0:
        point_name = "a_b";
        point_index = 0;
        break;
    case 1:
        point_name = "a_b";
        point_index = 1;
        break;
    }
    wman->GunIndex ^= 1;
    object_GetPoint(wman->inst, point_name, point_index, &muzzle, NULL, 0);
    fired = wingmen_FireWeapon(wman, &muzzle, 0, wman->Weapon);
    if (fired == true) {
        sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 20.0f, 0.2f, 0, FX_T16_LASER, 100, 50);
    }
    return 0;
}

/* Queues a radio line of the wingman, in the voice its level record gives it (0 to 6), for an event:
   WINGMAN_SPEECH_HIT: a line for the first hit and one for the first that comes at least 30 seconds
   later, then none; and once a line about the damage, when his health is at 50% or less
   (wingmen_Handler asks before it takes the hit's damage off).
   WINGMAN_SPEECH_FLYING, asked for in every update: once a line, 5 to 29.5 seconds after the first
   call, by voices 0 and 4 only, and lost when another line is queued then.
   WINGMAN_SPEECH_SHOT_DOWN: a line, one of several for some voices.
   WINGMAN_SPEECH_WRECK, asked for in every update: once a line, 3 to 5 seconds after the first call;
   wingmen_InitAI sets WreckSaid for a wingman created without health, who says none.
   Other events do nothing, nor does any while the game is not being played or for WINGMAN_VOICE_NONE.
   dt is not read. */
void __cdecl wingmen_PlaySpeech(WINGMAN_OBJECT_VARS *wman, float dt, int event)
{
    WINGMAN_SPEECH *speech;
    float delay;
    int line;
    int damage_line;

    if (game_loop_state != GAME_LOOP_PLAYING || wman->l3dParam->Voice == WINGMAN_VOICE_NONE) {
        return;
    }

    speech = &wman->speech;
    delay = 0.0f;
    line = -1;
    switch (event) {
    case WINGMAN_SPEECH_HIT:
        damage_line = -1;
        switch (wman->l3dParam->Voice) {
        case 0:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_WE00R17;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_WE00R73;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_WE00R27;
            }
            break;
        case 1:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_DA00R20;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_DA00R17;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_DA00R23;
            }
            break;
        case 2:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_ZE00R04;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_ZE00R01;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_ZE00R07;
            }
            break;
        case 3:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_JA00R04;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_JA00R01;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_JA00R07;
            }
            break;
        case 4:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_KM00R21;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_KM00R14;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_KM00R36;
            }
            break;
        case 5:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_M100R04;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_M100R01;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_M100R07;
            }
            break;
        case 6:
            if (speech->HitTime == 0.0f) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_DELAY;
                line = SPEECH_FE00R01;
            } else if (game_time - speech->HitTime >= speech->HitDelay) {
                speech->HitTime = game_time;
                speech->HitDelay = HIT_LINE_NEVER;
                line = SPEECH_FE00R04;
            }
            if (speech->DamagedSaid == 0 && ai_GetHealthPercent(wman->ai) <= 50.0f) {
                speech->DamagedSaid = 1;
                damage_line = SPEECH_FE00R07;
            }
            break;
        }
        if (line != -1) {
            SpeechQueueLine(line, CRAFT_SPEECH_VOLUME, delay, 0);
        }
        if (damage_line != -1) {
            SpeechQueueLine(damage_line, CRAFT_SPEECH_VOLUME, delay, 0);
        }
        break;

    case WINGMAN_SPEECH_FLYING:
        if (speech->FlyingSaid == 0) {
            if (speech->FlyingTime == 0.0f) {
                speech->FlyingTime = game_time + 5.0f + (float)(rand() % 8) * 3.5f;
            }
            if (game_time >= speech->FlyingTime) {
                speech->FlyingSaid = 1;
                switch (wman->l3dParam->Voice) {
                case 0:
                    line = SPEECH_WE00R23;
                    break;
                case 4:
                    line = SPEECH_KM00R37;
                    break;
                }
                if (line != -1) {
                    SpeechQueueLine(line, CRAFT_SPEECH_VOLUME, delay, SPEECH_IF_EMPTY | SPEECH_SUBTITLE);
                }
            }
        }
        break;

    case WINGMAN_SPEECH_SHOT_DOWN:
        switch (wman->l3dParam->Voice) {
        case 0:
            line = rand() % 6 + SPEECH_WE00R42a;
            break;
        case 1:
            line = rand() % 5 + SPEECH_DA00R13a;
            break;
        case 2:
            line = rand() % 3 + SPEECH_ZE00R13a;
            break;
        case 3:
            line = SPEECH_JA00R13a;
            break;
        case 4:
            line = rand() % 4 + SPEECH_KM00R42A;
            break;
        case 5:
            line = rand() % 6 + SPEECH_M100R13a;
            break;
        case 6:
            line = SPEECH_FE00R13;
            break;
        }
        if (line != -1) {
            SpeechQueueLine(line, CRAFT_SPEECH_VOLUME, delay, SPEECH_SUBTITLE);
        }
        break;

    case WINGMAN_SPEECH_WRECK:
        if (speech->WreckSaid == 0) {
            if (speech->WreckTime == 0.0f) {
                speech->WreckTime = (float)(game_time + fabs(((float)(rand() & 127) - 64.0f) / 32.0f) + 3.0);
            }
            if (game_time >= speech->WreckTime) {
                speech->WreckSaid = 1;
                switch (wman->l3dParam->Voice) {
                case 0:
                    line = SPEECH_WE00R20;
                    break;
                case 1:
                    line = SPEECH_DA00R18;
                    break;
                case 2:
                    line = SPEECH_ZE00R02;
                    break;
                case 3:
                    line = SPEECH_JA00R02;
                    break;
                case 4:
                    line = SPEECH_KM00R20;
                    break;
                case 5:
                    line = SPEECH_M100R02;
                    break;
                case 6:
                    line = SPEECH_FE00R02;
                    break;
                }
                if (line != -1) {
                    SpeechQueueLine(line, CRAFT_SPEECH_VOLUME, delay, SPEECH_SUBTITLE);
                }
            }
        }
        break;
    }
}

/* Starts the trail of a wingman that was shot down: three emitters that follow the object, of 20
   particles a second each. The first two end after 80 particles, the third after 20, and all of them
   when the object is gone. */
void __cdecl wingmen_CreateCrashSmoke(WINGMAN_OBJECT_VARS *wman)
{
    particle_desc desc;
    hal_vec3 offset;
    ushort emitter;

    particle_InitDesc(&desc, &wman->common, 0);
    desc.frames = &particle_mats[12];
    desc.num_frames = 2;
    desc.colors = particle_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = 85;
    desc.end_size = 256;
    desc.field_0x58 = 1.0f;
    desc.flags |= PARTICLE_FOLLOW_DIR;
    desc.velocity.x = desc.velocity.z = -1.0f;
    desc.velocity.y = -0.4f;
    desc.spread_dir = 5;
    desc.spread_side = 5;
    desc.radius = 0.1f;
    desc.drag = 0.8f;
    desc.mesh_flags |= EFFECT_MESH_FORMAT;
    desc.rate = 20.0f;
    desc.life = 1.2f;
    desc.count = 80;
    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = -0.2f;
    offset.y = 0.05f;
    particle_FollowObject(emitter, wman->ai->Common_MyID, &offset, 0.0f);

    particle_InitDesc(&desc, &wman->common, 0);
    desc.frames = &particle_mats[6];
    desc.num_frames = 6;
    desc.colors = particle_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = 4;
    desc.end_size = 4;
    desc.field_0x58 = 1.0f;
    desc.flags |= PARTICLE_FOLLOW_DIR;
    desc.flags &= ~PARTICLE_TRANSPARENT;
    desc.velocity.x = desc.velocity.z = -1.0f;
    desc.velocity.y = -0.4f;
    desc.spread_dir = 5;
    desc.spread_side = 5;
    desc.radius = 0.1f;
    desc.drag = 0.8f;
    desc.rate = 20.0f;
    desc.life = 1.2f;
    desc.count = 80;
    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = -0.2f;
    offset.y = 0.05f;
    particle_FollowObject(emitter, wman->ai->Common_MyID, &offset, 0.0f);

    particle_InitDesc(&desc, &wman->common, 0);
    desc.frames = particle_mats;
    desc.num_frames = 6;
    desc.colors = particle_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = 8;
    desc.end_size = 21;
    desc.field_0x58 = 1.0f;
    desc.flags |= PARTICLE_FOLLOW_DIR;
    desc.flags &= ~PARTICLE_TRANSPARENT;
    desc.velocity.x = desc.velocity.z = 0.0f;
    desc.velocity.y = 0.5f;
    desc.spread_dir = 5;
    desc.spread_side = 5;
    desc.radius = 0.1f;
    desc.drag = 0.0f;
    desc.rate = 20.0f;
    desc.life = 0.5f;
    desc.count = 20;
    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = -0.2f;
    offset.y = 0.05f;
    particle_FollowObject(emitter, wman->ai->Common_MyID, &offset, 0.0f);
}

/* Moves a wingman that was shot down for dt seconds, and sets his model's matrix.
   Falling: he gains 1.2 a second of speed downwards; while his nose is less than 22.5 degrees below
   the horizon, each 1/30 second turns him by 2 degrees about the world's z axis, which drops the nose or
   lifts it by his heading, and then drops it by 0.6 degrees. On the ground he starts to slide, and his
   engine sound and his shadow are deleted.
   Sliding, or in any other state: he follows the ground, slows down by 4% in 1/30 second, or by 10%
   where he comes higher up than highest_y, and tilts toward ground.normal, which has half the ground's
   slope, by up to 5 degrees in 1/30 second while he is more than 2 degrees off it, with a crash sound every
   half second. When 3 seconds have passed since the impact or since he last ran into an object, he
   stays where he is as a wreck, with the sound of an explosion, and his level record gets his place and
   angles, unless a generator made him.
   The first object found in his way gets 10 of damage. Always returns 0.
   In the original these turns and the slowing down belong to each update, however short dt is. */
int __cdecl wingmen_UpdateCrash(WINGMAN_OBJECT_VARS *wman, float dt)
{
    obj_common *common;
    hal_vec3 down;
    ray_hit ground; /* the ground's point at the wingman's x and z, and a unit vector into the ground there,
                       which leans from the vertical with half the slope (see hmap_GetHeight) */
    hal_vec3 pitch_axis;
    hal_vec3 tilt_axis;
    hal_quat pitch;
    hal_quat spin;
    hal_quat rot;
    float ground_y;
    float angle;
    float frames; /* how many thirtieths of a second dt is */

    frames = frame_time_Frames(dt);
    /* y points down */
    down.x = 0.0f;
    down.y = 1.0f;
    down.z = 0.0f;
    common = &wman->common;

    if (wman->State == WINGMAN_STATE_FALLING) {
        common->vel.y += 1.2f * dt;
        angle = hal_Acos(hal_vec_Dot(&down, &wman->common.dir)) * DEG_PER_RAD;
        if (angle > 67.5f) {
            hal_vec_Cross(&pitch_axis, &wman->common.dir, &down);
            if (hal_vec_Length(&pitch_axis) > 0.0001f) {
                hal_quat_SetCardinalAxisAngle(&spin, CARDINAL_AXIS_Z, 2.0f * frames);
                /* always 0.6: the angle is above 67.5 here */
                hal_quat_SetAxisAngleNormalized(&pitch, &pitch_axis, (angle > 0.6f ? 0.6f : angle) * frames);
                hal_quat_Multiply(&pitch, &spin, &rot);
                hal_quat_RotateVector(&rot, &wman->common.dir, &wman->common.dir);
                hal_quat_RotateVector(&rot, &wman->common.down, &wman->common.down);
            }
        }
        common->pos.x += common->vel.x * dt;
        common->pos.y += common->vel.y * dt;
        common->pos.z += common->vel.z * dt;
        ai_movement_CheckCollision(wman->ai, dt, 10);
        obj_common_Orthonormalize(&wman->common);

        ground_y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, &ground);
        /* note: ground_offset is subtracted here as in the line that puts him on the ground, so
           with an offset above 0 he hits it only once he is that far under the ground */
        if (common->pos.y - wman->ground_offset >= ground_y) {
            wman->highest_y = ground_y;
            common->pos.y = ground_y - wman->ground_offset;
            wman->slide_time = 0.0f;
            wman->State = WINGMAN_STATE_SLIDING;
            wingmen_PlayCrashSound(wman);
            wman->crash_sound_timer = 0.5f;
            if (wman->engine_sound != NODE_NIL) {
                message_DeleteObject(wman->engine_sound);
                wman->engine_sound = NODE_NIL;
            }
            if (wman->shadow != NULL) {
                gsys_free(wman->shadow);
                wman->shadow = NULL;
            }
        }
    } else {
        wman->slide_time += dt;
        if (wman->slide_time < 3.0f) {
            common->pos.x += common->vel.x * dt;
            common->pos.z += common->vel.z * dt;
            common->pos.y = hmap_GetHeight(common->pos.x, common->pos.z, &hmap_reserved, &ground) - wman->ground_offset;
            if (common->pos.y < wman->highest_y) {
                /* until slide_time, which a collision sets back to 0, is 2 seconds, he turns about his own
                   vertical axis too, by 2 degrees in 1/30 second */
                if (wman->slide_time < 2.0f) {
                    hal_quat_SetAxisAngle(&rot, &wman->common.down, 2.0f * frames);
                    hal_quat_RotateVector(&rot, &wman->common.dir, &wman->common.dir);
                    hal_quat_RotateVector(&rot, &wman->common.down, &wman->common.down);
                    obj_common_Orthonormalize(&wman->common);
                }
                wman->highest_y = common->pos.y;
                common->vel.x *= frame_time_Keep(0.9f, dt);
                common->vel.z *= frame_time_Keep(0.9f, dt);
            } else {
                common->vel.x *= frame_time_Keep(0.96f, dt);
                common->vel.z *= frame_time_Keep(0.96f, dt);
            }

            angle = hal_Acos(hal_vec_Dot(&ground.normal, &wman->common.down)) * DEG_PER_RAD;
            if (angle > 2.0f) {
                hal_vec_Cross(&tilt_axis, &wman->common.down, &ground.normal);
                if (hal_vec_Length(&tilt_axis) > 0.0001f) {
                    hal_quat_SetAxisAngleNormalized(&rot, &tilt_axis, angle > 5.0f * frames ? 5.0f * frames : angle);
                    hal_quat_RotateVector(&rot, &wman->common.dir, &wman->common.dir);
                    hal_quat_RotateVector(&rot, &wman->common.down, &wman->common.down);
                    obj_common_Orthonormalize(&wman->common);
                }
            }

            wman->crash_sound_timer -= dt;
            if (wman->crash_sound_timer <= 0.0f) {
                wman->crash_sound_timer = 0.5f;
                wingmen_PlayCrashSound(wman);
            }
            if (ai_movement_CheckCollision(wman->ai, dt, 10) == true) {
                wman->slide_time = 0.0f;
            }
        } else {
            ai_SaveL3DPosition(wman->ai, (l3d_object *)wman->l3dParam);
            wman->State = WINGMAN_STATE_WRECK;
            wingmen_PlayExplosionSound(wman);
        }
    }
    obj_common_MakeMatrix(&wman->inst->parts[0].matrix, &wman->common, wman->scale);
    return 0;
}

/* Plays the sound of a wingman hitting the ground, at his place; repeated while he slides. */
void __cdecl wingmen_PlayCrashSound(WINGMAN_OBJECT_VARS *wman)
{
    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 14.0f, 0.2f, 0, FX_IMPACT, 115, 40);
}

/* Plays the explosion of a wingman that becomes a wreck, at his place. */
void __cdecl wingmen_PlayExplosionSound(WINGMAN_OBJECT_VARS *wman)
{
    sndAddEmitter(NULL, &wman->common.pos.x, &wman->common.vel.x, 24.0f, 0.5f, 0, FX_EXPLOSION, 126, 50);
}

/* Moves the X-wing's wings for dt seconds: WingPos goes on by WingSpeed a second and stops at 0 or 1,
   and WingAngle follows it from 0 to 10 degrees, slower at both ends; one wing node is turned by it
   and the other the opposite way. Also moves the wings' sound with the object while it plays.
   The object has to be an X-wing: wingmen_InitAI finds the two nodes for no other type. */
void __cdecl wingmen_UpdateWings(WINGMAN_OBJECT_VARS *wman, float dt)
{
    if (wman->WingSpeed > 0.0f) {
        wman->WingPos += wman->WingSpeed * dt;
        if (wman->WingPos > 1.0f) {
            wman->WingPos = 1.0f;
            wman->WingSpeed = 0.0f;
        }
        wman->WingAngle = (float)((1.0 - (cos(wman->WingPos * PI) + 1.0) / 2.0) * WINGMAN_OPEN_WING_ANGLE);
    } else if (wman->WingSpeed < 0.0f) {
        wman->WingPos += wman->WingSpeed * dt;
        if (wman->WingPos < 0.0f) {
            wman->WingPos = 0.0f;
            wman->WingSpeed = 0.0f;
        }
        wman->WingAngle = (float)((1.0 - (cos(wman->WingPos * PI) + 1.0) / 2.0) * WINGMAN_OPEN_WING_ANGLE);
    }
    hal_mtx_SetRotateZ(&wman->tnode_Wing1->matrix, wman->WingAngle);
    hal_mtx_SetRotateZ(&wman->tnode_Wing2->matrix, -wman->WingAngle);

    /* note: this module only ever clears snd_on, and nothing in it starts loop_snd */
    if (wman->snd_on != 0) {
        wman->snd_on = sndCheckEmitter(&wman->loop_snd);
        if (wman->snd_on != 0) {
            sndUpdateEmitter(&wman->loop_snd, &wman->common.pos.x, &wman->common.vel.x, wman->snd_vol);
        }
    }
}

/* Stops the sound of an X-wing's wings where it is still playing. */
void __cdecl wingmen_StopWingSound(WINGMAN_OBJECT_VARS *wman)
{
    if (wman->Type == CRAFT_XWING && wman->snd_on != 0) {
        if (sndCheckEmitter(&wman->loop_snd)) {
            wman->snd_on = 0;
            sndRemoveEmitter(&wman->loop_snd);
        }
    }
}
