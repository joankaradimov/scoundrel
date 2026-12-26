#include "rs3d_decls.h"

/* atat.c: the AT-AT, the four-legged walker, as an object of a level. It walks along a spline, turns its
   head to its AI's target, fires, and crushes stormtroopers under its feet. On its feet it takes a tenth of
   the damage of most hits, more on the head and the neck. A snowspeeder's cable around its legs makes it
   fall, for which speeder.c gets the leg points from atat_FindNearestPoint; the level record says how much
   health the fall leaves, if any. A fallen walker can still be blown up, or lose its head and lie there as a
   wreck. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef GROUP_ATATS
#define GROUP_ATATS 16 /* index into group_ids: of all handlers only atat_Handler joins it, and not for a wreck */
#endif
#ifndef NUM_LEGS
#define NUM_LEGS 4 /* atat_point_names has a point of each leg, then a second one of each */
#endif

/* messages, with their data */
#ifndef MSG_NEW
#define MSG_NEW 1 /* the level record */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* DRAW_MSG */
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* DAMAGE_MSG */
#endif
#ifndef MSG_DAMAGE_REQUEST
#define MSG_DAMAGE_REQUEST 7 /* DAMAGE_REQUEST_MSG */
#endif
#ifndef MSG_NEW_CLONE
#define MSG_NEW_CLONE 8 /* OBJGEN_NEW_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* AI_EVENT_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif
#ifndef AI_EVENT_TOW_START
#define AI_EVENT_TOW_START 12 /* a snowspeeder has shot its harpoon at the walker */
#endif
#ifndef AI_EVENT_TOW_END
#define AI_EVENT_TOW_END 13 /* the cable is dropped, or the snowspeeder lost */
#endif
#ifndef AI_EVENT_TOW_DONE
#define AI_EVENT_TOW_DONE 14 /* Kind.Tow: the cable is wound round the legs; back to the snowspeeder: the walker falls */
#endif

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* made by worldobjects_CreateClone for an object generator */
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* auto-aiming guns and missiles pass the object over */
#endif

/* object_inst.flags */
#ifndef OBJECT_INST_DOUBLE_SPHERE
#define OBJECT_INST_DOUBLE_SPHERE 0x40 /* bound_GetWorldSphere doubles the bounding sphere's radius */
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

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif
#ifndef L3D_CAT_TYPE_SPLINE
#define L3D_CAT_TYPE_SPLINE 3
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MOVE_FLAG_NO_PACE_EVENTS
#define MOVE_FLAG_NO_PACE_EVENTS 0x20 /* a path's speed, variance and wait events change only their flag and counter */
#endif
#ifndef GAME_LOOP_REQUEST_END_CUT_SCENE
#define GAME_LOOP_REQUEST_END_CUT_SCENE 0x80 /* game_loop_pending */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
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

/* l3d_atat.Flags: kept in the level record, for a walker that is created from it again */
#ifndef L3D_ATAT_HEADLESS
#define L3D_ATAT_HEADLESS 0x40000000 /* the head has been shot off */
#endif
#ifndef L3D_ATAT_TOPPLED
#define L3D_ATAT_TOPPLED 0x80000000 /* a tow cable has brought the walker down */
#endif

/* ATAT_OBJECT_VARS.State */
#ifndef ATAT_STATE_START
#define ATAT_STATE_START 0 /* the first update makes it ATAT_STATE_WALKING */
#endif
#ifndef ATAT_STATE_WALKING
#define ATAT_STATE_WALKING 1
#endif
#ifndef ATAT_STATE_FALLING
#define ATAT_STATE_FALLING 2
#endif
#ifndef ATAT_STATE_FALLEN
#define ATAT_STATE_FALLEN 3
#endif
#ifndef ATAT_STATE_WRECK
#define ATAT_STATE_WRECK 4 /* the head was shot off, or the walker was created without health */
#endif
#ifndef ATAT_STATE_EXPLODED
#define ATAT_STATE_EXPLODED 5 /* not drawn any more; TrackingSpeed holds the seconds until it is deleted */
#endif

/* ATAT_OBJECT_VARS.AnimationIndex, the index into AnimationData (the names are the asserts') */
#ifndef ANIM_TYPE_WALK
#define ANIM_TYPE_WALK 0
#endif
#ifndef ANIM_TYPE_DIE
#define ANIM_TYPE_DIE 1
#endif

/* cycles of the two animations per unit of distance, for a walker of scale 1 */
#ifndef ATAT_WALK_RATE
#define ATAT_WALK_RATE 0.0379575f
#endif
#ifndef ATAT_DIE_RATE
#define ATAT_DIE_RATE 0.101220004f
#endif

#ifndef ATAT_WRECK_HEALTH
#define ATAT_WRECK_HEALTH 500 /* what a walker has left when its head comes off */
#endif

/* A random number from -range to just under range. */
#ifndef RANDOM_PLUS_MINUS
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif
#ifndef SHADOW_TYPE_VEHICLE
#define SHADOW_TYPE_VEHICLE 11 /* the shadow of trains, a convoy vehicle and the AT-AT */
#endif

#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif
#ifndef AI_EVENT_CRUSHED
#define AI_EVENT_CRUSHED 9 /* no data; a person on foot dies of it (stormtrooper_Handler) */
#endif
#ifndef GROUP_STORMTROOPERS
#define GROUP_STORMTROOPERS 17 /* index into group_ids: each person on foot, a pilot or a civilian too */
#endif

/* the speed of the gun's shots, which the head leads the target by */
#ifndef ATAT_LASER_SPEED
#define ATAT_LASER_SPEED 10.0f
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

#ifndef FX_ATAT_STEP_A
#define FX_ATAT_STEP_A 0x8
#endif
#ifndef FX_ATAT_STEP_B
#define FX_ATAT_STEP_B 0x9
#endif
#ifndef FX_VEHICLE_LASER
#define FX_VEHICLE_LASER 0xd /* of the walkers, the tank droid and the trains */
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_WALKER_MOTOR
#define FX_WALKER_MOTOR 0x49 /* turns the AT-AT's head and the AT-ST's body */
#endif
#ifndef FX_ATAT_FALL_START
#define FX_ATAT_FALL_START 0x60
#endif
#ifndef FX_ATAT_FALL
#define FX_ATAT_FALL 0x61
#endif
#ifndef FX_ATAT_CRASH
#define FX_ATAT_CRASH 0x77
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

#ifndef SHOCK_BIG
#define SHOCK_BIG 1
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
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif

#ifndef PARTICLE_TRANSPARENT
#define PARTICLE_TRANSPARENT 0x1
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes */
#endif
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

/* a random number from 0 to range; it calls rand once */
#ifndef RANDOM_UP_TO
#define RANDOM_UP_TO(range) fabs(((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* Finds the leg point nearest to player 0's craft among those of atat_point_names, on the AT-ATs of
   GROUP_ATATS whose own position is within range of the craft. Returns the id of its AT-AT and gives
   the distance to the point in dist, its index in atat_point_names in index, and in points, which has
   to have room for four, the point and the points of the next three legs in the same set of four.
   Returns NODE_NIL when no AT-AT is within range, or none has a point nearer than 1000000: dist is then
   1000000, and points and index are left alone. */
ushort __cdecl atat_FindNearestPoint(float range, float *dist, obj_common *points, int *index)
{
    message_obj *nearest_obj = NULL;
    obj_common *player = message_GetCommon(add_craft_GetPlayerID(0));
    ushort nearest_id;
    ushort id;
    message_iter iter;
    obj_common *common;
    message_obj *obj;
    obj_common point;
    hal_vec3 delta;
    float point_dist;
    int first;
    int i;

    *dist = 1000000.0f;
    nearest_id = NODE_NIL;
    for (id = message_GetFirstObject(group_ids[GROUP_ATATS], &iter); id != NODE_NIL;
         id = message_GetNextObject(&iter)) {
        common = message_GetCommon(id);
        delta.x = player->pos.x - common->pos.x;
        delta.y = player->pos.y - common->pos.y;
        delta.z = player->pos.z - common->pos.z;
        if (hal_vec_Length(&delta) > range) {
            continue;
        }
        obj = message_GetObject(id);
        for (i = 0; atat_point_names[i] != NULL; i++) {
            object_GetPoint(obj->inst, atat_point_names[i], 0, &point, NULL, 0);
            delta.x = player->pos.x - point.pos.x;
            delta.y = player->pos.y - point.pos.y;
            delta.z = player->pos.z - point.pos.z;
            point_dist = hal_vec_Length(&delta);
            if (point_dist > *dist) {
                continue;
            }
            nearest_id = id;
            *dist = point_dist;
            points[0] = point;
            *index = i;
            nearest_obj = obj;
        }
    }

    if (nearest_id != NODE_NIL) {
        int leg;

        i = *index;
        first = i >= NUM_LEGS ? NUM_LEGS : 0;
        for (leg = 1; leg < NUM_LEGS; leg++) {
            i++;
            if (i % NUM_LEGS == 0) {
                i = first;
            }
            object_GetPoint(nearest_obj->inst, atat_point_names[i], 0, &points[leg], NULL, 0);
        }
    }
    return nearest_id;
}

/* The message handler of an AT-AT. One that a snowspeeder's cable trips starts to fall at its next
   update; the end of the fall takes health as its level record's FallDamage says, and with none left it
   explodes. While it falls or lies, a last hit on the head or neck takes off only the head, and the wreck gets
   ATAT_WRECK_HEALTH. A walker whose level record has no health left for the difficulty, or is marked
   L3D_ATAT_TOPPLED, is created lying on the ground. Returns 1. */
int __cdecl atat_Handler(message_obj *obj, ushort msg, void *data)
{
    ATAT_OBJECT_VARS *atat;

    atat = obj->data;
    switch (msg) {
    case MSG_NEW:
    case MSG_NEW_CLONE: {
        l3d_atat *l3dParam;
        OBJGEN_NEW_MSG *create_msg;
        char *spline_name;
        int health;
        float inv_scale;

        l3dParam = data;
        create_msg = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(ATAT_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(ATAT_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1023);
        }
        obj->flags |= OBJ_NO_AUTO_AIM;
        if (!(obj->flags & OBJ_CLONE)) {
            atat->l3dParam = l3dParam;
            atat->common.pos.x = l3dParam->position.x;
            atat->common.pos.y = l3dParam->position.y;
            atat->common.pos.z = l3dParam->position.z;
            spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        } else {
            l3dParam = create_msg->l3dCloneParam;
            atat->l3dParam = l3dParam;
            switch (create_msg->AppearObj->Cat) {
            case L3D_CAT_TYPE_SPLINE:
                atat->common.pos = *create_msg->AppearPos;
                spline_name = create_msg->AppearName;
                break;
            default:
                atat->common.pos.x = 0.0f;
                atat->common.pos.y = 0.0f;
                atat->common.pos.z = 0.0f;
                spline_name = "-";
                break;
            }
        }
        health = atat->l3dParam->Health[game_difficulty];
        atat->inst = object_CreateInstance("atat");
        if (atat->inst == NULL) {
            _assert("atat->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1057);
        }
        atat->inst->lod_dists = &atat_lod_dists;
        obj_common_SetAngles(&atat->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        atat->common.vel.x = atat->common.vel.y = atat->common.vel.z = 0.0f;
        inv_scale = 1.0f / atat->inst->obj->scale;
        atat->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&atat->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&atat->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&atat->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&atat->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&atat->inst->parts[0].matrix, atat->common.pos.x, atat->common.pos.y,
                          atat->common.pos.z);
        obj->common = &atat->common;
        obj->inst = atat->inst;
        if (health > 0) {
            atat->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            atat->tnode_Neck = object_FindTNode(atat->inst, "joint_4", &atat->neck_node);
            if (atat->tnode_Neck == NULL) {
                _assert("atat->tnode_Neck != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1082);
            }
            atat->tnode_Head = object_FindTNode(atat->inst, "head", &atat->head_node);
            if (atat->tnode_Head == NULL) {
                _assert("atat->tnode_Head != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1084);
            }
            atat->side_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
            if (l3dParam->Class5Target != 0) {
                atat->class5_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
            } else {
                atat->class5_node = NODE_NIL;
            }
            if (!(atat->l3dParam->Flags & L3D_ATAT_HEADLESS)) {
                atat_CreateAttachedNodes(atat, obj);
            } else {
                atat->anode_Body = NODE_NIL;
                atat->anode_Head = NODE_NIL;
            }
            if (!(atat->l3dParam->Flags & (L3D_ATAT_TOPPLED | L3D_ATAT_HEADLESS))) {
                atat->radar_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
            } else {
                atat->radar_node = NODE_NIL;
            }
        } else {
            atat->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
            atat->tnode_Neck = object_FindTNode(atat->inst, "joint_4", &atat->neck_node);
            if (atat->tnode_Neck == NULL) {
                _assert("atat->tnode_Neck != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1112);
            }
            atat->tnode_Head = object_FindTNode(atat->inst, "head", &atat->head_node);
            if (atat->tnode_Head == NULL) {
                _assert("atat->tnode_Head != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1114);
            }
            atat->anode_Body = NODE_NIL;
            atat->anode_Head = NODE_NIL;
        }
        atat->radius = atat->inst->obj->radius * atat->scale;
        atat->HeadYaw = 0.0f;
        atat->HeadPitch = 0.0f;
        atat->toppled = false;
        atat->tripped = false;
        atat->killed = false;
        atat->next_foot = 0;
        atat->updates_out_of_range = 0;
        atat->snd_on = false;
        atat->shadow = shadows_Create(12.0f * atat->scale, 32.0f * atat->scale, SHADOW_TYPE_VEHICLE);
        atat->shadow->fade_dist = 7.0f;
        atat->shadow->dir_offset = 0.0f * atat->scale;
        atat->shadow->light_shift = 0.0f;
        atat->shadow->opacity = 0.6f;
        ai_sys_Create(&atat->ai, 0, obj, atat_InitAI, msg == MSG_NEW ? NULL : create_msg);
        atat->lod_timer = 0.0f;
        if (health > 0) {
            atat->field_0xd8 = 0;
            if (health > 0 && !(atat->l3dParam->Flags & L3D_ATAT_TOPPLED) && *spline_name != '-') {
                l3d_spline *Spline;

                Spline = l3d_Find(spline_name);
                if (Spline == NULL) {
                    _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1155);
                }
                ai_movement_StartSpline(atat->ai, Spline, atat->l3dParam->SplineSpeed,
                                        atat->l3dParam->SplineStartTime, atat->l3dParam->SplineOffset,
                                        atat->l3dParam->SplineOffsetAngle, 0.0f);
                ai_movement_SetFlags(atat->ai, MOVE_FLAG_ON_GROUND | MOVE_FLAG_NO_PACE_EVENTS, 0);
            }
        }
        atat->fall_pending = 0;
        atat->AnimationData[ANIM_TYPE_WALK] = anim_Load("imp_stuff/atat_walk");
        if (atat->AnimationData[ANIM_TYPE_WALK] == NULL) {
            _assert("atat->AnimationData[ANIM_TYPE_WALK] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1164);
        }
        atat->AnimationData[ANIM_TYPE_DIE] = anim_Load("imp_stuff/atat_die");
        if (atat->AnimationData[ANIM_TYPE_DIE] == NULL) {
            _assert("atat->AnimationData[ANIM_TYPE_DIE] != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1166);
        }
        if (health > 0 && !(atat->l3dParam->Flags & L3D_ATAT_TOPPLED)) {
            atat->AnimationIndex = ANIM_TYPE_WALK;
            atat->AnimationRate = ATAT_WALK_RATE / atat->scale;
            atat->step_phase = 0.0f;
            atat->next_step_phase = atat_step_times[0];
            atat->step_index = 0;
            atat->AnimationPhase = (float)fabs(RANDOM_PLUS_MINUS(1.0f));
            atat->tow_node = message_JoinGroup(group_ids[GROUP_ATATS], obj);
        } else {
            atat->AnimationIndex = ANIM_TYPE_DIE;
            atat->AnimationRate = ATAT_DIE_RATE / atat->scale;
            atat->step_phase = 2.0f;
            atat->next_step_phase = atat_step_times[0];
            atat->step_index = 0;
            atat->AnimationPhase = 1.0f;
            atat->inst->flags |= OBJECT_INST_DOUBLE_SPHERE;
            atat->toppled = true;
            atat->tow_node = NODE_NIL;
            ai_ClearTarget(atat->ai);
            ai_MakeUntargetable(obj);
        }
        atat->AnimationObjectHandle =
            hal_anim_Attach(atat->inst->parts[0].child, atat->AnimationData[atat->AnimationIndex]);
        if (atat->AnimationObjectHandle == 0) {
            _assert("atat->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1195);
        }
        atat->AnimationHandle = hal_anim_Start(atat->AnimationObjectHandle, 0);
        if (atat->AnimationHandle == 0) {
            _assert("atat->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1197);
        }
        if (atat->l3dParam->SplineSpeed == 0.0f) {
            _assert("atat->l3dParam->SplineSpeed != 0.0f",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 1198);
        }
        atat->AnimationDuration = 1.0f / (atat->l3dParam->SplineSpeed * atat->AnimationRate);
        if (atat->State != ATAT_STATE_WRECK && !(atat->l3dParam->Flags & L3D_ATAT_HEADLESS)) {
            hal_anim_SetDuration(atat->AnimationObjectHandle, atat->AnimationDuration);
            /* note: the phase is passed as a time here; MSG_UPDATE multiplies it by the duration */
            hal_anim_SetTime(atat->AnimationObjectHandle, atat->AnimationPhase);
        } else {
            SFX_DETACH_NEW_MSG detach_msg;

            hal_anim_SetDuration(atat->AnimationObjectHandle, 1.0f);
            hal_anim_SetTime(atat->AnimationObjectHandle, 1.0f);
            sfx_obj_InitDetachMsg(&detach_msg);
            detach_msg.lifetime = 0.0f;
            sfx_obj_CreateDetach(&detach_msg, obj, "joint_4");
        }
        break;
    }

    case MSG_DELETE:
        if (atat->AnimationData[ANIM_TYPE_WALK] != NULL) {
            atat->AnimationData[ANIM_TYPE_WALK] = NULL;
            hal_anim_Stop(atat->AnimationHandle);
            hal_anim_Free(atat->AnimationObjectHandle);
        }
        atat_StopHeadSound(atat);
        gsys_free(atat->shadow);
        atat_DeleteAttachedNodes(atat, 0);
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(atat->ai, atat->killed, (l3d_object *)atat->l3dParam, false,
                           &atat->l3dParam->DestroyEvent);
        ai_sys_Destroy(&atat->ai);
        object_FreeInstance(atat->inst);
        break;

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        switch (atat->State) {
        case ATAT_STATE_START:
            atat->State = ATAT_STATE_WALKING;
            /* fall through */
        case ATAT_STATE_WALKING:
            switch (atat->AnimationIndex) {
            case ANIM_TYPE_WALK:
                trigger_UpdateSpheres(&atat->common, dt, atat->l3dParam->Spheres);
                ai_movement_Update(atat->ai, dt);
                atat->AnimationPhase += dt / atat->AnimationDuration;
                if (atat->tripped == true) {
                    atat->AnimationPhase = 1.0f;
                }
                if (atat->AnimationPhase >= 1.0f) {
                    atat->AnimationPhase -= 1.0f;
                    if (atat->toppled == true) {
                        if (atat->tripped) {
                            AI_EVENT_MSG event;

                            event.Type = AI_EVENT_TOW_DONE;
                            event.Kind.Tow.ObjectID = obj->id;
                            event.Kind.Tow.CableID = atat->cable_id;
                            message_Send(atat->tower_id, MSG_AI_EVENT, &event);
                        }
                        atat->fall_pending = 1;
                        atat->State = ATAT_STATE_FALLING;
                        atat->inst->flags |= OBJECT_INST_DOUBLE_SPHERE;
                    }
                    if (atat->fall_pending) {
                        atat_StartFall(atat);
                    }
                }
                atat_UpdateSteps(atat, dt, false);
                break;
            }
            hal_anim_SetTime(atat->AnimationObjectHandle, atat->AnimationPhase * atat->AnimationDuration);
            ai_UpdateTarget(atat->ai, atat->l3dParam->TargetClass, atat->l3dParam->TargetClass2, dt);
            atat_AimHead(atat, dt);
            if (atat_IsTargetInGunCone(atat) == true) {
                ai_UpdateGun(atat->ai, dt, 0, 0);
            }
            atat_CrushTroopers(atat);
            break;

        case ATAT_STATE_FALLING:
            atat->AnimationPhase += dt / atat->AnimationDuration;
            switch (atat->fall_stage) {
            case 0:
                if (atat->AnimationPhase > 0.42f) {
                    atat->fall_stage++;
                    atat_PlayFallSoundA(atat);
                }
                break;
            case 1:
                if (atat->AnimationPhase > 0.68f) {
                    atat->fall_stage++;
                    atat_PlayFallSoundB(atat);
                }
                break;
            case 2:
                if (atat->AnimationPhase > 0.75f) {
                    atat->fall_stage++;
                    atat_CreateCrashDust(atat);
                }
                /* fall through */
            case 3:
                if (atat->AnimationPhase > 0.92f) {
                    atat->fall_stage++;
                    atat_PlayCrashSound(atat);
                }
                break;
            }
            if (atat->AnimationPhase > 1.0f) {
                int health;

                if (atat->tripped) {
                    game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
                }
                atat->AnimationPhase = 1.0f;
                atat->State = ATAT_STATE_FALLEN;
                health = ai_GetHealth(atat->ai);
                /* FallDamage: the share of the health that the fall takes; 0: the walker explodes; 1 or more:
                   the most health it leaves */
                if (atat->l3dParam->FallDamage > 0.0f && atat->l3dParam->FallDamage < 1.0f) {
                    ai_ApplyDamage(atat->ai, (int)(health * atat->l3dParam->FallDamage));
                } else if (atat->l3dParam->FallDamage == 0.0f) {
                    ai_ApplyDamage(atat->ai, health + 10);
                    atat_Explode(atat, 0);
                    atat->State = ATAT_STATE_EXPLODED;
                    atat->TrackingSpeed = 1.0f;
                    game_loop_pending &= ~GAME_LOOP_REQUEST_END_CUT_SCENE;
                    atat->killed = true;
                    return 1;
                } else if (health > (int)atat->l3dParam->FallDamage) {
                    ai_ApplyDamage(atat->ai, health - (int)atat->l3dParam->FallDamage);
                }
                worldobjects_SetFlagAndModCounters(
                    atat->l3dParam->DestroyEvent.SetFlag, atat->l3dParam->DestroyEvent.SetFlag_to,
                    atat->l3dParam->DestroyEvent.ModCount, atat->l3dParam->DestroyEvent.ModAmount,
                    atat->l3dParam->DestroyEvent_ModCount2, atat->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                message_LeaveGroup(atat->radar_node, obj);
            }
            hal_anim_SetTime(atat->AnimationObjectHandle, atat->AnimationPhase * atat->AnimationDuration);
            ai_UpdateTarget(atat->ai, TARGET_CLASS_NONE, TARGET_CLASS_NONE, dt);
            atat_AimHead(atat, dt);
            break;

        case ATAT_STATE_FALLEN:
            hal_anim_SetDuration(atat->AnimationObjectHandle, 1.0f);
            hal_anim_SetTime(atat->AnimationObjectHandle, 1.0f);
            if (ai_GetHealth(atat->ai) <= 0) {
                atat_Explode(atat, 0);
                message_DeleteObject(obj->id);
                return 1;
            }
            break;

        case ATAT_STATE_EXPLODED:
            atat->TrackingSpeed -= dt;
            if (atat->TrackingSpeed <= 0.0f) {
                game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
                atat->killed = true;
                message_DeleteObject(obj->id);
            }
            return 1;
        }
        if (atat->lod_timer != 0.0f) {
            atat->lod_timer -= dt;
            if (atat->lod_timer <= 0.0f) {
                atat->lod_timer = 0.0f;
                atat->inst->lod_dists = &atat_lod_dists;
            }
        }
        if (atat->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&atat->common)) {
            atat->updates_out_of_range = 0;
        } else {
            atat->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (atat->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(atat->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (atat->State == ATAT_STATE_EXPLODED) {
            return 1;
        }
        if (object_IsInstanceVisible(draw->view, atat->inst, &atat->common.pos, atat->radius)) {
            if (atat->State != ATAT_STATE_WRECK) {
                hal_vec3 top;
                hal_vec3 cam_pos;
                hal_vec3 ray;
                hal_matrix *mtx;
                hob_tnode *node;
                hal_matrix yaw_mtx;
                hal_matrix neck_mtx;

                /* the animation moves the parts only while no terrain is between viewport 0's camera and a point high
                   above the walker's position */
                top.x = atat->common.pos.x;
                top.y = atat->common.pos.y - atat->scale * 80.0f;
                top.z = atat->common.pos.z;
                mtx = &viewports[0].cam->matrix;
                cam_pos.x = mtx->pos[0];
                cam_pos.y = mtx->pos[1];
                cam_pos.z = mtx->pos[2];
                ray.x = top.x - cam_pos.x;
                ray.y = top.y - cam_pos.y;
                ray.z = top.z - cam_pos.z;
                if (!hmap_CastRay(&cam_pos, &ray, &hmap_reserved, NULL)) {
                    hal_anim_UpdateMatrices(atat->AnimationObjectHandle);
                }

                /* the neck takes half of the head's pitch and a quarter of its yaw, on top of the matrix it has.
                   note: nothing here sets that matrix anew when the animation was not applied, so the turn
                   then comes on top of the last frame's */
                mtx = &atat->tnode_Neck->matrix;
                node = atat->neck_node;
                hal_mtx_Translate(mtx, -node->pivot.x, -node->pivot.y, -node->pivot.z);
                hal_mtx_RotateX(mtx, atat->HeadPitch / 2.0f);
                hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);
                hal_mtx_SetRotateY(&yaw_mtx, atat->HeadYaw / 4.0f);
                gsys_memcpy(&neck_mtx, mtx, sizeof(hal_matrix));
                hal_mtx_Multiply(&neck_mtx, &yaw_mtx, mtx);

                /* the head: its template's transform, with the other half of the pitch and the whole yaw */
                mtx = &atat->tnode_Head->matrix;
                node = atat->head_node;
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
                hal_mtx_RotateX(mtx, atat->HeadPitch / 2.0f);
                hal_mtx_RotateY(mtx, atat->HeadYaw);
                if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                                      node->offset.z + node->pivot.z);
                } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
                    hal_mtx_Translate(mtx, node->offset.x, node->offset.y, node->offset.z);
                } else if (node->flags & HOB_TNODE_PIVOT) {
                    hal_mtx_Translate(mtx, node->pivot.x, node->pivot.y, node->pivot.z);
                }
            }
            obj_common_MakeMatrix(&atat->inst->parts[0].matrix, &atat->common, atat->scale);
            object_DrawInstance(draw->view, atat->inst, &atat->common.pos, atat->radius);
        } else {
            object_FreeBoundSphereSlot(atat->inst);
            obj_common_MakeMatrix(&atat->inst->parts[0].matrix, &atat->common, atat->scale);
        }
        if (atat->snd_on) {
            sndUpdateEmitter(&atat->loop_snd, &atat->common.pos.x, &atat->common.vel.x, 100);
        }
        if (atat->shadow != NULL) {
            obj_common shadow_point;

            object_GetPoint(atat->inst, "sb", 0, &shadow_point, NULL, 0);
            shadows_Draw(draw->lists[1], draw->view, &shadow_point, atat->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        sfx_jens_CreateHitEffect(hit);
        atat_PlayHitSound(atat);
        if (ai_GetHealth(atat->ai) > 0) {
            float damage_scale;
            bool weak_spot;
            bool on_feet;

            weak_spot = false;
            if (hit->Hit != NULL && hit->Hit->part_name != NULL) {
                if (strcmp(hit->Hit->part_name, "body") == 0) {
                    if (atat->State <= ATAT_STATE_WALKING) {
                        damage_scale = 0.1f;
                    } else {
                        damage_scale = 0.2f;
                    }
                } else if (strcmp(hit->Hit->part_name, "head") == 0) {
                    damage_scale = 0.6f;
                    weak_spot = true;
                } else if (strcmp(hit->Hit->part_name, "neck") == 0) {
                    damage_scale = 1.0f;
                    weak_spot = true;
                } else if (atat->State <= ATAT_STATE_WALKING) {
                    damage_scale = 0.1f;
                } else {
                    damage_scale = 0.2f;
                }
            } else if (atat->State <= ATAT_STATE_WALKING) {
                damage_scale = 0.1f;
            } else {
                damage_scale = 0.2f;
            }
            on_feet = false;
            switch (atat->State) {
            case ATAT_STATE_START:
            case ATAT_STATE_WALKING:
                on_feet = true;
                /* fall through */
            case ATAT_STATE_FALLING:
            case ATAT_STATE_FALLEN:
                hit->Damage = (ushort)(hit->Damage * damage_scale);
                break;
            }
            if (ai_ApplyDamage(atat->ai, hit->Damage) <= 0) {
                if (on_feet == true) {
                    if (!atat->toppled) {
                        worldobjects_SetFlagAndModCounters(
                            atat->l3dParam->DestroyEvent.SetFlag, atat->l3dParam->DestroyEvent.SetFlag_to,
                            atat->l3dParam->DestroyEvent.ModCount, atat->l3dParam->DestroyEvent.ModAmount,
                            atat->l3dParam->DestroyEvent_ModCount2, atat->l3dParam->DestroyEvent_ModAmount2);
                    }
                    atat_Explode(atat, 0);
                    atat->killed = true;
                    message_DeleteObject(obj->id);
                } else if (!weak_spot) {
                    if (!atat->toppled) {
                        worldobjects_SetFlagAndModCounters(
                            atat->l3dParam->DestroyEvent.SetFlag, atat->l3dParam->DestroyEvent.SetFlag_to,
                            atat->l3dParam->DestroyEvent.ModCount, atat->l3dParam->DestroyEvent.ModAmount,
                            atat->l3dParam->DestroyEvent_ModCount2, atat->l3dParam->DestroyEvent_ModAmount2);
                    }
                    atat_Explode(atat, 0);
                    atat->killed = true;
                    message_DeleteObject(obj->id);
                } else {
                    SFX_DETACH_NEW_MSG detach_msg;
                    int health;

                    atat_StopHeadSound(atat);
                    atat_Explode(atat, 1);
                    sfx_obj_InitDetachMsg(&detach_msg);
                    detach_msg.lifetime = 0.0f;
                    sfx_obj_CreateDetach(&detach_msg, obj, "joint_4");
                    atat->State = ATAT_STATE_WRECK;
                    atat->inst->flags &= ~OBJECT_INST_DOUBLE_SPHERE;
                    atat_DeleteAttachedNodes(atat, 2);
                    health = ai_ApplyDamage(atat->ai, 0);
                    ai_ApplyDamage(atat->ai, health - ATAT_WRECK_HEALTH);
                }
                ai_ClearTarget(atat->ai);
                ai_MakeUntargetable(obj);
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
        case AI_EVENT_TOW_START:
            atat->saved_speed = ai_movement_GetSpeed(atat->ai);
            ai_movement_SetSpeed(atat->ai, 0.0f, 0.0f, 0.0f, false);
            atat->inst->lod_dists = &atat_stopped_lod_dists;
            atat->lod_timer = 0.0f;
            break;

        case AI_EVENT_TOW_END:
            ai_movement_SetSpeed(atat->ai, atat->saved_speed, 0.0f, 0.0f, false);
            atat->lod_timer = 3.0f;
            break;

        case AI_EVENT_TOW_DONE:
            atat->toppled = true;
            atat->l3dParam->Flags |= L3D_ATAT_TOPPLED;
            atat->cable_id = event->Kind.Tow.CableID;
            atat->tower_id = event->Kind.Tow.ObjectID;
            atat->tripped = true;
            atat->lod_timer = 3.0f;
            if (atat->tow_node != NODE_NIL) {
                message_LeaveGroup(atat->tow_node, obj);
                atat->tow_node = NODE_NIL;
            }
            ai_ClearTarget(atat->ai);
            ai_MakeUntargetable(obj);
            break;

        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(atat->ai) > 0) {
                message_LeaveGroup(atat->radar_node, obj);
                atat->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(atat->side_node, obj);
                atat->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (atat->class5_node != NODE_NIL) {
                    message_LeaveGroup(atat->class5_node, obj);
                    if (atat->l3dParam->Class5Target != 0) {
                        atat->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(atat->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for a walker, from its level record, which has to be set: health,
   side and State, and for one on its feet the head's turning speed, the targeting and gun 0. A walker that
   L3D_ATAT_TOPPLED marks starts fallen, one without health as a wreck. vars and data are not read. */
void __cdecl atat_InitAI(message_obj *obj, void *vars, void *data)
{
    ATAT_OBJECT_VARS *atat;
    int health;

    atat = obj->data;
    health = ai_SetupHealth(atat->ai, atat->l3dParam->Health, atat->l3dParam);
    ai_SetSide(atat->ai, atat->l3dParam->Side);
    if (health > 0 && !(atat->l3dParam->Flags & L3D_ATAT_TOPPLED)) {
        l3d_atat *l3dParam;

        l3dParam = atat->l3dParam;
        atat->State = ATAT_STATE_START;
        atat->TrackingSpeed = atat->l3dParam->TrackingSpeed[game_difficulty];
        atat->TrackingSpeed *= 3.0f;
        if (!(atat->TrackingSpeed > 0.0f)) {
            _assert("atat->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 294);
        }
        ai_SetupTargeting(atat->ai, l3dParam->ViewAngle[game_difficulty], l3dParam->ViewRange[game_difficulty],
                          l3dParam->FireAngle[game_difficulty], l3dParam->FireRange[game_difficulty]);
        ai_SetupGun(atat->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    atat_FireGun, 0, 10.0f, 15.0f, 0.0f);
        ai_SetWeaponPower(atat->ai, l3dParam->WeaponPower);
    } else if (health > 0) {
        atat->State = ATAT_STATE_FALLEN;
    } else {
        atat->State = ATAT_STATE_WRECK;
    }
}

/* Plays the sound of a hit on the AT-AT. */
void __cdecl atat_PlayHitSound(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 20.0f, 0.5f, 0, FX_ARMOR_HIT, 120, 80);
}

/* Plays the first of the two sounds during the fall; atat_PlayFallSoundB plays the same one again. */
void __cdecl atat_PlayFallSoundA(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.8f, 0, FX_ATAT_FALL, MAX_VOLUME, MAX_VOLUME);
}

/* Plays the second of the two sounds during the fall. */
void __cdecl atat_PlayFallSoundB(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.8f, 0, FX_ATAT_FALL, MAX_VOLUME, MAX_VOLUME);
}

/* Plays the sound of the crash near the end of the fall. */
void __cdecl atat_PlayCrashSound(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.6f, 0, FX_ATAT_CRASH, 125, 125);
}

/* Stops the sound of the head's motor, if it is on. */
void __cdecl atat_StopHeadSound(ATAT_OBJECT_VARS *atat)
{
    if (atat->snd_on == true) {
        atat->snd_on = false;
        sndRemoveEmitter(&atat->loop_snd);
    }
}

/* Moves the phase of the footsteps on by dt seconds of the walk and plays the next entry of the step table
   once its time has come, one at most in each call. Past the end of the cycle the phase starts again at
   that of the animation, and the table at its first entry. With silent, the steps that come due are neither
   played nor counted. Nothing happens unless the walk animation is the current one. */
void __cdecl atat_UpdateSteps(ATAT_OBJECT_VARS *atat, float dt, bool silent)
{
    float *step_times;
    char *step_sounds;
    int step_sound;

    switch (atat->AnimationIndex) {
    case ANIM_TYPE_WALK:
        step_times = atat_step_times;
        step_sounds = atat_step_sounds;
        break;
    default:
        return;
    }

    atat->step_phase += dt / atat->AnimationDuration;
    if (atat->step_phase > 1.0f) {
        atat->step_phase = atat->AnimationPhase;
        atat->step_index = 0;
        atat->next_step_phase = step_times[atat->step_index];
    } else if (!silent && atat->step_phase >= atat->next_step_phase) {
        step_sound = step_sounds[atat->step_index];
        atat->step_index++;
        if (step_sound == 0) {
            atat_PlayStepSoundA(atat);
        } else {
            atat_PlayStepSoundB(atat);
        }
        atat->next_step_phase = step_times[atat->step_index];
    }
}

/* Plays the sound of the entries 0 of atat_step_sounds, the first of each pair. */
void __cdecl atat_PlayStepSoundA(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.5f, 0, FX_ATAT_STEP_A, MAX_VOLUME, 90);
}

/* Plays the sound of the entries 1 of atat_step_sounds, the second of each pair. */
void __cdecl atat_PlayStepSoundB(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 15.0f, 0.6f, 0, FX_ATAT_STEP_B, 120, 40);
}

/* The fire function of the AT-AT's gun: shot 0 comes from the model's point "a" and queues the next one for
   1/15 second later, any other from "b". Without a clear line of fire there is no laser and no sound, but
   shot 0 has queued the next all the same. Returns 0. */
int __cdecl atat_FireGun(message_obj *obj, int shot)
{
    ATAT_OBJECT_VARS *atat;
    obj_common muzzle;

    atat = obj->data;
    if (shot == 0) {
        object_GetPoint(atat->inst, "a", 0, &muzzle, NULL, 0);
        ai_QueueGunShot(atat->ai, 1.0f / 15.0f, 0);
    } else {
        object_GetPoint(atat->inst, "b", 0, &muzzle, NULL, 0);
    }
    if (ai_IsLineOfFireClear(atat->ai, &muzzle, 0, NULL) == true) {
        MISSILE_MSG target_msg;
        ushort laser;

        /* the laser homes on the target, if there is one, turning at the rate MaxSpeed until it is TurnRate
           degrees off the direction it was fired in */
        target_msg.Type = WEAPON_SET_TARGET;
        target_msg.TargetID = ai_GetTargetID(atat->ai);
        target_msg.MaxSpeed = 5.0f;
        target_msg.TurnRate = 10.0f;
        laser = ai_FireWeapon(atat->ai, 5, &muzzle, &atat_shot_scale, 1, ATAT_LASER_SPEED, -1.0f);
        message_Send(laser, MSG_WEAPON_SET, &target_msg);
        sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 20.0f, 0.4f, 0, FX_VEHICLE_LASER, 120, 40);
    }
    return 0;
}

/* Returns whether the AT-AT has a target and it is in the gun's fire cone and within its FireRange, both
   measured from the model's point "a", the cone along the point's direction. */
bool __cdecl atat_IsTargetInGunCone(ATAT_OBJECT_VARS *atat)
{
    bool in_cone;

    in_cone = false;
    if (ai_HasTarget(atat->ai) == true) {
        obj_common saved_common;

        /* the AI measures from the object's placement, which takes the gun's for the call */
        saved_common = atat->common;
        object_GetPoint(atat->inst, "a", 0, &atat->common, NULL, 0);
        if (ai_IsTargetInFireCone(atat->ai) == true) {
            in_cone = true;
        }
        atat->common = saved_common;
    }
    return in_cone;
}

/* Turns the head (HeadYaw and HeadPitch) by at most TrackingSpeed * dt degrees: towards where a shot would
   meet the target, within 22 degrees to either side and 30 up and down, or straight ahead again when no
   target is in view. The motor's sound is on while the head was more than 5 degrees off before the turn. */
void __cdecl atat_AimHead(ATAT_OBJECT_VARS *atat, float dt)
{
    if (ai_HasTarget(atat->ai) == true && ai_IsTargetInView(atat->ai) == true) {
        obj_common target_buf;
        obj_common *target;
        hal_vec3 lead_pos;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_vec3 head_dir;   /* first the target's place seen from the head */
        hal_vec3 target_dir; /* then the head's new direction */
        float angle;

        target = ai_GetTargetCommon(atat->ai, &target_buf);
        ai_LeadTarget(&atat->common, target, ATAT_LASER_SPEED, &lead_pos);

        /* the direction from the head to the target, in the AT-AT's own space */
        obj_common_MakeMatrix(&mtx, &atat->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &lead_pos, &head_dir);
        head_dir.x += -0.851765f * atat->scale;
        head_dir.y += 55.2586f * atat->scale;
        head_dir.z += -33.5938f * atat->scale;
        hal_vec_NormalizeCopy(&target_dir, &head_dir);

        /* the direction the head has now */
        hal_mtx_SetRotateX(&mtx, atat->HeadPitch);
        hal_mtx_RotateY(&mtx, atat->HeadYaw);
        hal_mtx_TransformPoint(&mtx, &atat_forward, &head_dir);

        angle = hal_Acos(hal_vec_Dot(&head_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            hal_vec3 axis; /* then the new direction, for each of the two angles */
            hal_quat turn;

            if (angle > 5.0f) {
                atat_StartHeadSound(atat);
            } else {
                atat_StopHeadSound(atat);
            }
            if (atat->TrackingSpeed * dt < angle) {
                angle = atat->TrackingSpeed * dt;
            }
            hal_vec_Cross(&axis, &head_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&turn, &axis, angle);
            hal_quat_RotateVector(&turn, &head_dir, &target_dir);

            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = atat_GetYaw(&atat_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            atat->HeadYaw = angle;
            atat->HeadPitch = atat_GetPitch(&atat_forward, &axis);
            if (atat->HeadYaw > 22.0f) {
                atat->HeadYaw = 22.0f;
            } else if (atat->HeadYaw < -22.0f) {
                atat->HeadYaw = -22.0f;
            }
            if (atat->HeadPitch > 30.0f) {
                atat->HeadPitch = 30.0f;
            } else if (atat->HeadPitch < -30.0f) {
                atat->HeadPitch = -30.0f;
            }
        } else {
            atat_StopHeadSound(atat);
        }
    } else {
        hal_matrix mtx;
        hal_vec3 head_dir;
        hal_vec3 new_dir;
        float angle;

        hal_mtx_SetRotateX(&mtx, atat->HeadPitch);
        hal_mtx_RotateY(&mtx, atat->HeadYaw);
        hal_mtx_TransformPoint(&mtx, &atat_forward, &head_dir);

        angle = hal_Acos(hal_vec_Dot(&atat_forward, &head_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            hal_vec3 axis; /* then the new direction, as above */
            hal_quat turn;

            if (angle > 5.0f) {
                atat_StartHeadSound(atat);
            } else {
                atat_StopHeadSound(atat);
            }
            if (atat->TrackingSpeed * dt < angle) {
                angle = atat->TrackingSpeed * dt;
            }
            hal_vec_Cross(&axis, &head_dir, &atat_forward);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&turn, &axis, angle);
            hal_quat_RotateVector(&turn, &head_dir, &new_dir);

            axis.x = new_dir.x;
            axis.y = 0.0f;
            axis.z = new_dir.z;
            angle = atat_GetYaw(&atat_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &new_dir, &axis);
            axis.x = 0.0f;
            atat->HeadYaw = angle;
            atat->HeadPitch = atat_GetPitch(&atat_forward, &axis);
        } else {
            atat_StopHeadSound(atat);
        }
    }
}

/* Returns the angle between ref and dir in degrees, negative when the turn from ref to dir about the Y axis
   is. It is the angle in space, which is the yaw only while both vectors are level. Neither may be 0. */
float __cdecl atat_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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

/* Returns the angle between ref and dir in degrees, negative when dir points down (its y is above 0). It is
   the angle in space, which is the pitch only where ref is level and dir has no yaw against it. Neither
   may be 0. */
float __cdecl atat_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Starts the sound of the head's motor, unless it is on. */
void __cdecl atat_StartHeadSound(ATAT_OBJECT_VARS *atat)
{
    if (!atat->snd_on) {
        atat->snd_on = true;
        sndAddEmitterEx(&atat->loop_snd, &atat->common.pos.x, &atat->common.vel.x, 9.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_WALKER_MOTOR, 1,
                        110, 40);
    }
}

/* Puts the falling animation in the place of the walk, as long as suits the speed the AT-AT walked at, plays
   the sound of it and saves the AT-AT's place in its level record, unless an object generator made it. The
   walk animation has to be running. */
void __cdecl atat_StartFall(ATAT_OBJECT_VARS *atat)
{
    hal_anim_Stop(atat->AnimationHandle);
    hal_anim_Free(atat->AnimationObjectHandle);
    atat->AnimationIndex = ANIM_TYPE_DIE;
    /* AnimationDuration holds the walking speed until the new rate has made a duration of it again */
    atat->AnimationDuration = 1.0f / (atat->AnimationDuration * atat->AnimationRate);
    atat->AnimationRate = ATAT_DIE_RATE / atat->scale;
    atat_PlayFallSound(atat);
    atat->fall_stage = 0;
    ai_SaveL3DPosition(atat->ai, (l3d_object *)atat->l3dParam);
    atat->AnimationDuration = 1.0f / (atat->AnimationDuration * atat->AnimationRate);
    atat->AnimationObjectHandle =
        hal_anim_Attach(atat->inst->parts[0].child, atat->AnimationData[atat->AnimationIndex]);
    if (atat->AnimationObjectHandle == 0) {
        _assert("atat->AnimationObjectHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 740);
    }
    atat->AnimationHandle = hal_anim_Start(atat->AnimationObjectHandle, 0);
    if (atat->AnimationHandle == 0) {
        _assert("atat->AnimationHandle != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\ATAT.c", 742);
    }
    hal_anim_SetDuration(atat->AnimationObjectHandle, atat->AnimationDuration);
    /* note: this does nothing, since the walk is no longer the current animation */
    atat_UpdateSteps(atat, 10.0f, true);
    atat->fall_pending = false;
}

/* Plays the sound of the fall's start. */
void __cdecl atat_PlayFallSound(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.8f, 0, FX_ATAT_FALL_START, MAX_VOLUME,
                  MAX_VOLUME);
}

/* Creates the two objects that follow the body and the head and keeps their ids in anode_Body and anode_Head.
   They stand at the model's points "sb" and "sh", moved in y by the offset times the y of the point's
   direction (message_AttachHandler): up where the point's direction goes down, not at all where it is level.
   obj is the AT-AT's own object and has its model by now. */
void __cdecl atat_CreateAttachedNodes(ATAT_OBJECT_VARS *atat, message_obj *obj)
{
    hal_vec3 offset;

    offset.x = offset.z = 0.0f;
    offset.y = -20.0f * atat->scale;
    atat->anode_Body = message_CreateAttachedNode(obj->id, "sb", &offset);
    offset.y = -5.0f * atat->scale;
    atat->anode_Head = message_CreateAttachedNode(obj->id, "sh", &offset);
}

/* Deletes the objects of atat_CreateAttachedNodes that are still there: with part 0 both, with 1 the body's,
   with 2 the head's. */
void __cdecl atat_DeleteAttachedNodes(ATAT_OBJECT_VARS *atat, int part)
{
    if (part < 2 && atat->anode_Body != NODE_NIL) {
        message_DeleteObject(atat->anode_Body);
        atat->anode_Body = NODE_NIL;
    }
    if (part != 1 && atat->anode_Head != NODE_NIL) {
        message_DeleteObject(atat->anode_Head);
        atat->anode_Head = NODE_NIL;
    }
}

/* Sends AI_EVENT_CRUSHED to each person on foot (GROUP_STORMTROOPERS) under one of the AT-AT's feet, the next
   of the four in each call: to those within a radius of the foot's point, seen from above, who are not 0.05 or
   more below it. */
void __cdecl atat_CrushTroopers(ATAT_OBJECT_VARS *atat)
{
    char point_name[4];
    obj_common foot;
    message_iter iter;
    ushort id;
    obj_common *trooper;
    float dx;
    float dy;
    float dz;
    float radius;
    AI_EVENT_MSG ev;

    /* the feet are the points "sf1" to "sf4" */
    point_name[0] = 's';
    point_name[1] = 'f';
    point_name[2] = (char)(atat->next_foot + '1');
    point_name[3] = '\0';
    object_GetPoint(atat->inst, point_name, 0, &foot, NULL, 0);
    for (id = message_GetFirstObject(group_ids[GROUP_STORMTROOPERS], &iter); id != NODE_NIL;
         id = message_GetNextObject(&iter)) {
        trooper = message_GetCommon(id);
        dy = trooper->pos.y - foot.pos.y;
        if (dy < 0.05f) {
            dx = trooper->pos.x - foot.pos.x;
            dz = trooper->pos.z - foot.pos.z;
            radius = atat->scale / 0.042175f * 0.3239f;
            if (dx * dx + dz * dz <= radius * radius) {
                ev.Type = AI_EVENT_CRUSHED;
                message_Send(id, MSG_AI_EVENT, &ev);
            }
        }
    }
    atat->next_foot = (atat->next_foot + 1) & 3;
}

/* Shows and plays an explosion: with part 0 that of the whole AT-AT, at the model's point "sb", with part 1
   that of its head alone, at "sh", which also marks the level record L3D_ATAT_HEADLESS. The model stays as
   it is; removing it, or its head, is left to the caller. */
void __cdecl atat_Explode(ATAT_OBJECT_VARS *atat, int part)
{
    hal_rgba shock_color = {0x9c, 0x52, 0x10, 0xff};
    obj_common point;
    hal_vec3 pos;
    hal_vec3 debris_pos;
    hal_vec3 debris_vel;
    float blast_scale;
    float life;
    float size;
    float rate;
    int num_debris;
    int i;

    switch (part) {
    case 0:
        object_GetPoint(atat->inst, "sb", 0, &point, NULL, 0);
        pos = point.pos;
        blast_scale = atat->scale * 23.71073f;
        sfx_jens_CreateSimpleFlash(&pos, NODE_NIL, 10.0f * blast_scale, 30.0f * blast_scale, 0.5f);
        explosions_CreateExplosion(&pos, atat->radius * 4.0f);
        weapons_CreateExplosionLight(&atat->common.pos);
        atat_PlayExplosionSound(atat);
        /* note: behind a test of a constant the program has other numbers of pieces, 15 and 40, by game_level;
           no way reaches them */
        num_debris = 80;
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &pos, NULL, NULL, 2.2f * blast_scale,
                               3.5f * blast_scale, 1.0f, 1.0f);
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_ION_EXPLOSION, &pos, NULL, NULL, 2.0f * blast_scale,
                               3.3f * blast_scale, 1.0f, 0.9f);
        sfx_holger_CreateShock(SHOCK_BIG, &pos, NULL, &shock_color, 1.0f * blast_scale, 4.9f * blast_scale, 1.5f,
                               2.0f);
        for (i = 0; i < num_debris; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, atat->radius / 2.0f, 160, 0, 0);
            debris_pos.x += pos.x;
            debris_pos.y += pos.y;
            debris_pos.z += pos.z;
            sfx_holger_ScaleRandom(&debris_vel, 1.5f, 3.0f);
            life = (float)(RANDOM_UP_TO(0.3f) + 0.3f);
            size = (float)(RANDOM_UP_TO(2.5f) + 2.0f);
            rate = (float)(RANDOM_UP_TO(8.0f) + 15.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        shadows_CreateMark(&point, 38.4f * atat->scale, 64.0f * atat->scale, SHADOW_TYPE_MARK);
        object_GetPoint(atat->inst, "sh", 0, &point, NULL, 0);
        shadows_CreateMark(&point, 30.0f * atat->scale, 35.0f * atat->scale, SHADOW_TYPE_MARK);
        break;

    case 1:
        object_GetPoint(atat->inst, "sh", 0, &point, NULL, 0);
        pos = point.pos;
        blast_scale = atat->scale * 23.71073f;
        atat_PlayExplosionSound(atat);
        pos.y -= 0.5f;
        explosions_CreateExplosion(&pos, blast_scale * 3.0f);
        sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, NULL, NULL, 0.4f * blast_scale, 0.7f * blast_scale, 1.0f, 1.0f);
        sfx_jens_CreateSmoke(&point.pos, NODE_NIL, 2.0f, 1.0f * blast_scale, 0.8f, 0.6f);
        for (i = 0; i < 12; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, atat->radius / 8.0f, 160, 0, 0);
            debris_pos.x += pos.x;
            debris_pos.y += pos.y;
            debris_pos.z += pos.z;
            sfx_holger_ScaleRandom(&debris_vel, 1.5f, 3.0f);
            life = (float)(RANDOM_UP_TO(0.2f) + 0.3f);
            size = (float)(RANDOM_UP_TO(1.5f) + 1.0f);
            rate = (float)(RANDOM_UP_TO(5.0f) + 12.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        weapons_CreateExplosionLight(&atat->common.pos);
        shadows_CreateMark(&point, 30.0f * atat->scale, 35.0f * atat->scale, SHADOW_TYPE_MARK);
        atat->l3dParam->Flags |= L3D_ATAT_HEADLESS;
        break;
    }
}

/* Plays the sound of an explosion at the AT-AT. */
void __cdecl atat_PlayExplosionSound(ATAT_OBJECT_VARS *atat)
{
    sndAddEmitter(NULL, &atat->common.pos.x, &atat->common.vel.x, 24.0f, 0.6f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
}

/* Throws up six clouds of dust, or of spray, from the ground around the body: three along each of the two
   sides of the model's box that run along its direction; the box is scaled by 0.7 and moved to have the point
   "sb" in the middle of its bottom. */
void __cdecl atat_CreateCrashDust(ATAT_OBJECT_VARS *atat)
{
    obj_common point;
    hal_vec3 corner;
    hal_vec3 side;   /* the box's edge across the AT-AT */
    hal_vec3 length; /* the one along its direction */
    hal_vec3 pos;
    int i;

    object_GetPoint(atat->inst, "sb", 0, &point, NULL, 0);
    /* the corner it gives is not used */
    sfx_jens_GetObjectBoxFace(atat->ai->Common_MyID, &corner, &side, &length, 0.7f);
    corner.x = point.pos.x - side.x / 2.0f - length.x / 2.0f;
    corner.y = point.pos.y - side.y / 2.0f - length.y / 2.0f;
    corner.z = point.pos.z - side.z / 2.0f - length.z / 2.0f;
    for (i = 0; i < 3; i++) {
        pos.x = corner.x + length.x / 2.0f * (float)i;
        pos.z = corner.z + length.z / 2.0f * (float)i;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        atat_CreateDustEmitter(&pos);
        pos.x = corner.x + side.x + length.x / 2.0f * (float)i;
        pos.z = corner.z + side.z + length.z / 2.0f * (float)i;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        atat_CreateDustEmitter(&pos);
    }
}

/* Creates an emitter at pos of eight sprites that rise and grow from 1.5 to 2.25 in the 1.5 seconds each
   lives: spray where the ground at pos is liquid, else dust. */
void __cdecl atat_CreateDustEmitter(hal_vec3 *pos)
{
    float start_size;
    float end_size;
    particle_desc desc;

    start_size = 1.5f;
    end_size = 2.25f;
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -2.0f;
    desc.velocity.z = 0.0f;
    desc.speed_random = 0.0f;
    desc.dir.x = 0.0f;
    desc.dir.y = 0.0f;
    desc.dir.z = 1.0f;
    desc.side.x = 1.0f;
    desc.side.y = 0.0f;
    desc.side.z = 0.0f;
    desc.radius = 0.1f;
    desc.spread_dir = 0;
    desc.spread_side = 0;
    desc.rate = 16.0f;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 1.5f;
    desc.life_random = 0.0f;
    desc.drag = 0.8f;
    desc.field_0x58 = 1.0f;
    desc.field_0x5c = 0.0f;
    desc.frames = &particle_mats[14];
    desc.num_frames = 1;
    desc.colors = hmap_IsLiquid(pos->x, pos->z, &hmap_reserved) ? explosions_water_colors : explosions_dust_colors;
    desc.num_colors = PARTICLE_RAMP_COLORS;
    desc.start_size = (ushort)(int)(256.0f * start_size);
    desc.end_size = (ushort)(int)(256.0f * end_size);
    desc.count = 8;
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT;
    particle_CreateEmitter(&desc);
}
