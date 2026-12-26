#include "rs3d_decls.h"

/* genericvehicle.c: vehicles without weapons, which only follow a spline, if their level record names one.
   The record gives the model and a type from 0 to 4, by which the sounds, the shadow and the explosion are
   chosen; on their spline all of them but type 2 are held at the record's SplineHeight above the terrain. */

#ifndef MSG_NEW
#define MSG_NEW 1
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

#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_CHANGE_SPEED
#define AI_EVENT_CHANGE_SPEED 5 /* Kind.SetSpeed */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7 /* indexes into group_ids, as are the next */
#endif
#ifndef GROUP_FRIENDLY_VEHICLES
#define GROUP_FRIENDLY_VEHICLES 9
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
#ifndef GROUP_RADAR_OTHER_BUILDINGS
#define GROUP_RADAR_OTHER_BUILDINGS 21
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

#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MOVE_FLAG_ALIGN_TO_GROUND
#define MOVE_FLAG_ALIGN_TO_GROUND 0x10 /* tilts the object with the terrain's normal */
#endif

#ifndef GENV_STATE_START
#define GENV_STATE_START 0 /* until the first update */
#endif
#ifndef GENV_STATE_ACTIVE
#define GENV_STATE_ACTIVE 1
#endif
#ifndef GENV_STATE_DESTROYED
#define GENV_STATE_DESTROYED 2 /* out of health: the next update blows it up and deletes it */
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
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
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle or a building; here of a type 2 vehicle */
#endif
#ifndef FX_LARGE_EXPLOSION
#define FX_LARGE_EXPLOSION 0x23 /* of a train's car, a yacht or the World Devastator; here of a type 1 vehicle */
#endif
#ifndef FX_DROID_EXPLOSION
#define FX_DROID_EXPLOSION 0x24 /* of the probe droid; here of a type 4 vehicle */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif

#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12 /* what the marks on the ground are created with */
#endif
#ifndef PI
#define PI 3.1415927f
#endif

/* A random number from -range up to, but not including, range. */
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))

/* The message handler of a generic vehicle: an unarmed vehicle that follows a spline, if its level record
   (l3d_genv, the data of MSG_NEW) names one. The record's Type, 0 to 4, chooses its sounds, its shadow and
   the way it blows up. Returns 1. */
int __cdecl genericvehicle_Handler(message_obj *obj, ushort msg, void *data)
{
    GENV_OBJECT_VARS *genv;

    genv = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_genv *l3dParam;
        float model_scale;
        char *spline_name;

        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(GENV_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(GENV_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericVehicle.c", 468);
        }
        genv->l3dParam = l3dParam;
        genv->inst = object_CreateInstance(l3dParam->ModelName);
        if (genv->inst == NULL) {
            _assert("genv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericVehicle.c", 474);
        }
        genv->Type = (short)l3dParam->Type;
        genv->common.pos.x = l3dParam->position.x;
        genv->common.pos.y = l3dParam->position.y;
        genv->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&genv->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        genv->common.vel.x = genv->common.vel.y = genv->common.vel.z = 0.0f;
        model_scale = 1.0f;
        genv->scale = model_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&genv->inst->parts[0].matrix, model_scale * l3dParam->scaling.x,
                         model_scale * l3dParam->scaling.y, model_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&genv->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&genv->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&genv->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&genv->inst->parts[0].matrix, genv->common.pos.x, genv->common.pos.y,
                          genv->common.pos.z);
        genv->radius = genv->inst->obj->radius * genv->scale;
        obj->common = &genv->common;
        obj->inst = genv->inst;
        genv->updates_out_of_range = 0;
        genv->BobPhase = RANDOM_PLUS_MINUS(0.999f);
        genv->BobSpeed = 1.0f;
        genv->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        /* note: a vehicle of neither side joins the radar's other buildings here, but its friendly units
           when AI_EVENT_SET_SIDE gives it such a side */
        genv->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY      ? GROUP_RADAR_ENEMY_UNITS
                      : l3dParam->Side == SIDE_FRIENDLY ? GROUP_RADAR_FRIENDLY_UNITS
                                                        : GROUP_RADAR_OTHER_BUILDINGS],
            obj);
        genv->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            genv->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            genv->class5_node = NODE_NIL;
        }
        ai_sys_Create(&genv->ai, 0, obj, genericvehicle_InitAI, NULL);
        genv->snd_on = false;
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') { /* a name that starts so stands for no spline */
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericVehicle.c", 525);
            }
            ai_movement_StartSpline(genv->ai, Spline, genv->MoveSpeed, genv->l3dParam->SplineStartTime,
                                    genv->l3dParam->SplineOffset, genv->l3dParam->SplineOffsetAngle, 0.0f);
            switch (genv->Type) {
            case 0:
            case 1:
            case 3:
            case 4:
                ai_movement_SetFlags(genv->ai, MOVE_FLAG_ON_GROUND | MOVE_FLAG_ALIGN_TO_GROUND, 0);
                ai_movement_SwapHeight(genv->ai, genv->l3dParam->SplineHeight);
                break;
            }
            genericvehicle_StartEngineSound(genv);
        }
        /* a type without a shadow has zeros in the table */
        if (genericvehicle_shadow_types[genv->Type].fade_dist != 0.0f) {
            genv->shadow = shadows_Create(genericvehicle_shadow_types[genv->Type].size_x * genv->scale,
                                          genericvehicle_shadow_types[genv->Type].size_z * genv->scale,
                                          genericvehicle_shadow_types[genv->Type].type);
            genv->shadow->fade_dist = genericvehicle_shadow_types[genv->Type].fade_dist;
            genv->shadow->dir_offset = genericvehicle_shadow_types[genv->Type].dir_offset * genv->scale;
            genv->shadow->light_shift = genericvehicle_shadow_types[genv->Type].light_shift;
            genv->shadow->opacity = genericvehicle_shadow_types[genv->Type].opacity;
        } else {
            genv->shadow = NULL;
        }
        break;
    }

    case MSG_DELETE: {
        l3d_genv *l3dParam;

        genericvehicle_StopEngineSound(genv);
        if (genv->shadow != NULL) {
            gsys_free(genv->shadow);
        }
        l3dParam = genv->l3dParam;
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(genv->ai, ai_GetHealth(genv->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&genv->ai);
        object_FreeInstance(genv->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        switch (genv->State) {
        case GENV_STATE_START:
            genv->State = GENV_STATE_ACTIVE;
            /* fall through */
        case GENV_STATE_ACTIVE:
            trigger_UpdateSpheres(&genv->common, dt, genv->l3dParam->Spheres);
            ai_movement_Update(genv->ai, dt);
            obj_common_MakeMatrix(&genv->inst->parts[0].matrix, &genv->common, genv->scale);
            /* note: the matrix is made before this, so the model is drawn without this update's bob, and on a
               spline, where ai_movement_Update sets the position anew each time, without any */
            genericvehicle_UpdateBob(genv, dt);
            break;
        case GENV_STATE_DESTROYED:
            genericvehicle_Explode(genv);
            genericvehicle_PlayExplosionSound(genv);
            message_DeleteObject(obj->id);
            return 1;
        }
        if (genv->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&genv->common) != 0) {
            genv->updates_out_of_range = 0;
        } else {
            genv->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (genv->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(genv->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (genv->snd_on) {
            sndUpdateEmitter(&genv->loop_snd, &genv->common.pos.x, &genv->common.vel.x, genv->snd_vol);
        }
        object_DrawInstance(draw->view, genv->inst, &genv->common.pos, genv->radius);
        if (genv->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &genv->common, genv->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(genv->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            genericvehicle_PlayHitSound(genv);
            if (ai_ApplyDamage(genv->ai, hit->Damage) <= 0) {
                genv->State = GENV_STATE_DESTROYED;
                message_LeaveGroup(genv->hit_node, obj);
                if (genv->class5_node != NODE_NIL) {
                    message_LeaveGroup(genv->class5_node, obj);
                }
                worldobjects_SetFlagAndModCounters(
                    genv->l3dParam->DestroyEvent.SetFlag, genv->l3dParam->DestroyEvent.SetFlag_to,
                    genv->l3dParam->DestroyEvent.ModCount, genv->l3dParam->DestroyEvent.ModAmount,
                    genv->l3dParam->DestroyEvent_ModCount2, genv->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(genv->ai);
                ai_MakeUntargetable(obj);
                genericvehicle_StopEngineSound(genv);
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
            ai_movement_SetWait(genv->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;
        case AI_EVENT_CHANGE_SPEED:
            ai_movement_SetSpeed(genv->ai, event->Kind.SetSpeed.Speed, event->Kind.SetSpeed.MinSpeed,
                                 event->Kind.SetSpeed.Time, event->Kind.SetSpeed.Relative);
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(genv->ai) > 0) {
                message_LeaveGroup(genv->radar_node, obj);
                genv->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(genv->side_node, obj);
                genv->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (genv->class5_node != NODE_NIL) {
                    message_LeaveGroup(genv->class5_node, obj);
                    if (genv->l3dParam->Class5Target != 0) {
                        genv->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(genv->ai, event->Kind.Data[0]);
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

/* Sets up the AI of a generic vehicle, for ai_sys_Create: the state, and from the level record the speed,
   which has to be above 0, the health and the side. vars and data are not read. */
void __cdecl genericvehicle_InitAI(message_obj *obj, void *vars, void *data)
{
    GENV_OBJECT_VARS *genv;

    genv = obj->data;
    genv->State = GENV_STATE_START;
    genv->MoveSpeed = genv->l3dParam->SplineSpeed;
    if (!(genv->MoveSpeed > 0.0f)) {
        _assert("genv->MoveSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GenericVehicle.c", 147);
    }
    ai_SetupHealth(genv->ai, genv->l3dParam->Health, genv->l3dParam);
    ai_SetSide(genv->ai, genv->l3dParam->Side);
}

/* Plays the explosion sound of the vehicle's type at the vehicle, once. */
void __cdecl genericvehicle_PlayExplosionSound(GENV_OBJECT_VARS *genv)
{
    switch (genv->Type) {
    case 0:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 20.0f, 0.8f, 0, FX_VEHICLE_EXPLOSION,
                      MAX_VOLUME, 80);
        break;
    case 1:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.8f, 0, FX_LARGE_EXPLOSION,
                      MAX_VOLUME, 80);
        break;
    case 2:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.8f, 0, FX_EXPLOSION,
                      MAX_VOLUME, 80);
        break;
    case 3:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.8f, 0, FX_VEHICLE_EXPLOSION,
                      MAX_VOLUME, 80);
        break;
    case 4:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.8f, 0, FX_DROID_EXPLOSION,
                      MAX_VOLUME, 80);
        break;
    }
}

/* Plays the sound of a hit at the vehicle: louder for type 1, and heard only half as far for type 3. */
void __cdecl genericvehicle_PlayHitSound(GENV_OBJECT_VARS *genv)
{
    switch (genv->Type) {
    case 0:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 110, 80);
        break;
    case 1:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 125, 80);
        break;
    case 2:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 110, 80);
        break;
    case 3:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 12.0f, 0.5f, 0, FX_ARMOR_HIT, 110, 80);
        break;
    case 4:
        sndAddEmitter(NULL, &genv->common.pos.x, &genv->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, 110, 80);
        break;
    }
}

/* Starts the looping engine sound of the vehicle's type; type 4 has none. */
void __cdecl genericvehicle_StartEngineSound(GENV_OBJECT_VARS *genv)
{
    switch (genv->Type) {
    case 0:
        genv->snd_on = true;
        genv->snd_vol = 120;
        sndAddEmitterEx(&genv->loop_snd, &genv->common.pos.x, &genv->common.vel.x, 9.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        0x52, 1, 120, 0);
        break;
    case 1:
        genv->snd_on = true;
        genv->snd_vol = 125;
        sndAddEmitterEx(&genv->loop_snd, &genv->common.pos.x, &genv->common.vel.x, 18.0f, 0.8f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        0x3d, 1, 125, 0);
        break;
    case 2:
        genv->snd_on = true;
        genv->snd_vol = 120;
        sndAddEmitterEx(&genv->loop_snd, &genv->common.pos.x, &genv->common.vel.x, 15.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        0x6b, 1, 120, 0);
        break;
    case 3:
        genv->snd_on = true;
        genv->snd_vol = 124;
        sndAddEmitterEx(&genv->loop_snd, &genv->common.pos.x, &genv->common.vel.x, 15.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        0x6c, 1, 124, 0);
        break;
    }
}

/* Stops the engine sound, if it is on. */
void __cdecl genericvehicle_StopEngineSound(GENV_OBJECT_VARS *genv)
{
    if (genv->snd_on == true) {
        genv->snd_on = false;
        sndRemoveEmitter(&genv->loop_snd);
    }
}

/* Advances the vehicle's bob by dt seconds and adds its present value to the position, along the
   vehicle's own vertical axis: a sine of the phase, which runs from -1 to 1 for a full wave (2 seconds at
   the BobSpeed of 1 that MSG_NEW sets), times a quarter of the level record's BobHeight. */
void __cdecl genericvehicle_UpdateBob(GENV_OBJECT_VARS *genv, float dt)
{
    hal_matrix mtx;
    hal_vec3 bob;
    hal_vec3 delta;

    genv->BobPhase += dt * genv->BobSpeed;
    if (genv->BobPhase > 1.0f) {
        genv->BobPhase -= 2.0f;
    }
    obj_common_MakeMatrix(&mtx, &genv->common, 1.0f);
    mtx.pos[0] = mtx.pos[1] = mtx.pos[2] = 0.0f;
    bob.x = bob.z = 0.0f;
    bob.y = (float)(sin(genv->BobPhase * PI) * genv->l3dParam->BobHeight * 0.25);
    bob.y *= ai_movement_GetBobScale(genv->ai, dt); /* not in the original */
    hal_mtx_TransformPoint(&mtx, &bob, &delta);
    genv->common.pos.x += delta.x;
    genv->common.pos.y += delta.y;
    genv->common.pos.z += delta.z;
}

/* Creates the effects of the vehicle's explosion, without a sound. Types 0 and 1 get a light, an explosion,
   flying debris (5 to 7 pieces, or 15) and a mark on the ground, type 1 a shock wave
   scaled to the size of its model too; types 2 to 4 get an explosion only. */
void __cdecl genericvehicle_Explode(GENV_OBJECT_VARS *genv)
{
    hal_vec3 box_size;
    hal_vec3 center;
    hal_vec3 debris_pos;
    hal_vec3 debris_vel;
    float life;
    float size;
    float rate;
    int count;
    int i;

    sfx_jens_GetObjectBox(genv->ai->Common_MyID, &box_size, NULL);
    bound_GetWorldCenter(genv->inst, &center);
    switch (genv->Type) {
    case 0:
        weapons_CreateExplosionLight(&genv->common.pos);
        explosions_CreateExplosion(&genv->common.pos, genv->radius * 1.2f);
        count = rand() % 3 + 5;
        for (i = 0; i < count; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, genv->radius / 4.0f, 70, 0, 0);
            debris_pos.x += genv->common.pos.x;
            debris_pos.y += genv->common.pos.y;
            debris_pos.z += genv->common.pos.z;
            sfx_holger_ScaleRandom(&debris_vel, 1.0f, 2.0f);
            life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
            size = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.6f);
            rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        shadows_CreateMark(&genv->common, 1.0f * genv->scale, 1.5f * genv->scale, SHADOW_TYPE_MARK);
        break;

    case 1: {
        obj_common shock;

        shock.down = genv->common.down;
        shock.dir = genv->common.dir;
        shock.vel = box_size; /* the scale of the wave's axes */
        shock.pos = center;
        sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, 0.8f, 1.2f, 0.6f);
        explosions_CreateExplosion(&genv->common.pos, genv->radius * 5.0f);
        weapons_CreateExplosionLight(&genv->common.pos);
        for (i = 0; i < 15; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, genv->radius / 4.0f, 50, 0, 0);
            debris_pos.x += genv->common.pos.x;
            debris_pos.y += genv->common.pos.y;
            debris_pos.z += genv->common.pos.z;
            sfx_holger_ScaleRandom(&debris_vel, 1.5f, 4.0f);
            life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
            size = (float)(fabs(RANDOM_PLUS_MINUS(2.5f)) + 2.5f);
            rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        shadows_CreateMark(&genv->common, 6.0f * genv->scale, 10.0f * genv->scale, SHADOW_TYPE_MARK);
        break;
    }

    case 2:
        explosions_CreateExplosion(&genv->common.pos, genv->radius * 3.0f);
        break;
    case 3:
        explosions_CreateExplosion(&genv->common.pos, genv->radius * 3.0f);
        break;
    case 4:
        explosions_CreateExplosion(&genv->common.pos, genv->radius * 3.0f);
        break;
    }
}
