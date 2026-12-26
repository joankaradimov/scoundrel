#include "rs3d_decls.h"

/* shuttle.c: the shuttles: the imperial shuttle, two more with lasers (SHUTTLE_HLS and SHUTTLE_MSHUTTLE, the
   second with missiles too) and the raptor, which has no guns. They are placed by the level's records or
   made by an object generator and fly along a spline; all but the raptor have wings that events open and
   close, and the guns fire only with the wings open far enough. A shuttle whose health is used up explodes
   at once or, when an ion shot took the last of it, falls until it hits the ground or another object. */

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
#define MSG_NEW_CLONE 8 /* in the place of MSG_NEW for a generated object; data: OBJGEN_NEW_MSG */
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
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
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

/* AI_EVENT_USER.Event, as a shuttle takes it */
#ifndef SHUTTLE_EVENT_WINGS
/* Param1: its whole part 0 closes the wings, else they open; Param2: the seconds from end to end */
#define SHUTTLE_EVENT_WINGS 1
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
#define GROUP_RADAR_FRIENDLY_UNITS 22 /* in radar_blip_groups, as are the next three */
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
#endif
#ifndef GROUP_RADAR_FRIENDLY_FLYERS
#define GROUP_RADAR_FRIENDLY_FLYERS 24
#endif
#ifndef GROUP_RADAR_ENEMY_FLYERS
#define GROUP_RADAR_ENEMY_FLYERS 25
#endif

/* AI_VARS.MoveFlags */
#ifndef MOVE_FLAG_SEND_WAIT_OVER
#define MOVE_FLAG_SEND_WAIT_OVER 0x2
#endif
#ifndef MOVE_FLAG_LEVEL
#define MOVE_FLAG_LEVEL 0x8 /* takes the path's pitch out of the orientation */
#endif
#ifndef MOVE_FLAG_NO_GROUND_PROBES
#define MOVE_FLAG_NO_GROUND_PROBES 0x40
#endif
#ifndef MOVE_FLAG_NO_OBJECT_PROBES
#define MOVE_FLAG_NO_OBJECT_PROBES 0x80
#endif

/* object_inst.flags */
#ifndef OBJECT_INST_DOUBLE_SPHERE
#define OBJECT_INST_DOUBLE_SPHERE 0x40 /* bound_GetWorldSphere makes the bounding sphere twice as wide */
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

/* sfx_glow.kind */
#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif

/* the category of a level record */
#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3
#endif

/* l3d_shuttle.BaseType */
#ifndef L3D_TYPE_SHUTTLE_IMPERIAL
#define L3D_TYPE_SHUTTLE_IMPERIAL 0x24
#endif
#ifndef L3D_TYPE_SHUTTLE_HLS
#define L3D_TYPE_SHUTTLE_HLS 0x2c
#endif
#ifndef L3D_TYPE_SHUTTLE_MSHUTTLE
#define L3D_TYPE_SHUTTLE_MSHUTTLE 0x48 /* the record is an l3d_mshuttle */
#endif
#ifndef L3D_TYPE_SHUTTLE_RAPTOR
#define L3D_TYPE_SHUTTLE_RAPTOR 0x4d
#endif

/* SHUTTLE_OBJECT_VARS.Type */
#ifndef SHUTTLE_IMPERIAL
#define SHUTTLE_IMPERIAL 0 /* imp_shuttle */
#endif
#ifndef SHUTTLE_HLS
#define SHUTTLE_HLS 1 /* v_hls_hi */
#endif
#ifndef SHUTTLE_MSHUTTLE
#define SHUTTLE_MSHUTTLE 2 /* mshuttle; has missiles too */
#endif
#ifndef SHUTTLE_RAPTOR
#define SHUTTLE_RAPTOR 3 /* raptor; no wings that move, no guns */
#endif

/* SHUTTLE_OBJECT_VARS.State */
#ifndef SHUTTLE_STATE_STILL
#define SHUTTLE_STATE_STILL 0 /* stays where it is */
#endif
#ifndef SHUTTLE_STATE_FLYING
#define SHUTTLE_STATE_FLYING 1 /* moved by its AI */
#endif
#ifndef SHUTTLE_STATE_FALLING
#define SHUTTLE_STATE_FALLING 2 /* shot down with an ion weapon */
#endif
#ifndef SHUTTLE_STATE_CRASHED
#define SHUTTLE_STATE_CRASHED 3 /* explodes in the next update */
#endif
#ifndef SHUTTLE_STATE_DESTROYED
#define SHUTTLE_STATE_DESTROYED 4 /* has exploded; removed in the next update */
#endif

/* how a shuttle goes down */
#ifndef SHUTTLE_END_EXPLODE
#define SHUTTLE_END_EXPLODE 0
#endif
#ifndef SHUTTLE_END_BURN
#define SHUTTLE_END_BURN 1 /* falls with smoke, explosions or fire */
#endif
#ifndef SHUTTLE_END_FALL
#define SHUTTLE_END_FALL 2
#endif

/* weapon types */
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif

/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif

/* kinds of shock waves */
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif

/* sound effects */
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle, a building or the combat vehicle */
#endif
#ifndef FX_GTURRET_MISSILE
#define FX_GTURRET_MISSILE 0x30 /* the gun turret's sound of a missile, a shuttle's too */
#endif
#ifndef FX_SHUTTLE_ENGINE
#define FX_SHUTTLE_ENGINE 0x39
#endif
#ifndef FX_TRANSPORT_LASER
#define FX_TRANSPORT_LASER 0x48 /* of the convoy's vehicles and the shuttles */
#endif
#ifndef FX_HULL_HIT
#define FX_HULL_HIT 0x4f /* a shot on a shuttle's or a yacht's hull */
#endif
#ifndef FX_SHUTTLE_WINGS
#define FX_SHUTTLE_WINGS 0x50
#endif
#ifndef FX_RAPTOR_ENGINE
#define FX_RAPTOR_ENGINE 0x53
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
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

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef PI
#define PI 3.1415927f
#endif

/* the speeds of the shots */
#ifndef SHUTTLE_LASER_SPEED
#define SHUTTLE_LASER_SPEED 10.0f
#endif
#ifndef SHUTTLE_MISSILE_SPEED
#define SHUTTLE_MISSILE_SPEED 5.0f
#endif

/* seconds between the two shots of a pair */
#ifndef SHUTTLE_SHOT_DELAY
#define SHUTTLE_SHOT_DELAY 0.16666667f
#endif

/* WingAngle of open wings, in degrees */
#ifndef SHUTTLE_OPEN_WING_ANGLE
#define SHUTTLE_OPEN_WING_ANGLE 110.0f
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

/* The message handler of a shuttle, of the type its level record's BaseType says. A new one takes its place
   and its spline from the level record, or, made by an object generator, from the generator's message. A
   spline name that starts with '+' names an area to chase the player in, one with '-' is none. A hit that takes the
   last of its health makes it explode or, from an ion weapon, fall. Returns 1. */
int __cdecl shuttle_Handler(message_obj *obj, ushort msg, void *data)
{
    SHUTTLE_OBJECT_VARS *shuttle;

    shuttle = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_shuttle *l3dParam;
        OBJGEN_NEW_MSG *gen_msg;
        int shuttle_type;
        char *spline_name;
        float inv_scale;

        l3dParam = data;
        gen_msg = data; /* in MSG_NEW_CLONE */
        shuttle_type = SHUTTLE_IMPERIAL;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(SHUTTLE_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(SHUTTLE_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 724);
        }
        if (!(obj->flags & OBJ_CLONE)) {
            shuttle->l3dParam = l3dParam;
            shuttle->common.pos.x = l3dParam->position.x;
            shuttle->common.pos.y = l3dParam->position.y;
            shuttle->common.pos.z = l3dParam->position.z;
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            l3dParam = gen_msg->l3dCloneParam;
            shuttle->l3dParam = l3dParam;
            switch (gen_msg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                shuttle->common.pos = *gen_msg->AppearPos;
                spline_name = gen_msg->AppearName;
                break;
            default:
                /* note: a generator whose place is a box or a sphere gets a shuttle at the world's origin */
                shuttle->common.pos.x = 0.0f;
                shuttle->common.pos.y = 0.0f;
                shuttle->common.pos.z = 0.0f;
                spline_name = "-";
                break;
            }
        }
        switch (l3dParam->BaseType) {
        case L3D_TYPE_SHUTTLE_IMPERIAL:
            shuttle_type = SHUTTLE_IMPERIAL;
            shuttle->inst = object_CreateInstance("imp_shuttle");
            break;
        case L3D_TYPE_SHUTTLE_HLS:
            shuttle_type = SHUTTLE_HLS;
            shuttle->inst = object_CreateInstance("v_hls_hi");
            break;
        case L3D_TYPE_SHUTTLE_MSHUTTLE:
            shuttle_type = SHUTTLE_MSHUTTLE;
            shuttle->inst = object_CreateInstance("mshuttle");
            break;
        case L3D_TYPE_SHUTTLE_RAPTOR:
            shuttle_type = SHUTTLE_RAPTOR;
            shuttle->inst = object_CreateInstance("raptor");
            break;
        }
        if (shuttle->inst == NULL) {
            _assert("shuttle->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 774);
        }
        shuttle->inst->flags |= OBJECT_INST_DOUBLE_SPHERE;
        shuttle->inst->lod_dists = shuttle_lod_dists;
        shuttle->Type = (uchar)shuttle_type;
        obj_common_SetAngles(&shuttle->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        shuttle->common.vel.x = shuttle->common.vel.y = shuttle->common.vel.z = 0.0001f;
        inv_scale = 1.0f / shuttle->inst->obj->scale;
        shuttle->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&shuttle->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&shuttle->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&shuttle->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&shuttle->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&shuttle->inst->parts[0].matrix, shuttle->common.pos.x, shuttle->common.pos.y,
                          shuttle->common.pos.z);
        if (shuttle->Type != SHUTTLE_RAPTOR) {
            shuttle->tnode_Wing1 = object_FindTNode(shuttle->inst, "wngrot_a", &shuttle->wing1_node);
            if (shuttle->tnode_Wing1 == NULL) {
                _assert("shuttle->tnode_Wing1 != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 797);
            }
            shuttle->tnode_Wing2 = object_FindTNode(shuttle->inst, "wngrot_b", &shuttle->wing2_node);
            if (shuttle->tnode_Wing2 == NULL) {
                _assert("shuttle->tnode_Wing2 != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 799);
            }
        }
        obj->common = &shuttle->common;
        obj->inst = shuttle->inst;
        shuttle->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        shuttle->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_FLYERS : GROUP_RADAR_FRIENDLY_FLYERS], obj);
        shuttle->side_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_FLYERS : GROUP_FRIENDLY_FLYERS], obj);
        if (l3dParam->Class5Target != 0) {
            shuttle->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            shuttle->class5_node = NODE_NIL;
        }
        shuttle->radius = shuttle->inst->obj->radius * shuttle->l3dParam->scaling.x;
        ai_sys_Create(&shuttle->ai, 0, obj, shuttle_InitAI, msg == MSG_NEW ? NULL : gen_msg);
        if (*spline_name == '+') {
            ushort chase_flags;

            /* note: State stays SHUTTLE_STATE_STILL, in which the AI does not move the shuttle */
            chase_flags = 0;
            ai_movement_StartChase(shuttle->ai, spline_name + 1, shuttle->l3dParam->SplineSpeed,
                                   shuttle->l3dParam->ChaseTurnRate, shuttle->l3dParam->ChaseAggression);
            if (shuttle->l3dParam->NoGroundProbes != 0) {
                chase_flags |= MOVE_FLAG_NO_GROUND_PROBES;
            }
            if (shuttle->l3dParam->NoObjectProbes != 0) {
                chase_flags |= MOVE_FLAG_NO_OBJECT_PROBES;
            }
            ai_movement_SetFlags(shuttle->ai, chase_flags, (ushort)~chase_flags);
        } else if (*spline_name != '-') {
            l3d_spline *Spline;
            uint spline_flags;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 843);
            }
            ai_movement_StartSpline(shuttle->ai, Spline, shuttle->l3dParam->SplineSpeed,
                                    shuttle->l3dParam->SplineStartTime, shuttle->l3dParam->SplineOffset,
                                    shuttle->l3dParam->SplineOffsetAngle, 0.5f);
            shuttle->State = SHUTTLE_STATE_FLYING;
            spline_flags = MOVE_FLAG_SEND_WAIT_OVER;
            if (shuttle->l3dParam->LevelFlight != 0) {
                spline_flags |= MOVE_FLAG_LEVEL;
            }
            ai_movement_SetFlags(shuttle->ai, (ushort)spline_flags, 0);
            if (l3dParam->StartNoseUp != 0) {
                ai_movement_SetNoseUp(shuttle->ai);
            }
        }
        shuttle->updates_out_of_range = 0;
        if (l3dParam->WingsOpen == 0) {
            shuttle->WingAngle = 0.0f;
            shuttle->WingPos = 0.0f;
        } else {
            /* note: the same angle for every type */
            if (shuttle_type == SHUTTLE_IMPERIAL) {
                shuttle->WingAngle = SHUTTLE_OPEN_WING_ANGLE;
            } else {
                shuttle->WingAngle = SHUTTLE_OPEN_WING_ANGLE;
            }
            shuttle->WingPos = 1.0f;
        }
        shuttle->WingSpeed = 0.0f;
        shuttle_StartEngineSound(shuttle);
        sfx_holger_InitGlows(&shuttle->glow, shuttle->inst);
        break;
    }

    case MSG_DELETE: {
        l3d_shuttle *l3dParam;

        if (shuttle->snd_on == true) {
            sndRemoveEmitter(&shuttle->loop_snd);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = shuttle->l3dParam;
        ai_ReleaseL3DParam(shuttle->ai, ai_GetHealth(shuttle->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&shuttle->ai);
        sfx_holger_FreeGlows(&shuttle->glow, shuttle->inst);
        object_FreeInstance(shuttle->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        trigger_UpdateSpheres(&shuttle->common, dt, shuttle->l3dParam->Spheres);
        switch (shuttle->State) {
        case SHUTTLE_STATE_STILL:
            shuttle_UpdateWings(shuttle, dt);
            break;

        case SHUTTLE_STATE_FLYING:
            ai_movement_Update(shuttle->ai, dt);
            shuttle_UpdateWings(shuttle, dt);
            switch (shuttle->Type) {
            case SHUTTLE_IMPERIAL:
            case SHUTTLE_HLS:
                ai_UpdateTarget(shuttle->ai, shuttle->l3dParam->TargetClass, TARGET_CLASS_NONE, dt);
                if (ai_IsTargetInFireCone(shuttle->ai) == true) {
                    ai_UpdateGun(shuttle->ai, dt, 0, 0);
                }
                break;
            case SHUTTLE_MSHUTTLE: {
                l3d_mshuttle *l3dParam;

                l3dParam = (l3d_mshuttle *)shuttle->l3dParam;
                ai_UpdateTarget(shuttle->ai, l3dParam->TargetClass, l3dParam->TargetClass2, dt);
                if (ai_IsTargetInFireCone(shuttle->ai) == true) {
                    ai_UpdateGun(shuttle->ai, dt, 0, 0);
                }
                if (ai_IsTargetInCone(shuttle->ai, l3dParam->MissileRange[game_difficulty],
                                      l3dParam->MissileAngle[game_difficulty]) == true) {
                    ai_UpdateGun(shuttle->ai, dt, 0, 1);
                }
                break;
            }
            }
            break;

        case SHUTTLE_STATE_FALLING:
            shuttle_UpdateFall(shuttle, dt);
            break;

        case SHUTTLE_STATE_CRASHED: {
            int count;
            int i;
            hal_vec3 debris_pos;
            hal_vec3 debris_vel;
            float life;
            float size;
            float rate;
            obj_common shock; /* vel: the scale of the wave */

            count = rand() % 5 + 5;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, shuttle->radius / 2.0f, 90, 0, 0);
                debris_pos.x += shuttle->common.pos.x;
                debris_pos.y += shuttle->common.pos.y;
                debris_pos.z += shuttle->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
                size = (float)(fabs(RANDOM_PLUS_MINUS(0.5f)) + 1.0f);
                rate = (float)(fabs(RANDOM_PLUS_MINUS(2.0f) * 5.0f) + 40.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
            }
            sfx_jens_CreateSmoke(&shuttle->common.pos, NODE_NIL, 2.0f, 1.5f, 1.2f, 0.8f);
            sfx_holger_CreatePointShock(&shuttle->common.pos, NULL, NULL, 2.5f, 1.0f);
            gsys_memcpy(&shock, &shuttle->common, sizeof(obj_common));
            if (shuttle->Type == SHUTTLE_IMPERIAL) {
                shock.vel.x = shuttle->radius * 1.0f;
                shock.vel.y = shuttle->radius * 1.0f;
                shock.vel.z = shuttle->radius * 1.0f;
            } else {
                shock.vel.x = shuttle->radius * 0.6f;
                shock.vel.y = shuttle->radius * 0.6f;
                shock.vel.z = shuttle->radius * 0.6f;
            }
            sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, shuttle->radius * 0.8f,
                                         shuttle->radius * 1.2f, 0.5f);
            explosions_CreateExplosion(&shuttle->common.pos, shuttle->radius * 4.0f);
            shuttle_PlayExplosionSound(shuttle);
            message_DeleteObject(obj->id);
            return 1;
        }

        case SHUTTLE_STATE_DESTROYED:
            message_DeleteObject(obj->id);
            return 1;
        }
        if (shuttle->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&shuttle->common)) {
            shuttle->updates_out_of_range = 0;
        } else {
            shuttle->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (shuttle->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(shuttle->ai);
        if (shuttle->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&shuttle->glow, shuttle->inst, *(float *)data);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (shuttle->Type != SHUTTLE_RAPTOR) {
            hal_matrix *mtx;
            hob_tnode *node;

            mtx = &shuttle->tnode_Wing1->matrix;
            node = shuttle->wing1_node;
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_RotateZ(mtx, shuttle->WingAngle);
            TNODE_END_MATRIX(mtx, node);

            mtx = &shuttle->tnode_Wing2->matrix;
            node = shuttle->wing2_node;
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_RotateZ(mtx, -shuttle->WingAngle);
            TNODE_END_MATRIX(mtx, node);
        }
        obj_common_MakeMatrix(&shuttle->inst->parts[0].matrix, &shuttle->common, shuttle->scale);
        if (object_DrawInstance(draw->view, shuttle->inst, &shuttle->common.pos, shuttle->radius) &&
            shuttle->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&shuttle->glow, shuttle->inst, draw);
        }
        if (shuttle->snd_on == true) {
            sndUpdateEmitter(&shuttle->loop_snd, &shuttle->common.pos.x, &shuttle->common.vel.x, 110);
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
            push.x = shuttle->common.pos.x - other->pos.x;
            push.y = shuttle->common.pos.y - other->pos.y;
            push.z = shuttle->common.pos.z - other->pos.z;
            dist = hal_vec_Length(&push);
            if (dist > 0.0f) {
                push.x = push.x / dist * 0.2f;
                push.y = push.y / dist * 0.2f;
                push.z = push.z / dist * 0.2f;
                ai_movement_Push(shuttle->ai, &push);
            }
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(shuttle->ai) > 0) {
            if (hit->Hit != NULL) {
                hal_vec3 hit_pos;

                sfx_jens_GetPosInFront(hit->Hit, 0, &hit_pos, 0.2f);
                if (hit->Weapon != WEAPON_ION) {
                    sfx_jens_CreateSparks(&hit_pos, 0.05f, 0.2f);
                    explosions_CreateExplosion(&hit_pos, 0.2f);
                } else {
                    explosions_CreateIonExplosion(&hit_pos, 0.4f);
                }
            }
            shuttle_PlayHitSound(shuttle);
            if (ai_GetSide(shuttle->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(shuttle->ai, hit->Damage) <= 0) {
                shuttle_ShootDown(shuttle, hit->ShotID, hit->ShooterID, hit->Weapon);
                message_LeaveGroup(shuttle->hit_node, obj);
                message_LeaveGroup(shuttle->radar_node, obj);
                message_LeaveGroup(shuttle->side_node, obj);
                if (shuttle->class5_node != NODE_NIL) {
                    message_LeaveGroup(shuttle->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    shuttle->l3dParam->DestroyEvent.SetFlag, shuttle->l3dParam->DestroyEvent.SetFlag_to,
                    shuttle->l3dParam->DestroyEvent.ModCount, shuttle->l3dParam->DestroyEvent.ModAmount,
                    shuttle->l3dParam->DestroyEvent_ModCount2, shuttle->l3dParam->DestroyEvent_ModAmount2);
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
            if (ev->Kind.User.Event == SHUTTLE_EVENT_WINGS) {
                if ((int)ev->Kind.User.Param1 == 0) {
                    if (!(ev->Kind.User.Param2 > 0.0f)) {
                        _assert("ev->Kind.User.Param2 > 0.0f",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 1195);
                    }
                    shuttle->WingSpeed = -1.0f / ev->Kind.User.Param2;
                    shuttle_PlayWingsCloseSound(shuttle);
                } else {
                    if (!(ev->Kind.User.Param2 > 0.0f)) {
                        _assert("ev->Kind.User.Param2 > 0.0f",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\Shuttle.c", 1202);
                    }
                    shuttle->WingSpeed = 1.0f / ev->Kind.User.Param2;
                    shuttle_PlayWingsOpenSound(shuttle);
                }
            }
            break;

        case AI_EVENT_START_WAIT:
            ai_movement_SetWait(shuttle->ai, ev->Kind.Wait.Time, ev->Kind.Wait.Flag, ev->Kind.Wait.FlagValue,
                                ev->Kind.Wait.Counter, ev->Kind.Wait.Count);
            break;

        case AI_EVENT_TAKE_DAMAGE:
            if (shuttle->Type != SHUTTLE_MSHUTTLE) {
                DAMAGE_MSG damage;

                damage.ShotID = ev->Kind.Damage.ShotID;
                damage.ShooterID = NODE_NIL;
                damage.Weapon = 7;
                damage.Damage = ev->Kind.Damage.Damage;
                damage.Hit = NULL;
                message_Send(obj->id, MSG_DAMAGE, &damage);
            }
            break;

        case AI_EVENT_COMMAND: {
            char *command;

            command = ev->Kind.Command;
            if (*command == '+') {
                ushort chase_flags;

                chase_flags = 0;
                ai_movement_StartChase(shuttle->ai, command + 1, ai_movement_GetSpeed(shuttle->ai),
                                       shuttle->l3dParam->ChaseTurnRate, shuttle->l3dParam->ChaseAggression);
                if (shuttle->l3dParam->NoGroundProbes != 0) {
                    chase_flags |= MOVE_FLAG_NO_GROUND_PROBES;
                }
                if (shuttle->l3dParam->NoObjectProbes != 0) {
                    chase_flags |= MOVE_FLAG_NO_OBJECT_PROBES;
                }
                ai_movement_SetFlags(shuttle->ai, chase_flags, (ushort)~chase_flags);
            }
            break;
        }

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(shuttle->ai) > 0) {
                /* note: the groups of the vehicles, while a new shuttle joins those of the flyers */
                message_LeaveGroup(shuttle->radar_node, obj);
                shuttle->radar_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(shuttle->side_node, obj);
                shuttle->side_node = message_JoinGroup(
                    group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (shuttle->class5_node != NODE_NIL) {
                    message_LeaveGroup(shuttle->class5_node, obj);
                    if (shuttle->l3dParam->Class5Target != 0) {
                        shuttle->class5_node = message_JoinGroup(
                            group_ids[ev->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(shuttle->ai, ev->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a shuttle, from the shuttle's level record and Type, which
   have to be set: state, health, side, targeting and guns. A raptor gets neither targeting nor guns. vars
   and data are not read. */
void __cdecl shuttle_InitAI(message_obj *obj, void *vars, void *data)
{
    SHUTTLE_OBJECT_VARS *shuttle;
    l3d_shuttle *l3dParam;

    shuttle = obj->data;
    shuttle->State = SHUTTLE_STATE_STILL;
    shuttle->ShotPoint = 0;
    l3dParam = shuttle->l3dParam;
    ai_SetupHealth(shuttle->ai, l3dParam->Health, l3dParam);
    ai_SetSide(shuttle->ai, shuttle->l3dParam->Side);
    switch (shuttle->Type) {
    case SHUTTLE_IMPERIAL:
        ai_SetupTargeting(shuttle->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                          l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty]);
        ai_SetupGun(shuttle->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    shuttle_FireImpShuttleLasers, 0, SHUTTLE_LASER_SPEED, 15.0f, 0.0f);
        break;
    case SHUTTLE_HLS:
        ai_SetupTargeting(shuttle->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                          l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty]);
        ai_SetupGun(shuttle->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    shuttle_FireLasers, 0, SHUTTLE_LASER_SPEED, 15.0f, 0.0f);
        break;
    case SHUTTLE_MSHUTTLE: {
        l3d_mshuttle *mshuttle;

        mshuttle = (l3d_mshuttle *)l3dParam;
        ai_SetupTargeting(shuttle->ai, mshuttle->ViewAngle[game_difficulty], mshuttle->ViewRange[game_difficulty],
                          mshuttle->ViewAngle[game_difficulty], mshuttle->ViewRange[game_difficulty]);
        ai_SetupGun(shuttle->ai, mshuttle->BurstTime, mshuttle->PauseTime, mshuttle->Shots, mshuttle->Jitter,
                    shuttle_FireLasers, 0, SHUTTLE_LASER_SPEED, 15.0f, 0.0f);
        ai_SetupGun(shuttle->ai, mshuttle->MissileBurstTime, mshuttle->MissilePauseTime, mshuttle->MissileShots,
                    mshuttle->MissileJitter, shuttle_FireMissile, 1, SHUTTLE_MISSILE_SPEED, 50.0f, 0.0f);
        break;
    }
    }
}

/* The fire function of a SHUTTLE_IMPERIAL: with the wings open to 90 degrees at least, fires a laser from a
   point of the model when the line of fire is clear, turned toward the target first by up to the level
   record's MaxTurn, for which the AI has to have a target unless MaxTurn is 0. The points come in two pairs.
   shot 0 takes the first of a pair and asks the gun for shot 1 a sixth of a second later, which does not
   come when a pause follows the burst that shot 0 ended; any other shot takes the second and leaves the
   other pair for the next one, fired or not. Returns 0. */
int __cdecl shuttle_FireImpShuttleLasers(message_obj *obj, int shot)
{
    SHUTTLE_OBJECT_VARS *shuttle;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    shuttle = obj->data;
    if (shuttle->WingAngle < 90.0f) {
        return 0;
    }
    if (shuttle->ShotPoint == 0) {
        if (shot == 0) {
            object_GetPoint(shuttle->inst, "a_c", 0, &muzzle, NULL, 0);
            ai_QueueGunShot(shuttle->ai, SHUTTLE_SHOT_DELAY, 0);
        } else {
            object_GetPoint(shuttle->inst, "a_c", 1, &muzzle, NULL, 0);
            shuttle->ShotPoint ^= 1;
        }
    } else {
        if (shot == 0) {
            object_GetPoint(shuttle->inst, "b_d", 0, &muzzle, NULL, 0);
            ai_QueueGunShot(shuttle->ai, SHUTTLE_SHOT_DELAY, 0);
        } else {
            object_GetPoint(shuttle->inst, "b_d", 1, &muzzle, NULL, 0);
            shuttle->ShotPoint ^= 1;
        }
    }
    max_turn = shuttle->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(shuttle->ai, &muzzle, SHUTTLE_LASER_SPEED, max_turn);
    }
    if (ai_IsLineOfFireClear(shuttle->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(shuttle->ai, 2, &muzzle, &shuttle_imp_shot_scale, 1, SHUTTLE_LASER_SPEED, block_dist);
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 18.0f, 0.3f, 0, FX_TRANSPORT_LASER, 110, 40);
    }
    return 0;
}

/* The fire function of a SHUTTLE_HLS, and of a SHUTTLE_MSHUTTLE for its lasers: does what
   shuttle_FireImpShuttleLasers does, from 70 degrees on and with the points a_b and c_d. Returns 0. */
int __cdecl shuttle_FireLasers(message_obj *obj, int shot)
{
    SHUTTLE_OBJECT_VARS *shuttle;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    shuttle = obj->data;
    if (shuttle->WingAngle < 70.0f) {
        return 0;
    }
    if (shuttle->ShotPoint == 0) {
        if (shot == 0) {
            object_GetPoint(shuttle->inst, "a_b", 0, &muzzle, NULL, 0);
            ai_QueueGunShot(shuttle->ai, SHUTTLE_SHOT_DELAY, 0);
        } else {
            object_GetPoint(shuttle->inst, "a_b", 1, &muzzle, NULL, 0);
            shuttle->ShotPoint ^= 1;
        }
    } else {
        if (shot == 0) {
            object_GetPoint(shuttle->inst, "c_d", 0, &muzzle, NULL, 0);
            ai_QueueGunShot(shuttle->ai, SHUTTLE_SHOT_DELAY, 0);
        } else {
            object_GetPoint(shuttle->inst, "c_d", 1, &muzzle, NULL, 0);
            shuttle->ShotPoint ^= 1;
        }
    }
    if (shuttle->Type == SHUTTLE_HLS) {
        max_turn = shuttle->l3dParam->MaxTurn[game_difficulty];
    } else {
        l3d_mshuttle *l3dParam;

        l3dParam = (l3d_mshuttle *)shuttle->l3dParam;
        max_turn = l3dParam->MaxTurn[game_difficulty];
    }
    if (max_turn != 0.0f) {
        ai_TurnToTarget(shuttle->ai, &muzzle, SHUTTLE_LASER_SPEED, max_turn);
    }
    if (ai_IsLineOfFireClear(shuttle->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(shuttle->ai, 2, &muzzle, &shuttle_shot_scale, 1, SHUTTLE_LASER_SPEED, block_dist);
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 18.0f, 0.3f, 0, FX_TRANSPORT_LASER, 110, 40);
    }
    return 0;
}

/* The fire function of a SHUTTLE_MSHUTTLE's second gun: with the wings open to 70 degrees at least, fires a
   missile from one of two points, turned toward the target by up to the level record's MaxTurn, when the
   line of fire is clear, and tells it the target. The AI has to have a target unless MaxTurn is 0. Each call
   with the wings open goes over to the other point, fired or not, by the ShotPoint that the lasers use too.
   shot is not read. Returns 0. */
int __cdecl shuttle_FireMissile(message_obj *obj, int shot)
{
    SHUTTLE_OBJECT_VARS *shuttle;
    l3d_mshuttle *l3dParam;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    shuttle = obj->data;
    if (shuttle->WingAngle < 70.0f) {
        return 0;
    }
    object_GetPoint(shuttle->inst, "scnd", shuttle->ShotPoint, &muzzle, NULL, 0);
    shuttle->ShotPoint ^= 1;
    l3dParam = (l3d_mshuttle *)shuttle->l3dParam;
    max_turn = l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(shuttle->ai, &muzzle, SHUTTLE_MISSILE_SPEED, max_turn);
    }
    if (ai_IsLineOfFireClear(shuttle->ai, &muzzle, 1, &block_dist) == true) {
        ushort missile;
        MISSILE_MSG mc;

        missile = ai_FireWeapon(shuttle->ai, WEAPON_ENEMY_MISSILE, &muzzle, &shuttle_missile_shot_scale, 0,
                                SHUTTLE_MISSILE_SPEED, block_dist);
        mc.Type = WEAPON_SET_TARGET;
        mc.SteerInterval = 0.0f;
        mc.MaxActiveTime = 0.0f;
        mc.MaxSpeed = 0.0f;
        mc.TurnRate = -1.0f;
        mc.AvoidGround = 1;
        mc.TargetID = ai_GetTargetID(shuttle->ai);
        message_Send(missile, MSG_WEAPON_SET, &mc);
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 18.0f, 0.3f, 0, FX_GTURRET_MISSILE, 120,
                      80);
    }
    return 0;
}

/* Plays the sound of the explosion of a shuttle that has crashed. */
void __cdecl shuttle_PlayExplosionSound(SHUTTLE_OBJECT_VARS *shuttle)
{
    if (shuttle->Type != SHUTTLE_RAPTOR) {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 24.0f, 0.3f, 0, FX_EXPLOSION, 125,
                      80);
    } else {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 24.0f, 0.8f, 0, FX_EXPLOSION,
                      MAX_VOLUME, 80);
    }
}

/* Plays the sound of a hit on the shuttle. */
void __cdecl shuttle_PlayHitSound(SHUTTLE_OBJECT_VARS *shuttle)
{
    if (shuttle->Type != SHUTTLE_RAPTOR) {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 18.0f, 0.1f, 0, FX_HULL_HIT, 120, 80);
    } else {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 20.0f, 0.3f, 0, FX_HULL_HIT, 120, 80);
    }
}

/* Starts the looping sound of the shuttle's engine; the raptor has one of its own. */
void __cdecl shuttle_StartEngineSound(SHUTTLE_OBJECT_VARS *shuttle)
{
    if (shuttle->Type != SHUTTLE_RAPTOR) {
        shuttle->snd_on = true;
        sndAddEmitterEx(&shuttle->loop_snd, &shuttle->common.pos.x, &shuttle->common.vel.x, 14.0f, 0.4f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_SHUTTLE_ENGINE, 1, 120, 40);
    } else {
        shuttle->snd_on = true;
        sndAddEmitterEx(&shuttle->loop_snd, &shuttle->common.pos.x, &shuttle->common.vel.x, 18.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_RAPTOR_ENGINE, 1, MAX_VOLUME, 40);
    }
}

/* Plays the sound of the shuttle's wings when they start to open; a raptor makes none. */
void __cdecl shuttle_PlayWingsOpenSound(SHUTTLE_OBJECT_VARS *shuttle)
{
    if (shuttle->Type != SHUTTLE_RAPTOR) {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 10.0f, 0.1f, 0, FX_SHUTTLE_WINGS, 120, 40);
    }
}

/* Plays the sound of the shuttle's wings when they start to close, the same as when they open; a raptor
   makes none. */
void __cdecl shuttle_PlayWingsCloseSound(SHUTTLE_OBJECT_VARS *shuttle)
{
    if (shuttle->Type != SHUTTLE_RAPTOR) {
        sndAddEmitter(NULL, &shuttle->common.pos.x, &shuttle->common.vel.x, 10.0f, 0.1f, 0, FX_SHUTTLE_WINGS, 120, 40);
    }
}

/* Moves the wings by a time step of dt seconds: WingPos, 0 for closed and 1 for open, changes by WingSpeed
   per second, which becomes 0 when it gets past an end. WingAngle follows it along half a cosine wave, slow
   at both ends. Does nothing while WingSpeed is 0. */
void __cdecl shuttle_UpdateWings(SHUTTLE_OBJECT_VARS *shuttle, float dt)
{
    if (shuttle->WingSpeed > 0.0f) {
        shuttle->WingPos += shuttle->WingSpeed * dt;
        if (shuttle->WingPos > 1.0f) {
            shuttle->WingPos = 1.0f;
            shuttle->WingSpeed = 0.0f;
        }
        shuttle->WingAngle = (float)((1.0 - (cos(shuttle->WingPos * PI) + 1.0) / 2.0) * SHUTTLE_OPEN_WING_ANGLE);
    } else if (shuttle->WingSpeed < 0.0f) {
        shuttle->WingPos += shuttle->WingSpeed * dt;
        if (shuttle->WingPos < 0.0f) {
            shuttle->WingPos = 0.0f;
            shuttle->WingSpeed = 0.0f;
        }
        shuttle->WingAngle = (float)((1.0 - (cos(shuttle->WingPos * PI) + 1.0) / 2.0) * SHUTTLE_OPEN_WING_ANGLE);
    }
}

/* Takes a shuttle without health down. weapon_kind, the type of the weapon that hit it, decides how:
   WEAPON_ION sets it falling, for shuttle_UpdateFall; any other makes it explode at once and leaves it to be
   removed in the next update. The axis and the speed it spins at are picked either way. shot_id and
   shooter_id are not read. */
void __cdecl shuttle_ShootDown(SHUTTLE_OBJECT_VARS *shuttle, ushort shot_id, ushort shooter_id, int weapon_kind)
{
    int end;

    end = SHUTTLE_END_EXPLODE;
    if (weapon_kind == WEAPON_ION) {
        end = SHUTTLE_END_FALL;
    }
    switch (end) {
    case SHUTTLE_END_EXPLODE: {
        obj_common shock; /* vel: the scale of the wave */
        int count;
        int i;
        hal_vec3 debris_pos;
        hal_vec3 debris_vel;
        float life;
        float size;
        float rate;

        explosions_CreateExplosion(&shuttle->common.pos, shuttle->radius * 4.0f);
        shuttle->State = SHUTTLE_STATE_DESTROYED;
        gsys_memcpy(&shock, &shuttle->common, sizeof(obj_common));
        if (shuttle->Type == SHUTTLE_IMPERIAL) {
            shock.vel.x = shuttle->radius * 1.0f;
            shock.vel.y = shuttle->radius * 1.0f;
            shock.vel.z = shuttle->radius * 1.0f;
        } else {
            shock.vel.x = shuttle->radius * 0.6f;
            shock.vel.y = shuttle->radius * 0.6f;
            shock.vel.z = shuttle->radius * 0.6f;
        }
        sfx_holger_CreateShockObject(SHOCK_EXPLOSION, &shock, NULL, shuttle->radius * 0.8f, shuttle->radius * 1.2f,
                                     0.5f);
        sfx_jens_CreateSmoke(&shuttle->common.pos, NODE_NIL, 1.0f, 0.7f, 1.2f, 0.5f);
        count = rand() % 5 + 5;
        for (i = 0; i < count; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, shuttle->radius / 2.0f, 135, 0, 0);
            debris_pos.x += shuttle->common.pos.x;
            debris_pos.y += shuttle->common.pos.y;
            debris_pos.z += shuttle->common.pos.z;
            sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
            life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
            size = (float)(fabs(RANDOM_PLUS_MINUS(0.5f)) + 1.0f);
            rate = (float)(fabs(RANDOM_PLUS_MINUS(2.0f) * 5.0f) + 40.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        break;
    }

    case SHUTTLE_END_BURN: /* note: nothing above chooses it */
        shuttle->State = SHUTTLE_STATE_FALLING;
        switch (rand() % 3) {
        case 0:
            sfx_jens_CreateSmoke(&shuttle->common.pos, shuttle->ai->Common_MyID, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case 1:
            sfx_holger_CreateExplosionTrail(shuttle->ai->Common_MyID, &shuttle->common, 0.6f, 20.0f, 3.0f);
            break;
        case 2:
            sfx_jens_CreateFire(&shuttle->common.pos, shuttle->ai->Common_MyID, 1.0f, 0.5f, 0.0f, 5.0f);
            break;
        }
        break;

    default:
        shuttle->State = SHUTTLE_STATE_FALLING;
        break;
    }
    do {
        shuttle->SpinAxis.x = RANDOM_PLUS_MINUS(1.0f);
        shuttle->SpinAxis.y = RANDOM_PLUS_MINUS(1.0f);
        shuttle->SpinAxis.z = RANDOM_PLUS_MINUS(1.0f);
    } while (hal_vec_Length(&shuttle->SpinAxis) == 0.0f);
    hal_vec_Normalize(&shuttle->SpinAxis);
    shuttle->SpinSpeed = (float)(fabs(RANDOM_PLUS_MINUS(4.0f)) + 4.0f);
}

/* Moves a falling shuttle by a time step of dt seconds: along its velocity, which gravity pulls down (y points
   down), and turned about SpinAxis. When it meets an object, which takes 100 damage, or the ground, where it
   is put on the surface, its state becomes SHUTTLE_STATE_CRASHED. Does nothing in any other state than
   SHUTTLE_STATE_FALLING. */
void __cdecl shuttle_UpdateFall(SHUTTLE_OBJECT_VARS *shuttle, float dt)
{
    switch (shuttle->State) {
    case SHUTTLE_STATE_FALLING: {
        float ground_y;
        hal_quat spin;
        hal_vec3 rotated;

        shuttle->common.pos.x += shuttle->common.vel.x * dt;
        shuttle->common.pos.y += shuttle->common.vel.y * dt;
        shuttle->common.pos.z += shuttle->common.vel.z * dt;
        if (ai_movement_CheckCollision(shuttle->ai, dt, 100) == true) {
            shuttle->State = SHUTTLE_STATE_CRASHED;
        }
        shuttle->common.vel.y += 2.2f * dt;
        ground_y = hmap_GetHeight(shuttle->common.pos.x, shuttle->common.pos.z, &hmap_reserved, NULL);
        if (ground_y < shuttle->common.pos.y) {
            shuttle->common.pos.y = ground_y;
            shuttle->State = SHUTTLE_STATE_CRASHED;
        }
        /* SpinSpeed degrees in 1/30 second; in the original in each update, however long the step is */
        hal_quat_SetAxisAngle(&spin, &shuttle->SpinAxis, -shuttle->SpinSpeed * frame_time_Frames(dt));
        hal_quat_RotateVector(&spin, &shuttle->common.dir, &rotated);
        shuttle->common.dir = rotated;
        hal_quat_RotateVector(&spin, &shuttle->common.down, &rotated);
        shuttle->common.down = rotated;
        break;
    }
    }
}
