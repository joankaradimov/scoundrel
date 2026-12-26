#include "rs3d_decls.h"

/* train.c: the cars of a train, each an object of its own: the Imperial engine, defense car and container,
   the Rebel engine and cargo car. Each follows the spline that its level record names, if it names one, by
   itself; an engine finds the cars behind it through the links of the level records, passes changes of
   speed on to them, and sends those destroyed at the end of the train off the track. The Imperial engine
   and the defense car have guns and missiles. Ion shots lower a health of their own, and a car that has
   lost it is disabled: its guns no longer fire, and an event of its level record is set off; a destroyed
   engine falls off the track, while another car stays on it as a wreck until it is sent off. */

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
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_CHANGE_SPEED
#define AI_EVENT_CHANGE_SPEED 5 /* Kind.SetSpeed */
#endif
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif
#ifndef AI_EVENT_DERAIL
#define AI_EVENT_DERAIL 10 /* no data: a destroyed car leaves the track */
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
#ifndef GROUP_RADAR_FRIENDLY_UNITS
#define GROUP_RADAR_FRIENDLY_UNITS 22
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef TEX_ANIM_ERROR
#define TEX_ANIM_ERROR 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef MOVE_FLAG_SEND_SPEED
#define MOVE_FLAG_SEND_SPEED 0x1
#endif
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef CARDINAL_AXIS_Z
#define CARDINAL_AXIS_Z 2
#endif
#ifndef CARDINAL_AXIS_NEG_Z
#define CARDINAL_AXIS_NEG_Z 5
#endif
#ifndef L3D_TYPE_TRAIN_ENGINE
#define L3D_TYPE_TRAIN_ENGINE 0x2f /* l3d_tr_engine.BaseType, as are the next */
#endif
#ifndef L3D_TYPE_TRAIN_DEFENSE
#define L3D_TYPE_TRAIN_DEFENSE 0x30
#endif
#ifndef L3D_TYPE_TRAIN_CONTAINER
#define L3D_TYPE_TRAIN_CONTAINER 0x31
#endif
#ifndef L3D_TYPE_TRAIN_REBEL_ENGINE
#define L3D_TYPE_TRAIN_REBEL_ENGINE 0x34
#endif
#ifndef L3D_TYPE_TRAIN_REBEL_CARGO
#define L3D_TYPE_TRAIN_REBEL_CARGO 0x35
#endif
#ifndef TRAIN_ENGINE
#define TRAIN_ENGINE 0 /* TRAIN_OBJECT_VARS.Type */
#endif
#ifndef TRAIN_DEFENSE
#define TRAIN_DEFENSE 1
#endif
#ifndef TRAIN_CONTAINER
#define TRAIN_CONTAINER 2
#endif
#ifndef TRAIN_REBEL_ENGINE
#define TRAIN_REBEL_ENGINE 3
#endif
#ifndef TRAIN_REBEL_CARGO
#define TRAIN_REBEL_CARGO 4
#endif
#ifndef TRAIN_STATE_START
#define TRAIN_STATE_START 0 /* until the first update */
#endif
#ifndef TRAIN_STATE_ACTIVE
#define TRAIN_STATE_ACTIVE 1
#endif
#ifndef TRAIN_STATE_EXPLODING
#define TRAIN_STATE_EXPLODING 2 /* out of health, with Explosions blasts to come */
#endif
#ifndef TRAIN_STATE_WRECK
#define TRAIN_STATE_WRECK 3 /* shown by the destroyed model, on the track until it is derailed */
#endif
#ifndef TRAIN_STATE_FALLING
#define TRAIN_STATE_FALLING 4 /* off the track; blows up and is deleted when it hits the ground */
#endif
#ifndef TRAIN_NUM_GUNS
#define TRAIN_NUM_GUNS 3
#endif
#ifndef TRAIN_GUN_RANGE
#define TRAIN_GUN_RANGE 15.0f
#endif
#ifndef TRAIN_MISSILE_RANGE
#define TRAIN_MISSILE_RANGE 50.0f
#endif
#ifndef TRAIN_LINK_DELAY
#define TRAIN_LINK_DELAY 3 /* the updates until train_FindLinkIDs looks for the linked cars */
#endif
#ifndef TRAIN_TURRET_VOLUME
#define TRAIN_TURRET_VOLUME 110
#endif
#ifndef TRAIN_ENGINE_VOLUME
#define TRAIN_ENGINE_VOLUME 120
#endif
#ifndef FX_LARGE_EXPLOSION
#define FX_LARGE_EXPLOSION 0x23 /* of a train's car, a yacht or the World Devastator */
#endif
#ifndef FX_ION_HIT
#define FX_ION_HIT 0x35 /* an ion shot's hit */
#endif
#ifndef FX_TRAIN_ENGINE
#define FX_TRAIN_ENGINE 0x45
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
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

/* A random number from -range to a little under range. */
#ifndef RANDOM_PLUS_MINUS
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* A random number from 0 to range, a double. */
#ifndef RANDOM_UP_TO
#define RANDOM_UP_TO(range) fabs(((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif

/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif

/* sound effects */
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains */
#endif
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns; here the engine's gun 0 */
#endif
#ifndef FX_GTURRET_MOTOR
#define FX_GTURRET_MOTOR 0x27 /* the gun turret's motor; here a car's guns */
#endif
#ifndef FX_GTURRET_MISSILE
#define FX_GTURRET_MISSILE 0x30 /* the gun turret's missile; here a car's */
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

#ifndef L3D_CAT_TYPE_GEOMETRY
#define L3D_CAT_TYPE_GEOMETRY 0
#endif

#ifndef TRAIN_MAX_LINKS
#define TRAIN_MAX_LINKS 16 /* the length of TRAIN_OBJECT_VARS.LinkID and LinkActive */
#endif

/* hob_tnode.flags: which parts of the template are set */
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

#ifndef PI
#define PI 3.1415927f
#endif

#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef TRAIN_SPEECH_PAUSE
#define TRAIN_SPEECH_PAUSE 10.0f /* seconds between two remarks about hits on the same side's train */
#endif

/* Sets mtx to a part's template transform up to the point where the part's own turn or shift goes in;
   TNODE_END_MATRIX adds what comes after that. */
#ifndef TNODE_BEGIN_MATRIX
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
#endif

#ifndef TNODE_END_MATRIX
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
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_KM00R03
#define SPEECH_KM00R03 170
#endif
#ifndef SPEECH_KM00R29
#define SPEECH_KM00R29 196
#endif
#ifndef SPEECH_LU25I16
#define SPEECH_LU25I16 349
#endif

/* The message handler of a train car of any type; obj->data has to be memory for a TRAIN_OBJECT_VARS. It
   always returns 1.
   - MSG_NEW: sets the car up from its level record data, whose address it keeps. The car moves, an engine
     with its sound, only when the record names a spline.
   - MSG_DELETE: gives back what the car holds, and its level record.
   - MSG_UPDATE: moves the car; an Imperial engine or a defense car that is not Disabled also aims and fires.
     A car that MSG_DAMAGE has destroyed smokes and explodes several times. An engine then falls off the track; any
     other car stays on it as a wreck until AI_EVENT_DERAIL has come. A falling car is deleted when it hits the
     ground, and any car whose record has OnMapGrid when it has been out of range for more than
     MAX_UPDATES_OUT_OF_RANGE updates in a row.
   - MSG_DRAW: draws the car and its shadow, and moves the sounds that are on to its place.
   - MSG_DAMAGE: an ion hit takes its damage off the IonHealth of a car not Disabled, and with none left it is
     Disabled and the flag and counters of its DisableEvent change. Any other hit takes it off the health, if any,
     but not while an engine's record keeps it invulnerable, and not when it is the car's own missile. With no
     health left the car stops being a target, and the flag and counters of its DestroyEvent change. The
     shot is deleted in any case.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   - MSG_AI_EVENT: makes the car wait on its spline, changes its speed (an engine passes that on to its linked
     cars), puts it on another side if it has health left, or has it leave the track once it is destroyed.
   Any other message does nothing. */
int __cdecl train_Handler(message_obj *obj, ushort msg, void *data)
{
    TRAIN_OBJECT_VARS *train;

    train = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_tr_engine *l3dParam;
        char *model_name;
        float inv_scale;
        int gun;
        TRAIN_AI_VARS *user;
        char *spline_name;

        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(TRAIN_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(TRAIN_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1686);
        }
        train->l3dParam = l3dParam;
        switch (l3dParam->BaseType) {
        default:
            _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1694);
            /* fall through */
        case L3D_TYPE_TRAIN_ENGINE:
            train->Type = TRAIN_ENGINE;
            model_name = "tr_engine";
            break;
        case L3D_TYPE_TRAIN_DEFENSE:
            train->Type = TRAIN_DEFENSE;
            model_name = "tr_defense";
            break;
        case L3D_TYPE_TRAIN_CONTAINER:
            train->Type = TRAIN_CONTAINER;
            model_name = "tr_container";
            break;
        case L3D_TYPE_TRAIN_REBEL_ENGINE:
            train->Type = TRAIN_REBEL_ENGINE;
            model_name = "r_tr_engine";
            break;
        case L3D_TYPE_TRAIN_REBEL_CARGO:
            train->Type = TRAIN_REBEL_CARGO;
            model_name = "r_tr_cargo";
            break;
        }
        train->inst = object_CreateInstance(model_name);
        if (train->inst == NULL) {
            _assert("train->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1718);
        }
        train->inst->lod_dists = train_lod_dists;
        if (train->Type == TRAIN_ENGINE) {
            train->HatchAnimID = tex_anim_Load("trn_eng_topmain", "imp_stuff/trainhatch");
            if (train->HatchAnimID == TEX_ANIM_ERROR) {
                _assert("train->HatchAnimID != TEX_ANIM_ERROR",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1724);
            }
        }

        train->common.pos.x = l3dParam->position.x;
        train->common.pos.y = l3dParam->position.y;
        train->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&train->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        train->common.vel.x = train->common.vel.y = train->common.vel.z = 0.0f;
        inv_scale = 1.0f / train->inst->obj->scale;
        train->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&train->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&train->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&train->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&train->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&train->inst->parts[0].matrix, train->common.pos.x, train->common.pos.y,
                          train->common.pos.z);
        train->radius = train->inst->obj->radius * train->scale;
        obj->common = &train->common;
        obj->inst = train->inst;
        train->OutOfRangeCount = 0;

        for (gun = 0; gun < TRAIN_NUM_GUNS; gun++) {
            if (train_gun_types[train->Type].TopNames[gun] != NULL) {
                train->tnode_Top[gun] = object_FindTNode(train->inst, train_gun_types[train->Type].TopNames[gun],
                                                         &train->tmpl_Top[gun]);
            } else {
                train->tnode_Top[gun] = NULL;
            }
            if (train_gun_types[train->Type].BarrelNames[gun] != NULL) {
                train->tnode_Barrel[gun] = object_FindTNode(
                    train->inst, train_gun_types[train->Type].BarrelNames[gun], &train->tmpl_Barrel[gun]);
            } else {
                train->tnode_Barrel[gun] = NULL;
            }
            if (train_gun_types[train->Type].RohrNames[gun] != NULL) {
                train->tnode_Rohr[gun] = object_FindTNode(train->inst, train_gun_types[train->Type].RohrNames[gun],
                                                          &train->tmpl_Rohr[gun]);
            } else {
                train->tnode_Rohr[gun] = NULL;
            }
        }

        train->HitGroupNode = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        train->RadarGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        train->SideGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            train->Class5GroupNode = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            train->Class5GroupNode = NODE_NIL;
        }

        ai_sys_Create(&train->ai, sizeof(TRAIN_AI_VARS), obj, train_InitAI, NULL);
        user = train->ai->type_vars;
        user->BobPhase = (float)RANDOM_UP_TO(0.2f);
        user->BobSpeed = 1.0f;
        user->snd_a_on = 0;
        user->snd_b_on = 0;

        /* SplineNameOffset counts from the record's start; a name that starts with '-' stands for no spline */
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1793);
            }
            ai_movement_StartSpline(train->ai, Spline, user->MoveSpeed, train->l3dParam->SplineStartTime,
                                    train->l3dParam->SplineOffset, train->l3dParam->SplineOffsetAngle, 0.0f);
            ai_movement_SetFlags(train->ai, MOVE_FLAG_SEND_SPEED | MOVE_FLAG_SEND_WAIT_OVER, 0);
            train_StartEngineSound(train);
        }

        train->shadow = shadows_Create(train_shadow_types[train->Type].size_x * train->scale,
                                       train_shadow_types[train->Type].size_z * train->scale,
                                       train_shadow_types[train->Type].type);
        train->shadow->fade_dist = train_shadow_types[train->Type].fade_dist;
        train->shadow->dir_offset = train_shadow_types[train->Type].dir_offset * train->scale;
        train->shadow->light_shift = train_shadow_types[train->Type].light_shift;
        train->shadow->opacity = train_shadow_types[train->Type].opacity;
        break;
    }

    case MSG_DELETE: {
        l3d_tr_engine *l3dParam;

        train_StopTurretSound(train);
        train_StopEngineSound(train);
        if (train->shadow != NULL) {
            gsys_free(train->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = train->l3dParam;
        ai_ReleaseL3DParam(train->ai, ai_GetHealth(train->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&train->ai);
        object_FreeInstance(train->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        train_UpdateRecoil(train, dt * 4.0f);
        switch (train->State) {
        case TRAIN_STATE_START:
            train->State = TRAIN_STATE_ACTIVE;
            /* fall through */
        case TRAIN_STATE_ACTIVE:
            trigger_UpdateSpheres(&train->common, dt, train->l3dParam->Spheres);
            ai_movement_Update(train->ai, dt);
            train_UpdateBob(train, dt);
            train_UpdateTurretNodes(train, dt);
            switch (train->Type) {
            case TRAIN_ENGINE:
                train_FindLinkIDs(train);
                train_DerailDeadCoaches(train);
                /* fall through */
            case TRAIN_DEFENSE:
                if (!train->Disabled) {
                    ai_UpdateTarget(train->ai, train->l3dParam->TargetClass, train->l3dParam->TargetClass2, dt);
                    train_AimTurrets(train, dt);
                    train_UpdateGuns(train, dt);
                }
                break;
            case TRAIN_REBEL_ENGINE:
                train_FindLinkIDs(train);
                train_DerailDeadCoaches(train);
                break;
            }
            break;

        case TRAIN_STATE_EXPLODING:
            ai_movement_Update(train->ai, dt);
            train_UpdateBob(train, dt);
            train_UpdateTurretNodes(train, dt);
            if (!train->SmokeStarted) {
                train->SmokeStarted = 1;
                train_StartSmoke(train);
            } else {
                train->ExplosionTimer -= dt;
                if (train->ExplosionTimer <= 0.0f) {
                    train->ExplosionTimer = (rand() % 4) * (1.0f / 30.0f);
                    train->Explosions--;
                    if (train->Explosions > 0) {
                        hal_vec3 expl_pos;

                        expl_pos.x = RANDOM_PLUS_MINUS(0.1f) + train->common.pos.x;
                        expl_pos.y = train->common.pos.y - 0.6f;
                        expl_pos.z = RANDOM_PLUS_MINUS(1.0f) + train->common.pos.z;
                        explosions_CreateExplosion(&expl_pos, (float)(RANDOM_UP_TO(1.0f) + 1.0f));
                        train_PlayHitSound(train);
                    } else {
                        explosions_CreateExplosion(&train->common.pos, train->radius * 3.0f);
                        train_PlayExplosionSound(train);
                        if (train->Type == TRAIN_ENGINE || train->Type == TRAIN_REBEL_ENGINE) {
                            train->Derailed = 1;
                        } else {
                            train_CreateDestroyedInstance(train);
                        }
                        if (!train->Derailed) {
                            train->State = TRAIN_STATE_WRECK;
                        } else {
                            train->State = TRAIN_STATE_FALLING;
                        }
                        train->FallSpeed = 0.0f;
                        train->FallSpin = 0.0f;
                        train->FallSpinAxis = (rand() & 1) ? CARDINAL_AXIS_Z : CARDINAL_AXIS_NEG_Z;
                    }
                }
            }
            break;

        case TRAIN_STATE_FALLING: {
            bool on_ground;

            on_ground = train_UpdateFall(train, dt);
            train_UpdateTurretNodes(train, dt);
            if (on_ground == true) {
                int count;
                int i;
                hal_vec3 debris_pos; /* later the center of the model's box */
                hal_vec3 debris_vel;
                obj_common shock;

                count = rand() % 5 + 5;
                for (i = 0; i < count; i++) {
                    float life;
                    float size;
                    float rate;

                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, train->radius / 2.0f, 90, 0, 0);
                    debris_pos.x += train->common.pos.x;
                    debris_pos.y += train->common.pos.y;
                    debris_pos.z += train->common.pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                    life = (float)(RANDOM_UP_TO(0.3f) + 0.3f);
                    size = (float)(RANDOM_UP_TO(2.5f) + 2.0f);
                    rate = (float)(fabs(RANDOM_PLUS_MINUS(2.0f) * 5.0f) + 20.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                }
                sfx_jens_CreateSmoke(&train->common.pos, NODE_NIL, 2.0f, 1.5f, 1.2f, 0.8f);
                /* a shock wave's vel is the scale of its axes: here the size of the model. note: the center of the
                   model's box comes in the car's own frame and is added to the world position unturned, so with
                   the car nose down the wave is not at the box's center */
                gsys_memcpy(&shock, &train->common, sizeof(obj_common));
                sfx_jens_GetObjectBox(obj->id, &shock.vel, &debris_pos);
                shock.pos.x += debris_pos.x;
                shock.pos.y += debris_pos.y;
                shock.pos.z += debris_pos.z;
                sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, train->radius * 0.7f,
                                             train->radius * 1.1f, 0.5f);
                explosions_CreateExplosion(&train->common.pos, train->radius * 3.5f);
                train_PlayExplosionSound(train);
                message_DeleteObject(obj->id);
                return 1;
            }
            break;
        }

        case TRAIN_STATE_WRECK:
            ai_movement_Update(train->ai, dt);
            train_UpdateBob(train, dt);
            train_UpdateTurretNodes(train, dt);
            if (train->Derailed) {
                train->State = TRAIN_STATE_FALLING;
            }
            break;
        }

        if (train->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&train->common) != 0) {
            train->OutOfRangeCount = 0;
        } else {
            train->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (train->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(train->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        TRAIN_AI_VARS *user;

        draw = data;
        user = train->ai->type_vars;
        if (user->snd_a_on) {
            sndUpdateEmitter(&user->loop_snd_a, &train->common.pos.x, &train->common.vel.x, TRAIN_TURRET_VOLUME);
        }
        if (user->snd_b_on) {
            sndUpdateEmitter(&user->loop_snd_b, &train->common.pos.x, &train->common.vel.x, user->snd_b_vol);
        }
        object_DrawInstance(draw->view, train->inst, &train->common.pos, train->radius);
        if (train->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &train->common, train->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        train_PlayHitSpeech(train, hit);
        switch (hit->Weapon) {
        case WEAPON_ION: {
            int *ion_health;

            if (hit->Hit != NULL) {
                hal_vec3 ion_pos;

                sfx_jens_GetPosInFront(hit->Hit, 0, &ion_pos, 0.05f);
                explosions_CreateIonExplosion(&ion_pos, 0.4f);
            }
            train_PlayIonHitSound(train);
            if (ai_GetSide(train->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            ion_health = train->l3dParam->IonHealth;
            if (!train->Disabled) {
                ion_health[game_difficulty] -= hit->Damage;
                if (ion_health[game_difficulty] <= 0) {
                    int i;

                    train->Disabled = 1;
                    worldobjects_SetFlagAndModCounters(
                        train->l3dParam->DisableEvent.SetFlag, train->l3dParam->DisableEvent.SetFlag_to,
                        train->l3dParam->DisableEvent.ModCount, train->l3dParam->DisableEvent.ModAmount,
                        train->l3dParam->DisableEvent_ModCount2, train->l3dParam->DisableEvent_ModAmount2);
                    for (i = 0; i < 6; i++) {
                        sfx_jens_CreateIonEffect(NULL, obj->id, 0.4f, true);
                    }
                }
            }
            break;
        }

        case WEAPON_ENEMY_MISSILE:
            if (hit->ShooterID == obj->id) {
                break;
            }
            /* fall through */
        default:
            if (ai_GetHealth(train->ai) > 0) {
                sfx_jens_CreateHitEffect(hit);
                train_PlayHitSound(train);
                /* an engine takes no damage before its record's game flag is set and its game counter is high
                   enough; 0 stands for no flag and for no counter */
                if (train->Type == TRAIN_ENGINE) {
                    if ((train->l3dParam->VulnerableFlag != 0 && game_flags[train->l3dParam->VulnerableFlag] == 0)
                        || (train->l3dParam->VulnerableCounter != 0
                            && game_counters[train->l3dParam->VulnerableCounter]
                                   < train->l3dParam->VulnerableCount)) {
                        break;
                    }
                }
                if (train->Type == TRAIN_REBEL_ENGINE) {
                    l3d_r_tr_engine *p;

                    p = (l3d_r_tr_engine *)train->l3dParam;
                    if ((p->VulnerableFlag != 0 && game_flags[p->VulnerableFlag] == 0)
                        || (p->VulnerableCounter != 0 && game_counters[p->VulnerableCounter] < p->VulnerableCount)) {
                        break;
                    }
                }
                train_HandleDamage(train);
                if (ai_GetSide(train->ai) == SIDE_ENEMY && !cutscene_playing) {
                    sm_AddActivity(500);
                }
                if (ai_ApplyDamage(train->ai, hit->Damage) <= 0) {
                    train->State = TRAIN_STATE_EXPLODING;
                    train->Explosions = (char)(rand() % 8 + 10);
                    train->SmokeStarted = 0;
                    train->ExplosionTimer = 0.0f;
                    message_LeaveGroup(train->HitGroupNode, obj);
                    if (train->Class5GroupNode != NODE_NIL) {
                        message_LeaveGroup(train->Class5GroupNode, obj);
                    }
                    worldobjects_SetFlagAndModCounters(
                        train->l3dParam->DestroyEvent.SetFlag, train->l3dParam->DestroyEvent.SetFlag_to,
                        train->l3dParam->DestroyEvent.ModCount, train->l3dParam->DestroyEvent.ModAmount,
                        train->l3dParam->DestroyEvent_ModCount2, train->l3dParam->DestroyEvent_ModAmount2);
                    ai_CountKill(obj);
                    ai_ClearTarget(train->ai);
                    ai_MakeUntargetable(obj);
                    train_StopTurretSound(train);
                    train_StopEngineSound(train);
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
            ai_movement_SetWait(train->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;
        case AI_EVENT_DERAIL:
            train->Derailed = 1;
            break;
        case AI_EVENT_CHANGE_SPEED:
            if ((train->Type == TRAIN_ENGINE || train->Type == TRAIN_REBEL_ENGINE) && train->LinksFound) {
                int link;

                for (link = 0; link < train->NumLinks; link++) {
                    if (train->LinkActive[link] == 1) {
                        message_Send(train->LinkID[link], MSG_AI_EVENT, event);
                    }
                }
            }
            ai_movement_SetSpeed(train->ai, event->Kind.SetSpeed.Speed, event->Kind.SetSpeed.MinSpeed,
                                 event->Kind.SetSpeed.Time, event->Kind.SetSpeed.Relative);
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(train->ai) > 0) {
                message_LeaveGroup(train->RadarGroupNode, obj);
                train->RadarGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(train->SideGroupNode, obj);
                train->SideGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (train->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(train->Class5GroupNode, obj);
                    if (train->l3dParam->Class5Target != 0) {
                        train->Class5GroupNode = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(train->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a car, from the car's level record and Type, which have to be
   set: state, guns at rest, speed, health and side; for the Imperial engine and the defense car also the
   targeting, the guns 0 and 1 and the missile gun, and for both engines, the Imperial and the Rebel one, the search
   for their linked cars and the time of the last remark on a hit. vars is the AI's TRAIN_AI_VARS; data is not
   read. */
void __cdecl train_InitAI(message_obj *obj, void *vars, void *data)
{
    TRAIN_AI_VARS *user;
    TRAIN_OBJECT_VARS *train;
    l3d_tr_engine *l3dParam;
    int gun;

    user = vars;
    train = obj->data;
    l3dParam = train->l3dParam;
    train->State = TRAIN_STATE_START;
    for (gun = 0; gun < TRAIN_NUM_GUNS; gun++) {
        train->GunYaw[gun] = 0.0f;
        train->GunPitch[gun] = 0.0f;
        user->RecoilTime[gun] = 1.0f;
        user->RecoilAmount[gun] = 0.0f;
    }
    train->ShotPoint = 0;
    user->HatchOpen = 0;
    user->MoveSpeed = train->l3dParam->SplineSpeed;
    if (!(user->MoveSpeed > 0.0f)) {
        _assert("user->MoveSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 300);
    }
    train->Derailed = 0;
    train->Disabled = 0;
    ai_SetupHealth(train->ai, train->l3dParam->Health, train->l3dParam);
    ai_SetSide(train->ai, train->l3dParam->Side);
    switch (train->Type) {
    case TRAIN_ENGINE:
        user->TrackingSpeed = train->l3dParam->TrackingSpeed[game_difficulty];
        if (!(user->TrackingSpeed > 0.0f)) {
            _assert("user->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 313);
        }
        ai_SetupTargeting(train->ai, train->l3dParam->ViewAngle[game_difficulty],
                          train->l3dParam->ViewRange[game_difficulty], train->l3dParam->FireAngle[game_difficulty],
                          train->l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(train->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    train_FireEngineGunA, 0, train_shot_types[train->Type].ShotSpeed[0], TRAIN_GUN_RANGE, 0.0f);
        ai_SetupGun(train->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    train_FireEngineGunB, 1, train_shot_types[train->Type].ShotSpeed[1], TRAIN_GUN_RANGE, 0.0f);
        ai_InitGun(&user->MissileGun, l3dParam->MissileBurstTime, l3dParam->MissilePauseTime,
                   l3dParam->MissileShots, l3dParam->MissileJitter, train_FireEngineMissile,
                   train_shot_types[train->Type].ShotSpeed[2], TRAIN_MISSILE_RANGE, 0.0f);
        train->LinkDelay = TRAIN_LINK_DELAY;
        train->LinksFound = 0;
        train_last_speech = 0.0f;
        break;
    case TRAIN_DEFENSE:
        user->TrackingSpeed = train->l3dParam->TrackingSpeed[game_difficulty];
        if (!(user->TrackingSpeed > 0.0f)) {
            _assert("user->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 329);
        }
        ai_SetupTargeting(train->ai, train->l3dParam->ViewAngle[game_difficulty],
                          train->l3dParam->ViewRange[game_difficulty], train->l3dParam->FireAngle[game_difficulty],
                          train->l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(train->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    train_FireDefenseGunA, 0, train_shot_types[train->Type].ShotSpeed[0], TRAIN_GUN_RANGE, 0.0f);
        ai_SetupGun(train->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    train_FireDefenseGunB, 1, train_shot_types[train->Type].ShotSpeed[1], TRAIN_GUN_RANGE, 0.0f);
        ai_InitGun(&user->MissileGun, l3dParam->MissileBurstTime, l3dParam->MissilePauseTime,
                   l3dParam->MissileShots, l3dParam->MissileJitter, train_FireDefenseMissile,
                   train_shot_types[train->Type].ShotSpeed[2], TRAIN_MISSILE_RANGE, 0.0f);
        break;
    case TRAIN_REBEL_ENGINE:
        train->LinkDelay = TRAIN_LINK_DELAY;
        train->LinksFound = 0;
        train_rebel_last_speech = 0.0f;
        break;
    }
}

/* Plays the sound of the car's big explosion at its place. */
void __cdecl train_PlayExplosionSound(TRAIN_OBJECT_VARS *train)
{
    sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 24.0f, 0.5f, 0, FX_LARGE_EXPLOSION, 125, 80);
}

/* Plays the sound of a hit on the car, or of one of its small explosions, at its place. */
void __cdecl train_PlayHitSound(TRAIN_OBJECT_VARS *train)
{
    sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 24.0f, 0.4f, 0, FX_ARMOR_HIT, 110, 80);
}

/* Plays the sound of an ion weapon's hit on the car at its place. */
void __cdecl train_PlayIonHitSound(TRAIN_OBJECT_VARS *train)
{
    sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 18.0f, 0.3f, 0, FX_ION_HIT, 120, 80);
}

/* Ends the sound of the turrets' motor, if it is on. */
void __cdecl train_StopTurretSound(TRAIN_OBJECT_VARS *train)
{
    TRAIN_AI_VARS *user;

    user = train->ai->type_vars;
    if (user->snd_a_on == 1) {
        user->snd_a_on = 0;
        sndRemoveEmitter(&user->loop_snd_a);
    }
}

/* Starts the loop sound of an engine, whether it is on or not; the other cars have none. */
void __cdecl train_StartEngineSound(TRAIN_OBJECT_VARS *train)
{
    TRAIN_AI_VARS *user;

    user = train->ai->type_vars;
    switch (train->Type) {
    case TRAIN_ENGINE:
        user->snd_b_on = 1;
        user->snd_b_vol = TRAIN_ENGINE_VOLUME;
        sndAddEmitterEx(&user->loop_snd_b, &train->common.pos.x, &train->common.vel.x, 10.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_TRAIN_ENGINE, 1, TRAIN_ENGINE_VOLUME, 0);
        break;
    case TRAIN_REBEL_ENGINE:
        user->snd_b_on = 1;
        user->snd_b_vol = TRAIN_ENGINE_VOLUME;
        sndAddEmitterEx(&user->loop_snd_b, &train->common.pos.x, &train->common.vel.x, 10.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_TRAIN_ENGINE, 1, TRAIN_ENGINE_VOLUME, 0);
        break;
    }
}

/* Ends the loop sound of the engine, if it is on. */
void __cdecl train_StopEngineSound(TRAIN_OBJECT_VARS *train)
{
    TRAIN_AI_VARS *user;

    user = train->ai->type_vars;
    if (user->snd_b_on == 1) {
        user->snd_b_on = 0;
        sndRemoveEmitter(&user->loop_snd_b);
    }
}

/* Fires the engine's gun 0, a laser at the model's point "a" of number shot, after turning the shot toward
   the target by up to the level record's MaxTurn (0: not at all); with an object in the way that is no
   target it fires nothing. Each shot from 0 to 2 asks for the next one, 1/30 second later. Shot 0 starts the
   recoil, whether or not it is fired. The AI has to have a target. Always returns 0. */
int __cdecl train_FireEngineGunA(message_obj *obj, int shot)
{
    TRAIN_OBJECT_VARS *train;
    TRAIN_AI_VARS *user;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    train = obj->data;
    user = train->ai->type_vars;
    object_GetPoint(train->inst, "a", shot, &muzzle, NULL, 0);
    if (shot != 3) {
        ai_QueueGunShot(train->ai, 0.033333335f, 0);
        if (shot == 0) {
            user->RecoilTime[0] = 0.0f;
        }
    }
    max_turn = train->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(train->ai, &muzzle, train_shot_types[train->Type].ShotSpeed[0], max_turn);
    }
    if (ai_IsLineOfFireClear(train->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(train->ai, 2, &muzzle, &train_shot_types[train->Type].ShotScale[0], 0,
                      train_shot_types[train->Type].ShotSpeed[0], block_dist);
        sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 15.0f, 0.31f, 0, FX_BLASTER, 110, 40);
    }
    return 0;
}

/* Fires the engine's gun 1, a laser at the model's point "b" of number shot, as train_FireEngineGunA fires
   gun 0; but only shot 0 asks for another one. The AI has to have a target. Always returns 0. */
int __cdecl train_FireEngineGunB(message_obj *obj, int shot)
{
    TRAIN_OBJECT_VARS *train;
    TRAIN_AI_VARS *user;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    train = obj->data;
    user = train->ai->type_vars;
    object_GetPoint(train->inst, "b", shot, &muzzle, NULL, 0);
    if (shot == 0) {
        ai_QueueGunShot(train->ai, 0.033333335f, 1);
        user->RecoilTime[1] = 0.0f;
    }
    max_turn = train->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(train->ai, &muzzle, train_shot_types[train->Type].ShotSpeed[1], max_turn);
    }
    if (ai_IsLineOfFireClear(train->ai, &muzzle, 1, &block_dist) == true) {
        ai_FireWeapon(train->ai, 2, &muzzle, &train_shot_types[train->Type].ShotScale[1], 0,
                      train_shot_types[train->Type].ShotSpeed[1], block_dist);
        sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 15.0f, 0.3f, 0, FX_VEHICLE_LASER, 110, 40);
    }
    return 0;
}

/* Fires a missile of the engine from the model's point "c" of number ShotPoint, along that point's own
   direction, and sends it the id of the AI's target, NODE_NIL without one; with an object in the way that is
   no target it fires nothing. ShotPoint goes on through the five points either way. shot is not read. Always
   returns 0. */
int __cdecl train_FireEngineMissile(message_obj *obj, int shot)
{
    TRAIN_OBJECT_VARS *train;
    TRAIN_AI_VARS *user;
    obj_common muzzle;
    float block_dist;
    ushort missile;
    MISSILE_MSG mc;

    train = obj->data;
    user = train->ai->type_vars;
    object_GetPoint(train->inst, "c", train->ShotPoint, &muzzle, NULL, 0);
    train->ShotPoint = (short)((train->ShotPoint + 1) % 5);
    if (ai_IsLineOfFireClear(train->ai, &muzzle, (int)&user->MissileGun, &block_dist) == true) {
        mc.Type = WEAPON_SET_TARGET;
        mc.TargetID = ai_GetTargetID(train->ai);
        mc.SteerInterval = 0.033333335f;
        mc.MaxActiveTime = 5.0f;
        mc.MaxSpeed = 6.0f;
        mc.TurnRate = 10.0f;
        mc.AvoidGround = 1;
        missile = ai_FireWeapon(train->ai, WEAPON_ENEMY_MISSILE, &muzzle, NULL, 0,
                                train_shot_types[train->Type].ShotSpeed[2], block_dist);
        if (missile != NODE_NIL) {
            message_Send(missile, MSG_WEAPON_SET, &mc);
        }
        sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 15.0f, 0.3f, 0, FX_GTURRET_MISSILE, 110, 40);
    }
    return 0;
}

/* Fires gun 0 of the defense car: train_FireDefenseGun. */
int __cdecl train_FireDefenseGunA(message_obj *obj, int shot)
{
    return train_FireDefenseGun(obj, shot, 0);
}

/* Fires the two lasers of a gun of the defense car, 0 at the model's points "a" or 1 at its points "b",
   after turning both shots toward the target by up to the level record's MaxTurn (0: not at all). With
   an object in the way of either that is no target, neither is fired and the gun has no recoil. The AI has
   to have a target. shot is not read. Always returns 0. */
int __cdecl train_FireDefenseGun(message_obj *obj, int shot, int gun)
{
    TRAIN_OBJECT_VARS *train;
    TRAIN_AI_VARS *user;
    hal_matrix point_mtx;
    obj_common muzzle0;
    obj_common muzzle1;
    float max_turn;
    float block_dist0;
    float block_dist1; /* set by the test of the second shot, without which clear is not true */
    bool clear;

    train = obj->data;
    user = train->ai->type_vars;
    object_GetPoint(train->inst, gun == 0 ? "a" : "b", 0, &muzzle0, &point_mtx, 0);
    object_GetPoint(train->inst, gun == 0 ? "a" : "b", 1, &muzzle1, &point_mtx, 1);
    max_turn = train->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(train->ai, &muzzle0, train_shot_types[train->Type].ShotSpeed[gun], max_turn);
        ai_TurnToTarget(train->ai, &muzzle1, train_shot_types[train->Type].ShotSpeed[gun], max_turn);
    }
    if (gun == 0) {
        clear = ai_IsLineOfFireClear(train->ai, &muzzle0, 0, &block_dist0) == true &&
                ai_IsLineOfFireClear(train->ai, &muzzle1, 0, &block_dist1) == true;
    } else {
        hal_vec3 saved_dir;

        /* note: the car's direction is reversed for the two calls, as train_UpdateGuns does for its test of the
           cone, but neither reads it: they go by the muzzle's own placement */
        saved_dir = train->common.dir;
        train->common.dir.x *= -1.0f;
        train->common.dir.y *= -1.0f;
        train->common.dir.z *= -1.0f;
        clear = ai_IsLineOfFireClear(train->ai, &muzzle0, 1, &block_dist0) == true &&
                ai_IsLineOfFireClear(train->ai, &muzzle1, 1, &block_dist1) == true;
        train->common.dir = saved_dir;
    }
    if (clear == true) {
        user->RecoilTime[gun] = 0.0f;
        ai_FireWeapon(train->ai, 2, &muzzle0, &train_shot_types[train->Type].ShotScale[gun], 0,
                      train_shot_types[train->Type].ShotSpeed[gun], block_dist0);
        ai_FireWeapon(train->ai, 2, &muzzle1, &train_shot_types[train->Type].ShotScale[gun], 0,
                      train_shot_types[train->Type].ShotSpeed[gun], block_dist1);
        sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 15.0f, 0.3f, 0, FX_VEHICLE_LASER, 110, 40);
    }
    return 0;
}

/* Fires gun 1 of the defense car: train_FireDefenseGun. */
int __cdecl train_FireDefenseGunB(message_obj *obj, int shot)
{
    return train_FireDefenseGun(obj, shot, 1);
}

/* Fires a missile of the defense car from the model's point "c" of number ShotPoint, after turning the shot
   toward the target by up to the level record's MaxTurn (0: not at all); with an object in the way that is
   no target it fires nothing. ShotPoint changes between 0 and 1 either way. Unlike the engine's, the missile
   is not sent a target. The AI has to have one. shot is not read. Always returns 0. */
int __cdecl train_FireDefenseMissile(message_obj *obj, int shot)
{
    TRAIN_OBJECT_VARS *train;
    TRAIN_AI_VARS *user;
    obj_common muzzle;
    hal_vec3 saved_dir;
    float max_turn;
    float block_dist;
    bool clear;

    train = obj->data;
    user = train->ai->type_vars;
    /* note: the car's direction is reversed until the line of fire is tested, but none of the calls reads it: they
       go by the instance and by the muzzle's own placement */
    saved_dir = train->common.dir;
    train->common.dir.x *= -1.0f;
    train->common.dir.y *= -1.0f;
    train->common.dir.z *= -1.0f;
    object_GetPoint(train->inst, "c", train->ShotPoint, &muzzle, NULL, 0);
    max_turn = train->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(train->ai, &muzzle, train_shot_types[train->Type].ShotSpeed[2], max_turn);
    }
    clear = ai_IsLineOfFireClear(train->ai, &muzzle, (int)&user->MissileGun, &block_dist);
    train->common.dir = saved_dir;
    train->ShotPoint ^= 1;
    if (clear == true) {
        ai_FireWeapon(train->ai, WEAPON_ENEMY_MISSILE, &muzzle, NULL, 0, train_shot_types[train->Type].ShotSpeed[2],
                      block_dist);
        sndAddEmitter(NULL, &train->common.pos.x, &train->common.vel.x, 15.0f, 0.3f, 0, FX_GTURRET_MISSILE, 110, 40);
    }
    return 0;
}

/* Runs the guns of an engine or a defense car for dt seconds: each gun that has the target in its fire cone,
   tested along the gun's direction, is ticked, and fires when a shot is due. The engine's missiles need no
   target: from the first call at which the level record's HatchFlag is set and its HatchCounter has reached
   HatchCount (a 0 for either is no condition) they are ticked at every call that finds this so. That first
   call opens the hatch and has the AI see all around. Does nothing for the other cars. */
void __cdecl train_UpdateGuns(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;
    int gun;

    switch (train->Type) {
    case TRAIN_CONTAINER:
    case TRAIN_REBEL_ENGINE:
    case TRAIN_REBEL_CARGO:
        return;
    }

    user = train->ai->type_vars;
    for (gun = 0; gun < (train->Type != TRAIN_ENGINE ? TRAIN_NUM_GUNS : 2); gun++) {
        if (ai_HasTarget(train->ai) == true) {
            bool in_cone;
            obj_common saved_common;
            hal_matrix gun_mtx;

            /* the AI tests its cones along the car's direction, which takes the gun's for the calls.
               note: the pitch turns it about the world's x axis, whatever way the car heads */
            in_cone = false;
            saved_common = train->common;
            hal_mtx_SetRotateX(&gun_mtx, train->GunPitch[gun]);
            hal_mtx_RotateY(&gun_mtx, train->GunYaw[gun]);
            hal_mtx_TransformPoint(&gun_mtx, &saved_common.dir, &train->common.dir);
            hal_mtx_TransformPoint(&gun_mtx, &saved_common.down, &train->common.down);
            switch (train->Type) {
            case TRAIN_ENGINE:
                if (gun == 0) {
                    in_cone = ai_IsTargetInFireCone(train->ai);
                } else if (gun == 1) {
                    in_cone = ai_IsTargetInCone(train->ai, train->l3dParam->FireRange2[game_difficulty],
                                                train->l3dParam->FireAngle2[game_difficulty]);
                }
                break;
            case TRAIN_DEFENSE:
                if (gun == 0) {
                    in_cone = ai_IsTargetInFireCone(train->ai);
                } else {
                    hal_vec3 saved_dir;

                    /* guns 1 and 2 point backward at rest */
                    saved_dir = train->common.dir;
                    train->common.dir.x *= -1.0f;
                    train->common.dir.y *= -1.0f;
                    train->common.dir.z *= -1.0f;
                    in_cone = ai_IsTargetInCone(train->ai, train->l3dParam->FireRange2[game_difficulty],
                                                train->l3dParam->FireAngle2[game_difficulty]);
                    train->common.dir = saved_dir;
                }
                break;
            default:
                /* note: leaves the car's directions turned */
                continue;
            }
            if (in_cone == true) {
                switch (gun) {
                case 0:
                    ai_UpdateGun(train->ai, dt, 0, 0);
                    break;
                case 1:
                    ai_UpdateGun(train->ai, dt, 0, 1);
                    break;
                case 2:
                    ai_TickGun(train->ai, &user->MissileGun, dt, 0);
                    break;
                }
            }
            train->common = saved_common;
        }
    }

    if (train->Type == TRAIN_ENGINE &&
        (train->l3dParam->HatchFlag == 0 ||
         (train->l3dParam->HatchFlag != 0 && game_flags[train->l3dParam->HatchFlag])) &&
        (train->l3dParam->HatchCounter == 0 ||
         (train->l3dParam->HatchCounter != 0 &&
          game_counters[train->l3dParam->HatchCounter] >= train->l3dParam->HatchCount))) {
        if (!user->HatchOpen) {
            user->HatchOpen = true;
            ai_SetupTargeting(train->ai, 180.0f, train->l3dParam->ViewRange[game_difficulty],
                              train->l3dParam->FireAngle[game_difficulty], train->l3dParam->FireRange[game_difficulty]);
            tex_anim_Start(train->HatchAnimID, 5000.0f, 0);
            train->HatchFrames = 0;
        }
        /* the third call after the one that starts the hatch's animation stops it */
        switch (train->HatchFrames) {
        case 3:
            tex_anim_SetSpeed(train->HatchAnimID, 0.0f);
            train->HatchFrames++;
            break;
        case 4:
            break;
        default:
            train->HatchFrames++;
            break;
        }
        ai_TickGun(train->ai, &user->MissileGun, dt, 0);
    }
}

/* Turns the guns of an engine (train_AimEngineGuns) or a defense car toward the target, by at most
   TrackingSpeed degrees for each 1/30 second of dt, and keeps GunYaw and GunPitch within the limits of
   train_gun_types. A gun that does not see the target turns back to its rest at the same speed. A gun that is
   a thousandth of a degree or less off stops the motor's sound, which all of the car's guns share; one more
   than 10 degrees off starts it, but not when it aims at the target and has come to a limit. Does nothing for
   the other cars. */
void __cdecl train_AimTurrets(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;
    int gun;
    hal_matrix inv_mtx;
    hal_matrix mtx;
    bool target_in_view;

    user = train->ai->type_vars;
    switch (train->Type) {
    case TRAIN_CONTAINER:
    case TRAIN_REBEL_ENGINE:
    case TRAIN_REBEL_CARGO:
        return;
    }
    if (train->Type == TRAIN_ENGINE) {
        train_AimEngineGuns(train, dt);
        return;
    }

    for (gun = 0; gun < TRAIN_NUM_GUNS; gun++) {
        obj_common_MakeMatrix(&mtx, &train->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        switch (train->Type) {
        case TRAIN_DEFENSE:
            switch (gun) {
            case 0:
                target_in_view = ai_HasTarget(train->ai) == true && ai_IsTargetInView(train->ai) == true;
                break;
            case 1:
            case 2: {
                hal_vec3 saved_dir;

                /* the AI tests its cone along the car's direction, and these guns point backward at rest */
                saved_dir = train->common.dir;
                train->common.dir.x *= -1.0f;
                train->common.dir.y *= -1.0f;
                train->common.dir.z *= -1.0f;
                target_in_view = ai_HasTarget(train->ai) == true &&
                                 ai_IsTargetInCone(train->ai, train->l3dParam->ViewRange2[game_difficulty],
                                                   train->l3dParam->ViewAngle2[game_difficulty]) == true;
                train->common.dir = saved_dir;
                break;
            }
            default:
                continue;
            }
            break;
        default:
            return;
        }

        if (target_in_view == true) {
            obj_common target_buf;
            obj_common *target;
            hal_vec3 aim_dir;    /* first the target's place seen from the gun */
            hal_vec3 target_dir; /* then the gun's new direction */
            float angle;

            /* the direction from the gun to the target, in the car's own space */
            target = ai_GetTargetCommon(train->ai, &target_buf);
            hal_mtx_TransformPoint(&inv_mtx, &target->pos, &aim_dir);
            aim_dir.x += train_gun_types[train->Type].GunOffsets[gun][0] * train->scale;
            aim_dir.y += train_gun_types[train->Type].GunOffsets[gun][1] * train->scale;
            aim_dir.z += train_gun_types[train->Type].GunOffsets[gun][2] * train->scale;
            hal_vec_NormalizeCopy(&target_dir, &aim_dir);

            /* the direction the gun has now */
            hal_mtx_SetRotateX(&mtx, train->GunPitch[gun] + train_gun_types[train->Type].BaseAngle[gun]);
            hal_mtx_RotateY(&mtx, train->GunYaw[gun]);
            hal_mtx_TransformPoint(&mtx, &train_forward, &aim_dir);

            angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                bool motor_on;
                hal_quat rot;
                hal_vec3 axis; /* then the new direction, for each of the two angles */

                motor_on = false;
                if (angle > 10.0f) {
                    motor_on = true;
                }
                if (dt * 30.0f * user->TrackingSpeed < angle) {
                    angle = dt * 30.0f * user->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &aim_dir, &target_dir);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &aim_dir, &target_dir);

                axis.x = target_dir.x;
                axis.y = 0.0f;
                axis.z = target_dir.z;
                angle = train_GetYaw(&train_forward, &axis);
                hal_mtx_SetRotateY(&mtx, -angle + train_gun_types[train->Type].BaseAngle[gun]);
                hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
                axis.x = 0.0f;
                train->GunYaw[gun] = angle + train_gun_types[train->Type].BaseAngle[gun];
                train->GunPitch[gun] =
                    train_GetPitch(&train_forward, &axis) + train_gun_types[train->Type].BaseAngle[gun];

                if (train_gun_types[train->Type].BaseAngle[gun] == 0.0f) {
                    if (train->GunYaw[gun] > train_gun_types[train->Type].MaxYaw[gun]) {
                        train->GunYaw[gun] = train_gun_types[train->Type].MaxYaw[gun];
                        motor_on = false;
                    } else if (train->GunYaw[gun] < train_gun_types[train->Type].MinYaw[gun]) {
                        train->GunYaw[gun] = train_gun_types[train->Type].MinYaw[gun];
                        motor_on = false;
                    }
                    if (train->GunPitch[gun] > train_gun_types[train->Type].MaxPitch[gun]) {
                        train->GunPitch[gun] = train_gun_types[train->Type].MaxPitch[gun];
                        motor_on = false;
                    } else if (train->GunPitch[gun] < train_gun_types[train->Type].MinPitch[gun]) {
                        train->GunPitch[gun] = train_gun_types[train->Type].MinPitch[gun];
                        motor_on = false;
                    }
                } else {
                    /* with a base angle of 180 the two angles run from 0 to 360, and 0 is the gun's rest */
                    if (train->GunYaw[gun] > 180.0f) {
                        if (360.0f - train->GunYaw[gun] > train_gun_types[train->Type].MaxYaw[gun]) {
                            train->GunYaw[gun] = 360.0f - train_gun_types[train->Type].MaxYaw[gun];
                            motor_on = false;
                        }
                    } else if (train->GunYaw[gun] > train_gun_types[train->Type].MaxYaw[gun]) {
                        train->GunYaw[gun] = train_gun_types[train->Type].MaxYaw[gun];
                        motor_on = false;
                    }
                    if (train->GunPitch[gun] > 180.0f) {
                        if (360.0f - train->GunPitch[gun] > train_gun_types[train->Type].MaxPitch[gun]) {
                            train->GunPitch[gun] = 360.0f - train_gun_types[train->Type].MaxPitch[gun];
                            motor_on = false;
                        }
                    } else if (-train->GunPitch[gun] < train_gun_types[train->Type].MinPitch[gun]) {
                        train->GunPitch[gun] = -train_gun_types[train->Type].MinPitch[gun];
                        motor_on = false;
                    }
                }
                if (motor_on) {
                    train_StartTurretSound(train);
                }
            } else {
                train_StopTurretSound(train);
            }
        } else {
            float angle;
            hal_vec3 gun_dir;
            hal_vec3 new_dir;
            hal_matrix gun_mtx; /* the gun's turn, then the turn that takes its yaw out */
            hal_quat rot;
            hal_vec3 axis; /* then the new direction, for each of the two angles */

            hal_mtx_SetRotateX(&gun_mtx, train->GunPitch[gun]);
            hal_mtx_RotateY(&gun_mtx, train->GunYaw[gun]);
            hal_mtx_TransformPoint(&gun_mtx, &train_forward, &gun_dir);
            angle = hal_Acos(hal_vec_Dot(&train_forward, &gun_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                if (angle > 10.0f) {
                    train_StartTurretSound(train);
                }
                if (dt * 30.0f * user->TrackingSpeed < angle) {
                    angle = dt * 30.0f * user->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &gun_dir, &train_forward);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &gun_dir, &new_dir);

                axis.x = new_dir.x;
                axis.y = 0.0f;
                axis.z = new_dir.z;
                angle = train_GetYaw(&train_forward, &axis);
                hal_mtx_SetRotateY(&gun_mtx, -angle);
                hal_mtx_TransformPoint(&gun_mtx, &new_dir, &axis);
                axis.x = 0.0f;
                train->GunYaw[gun] = angle;
                train->GunPitch[gun] = train_GetPitch(&train_forward, &axis);
            } else {
                train_StopTurretSound(train);
            }
        }
    }
}

/* Returns the angle in degrees between ref and dir, negative when the shorter turn from ref to dir, both
   taken without their y, has an axis with a negative y. note: the angle itself is that of the whole vectors.
   Neither may be of length 0. */
float __cdecl train_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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
float __cdecl train_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Starts the sound of the motor that turns the car's guns, unless it is on. */
void __cdecl train_StartTurretSound(TRAIN_OBJECT_VARS *train)
{
    TRAIN_AI_VARS *user;

    user = train->ai->type_vars;
    if (!user->snd_a_on) {
        user->snd_a_on = true;
        sndAddEmitterEx(&user->loop_snd_a, &train->common.pos.x, &train->common.vel.x, 8.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_GTURRET_MOTOR, 1,
                        TRAIN_TURRET_VOLUME, 40);
    }
}

/* Turns the engine's two guns toward the target as train_AimTurrets does a defense car's, but up and down
   only: while a gun sees the target its GunYaw is 0 and GunPitch alone has limits. Without the target in view
   they turn back to their rest, straight ahead. */
void __cdecl train_AimEngineGuns(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;
    int gun;
    hal_matrix inv_mtx;
    hal_matrix mtx;

    user = train->ai->type_vars;
    for (gun = 0; gun < (train->Type != TRAIN_ENGINE ? TRAIN_NUM_GUNS : 2); gun++) {
        obj_common_MakeMatrix(&mtx, &train->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        if (ai_HasTarget(train->ai) == true && ai_IsTargetInView(train->ai) == true) {
            obj_common target_buf;
            obj_common *target;
            hal_vec3 aim_dir;    /* first the target's place seen from the gun */
            hal_vec3 target_dir; /* then the gun's new direction */
            float angle;

            /* the direction from the gun to the target, in the car's own space, without its part to the side */
            target = ai_GetTargetCommon(train->ai, &target_buf);
            hal_mtx_TransformPoint(&inv_mtx, &target->pos, &aim_dir);
            aim_dir.x = 0.0f;
            aim_dir.y += train_gun_types[train->Type].GunOffsets[gun][1] * train->scale;
            aim_dir.z += train_gun_types[train->Type].GunOffsets[gun][2] * train->scale;
            hal_vec_NormalizeCopy(&target_dir, &aim_dir);

            /* the direction the gun has now */
            hal_mtx_SetRotateX(&mtx, train->GunPitch[gun]);
            hal_mtx_RotateY(&mtx, train->GunYaw[gun]);
            hal_mtx_TransformPoint(&mtx, &train_forward, &aim_dir);

            angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                bool motor_on;
                hal_quat rot;
                hal_vec3 axis;

                motor_on = false;
                if (angle > 10.0f) {
                    motor_on = true;
                }
                if (dt * 30.0f * user->TrackingSpeed < angle) {
                    angle = dt * 30.0f * user->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &aim_dir, &target_dir);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &aim_dir, &target_dir);

                train->GunYaw[gun] = 0.0f;
                train->GunPitch[gun] = train_GetPitch(&train_forward, &target_dir);
                if (train->GunPitch[gun] > train_gun_types[train->Type].MaxPitch[gun]) {
                    train->GunPitch[gun] = train_gun_types[train->Type].MaxPitch[gun];
                    motor_on = false;
                } else if (train->GunPitch[gun] < train_gun_types[train->Type].MinPitch[gun]) {
                    train->GunPitch[gun] = train_gun_types[train->Type].MinPitch[gun];
                    motor_on = false;
                }
                if (motor_on) {
                    train_StartTurretSound(train);
                }
            } else {
                train_StopTurretSound(train);
            }
        } else {
            float angle;
            hal_vec3 gun_dir;
            hal_vec3 new_dir;
            hal_matrix gun_mtx; /* the gun's turn, then the turn that takes its yaw out */
            hal_quat rot;
            hal_vec3 axis; /* then the new direction, for each of the two angles */

            hal_mtx_SetRotateX(&gun_mtx, train->GunPitch[gun]);
            hal_mtx_RotateY(&gun_mtx, train->GunYaw[gun]);
            hal_mtx_TransformPoint(&gun_mtx, &train_forward, &gun_dir);
            angle = hal_Acos(hal_vec_Dot(&train_forward, &gun_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                if (angle > 10.0f) {
                    train_StartTurretSound(train);
                }
                if (dt * 30.0f * user->TrackingSpeed < angle) {
                    angle = dt * 30.0f * user->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &gun_dir, &train_forward);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &gun_dir, &new_dir);

                axis.x = new_dir.x;
                axis.y = 0.0f;
                axis.z = new_dir.z;
                angle = train_GetYaw(&train_forward, &axis);
                hal_mtx_SetRotateY(&gun_mtx, -angle);
                hal_mtx_TransformPoint(&gun_mtx, &new_dir, &axis);
                axis.x = 0.0f;
                train->GunYaw[gun] = angle;
                train->GunPitch[gun] = train_GetPitch(&train_forward, &axis);
            } else {
                train_StopTurretSound(train);
            }
        }
    }
}

/* Advances the recoil clock of each gun whose clock is below 1.0 by dt, and sets how far its barrel is
   pushed back (RecoilAmount, 0 to 1): up to 1 while the clock runs to 0.2, back to 0 when it reaches 1.0.
   The caller passes four times the time step, so that a recoil takes a quarter of a second. */
void __cdecl train_UpdateRecoil(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;
    int gun;

    user = train->ai->type_vars;
    for (gun = 0; gun < TRAIN_NUM_GUNS; gun++) {
        if (user->RecoilTime[gun] < 1.0f) {
            user->RecoilTime[gun] += dt;
            if (user->RecoilTime[gun] > 1.0f) {
                user->RecoilTime[gun] = 1.0f;
                user->RecoilAmount[gun] = 0.0f;
            } else if (user->RecoilTime[gun] < 0.2f) {
                user->RecoilAmount[gun] = user->RecoilTime[gun] * 5.0f;
            } else {
                user->RecoilAmount[gun] = 1.0f - (user->RecoilTime[gun] - 0.2f) * 1.25f;
            }
        }
    }
}

/* Collects the object ids of the cars behind an engine: follows the coach links from the engine's level
   record from car to car, up to TRAIN_MAX_LINKS of them, and fills LinkID, LinkActive and NumLinks. The
   work is done once, in the call that counts LinkDelay down to 0; the calls before and after it leave the
   lists alone. A Type other than TRAIN_ENGINE is taken for TRAIN_REBEL_ENGINE. */
void __cdecl train_FindLinkIDs(TRAIN_OBJECT_VARS *train)
{
    l3d_lnk *lnk;
    l3d_object *geom;
    int numLinks;
    int i;

    if (train->LinksFound != 0) {
        return;
    }
    train->LinkDelay--;
    if (train->LinkDelay > 0) {
        return;
    }
    train->LinksFound = 1;

    /* in every record the link lies lnk_CoachLinks bytes behind the count */
    if (train->Type == TRAIN_ENGINE) {
        if (train->l3dParam->num_lnk_CoachLinks > 1) {
            _assert("train->l3dParam->num_lnk_CoachLinks <= 1",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1283);
        }
        if (train->l3dParam->num_lnk_CoachLinks == 0) {
            train->NumLinks = 0;
            return;
        }
        lnk = (l3d_lnk *)((char *)&train->l3dParam->num_lnk_CoachLinks + train->l3dParam->lnk_CoachLinks);
    } else {
        l3d_r_tr_engine *p;

        p = (l3d_r_tr_engine *)train->l3dParam;
        if (p->num_lnk_CoachLinks > 1) {
            _assert("p->num_lnk_CoachLinks <= 1", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1294);
        }
        if (p->num_lnk_CoachLinks == 0) {
            train->NumLinks = 0;
            return;
        }
        lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
    }

    numLinks = 1;
    for (i = 0; i < TRAIN_MAX_LINKS && numLinks != 0; i++) {
        if (lnk->Cat != L3D_CAT_TYPE_GEOMETRY) {
            _assert("lnk->Cat == L3D_CAT_TYPE_GEOMETRY", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c",
                    1304);
        }
        geom = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[lnk->Index];
        train->LinkID[i] = geom->ID;
        if (train->LinkID[i] == NODE_NIL) {
            _assert("train->LinkID[i] != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1307);
        }
        train->LinkActive[i] = 1;

        /* on to the car that this one pulls */
        switch (geom->BaseType) {
        case L3D_TYPE_TRAIN_ENGINE: {
            l3d_tr_engine *p;

            p = (l3d_tr_engine *)geom;
            numLinks = p->num_lnk_CoachLinks;
            lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
            break;
        }
        case L3D_TYPE_TRAIN_DEFENSE: {
            l3d_tr_defense *p;

            p = (l3d_tr_defense *)geom;
            numLinks = p->num_lnk_CoachLinks;
            lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
            break;
        }
        case L3D_TYPE_TRAIN_CONTAINER: {
            l3d_tr_container *p;

            p = (l3d_tr_container *)geom;
            numLinks = p->num_lnk_CoachLinks;
            lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
            break;
        }
        case L3D_TYPE_TRAIN_REBEL_ENGINE: {
            l3d_r_tr_engine *p;

            p = (l3d_r_tr_engine *)geom;
            numLinks = p->num_lnk_CoachLinks;
            lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
            break;
        }
        case L3D_TYPE_TRAIN_REBEL_CARGO: {
            l3d_r_tr_cargo *p;

            p = (l3d_r_tr_cargo *)geom;
            numLinks = p->num_lnk_CoachLinks;
            lnk = (l3d_lnk *)((char *)&p->num_lnk_CoachLinks + p->lnk_CoachLinks);
            break;
        }
        default:
            _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1347);
            break;
        }
    }
    train->NumLinks = (short)i;
}

/* For an engine whose links are found: goes through its cars from the last one forward, sends each that is
   out of health AI_EVENT_DERAIL, once, and stops at the first car that still has health. Cars that were
   sent it before are passed over. Does nothing for the other types. */
void __cdecl train_DerailDeadCoaches(TRAIN_OBJECT_VARS *train)
{
    int link;
    AI_VARS *ai;
    AI_EVENT_MSG event;

    if ((train->Type == TRAIN_ENGINE || train->Type == TRAIN_REBEL_ENGINE) && train->LinksFound == 1) {
        for (link = train->NumLinks - 1; link >= 0; link--) {
            if (train->LinkActive[link] == 1) {
                ai = message_GetObject(train->LinkID[link])->ai;
                if (ai_GetHealth(ai) > 0) {
                    break;
                }
                event.Type = AI_EVENT_DERAIL;
                train->LinkActive[link] = 0;
                message_Send(train->LinkID[link], MSG_AI_EVENT, &event);
            }
        }
    }
}

/* Poses the model and puts it at the car's place. While the car has health, each gun's top is turned by
   GunYaw, its barrel tilted by GunPitch, and the recoil pulls back the muzzle part (Rohr), or the barrel
   where the gun has no such part; without health these parts keep the pose they have. dt is not read. */
void __cdecl train_UpdateTurretNodes(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;
    int gun;
    hal_matrix *mtx;
    hob_tnode *tmpl;

    user = train->ai->type_vars;
    if (ai_GetHealth(train->ai) > 0) {
        for (gun = 0; gun < TRAIN_NUM_GUNS; gun++) {
            if (train->tnode_Top[gun] != NULL) {
                mtx = &train->tnode_Top[gun]->matrix;
                tmpl = train->tmpl_Top[gun];
                TNODE_BEGIN_MATRIX(mtx, tmpl);
                hal_mtx_RotateY(mtx, train->GunYaw[gun]);
                TNODE_END_MATRIX(mtx, tmpl);
            }
            if (train->tnode_Barrel[gun] != NULL) {
                mtx = &train->tnode_Barrel[gun]->matrix;
                tmpl = train->tmpl_Barrel[gun];
                TNODE_BEGIN_MATRIX(mtx, tmpl);
                if (train->tnode_Rohr[gun] == NULL) {
                    hal_mtx_Translate(mtx, 0.0f, 0.0f,
                                      -user->RecoilAmount[gun] * train_gun_types[train->Type].Recoil[gun]);
                }
                hal_mtx_RotateX(mtx, train->GunPitch[gun]);
                TNODE_END_MATRIX(mtx, tmpl);
            }
            if (train->tnode_Rohr[gun] != NULL) {
                mtx = &train->tnode_Rohr[gun]->matrix;
                tmpl = train->tmpl_Rohr[gun];
                TNODE_BEGIN_MATRIX(mtx, tmpl);
                hal_mtx_Translate(mtx, 0.0f, 0.0f,
                                  -user->RecoilAmount[gun] * train_gun_types[train->Type].Recoil[gun]);
                TNODE_END_MATRIX(mtx, tmpl);
            }
        }
    }
    obj_common_MakeMatrix(&train->inst->parts[0].matrix, &train->common, train->scale);
}

/* Moves a derailed car through one time step of its fall: unless its nose points down to within a degree
   (or exactly up), turns it toward straight down and spins it about the world axis FallSpinAxis; then speeds
   it up downward and moves it. Returns true when the car has reached the ground, on which it is then put,
   else false. */
bool __cdecl train_UpdateFall(TRAIN_OBJECT_VARS *train, float dt)
{
    hal_vec3 world_down;
    hal_vec3 vec;
    hal_quat tilt_quat;
    hal_quat spin_quat;
    hal_quat quat;
    float angle;
    float ground_y;
    float frames; /* how many thirtieths of a second dt is */

    /* the original turns the car and adds FallSpeed by a whole step in each call, however short dt is */
    frames = frame_time_Frames(dt);
    world_down.x = 0.0f;
    world_down.y = 1.0f;
    world_down.z = 0.0f;
    angle = hal_Acos(hal_vec_Dot(&world_down, &train->common.dir)) * DEG_PER_RAD;
    if (fabs(angle) > 1.0) {
        hal_vec_Cross(&vec, &train->common.dir, &world_down);
        if (hal_vec_Length(&vec) > 0.00001f) {
            /* note: vec is not made a unit vector, which hal_quat_SetAxisAngle takes it for; its length is
               the sine of angle, so, but for an angle of 90, tilt_quat is no unit quaternion and the car
               turns by less than is asked for here, 5 degrees at most: by half a degree where angle is 6 */
            /* note: an arccosine is never negative, so the first branch is not taken */
            if (angle < 0.0f) {
                hal_quat_SetAxisAngle(&tilt_quat, &vec, (angle < -5.0f ? -5.0f : angle) * frames);
            } else if (angle > 0.0f) {
                hal_quat_SetAxisAngle(&tilt_quat, &vec, (angle > 5.0f ? 5.0f : angle) * frames);
            }
            /* FallSpin is the turn of 1/30 second, in degrees, and grows by 10 a second */
            hal_quat_SetCardinalAxisAngle(&spin_quat, train->FallSpinAxis, train->FallSpin * frames);
            train->FallSpin = 10.0f * dt + train->FallSpin;
            hal_quat_Multiply(&spin_quat, &tilt_quat, &quat);
            hal_quat_RotateVector(&quat, &train->common.dir, &vec);
            train->common.dir = vec;
            hal_quat_RotateVector(&quat, &train->common.down, &vec);
            train->common.down = vec;
            obj_common_Orthonormalize(&train->common);
        }
    }

    /* FallSpeed, which grows by 0.6 a second, is added in each 1/30 second */
    train->FallSpeed = 0.6f * dt + train->FallSpeed;
    train->common.vel.y += train->FallSpeed * frames;
    train->common.pos.x = train->common.vel.x * dt + train->common.pos.x;
    train->common.pos.y = train->common.vel.y * dt + train->common.pos.y;
    train->common.pos.z = train->common.vel.z * dt + train->common.pos.z;

    ground_y = hmap_GetHeight(train->common.pos.x, train->common.pos.z, &hmap_reserved, NULL);
    if (ground_y <= train->common.pos.y) {
        train->common.pos.y = ground_y;
        return true;
    }
    return false;
}

/* Replaces the car's model by the wreck of an Imperial or of a Rebel train, as Type says (not the side, which
   can change), in the message object too, and puts it at the car's place.
   note: the part pointers tnode_Top, tnode_Barrel and tnode_Rohr still point into the model freed here. */
void __cdecl train_CreateDestroyedInstance(TRAIN_OBJECT_VARS *train)
{
    object_FreeInstance(train->inst);
    if (train->Type == TRAIN_REBEL_ENGINE || train->Type == TRAIN_REBEL_CARGO) {
        train->inst = object_CreateInstance("r_tr_dst");
    } else {
        train->inst = object_CreateInstance("tr_destro");
    }
    if (train->inst == NULL) {
        _assert("train->inst", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Train.c", 1541);
    }
    message_GetObject(train->ai->Common_MyID)->inst = train->inst;
    obj_common_MakeMatrix(&train->inst->parts[0].matrix, &train->common, train->scale);
}

/* Starts three emitters of rising smoke that follow the car, at its middle and 0.6 before and behind it,
   each 0.1 above its origin (y points down). Each starts with four sprites a second and makes fewer and
   fewer, until after four seconds it makes none. */
void __cdecl train_StartSmoke(TRAIN_OBJECT_VARS *train)
{
    particle_desc desc;
    hal_vec3 offset;
    ushort emitter;

    particle_InitDesc(&desc, &train->common, 0);
    desc.frames = &particle_mats[12];
    desc.num_frames = 2;
    desc.colors = particle_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    /* in 1/256: the sprites grow from 0.5 to 4 */
    desc.start_size = 128;
    desc.end_size = 1024;
    desc.field_0x58 = 1.0f;
    desc.flags |= PARTICLE_FOLLOW_DIR;
    desc.velocity.x = desc.velocity.z = 0.0f;
    desc.velocity.y = -3.0f;
    desc.spread_dir = 0;
    desc.spread_side = 0;
    desc.radius = 0.1f;
    desc.drag = 0.8f;
    desc.mesh_flags |= EFFECT_MESH_FORMAT;
    desc.rate = 4.0f;
    desc.rate_decay = desc.rate / 4.0f;

    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = 0.0f;
    offset.y = -0.1f;
    particle_FollowObject(emitter, train->ai->Common_MyID, &offset, 0.3f);

    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = -0.6f;
    offset.y = -0.1f;
    particle_FollowObject(emitter, train->ai->Common_MyID, &offset, 0.3f);

    emitter = particle_CreateEmitter(&desc);
    offset.x = 0.0f;
    offset.z = 0.6f;
    offset.y = -0.1f;
    particle_FollowObject(emitter, train->ai->Common_MyID, &offset, 0.3f);
}

/* Does nothing. The message handler calls it for each hit that is to take health from the car, before it
   applies the damage. */
void __cdecl train_HandleDamage(TRAIN_OBJECT_VARS *train)
{
}

/* Moves the car up or down for its bob: advances BobPhase by BobSpeed * dt, less 2 when that takes it above
   1, and adds a quarter of the level record's BobHeight times the sine of BobPhase * pi to y. For a car that
   follows a spline ai_movement_Update has set y anew before each call; for one without, the shifts add up. */
void __cdecl train_UpdateBob(TRAIN_OBJECT_VARS *train, float dt)
{
    TRAIN_AI_VARS *user;

    user = train->ai->type_vars;
    user->BobPhase = dt * user->BobSpeed + user->BobPhase;
    if (user->BobPhase > 1.0f) {
        user->BobPhase -= 2.0f;
    }
    /* the original does not multiply by the last factor */
    train->common.pos.y = (float)(train->common.pos.y + sin(user->BobPhase * PI) * train->l3dParam->BobHeight * 0.25
                                                            * ai_movement_GetBobScale(train->ai, dt));
}

/* Queues a remark on a hit that player 0's craft made with a shot: clip SPEECH_LU25I16 for an Imperial car,
   unless an ion weapon hit it, and clip SPEECH_KM00R03 or SPEECH_KM00R29, at random, for a Rebel one. Nothing
   is queued within TRAIN_SPEECH_PAUSE seconds of the last remark asked for on that side's trains, or of the
   time 0 that train_InitAI sets for it. */
void __cdecl train_PlayHitSpeech(TRAIN_OBJECT_VARS *train, DAMAGE_MSG *hit)
{
    int speech;
    float *last_time;

    if (hit->ShotID == NODE_NIL) {
        return;
    }
    speech = -1;
    last_time = NULL;
    switch (train->Type) {
    case TRAIN_ENGINE:
    case TRAIN_DEFENSE:
    case TRAIN_CONTAINER:
        if (hit->Weapon != WEAPON_ION && add_craft_GetPlayerID(0) == hit->ShooterID) {
            speech = SPEECH_LU25I16;
            last_time = &train_last_speech;
        }
        break;
    case TRAIN_REBEL_ENGINE:
    case TRAIN_REBEL_CARGO:
        if (add_craft_GetPlayerID(0) == hit->ShooterID) {
            speech = (rand() & 1) != 0 ? SPEECH_KM00R03 : SPEECH_KM00R29;
            last_time = &train_rebel_last_speech;
        }
        break;
    default:
        return;
    }
    if (speech != -1 && game_time - *last_time >= TRAIN_SPEECH_PAUSE) {
        *last_time = game_time;
        /* 0x2: one of the two bits of SPEECH_LOWER_SOUNDS, either of which has music and effects lowered */
        SpeechQueueLine(speech, CRAFT_SPEECH_VOLUME, 0.0f, 0x2);
    }
}
