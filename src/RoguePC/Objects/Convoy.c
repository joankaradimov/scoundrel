#include "rs3d_decls.h"

/* convoy.c: the vehicles that drive in convoys along a spline: the transport, the cargo vehicle and the
   combat vehicle, the first two with one gun turret, the third with two. The tables convoy_guns,
   convoy_shot_types and convoy_shadow_types hold the turrets, shots and shadow of each type. When the player hits a
   friendly vehicle without destroying it, a line of speech is queued, at most once in 20 seconds of game
   time for all vehicles together; convoy_next_speech_time keeps when the next may come. */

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

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1 /* message_obj.flags: a slot of OBJ_UMEM_SMALL_SIZE bytes */
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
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

/* ai_movement_SetFlags */
#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MOVE_FLAG_ALIGN_TO_GROUND
#define MOVE_FLAG_ALIGN_TO_GROUND 0x10 /* tilts the object with the terrain's normal */
#endif

/* hob_tnode.flags: which of its members count */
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

#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif

/* sounds */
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
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns; here the combat vehicle's double gun */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle, a building or the combat vehicle */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_TRANSPORT_LASER
#define FX_TRANSPORT_LASER 0x48 /* of the convoy's vehicles and the shuttles */
#endif
#ifndef FX_RDISH_MOTOR
#define FX_RDISH_MOTOR 0x4b /* the radar dish's motor; here a turret's */
#endif
#ifndef FX_VEHICLE_ENGINE
#define FX_VEHICLE_ENGINE 0x4c /* of the attack craft and the convoy's vehicles */
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef RECOIL_BACK_TIME
#define RECOIL_BACK_TIME 0.2f /* RecoilTime at which a barrel is all the way back; at 1 it is in place again */
#endif

/* l3d_convoy.BaseType */
#ifndef L3D_TYPE_CONVOY_TRANSPORT
#define L3D_TYPE_CONVOY_TRANSPORT 0x2b
#endif
#ifndef L3D_TYPE_CONVOY_CARGO
#define L3D_TYPE_CONVOY_CARGO 0x2d
#endif
#ifndef L3D_TYPE_CONVOY_COMBAT
#define L3D_TYPE_CONVOY_COMBAT 0x2e
#endif

/* CONVOY_OBJECT_VARS.Type: an index into convoy_guns, convoy_shadow_types and convoy_shot_types */
#ifndef CONVOY_TRANSPORT
#define CONVOY_TRANSPORT 0 /* reb_transport */
#endif
#ifndef CONVOY_CARGO
#define CONVOY_CARGO 1 /* cargo_v01 */
#endif
#ifndef CONVOY_COMBAT
#define CONVOY_COMBAT 2 /* r_combat */
#endif
#ifndef CONVOY_SHOT_COMBAT_B
#define CONVOY_SHOT_COMBAT_B 3 /* in convoy_shot_types: gun 1 of the combat vehicle */
#endif

/* CONVOY_OBJECT_VARS.State */
#ifndef CONVOY_STATE_START
#define CONVOY_STATE_START 0 /* until the first update */
#endif
#ifndef CONVOY_STATE_ACTIVE
#define CONVOY_STATE_ACTIVE 1
#endif
#ifndef CONVOY_STATE_DESTROYED
#define CONVOY_STATE_DESTROYED 2 /* the next update blows it up and deletes it */
#endif

#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef CONVOY_NUM_GUNS
#define CONVOY_NUM_GUNS 2
#endif
#ifndef CONVOY_GUN_RANGE
#define CONVOY_GUN_RANGE 15.0f
#endif
#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef SPEECH_WE00R63
#define SPEECH_WE00R63 535 /* the clip for a player who hits a friendly vehicle */
#endif

/* The matrix of a model's moving part: what comes before the part's own motion, and what comes after. */
#ifndef TNODE_BEGIN_MATRIX
#define TNODE_BEGIN_MATRIX(mtx, node)                                                                    \
    do {                                                                                                 \
        hal_mtx_SetIdentity(mtx);                                                                        \
        if ((node)->flags & HOB_TNODE_PIVOT) {                                                           \
            hal_mtx_Translate(mtx, -(node)->pivot.x, -(node)->pivot.y, -(node)->pivot.z);                \
        }                                                                                                \
        if ((node)->flags & HOB_TNODE_SCALE) {                                                           \
            hal_mtx_Scale(mtx, (node)->scale.x, (node)->scale.y, (node)->scale.z);                       \
        }                                                                                                \
        if ((node)->flags & HOB_TNODE_ROTATION) {                                                        \
            hal_mtx_RotateQuat(mtx, &(node)->rot);                                                       \
        }                                                                                                \
    } while (0)
#endif
#ifndef TNODE_END_MATRIX
#define TNODE_END_MATRIX(mtx, node)                                                                      \
    do {                                                                                                 \
        if (((node)->flags & HOB_TNODE_OFFSET) && ((node)->flags & HOB_TNODE_PIVOT)) {                   \
            hal_mtx_Translate(mtx, (node)->offset.x + (node)->pivot.x,                                   \
                              (node)->offset.y + (node)->pivot.y, (node)->offset.z + (node)->pivot.z);     \
        } else if (((node)->flags & HOB_TNODE_OFFSET) && !((node)->flags & HOB_TNODE_PIVOT)) {           \
            hal_mtx_Translate(mtx, (node)->offset.x, (node)->offset.y, (node)->offset.z);                \
        } else if ((node)->flags & HOB_TNODE_PIVOT) {                                                    \
            hal_mtx_Translate(mtx, (node)->pivot.x, (node)->pivot.y, (node)->pivot.z);                   \
        }                                                                                                \
    } while (0)
#endif

/* Lets the speech for a hit on a friendly convoy vehicle come again at any game time above 0. */
void __cdecl convoy_Reset(void)
{
    convoy_next_speech_time = 0.0f;
}

/* The message handler of a convoy vehicle of any type; obj->data has to be memory for a
   CONVOY_OBJECT_VARS. It always returns 1.
   - MSG_NEW: sets the vehicle up from its level record data, an l3d_convoy, whose address it keeps. It
     drives, with its engine's sound, only when the record names a spline.
   - MSG_DELETE: gives back what the vehicle holds, and its level record.
   - MSG_UPDATE: moves the vehicle, aims its turrets and runs its guns. One that MSG_DAMAGE has destroyed
     explodes and is deleted instead. One with OnMapGrid in its record is deleted too when it is out of
     range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row.
   - MSG_DRAW: draws the model, its glows and its shadow, and moves the sounds that are on to its place.
   - MSG_DAMAGE: takes the damage off the health, if there is any left, and deletes the shot in any case.
     With none left the vehicle leaves its groups, and the flag and counters of its DestroyEvent change.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   - MSG_AI_EVENT: makes the vehicle wait on its spline, or puts it on another side.
   Any other message does nothing. */
int __cdecl convoy_Handler(message_obj *obj, ushort msg, void *data)
{
    CONVOY_OBJECT_VARS *convoy;

    convoy = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_convoy *l3dParam;
        char *model;
        float inv_scale;
        int gun;
        CONVOY_AI_VARS *type_vars;
        char *spline_name;

        l3dParam = data;
        model = NULL;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(CONVOY_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(CONVOY_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 974);
        }
        convoy->l3dParam = l3dParam;
        switch (l3dParam->BaseType) {
        default:
            _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 982);
            break;
        case L3D_TYPE_CONVOY_TRANSPORT:
            convoy->Type = CONVOY_TRANSPORT;
            model = "reb_transport";
            break;
        case L3D_TYPE_CONVOY_CARGO:
            convoy->Type = CONVOY_CARGO;
            model = "cargo_v01";
            break;
        case L3D_TYPE_CONVOY_COMBAT:
            convoy->Type = CONVOY_COMBAT;
            model = "r_combat";
            break;
        }
        convoy->inst = object_CreateInstance(model);
        if (convoy->inst == NULL) {
            _assert("convoy->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 998);
        }
        convoy->inst->lod_dists = convoy_lod_dists;

        convoy->common.pos.x = l3dParam->position.x;
        convoy->common.pos.y = l3dParam->position.y;
        convoy->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&convoy->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        convoy->common.vel.x = convoy->common.vel.y = convoy->common.vel.z = 0.0f;
        inv_scale = 1.0f / convoy->inst->obj->scale;
        convoy->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&convoy->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&convoy->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&convoy->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&convoy->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&convoy->inst->parts[0].matrix, convoy->common.pos.x, convoy->common.pos.y,
                          convoy->common.pos.z);
        convoy->radius = convoy->inst->obj->radius * convoy->scale;
        obj->common = &convoy->common;
        obj->inst = convoy->inst;

        convoy->HitGroupNode = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        convoy->RadarGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        convoy->OutOfRangeCount = 0;
        convoy->BobPhase = ((float)(rand() & 0x7f) - 64.0f) / 64.064064f;
        convoy->BobSpeed = 1.0f;

        for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
            if (convoy_guns[convoy->Type].TopName[gun] != NULL) {
                convoy->turret_tn[gun] = object_FindTNode(convoy->inst, convoy_guns[convoy->Type].TopName[gun],
                                                          &convoy->turret_node[gun]);
            } else {
                convoy->turret_tn[gun] = NULL;
            }
            if (convoy_guns[convoy->Type].RohrName[gun] != NULL) {
                convoy->barrel_tn[gun] = object_FindTNode(convoy->inst, convoy_guns[convoy->Type].RohrName[gun],
                                                          &convoy->barrel_node[gun]);
            } else {
                convoy->barrel_tn[gun] = NULL;
            }
        }

        convoy->SideGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            convoy->Class5GroupNode = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            convoy->Class5GroupNode = NODE_NIL;
        }

        ai_sys_Create(&convoy->ai, sizeof(CONVOY_AI_VARS), obj, convoy_InitAI, NULL);
        type_vars = convoy->ai->type_vars;
        type_vars->snd_on = 0;
        convoy->snd_on = 0;

        /* SplineNameOffset counts from the record's start; a name that starts with '-' stands for no spline */
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 1065);
            }
            ai_movement_StartSpline(convoy->ai, Spline, convoy->MoveSpeed, convoy->l3dParam->SplineStartTime,
                                    convoy->l3dParam->SplineOffset, convoy->l3dParam->SplineOffsetAngle, 0.0f);
            ai_movement_SwapHeight(convoy->ai, convoy->l3dParam->SplineHeight);
            ai_movement_SetFlags(convoy->ai,
                                 MOVE_FLAG_SEND_SPEED | MOVE_FLAG_SEND_WAIT_OVER | MOVE_FLAG_ON_GROUND
                                     | MOVE_FLAG_ALIGN_TO_GROUND,
                                 0);
            convoy_StartEngineSound(convoy);
        }

        convoy->shadow = shadows_Create(convoy_shadow_types[convoy->Type].size_x * convoy->scale,
                                        convoy_shadow_types[convoy->Type].size_z * convoy->scale,
                                        convoy_shadow_types[convoy->Type].type);
        convoy->shadow->fade_dist = convoy_shadow_types[convoy->Type].fade_dist;
        convoy->shadow->dir_offset = convoy_shadow_types[convoy->Type].dir_offset * convoy->scale;
        convoy->shadow->light_shift = convoy_shadow_types[convoy->Type].light_shift;
        convoy->shadow->opacity = convoy_shadow_types[convoy->Type].opacity;
        sfx_holger_InitGlows(&type_vars->glow, convoy->inst);
        break;
    }

    case MSG_DELETE: {
        CONVOY_AI_VARS *type_vars;
        l3d_convoy *l3dParam;
        int health;

        type_vars = convoy->ai->type_vars;
        convoy_StopTurretSound(convoy);
        convoy_StopEngineSound(convoy);
        sfx_holger_FreeGlows(&type_vars->glow, convoy->inst);
        if (convoy->shadow != NULL) {
            gsys_free(convoy->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = convoy->l3dParam;
        health = ai_GetHealth(convoy->ai);
        ai_ReleaseL3DParam(convoy->ai, health <= 0, (l3d_object *)l3dParam, false, &l3dParam->DestroyEvent);
        ai_sys_Destroy(&convoy->ai);
        object_FreeInstance(convoy->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;
        CONVOY_AI_VARS *type_vars;

        dt = *(float *)data;
        type_vars = convoy->ai->type_vars;
        convoy_UpdateRecoil(convoy, dt * 4.0f);
        switch (convoy->State) {
        case CONVOY_STATE_START:
            convoy->State = CONVOY_STATE_ACTIVE;
            /* fall through */
        case CONVOY_STATE_ACTIVE:
            trigger_UpdateSpheres(&convoy->common, dt, convoy->l3dParam->Spheres);
            ai_movement_Update(convoy->ai, dt);
            convoy_UpdateBob(convoy, dt);
            convoy_UpdateTurretNodes(convoy, dt);
            ai_UpdateTarget(convoy->ai, convoy->l3dParam->TargetClass, convoy->l3dParam->TargetClass2, dt);
            convoy_AimTurrets(convoy, dt);
            convoy_UpdateGuns(convoy, dt);
            break;

        case CONVOY_STATE_DESTROYED: {
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            int count;
            int i;
            obj_common shock;

            convoy_UpdateTurretNodes(convoy, dt);
            switch (convoy->Type) {
            case CONVOY_TRANSPORT:
            case CONVOY_CARGO:
                /* the long vehicles: each round a piece from the front and one from the back */
                count = (rand() & 1) + 2;
                for (i = 0; i < count; i++) {
                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, convoy->radius / 2.0f, 90, 0, 0);
                    debris_pos.x = convoy->common.dir.x * convoy->radius / 1.5f + convoy->common.pos.x + debris_pos.x;
                    debris_pos.y = convoy->common.dir.y * convoy->radius / 1.5f + convoy->common.pos.y + debris_pos.y;
                    debris_pos.z = convoy->common.dir.z * convoy->radius / 1.5f + convoy->common.pos.z + debris_pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, 30.0f, 0.8f, 0.3f);

                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, convoy->radius / 2.0f, 90, 0, 0);
                    debris_pos.x = convoy->common.pos.x - convoy->common.dir.x * convoy->radius / 1.5f + debris_pos.x;
                    debris_pos.y = convoy->common.pos.y - convoy->common.dir.y * convoy->radius / 1.5f + debris_pos.y;
                    debris_pos.z = convoy->common.pos.z - convoy->common.dir.z * convoy->radius / 1.5f + debris_pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, 30.0f, 0.8f, 0.3f);
                }
                sfx_jens_CreateSmoke(&convoy->common.pos, NODE_NIL, 1.0f, 0.7f, 1.2f, 0.5f);
                /* a shock wave's vel is the scale of its axes */
                gsys_memcpy(&shock, &convoy->common, sizeof(obj_common));
                shock.vel.x = convoy->radius * 0.4f;
                shock.vel.y = convoy->radius * 0.4f;
                shock.vel.z = convoy->radius * 0.9f;
                sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, convoy->radius * 1.0f,
                                             convoy->radius * 1.5f, 0.35f);
                shadows_CreateMark(&convoy->common, convoy_shadow_types[convoy->Type].size_x * convoy->scale * 4.0f,
                                   convoy_shadow_types[convoy->Type].size_z * convoy->scale * 1.5f, SHADOW_TYPE_MARK);
                break;

            default:
                count = rand() % 3 + 3;
                for (i = 0; i < count; i++) {
                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, convoy->radius / 2.0f, 90, 0, 0);
                    debris_pos.x += convoy->common.pos.x;
                    debris_pos.y += convoy->common.pos.y;
                    debris_pos.z += convoy->common.pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, 30.0f, 0.8f, 0.3f);
                }
                sfx_jens_CreateSmoke(&convoy->common.pos, NODE_NIL, 1.0f, 0.7f, 1.2f, 0.5f);
                gsys_memcpy(&shock, &convoy->common, sizeof(obj_common));
                shock.vel.x = convoy->radius * 0.8f;
                shock.vel.y = convoy->radius * 0.4f;
                shock.vel.z = convoy->radius * 0.8f;
                sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, convoy->radius * 1.0f,
                                             convoy->radius * 1.5f, 0.35f);
                shadows_CreateMark(&convoy->common, convoy_shadow_types[convoy->Type].size_x * convoy->scale * 2.5f,
                                   convoy_shadow_types[convoy->Type].size_z * convoy->scale * 1.5f, SHADOW_TYPE_MARK);
                break;
            }
            explosions_CreateExplosion(&convoy->common.pos, convoy->radius * 5.0f);
            convoy_PlayExplosionSound(convoy);
            message_DeleteObject(obj->id);
            return 1;
        }
        }

        if (l3d_IsObjectInRange(&convoy->common) != 0 || convoy->l3dParam->OnMapGrid == 0) {
            convoy->OutOfRangeCount = 0;
        } else {
            convoy->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (convoy->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(convoy->ai);
        if (type_vars->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&type_vars->glow, convoy->inst, *(float *)data);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        CONVOY_AI_VARS *type_vars;

        draw = data;
        type_vars = convoy->ai->type_vars;
        if (type_vars->snd_on != 0) {
            sndUpdateEmitter(&type_vars->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, MAX_VOLUME);
        }
        if (convoy->snd_on != 0) {
            sndUpdateEmitter(&convoy->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, MAX_VOLUME);
        }
        if (object_DrawInstance(draw->view, convoy->inst, &convoy->common.pos, convoy->radius) != 0
            && type_vars->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&type_vars->glow, convoy->inst, draw);
        }
        if (convoy->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &convoy->common, convoy->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(convoy->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            convoy_PlayHitSound(convoy);
            if (ai_GetSide(convoy->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(convoy->ai, hit->Damage) <= 0) {
                convoy->State = CONVOY_STATE_DESTROYED;
                message_LeaveGroup(convoy->HitGroupNode, obj);
                message_LeaveGroup(convoy->RadarGroupNode, obj);
                message_LeaveGroup(convoy->SideGroupNode, obj);
                if (convoy->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(convoy->Class5GroupNode, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    convoy->l3dParam->DestroyEvent.SetFlag, convoy->l3dParam->DestroyEvent.SetFlag_to,
                    convoy->l3dParam->DestroyEvent.ModCount, convoy->l3dParam->DestroyEvent.ModAmount,
                    convoy->l3dParam->DestroyEvent_ModCount2, convoy->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(convoy->ai);
                ai_MakeUntargetable(obj);
                convoy_StopTurretSound(convoy);
                convoy_StopEngineSound(convoy);
            } else if (hit->ShooterID != NODE_NIL && ai_GetSide(convoy->ai) == SIDE_FRIENDLY
                       && hit->ShooterID == add_craft_GetPlayerID(0) && convoy_next_speech_time < game_time) {
                convoy_next_speech_time = game_time + 20.0f;
                SpeechQueueLine(SPEECH_WE00R63, CRAFT_SPEECH_VOLUME, 0.0f, 0);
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
            ai_movement_SetWait(convoy->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(convoy->ai) > 0) {
                message_LeaveGroup(convoy->RadarGroupNode, obj);
                convoy->RadarGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(convoy->SideGroupNode, obj);
                convoy->SideGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (convoy->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(convoy->Class5GroupNode, obj);
                    if (convoy->l3dParam->Class5Target != 0) {
                        convoy->Class5GroupNode = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(convoy->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a vehicle, from the vehicle's level record and Type, which
   have to be set: state, recoil, speed, health, side, targeting, and the guns with the fire functions of the
   type. vars and data are not read. */
void __cdecl convoy_InitAI(message_obj *obj, void *vars, void *data)
{
    CONVOY_OBJECT_VARS *convoy;
    l3d_convoy *l3dParam;
    int gun;

    convoy = obj->data;
    l3dParam = convoy->l3dParam;
    convoy->State = CONVOY_STATE_START;
    for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
        convoy->GunYaw[gun] = 0.0f;
        convoy->GunPitch[gun] = 0.0f;
        convoy->RecoilTime[gun] = 1.0f;
        convoy->RecoilAmount[gun] = 0.0f;
    }
    convoy->field_0xd2 = 0;
    convoy->MoveSpeed = convoy->l3dParam->SplineSpeed;
    if (!(convoy->MoveSpeed > 0.0f)) {
        _assert("convoy->MoveSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 252);
    }
    ai_SetupHealth(convoy->ai, convoy->l3dParam->Health, convoy->l3dParam);
    ai_SetSide(convoy->ai, convoy->l3dParam->Side);
    convoy->TrackingSpeed = convoy->l3dParam->TrackingSpeed[game_difficulty];
    if (!(convoy->TrackingSpeed > 0.0f)) {
        _assert("convoy->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Convoy.c", 258);
    }
    ai_SetupTargeting(convoy->ai, convoy->l3dParam->ViewAngle[game_difficulty],
                      convoy->l3dParam->ViewRange[game_difficulty], convoy->l3dParam->FireAngle[game_difficulty],
                      convoy->l3dParam->FireRange[game_difficulty]);
    switch (convoy->Type) {
    case CONVOY_TRANSPORT:
        ai_SetupGun(convoy->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    convoy_FireTransportGun, 0, convoy_shot_types[convoy->Type].ShotSpeed, CONVOY_GUN_RANGE, 0.0f);
        break;
    case CONVOY_CARGO:
        ai_SetupGun(convoy->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    convoy_FireCargoGun, 0, convoy_shot_types[convoy->Type].ShotSpeed, CONVOY_GUN_RANGE, 0.0f);
        break;
    case CONVOY_COMBAT:
        ai_SetupGun(convoy->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    convoy_FireCombatGunA, 0, convoy_shot_types[convoy->Type].ShotSpeed, CONVOY_GUN_RANGE, 0.0f);
        ai_SetupGun(convoy->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    convoy_FireCombatGunB, 1, convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotSpeed, CONVOY_GUN_RANGE,
                    0.0f);
        break;
    }
}

/* Plays the sound of the vehicle's explosion at its place. */
void __cdecl convoy_PlayExplosionSound(CONVOY_OBJECT_VARS *convoy)
{
    switch (convoy->Type) {
    case CONVOY_TRANSPORT:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 24.0f, 0.5f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
        break;
    case CONVOY_CARGO:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 24.0f, 0.5f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
        break;
    case CONVOY_COMBAT:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 24.0f, 0.5f, 0, FX_EXPLOSION, 125,
                      80);
        break;
    }
}

/* Plays the sound of a hit on the vehicle at its place, the same for every type. */
void __cdecl convoy_PlayHitSound(CONVOY_OBJECT_VARS *convoy)
{
    switch (convoy->Type) {
    case CONVOY_TRANSPORT:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 20.0f, 0.5f, 0, FX_ARMOR_HIT, 120, 80);
        break;
    case CONVOY_CARGO:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 20.0f, 0.5f, 0, FX_ARMOR_HIT, 120, 80);
        break;
    case CONVOY_COMBAT:
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 20.0f, 0.5f, 0, FX_ARMOR_HIT, 120, 80);
        break;
    }
}

/* Ends the sound of the turrets' motor, if it is on. */
void __cdecl convoy_StopTurretSound(CONVOY_OBJECT_VARS *convoy)
{
    CONVOY_AI_VARS *type_vars;

    type_vars = convoy->ai->type_vars;
    if (type_vars->snd_on == 1) {
        type_vars->snd_on = 0;
        sndRemoveEmitter(&type_vars->loop_snd);
    }
}

/* Starts the loop sound of the vehicle's engine, whether it is on or not; the reach, the falloff and the
   volume depend on the type. */
void __cdecl convoy_StartEngineSound(CONVOY_OBJECT_VARS *convoy)
{
    convoy->snd_on = 1;
    convoy->snd_pitch = 0x2000; /* no bend */
    switch (convoy->Type) {
    case CONVOY_TRANSPORT:
        sndAddEmitterEx(&convoy->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 5.0f, 0.4f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_VEHICLE_ENGINE, 1, 80, 0);
        break;
    case CONVOY_CARGO:
        sndAddEmitterEx(&convoy->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 5.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_VEHICLE_ENGINE, 1, 80, 0);
        break;
    case CONVOY_COMBAT:
        sndAddEmitterEx(&convoy->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 8.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_VEHICLE_ENGINE, 1, 120, 0);
        break;
    }
}

/* Ends the sound of the vehicle's engine, if it is on. */
void __cdecl convoy_StopEngineSound(CONVOY_OBJECT_VARS *convoy)
{
    if (convoy->snd_on == 1) {
        convoy->snd_on = 0;
        sndRemoveEmitter(&convoy->loop_snd);
    }
}

/* The fire function of the transport's gun: when the line of fire is clear, fires a laser and starts the
   recoil. With a MaxTurn in the level record the shot is first turned toward the target by up to that many
   degrees; the AI has to have a target then. shot is not read. Returns 0: the gun stays in use. */
int __cdecl convoy_FireTransportGun(message_obj *obj, int shot)
{
    CONVOY_OBJECT_VARS *convoy;
    obj_common muzzle;
    float maxTurn;
    float block_dist;

    convoy = obj->data;
    object_GetPoint(convoy->inst, "a", 0, &muzzle, NULL, 0);
    maxTurn = convoy->l3dParam->MaxTurn[game_difficulty];
    if (maxTurn != 0.0f) {
        ai_TurnToTarget(convoy->ai, &muzzle, convoy_shot_types[convoy->Type].ShotSpeed, maxTurn);
    }
    if (ai_IsLineOfFireClear(convoy->ai, &muzzle, 0, &block_dist) == true) {
        convoy->RecoilTime[0] = 0.0f;
        ai_FireWeapon(convoy->ai, WEAPON_LASER, &muzzle, &convoy_shot_types[convoy->Type].ShotScale, 1,
                      convoy_shot_types[convoy->Type].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 18.0f, 0.5f, 0, FX_TRANSPORT_LASER, 110, 40);
    }
    return 0;
}

/* The fire function of the cargo vehicle's gun: convoy_FireTransportGun with weapon type 2 and another falloff of
   the sound. */
int __cdecl convoy_FireCargoGun(message_obj *obj, int shot)
{
    CONVOY_OBJECT_VARS *convoy;
    obj_common muzzle;
    float maxTurn;
    float block_dist;

    convoy = obj->data;
    object_GetPoint(convoy->inst, "a", 0, &muzzle, NULL, 0);
    maxTurn = convoy->l3dParam->MaxTurn[game_difficulty];
    if (maxTurn != 0.0f) {
        ai_TurnToTarget(convoy->ai, &muzzle, convoy_shot_types[convoy->Type].ShotSpeed, maxTurn);
    }
    if (ai_IsLineOfFireClear(convoy->ai, &muzzle, 0, &block_dist) == true) {
        convoy->RecoilTime[0] = 0.0f;
        ai_FireWeapon(convoy->ai, 2, &muzzle, &convoy_shot_types[convoy->Type].ShotScale, 1,
                      convoy_shot_types[convoy->Type].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 18.0f, 0.4f, 0, FX_TRANSPORT_LASER, 110, 40);
    }
    return 0;
}

/* The fire function of the combat vehicle's gun 1, which has two barrels: as convoy_FireTransportGun, but
   with a laser from each barrel at once. Only the first barrel's line of fire is looked at, and only its
   shot is asked to give light. */
int __cdecl convoy_FireCombatGunB(message_obj *obj, int shot)
{
    CONVOY_OBJECT_VARS *convoy;
    obj_common muzzle_a;
    obj_common muzzle_b;
    hal_matrix world_mtx;
    float maxTurn;
    float block_dist;

    convoy = obj->data;
    object_GetPoint(convoy->inst, "a_b", 0, &muzzle_a, &world_mtx, 0);
    object_GetPoint(convoy->inst, "a_b", 1, &muzzle_b, &world_mtx, 1);
    maxTurn = convoy->l3dParam->MaxTurn[game_difficulty];
    if (maxTurn != 0.0f) {
        ai_TurnToTarget(convoy->ai, &muzzle_a, convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotSpeed, maxTurn);
        ai_TurnToTarget(convoy->ai, &muzzle_b, convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotSpeed, maxTurn);
    }
    if (ai_IsLineOfFireClear(convoy->ai, &muzzle_a, 1, &block_dist) == true) {
        convoy->RecoilTime[1] = 0.0f;
        ai_FireWeapon(convoy->ai, WEAPON_LASER, &muzzle_a, &convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotScale, 1,
                      convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotSpeed, block_dist);
        ai_FireWeapon(convoy->ai, WEAPON_LASER, &muzzle_b, &convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotScale, 0,
                      convoy_shot_types[CONVOY_SHOT_COMBAT_B].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 18.0f, 0.3f, 0, FX_BLASTER, 120, 40);
    }
    return 0;
}

/* The fire function of the combat vehicle's gun 0: convoy_FireTransportGun with a louder sound that
   reaches farther. */
int __cdecl convoy_FireCombatGunA(message_obj *obj, int shot)
{
    CONVOY_OBJECT_VARS *convoy;
    obj_common muzzle;
    float maxTurn;
    float block_dist;

    convoy = obj->data;
    object_GetPoint(convoy->inst, "a", 0, &muzzle, NULL, 0);
    maxTurn = convoy->l3dParam->MaxTurn[game_difficulty];
    if (maxTurn != 0.0f) {
        ai_TurnToTarget(convoy->ai, &muzzle, convoy_shot_types[convoy->Type].ShotSpeed, maxTurn);
    }
    if (ai_IsLineOfFireClear(convoy->ai, &muzzle, 0, &block_dist) == true) {
        convoy->RecoilTime[0] = 0.0f;
        ai_FireWeapon(convoy->ai, WEAPON_LASER, &muzzle, &convoy_shot_types[convoy->Type].ShotScale, 1,
                      convoy_shot_types[convoy->Type].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &convoy->common.pos.x, &convoy->common.vel.x, 19.0f, 0.5f, 0, FX_TRANSPORT_LASER, 120, 40);
    }
    return 0;
}

/* Moves both guns of the vehicle on by dt seconds, each only while the target is in the fire cone of its
   turret. ai_UpdateGun fires the shots that are due. */
void __cdecl convoy_UpdateGuns(CONVOY_OBJECT_VARS *convoy, float dt)
{
    int gun;
    obj_common saved;
    hal_matrix gun_rot;

    for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
        if (ai_HasTarget(convoy->ai) == true) {
            /* the AI tests its cone along dir, which takes the gun's direction for the calls.
               note: the angles are in the vehicle's axes, but turn dir and down about the world's */
            saved = convoy->common;
            hal_mtx_SetRotateX(&gun_rot, convoy->GunPitch[gun]);
            hal_mtx_RotateY(&gun_rot, convoy->GunYaw[gun]);
            hal_mtx_TransformPoint(&gun_rot, &saved.dir, &convoy->common.dir);
            hal_mtx_TransformPoint(&gun_rot, &saved.down, &convoy->common.down);
            if (ai_IsTargetInFireCone(convoy->ai) == true) {
                switch (gun) {
                case 0:
                    ai_UpdateGun(convoy->ai, dt, 0, 0);
                    break;
                case 1:
                    ai_UpdateGun(convoy->ai, dt, 0, 1);
                    break;
                }
            }
            convoy->common = saved;
        }
    }
}

/* Turns both turrets for a time step of dt seconds, by at most TrackingSpeed degrees for each thirtieth of
   a second: toward the AI's target when that is in view, within the limits convoy_guns has for the type,
   else back to straight ahead.
   note: the two share one motor sound. A turret more than 10 degrees off starts it, but not one that a
   limit has just stopped, and a turret in place ends it, also while the other still turns. */
void __cdecl convoy_AimTurrets(CONVOY_OBJECT_VARS *convoy, float dt)
{
    int gun;

    for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
        if (ai_HasTarget(convoy->ai) == true && ai_IsTargetInView(convoy->ai) == true) {
            obj_common target_buf;
            obj_common *target;
            hal_matrix mtx;
            hal_matrix inv_mtx;
            hal_vec3 cur_dir;    /* first the target's place seen from the turret */
            hal_vec3 target_dir; /* then the turret's new direction */
            hal_vec3 vec;        /* the axis of the turn, then the new direction for each of the two angles */
            hal_quat turn;
            float angle;

            /* the target's direction from the turret, in the vehicle's own axes; GunOffset is the way from
               the turret to the model's origin */
            target = ai_GetTargetCommon(convoy->ai, &target_buf);
            obj_common_MakeMatrix(&mtx, &convoy->common, 1.0f);
            hal_mtx_Invert(&inv_mtx, &mtx);
            hal_mtx_TransformPoint(&inv_mtx, &target->pos, &cur_dir);
            cur_dir.x += convoy_guns[convoy->Type].GunOffset[gun][0] * convoy->scale;
            cur_dir.y += convoy_guns[convoy->Type].GunOffset[gun][1] * convoy->scale;
            cur_dir.z += convoy_guns[convoy->Type].GunOffset[gun][2] * convoy->scale;
            hal_vec_NormalizeCopy(&target_dir, &cur_dir);

            /* the direction the turret points in now */
            hal_mtx_SetRotateX(&mtx, convoy->GunPitch[gun]);
            hal_mtx_RotateY(&mtx, convoy->GunYaw[gun]);
            hal_mtx_TransformPoint(&mtx, &convoy_forward, &cur_dir);

            angle = hal_Acos(hal_vec_Dot(&cur_dir, &target_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                bool turning;

                turning = false;
                if (angle > 10.0f) {
                    turning = true;
                }
                if (dt * 30.0f * convoy->TrackingSpeed < angle) {
                    angle = dt * 30.0f * convoy->TrackingSpeed;
                }
                hal_vec_Cross(&vec, &cur_dir, &target_dir);
                hal_vec_Normalize(&vec);
                hal_quat_SetAxisAngle(&turn, &vec, angle);
                hal_quat_RotateVector(&turn, &cur_dir, &target_dir);

                /* the yaw of the new direction, then the pitch that is left without it */
                vec.x = target_dir.x;
                vec.y = 0.0f;
                vec.z = target_dir.z;
                angle = convoy_GetYaw(&convoy_forward, &vec);
                hal_mtx_SetRotateY(&mtx, -angle);
                hal_mtx_TransformPoint(&mtx, &target_dir, &vec);
                vec.x = 0.0f;
                convoy->GunYaw[gun] = angle;
                convoy->GunPitch[gun] = convoy_GetPitch(&convoy_forward, &vec);

                if (convoy->GunYaw[gun] > convoy_guns[convoy->Type].MaxYaw[gun]) {
                    convoy->GunYaw[gun] = convoy_guns[convoy->Type].MaxYaw[gun];
                    turning = false;
                } else if (convoy->GunYaw[gun] < convoy_guns[convoy->Type].MinYaw[gun]) {
                    convoy->GunYaw[gun] = convoy_guns[convoy->Type].MinYaw[gun];
                    turning = false;
                }
                if (convoy->GunPitch[gun] > convoy_guns[convoy->Type].MaxPitch[gun]) {
                    convoy->GunPitch[gun] = convoy_guns[convoy->Type].MaxPitch[gun];
                    turning = false;
                } else if (convoy->GunPitch[gun] < convoy_guns[convoy->Type].MinPitch[gun]) {
                    convoy->GunPitch[gun] = convoy_guns[convoy->Type].MinPitch[gun];
                    turning = false;
                }
                if (turning) {
                    convoy_StartTurretSound(convoy);
                }
            } else {
                convoy_StopTurretSound(convoy);
            }
        } else {
            hal_matrix mtx;
            hal_vec3 cur_dir;
            hal_vec3 new_dir;
            hal_vec3 vec;
            hal_quat turn;
            float angle;

            hal_mtx_SetRotateX(&mtx, convoy->GunPitch[gun]);
            hal_mtx_RotateY(&mtx, convoy->GunYaw[gun]);
            hal_mtx_TransformPoint(&mtx, &convoy_forward, &cur_dir);
            angle = hal_Acos(hal_vec_Dot(&convoy_forward, &cur_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                if (angle > 10.0f) {
                    convoy_StartTurretSound(convoy);
                }
                if (dt * 30.0f * convoy->TrackingSpeed < angle) {
                    angle = dt * 30.0f * convoy->TrackingSpeed;
                }
                hal_vec_Cross(&vec, &cur_dir, &convoy_forward);
                hal_vec_Normalize(&vec);
                hal_quat_SetAxisAngle(&turn, &vec, angle);
                hal_quat_RotateVector(&turn, &cur_dir, &new_dir);
                vec.x = new_dir.x;
                vec.y = 0.0f;
                vec.z = new_dir.z;
                angle = convoy_GetYaw(&convoy_forward, &vec);
                hal_mtx_SetRotateY(&mtx, -angle);
                hal_mtx_TransformPoint(&mtx, &new_dir, &vec);
                vec.x = 0.0f;
                convoy->GunYaw[gun] = angle;
                convoy->GunPitch[gun] = convoy_GetPitch(&convoy_forward, &vec);
            } else {
                convoy_StopTurretSound(convoy);
            }
        }
    }
}

/* Returns the angle in degrees between ref and dir, negative when the shorter turn from ref to dir, both
   taken without their y, has an axis with a negative y. note: the angle itself is that of the whole vectors.
   Neither may be of length 0. */
float __cdecl convoy_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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

/* Returns the angle in degrees between ref and dir, negative when dir has a positive y, which points
   down. Neither may be of length 0. */
float __cdecl convoy_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Starts the sound of the turrets' motor, unless it is on; it is the same for every type. */
void __cdecl convoy_StartTurretSound(CONVOY_OBJECT_VARS *convoy)
{
    CONVOY_AI_VARS *type_vars;

    type_vars = convoy->ai->type_vars;
    if (type_vars->snd_on == 0) {
        type_vars->snd_on = 1;
        type_vars->snd_pitch = 0x2000; /* no bend */
        switch (convoy->Type) {
        case CONVOY_TRANSPORT:
            sndAddEmitterEx(&type_vars->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 8.0f, 0.1f,
                            SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_RDISH_MOTOR, 1,
                            MAX_VOLUME, 40);
            break;
        case CONVOY_CARGO:
            sndAddEmitterEx(&type_vars->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 8.0f, 0.1f,
                            SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_RDISH_MOTOR, 1,
                            MAX_VOLUME, 40);
            break;
        case CONVOY_COMBAT:
            sndAddEmitterEx(&type_vars->loop_snd, &convoy->common.pos.x, &convoy->common.vel.x, 8.0f, 0.1f,
                            SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_RDISH_MOTOR, 1,
                            MAX_VOLUME, 40);
            break;
        }
    }
}

/* Moves the recoil of both guns on by dt, in units of its whole length: RecoilAmount goes from 0 to 1 by
   RECOIL_BACK_TIME and is back at 0 when RecoilTime gets to 1. Nothing happens after that; a fire function
   starts a new recoil with RecoilTime 0. */
void __cdecl convoy_UpdateRecoil(CONVOY_OBJECT_VARS *convoy, float dt)
{
    int gun;

    for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
        if (convoy->RecoilTime[gun] < 1.0f) {
            convoy->RecoilTime[gun] += dt;
            if (convoy->RecoilTime[gun] > 1.0f) {
                convoy->RecoilTime[gun] = 1.0f;
                convoy->RecoilAmount[gun] = 0.0f;
            } else if (convoy->RecoilTime[gun] < RECOIL_BACK_TIME) {
                convoy->RecoilAmount[gun] = convoy->RecoilTime[gun] * 5.0f;
            } else {
                convoy->RecoilAmount[gun] = 1.0f - (convoy->RecoilTime[gun] - RECOIL_BACK_TIME) * 1.25f;
            }
        }
    }
}

/* Poses the model: turns its turrets by their yaw, tilts the barrels by their pitch and pulls them back by
   the recoil, and puts the whole at the vehicle's place. dt is not read. */
void __cdecl convoy_UpdateTurretNodes(CONVOY_OBJECT_VARS *convoy, float dt)
{
    int gun;
    hal_matrix *mtx;
    hob_tnode *node;

    for (gun = 0; gun < CONVOY_NUM_GUNS; gun++) {
        if (convoy->turret_tn[gun] != NULL) {
            mtx = &convoy->turret_tn[gun]->matrix;
            node = convoy->turret_node[gun];
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_RotateY(mtx, convoy->GunYaw[gun]);
            TNODE_END_MATRIX(mtx, node);
        }
        if (convoy->barrel_tn[gun] != NULL) {
            mtx = &convoy->barrel_tn[gun]->matrix;
            node = convoy->barrel_node[gun];
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_Translate(mtx, 0.0f, 0.0f, -convoy->RecoilAmount[gun] * convoy_guns[convoy->Type].Recoil[gun]);
            hal_mtx_RotateX(mtx, convoy->GunPitch[gun]);
            TNODE_END_MATRIX(mtx, node);
        }
    }
    obj_common_MakeMatrix(&convoy->inst->parts[0].matrix, &convoy->common, convoy->scale);
}

/* Moves the phase of the vehicle's bobbing on by dt seconds, a whole swing being 2, and the vehicle along
   its own vertical axis by the sine of it, up to a quarter of the level record's BobHeight.
   note: that much is added in every update, whatever dt is. */
void __cdecl convoy_UpdateBob(CONVOY_OBJECT_VARS *convoy, float dt)
{
    hal_matrix orient;
    hal_vec3 bob;
    hal_vec3 delta;

    convoy->BobPhase = dt * convoy->BobSpeed + convoy->BobPhase;
    if (convoy->BobPhase > 1.0f) {
        convoy->BobPhase -= 2.0f;
    }
    obj_common_MakeMatrix(&orient, &convoy->common, 1.0f);
    orient.pos[0] = orient.pos[1] = orient.pos[2] = 0.0f;
    bob.x = bob.z = 0.0f;
    bob.y = (float)(sin(convoy->BobPhase * PI) * convoy->l3dParam->BobHeight * 0.25);
    bob.y *= ai_movement_GetBobScale(convoy->ai, dt); /* not in the original */
    hal_mtx_TransformPoint(&orient, &bob, &delta);
    convoy->common.pos.x += delta.x;
    convoy->common.pos.y += delta.y;
    convoy->common.pos.z += delta.z;
}
