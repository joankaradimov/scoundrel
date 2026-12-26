#include "rs3d_decls.h"

/* attackcraft.c: the armed boats of a level, the assault boat and the waveskimmer, for either side, handled
   as one kind of object. A boat follows the spline of its level record, if that names one, bobs, leaves a
   wake, and turns its two guns toward the target its AI has found. The names of the guns' parts, their
   limits and the shots are in tables with an entry per type; the fire functions, the wake and the explosion
   are chosen by boat_type in the code. A boat without health left blows up in the next update. */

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
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4
#endif
#ifndef MOVE_FLAG_ALIGN_TO_GROUND
#define MOVE_FLAG_ALIGN_TO_GROUND 0x10
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef L3D_TYPE_ASSAULT_BOAT
#define L3D_TYPE_ASSAULT_BOAT 0x3e /* l3d_acraft.BaseType */
#endif
#ifndef L3D_TYPE_WAVESKIMMER
#define L3D_TYPE_WAVESKIMMER 0x40
#endif
#ifndef ACRAFT_ASSAULT_BOAT
#define ACRAFT_ASSAULT_BOAT 0 /* ACRAFT_OBJECT_VARS.boat_type */
#endif
#ifndef ACRAFT_WAVESKIMMER
#define ACRAFT_WAVESKIMMER 1
#endif
#ifndef ACRAFT_GUNS
#define ACRAFT_GUNS 2
#endif
#ifndef ACRAFT_STATE_START
#define ACRAFT_STATE_START 0 /* until the first update */
#endif
#ifndef ACRAFT_STATE_ACTIVE
#define ACRAFT_STATE_ACTIVE 1
#endif
#ifndef ACRAFT_STATE_DESTROYED
#define ACRAFT_STATE_DESTROYED 2 /* the next update blows it up and deletes it */
#endif
#ifndef ACRAFT_GUN_RANGE
#define ACRAFT_GUN_RANGE 15.0f
#endif
#ifndef ACRAFT_WAKE_INTERVAL
#define ACRAFT_WAKE_INTERVAL 0.1f /* seconds between two pieces of the wake */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_BLASTER
#define FX_BLASTER 0x1d /* the light guns: of the attack craft, the probe droid, the troopers and others */
#endif
#ifndef FX_VEHICLE_ENGINE
#define FX_VEHICLE_ENGINE 0x4c /* of the attack craft and the convoy's vehicles */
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

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef PI
#define PI 3.1415927f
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

/* kinds of sfx_holger_CreateShock */
#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000 /* full size at half its time, then down to nothing */
#endif

/* the sound of an attack craft's explosion */
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 33 /* of the walkers, the vehicles and the TIEs */
#endif

/* RecoilTime at which the gun is all the way back; at 1 it is in place again */
#ifndef RECOIL_BACK_TIME
#define RECOIL_BACK_TIME 0.2f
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

/* The message handler of the attack boats, the assault boat and the waveskimmer; obj has to be
   one with OBJ_UMEM_OWN, whose memory message_DeleteObject frees. It always returns 1.
   - MSG_NEW: allocates the craft's variables and sets the craft up from its level record data, an
     l3d_acraft, whose address it keeps. A record that names a spline ("-" is none) puts the craft on it
     and starts the engine's sound.
   - MSG_DELETE: gives back what the craft holds, and its level record.
   - MSG_UPDATE: moves the craft, aims and fires its guns and leaves a wake. A craft that MSG_DAMAGE has
     destroyed explodes and is deleted instead. One whose record has OnMapGrid is deleted too when it has
     been out of range for more than MAX_UPDATES_OUT_OF_RANGE updates in a row, and any craft whose AI has
     its Remove flag set.
   - MSG_DRAW: draws the model, its glows and its shadow, and moves the engine's sound to the craft.
   - MSG_DAMAGE: takes the damage off the health, if there is any left, and deletes the shot in any case.
     With none left the craft stops being a target, and the flag and counters of its DestroyEvent change.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   - MSG_AI_EVENT: waits, changes the speed, or changes sides if the craft has health left.
   Any other message does nothing. */
int __cdecl attackcraft_Handler(message_obj *obj, ushort msg, void *data)
{
    ACRAFT_OBJECT_VARS *acraft;

    acraft = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_acraft *l3dParam;
        char *model_name;
        float inv_scale;
        int gun;
        char *spline_name;
        l3d_spline *Spline;

        l3dParam = data;
        model_name = NULL;
        obj->data = gsys_malloc(sizeof(ACRAFT_OBJECT_VARS), 0);
        acraft = obj->data;
        acraft->l3dParam = l3dParam;
        switch (l3dParam->BaseType) {
        case L3D_TYPE_ASSAULT_BOAT:
            acraft->boat_type = ACRAFT_ASSAULT_BOAT;
            model_name = "assault_boat";
            break;
        case L3D_TYPE_WAVESKIMMER:
            acraft->boat_type = ACRAFT_WAVESKIMMER;
            model_name = "waveskimmer";
            break;
        default:
            _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\AttackCraft.c", 990);
            break;
        }
        acraft->inst = object_CreateInstance(model_name);
        if (acraft->inst == NULL) {
            _assert("acraft->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\AttackCraft.c", 1002);
        }
        acraft->inst->lod_dists =
            acraft->inst->obj->mesh_lists[2] != NULL ? attackcraft_lod_dists_3 : attackcraft_lod_dists_2;

        acraft->common.pos.x = l3dParam->position.x;
        acraft->common.pos.y = l3dParam->position.y;
        acraft->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&acraft->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        acraft->common.vel.x = acraft->common.vel.y = acraft->common.vel.z = 0.0f;
        inv_scale = 1.0f / acraft->inst->obj->scale;
        acraft->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&acraft->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&acraft->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&acraft->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&acraft->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&acraft->inst->parts[0].matrix, acraft->common.pos.x, acraft->common.pos.y,
                          acraft->common.pos.z);
        acraft->radius = acraft->inst->obj->radius * acraft->scale;
        obj->common = &acraft->common;
        obj->inst = acraft->inst;

        acraft->OutOfRangeCount = 0;
        acraft->BobPhase = RANDOM_PLUS_MINUS(0.999f);
        acraft->BobSpeed = 1.0f;
        acraft->WakeTimer = 0.0f;
        for (gun = 0; gun < ACRAFT_GUNS; gun++) {
            if (attackcraft_gun_types[acraft->boat_type].TopName[gun] != NULL) {
                acraft->turret_tn[gun] =
                    object_FindTNode(acraft->inst, attackcraft_gun_types[acraft->boat_type].TopName[gun],
                                     &acraft->turret_node[gun]);
            } else {
                acraft->turret_tn[gun] = NULL;
            }
            if (attackcraft_gun_types[acraft->boat_type].BarrelName[gun] != NULL) {
                acraft->barrel_tn[gun] =
                    object_FindTNode(acraft->inst, attackcraft_gun_types[acraft->boat_type].BarrelName[gun],
                                     &acraft->barrel_node[gun]);
            } else {
                acraft->barrel_tn[gun] = NULL;
            }
            if (attackcraft_gun_types[acraft->boat_type].RohrName[gun] != NULL) {
                acraft->gun_tn[gun] =
                    object_FindTNode(acraft->inst, attackcraft_gun_types[acraft->boat_type].RohrName[gun],
                                     &acraft->gun_node[gun]);
            } else {
                acraft->gun_tn[gun] = NULL;
            }
        }

        acraft->HitGroupNode = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        acraft->RadarGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
        acraft->SideGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dParam->Class5Target != 0) {
            acraft->Class5GroupNode = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            acraft->Class5GroupNode = NODE_NIL;
        }
        ai_sys_Create(&acraft->ai, 0, obj, attackcraft_InitAI, NULL);

        acraft->snd_on = false;
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') {
            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\AttackCraft.c", 1070);
            }
            ai_movement_StartSpline(acraft->ai, Spline, acraft->MoveSpeed, acraft->l3dParam->SplineStartTime,
                                    acraft->l3dParam->SplineOffset, acraft->l3dParam->SplineOffsetAngle, 0.0f);
            ai_movement_SetFlags(acraft->ai, MOVE_FLAG_ON_GROUND | MOVE_FLAG_ALIGN_TO_GROUND, 0);
            ai_movement_SwapHeight(acraft->ai, acraft->l3dParam->SplineHeight);
            attackcraft_StartEngineSound(acraft);
        }

        /* note: attackcraft_shadow_types is all zero in the file and nothing writes it, so neither craft
           gets a shadow */
        if (attackcraft_shadow_types[acraft->boat_type].fade_dist != 0.0f) {
            acraft->shadow = shadows_Create(attackcraft_shadow_types[acraft->boat_type].size_x * acraft->scale,
                                            attackcraft_shadow_types[acraft->boat_type].size_z * acraft->scale,
                                            attackcraft_shadow_types[acraft->boat_type].type);
            acraft->shadow->fade_dist = attackcraft_shadow_types[acraft->boat_type].fade_dist;
            acraft->shadow->dir_offset = attackcraft_shadow_types[acraft->boat_type].dir_offset * acraft->scale;
            acraft->shadow->light_shift = attackcraft_shadow_types[acraft->boat_type].light_shift;
            acraft->shadow->opacity = attackcraft_shadow_types[acraft->boat_type].opacity;
        } else {
            acraft->shadow = NULL;
        }
        sfx_holger_InitGlows(&acraft->glow, acraft->inst);
        break;
    }

    case MSG_DELETE: {
        l3d_acraft *l3dParam;
        int health;

        attackcraft_StopEngineSound(acraft);
        if (acraft->shadow != NULL) {
            gsys_free(acraft->shadow);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = acraft->l3dParam;
        health = ai_GetHealth(acraft->ai);
        ai_ReleaseL3DParam(acraft->ai, health <= 0, (l3d_object *)l3dParam, false, &l3dParam->DestroyEvent);
        ai_sys_Destroy(&acraft->ai);
        sfx_holger_FreeGlows(&acraft->glow, acraft->inst);
        object_FreeInstance(acraft->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        attackcraft_UpdateRecoil(acraft, dt * 4.0f);
        switch (acraft->State) {
        case ACRAFT_STATE_START:
            acraft->State = ACRAFT_STATE_ACTIVE;
            /* fall through */
        case ACRAFT_STATE_ACTIVE: {
            hal_vec3 spray_offset;
            hal_matrix mtx;
            obj_common wake_pos1;
            obj_common wake_pos2;

            trigger_UpdateSpheres(&acraft->common, dt, acraft->l3dParam->Spheres);
            ai_movement_Update(acraft->ai, dt);
            attackcraft_UpdateBob(acraft, dt);
            attackcraft_UpdateTurretNodes(acraft, dt);
            switch (acraft->boat_type) {
            case ACRAFT_ASSAULT_BOAT:
                ai_UpdateTarget(acraft->ai, acraft->l3dParam->TargetClass, acraft->l3dParam->TargetClass2, dt);
                attackcraft_AimTurrets(acraft, dt);
                attackcraft_UpdateGuns(acraft, dt);
                acraft->WakeTimer -= dt;
                if (acraft->WakeTimer <= 0.0f) {
                    /* note: for game_level 3 the program has an interval of 0.2 here too, behind a test that
                       is never true */
                    acraft->WakeTimer = ACRAFT_WAKE_INTERVAL;
                    spray_offset.x = 0.0f;
                    spray_offset.y = 0.0f;
                    spray_offset.z = acraft->scale / 0.05f * -0.7f;
                    sfx_jens_CreateWake(obj->id, &acraft->common, acraft->scale / 0.05f * 0.5f, 8.0f, 50.0f, 1.0f,
                                        0.6f, &spray_offset, acraft->scale / 0.05f * 0.8f);
                }
                break;
            case ACRAFT_WAVESKIMMER:
                ai_UpdateTarget(acraft->ai, acraft->l3dParam->TargetClass, acraft->l3dParam->TargetClass2, dt);
                attackcraft_AimTurrets(acraft, dt);
                attackcraft_UpdateGuns(acraft, dt);
                acraft->WakeTimer -= dt;
                if (acraft->WakeTimer <= 0.0f) {
                    acraft->WakeTimer = ACRAFT_WAKE_INTERVAL;
                    /* a wake at each of the model's two points */
                    object_GetPoint(acraft->inst, "wk1", 0, &wake_pos1, &mtx, 0);
                    object_GetPoint(acraft->inst, "wk1", 1, &wake_pos2, &mtx, 1);
                    wake_pos1.vel = acraft->common.vel;
                    wake_pos2.vel = acraft->common.vel;
                    wake_pos1.pos.y -= 0.1f;
                    wake_pos2.pos.y -= 0.1f;
                    spray_offset.x = acraft->scale / 0.0375f * -1.52f;
                    spray_offset.y = -0.1f;
                    spray_offset.z = acraft->scale / 0.0375f * -0.8f;
                    sfx_jens_CreateWake(obj->id, &wake_pos1, acraft->scale / 0.0375f * 0.35f, 12.0f, 50.0f, 1.0f,
                                        0.6f, &spray_offset, acraft->scale / 0.0375f * 0.8f);
                    spray_offset.x = acraft->scale / 0.0375f * 1.52f;
                    spray_offset.y = -0.1f;
                    spray_offset.z = acraft->scale / 0.0375f * -0.8f;
                    sfx_jens_CreateWake(obj->id, &wake_pos2, acraft->scale / 0.0375f * 0.35f, 12.0f, 50.0f, 1.0f,
                                        0.6f, &spray_offset, acraft->scale / 0.0375f * 0.8f);
                }
                break;
            }
            break;
        }
        case ACRAFT_STATE_DESTROYED:
            attackcraft_Explode(acraft);
            message_DeleteObject(obj->id);
            return 1;
        }

        if (acraft->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&acraft->common) != 0) {
            acraft->OutOfRangeCount = 0;
        } else {
            acraft->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (acraft->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(acraft->ai);
        if (acraft->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&acraft->glow, acraft->inst, *(float *)data);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (acraft->snd_on) {
            sndUpdateEmitter(&acraft->loop_snd, &acraft->common.pos.x, &acraft->common.vel.x, acraft->snd_vol);
        }
        if (object_DrawInstance(draw->view, acraft->inst, &acraft->common.pos, acraft->radius) != 0 &&
            acraft->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&acraft->glow, acraft->inst, draw);
        }
        if (acraft->shadow != NULL) {
            shadows_Draw(draw->lists[1], draw->view, &acraft->common, acraft->shadow);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(acraft->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            attackcraft_PlayHitSound(acraft);
            if (ai_GetSide(acraft->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(acraft->ai, hit->Damage) <= 0) {
                acraft->State = ACRAFT_STATE_DESTROYED;
                message_LeaveGroup(acraft->HitGroupNode, obj);
                if (acraft->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(acraft->Class5GroupNode, obj);
                }
                worldobjects_SetFlagAndModCounters(
                    acraft->l3dParam->DestroyEvent.SetFlag, acraft->l3dParam->DestroyEvent.SetFlag_to,
                    acraft->l3dParam->DestroyEvent.ModCount, acraft->l3dParam->DestroyEvent.ModAmount,
                    acraft->l3dParam->DestroyEvent_ModCount2, acraft->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(acraft->ai);
                ai_MakeUntargetable(obj);
                attackcraft_StopEngineSound(acraft);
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
            ai_movement_SetWait(acraft->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;
        case AI_EVENT_CHANGE_SPEED:
            ai_movement_SetSpeed(acraft->ai, event->Kind.SetSpeed.Speed, event->Kind.SetSpeed.MinSpeed,
                                 event->Kind.SetSpeed.Time, event->Kind.SetSpeed.Relative);
            break;
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(acraft->ai) > 0) {
                message_LeaveGroup(acraft->RadarGroupNode, obj);
                acraft->RadarGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(acraft->SideGroupNode, obj);
                acraft->SideGroupNode = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (acraft->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(acraft->Class5GroupNode, obj);
                    if (acraft->l3dParam->Class5Target != 0) {
                        acraft->Class5GroupNode = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(acraft->ai, event->Kind.Data[0]);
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

/* Sets up the AI that ai_sys_Create has made for an attack craft, from the craft's level record and
   boat_type, which have to be set: state, guns at rest, speed, health, side, targeting, and the fire
   functions: one for each of the assault boat's two guns, and a single one, as gun 0, for both guns of the
   waveskimmer. vars and data are not read. */
void __cdecl attackcraft_InitAI(message_obj *obj, void *vars, void *data)
{
    ACRAFT_OBJECT_VARS *acraft;
    l3d_acraft *l3dParam;
    int gun;

    acraft = obj->data;
    l3dParam = acraft->l3dParam;
    acraft->State = ACRAFT_STATE_START;
    for (gun = 0; gun < ACRAFT_GUNS; gun++) {
        acraft->GunYaw[gun] = 0.0f;
        acraft->GunPitch[gun] = 0.0f;
        acraft->RecoilTime[gun] = 1.0f;
        acraft->RecoilAmount[gun] = 0.0f;
    }
    acraft->field_0x9b = 0;
    acraft->MoveSpeed = acraft->l3dParam->SplineSpeed;
    if (!(acraft->MoveSpeed > 0.0f)) {
        _assert("acraft->MoveSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\AttackCraft.c", 241);
    }
    ai_SetupHealth(acraft->ai, acraft->l3dParam->Health, acraft->l3dParam);
    ai_SetSide(acraft->ai, acraft->l3dParam->Side);
    acraft->TrackingSpeed = acraft->l3dParam->TrackingSpeed[game_difficulty];
    if (!(acraft->TrackingSpeed > 0.0f)) {
        _assert("acraft->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\AttackCraft.c", 247);
    }
    ai_SetupTargeting(acraft->ai, acraft->l3dParam->ViewAngle[game_difficulty],
                      acraft->l3dParam->ViewRange[game_difficulty], acraft->l3dParam->FireAngle[game_difficulty],
                      acraft->l3dParam->FireRange[game_difficulty]);
    switch (acraft->boat_type) {
    case ACRAFT_ASSAULT_BOAT:
        ai_SetupGun(acraft->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    attackcraft_FireAssaultBoatGunA, 0, attackcraft_shot_types[acraft->boat_type].ShotSpeed[0],
                    ACRAFT_GUN_RANGE, 0.0f);
        ai_SetupGun(acraft->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    attackcraft_FireAssaultBoatGunB, 1, attackcraft_shot_types[acraft->boat_type].ShotSpeed[1],
                    ACRAFT_GUN_RANGE, 0.0f);
        break;
    case ACRAFT_WAVESKIMMER:
        ai_SetupGun(acraft->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    attackcraft_FireWaveskimmerGun, 0, attackcraft_shot_types[acraft->boat_type].ShotSpeed[0],
                    ACRAFT_GUN_RANGE, 0.0f);
        break;
    }
}

/* Plays the sound of a hit at the craft. */
void __cdecl attackcraft_PlayHitSound(ACRAFT_OBJECT_VARS *acraft)
{
    switch (acraft->boat_type) {
    case ACRAFT_ASSAULT_BOAT:
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 20.0f, 0.5f, 0, FX_ARMOR_HIT, 125, 80);
        break;
    case ACRAFT_WAVESKIMMER:
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 24.0f, 0.4f, 0, FX_ARMOR_HIT, 125, 80);
        break;
    }
}

/* Starts the sound of the craft's engine, the same for both craft, and marks it as on. It does not test
   whether the sound is on already. */
void __cdecl attackcraft_StartEngineSound(ACRAFT_OBJECT_VARS *acraft)
{
    switch (acraft->boat_type) {
    case ACRAFT_ASSAULT_BOAT:
        acraft->snd_on = true;
        acraft->snd_vol = 120;
        sndAddEmitterEx(&acraft->loop_snd, &acraft->common.pos.x, &acraft->common.vel.x, 8.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_VEHICLE_ENGINE, 1, 120, 0);
        break;
    case ACRAFT_WAVESKIMMER:
        acraft->snd_on = true;
        acraft->snd_vol = 120;
        sndAddEmitterEx(&acraft->loop_snd, &acraft->common.pos.x, &acraft->common.vel.x, 8.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_VEHICLE_ENGINE, 1, 120, 0);
        break;
    }
}

/* Stops the sound of the craft's engine, if it is on. */
void __cdecl attackcraft_StopEngineSound(ACRAFT_OBJECT_VARS *acraft)
{
    if (acraft->snd_on == true) {
        acraft->snd_on = false;
        sndRemoveEmitter(&acraft->loop_snd);
    }
}

/* The fire function of the assault boat's gun 0: fires a laser from each of the model's two points "b_c"
   and starts the gun's recoil, but only when both have a clear line of fire. Where the level record has a
   MaxTurn for the difficulty, each shot is first turned toward the target by up to that many degrees; the
   AI has to have a target then. shot is not read. Returns 0: the gun stays in use. */
int __cdecl attackcraft_FireAssaultBoatGunA(message_obj *obj, int shot)
{
    ACRAFT_OBJECT_VARS *acraft;
    obj_common muzzle1;
    obj_common muzzle2;
    hal_matrix mtx;
    float max_turn;
    float block_dist1;
    float block_dist2;

    acraft = obj->data;
    object_GetPoint(acraft->inst, "b_c", 0, &muzzle1, &mtx, 0);
    object_GetPoint(acraft->inst, "b_c", 1, &muzzle2, &mtx, 1);
    max_turn = acraft->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(acraft->ai, &muzzle1, attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], max_turn);
        ai_TurnToTarget(acraft->ai, &muzzle2, attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], max_turn);
    }
    if (ai_IsLineOfFireClear(acraft->ai, &muzzle1, 0, &block_dist1) == true &&
        ai_IsLineOfFireClear(acraft->ai, &muzzle2, 0, &block_dist2) == true) {
        acraft->RecoilTime[0] = 0.0f;
        ai_FireWeapon(acraft->ai, 2, &muzzle1, &attackcraft_shot_types[acraft->boat_type].ShotScale[0], 1,
                      attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], block_dist1);
        ai_FireWeapon(acraft->ai, 2, &muzzle2, &attackcraft_shot_types[acraft->boat_type].ShotScale[0], 0,
                      attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], block_dist2);
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 14.0f, 0.1f, 0, FX_BLASTER, 120, 40);
    }
    return 0;
}

/* The fire function of the assault boat's gun 1: fires a laser from the model's point "a" and starts the
   gun's recoil, if the line of fire is clear. The level record's MaxTurn, shot and the result are as for
   attackcraft_FireAssaultBoatGunA. */
int __cdecl attackcraft_FireAssaultBoatGunB(message_obj *obj, int shot)
{
    ACRAFT_OBJECT_VARS *acraft;
    obj_common muzzle;
    float max_turn;
    float block_dist;

    acraft = obj->data;
    object_GetPoint(acraft->inst, "a", 0, &muzzle, NULL, 0);
    max_turn = acraft->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(acraft->ai, &muzzle, attackcraft_shot_types[acraft->boat_type].ShotSpeed[1], max_turn);
    }
    if (ai_IsLineOfFireClear(acraft->ai, &muzzle, 1, &block_dist) == true) {
        acraft->RecoilTime[1] = 0.0f;
        ai_FireWeapon(acraft->ai, 2, &muzzle, &attackcraft_shot_types[acraft->boat_type].ShotScale[1], 1,
                      attackcraft_shot_types[acraft->boat_type].ShotSpeed[1], block_dist);
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 14.0f, 0.1f, 0, FX_BLASTER, 120, 40);
    }
    return 0;
}

/* The fire function of the waveskimmer, whose two guns fire together: a laser from each of the model's
   points "a" and "b", with the recoil of both guns, but only when both have a clear line of fire. The level
   record's MaxTurn, shot and the result are as for attackcraft_FireAssaultBoatGunA. */
int __cdecl attackcraft_FireWaveskimmerGun(message_obj *obj, int shot)
{
    ACRAFT_OBJECT_VARS *acraft;
    obj_common muzzle1;
    obj_common muzzle2;
    float max_turn;
    float block_dist1;
    float block_dist2;

    acraft = obj->data;
    object_GetPoint(acraft->inst, "a", 0, &muzzle1, NULL, 0);
    object_GetPoint(acraft->inst, "b", 0, &muzzle2, NULL, 0);
    max_turn = acraft->l3dParam->MaxTurn[game_difficulty];
    if (max_turn != 0.0f) {
        ai_TurnToTarget(acraft->ai, &muzzle1, attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], max_turn);
        ai_TurnToTarget(acraft->ai, &muzzle2, attackcraft_shot_types[acraft->boat_type].ShotSpeed[1], max_turn);
    }
    if (ai_IsLineOfFireClear(acraft->ai, &muzzle1, 0, &block_dist1) == true &&
        ai_IsLineOfFireClear(acraft->ai, &muzzle2, 0, &block_dist2) == true) {
        acraft->RecoilTime[0] = 0.0f;
        acraft->RecoilTime[1] = 0.0f;
        ai_FireWeapon(acraft->ai, 2, &muzzle1, &attackcraft_shot_types[acraft->boat_type].ShotScale[0], 1,
                      attackcraft_shot_types[acraft->boat_type].ShotSpeed[0], block_dist1);
        ai_FireWeapon(acraft->ai, 2, &muzzle2, &attackcraft_shot_types[acraft->boat_type].ShotScale[1], 0,
                      attackcraft_shot_types[acraft->boat_type].ShotSpeed[1], block_dist2);
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 14.0f, 0.1f, 0, FX_BLASTER, 110, 40);
    }
    return 0;
}

/* Moves both guns on by dt seconds, each only while the craft has a target that is in the fire cone about
   the gun's direction. The waveskimmer's gun 1 has no fire function, and its turn does nothing. */
void __cdecl attackcraft_UpdateGuns(ACRAFT_OBJECT_VARS *acraft, float dt)
{
    int gun;
    obj_common saved;
    hal_matrix gun_rot;
    bool target_in_cone;

    for (gun = 0; gun < ACRAFT_GUNS; gun++) {
        if (ai_HasTarget(acraft->ai) == true) {
            /* the AI tests its cone along dir, so the craft takes the gun's direction until the gun is done */
            saved = acraft->common;
            hal_mtx_SetRotateX(&gun_rot,
                               acraft->GunPitch[gun] + attackcraft_gun_types[acraft->boat_type].BaseAngle[gun]);
            hal_mtx_RotateY(&gun_rot, acraft->GunYaw[gun]);
            hal_mtx_TransformPoint(&gun_rot, &saved.dir, &acraft->common.dir);
            hal_mtx_TransformPoint(&gun_rot, &saved.down, &acraft->common.down);
            switch (acraft->boat_type) {
            case ACRAFT_ASSAULT_BOAT:
            case ACRAFT_WAVESKIMMER:
                target_in_cone = ai_IsTargetInFireCone(acraft->ai);
                break;
            default:
                acraft->common = saved;
                continue;
            }
            if (target_in_cone == true) {
                switch (gun) {
                case 0:
                    ai_UpdateGun(acraft->ai, dt, 0, 0);
                    break;
                case 1:
                    ai_UpdateGun(acraft->ai, dt, 0, 1);
                    break;
                }
            }
            acraft->common = saved;
        }
    }
}

/* Turns each of the boat's two guns by at most 30 * TrackingSpeed * dt degrees. While the AI has a
   target in its view cone, the gun turns toward where the target will be when a shot gets there, and
   its angles are then held within the limits of attackcraft_gun_types; else it turns back to yaw 0
   and pitch 0. The view cone of an assault boat's second gun, which points astern, is taken to the
   boat's rear. */
void __cdecl attackcraft_AimTurrets(ACRAFT_OBJECT_VARS *acraft, float dt)
{
    int gun;
    hal_matrix inv_mtx;
    hal_matrix mtx;
    bool target_in_view;

    for (gun = 0; gun < ACRAFT_GUNS; gun++) {
        obj_common_MakeMatrix(&mtx, &acraft->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);

        switch (acraft->boat_type) {
        default:
            target_in_view = ai_HasTarget(acraft->ai) == true && ai_IsTargetInView(acraft->ai) == true;
            break;
        case ACRAFT_ASSAULT_BOAT:
            switch (gun) {
            case 0:
                target_in_view = ai_HasTarget(acraft->ai) == true && ai_IsTargetInView(acraft->ai) == true;
                break;
            case 1: {
                hal_vec3 saved_dir;

                /* the AI tests its cone along dir, which is turned around for the calls */
                saved_dir = acraft->common.dir;
                acraft->common.dir.x *= -1.0f;
                acraft->common.dir.y *= -1.0f;
                acraft->common.dir.z *= -1.0f;
                target_in_view = ai_HasTarget(acraft->ai) == true && ai_IsTargetInView(acraft->ai) == true;
                acraft->common.dir = saved_dir;
                break;
            }
            default:
                continue;
            }
            break;
        }

        if (target_in_view == true) {
            float angle;
            hal_vec3 lead_pos;
            obj_common target_buf;
            obj_common *target;
            hal_vec3 aim_dir;    /* first the target's place seen from the gun */
            hal_vec3 target_dir; /* then the gun's new direction */

            target = ai_GetTargetCommon(acraft->ai, &target_buf);
            ai_LeadTarget(&acraft->common, target, attackcraft_shot_types[acraft->boat_type].ShotSpeed[gun],
                          &lead_pos);

            /* the direction from the gun to the target, in the boat's own space; GunOffset leads from the
               gun to the boat's origin */
            hal_mtx_TransformPoint(&inv_mtx, &lead_pos, &aim_dir);
            aim_dir.x += attackcraft_gun_types[acraft->boat_type].GunOffset[gun][0] * acraft->scale;
            aim_dir.y += attackcraft_gun_types[acraft->boat_type].GunOffset[gun][1] * acraft->scale;
            aim_dir.z += attackcraft_gun_types[acraft->boat_type].GunOffset[gun][2] * acraft->scale;
            hal_vec_NormalizeCopy(&target_dir, &aim_dir);

            /* the direction the gun has now */
            hal_mtx_SetRotateX(&mtx, acraft->GunPitch[gun] + attackcraft_gun_types[acraft->boat_type].BaseAngle[gun]);
            hal_mtx_RotateY(&mtx, acraft->GunYaw[gun]);
            hal_mtx_TransformPoint(&mtx, &attackcraft_forward, &aim_dir);

            angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                hal_quat rot;
                hal_vec3 axis; /* then the new direction, for each of the two angles */

                if (dt * 30.0f * acraft->TrackingSpeed < angle) {
                    angle = dt * 30.0f * acraft->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &aim_dir, &target_dir);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &aim_dir, &target_dir);

                axis.x = target_dir.x;
                axis.y = 0.0f;
                axis.z = target_dir.z;
                angle = attackcraft_GetYaw(&attackcraft_forward, &axis);
                hal_mtx_SetRotateY(&mtx, -angle + attackcraft_gun_types[acraft->boat_type].BaseAngle[gun]);
                hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
                axis.x = 0.0f;
                acraft->GunYaw[gun] = angle + attackcraft_gun_types[acraft->boat_type].BaseAngle[gun];
                acraft->GunPitch[gun] = attackcraft_GetPitch(&attackcraft_forward, &axis) +
                                        attackcraft_gun_types[acraft->boat_type].BaseAngle[gun];

                if (attackcraft_gun_types[acraft->boat_type].BaseAngle[gun] == 0.0f) {
                    if (acraft->GunYaw[gun] > attackcraft_gun_types[acraft->boat_type].MaxYaw[gun]) {
                        acraft->GunYaw[gun] = attackcraft_gun_types[acraft->boat_type].MaxYaw[gun];
                    } else if (acraft->GunYaw[gun] < attackcraft_gun_types[acraft->boat_type].MinYaw[gun]) {
                        acraft->GunYaw[gun] = attackcraft_gun_types[acraft->boat_type].MinYaw[gun];
                    }
                    if (acraft->GunPitch[gun] > attackcraft_gun_types[acraft->boat_type].MaxPitch[gun]) {
                        acraft->GunPitch[gun] = attackcraft_gun_types[acraft->boat_type].MaxPitch[gun];
                    } else if (acraft->GunPitch[gun] < attackcraft_gun_types[acraft->boat_type].MinPitch[gun]) {
                        acraft->GunPitch[gun] = attackcraft_gun_types[acraft->boat_type].MinPitch[gun];
                    }
                } else {
                    /* the angles are from 0 to 360 here, and 360 less them is the turn the other way */
                    /* note: MinYaw is not used, MaxYaw limits both ways */
                    if (acraft->GunYaw[gun] > 180.0f) {
                        if (360.0f - acraft->GunYaw[gun] > attackcraft_gun_types[acraft->boat_type].MaxYaw[gun]) {
                            acraft->GunYaw[gun] = 360.0f - attackcraft_gun_types[acraft->boat_type].MaxYaw[gun];
                        }
                    } else if (acraft->GunYaw[gun] > attackcraft_gun_types[acraft->boat_type].MaxYaw[gun]) {
                        acraft->GunYaw[gun] = attackcraft_gun_types[acraft->boat_type].MaxYaw[gun];
                    }
                    if (acraft->GunPitch[gun] > 180.0f) {
                        if (360.0f - acraft->GunPitch[gun] > attackcraft_gun_types[acraft->boat_type].MaxPitch[gun]) {
                            acraft->GunPitch[gun] = 360.0f - attackcraft_gun_types[acraft->boat_type].MaxPitch[gun];
                        }
                    } else if (-acraft->GunPitch[gun] < attackcraft_gun_types[acraft->boat_type].MinPitch[gun]) {
                        acraft->GunPitch[gun] = -attackcraft_gun_types[acraft->boat_type].MinPitch[gun];
                    }
                }
            }
        } else {
            float angle;
            hal_vec3 cur_dir;
            hal_vec3 new_dir;
            hal_matrix rest_mtx;

            /* the gun's angles alone, without BaseAngle: at rest both are 0 */
            hal_mtx_SetRotateX(&rest_mtx, acraft->GunPitch[gun]);
            hal_mtx_RotateY(&rest_mtx, acraft->GunYaw[gun]);
            hal_mtx_TransformPoint(&rest_mtx, &attackcraft_forward, &cur_dir);
            angle = hal_Acos(hal_vec_Dot(&attackcraft_forward, &cur_dir)) * DEG_PER_RAD;
            if (angle > 0.001f) {
                hal_quat rot;
                hal_vec3 axis; /* then the new direction, for each of the two angles */

                if (dt * 30.0f * acraft->TrackingSpeed < angle) {
                    angle = dt * 30.0f * acraft->TrackingSpeed;
                }
                hal_vec_Cross(&axis, &cur_dir, &attackcraft_forward);
                hal_vec_Normalize(&axis);
                hal_quat_SetAxisAngle(&rot, &axis, angle);
                hal_quat_RotateVector(&rot, &cur_dir, &new_dir);

                axis.x = new_dir.x;
                axis.y = 0.0f;
                axis.z = new_dir.z;
                angle = attackcraft_GetYaw(&attackcraft_forward, &axis);
                hal_mtx_SetRotateY(&rest_mtx, -angle);
                hal_mtx_TransformPoint(&rest_mtx, &new_dir, &axis);
                axis.x = 0.0f;
                acraft->GunYaw[gun] = angle;
                acraft->GunPitch[gun] = attackcraft_GetPitch(&attackcraft_forward, &axis);
            }
        }
    }
}

/* Returns the angle in degrees between ref and dir, negative when the shorter turn from ref to dir,
   both taken without their y, has an axis with a negative y. note: the angle itself is that of the whole
   vectors. Neither may be of length 0. */
float __cdecl attackcraft_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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
    if (cross.y >= 0.0f) {
        return angle;
    }
    return -angle;
}

/* Returns the angle in degrees between ref and dir, negative when dir points down (its y is above 0).
   Neither may be of length 0. */
float __cdecl attackcraft_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float ref_len;
    float angle;

    dot = hal_vec_Dot(ref, dir);
    ref_len = hal_vec_Length(ref);
    angle = dot / (hal_vec_Length(dir) * ref_len);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    if (dir->y <= 0.0f) {
        return angle;
    }
    return -angle;
}

/* Moves on the recoil of both guns: RecoilTime runs by dt up to 1 and stays there, and RecoilAmount
   goes from 0 to 1 until RECOIL_BACK_TIME and back to 0 at the end. */
void __cdecl attackcraft_UpdateRecoil(ACRAFT_OBJECT_VARS *acraft, float dt)
{
    int gun;

    for (gun = 0; gun < ACRAFT_GUNS; gun++) {
        if (acraft->RecoilTime[gun] < 1.0f) {
            acraft->RecoilTime[gun] += dt;
            if (acraft->RecoilTime[gun] > 1.0f) {
                acraft->RecoilTime[gun] = 1.0f;
                acraft->RecoilAmount[gun] = 0.0f;
            } else if (acraft->RecoilTime[gun] < RECOIL_BACK_TIME) {
                acraft->RecoilAmount[gun] = acraft->RecoilTime[gun] * 5.0f;
            } else {
                acraft->RecoilAmount[gun] = 1.0f - (acraft->RecoilTime[gun] - RECOIL_BACK_TIME) * 1.25f;
            }
        }
    }
}

/* Sets the matrix of the model's first part from the boat's placement and scale and, while the boat has
   health left, those of its guns' parts: the turret turns by GunYaw, the barrel by GunPitch. The recoil
   shifts the part in gun_tn along its z, or the barrel where the gun has no such part. dt is not used. */
void __cdecl attackcraft_UpdateTurretNodes(ACRAFT_OBJECT_VARS *acraft, float dt)
{
    int gun;
    hal_matrix *mtx;
    hob_tnode *node;

    (void)dt;
    obj_common_MakeMatrix(&acraft->inst->parts[0].matrix, &acraft->common, acraft->scale);
    if (ai_GetHealth(acraft->ai) > 0) {
        for (gun = 0; gun < ACRAFT_GUNS; gun++) {
            if (acraft->turret_tn[gun] != NULL) {
                mtx = &acraft->turret_tn[gun]->matrix;
                node = acraft->turret_node[gun];
                TNODE_BEGIN_MATRIX(mtx, node);
                hal_mtx_RotateY(mtx, acraft->GunYaw[gun]);
                TNODE_END_MATRIX(mtx, node);
            }
            if (acraft->barrel_tn[gun] != NULL) {
                mtx = &acraft->barrel_tn[gun]->matrix;
                node = acraft->barrel_node[gun];
                TNODE_BEGIN_MATRIX(mtx, node);
                if (acraft->gun_tn[gun] == NULL) {
                    hal_mtx_Translate(mtx, 0.0f, 0.0f,
                                      -acraft->RecoilAmount[gun] *
                                          attackcraft_gun_types[acraft->boat_type].Recoil[gun]);
                }
                hal_mtx_RotateX(mtx, acraft->GunPitch[gun]);
                TNODE_END_MATRIX(mtx, node);
            }
            if (acraft->gun_tn[gun] != NULL) {
                mtx = &acraft->gun_tn[gun]->matrix;
                node = acraft->gun_node[gun];
                TNODE_BEGIN_MATRIX(mtx, node);
                hal_mtx_Translate(mtx, 0.0f, 0.0f,
                                  -acraft->RecoilAmount[gun] *
                                      attackcraft_gun_types[acraft->boat_type].Recoil[gun]);
                TNODE_END_MATRIX(mtx, node);
            }
        }
    }
}

/* Moves the boat along its own down axis, up and down by a phase of its own, not that of the water's
   waves: BobPhase runs from -1 to 1 by BobSpeed a second and starts over, and the sine of that turn,
   times a quarter of the level record's BobHeight, is added to the position. note: it is added whole on each call, however long dt is. */
void __cdecl attackcraft_UpdateBob(ACRAFT_OBJECT_VARS *acraft, float dt)
{
    hal_vec3 bob;
    hal_matrix orient;
    hal_vec3 delta;

    acraft->BobPhase = dt * acraft->BobSpeed + acraft->BobPhase;
    if (acraft->BobPhase > 1.0f) {
        acraft->BobPhase -= 2.0f;
    }
    obj_common_MakeMatrix(&orient, &acraft->common, 1.0f);
    orient.pos[0] = orient.pos[1] = orient.pos[2] = 0.0f;
    bob.x = bob.z = 0.0f;
    bob.y = (float)(sin(acraft->BobPhase * PI) * acraft->l3dParam->BobHeight * 0.25);
    bob.y *= ai_movement_GetBobScale(acraft->ai, dt); /* not in the original */
    hal_mtx_TransformPoint(&orient, &bob, &delta);
    acraft->common.pos.x += delta.x;
    acraft->common.pos.y += delta.y;
    acraft->common.pos.z += delta.z;
}

/* Creates the effects of the boat's explosion: an explosion sprite, a light, the sound, 4 to 6 pieces
   of debris and a column of water. The waveskimmer has 10 to 14 pieces, larger ones, a larger column for
   its scale, and two shock waves too. The boat itself is left as it is. */
void __cdecl attackcraft_Explode(ACRAFT_OBJECT_VARS *acraft)
{
    hal_rgba color;
    float fx_scale;
    hal_vec3 debris_pos;
    hal_vec3 debris_vel;
    int count;
    int i;
    hal_vec3 center;
    float life;
    float size;
    float rate;

    color.r = 0xce;
    color.g = 0xfe;
    color.b = 0xfb;
    color.a = 0xff;
    switch (acraft->boat_type) {
    case ACRAFT_ASSAULT_BOAT:
        bound_GetWorldCenter(acraft->inst, &center);
        fx_scale = acraft->scale * 13.333f;
        explosions_CreateExplosion(&center, acraft->radius * 2.5f);
        weapons_CreateExplosionLight(&acraft->common.pos);
        attackcraft_PlayExplosionSound(acraft);
        count = rand() % 3 + 4;
        for (i = 0; i < count; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, acraft->radius / 2.0f, 60, 0, 0);
            debris_pos.x += center.x;
            debris_pos.y += center.y;
            debris_pos.z += center.z;
            sfx_holger_ScaleRandom(&debris_vel, 2.0f, 3.0f);
            life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
            size = (float)(fabs(RANDOM_PLUS_MINUS(1.0f)) + 1.0f);
            rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        sfx_jens_CreateWaterColumn(&acraft->common.pos, fx_scale * 1.5f, fx_scale * 2.5f, fx_scale * 3.0f,
                                   fx_scale * 6.0f, 1.0f);
        break;
    case ACRAFT_WAVESKIMMER:
        bound_GetWorldCenter(acraft->inst, &center);
        fx_scale = acraft->scale * 40.0f;
        explosions_CreateExplosion(&center, acraft->radius * 2.5f);
        weapons_CreateExplosionLight(&acraft->common.pos);
        attackcraft_PlayExplosionSound(acraft);
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &center, NULL, NULL, 0.75f * fx_scale,
                               1.2f * fx_scale, 1.0f, 0.6f);
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_BIG, &center, NULL, &color, 0.5f * fx_scale,
                               0.7f * fx_scale, 1.0f, 0.4f);
        count = rand() % 5 + 10;
        for (i = 0; i < count; i++) {
            sfx_holger_GetRandomDir(&debris_pos, &debris_vel, acraft->radius / 2.0f, 60, 0, 0);
            debris_pos.x += center.x;
            debris_pos.y += center.y;
            debris_pos.z += center.z;
            sfx_holger_ScaleRandom(&debris_vel, 2.0f, 3.0f);
            life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
            size = (float)(fabs(RANDOM_PLUS_MINUS(2.0f)) + 2.5f);
            rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
            sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
        }
        sfx_jens_CreateWaterColumn(&acraft->common.pos, fx_scale * 4.0f, fx_scale * 6.0f, fx_scale * 5.0f,
                                   fx_scale * 10.0f, 2.0f);
        break;
    }
}

/* Plays the explosion's sound once at the boat; the two types differ in the fifth argument alone. */
void __cdecl attackcraft_PlayExplosionSound(ACRAFT_OBJECT_VARS *acraft)
{
    switch (acraft->boat_type) {
    case ACRAFT_ASSAULT_BOAT:
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 24.0f, 0.5f, 0, FX_VEHICLE_EXPLOSION, 125,
                      80);
        break;
    case ACRAFT_WAVESKIMMER:
        sndAddEmitter(NULL, &acraft->common.pos.x, &acraft->common.vel.x, 24.0f, 0.7f, 0, FX_VEHICLE_EXPLOSION, 125,
                      80);
        break;
    }
}
