#include "rs3d_decls.h"

/* yachts.c: yachts, craft that fly along a spline and can be stopped instead of destroyed: beside its health
   a yacht has an ion health, which only ion shots lower. The less of it is left, the slower the yacht flies;
   without any it stops and rocks where it is, and an event of its level record is set off. Other shots take
   its health, until it explodes. A record can make a yacht IonProof, for which every shot counts as an
   ordinary one. */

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
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for an object of message_CreateClone; data: OBJGEN_NEW_MSG */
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
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

/* message_obj.flags */
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* made by message_CreateClone for an object generator */
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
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

#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3 /* the category of a level record */
#endif

#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1 /* sends the object AI_EVENT_SPEED_CHANGED while its speed eases */
#endif

#ifndef GLOW_NONE
#define GLOW_NONE 0xff /* sfx_glow.kind */
#endif

#ifndef WEAPON_ION
#define WEAPON_ION 12 /* DAMAGE_MSG.Weapon */
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

#ifndef CARDINAL_AXIS_X
#define CARDINAL_AXIS_X 0
#endif
#ifndef CARDINAL_AXIS_Z
#define CARDINAL_AXIS_Z 2
#endif

#ifndef PI
#define PI 3.1415927f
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

/* the yacht's sounds */
#ifndef FX_LARGE_EXPLOSION
#define FX_LARGE_EXPLOSION 0x23 /* of a yacht, but also of a train's car or a power generator, for example */
#endif
#ifndef FX_ION_HIT
#define FX_ION_HIT 0x35 /* an ion shot's hit */
#endif
#ifndef FX_YACHT_ENGINE
#define FX_YACHT_ENGINE 0x36
#endif
#ifndef FX_YACHT_DISABLED
#define FX_YACHT_DISABLED 0x44
#endif
#ifndef FX_HULL_HIT
#define FX_HULL_HIT 0x4f /* a shot on a shuttle's or a yacht's hull */
#endif

#ifndef YACHT_ENGINE_VOLUME
#define YACHT_ENGINE_VOLUME 110 /* the most, near the yacht */
#endif

/* YACHT_OBJECT_VARS.spline_state */
#ifndef YACHT_STATE_STILL
#define YACHT_STATE_STILL 0 /* has no spline */
#endif
#ifndef YACHT_STATE_FLYING
#define YACHT_STATE_FLYING 1 /* follows its spline */
#endif
#ifndef YACHT_STATE_ROCKING
#define YACHT_STATE_ROCKING 2 /* new without ion health, or come to a stop on its spline */
#endif
#ifndef YACHT_STATE_DESTROYED
#define YACHT_STATE_DESTROYED 3 /* explodes in its next update */
#endif

#ifndef NUM_DISABLED_SPARKS
#define NUM_DISABLED_SPARKS 6 /* the sparks that jump about on a disabled yacht */
#endif

/* a random number from -range to just under range */
#ifndef RANDOM_PLUS_MINUS
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* The message handler of a yacht, a craft that flies along a spline and has, beside its health, an ion
   health, which only ion shots lower. It always returns 1.
   - MSG_NEW, MSG_NEW_CLONE: allocates the yacht's variables and sets them up from its level record, an
     l3d_yacht: data itself, or, for one made by an object generator, the l3dCloneParam of data. It flies
     only when it has a spline and ion health.
   - MSG_DELETE: gives back what the yacht holds, and its level record.
   - MSG_UPDATE: moves or rocks the yacht. One that MSG_DAMAGE has destroyed explodes and is deleted
     instead. One with OnMapGrid in its record is deleted too when it is out of range for more than
     MAX_UPDATES_OUT_OF_RANGE updates in a row, and any at the end of a spline with none to follow.
   - MSG_DRAW: draws the model and its glows, and moves the engine's sound to its place.
   - MSG_COLLISION: pushes a yacht that flies 0.2 off its spline and back again, to the side away from the
     object it met; ai_movement_Push has up and down the wrong way round.
   - MSG_DAMAGE: an ion shot takes its damage off the ion health and slows the yacht down, to a stop when
     none is left; any other shot, or each when the record says IonProof, takes it off the health. The shot
     is deleted in any case.
   - MSG_AI_EVENT: makes the yacht wait on its spline, rock once its speed is 0, or change its side.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   Any other message does nothing. */
int __cdecl yachts_Handler(message_obj *obj, ushort msg, void *data)
{
    YACHT_OBJECT_VARS *yacht;
    int i;

    yacht = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_yacht *l3dParam;
        OBJGEN_NEW_MSG *gen_msg;
        char *spline_name;

        l3dParam = data;
        gen_msg = data; /* in MSG_NEW_CLONE */
        /* note: worldobjects_CreateClone has message.c give a generated yacht a slot of 256 bytes, which is lost
           here; when the yacht is deleted, message_FreeUmem takes this block for that slot and writes in front of it */
        obj->data = gsys_malloc(sizeof(YACHT_OBJECT_VARS), 0);
        yacht = obj->data;
        if (obj->data == NULL) {
            _assert("obj->data", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Yachts.c", 326);
        }
        if (!(obj->flags & OBJ_CLONE)) {
            yacht->l3dParam = l3dParam;
            yacht->common.pos.x = l3dParam->position.x;
            yacht->common.pos.y = l3dParam->position.y;
            yacht->common.pos.z = l3dParam->position.z;
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            l3dParam = gen_msg->l3dCloneParam;
            yacht->l3dParam = l3dParam;
            switch (gen_msg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                yacht->common.pos = *gen_msg->AppearPos;
                spline_name = gen_msg->AppearName;
                break;
            default:
                /* note: a generator whose place is a box or a sphere gets a yacht at the world's origin */
                yacht->common.pos.x = 0.0f;
                yacht->common.pos.y = 0.0f;
                yacht->common.pos.z = 0.0f;
                spline_name = "-";
                break;
            }
        }
        yacht->inst = object_CreateInstance(l3dParam->ModelName);
        if (yacht->inst == NULL) {
            _assert("yacht->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Yachts.c", 359);
        }
        obj_common_SetAngles(&yacht->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        yacht->common.vel.x = yacht->common.vel.y = yacht->common.vel.z = 0.0f;
        hal_mtx_SetScale(&yacht->inst->parts[0].matrix, l3dParam->scaling.x, l3dParam->scaling.y,
                         l3dParam->scaling.z);
        hal_mtx_RotateX(&yacht->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&yacht->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&yacht->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&yacht->inst->parts[0].matrix, yacht->common.pos.x, yacht->common.pos.y,
                          yacht->common.pos.z);
        obj->common = &yacht->common;
        obj->inst = yacht->inst;
        yacht->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        yacht->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY      ? GROUP_RADAR_ENEMY_UNITS
                      : l3dParam->Side != SIDE_FRIENDLY ? GROUP_RADAR_OTHER_BUILDINGS
                                                        : GROUP_RADAR_FRIENDLY_UNITS],
            obj);
        yacht->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_FLYERS : GROUP_FRIENDLY_FLYERS], obj);
        if (l3dParam->Class5Target != 0) {
            yacht->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            yacht->class5_node = NODE_NIL;
        }
        yacht->radius = yacht->inst->obj->radius * yacht->l3dParam->scaling.x * 1.25f;
        ai_sys_Create(&yacht->ai, 0, obj, yachts_InitAI, msg == MSG_NEW ? NULL : gen_msg);
        if (yacht->spline_state != YACHT_STATE_ROCKING && *spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Yachts.c", 395);
            }
            ai_movement_StartSpline(yacht->ai, Spline, yacht->l3dParam->SplineSpeed,
                                    yacht->l3dParam->SplineStartTime, yacht->l3dParam->SplineOffset,
                                    yacht->l3dParam->SplineOffsetAngle, 0.5f);
            ai_movement_SetFlags(yacht->ai, MOVE_FLAG_SEND_SPEED, 0);
            ai_movement_SetSpeed(yacht->ai, (float)yacht->ion_health / (float)yacht->max_ion_health, 0.0f, 0.0f,
                                 true);
            yacht->spline_state = YACHT_STATE_FLYING;
            if (l3dParam->StartNoseUp != 0) {
                ai_movement_SetNoseUp(yacht->ai);
            }
            yachts_StartEngineSound(yacht);
        }
        yacht->updates_out_of_range = 0;
        yacht->field_0x48 = 0.0f;
        if (yacht->ion_health <= 0) {
            for (i = 0; i < NUM_DISABLED_SPARKS; i++) {
                sfx_jens_CreateIonEffect(NULL, obj->id, 0.6f, true);
            }
        }
        sfx_holger_InitGlows(&yacht->glow, yacht->inst);
        break;
    }

    case MSG_DELETE: {
        l3d_yacht *l3dParam;

        if (yacht->snd_on == true) {
            sndRemoveEmitter(&yacht->loop_snd);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = yacht->l3dParam;
        ai_ReleaseL3DParam(yacht->ai, ai_GetHealth(yacht->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&yacht->ai);
        sfx_holger_FreeGlows(&yacht->glow, yacht->inst);
        object_FreeInstance(yacht->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        trigger_UpdateSpheres(&yacht->common, dt, yacht->l3dParam->Spheres);
        switch (yacht->spline_state) {
        case YACHT_STATE_STILL:
            break;

        case YACHT_STATE_FLYING:
            ai_movement_Update(yacht->ai, dt);
            break;

        case YACHT_STATE_DESTROYED: {
            int count;
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            float life;
            float size;
            float rate;

            count = rand() % 5 + 5;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, yacht->radius / 2.0f, 90, 0, 0);
                debris_pos.x += yacht->common.pos.x;
                debris_pos.y += yacht->common.pos.y;
                debris_pos.z += yacht->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 2.0f, 4.0f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(2.5f)) + 2.0f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(2.0f) * 5.0f) + 20.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
            }
            sfx_holger_CreatePointShock(&yacht->common.pos, NULL, NULL, 2.5f, 1.0f);
            explosions_CreateExplosion(&yacht->common.pos, yacht->radius * 3.0f);
            yachts_PlayExplosionSound(yacht);
            message_DeleteObject(obj->id);
            return 1;
        }

        case YACHT_STATE_ROCKING:
            yachts_UpdateRocking(yacht, dt);
            break;
        }
        if (yacht->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&yacht->common)) {
            yacht->updates_out_of_range = 0;
        } else {
            yacht->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (yacht->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (yacht->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&yacht->glow, yacht->inst, *(float *)data);
        }
        ai_sys_CheckRemove(yacht->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        obj_common_MakeMatrixPerAxis(&yacht->inst->parts[0].matrix, &yacht->common, &yacht->l3dParam->scaling);
        if (object_DrawInstance(draw->view, yacht->inst, &yacht->common.pos, yacht->radius) &&
            yacht->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&yacht->glow, yacht->inst, draw);
        }
        if (yacht->snd_on == true) {
            sndUpdateEmitter(&yacht->loop_snd, &yacht->common.pos.x, &yacht->common.vel.x, YACHT_ENGINE_VOLUME);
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
            push.x = yacht->common.pos.x - other->pos.x;
            push.y = yacht->common.pos.y - other->pos.y;
            push.z = yacht->common.pos.z - other->pos.z;
            dist = hal_vec_Length(&push);
            if (dist > 0.0f) {
                push.x = push.x / dist * 0.2f;
                push.y = push.y / dist * 0.2f;
                push.z = push.z / dist * 0.2f;
                ai_movement_Push(yacht->ai, &push);
            }
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        switch (hit->Weapon) {
        case WEAPON_ION:
            if (yacht->l3dParam->IonProof == 0) {
                if (hit->Hit != NULL) {
                    hal_vec3 hit_pos;

                    sfx_jens_GetPosInFront(hit->Hit, 0, &hit_pos, 0.2f);
                    explosions_CreateIonExplosion(&hit_pos, 0.4f);
                }
                if (yacht->ion_health > 0) {
                    yachts_PlayIonHitSound(yacht);
                    if (ai_GetSide(yacht->ai) == SIDE_ENEMY && !cutscene_playing) {
                        sm_AddActivity(500);
                    }
                    yacht->ion_health -= hit->Damage;
                    if (yacht->ion_health <= 0) {
                        yacht->ion_health = 0;
                        if (!(obj->flags & OBJ_CLONE)) {
                            /* a yacht made from the record again is disabled from the start */
                            yacht->l3dParam->IonHealth[game_difficulty] = yacht->ion_health;
                            ai_SaveL3DPosition(yacht->ai, (l3d_object *)yacht->l3dParam);
                        }
                        yachts_PlayDisabledSound(yacht);
                        worldobjects_SetFlagAndModCounters(
                            yacht->l3dParam->DisableEvent.SetFlag, yacht->l3dParam->DisableEvent.SetFlag_to,
                            yacht->l3dParam->DisableEvent.ModCount, yacht->l3dParam->DisableEvent.ModAmount,
                            yacht->l3dParam->DisableEvent_ModCount2, yacht->l3dParam->DisableEvent_ModAmount2);
                        for (i = 0; i < NUM_DISABLED_SPARKS; i++) {
                            sfx_jens_CreateIonEffect(NULL, obj->id, 0.6f, true);
                        }
                    }
                    /* note: the share of the full ion health is taken of the present speed, which earlier hits
                       have lowered already */
                    ai_movement_SetSpeed(yacht->ai, (float)yacht->ion_health / (float)yacht->max_ion_health,
                                         yacht->ion_health > 0 ? 0.1f : 0.0f, 4.0f, true);
                }
                break;
            }
            /* fall through */
        default:
            if (ai_GetHealth(yacht->ai) > 0) {
                sfx_jens_CreateHitEffect(hit);
                yachts_PlayHitSound(yacht);
                if (ai_GetSide(yacht->ai) == SIDE_ENEMY && !cutscene_playing) {
                    sm_AddActivity(500);
                }
                if (ai_ApplyDamage(yacht->ai, hit->Damage) <= 0) {
                    yacht->spline_state = YACHT_STATE_DESTROYED;
                    message_LeaveGroup(yacht->hit_node, obj);
                    message_LeaveGroup(yacht->radar_node, obj);
                    message_LeaveGroup(yacht->side_node, obj);
                    if (yacht->class5_node != NODE_NIL) {
                        message_LeaveGroup(yacht->class5_node, obj);
                    }
                    message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                    worldobjects_SetFlagAndModCounters(
                        yacht->l3dParam->DestroyEvent.SetFlag, yacht->l3dParam->DestroyEvent.SetFlag_to,
                        yacht->l3dParam->DestroyEvent.ModCount, yacht->l3dParam->DestroyEvent.ModAmount,
                        yacht->l3dParam->DestroyEvent_ModCount2, yacht->l3dParam->DestroyEvent_ModAmount2);
                    ai_CountKill(obj);
                    ai_MakeUntargetable(obj);
                }
            }
            break;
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
            ai_movement_SetWait(yacht->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;

        case AI_EVENT_SPEED_CHANGED:
            if (event->Kind.Speed.Now == 0.0f) {
                ai_movement_Stop(yacht->ai);
                yacht->spline_state = YACHT_STATE_ROCKING;
                yacht->rest_dir = yacht->common.dir;
                yacht->rest_down = yacht->common.down;
            }
            break;

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(yacht->ai) > 0) {
                /* note: the groups of the vehicles, while a new yacht joins those of the flyers */
                message_LeaveGroup(yacht->radar_node, obj);
                yacht->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(yacht->side_node, obj);
                yacht->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (yacht->class5_node != NODE_NIL) {
                    message_LeaveGroup(yacht->class5_node, obj);
                    if (yacht->l3dParam->Class5Target != 0) {
                        yacht->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(yacht->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a yacht: health, side, ion health, state and rocking;
   the yacht's l3dParam and common have to be set. The full ion health of a yacht placed in the level is the
   record's MaxIonHealth, or, when that is 0, its IonHealth, or 1 when both are 0. A
   generated one starts with its full ion health, the record's IonHealth, or 1 when that is 0; data is its
   OBJGEN_NEW_MSG, and not read for the other. vars is not read. */
void __cdecl yachts_InitAI(message_obj *obj, void *vars, void *data)
{
    YACHT_OBJECT_VARS *yacht;
    l3d_yacht *l3dParam;

    yacht = obj->data;
    l3dParam = yacht->l3dParam;
    ai_SetupHealth(yacht->ai, yacht->l3dParam->Health, yacht->l3dParam);
    ai_SetSide(yacht->ai, yacht->l3dParam->Side);
    if (!(obj->flags & OBJ_CLONE)) {
        yacht->max_ion_health = l3dParam->MaxIonHealth;
        if (yacht->max_ion_health == 0) {
            yacht->max_ion_health = l3dParam->IonHealth[game_difficulty];
            if (yacht->max_ion_health == 0) {
                yacht->max_ion_health = 1;
            }
        }
        yacht->ion_health = l3dParam->IonHealth[game_difficulty];
    } else {
        OBJGEN_NEW_MSG *gen_msg = data;

        l3dParam = gen_msg->l3dCloneParam;
        yacht->max_ion_health = l3dParam->IonHealth[game_difficulty];
        if (yacht->max_ion_health == 0) {
            yacht->max_ion_health = 1;
        }
        yacht->ion_health = yacht->max_ion_health;
    }
    if (yacht->ion_health > 0) {
        yacht->spline_state = YACHT_STATE_STILL;
    } else {
        yacht->spline_state = YACHT_STATE_ROCKING;
    }
    yacht->rock_phase_x = 0.0f;
    yacht->rock_rate_x = (float)fabs(RANDOM_PLUS_MINUS(0.2f));
    yacht->rock_phase_z = 0.0f;
    yacht->rock_rate_z = (float)fabs(RANDOM_PLUS_MINUS(0.2f));
    yacht->rock_amplitude = 0.0f;
    yacht->rest_dir = yacht->common.dir;
    yacht->rest_down = yacht->common.down;
    yacht->snd_on = false;
}

/* Plays the sound of the yacht's explosion. */
void __cdecl yachts_PlayExplosionSound(YACHT_OBJECT_VARS *yacht)
{
    sndAddEmitter(NULL, &yacht->common.pos.x, &yacht->common.vel.x, 24.0f, 0.8f, 0, FX_LARGE_EXPLOSION, 125, 80);
}

/* Plays the sound of a hit that lowers the yacht's health. */
void __cdecl yachts_PlayHitSound(YACHT_OBJECT_VARS *yacht)
{
    sndAddEmitter(NULL, &yacht->common.pos.x, &yacht->common.vel.x, 18.0f, 0.3f, 0, FX_HULL_HIT, 120, 40);
}

/* Plays the sound of a hit that lowers the yacht's ion health. */
void __cdecl yachts_PlayIonHitSound(YACHT_OBJECT_VARS *yacht)
{
    sndAddEmitter(NULL, &yacht->common.pos.x, &yacht->common.vel.x, 20.0f, 0.3f, 0, FX_ION_HIT, 125, 80);
}

/* Plays the sound of the hit that takes the last of the yacht's ion health. */
void __cdecl yachts_PlayDisabledSound(YACHT_OBJECT_VARS *yacht)
{
    sndAddEmitter(NULL, &yacht->common.pos.x, &yacht->common.vel.x, 24.0f, 0.8f, 0, FX_YACHT_DISABLED, 126, 90);
}

/* Starts the looping sound of the yacht's engine, and marks it on. */
void __cdecl yachts_StartEngineSound(YACHT_OBJECT_VARS *yacht)
{
    yacht->snd_on = true;
    sndAddEmitterEx(&yacht->loop_snd, &yacht->common.pos.x, &yacht->common.vel.x, 10.0f, 0.1f,
                    SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                    FX_YACHT_ENGINE, 1, YACHT_ENGINE_VOLUME, 40);
}

/* Rocks a yacht that has stopped, by one time step of dt seconds: sets its direction and its down vector to
   those it rests in (rest_dir, rest_down), turned about the world's x and z axes by the sines of two phases.
   The angles go up to rock_amplitude degrees, which grows by half a degree a second up to 1. */
void __cdecl yachts_UpdateRocking(YACHT_OBJECT_VARS *yacht, float dt)
{
    hal_quat rot;
    hal_quat rot_x;
    hal_quat rot_z;
    hal_vec3 rotated;

    yacht->rock_phase_x = dt * yacht->rock_rate_x + yacht->rock_phase_x;
    if (yacht->rock_phase_x > 1.0f) {
        yacht->rock_phase_x -= 2.0f;
    }
    /* note: the rate of the other phase again; nothing reads rock_rate_z, and the two phases stay equal */
    yacht->rock_phase_z = dt * yacht->rock_rate_x + yacht->rock_phase_z;
    if (yacht->rock_phase_z > 1.0f) {
        yacht->rock_phase_z -= 2.0f;
    }
    yacht->rock_amplitude = dt * 0.5f + yacht->rock_amplitude;
    if (yacht->rock_amplitude > 1.0f) {
        yacht->rock_amplitude = 1.0f;
    }
    hal_quat_SetCardinalAxisAngle(&rot_x, CARDINAL_AXIS_X,
                                  (float)(sin(yacht->rock_phase_x * PI) * yacht->rock_amplitude));
    hal_quat_SetCardinalAxisAngle(&rot_z, CARDINAL_AXIS_Z,
                                  (float)(sin(yacht->rock_phase_z * PI) * yacht->rock_amplitude));
    hal_quat_Multiply(&rot_z, &rot_x, &rot);
    hal_quat_RotateVector(&rot, &yacht->rest_dir, &rotated);
    yacht->common.dir = rotated;
    hal_quat_RotateVector(&rot, &yacht->rest_down, &rotated);
    yacht->common.down = rotated;
}
