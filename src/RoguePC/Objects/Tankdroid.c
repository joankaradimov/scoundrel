#include "rs3d_decls.h"

/* tankdroid.c: the tank droid, a ground vehicle that follows a spline and has two guns on one mount. Both
   turn together toward the AI's target: gun 0 fires the way the mount points, with a recoil, at a target in
   the fire cone, and gun 1 has smaller shots that are turned toward the target, within the level record's
   MaxTurn. */

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* messages */
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the level record, an l3d_tdroid */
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
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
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

/* ai_movement_SetFlags */
#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1 /* sends the object AI_EVENT_SPEED_CHANGED while its speed eases */
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2 /* sends the object AI_EVENT_WAIT_OVER */
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif

/* TDROID_OBJECT_VARS.State */
#ifndef TDROID_STATE_START
#define TDROID_STATE_START 0 /* until the first update */
#endif
#ifndef TDROID_STATE_ACTIVE
#define TDROID_STATE_ACTIVE 1
#endif
#ifndef TDROID_STATE_DESTROYED
#define TDROID_STATE_DESTROYED 2 /* out of health; the next update blows the droid up */
#endif

/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_RANGE
#define WEAPON_SET_RANGE 2 /* Value: how far the shot flies */
#endif

/* sound effects */
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains; here of gun 0 */
#endif
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns; here of gun 1 */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_TDROID_ENGINE
#define FX_TDROID_ENGINE 0x3b
#endif
#ifndef FX_TDROID_MOTOR
#define FX_TDROID_MOTOR 0x4a /* the motor that turns the guns */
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

#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12 /* what the marks on the ground are created with */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* the speed the droid's shots fly at */
#ifndef TDROID_SHOT_SPEED
#define TDROID_SHOT_SPEED 10.0f
#endif

/* RecoilTime at which the barrels are all the way back; at 1 they are in place again */
#ifndef RECOIL_BACK_TIME
#define RECOIL_BACK_TIME 0.2f
#endif

/* A random number from -range up to range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* Sets mtx to a part's template transform up to the point where the part's own turn or shift goes in;
   TNODE_END_MATRIX adds what comes after that. */
#define TNODE_BEGIN_MATRIX(mtx, node)                                                               \
    do {                                                                                            \
        hal_mtx_SetIdentity(mtx);                                                                   \
        if ((node)->flags & HOB_TNODE_PIVOT) {                                                      \
            hal_mtx_Translate(mtx, -(node)->pivot.x, -(node)->pivot.y, -(node)->pivot.z);           \
        }                                                                                           \
        if ((node)->flags & HOB_TNODE_SCALE) {                                                      \
            hal_mtx_Scale(mtx, (node)->scale.x, (node)->scale.y, (node)->scale.z);                  \
        }                                                                                           \
        if ((node)->flags & HOB_TNODE_ROTATION) {                                                   \
            hal_mtx_RotateQuat(mtx, &(node)->rot);                                                  \
        }                                                                                           \
    } while (0)

#define TNODE_END_MATRIX(mtx, node)                                                                 \
    do {                                                                                            \
        if (((node)->flags & HOB_TNODE_OFFSET) && ((node)->flags & HOB_TNODE_PIVOT)) {              \
            hal_mtx_Translate(mtx, (node)->offset.x + (node)->pivot.x,                              \
                              (node)->offset.y + (node)->pivot.y,                                   \
                              (node)->offset.z + (node)->pivot.z);                                  \
        } else if (((node)->flags & HOB_TNODE_OFFSET) && !((node)->flags & HOB_TNODE_PIVOT)) {      \
            hal_mtx_Translate(mtx, (node)->offset.x, (node)->offset.y, (node)->offset.z);           \
        } else if ((node)->flags & HOB_TNODE_PIVOT) {                                               \
            hal_mtx_Translate(mtx, (node)->pivot.x, (node)->pivot.y, (node)->pivot.z);              \
        }                                                                                           \
    } while (0)

/* The message handler of a tank droid: a vehicle with two guns on one mount, which follows a spline if its
   level record (l3d_tdroid, the data of MSG_NEW) names one. Returns 1. */
int __cdecl tankdroid_Handler(message_obj *obj, ushort msg, void *data)
{
    TDROID_OBJECT_VARS *tdroid;

    tdroid = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_tdroid *l3dParam;
        float inv_scale;
        char *spline_name;

        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(TDROID_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(TDROID_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c", 578);
        }
        tdroid->l3dParam = l3dParam;
        tdroid->inst = object_CreateInstance("tankdroid");
        if (tdroid->inst == NULL) {
            _assert("tdroid->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c", 584);
        }
        tdroid->inst->lod_dists = &tankdroid_lod_dists;
        tdroid->common.pos.x = l3dParam->position.x;
        tdroid->common.pos.y = l3dParam->position.y;
        tdroid->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&tdroid->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        tdroid->common.vel.x = tdroid->common.vel.y = tdroid->common.vel.z = 0.0f;
        inv_scale = 1.0f / tdroid->inst->obj->scale;
        tdroid->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&tdroid->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&tdroid->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&tdroid->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&tdroid->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&tdroid->inst->parts[0].matrix, tdroid->common.pos.x, tdroid->common.pos.y,
                          tdroid->common.pos.z);
        obj->common = &tdroid->common;
        obj->inst = tdroid->inst;
        tdroid->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        tdroid->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        tdroid->guns_y = tdroid->scale / 0.075f * -0.54f;
        tdroid->tnode_Guns = object_FindTNode(tdroid->inst, "toptrns", &tdroid->guns_node);
        if (tdroid->tnode_Guns == NULL) {
            _assert("tdroid->tnode_Guns != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c", 613);
        }
        tdroid->tnode_Barrels = object_FindTNode(tdroid->inst, "barreltr", &tdroid->barrels_node);
        if (tdroid->tnode_Barrels == NULL) {
            _assert("tdroid->tnode_Barrels != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c",
                    615);
        }
        tdroid->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            tdroid->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            tdroid->class5_node = NODE_NIL;
        }
        tdroid->radius = tdroid->inst->obj->radius * tdroid->scale;
        tdroid->Yaw = 0.0f;
        tdroid->Pitch = 0.0f;
        tdroid->updates_out_of_range = 0;
        tdroid->snd_a_on = false;
        tdroid->snd_b_on = false;
        ai_sys_Create(&tdroid->ai, 0, obj, tankdroid_InitAI, NULL);
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') { /* a name that starts so stands for no spline */
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c", 643);
            }
            ai_movement_StartSpline(tdroid->ai, Spline, tdroid->l3dParam->SplineSpeed[game_difficulty], 0.0f, 0.0f,
                                    0.0f, 0.0f);
            ai_movement_SetFlags(tdroid->ai, MOVE_FLAG_SEND_SPEED | MOVE_FLAG_SEND_WAIT_OVER | MOVE_FLAG_ON_GROUND, 0);
            tankdroid_StartEngineSound(tdroid);
        }
        break;
    }

    case MSG_DELETE: {
        l3d_tdroid *l3dParam;

        tankdroid_StopTurretSound(tdroid);
        tankdroid_StopEngineSound(tdroid);
        l3dParam = tdroid->l3dParam;
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(tdroid->ai, ai_GetHealth(tdroid->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&tdroid->ai);
        object_FreeInstance(tdroid->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        tankdroid_UpdateRecoil(tdroid, dt * 4.0f);
        switch (tdroid->State) {
        case TDROID_STATE_START:
            tdroid->State = TDROID_STATE_ACTIVE;
            /* fall through */
        case TDROID_STATE_ACTIVE:
            trigger_UpdateSpheres(&tdroid->common, dt, tdroid->l3dParam->Spheres);
            ai_movement_Update(tdroid->ai, dt);
            tankdroid_UpdateTarget(tdroid, dt);
            tankdroid_AimGuns(tdroid, dt);
            tankdroid_UpdateGuns(tdroid, dt);
            break;
        case TDROID_STATE_DESTROYED: {
            int count;
            int i;
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            float life;
            float size;
            float rate;

            count = rand() % 2 + 3;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, tdroid->radius / 2.0f, 90, 0, 0);
                debris_pos.x += tdroid->common.pos.x;
                debris_pos.y += tdroid->common.pos.y;
                debris_pos.z += tdroid->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(0.7f)) + 0.6f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 27.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
            }
            sfx_jens_CreateSmoke(&tdroid->common.pos, NODE_NIL, 1.0f, 0.7f, 1.2f, 0.5f);
            shadows_CreateMark(&tdroid->common, 8.0f * tdroid->scale, 10.0f * tdroid->scale, SHADOW_TYPE_MARK);
            explosions_CreateExplosion(&tdroid->common.pos, tdroid->radius * 5.0f);
            weapons_CreateExplosionLight(&tdroid->common.pos);
            tankdroid_PlayExplosionSound(tdroid);
            message_DeleteObject(obj->id);
            return 1;
        }
        }
        if (l3d_IsObjectInRange(&tdroid->common)) {
            tdroid->updates_out_of_range = 0;
        } else {
            tdroid->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (tdroid->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(tdroid->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        hal_matrix *mtx;
        hob_tnode *node;

        draw = data;
        mtx = &tdroid->tnode_Guns->matrix;
        node = tdroid->guns_node;
        TNODE_BEGIN_MATRIX(mtx, node);
        hal_mtx_RotateY(mtx, tdroid->Yaw);
        TNODE_END_MATRIX(mtx, node);

        mtx = &tdroid->tnode_Barrels->matrix;
        node = tdroid->barrels_node;
        TNODE_BEGIN_MATRIX(mtx, node);
        hal_mtx_Translate(mtx, 0.0f, 0.0f, -tdroid->RecoilAmount * 1.2f);
        hal_mtx_RotateX(mtx, tdroid->Pitch);
        TNODE_END_MATRIX(mtx, node);

        /* note: the emitter of the engine's sound, loop_snd_b, is not updated here or elsewhere in this file */
        if (tdroid->snd_a_on) {
            sndUpdateEmitter(&tdroid->loop_snd_a, &tdroid->common.pos.x, &tdroid->common.vel.x, 100);
        }
        obj_common_MakeMatrix(&tdroid->inst->parts[0].matrix, &tdroid->common, tdroid->scale);
        object_DrawInstance(draw->view, tdroid->inst, &tdroid->common.pos, tdroid->radius);
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(tdroid->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            tankdroid_PlayHitSound(tdroid);
            if (ai_GetSide(tdroid->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(tdroid->ai, hit->Damage) <= 0) {
                tdroid->State = TDROID_STATE_DESTROYED;
                message_LeaveGroup(tdroid->hit_node, obj);
                message_LeaveGroup(tdroid->radar_node, obj);
                message_LeaveGroup(tdroid->side_node, obj);
                if (tdroid->class5_node != NODE_NIL) {
                    message_LeaveGroup(tdroid->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    tdroid->l3dParam->DestroyEvent.SetFlag, tdroid->l3dParam->DestroyEvent.SetFlag_to,
                    tdroid->l3dParam->DestroyEvent.ModCount, tdroid->l3dParam->DestroyEvent.ModAmount,
                    tdroid->l3dParam->DestroyEvent_ModCount2, tdroid->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(tdroid->ai);
                ai_MakeUntargetable(obj);
                tankdroid_StopTurretSound(tdroid);
                tankdroid_StopEngineSound(tdroid);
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
            ai_movement_SetWait(tdroid->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(tdroid->ai) > 0) {
                message_LeaveGroup(tdroid->radar_node, obj);
                tdroid->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(tdroid->side_node, obj);
                tdroid->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (tdroid->class5_node != NODE_NIL) {
                    message_LeaveGroup(tdroid->class5_node, obj);
                    if (tdroid->l3dParam->Class5Target != 0) {
                        tdroid->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(tdroid->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a tank droid, from the droid's level record, which has to be
   set: state, recoil, tracking speed, health, targeting, both guns and the side. vars and data are not
   read. */
void __cdecl tankdroid_InitAI(message_obj *obj, void *vars, void *data)
{
    TDROID_OBJECT_VARS *tdroid;
    l3d_tdroid *l3dParam;

    tdroid = obj->data;
    l3dParam = tdroid->l3dParam;
    tdroid->State = TDROID_STATE_START;
    tdroid->RecoilTime = 1.0f;
    tdroid->RecoilAmount = 0.0f;
    tdroid->TrackingSpeed = tdroid->l3dParam->TrackingSpeed[game_difficulty];
    if (!(tdroid->TrackingSpeed > 0.0f)) {
        _assert("tdroid->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Tankdroid.c", 163);
    }
    ai_SetupHealth(tdroid->ai, tdroid->l3dParam->Health, tdroid->l3dParam);
    ai_SetupTargeting(tdroid->ai, tdroid->l3dParam->ViewAngle[game_difficulty],
                      tdroid->l3dParam->ViewRange[game_difficulty], tdroid->l3dParam->FireAngle[game_difficulty],
                      tdroid->l3dParam->FireRange[game_difficulty]);
    ai_SetupGun(tdroid->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                tankdroid_FireGunA, 0, TDROID_SHOT_SPEED, 15.0f, 0.0f);
    ai_SetupGun(tdroid->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                tankdroid_FireGunB, 1, TDROID_SHOT_SPEED, 15.0f, 0.0f);
    ai_SetSide(tdroid->ai, tdroid->l3dParam->Side);
}

/* Plays the sound of the droid's explosion where it stands. */
void __cdecl tankdroid_PlayExplosionSound(TDROID_OBJECT_VARS *tdroid)
{
    sndAddEmitter(NULL, &tdroid->common.pos.x, &tdroid->common.vel.x, 24.0f, 0.7f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
}

/* Plays the sound of a hit on the droid. */
void __cdecl tankdroid_PlayHitSound(TDROID_OBJECT_VARS *tdroid)
{
    sndAddEmitter(NULL, &tdroid->common.pos.x, &tdroid->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 125, 80);
}

/* Stops the sound of the motor that turns the guns, if it is on. */
void __cdecl tankdroid_StopTurretSound(TDROID_OBJECT_VARS *tdroid)
{
    if (tdroid->snd_a_on == true) {
        tdroid->snd_a_on = false;
        sndRemoveEmitter(&tdroid->loop_snd_a);
    }
}

/* Starts the sound of the droid's engine, without a test whether it is on. */
void __cdecl tankdroid_StartEngineSound(TDROID_OBJECT_VARS *tdroid)
{
    tdroid->snd_b_on = true;
    sndAddEmitterEx(&tdroid->loop_snd_b, &tdroid->common.pos.x, &tdroid->common.vel.x, 12.0f, 0.5f,
                    SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                    FX_TDROID_ENGINE, 1, 120, 0);
}

/* Stops the sound of the droid's engine, if it is on. */
void __cdecl tankdroid_StopEngineSound(TDROID_OBJECT_VARS *tdroid)
{
    if (tdroid->snd_b_on == true) {
        tdroid->snd_b_on = false;
        sndRemoveEmitter(&tdroid->loop_snd_b);
    }
}

/* The fire function of gun 0: tankdroid_FireGun for that gun, whose result it returns. */
int __cdecl tankdroid_FireGunA(message_obj *obj, int shot)
{
    return tankdroid_FireGun(obj, shot, 0);
}

/* Fires a laser from one of the droid's guns, if its line of fire is clear, and plays the gun's sound.
   Gun 0 fires from point "a", starts the recoil and tells the shot how far to fly: 2.5 more than the level
   record's FireRange, which is in quarters of a unit, and at most 50. Any other number is gun 1, which fires
   from point "b", turned by up to MaxTurn degrees towards where the shot meets the target; the AI has to
   have a target then, unless MaxTurn is 0. shot is not read. Returns 0: the gun stays in use. */
int __cdecl tankdroid_FireGun(message_obj *obj, int shot, int gun)
{
    TDROID_OBJECT_VARS *tdroid;
    obj_common muzzle;
    float block_dist;

    tdroid = obj->data;
    if (gun == 0) {
        object_GetPoint(tdroid->inst, "a", 0, &muzzle, NULL, 0);
        if (ai_IsLineOfFireClear(tdroid->ai, &muzzle, 0, &block_dist) == true) {
            MISSILE_MSG range_msg;
            ushort laser;

            range_msg.Value = (10.0f + tdroid->l3dParam->FireRange[game_difficulty]) * 0.25f;
            range_msg.Flag = 0;
            if (range_msg.Value > 50.0f) {
                range_msg.Value = 50.0f;
            }
            range_msg.Type = WEAPON_SET_RANGE;
            tdroid->RecoilTime = 0.0f;
            laser = ai_FireWeapon(tdroid->ai, 2, &muzzle, &tankdroid_gun0_shot_scale, 1, TDROID_SHOT_SPEED, block_dist);
            /* note: ai_FireWeapon has sent the shot the distance to the ground, 0 for none in the gun's range, and
               so turned its own test of the ground off; this range takes that distance's place, and the ground
               does not stop the shot */
            message_Send(laser, MSG_WEAPON_SET, &range_msg);
            sndAddEmitter(NULL, &tdroid->common.pos.x, &tdroid->common.vel.x, 10.0f, 0.3f, 0, FX_VEHICLE_LASER, 125,
                          40);
        }
    } else {
        float max_turn;

        object_GetPoint(tdroid->inst, "b", 0, &muzzle, NULL, 0);
        max_turn = tdroid->l3dParam->MaxTurn[game_difficulty];
        if (max_turn != 0.0f) {
            ai_TurnToTarget(tdroid->ai, &muzzle, TDROID_SHOT_SPEED, max_turn);
        }
        if (ai_IsLineOfFireClear(tdroid->ai, &muzzle, 1, &block_dist) == true) {
            ai_FireWeapon(tdroid->ai, 2, &muzzle, &tankdroid_gun1_shot_scale, 1, TDROID_SHOT_SPEED, block_dist);
            sndAddEmitter(NULL, &tdroid->common.pos.x, &tdroid->common.vel.x, 10.0f, 0.1f, 0, FX_BLASTER, 120,
                          40);
        }
    }
    return 0;
}

/* The fire function of gun 1: tankdroid_FireGun for that gun, whose result it returns. */
int __cdecl tankdroid_FireGunB(message_obj *obj, int shot)
{
    return tankdroid_FireGun(obj, shot, 1);
}

/* Lets the AI search for a target of the level record's TargetClass, or else TargetClass2, when its search is
   due, dt seconds after the last call. A target found makes the droid active, which it is already when
   tankdroid_Handler calls this. */
void __cdecl tankdroid_UpdateTarget(TDROID_OBJECT_VARS *tdroid, float dt)
{
    bool linked;

    linked = ai_UpdateTarget(tdroid->ai, tdroid->l3dParam->TargetClass, tdroid->l3dParam->TargetClass2, dt);
    if (linked) {
        tdroid->State = TDROID_STATE_ACTIVE;
    }
}

/* Moves the guns' timers on by dt seconds, which fires the shots that are due: gun 0's while the target is in
   the AI's fire cone, gun 1's while it is at most MaxTurn degrees (of the level record) off the guns'
   direction and within a range of 80, in the AI's units of a quarter. Without a target nothing happens. */
void __cdecl tankdroid_UpdateGuns(TDROID_OBJECT_VARS *tdroid, float dt)
{
    if (ai_HasTarget(tdroid->ai) == true) {
        obj_common saved_common;
        hal_matrix aim_mtx;

        /* the AI tests its cones along dir, which takes the guns' direction until both guns are done.
           note: Pitch and Yaw are in the droid's own axes, but turn dir and down about the world's here; for
           Pitch the two differ unless the droid faces along z */
        saved_common = tdroid->common;
        hal_mtx_SetRotateX(&aim_mtx, tdroid->Pitch);
        hal_mtx_RotateY(&aim_mtx, tdroid->Yaw);
        hal_mtx_TransformPoint(&aim_mtx, &saved_common.dir, &tdroid->common.dir);
        hal_mtx_TransformPoint(&aim_mtx, &saved_common.down, &tdroid->common.down);
        if (ai_IsTargetInFireCone(tdroid->ai) == true) {
            ai_UpdateGun(tdroid->ai, dt, 0, 0);
        }
        if (ai_IsTargetInCone(tdroid->ai, 80.0f, tdroid->l3dParam->MaxTurn[game_difficulty]) == true) {
            ai_UpdateGun(tdroid->ai, dt, 0, 1);
        }
        tdroid->common = saved_common;
    }
}

/* Turns the guns (Yaw and Pitch) towards the target, or straight ahead when the AI has none in view, by at
   most TrackingSpeed degrees for each 1/30 second of dt. On the way to a target Pitch is kept from -10 to
   35 degrees; up is positive. The motor's sound starts when the guns are more than 10 degrees off, and stops
   when they are not more than 0.001 degrees off. */
void __cdecl tankdroid_AimGuns(TDROID_OBJECT_VARS *tdroid, float dt)
{
    if (ai_HasTarget(tdroid->ai) == true && ai_IsTargetInView(tdroid->ai) == true) {
        obj_common target_buf;
        obj_common *target;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_vec3 aim_dir;    /* first the target's place seen from the guns */
        hal_vec3 target_dir; /* then the guns' new direction */
        float angle;

        /* the direction from the guns to the target, in the droid's own space */
        target = ai_GetTargetCommon(tdroid->ai, &target_buf);
        obj_common_MakeMatrix(&mtx, &tdroid->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &target->pos, &aim_dir);
        aim_dir.y -= tdroid->guns_y;
        hal_vec_NormalizeCopy(&target_dir, &aim_dir);

        /* the direction the guns have now */
        hal_mtx_SetRotateX(&mtx, tdroid->Pitch);
        hal_mtx_RotateY(&mtx, tdroid->Yaw);
        hal_mtx_TransformPoint(&mtx, &tankdroid_forward, &aim_dir);

        angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            hal_vec3 axis; /* then the new direction, for each of the two angles */
            hal_quat rot;

            if (angle > 10.0f) {
                tankdroid_StartTurretSound(tdroid);
            }
            if (dt * 30.0f * tdroid->TrackingSpeed < angle) {
                angle = dt * 30.0f * tdroid->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &aim_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &aim_dir, &target_dir);

            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = tankdroid_GetYaw(&tankdroid_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            tdroid->Yaw = angle;
            tdroid->Pitch = tankdroid_GetPitch(&tankdroid_forward, &axis);
            if (tdroid->Pitch > 35.0f) {
                tdroid->Pitch = 35.0f;
            } else if (tdroid->Pitch < -10.0f) {
                tdroid->Pitch = -10.0f;
            }
        } else {
            tankdroid_StopTurretSound(tdroid);
        }
    } else {
        hal_matrix mtx;
        hal_vec3 aim_dir;
        float angle;

        hal_mtx_SetRotateX(&mtx, tdroid->Pitch);
        hal_mtx_RotateY(&mtx, tdroid->Yaw);
        hal_mtx_TransformPoint(&mtx, &tankdroid_forward, &aim_dir);

        angle = hal_Acos(hal_vec_Dot(&tankdroid_forward, &aim_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            hal_vec3 axis; /* then the new direction, for each of the two angles */
            hal_quat rot;
            hal_vec3 new_dir;

            if (angle > 10.0f) {
                tankdroid_StartTurretSound(tdroid);
            }
            if (dt * 30.0f * tdroid->TrackingSpeed < angle) {
                angle = dt * 30.0f * tdroid->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &aim_dir, &tankdroid_forward);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &aim_dir, &new_dir);

            axis.x = new_dir.x;
            axis.y = 0.0f;
            axis.z = new_dir.z;
            angle = tankdroid_GetYaw(&tankdroid_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &new_dir, &axis);
            axis.x = 0.0f;
            tdroid->Yaw = angle;
            tdroid->Pitch = tankdroid_GetPitch(&tankdroid_forward, &axis);
        } else {
            tankdroid_StopTurretSound(tdroid);
        }
    }
}

/* Returns the angle in degrees between ref and dir, negative when the shorter turn from ref to dir, both
   taken without their y, has an axis with a negative y. note: the angle itself is that of the whole vectors.
   Neither may be of length 0. */
float __cdecl tankdroid_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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

/* Returns the angle in degrees between ref and dir, negative when dir has a positive y. Neither may be of
   length 0. */
float __cdecl tankdroid_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Starts the sound of the motor that turns the guns, unless it is on. */
void __cdecl tankdroid_StartTurretSound(TDROID_OBJECT_VARS *tdroid)
{
    if (!tdroid->snd_a_on) {
        tdroid->snd_a_on = true;
        sndAddEmitterEx(&tdroid->loop_snd_a, &tdroid->common.pos.x, &tdroid->common.vel.x, 8.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_TDROID_MOTOR, 1, 110,
                        40);
    }
}

/* Moves the recoil on by dt, in units of its whole length: RecoilAmount goes from 0 to 1 by RECOIL_BACK_TIME
   and is back at 0 when RecoilTime gets to 1. Nothing happens after that; RecoilTime 0 starts a new one. */
void __cdecl tankdroid_UpdateRecoil(TDROID_OBJECT_VARS *tdroid, float dt)
{
    if (tdroid->RecoilTime < 1.0f) {
        tdroid->RecoilTime += dt;
        if (tdroid->RecoilTime > 1.0f) {
            tdroid->RecoilTime = 1.0f;
            tdroid->RecoilAmount = 0.0f;
        } else if (tdroid->RecoilTime < RECOIL_BACK_TIME) {
            tdroid->RecoilAmount = tdroid->RecoilTime * 5.0f;
        } else {
            tdroid->RecoilAmount = 1.0f - (tdroid->RecoilTime - RECOIL_BACK_TIME) * 1.25f;
        }
    }
}
