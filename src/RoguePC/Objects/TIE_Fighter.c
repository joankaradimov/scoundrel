#include "rs3d_decls.h"

/* tie_fighter.c: the TIE fighter, interceptor and bomber, the TIE_D, and the cloud car (TIE_TCC), which is
   flown by the same code. A TIE follows a spline or chases the player inside an area, as its level record or
   an object generator says, and fires its lasers at the target of its AI; an event can have a bomber drop
   bombs. One that is shot down falls spinning until it hits the ground, the water or another object, or,
   after a close shot from the front by the player, blows up at once. */

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* made by message_CreateClone for an object generator */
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
#ifndef MSG_COLLISION
#define MSG_COLLISION 6 /* data: COLLISION_MSG */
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
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_USER_PARAMS
#define AI_EVENT_USER_PARAMS 0 /* Kind.User */
#endif
#ifndef AI_EVENT_TAKE_DAMAGE
#define AI_EVENT_TAKE_DAMAGE 6 /* Kind.Damage */
#endif
#ifndef AI_EVENT_COMMAND
#define AI_EVENT_COMMAND 7 /* Kind.Command */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

/* AI_EVENT_USER.Event, as a TIE bomber takes it */
/* Param1: how many; Param2: the seconds between two; Param3: 0 drops them straight down;
   Param4: their power; Param5: their blast radius */
#ifndef TIE_EVENT_DROP_BOMBS
#define TIE_EVENT_DROP_BOMBS 0
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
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
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif

/* AI_VARS.MoveFlags */
#ifndef MOVE_FLAG_NO_GROUND_PROBES
#define MOVE_FLAG_NO_GROUND_PROBES 0x40
#endif
#ifndef MOVE_FLAG_NO_OBJECT_PROBES
#define MOVE_FLAG_NO_OBJECT_PROBES 0x80
#endif

#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3 /* the category of a level record */
#endif

/* l3d_tie.BaseType; any other makes a TIE_FIGHTER */
#ifndef L3D_TYPE_TIE_INTERCEPTOR
#define L3D_TYPE_TIE_INTERCEPTOR 0x12
#endif
#ifndef L3D_TYPE_TIE_BOMBER
#define L3D_TYPE_TIE_BOMBER 0x13
#endif
#ifndef L3D_TYPE_TIE_D
#define L3D_TYPE_TIE_D 0x29
#endif
#ifndef L3D_TYPE_TIE_TCC
#define L3D_TYPE_TIE_TCC 0x43
#endif

/* TIE_OBJECT_VARS.Type */
#ifndef TIE_FIGHTER
#define TIE_FIGHTER 0 /* tie_fighter */
#endif
#ifndef TIE_INTERCEPTOR
#define TIE_INTERCEPTOR 1 /* tie_inter */
#endif
#ifndef TIE_BOMBER
#define TIE_BOMBER 2 /* tie_bomber */
#endif
#ifndef TIE_D
#define TIE_D 3 /* tie_d */
#endif
#ifndef TIE_TCC
#define TIE_TCC 4 /* v_tcc_hi */
#endif

/* TIE_OBJECT_VARS.State */
#ifndef TIE_STATE_START
#define TIE_STATE_START 0 /* until the first update */
#endif
#ifndef TIE_STATE_ACTIVE
#define TIE_STATE_ACTIVE 1
#endif
#ifndef TIE_STATE_FALLING
#define TIE_STATE_FALLING 2 /* shot down */
#endif
#ifndef TIE_STATE_CRASHED
#define TIE_STATE_CRASHED 3 /* explodes in the next update */
#endif
#ifndef TIE_STATE_SPLASHED
#define TIE_STATE_SPLASHED 4 /* throws up a column of water in the next update */
#endif
#ifndef TIE_STATE_DESTROYED
#define TIE_STATE_DESTROYED 5 /* has exploded; removed in the next update */
#endif

/* how a TIE goes down */
#ifndef TIE_END_EXPLODE
#define TIE_END_EXPLODE 0
#endif
#ifndef TIE_END_BURN
#define TIE_END_BURN 1 /* falls with smoke, explosions or fire */
#endif
#ifndef TIE_END_FALL
#define TIE_END_FALL 2
#endif

/* weapon types */
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef WEAPON_TIE_BOMB
#define WEAPON_TIE_BOMB 9
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif

/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif
#ifndef WEAPON_SET_BLAST_RADIUS
#define WEAPON_SET_BLAST_RADIUS 6
#endif

#ifndef SHOCK_BIG
#define SHOCK_BIG 1 /* a kind of shock wave */
#endif

/* shadow images */
#ifndef SHADOW_TYPE_TIE
#define SHADOW_TYPE_TIE 9
#endif
#ifndef SHADOW_TYPE_TIE_BOMBER
#define SHADOW_TYPE_TIE_BOMBER 13
#endif

/* sound effects */
#ifndef FX_TIE_DEATH
#define FX_TIE_DEATH 0x1
#endif
#ifndef FX_TIE_ENGINE
#define FX_TIE_ENGINE 0x7
#endif
#ifndef FX_TIE_LASER
#define FX_TIE_LASER 0xb
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_GTURRET_MISSILE
#define FX_GTURRET_MISSILE 0x30 /* the gun turret's sound of a missile; here a bomb is dropped */
#endif
#ifndef FX_T16_LASER
#define FX_T16_LASER 0x31 /* the T-16's laser, the cloud car's too */
#endif
#ifndef FX_TCC_ENGINE
#define FX_TCC_ENGINE 0x51
#endif
#ifndef FX_DROID_SPLASH
#define FX_DROID_SPLASH 0x73 /* the probe droid's fall into water; a TIE's too */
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
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* TIE_OBJECT_VARS.snd_pitch */
#ifndef TIE_PITCH_NEUTRAL
#define TIE_PITCH_NEUTRAL 0x2000
#endif
#ifndef TIE_PITCH_MAX
#define TIE_PITCH_MAX 0x3fff
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

#ifndef TIE_LASER_SPEED
#define TIE_LASER_SPEED 10.0f /* the speed a TIE's shots fly at */
#endif

/* A random number from -range up to, but not including, range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* The message handler of a TIE, of the type its level record's BaseType says; obj->data has to be memory for
   a TIE_OBJECT_VARS. Always returns 1.
   - MSG_NEW takes the place and the name of the spline to follow from the level record, whose address it
     keeps. A name that starts with '+' is instead that of an area to chase the player in, and one with '-'
     stands for neither: that TIE has no engine sound.
   - MSG_NEW_CLONE has the level record in the generator's message. If the generator picked a spline, the TIE
     starts there and follows it; if not, it starts at the place picked where the level record has a name with
     '+', and else at the world's origin, without a spline.
   - MSG_DELETE gives back what the TIE holds, and its level record.
   - MSG_UPDATE flies the TIE, has it fire and drop its bombs, or lets it fall. One that has crashed explodes or
     splashes and is deleted; one that tie_fighter_Die blew up is only deleted. One whose record has OnMapGrid is
     deleted too when it has been out of range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row.
   - MSG_DAMAGE takes the damage off the health, if there is any left, and deletes the shot in any case. With
     none left the TIE goes down, leaves the groups it is searched for in, and the flag and the counters of its
     DestroyEvent change.
   - MSG_COLLISION has ai_movement_Push push a TIE that follows a spline off it for two seconds, to the side
     away from the other object. note: from one straight above or below a level TIE the push goes toward it.
   - MSG_AI_EVENT has a bomber drop bombs, does the TIE damage, starts a chase or changes the side. */
int __cdecl tie_fighter_Handler(message_obj *obj, ushort msg, void *data)
{
    TIE_OBJECT_VARS *tie;

    tie = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        OBJGEN_NEW_MSG *gen_msg;
        l3d_tie *l3dParam;
        short type;
        char *spline_name;

        gen_msg = data; /* in MSG_NEW_CLONE */
        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(TIE_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(TIE_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\TIE_Fighter.c", 692);
        }
        if (obj->flags & OBJ_CLONE) {
            l3dParam = gen_msg->l3dCloneParam;
            tie->l3dParam = l3dParam;
        } else {
            tie->l3dParam = l3dParam;
        }
        switch (l3dParam->BaseType) {
        case L3D_TYPE_TIE_BOMBER:
            type = TIE_BOMBER;
            tie->inst = object_CreateInstance("tie_bomber");
            break;
        case L3D_TYPE_TIE_INTERCEPTOR:
            type = TIE_INTERCEPTOR;
            tie->inst = object_CreateInstance("tie_inter");
            break;
        case L3D_TYPE_TIE_D:
            type = TIE_D;
            tie->inst = object_CreateInstance("tie_d");
            break;
        case L3D_TYPE_TIE_TCC:
            type = TIE_TCC;
            tie->inst = object_CreateInstance("v_tcc_hi");
            break;
        default:
            type = TIE_FIGHTER;
            tie->inst = object_CreateInstance("tie_fighter");
            break;
        }
        if (tie->inst == NULL) {
            _assert("tie->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\TIE_Fighter.c", 725);
        }
        tie->inst->lod_dists = tie_fighter_lod_dists;

        if (msg == MSG_NEW) {
            tie->common.pos.x = l3dParam->position.x;
            tie->common.pos.y = l3dParam->position.y;
            tie->common.pos.z = l3dParam->position.z;
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            switch (gen_msg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                tie->common.pos = *gen_msg->AppearPos;
                spline_name = gen_msg->AppearName;
                break;
            default:
                spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
                if (spline_name != NULL && *spline_name == '+') {
                    tie->common.pos = *gen_msg->AppearPos;
                } else {
                    tie->common.pos.x = 0.0f;
                    tie->common.pos.y = 0.0f;
                    tie->common.pos.z = 0.0f;
                    spline_name = "-";
                }
                break;
            }
        }
        obj_common_SetAngles(&tie->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        tie->common.vel.x = tie->common.vel.y = tie->common.vel.z = 0.0001f;
        obj_common_MakeMatrixPerAxis(&tie->inst->parts[0].matrix, &tie->common, &l3dParam->scaling);
        obj->common = &tie->common;
        obj->inst = tie->inst;

        tie->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        tie->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        tie->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_FLYERS : GROUP_FRIENDLY_FLYERS], obj);
        if (l3dParam->Class5Target != 0) {
            tie->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            tie->class5_node = NODE_NIL;
        }
        ai_sys_Create(&tie->ai, 0, obj, tie_fighter_InitAI, msg == MSG_NEW ? NULL : gen_msg);
        tie->Type = type;
        tie->snd_on = false;

        if (*spline_name == '+') {
            ushort chase_flags;

            chase_flags = 0;
            ai_movement_StartChase(tie->ai, spline_name + 1, tie->l3dParam->SplineSpeed[game_difficulty],
                                   tie->l3dParam->ChaseTurnRate, tie->l3dParam->ChaseAggression);
            if (tie->l3dParam->NoGroundProbes != 0) {
                chase_flags |= MOVE_FLAG_NO_GROUND_PROBES;
            }
            if (tie->l3dParam->NoObjectProbes != 0) {
                chase_flags |= MOVE_FLAG_NO_OBJECT_PROBES;
            }
            ai_movement_SetFlags(tie->ai, chase_flags, (ushort)~chase_flags);
            if (type != TIE_TCC) {
                tie_fighter_StartEngineSound(tie);
            } else {
                tie_fighter_StartTccEngineSound(tie);
            }
        } else if (*spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\TIE_Fighter.c", 815);
            }
            ai_movement_StartSpline(tie->ai, Spline, tie->l3dParam->SplineSpeed[game_difficulty],
                                    tie->l3dParam->SplineStartTime, tie->l3dParam->SplineOffset,
                                    tie->l3dParam->SplineOffsetAngle, 2.0f);
            ai_movement_SetVariance(tie->ai, tie->l3dParam->SplineVariance, 2.0f, 10.0f);
            if (type != TIE_TCC) {
                tie_fighter_StartEngineSound(tie);
            } else {
                tie_fighter_StartTccEngineSound(tie);
            }
        }

        switch (tie->Type) {
        case TIE_INTERCEPTOR:
            tie->shadow = shadows_Create(0.22f, 0.35f, SHADOW_TYPE_TIE);
            break;
        case TIE_BOMBER:
            tie->shadow = shadows_Create(0.35f, 0.23f, SHADOW_TYPE_TIE_BOMBER);
            break;
        case TIE_D:
            tie->shadow = shadows_Create(0.22f, 0.35f, SHADOW_TYPE_TIE);
            break;
        case TIE_TCC:
            tie->shadow = NULL;
            break;
        default:
            tie->shadow = shadows_Create(0.24f, 0.24f, SHADOW_TYPE_TIE);
            break;
        }
        if (tie->shadow != NULL) {
            tie->shadow->fade_dist = 7.0f;
            tie->shadow->light_shift = 1.0f;
        }
        tie->updates_out_of_range = 0;
        tie->radius = tie->inst->obj->radius * tie->l3dParam->scaling.x;
        break;
    }

    case MSG_DELETE: {
        l3d_tie *l3dParam;

        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = tie->l3dParam;
        ai_ReleaseL3DParam(tie->ai, ai_GetHealth(tie->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        if (tie->snd_on) {
            sndRemoveEmitter(&tie->loop_snd);
        }
        if (tie->shadow != NULL) {
            gsys_free(tie->shadow);
        }
        ai_sys_Destroy(&tie->ai);
        object_FreeInstance(tie->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        trigger_UpdateSpheres(&tie->common, dt, tie->l3dParam->Spheres);
        switch (tie->State) {
        case TIE_STATE_START:
            tie->State = TIE_STATE_ACTIVE;
            /* fall through */
        case TIE_STATE_ACTIVE:
            ai_movement_Update(tie->ai, dt);
            ai_UpdateTarget(tie->ai, tie->l3dParam->TargetClass, TARGET_CLASS_NONE, dt);
            tie_fighter_UpdateBombs(tie, dt);
            break;

        case TIE_STATE_FALLING:
            tie_fighter_UpdateFall(tie, dt);
            break;

        case TIE_STATE_CRASHED:
            if (tie->Debris) {
                hal_vec3 debris_pos;
                hal_vec3 debris_vel;
                int count;
                int i;
                float life;
                float size;
                float rate;

                count = rand() % 2 + 3;
                for (i = 0; i < count; i++) {
                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, tie->radius / 2.0f, 90, 0, 0);
                    debris_pos.x += tie->common.pos.x;
                    debris_pos.y += tie->common.pos.y;
                    debris_pos.z += tie->common.pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.2f);
                    size = (float)(fabs(RANDOM_PLUS_MINUS(0.4f)) + 0.5f);
                    rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 27.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                }
            }
            sfx_holger_CreatePointShock(&tie->common.pos, NULL, NULL, 1.0f, 1.0f);
            explosions_CreateExplosion(&tie->common.pos, tie->radius * 4.0f);
            weapons_CreateExplosionLight(&tie->common.pos);
            if (tie->Type != TIE_TCC) {
                tie_fighter_PlayExplosionSound(tie);
            } else {
                tie_fighter_PlayTccExplosionSound(tie);
            }
            message_DeleteObject(obj->id);
            return 1;

        case TIE_STATE_SPLASHED: {
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            int count;
            int i;
            float life;
            float size;
            float rate;

            count = rand() % 3 + 5;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, tie->radius / 2.0f, 80, 0, 0);
                debris_pos.x += tie->common.pos.x;
                debris_pos.y += tie->common.pos.y;
                debris_pos.z += tie->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 1.5f, 3.5f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(1.0f)) + 1.0f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                sfx_jens_CreateSparks(&debris_pos, 0.1f, 0.4f);
            }
            sfx_jens_CreateWaterColumn(&tie->common.pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
            weapons_CreateExplosionLight(&tie->common.pos);
            if (tie->Type != TIE_TCC) {
                tie_fighter_PlaySplashSound(tie);
            } else {
                tie_fighter_PlayTccSplashSound(tie);
            }
            message_DeleteObject(obj->id);
            return 1;
        }

        case TIE_STATE_DESTROYED:
            message_DeleteObject(obj->id);
            return 1;
        }

        if (tie->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&tie->common) != 0) {
            tie->updates_out_of_range = 0;
        } else {
            tie->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (tie->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(tie->ai);
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        return 1;

    case MSG_DRAW: {
        DRAW_MSG *draw;
        ushort pitch;

        draw = data;
        switch (tie->State) {
        case TIE_STATE_FALLING:
            obj_common_MakeMatrix(&tie->inst->parts[0].matrix, &tie->common, tie->l3dParam->scaling.x);
            if (tie->snd_on) {
                sndUpdateEmitter(&tie->loop_snd, &tie->common.pos.x, &tie->common.vel.x, MAX_VOLUME);
                pitch = tie->snd_pitch;
                sndFXPitchBend(sndEmitterVoiceID(&tie->loop_snd), pitch);
            }
            break;
        case TIE_STATE_CRASHED:
            break;
        default:
            obj_common_MakeMatrix(&tie->inst->parts[0].matrix, &tie->common, tie->l3dParam->scaling.x);
            if (tie->snd_on) {
                sndUpdateEmitter(&tie->loop_snd, &tie->common.pos.x, &tie->common.vel.x, MAX_VOLUME);
            }
            break;
        }
        object_DrawInstance(draw->view, tie->inst, &tie->common.pos, tie->radius);
        if (tie->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &tie->common, tie->shadow);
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

            other = message_GetCommon(collision->ObjectID);
            push.x = tie->common.pos.x - other->pos.x;
            push.y = tie->common.pos.y - other->pos.y;
            push.z = tie->common.pos.z - other->pos.z;
            dist = hal_vec_Length(&push);
            if (dist > 0.0f) {
                push.x = push.x / dist * 0.5f;
                push.y = push.y / dist * 0.5f;
                push.z = push.z / dist * 0.5f;
                ai_movement_Push(tie->ai, &push);
            }
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(tie->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            if (tie->Type != TIE_TCC) {
                tie_fighter_PlayHitSound(tie);
            } else {
                tie_fighter_PlayTccHitSound(tie);
            }
            if (ai_GetSide(tie->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(tie->ai, hit->Damage) <= 0) {
                message_LeaveGroup(tie->hit_node, obj);
                message_LeaveGroup(tie->radar_node, obj);
                message_LeaveGroup(tie->side_node, obj);
                if (tie->class5_node != NODE_NIL) {
                    message_LeaveGroup(tie->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                tie_fighter_Die(tie, hit->ShotID, hit->ShooterID, hit->Weapon);
                worldobjects_SetFlagAndModCounters(
                    tie->l3dParam->DestroyEvent.SetFlag, tie->l3dParam->DestroyEvent.SetFlag_to,
                    tie->l3dParam->DestroyEvent.ModCount, tie->l3dParam->DestroyEvent.ModAmount,
                    tie->l3dParam->DestroyEvent_ModCount2, tie->l3dParam->DestroyEvent_ModAmount2);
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
        case AI_EVENT_USER_PARAMS:
            switch (ev->Kind.User.Event) {
            case TIE_EVENT_DROP_BOMBS:
                if (tie->Type == TIE_BOMBER) {
                    tie->Bombing = true;
                    if (ev->Kind.User.Param3 == 0.0f) {
                        tie->DropStraight = true;
                    } else {
                        tie->DropStraight = false;
                    }
                    tie->BombTimer = 0.0f;
                    tie->BombInterval = ev->Kind.User.Param2;
                    tie->BombsLeft = (short)(int)ev->Kind.User.Param1;
                    tie->BombPower = ev->Kind.User.Param4;
                    tie->BombRadius = ev->Kind.User.Param5;
                }
                break;
            }
            break;

        case AI_EVENT_TAKE_DAMAGE: {
            DAMAGE_MSG damage;

            damage.ShotID = ev->Kind.Damage.ShotID;
            damage.ShooterID = NODE_NIL;
            damage.Weapon = 7;
            damage.Damage = ev->Kind.Damage.Damage;
            damage.Hit = NULL;
            message_Send(obj->id, MSG_DAMAGE, &damage);
            break;
        }

        case AI_EVENT_COMMAND: {
            char *command;

            command = ev->Kind.Command;
            if (*command == '+') {
                ushort chase_flags;

                chase_flags = 0;
                ai_movement_StartChase(tie->ai, command + 1, ai_movement_GetSpeed(tie->ai),
                                       tie->l3dParam->ChaseTurnRate, tie->l3dParam->ChaseAggression);
                if (tie->l3dParam->NoGroundProbes != 0) {
                    chase_flags |= MOVE_FLAG_NO_GROUND_PROBES;
                }
                if (tie->l3dParam->NoObjectProbes != 0) {
                    chase_flags |= MOVE_FLAG_NO_OBJECT_PROBES;
                }
                ai_movement_SetFlags(tie->ai, chase_flags, (ushort)~chase_flags);
            }
            break;
        }

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(tie->ai) > 0) {
                message_LeaveGroup(tie->radar_node, obj);
                tie->radar_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                /* note: the groups of the vehicles, while a new TIE joins those of the flyers */
                message_LeaveGroup(tie->side_node, obj);
                tie->side_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (tie->class5_node != NODE_NIL) {
                    message_LeaveGroup(tie->class5_node, obj);
                    if (tie->l3dParam->Class5Target != 0) {
                        tie->class5_node = message_JoinGroup(
                            group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(tie->ai, ev->Kind.Data[0]);
            }
            break;
        }
        break;
    }
    }
    return 1;
}

/* Starts the engine's loop at its neutral pitch, for every type but TIE_TCC. */
void __cdecl tie_fighter_StartEngineSound(TIE_OBJECT_VARS *tie)
{
    tie->snd_on = true;
    tie->snd_pitch = TIE_PITCH_NEUTRAL;
    sndAddEmitterEx(&tie->loop_snd, &tie->common.pos.x, &tie->common.vel.x, 21.0f, 0.6f,
                    SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                    FX_TIE_ENGINE, 1, MAX_VOLUME, 40);
}

/* Starts the engine's loop of a TIE_TCC at its neutral pitch. */
void __cdecl tie_fighter_StartTccEngineSound(TIE_OBJECT_VARS *tie)
{
    tie->snd_on = true;
    tie->snd_pitch = TIE_PITCH_NEUTRAL;
    sndAddEmitterEx(&tie->loop_snd, &tie->common.pos.x, &tie->common.vel.x, 12.0f, 0.6f,
                    SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                    FX_TCC_ENGINE, 1, MAX_VOLUME, 60);
}

/* Plays the sound of a TIE that explodes in a crash. */
void __cdecl tie_fighter_PlayExplosionSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 24.0f, 0.8f, 0, FX_VEHICLE_EXPLOSION, MAX_VOLUME, 80);
}

/* Plays the sound of a TIE that falls into water. */
void __cdecl tie_fighter_PlaySplashSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 20.0f, 0.8f, 0, FX_DROID_SPLASH, MAX_VOLUME, 80);
}

/* tie_fighter_PlayExplosionSound for a TIE_TCC; the two are the same. */
void __cdecl tie_fighter_PlayTccExplosionSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 24.0f, 0.8f, 0, FX_VEHICLE_EXPLOSION, MAX_VOLUME, 80);
}

/* tie_fighter_PlaySplashSound for a TIE_TCC; the two are the same. */
void __cdecl tie_fighter_PlayTccSplashSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 20.0f, 0.8f, 0, FX_DROID_SPLASH, MAX_VOLUME, 80);
}

/* Plays the sound of a hit on a TIE. */
void __cdecl tie_fighter_PlayHitSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 125, 90);
}

/* tie_fighter_PlayHitSound for a TIE_TCC: heard less far, and less loud. */
void __cdecl tie_fighter_PlayTccHitSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 12.0f, 0.5f, 0, FX_ARMOR_HIT, 110, 80);
}

/* Sets up the AI that ai_sys_Create has made for a TIE, from the TIE's level record, which has to be set:
   state, health, targeting, side and gun. vars and data are not read. */
void __cdecl tie_fighter_InitAI(message_obj *obj, void *vars, void *data)
{
    TIE_OBJECT_VARS *tie;
    l3d_tie *l3dParam;

    tie = obj->data;
    l3dParam = tie->l3dParam;
    tie->State = TIE_STATE_START;
    tie->Bombing = false;
    tie->field_0x88 = 0;
    ai_SetupHealth(tie->ai, tie->l3dParam->Health, tie->l3dParam);
    ai_SetupTargeting(tie->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                      l3dParam->FireAngle[game_difficulty], l3dParam->FireRange[game_difficulty]);
    ai_SetSide(tie->ai, tie->l3dParam->Side);
    ai_SetupGun(tie->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                tie_fighter_FireGun, 0, TIE_LASER_SPEED, 15.0f, 0.0f);
}

/* The fire function of a TIE's gun. shot 0 fires from the first of the model's two gun points and has the gun
   call again with shot 1 a moment later; any other shot fires from the second. A TIE_INTERCEPTOR fires two
   shots at once, from the pair a_b and then from c_d, both if the way from the first point is clear. Nothing
   is fired while the line of fire is not clear. The shots, but for those of a TIE_TCC, are told to home in on
   the AI's target, within the level record's MaxTurn. Returns 0. */
int __cdecl tie_fighter_FireGun(message_obj *obj, int shot)
{
    TIE_OBJECT_VARS *tie;
    MISSILE_MSG homing;
    obj_common muzzle;
    obj_common muzzle2;
    hal_matrix mtx;
    ushort laser;

    tie = obj->data;
    homing.Type = WEAPON_SET_TARGET;
    homing.TargetID = ai_GetTargetID(tie->ai);
    homing.MaxSpeed = laser_homing_rate;
    switch (tie->Type) {
    case TIE_FIGHTER:
    case TIE_BOMBER:
    case TIE_D:
        if (shot == 0) {
            ai_QueueGunShot(tie->ai, 0.033333335f, 0);
            object_GetPoint(tie->inst, "a_b", 0, &muzzle, NULL, 0);
        } else {
            object_GetPoint(tie->inst, "a_b", 1, &muzzle, NULL, 0);
        }
        homing.TurnRate = tie->l3dParam->MaxTurn[game_difficulty];
        if (ai_IsLineOfFireClear(tie->ai, &muzzle, 0, NULL) == true) {
            laser = ai_FireWeapon(tie->ai, 4, &muzzle, &tie_fighter_shot_scale, 1, TIE_LASER_SPEED, -1.0f);
            message_Send(laser, MSG_WEAPON_SET, &homing);
            tie_fighter_PlayLaserSound(tie);
        }
        break;

    case TIE_INTERCEPTOR:
        if (shot == 0) {
            ai_QueueGunShot(tie->ai, 0.16666667f, 0);
            object_GetPoint(tie->inst, "a_b", 0, &muzzle, &mtx, 0);
            object_GetPoint(tie->inst, "a_b", 1, &muzzle2, &mtx, 1);
        } else {
            object_GetPoint(tie->inst, "c_d", 0, &muzzle, &mtx, 0);
            object_GetPoint(tie->inst, "c_d", 1, &muzzle2, &mtx, 1);
        }
        homing.TurnRate = tie->l3dParam->MaxTurn[game_difficulty];
        if (ai_IsLineOfFireClear(tie->ai, &muzzle, 0, NULL) == true) {
            laser = ai_FireWeapon(tie->ai, 4, &muzzle, &tie_fighter_shot_scale, 1, TIE_LASER_SPEED, -1.0f);
            message_Send(laser, MSG_WEAPON_SET, &homing);
            laser = ai_FireWeapon(tie->ai, 4, &muzzle2, &tie_fighter_shot_scale, 1, TIE_LASER_SPEED, -1.0f);
            message_Send(laser, MSG_WEAPON_SET, &homing);
            tie_fighter_PlayLaserSound(tie);
        }
        break;

    case TIE_TCC:
        if (shot == 0) {
            ai_QueueGunShot(tie->ai, 0.06666667f, 0);
            object_GetPoint(tie->inst, "a_b", 0, &muzzle, NULL, 0);
        } else {
            object_GetPoint(tie->inst, "a_b", 1, &muzzle, NULL, 0);
        }
        if (ai_IsLineOfFireClear(tie->ai, &muzzle, 0, NULL) == true) {
            ai_FireWeapon(tie->ai, WEAPON_LASER, &muzzle, &tie_fighter_shot_scale, 1, TIE_LASER_SPEED, -1.0f);
            tie_fighter_PlayTccLaserSound(tie);
        }
        break;
    }
    return 0;
}

/* Plays the sound of the lasers of every type but TIE_TCC. */
void __cdecl tie_fighter_PlayLaserSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 10.0f, 0.4f, 0, FX_TIE_LASER, 110, 60);
}

/* Plays the sound of a TIE_TCC's laser. */
void __cdecl tie_fighter_PlayTccLaserSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 15.0f, 0.2f, 0, FX_T16_LASER, 110, 60);
}

/* Lets a TIE that has been shot down fall for dt seconds, spinning, with the engine's pitch rising up to
   TIE_PITCH_MAX. When it hits an object, which gets 100 damage, or dry ground, its state becomes
   TIE_STATE_CRASHED, on water TIE_STATE_SPLASHED. Does nothing in any other state than TIE_STATE_FALLING. */
void __cdecl tie_fighter_UpdateFall(TIE_OBJECT_VARS *tie, float dt)
{
    switch (tie->State) {
    case TIE_STATE_FALLING: {
        float ground_y;
        hal_quat spin;
        hal_vec3 rotated;

        tie->common.pos.x += tie->common.vel.x * dt;
        tie->common.pos.y += tie->common.vel.y * dt;
        tie->common.pos.z += tie->common.vel.z * dt;
        if (ai_movement_CheckCollision(tie->ai, dt, 100) == true) {
            tie->State = TIE_STATE_CRASHED;
        }
        tie->common.vel.y += 2.2f * dt;
        ground_y = hmap_GetHeight(tie->common.pos.x, tie->common.pos.z, &hmap_reserved, NULL);
        if (ground_y < tie->common.pos.y) { /* y points down */
            tie->common.pos.y = ground_y;
            tie->State = hmap_IsLiquid(tie->common.pos.x, tie->common.pos.z, &hmap_reserved) != 0
                             ? TIE_STATE_SPLASHED
                             : TIE_STATE_CRASHED;
        }
        /* SpinSpeed degrees in 1/30 second; in the original in each update, however long the step is */
        hal_quat_SetAxisAngle(&spin, &tie->SpinAxis, -tie->SpinSpeed * frame_time_Frames(dt));
        hal_quat_RotateVector(&spin, &tie->common.dir, &rotated);
        tie->common.dir = rotated;
        hal_quat_RotateVector(&spin, &tie->common.down, &rotated);
        tie->common.down = rotated;
        tie->snd_pitch += (ushort)(int)(dt * 2497.561f);
        if (tie->snd_pitch > TIE_PITCH_MAX) {
            tie->snd_pitch = TIE_PITCH_MAX;
        }
        break;
    }
    }
}

/* Runs the gun of a TIE of any type while its target is in the fire cone, and drops the bombs that a
   TIE_EVENT_DROP_BOMBS asked for: one each BombInterval seconds, until BombsLeft or the level record's Bombs
   for the difficulty are used up. A bomb leaves with 4 downwards added to the TIE's velocity, or, with
   DropStraight, with those 4 alone. note: Bombs is counted down in the level record itself, so all the
   clones made from one record share it. */
void __cdecl tie_fighter_UpdateBombs(TIE_OBJECT_VARS *tie, float dt)
{
    int *bombs;
    obj_common launch;
    float saved_power;
    ushort bomb;
    MISSILE_MSG msg;

    if (ai_IsTargetInFireCone(tie->ai) == true) {
        ai_UpdateGun(tie->ai, dt, 0, 0);
    }
    if (tie->Bombing) {
        tie->BombTimer -= dt;
        if (tie->BombTimer <= 0.0f) {
            bombs = tie->l3dParam->Bombs;
            if (bombs[game_difficulty] > 0) {
                bombs[game_difficulty]--;
                tie->BombTimer = tie->BombInterval;
                object_GetPoint(tie->inst, "c", 0, &launch, NULL, 0);
                if (tie->DropStraight == true) {
                    launch.vel.x = 0.0f;
                    launch.vel.y = 4.0f;
                    launch.vel.z = 0.0f;
                } else {
                    launch.vel.x = tie->common.vel.x;
                    launch.vel.y = tie->common.vel.y + 4.0f;
                    launch.vel.z = tie->common.vel.z;
                }
                /* the bomb alone gets BombPower */
                saved_power = ai_GetWeaponPower(tie->ai);
                ai_SetWeaponPower(tie->ai, tie->BombPower);
                bomb = ai_FireWeapon(tie->ai, WEAPON_TIE_BOMB, &launch, NULL, 0, 0.0f, -1.0f);
                ai_SetWeaponPower(tie->ai, saved_power);
                msg.Type = WEAPON_SET_BLAST_RADIUS;
                msg.Value = tie->BombRadius;
                message_Send(bomb, MSG_WEAPON_SET, &msg);
                tie_fighter_PlayBombSound(tie);
                tie->BombsLeft--;
                if (tie->BombsLeft <= 0) {
                    tie->Bombing = false;
                }
            } else {
                tie->Bombing = false;
            }
        }
    }
}

/* Plays the sound of a bomb that is dropped. */
void __cdecl tie_fighter_PlayBombSound(TIE_OBJECT_VARS *tie)
{
    sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 14.0f, 0.8f, 0, FX_GTURRET_MISSILE, 110, 60);
}

/* Brings down a TIE whose health has run out; shot, shooter and weapon are those of the damage message. A
   laser shot of player 0 from less than 3 away, that flew within 20 degrees of straight against the TIE's
   direction, blows it up at once; the next update deletes it. An ion shot has it fall, and anything else has
   it fall with smoke, explosions or fire. The spin of the fall and the sound follow in every case, but a
   TIE_TCC has no sound here. */
void __cdecl tie_fighter_Die(TIE_OBJECT_VARS *tie, ushort shot, ushort shooter, int weapon)
{
    int end;
    hal_vec3 dir; /* the way to the player, then the shock wave's down vector, then a piece's velocity */

    end = TIE_END_BURN;
    if (weapon == WEAPON_LASER && shooter == add_craft_GetPlayerID(0)) {
        obj_common *player;

        player = add_craft_GetPlayerPos(0);
        dir.x = player->pos.x - tie->common.pos.x;
        dir.y = player->pos.y - tie->common.pos.y;
        dir.z = player->pos.z - tie->common.pos.z;
        if (hal_vec_Length(&dir) < 3.0f) {
            hal_vec3 *shot_dir;

            shot_dir = &message_GetCommon(shot)->dir;
            if (hal_vec_Dot(shot_dir, &tie->common.dir) < -0.9396926f) {
                end = TIE_END_EXPLODE;
            }
        }
    }
    if (weapon == WEAPON_ION) {
        end = TIE_END_FALL;
    }
    switch (end) {
    case TIE_END_EXPLODE:
        explosions_CreateExplosion(&tie->common.pos, tie->radius * 4.0f);
        sfx_jens_GetCameraTiltDir(NULL, &dir, 0.0f, 0, 5, true);
        sfx_holger_CreateShock(SHOCK_BIG, &tie->common.pos, &dir, NULL, 0.1f, 0.7f, 0.15f, 1.0f);
        tie->State = TIE_STATE_DESTROYED;
        if (rand() & 1) {
            int count;
            int i;
            hal_vec3 debris_pos;
            float life;
            float size;
            float rate;

            count = rand() % 2 + 3;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &dir, tie->radius / 2.0f, 135, 0, 0);
                debris_pos.x += tie->common.pos.x;
                debris_pos.y += tie->common.pos.y;
                debris_pos.z += tie->common.pos.z;
                sfx_holger_ScaleRandom(&dir, 3.0f, 4.0f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(0.6f)) + 0.9f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 16.0f);
                sfx_holger_CreateDebris(&debris_pos, &dir, rate, size, life);
            }
        }
        break;

    case TIE_END_BURN:
        tie->State = TIE_STATE_FALLING;
        tie->Debris = true;
        switch (rand() % 3) {
        case 0:
            sfx_jens_CreateSmoke(&tie->common.pos, tie->ai->Common_MyID, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case 1:
            sfx_holger_CreateExplosionTrail(tie->ai->Common_MyID, &tie->common, 0.6f, 20.0f, 3.0f);
            break;
        case 2:
            sfx_jens_CreateFire(&tie->common.pos, tie->ai->Common_MyID, 1.0f, 0.5f, 0.0f, 5.0f);
            break;
        }
        break;

    default:
        tie->State = TIE_STATE_FALLING;
        tie->Debris = true;
        break;
    }
    do {
        tie->SpinAxis.x = RANDOM_PLUS_MINUS(1.0f);
        tie->SpinAxis.y = RANDOM_PLUS_MINUS(1.0f);
        tie->SpinAxis.z = RANDOM_PLUS_MINUS(1.0f);
    } while (hal_vec_Length(&tie->SpinAxis) == 0.0f);
    hal_vec_Normalize(&tie->SpinAxis);
    tie->SpinSpeed = (float)(fabs(RANDOM_PLUS_MINUS(10.0f)) + 8.0f);
    if (tie->Type != TIE_TCC) {
        tie_fighter_PlayDeathSound(tie);
    }
}

/* Plays the sound of a TIE that has been shot down, and sets the engine's loop to full volume. Nothing
   happens for a TIE without an engine sound. */
void __cdecl tie_fighter_PlayDeathSound(TIE_OBJECT_VARS *tie)
{
    if (tie->snd_on) {
        sndAddEmitter(NULL, &tie->common.pos.x, &tie->common.vel.x, 24.0f, 0.8f, 0, FX_TIE_DEATH, MAX_VOLUME, 80);
        sndFXVolume(sndEmitterVoiceID(&tie->loop_snd), MAX_VOLUME);
    }
}
