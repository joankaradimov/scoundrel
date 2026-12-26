#include "rs3d_decls.h"

/* worlddevastator.c: the World Devastator, a machine that hovers on four vortices and has a vacuum that
   sucks up debris from the ground and pulls at the player's craft, and the objects that belong to it: its
   guns of five types, its shield generator, the vortices and the pieces of debris. Shots do nothing to the
   machine itself until the generator is gone; then each of the four parts that carry a vortex can be shot
   off. It tilts as vortices are lost, and when those left cannot hold it any more it falls and lies crushed
   on the ground. The vortices are also made for the World Devastator of a cutscene. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff /* no message object */
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4 /* no slot: data is left to the handler */
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif

/* messages */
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
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef MSG_DETACH_DRAW
#define MSG_DETACH_DRAW 14 /* to a detached part; data: DRAW_MSG */
#endif
#ifndef MSG_DETACH_END
#define MSG_DETACH_END 15 /* from a detached part to its parent; data: SFX_DETACH_END_MSG */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_START_WAIT
#define AI_EVENT_START_WAIT 1 /* Kind.Wait */
#endif
#ifndef AI_EVENT_PART_LOST
#define AI_EVENT_PART_LOST 15 /* Kind.Part: from a part of the World Devastator to it: the part is destroyed or gone */
#endif
#ifndef AI_EVENT_VORTEX_END
#define AI_EVENT_VORTEX_END 16 /* to a vortex: it shrinks to nothing and deletes itself; its data is not read */
#endif

/* AI_EVENT_PART.Kind in AI_EVENT_PART_LOST */
#ifndef WDEV_PART_GUN
#define WDEV_PART_GUN 0
#endif
#ifndef WDEV_PART_GENERATOR
#define WDEV_PART_GENERATOR 1 /* the shield generator */
#endif
#ifndef WDEV_PART_VORTEX
#define WDEV_PART_VORTEX 2
#endif

/* indexes into group_ids */
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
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
#ifndef GROUP_RADAR_FRIENDLY_FLYERS
#define GROUP_RADAR_FRIENDLY_FLYERS 24
#endif
#ifndef GROUP_RADAR_ENEMY_FLYERS
#define GROUP_RADAR_ENEMY_FLYERS 25
#endif

/* WDEV_OBJECT_VARS.State */
#ifndef WDEV_STATE_NEW
#define WDEV_STATE_NEW 0
#endif
#ifndef WDEV_STATE_ACTIVE
#define WDEV_STATE_ACTIVE 1
#endif
#ifndef WDEV_STATE_FALLING
#define WDEV_STATE_FALLING 2
#endif
#ifndef WDEV_STATE_CRASHED
#define WDEV_STATE_CRASHED 3
#endif
#ifndef WDEV_STATE_EXPLODING
#define WDEV_STATE_EXPLODING 4
#endif

#ifndef NUM_VORTICES
#define NUM_VORTICES 4
#endif

#ifndef MOVE_MODE_NONE
#define MOVE_MODE_NONE 0 /* AI_VARS.MoveMode */
#endif
#ifndef MOVE_FLAG_ON_GROUND
#define MOVE_FLAG_ON_GROUND 0x4 /* the height comes from the terrain */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff /* sfx_glow.kind */
#endif
#ifndef TANIM_CYCLE_FORWARD
#define TANIM_CYCLE_FORWARD 0x1
#endif
#ifndef SHOCK_BIG
#define SHOCK_BIG 1 /* "shock_big" */
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2 /* a sphere with the frames of explosions_explo_tex */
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

/* sound effects */
#ifndef FX_WDEV_VACUUM
#define FX_WDEV_VACUUM 0x14 /* the loop at the vacuum's intake */
#endif
#ifndef FX_GTURRET_LASER
#define FX_GTURRET_LASER 0x16 /* the gun turret's laser */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle or a building; here a gun's last one */
#endif
#ifndef FX_LARGE_EXPLOSION
#define FX_LARGE_EXPLOSION 0x23 /* of a train's car, a yacht or the World Devastator */
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_ION_HIT
#define FX_ION_HIT 0x35 /* an ion shot's hit; here a shot that the shield stops */
#endif
#ifndef FX_WDEV_ENGINE
#define FX_WDEV_ENGINE 0x38 /* the loop at the body's center */
#endif
#ifndef WDEV_VACUUM_VOLUME
#define WDEV_VACUUM_VOLUME 120
#endif

#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* a random number from -range to just below range */
#ifndef RANDOM_PLUS_MINUS
#define RANDOM_PLUS_MINUS(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef DAMAGE_ALL
#define DAMAGE_ALL 0xffff
#endif

/* the gun's place in worlddevastator_gun_types, named after its model */
#ifndef WDEV_GUN_TPT
#define WDEV_GUN_TPT 0
#endif
#ifndef WDEV_GUN_BTG
#define WDEV_GUN_BTG 1
#endif
#ifndef WDEV_GUN_SDH
#define WDEV_GUN_SDH 2
#endif
#ifndef WDEV_GUN_SPT
#define WDEV_GUN_SPT 3
#endif
#ifndef WDEV_GUN_BTM
#define WDEV_GUN_BTM 4
#endif
#ifndef NUM_WDEV_GUN_TYPES
#define NUM_WDEV_GUN_TYPES 5
#endif

#ifndef MAX_CHILD_OBJECTS
#define MAX_CHILD_OBJECTS 32
#endif

/* a vortex's bit in LostVortices and FirstLostMask */
#ifndef VORTEX_BIT
#define VORTEX_BIT(vortex) (1 << (vortex))
#endif

#ifndef PARTICLE_TRANSPARENT
#define PARTICLE_TRANSPARENT 0x1
#endif
#ifndef PARTICLE_OBJECT
#define PARTICLE_OBJECT 0x40 /* each particle is an object of the description's handler */
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

#ifndef FX_WDEV_CRASH
#define FX_WDEV_CRASH 0x75
#endif
#ifndef FX_ATAT_CRASH
#define FX_ATAT_CRASH 0x77
#endif

#ifndef PI
#define PI 3.1415927f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef FIRST_TIME_STEP
#define FIRST_TIME_STEP (1.0f / 30.0f) /* the time step of an object's first update */
#endif

/* a text of a level record, which holds the text's offset from its own start */
#ifndef RECORD_TEXT
#define RECORD_TEXT(record, offset) ((char *)(record) + (offset))
#endif

/* a random number from 0 to range, a double */
#ifndef RANDOM_UP_TO
#define RANDOM_UP_TO(range) fabs(((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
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

/* WDEV_GUN_OBJECT_VARS.State */
#ifndef WDEV_GUN_STATE_ACTIVE
#define WDEV_GUN_STATE_ACTIVE 0
#endif
#ifndef WDEV_GUN_STATE_EXPLODING
#define WDEV_GUN_STATE_EXPLODING 1 /* out of health: small blasts, then a large one and the end */
#endif

#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif

/* weapon types and MISSILE_MSG.Type */
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif
#ifndef WEAPON_SET_HOMING_DELAY
#define WEAPON_SET_HOMING_DELAY 4 /* Value: the delay */
#endif

#ifndef SHOCK_ION_EXPLOSION
#define SHOCK_ION_EXPLOSION 3
#endif

/* sounds */
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif
#ifndef FX_WDEV_PART_LOOP
#define FX_WDEV_PART_LOOP 0x66 /* the steady sound of the shield generator and of a vortex */
#endif

/* WDEV_SHLD_GEN_OBJECT_VARS.State */
#ifndef SHLD_GEN_STATE_ACTIVE
#define SHLD_GEN_STATE_ACTIVE 0
#endif
#ifndef SHLD_GEN_STATE_DESTROYED
#define SHLD_GEN_STATE_DESTROYED 1 /* explodes at the next update */
#endif

/* Has the next World Devastator that is created set the palette cycles of its vacuum up again. */
void __cdecl worlddevastator_Reset(void)
{
    worlddevastator_cycles_added = false;
}

/* Creates the four vortices, at the points "01" to "04" of the model.
   - While a cutscene plays: at the points of inst, with a scale of 5. wdev is not read and nothing keeps their
     ids.
   - During play: at the points of wdev's instance; inst is not read. The vortices' ids go into wdev, with those
     of two more objects for each: one attached above the vortex, by a quarter of the vortex's scale, and a
     shield, "wshld1" to "wshld4".
     wdev has to have its placement, its instance, its level record and its AI by then. */
void __cdecl worlddevastator_CreateVortices(WDEV_OBJECT_VARS *wdev, object_inst *inst)
{
    float frame_time = 1.0f / 30.0f;
    WDEV_VORTEX_NEW_MSG vortex_msg;
    char name[8];
    int i;

    /* note: vortex_msg.inst is not set during play; worlddevastator_VortexHandler copies it, and uses it only in
       a cutscene */
    if (!cutscene_playing) {
        vortex_msg.scale.x = wdev->l3dParam->scaling.x * 100.0f;
        vortex_msg.scale.y = wdev->l3dParam->scaling.x * 100.0f;
        vortex_msg.scale.z = wdev->l3dParam->scaling.x * 100.0f;
        vortex_msg.parent = wdev->ai->Common_MyID;
    } else {
        vortex_msg.scale.x = 5.0f;
        vortex_msg.scale.y = 5.0f;
        vortex_msg.scale.z = 5.0f;
        vortex_msg.parent = NODE_NIL;
        vortex_msg.inst = inst;
    }
    for (i = 0; i < NUM_VORTICES; i++) {
        name[0] = '0';
        name[1] = (char)(i + '1');
        name[2] = '\0';
        object_GetPoint(cutscene_playing ? inst : wdev->inst, name, 0, &vortex_msg.common, NULL, 0);
        vortex_msg.common.down.x = -vortex_msg.common.down.x;
        vortex_msg.common.down.y = -vortex_msg.common.down.y;
        vortex_msg.common.down.z = -vortex_msg.common.down.z;
        vortex_msg.index = (short)i;
        if (!cutscene_playing) {
            wdev->VortexIDs[i] =
                message_CreateObject(worlddevastator_VortexHandler, &vortex_msg, OBJ_UMEM_OWN,
                                     (char)(message_GetObject(wdev->ai->Common_MyID)->priority + 1));
            if (wdev->VortexIDs[i] == NODE_NIL) {
                _assert("wdev->VortexIDs[i] != NODE_NIL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 965);
            }
            message_Send(wdev->VortexIDs[i], MSG_UPDATE, &frame_time);
            wdev->DyingVortexIDs[i] = NODE_NIL;
        } else {
            ushort tmp;

            tmp = message_CreateObject(worlddevastator_VortexHandler, &vortex_msg, OBJ_UMEM_OWN, 86);
            if (tmp == NODE_NIL) {
                _assert("tmp != NODE_NIL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 973);
            }
            message_Send(tmp, MSG_UPDATE, &frame_time);
        }
        if (!cutscene_playing) {
            hal_matrix body_mtx;
            hal_matrix inv_mtx;
            hal_vec3 offset;
            SHIELD_NEW_MSG shield_msg;

            vortex_msg.common.pos.y -= vortex_msg.scale.y * 0.25f;
            wdev->AttachedIDs[i] = message_CreateAttached(wdev->ai->Common_MyID, &vortex_msg.common);

            /* the place of the attached object in the body's own space */
            obj_common_MakeMatrix(&body_mtx, &wdev->common, 1.0f);
            body_mtx.pos[0] = body_mtx.pos[1] = body_mtx.pos[2] = 0.0f;
            hal_mtx_Invert(&inv_mtx, &body_mtx);
            offset.x = vortex_msg.common.pos.x - wdev->common.pos.x;
            offset.y = vortex_msg.common.pos.y - wdev->common.pos.y;
            offset.z = vortex_msg.common.pos.z - wdev->common.pos.z;
            hal_mtx_TransformPoint(&inv_mtx, &offset, &wdev->VortexOffsets[i]);

            shield_msg.scale.x = wdev->l3dParam->scaling.x * 100.0f;
            shield_msg.scale.y = wdev->l3dParam->scaling.y * 100.0f;
            shield_msg.scale.z = wdev->l3dParam->scaling.z * 100.0f;
            shield_msg.parent = wdev->ai->Common_MyID;
            shield_msg.model_name = name;
            sprintf(name, "wshld%d", i + 1);
            shield_msg.common = vortex_msg.common;
            shield_msg.common.pos.y += shield_msg.scale.y * 0.08f;
            wdev->ShieldIDs[i] =
                message_CreateObject(shield_AttachedHandler, &shield_msg, OBJ_UMEM_OWN,
                                     (char)(message_GetObject(wdev->ai->Common_MyID)->priority + 1));
            message_Send(wdev->ShieldIDs[i], MSG_UPDATE, &frame_time);
            wdev->DetachIDs[i] = NODE_NIL;
        }
    }
}

/* The message handler of a World Devastator. Hits do not lower its AI's health: each of the four parts "f_"
   that carry its vortices has hit points, which count once the shield generator is gone. It always returns 1.
   - MSG_NEW: allocates the variables and sets them up from data, its level record (an l3d_wdev), which must name
     a spline that exists or start its spline's name with '-' for none; creates the guns, the shield generator,
     the vortices and their shields.
   - MSG_DELETE: deletes those that are left, but for a vortex that is ending already, and gives back what the
     World Devastator holds and its level record.
   - MSG_UPDATE: moves, tilts and rocks it and has the vacuum pull the player when it is in reach. Once
     worlddevastator_UpdateDamageTilt has set Destroyed, ai_CountKill gets the kill, the vortices end and it falls, then
     lies crashed. One with OnMapGrid in its record is deleted when it is out of range for more than
     MAX_UPDATES_OUT_OF_RANGE updates in a row.
   - MSG_DRAW: draws the model, its glows and the parts that broke off, and moves the two sounds to their places.
   - MSG_DAMAGE: shows the hit and takes the damage off the hit points of the part that was hit; a part with none
     left breaks off and its vortex ends. The shot is deleted in any case.
   - MSG_AI_EVENT: makes it wait on its spline, or forgets a gun, the generator or a vortex that is gone; without
     the generator the shields go too.
   - MSG_DETACH_END: a part that broke off explodes.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   Any other message does nothing. */
int __cdecl worlddevastator_Handler(message_obj *obj, ushort msg, void *data)
{
    WDEV_OBJECT_VARS *wdev;
    int i;

    wdev = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_wdev *l3dParam;
        float scale;
        char *spline_name;

        l3dParam = data;
        obj->data = gsys_malloc(sizeof(WDEV_OBJECT_VARS), 0);
        wdev = obj->data;
        if (obj->data == NULL) {
            _assert("obj->data", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 1710);
        }
        obj->flags |= OBJ_NO_AUTO_AIM;
        wdev->l3dParam = l3dParam;
        wdev->inst = object_CreateInstance("wrld_dvstr");
        if (wdev->inst == NULL) {
            _assert("wdev->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 1719);
        }
        if (!worlddevastator_cycles_added) {
            worlddevastator_cycles_added = true;
            tex_anim_AddPaletteCycle("vacuum", 128, 16, 10.0f, TANIM_CYCLE_FORWARD);
            tex_anim_AddPaletteCycle("vacuum", 144, 16, 25.0f, TANIM_CYCLE_FORWARD);
            tex_anim_AddPaletteCycle("vacuum", 160, 16, 25.0f, TANIM_CYCLE_FORWARD);
            tex_anim_AddPaletteCycle("vacuum", 176, 16, 25.0f, TANIM_CYCLE_FORWARD);
        }
        wdev->common.pos.x = l3dParam->position.x;
        wdev->common.pos.y = l3dParam->position.y;
        wdev->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&wdev->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        wdev->common.vel.x = wdev->common.vel.y = wdev->common.vel.z = 0.0f;
        scale = 1.0f / wdev->inst->obj->scale;
        wdev->scale = scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&wdev->inst->parts[0].matrix, scale * l3dParam->scaling.x, scale * l3dParam->scaling.y,
                         scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&wdev->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&wdev->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&wdev->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&wdev->inst->parts[0].matrix, wdev->common.pos.x, wdev->common.pos.y,
                          wdev->common.pos.z);
        obj->common = &wdev->common;
        obj->inst = wdev->inst;
        wdev->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        wdev->radar_node = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_FLYERS : GROUP_RADAR_FRIENDLY_FLYERS], obj);
        /* note: the enemy's group whatever the record's side */
        wdev->side_node = message_JoinGroup(group_ids[GROUP_ENEMY_FLYERS], obj);
        if (l3dParam->Class5Target != 0) {
            wdev->class5_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            wdev->class5_node = NODE_NIL;
        }
        wdev->radius = wdev->inst->obj->radius * wdev->scale;
        wdev->OutOfRangeCount = 0;
        ai_sys_Create(&wdev->ai, 0, obj, worlddevastator_InitAI, NULL);
        worlddevastator_CreateChildren(wdev);
        worlddevastator_CreateVortices(wdev, NULL);
        spline_name = (char *)l3dParam + l3dParam->SplineNameOffset;
        if (*spline_name != '-') {
            l3d_spline *Spline;

            Spline = l3d_Find(spline_name);
            if (Spline == NULL) {
                _assert("Spline != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 1776);
            }
            ai_movement_StartSpline(wdev->ai, Spline, wdev->l3dParam->SplineSpeed, wdev->l3dParam->SplineStartTime,
                                    wdev->l3dParam->SplineOffset, wdev->l3dParam->SplineOffsetAngle, 0.0f);
            ai_movement_SwapHeight(wdev->ai, wdev->l3dParam->SplineHeight);
            ai_movement_SetFlags(wdev->ai, MOVE_FLAG_ON_GROUND, 0);
        }
        wdev->snd_a_on = true;
        sndAddEmitterEx(&wdev->loop_snd_a, &wdev->common.pos.x, &wdev->common.vel.x, 34.0f, 0.8f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_WDEV_ENGINE, 1,
                        MAX_VOLUME, 80);
        wdev->snd_b_on = true;
        sndAddEmitterEx(&wdev->loop_snd_b, &wdev->common.pos.x, &wdev->common.vel.x, 14.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_WDEV_VACUUM, 1,
                        WDEV_VACUUM_VOLUME, 40);
        sfx_holger_InitGlows(&wdev->glow, wdev->inst);
        break;
    }

    case MSG_DELETE: {
        l3d_wdev *l3dParam;

        for (i = 0; i < wdev->NumChildren; i++) {
            if (wdev->ChildIDs[i] != NODE_NIL) {
                message_DeleteObject(wdev->ChildIDs[i]);
            }
        }
        for (i = 0; i < NUM_VORTICES; i++) {
            if (wdev->ShieldIDs[i] != NODE_NIL) {
                message_DeleteObject(wdev->ShieldIDs[i]);
            }
            if (wdev->VortexIDs[i] != NODE_NIL) {
                message_DeleteObject(wdev->VortexIDs[i]);
            }
        }
        if (wdev->GeneratorID != NODE_NIL) {
            message_DeleteObject(wdev->GeneratorID);
        }
        if (wdev->snd_a_on == true) {
            sndRemoveEmitter(&wdev->loop_snd_a);
        }
        if (wdev->snd_b_on == true) {
            sndRemoveEmitter(&wdev->loop_snd_b);
        }
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        l3dParam = wdev->l3dParam;
        ai_ReleaseL3DParam(wdev->ai, ai_GetHealth(wdev->ai) <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&wdev->ai);
        sfx_holger_FreeGlows(&wdev->glow, wdev->inst);
        object_FreeInstance(wdev->inst);
        break;
    }

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        switch (wdev->State) {
        case WDEV_STATE_NEW:
            wdev->State = WDEV_STATE_ACTIVE;
            /* fall through */
        case WDEV_STATE_ACTIVE:
            trigger_UpdateSpheres(&wdev->common, dt, wdev->l3dParam->Spheres);
            ai_movement_Update(wdev->ai, dt);
            if (wdev->ai->MoveMode == MOVE_MODE_NONE) {
                obj_common_SetAngles(&wdev->common, wdev->l3dParam->rotation.x, wdev->l3dParam->rotation.y,
                                     wdev->l3dParam->rotation.z);
            }
            wdev->BaseCommon = wdev->common;
            worlddevastator_UpdateDamageTilt(wdev, dt);
            worlddevastator_UpdateBob(wdev, dt);
            obj_common_MakeMatrix(&wdev->inst->parts[0].matrix, &wdev->common, wdev->scale);
            worlddevastator_SpawnVacuumDebris(wdev);
            worlddevastator_ApplyVacuum(wdev, dt);
            if (wdev->Destroyed) {
                AI_EVENT_MSG event;
                int vortex;

                event.Type = AI_EVENT_VORTEX_END;
                event.Kind.Part.ID = obj->id;
                event.Kind.Part.Kind = 0;
                for (vortex = 0; vortex < NUM_VORTICES; vortex++) {
                    if (wdev->VortexIDs[vortex] != NODE_NIL) {
                        message_Send(wdev->VortexIDs[vortex], MSG_AI_EVENT, &event);
                        wdev->VortexIDs[vortex] = NODE_NIL;
                    }
                }
                wdev->State = WDEV_STATE_FALLING;
                if (wdev->snd_b_on == true) {
                    wdev->snd_b_on = false;
                    sndRemoveEmitter(&wdev->loop_snd_b);
                }
                worldobjects_SetFlagAndModCounters(
                    wdev->l3dParam->DestroyEvent.SetFlag, wdev->l3dParam->DestroyEvent.SetFlag_to,
                    wdev->l3dParam->DestroyEvent.ModCount, wdev->l3dParam->DestroyEvent.ModAmount,
                    wdev->l3dParam->DestroyEvent_ModCount2, wdev->l3dParam->DestroyEvent_ModAmount2);
                message_LeaveGroup(wdev->radar_node, obj);
                wdev->radar_node = NODE_NIL;
                ai_MakeUntargetable(obj);
                ai_CountKill(obj);
            }
            break;

        case WDEV_STATE_FALLING:
            trigger_UpdateSpheres(&wdev->common, dt, wdev->l3dParam->Spheres);
            worlddevastator_UpdateFall(wdev, dt);
            worlddevastator_UpdateDamageTilt(wdev, dt);
            obj_common_MakeMatrix(&wdev->inst->parts[0].matrix, &wdev->common, wdev->scale);
            break;

        case WDEV_STATE_CRASHED: {
            hal_vec3 scale;

            worlddevastator_UpdateCrashed(wdev, dt);
            scale.x = wdev->scale;
            scale.y = wdev->ScaleY;
            scale.z = wdev->scale;
            obj_common_MakeMatrixPerAxis(&wdev->inst->parts[0].matrix, &wdev->common, &scale);
            break;
        }

        case WDEV_STATE_EXPLODING:
            /* note: no function found sets this state */
            explosions_CreateExplosion(&wdev->common.pos, wdev->radius * 3.0f);
            worlddevastator_PlayExplosionSound(wdev);
            message_DeleteObject(obj->id);
            return 1;
        }
        if (wdev->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&wdev->common)) {
            wdev->OutOfRangeCount = 0;
        } else {
            wdev->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (wdev->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (wdev->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&wdev->glow, wdev->inst, *(float *)data);
        }
        ai_sys_CheckRemove(wdev->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        int piece;

        draw = data;
        if (object_DrawInstance(draw->view, wdev->inst, &wdev->common.pos, wdev->radius) &&
            wdev->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&wdev->glow, wdev->inst, draw);
        }
        if (wdev->snd_a_on) {
            hal_vec3 center;

            bound_GetWorldCenter(wdev->inst, &center);
            sndUpdateEmitter(&wdev->loop_snd_a, &center.x, &wdev->common.vel.x, MAX_VOLUME);
        }
        if (wdev->snd_b_on) {
            obj_common vacuum_point;

            object_GetPoint(wdev->inst, "vacu0", 0, &vacuum_point, NULL, 0);
            sndUpdateEmitter(&wdev->loop_snd_b, &vacuum_point.pos.x, &wdev->common.vel.x, WDEV_VACUUM_VOLUME);
        }
        for (piece = 0; piece < NUM_VORTICES; piece++) {
            if (wdev->DetachIDs[piece] != NODE_NIL) {
                message_Send(wdev->DetachIDs[piece], MSG_DETACH_DRAW, data);
            }
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (hit->Hit != NULL) {
            if (!wdev->Shielded) {
                sfx_jens_CreateHitEffect(hit);
                sndAddEmitter(NULL, &wdev->common.pos.x, &wdev->common.vel.x, 24.0f, 0.7f, 0, FX_ARMOR_HIT,
                              MAX_VOLUME, 80);
            } else {
                hal_vec3 ion_pos;

                sfx_jens_GetPosInFront(hit->Hit, 0, &ion_pos, 0.2f);
                explosions_CreateColoredIonExplosion(&ion_pos, 0.2f, 0.8f, NULL);
                sndAddEmitter(NULL, &wdev->common.pos.x, &wdev->common.vel.x, 24.0f, 0.3f, 0, FX_ION_HIT,
                              MAX_VOLUME, 70);
            }
            if (wdev->State < WDEV_STATE_CRASHED && hit->Hit->part_name != NULL) {
                char *part;

                /* the parts that carry the vortices: "f_", a character, and the vortex's number from 1 on */
                part = hit->Hit->part_name;
                if (part[0] == 'f' && part[1] == '_' && !wdev->Shielded) {
                    int which;

                    which = part[3] - '1';
                    if (!(which >= 0 && which <= 3)) {
                        _assert("which >= 0 && which <= 3",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2043);
                    }
                    if (wdev->VortexHits[which] > 0) {
                        wdev->VortexHits[which] -= hit->Damage;
                        if (wdev->VortexHits[which] <= 0) {
                            if (wdev->VortexIDs[which] != NODE_NIL) {
                                AI_EVENT_MSG event;

                                event.Type = AI_EVENT_VORTEX_END;
                                event.Kind.Part.ID = obj->id;
                                event.Kind.Part.Kind = 0;
                                message_Send(wdev->VortexIDs[which], MSG_AI_EVENT, &event);
                                wdev->DyingVortexIDs[which] = wdev->VortexIDs[which];
                                wdev->VortexIDs[which] = NODE_NIL;
                            }
                            if (wdev->AttachedIDs[which] != NODE_NIL) {
                                SFX_DETACH_NEW_MSG detach_msg;
                                obj_common *attached;
                                hal_matrix node_mtx;

                                sfx_obj_InitDetachMsg(&detach_msg);
                                attached = message_GetCommon(wdev->AttachedIDs[which]);
                                sfx_obj_GetNodeMatrix(object_FindTNode(wdev->inst, part, NULL), &node_mtx);
                                detach_msg.offset.x = attached->pos.x - node_mtx.pos[0];
                                detach_msg.offset.y = attached->pos.y - node_mtx.pos[1];
                                detach_msg.offset.z = attached->pos.z - node_mtx.pos[2];
                                detach_msg.vel.x = 0.0f;
                                detach_msg.vel.y = 0.3f;
                                detach_msg.vel.z = 0.0f;
                                detach_msg.gravity = 1.2f;
                                detach_msg.spin = 45.0f;
                                detach_msg.lifetime = -1.0f;
                                wdev->DetachIDs[which] = sfx_obj_CreateDetach(&detach_msg, obj, part);
                                message_DeleteObject(wdev->AttachedIDs[which]);
                                wdev->AttachedIDs[which] = NODE_NIL;
                                wdev->LostVortices |= 1 << which;
                                wdev->NumLostVortices++;
                            }
                        }
                    }
                }
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_DETACH_END: {
        SFX_DETACH_END_MSG *detach;
        int slot;

        detach = data;
        for (slot = 0; slot < NUM_VORTICES; slot++) {
            if (wdev->DetachIDs[slot] == detach->id) {
                hal_rgba color = {255, 255, 255, 255};
                hal_vec3 pos;
                float debris_radius;
                float shock_size;
                int num_debris;

                wdev->DetachIDs[slot] = NODE_NIL;
                if (wdev->DyingVortexIDs[slot] != NODE_NIL) {
                    message_DeleteObject(wdev->DyingVortexIDs[slot]);
                    wdev->DyingVortexIDs[slot] = NODE_NIL;
                }
                pos = detach->pos;
                debris_radius = 4.0f;
                shock_size = 3.0f;
                explosions_CreateExplosion(&pos, 15.0f);
                weapons_CreateExplosionLight(&pos);
                worlddevastator_PlayExplosionSound(wdev);
                sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, NULL, NULL, shock_size * 0.75f, shock_size * 1.2f, 1.0f,
                                       0.6f);
                sfx_holger_CreateShock(SHOCK_BIG, &pos, NULL, &color, shock_size * 0.75f, shock_size * 1.9f, 2.0f,
                                       1.0f);
                num_debris = 40;
                for (i = 0; i < num_debris; i++) {
                    hal_vec3 debris_pos;
                    hal_vec3 debris_vel;
                    float life;
                    float size;
                    float rate;

                    sfx_holger_GetRandomDir(&debris_pos, &debris_vel, debris_radius / 2.0f, 60, 0, 0);
                    debris_pos.x += pos.x;
                    debris_pos.y += pos.y;
                    debris_pos.z += pos.z;
                    sfx_holger_ScaleRandom(&debris_vel, 1.5f, 2.8f);
                    life = (float)(fabs(RANDOM_PLUS_MINUS(0.2f)) + 0.2f);
                    size = (float)(fabs(RANDOM_PLUS_MINUS(2.5f)) + 2.8f);
                    rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
                    sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                }
                break;
            }
        }
        break;
    }

    case MSG_AI_EVENT: {
        AI_EVENT_MSG *event;

        event = data;
        switch (event->Type) {
        case AI_EVENT_START_WAIT:
            ai_movement_SetWait(wdev->ai, event->Kind.Wait.Time, event->Kind.Wait.Flag, event->Kind.Wait.FlagValue,
                                event->Kind.Wait.Counter, event->Kind.Wait.Count);
            break;

        case AI_EVENT_PART_LOST:
            switch (event->Kind.Part.Kind) {
            case WDEV_PART_GUN:
                for (i = 0; i < wdev->NumChildren; i++) {
                    if (wdev->ChildIDs[i] == event->Kind.Part.ID) {
                        wdev->ChildIDs[i] = NODE_NIL;
                    }
                }
                break;

            case WDEV_PART_GENERATOR:
                wdev->GeneratorID = NODE_NIL;
                wdev->Shielded = false;
                for (i = 0; i < NUM_VORTICES; i++) {
                    if (wdev->ShieldIDs[i] != NODE_NIL) {
                        message_DeleteObject(wdev->ShieldIDs[i]);
                        wdev->ShieldIDs[i] = NODE_NIL;
                    }
                }
                worldobjects_SetFlagAndModCounters(
                    wdev->l3dParam->GeneratorEvent.SetFlag, wdev->l3dParam->GeneratorEvent.SetFlag_to,
                    wdev->l3dParam->GeneratorEvent.ModCount, wdev->l3dParam->GeneratorEvent.ModAmount,
                    wdev->l3dParam->GeneratorEvent_ModCount2, wdev->l3dParam->GeneratorEvent_ModAmount2);
                break;

            case WDEV_PART_VORTEX:
                for (i = 0; i < NUM_VORTICES; i++) {
                    if (wdev->DyingVortexIDs[i] == event->Kind.Part.ID) {
                        wdev->DyingVortexIDs[i] = NODE_NIL;
                    }
                }
                break;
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

/* Sets up what a new World Devastator's AI needs, for ai_sys_Create: the state, the hit points of the four parts
   with a vortex, the shield, the bobbing, the tilt after damage, the vacuum and the side, from the level record
   that the object's variables name already. vars and data are not read. */
void __cdecl worlddevastator_InitAI(message_obj *obj, void *vars, void *data)
{
    WDEV_OBJECT_VARS *wdev;
    l3d_wdev *param;

    wdev = obj->data;
    param = wdev->l3dParam;
    wdev->State = WDEV_STATE_NEW;
    wdev->VortexHits[0] = wdev->VortexHits[1] = wdev->VortexHits[2] = wdev->VortexHits[3] =
        ai_SetupHealth(wdev->ai, wdev->l3dParam->Health, wdev->l3dParam);
    wdev->LostVortices = 0;
    wdev->NumLostVortices = 0;
    wdev->Shielded = true;
    wdev->BobPhase = RANDOM_PLUS_MINUS(0.999f);
    wdev->BobSpeed = param->BobSpeed;
    wdev->TiltAngle = 0.0f;
    wdev->TiltPhase = 0.0f;
    if (!(param->DamageTiltTime > 0.0f)) {
        _assert("param->DamageTiltTime > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c",
                295);
    }
    wdev->TiltRate = 1.0f / param->DamageTiltTime;
    wdev->TiltAmount = param->DamageTiltAngle;
    wdev->TiltBlend = 0.0f;
    wdev->FirstLostMask = 0;
    wdev->Destroyed = false;
    wdev->DebrisTimer = 0.0f;
    wdev->VacuumCos = (float)cos(param->VacuumAngle[game_difficulty] * DEG_TO_RAD);
    wdev->VacuumRange = param->VacuumRange[game_difficulty];
    wdev->VacuumPull = param->VacuumPull[game_difficulty];
    ai_SetSide(wdev->ai, wdev->l3dParam->Side);
}

/* Plays the sound of a big explosion once, at the World Devastator's position. */
void __cdecl worlddevastator_PlayExplosionSound(WDEV_OBJECT_VARS *wdev)
{
    sndAddEmitter(NULL, &wdev->common.pos.x, &wdev->common.vel.x, 25.0f, 0.8f, 0, FX_LARGE_EXPLOSION, MAX_VOLUME,
                  100);
}

/* Creates the objects that ride on the World Devastator: a gun at each point group of its model whose name
   starts with "spt", "btm", "sdh", "tpt" or "btg", and the shield generator at the point "shld". Their ids go
   to ChildIDs and GeneratorID, and each gets a first update at once. When the level lacks the record of one of
   the five kinds of gun, nothing is created and nothing is stored. wdev->ai has to exist. */
void __cdecl worlddevastator_CreateChildren(WDEV_OBJECT_VARS *wdev)
{
    void *gun_params[NUM_WDEV_GUN_TYPES]; /* not in the order of the gun types */
    int i;
    bool found;
    ushort child;
    WDEV_GUN_NEW_MSG gun_msg;
    WDEV_SHLD_GEN_NEW_MSG gen_msg;
    float time_step;
    object_point_iter iter;

    time_step = FIRST_TIME_STEP;
    gun_msg.scale = wdev->l3dParam->scaling.x;
    gun_params[0] = l3d_Find(RECORD_TEXT(wdev->l3dParam, wdev->l3dParam->TptNameOffset));
    gun_params[1] = l3d_Find(RECORD_TEXT(wdev->l3dParam, wdev->l3dParam->SdhNameOffset));
    gun_params[2] = l3d_Find(RECORD_TEXT(wdev->l3dParam, wdev->l3dParam->BtgNameOffset));
    gun_params[3] = l3d_Find(RECORD_TEXT(wdev->l3dParam, wdev->l3dParam->BtmNameOffset));
    gun_params[4] = l3d_Find(RECORD_TEXT(wdev->l3dParam, wdev->l3dParam->SptNameOffset));
    gun_msg.ParentID = wdev->ai->Common_MyID;
    for (i = 0; i < NUM_WDEV_GUN_TYPES; i++) {
        if (gun_params[i] == NULL) {
            return;
        }
    }

    wdev->NumChildren = 0;
    for (found = object_GetFirstPointGroup(wdev->inst, &iter); found; found = object_GetNextPointGroup(&iter)) {
        object_GetPoint(wdev->inst, iter.name, 0, &gun_msg.common, NULL, 0);
        if (iter.name[0] == 's' && iter.name[1] == 'p' && iter.name[2] == 't') {
            gun_msg.Type = WDEV_GUN_SPT;
            gun_msg.l3dParam = gun_params[4];
            child = message_CreateObject(worlddevastator_GunHandler, &gun_msg, OBJ_UMEM_LARGE,
                                         message_GetObject(wdev->ai->Common_MyID)->priority + 1);
        } else if (iter.name[0] == 'b' && iter.name[1] == 't' && iter.name[2] == 'm') {
            gun_msg.Type = WDEV_GUN_BTM;
            gun_msg.l3dParam = gun_params[3];
            child = message_CreateObject(worlddevastator_GunHandler, &gun_msg, OBJ_UMEM_LARGE,
                                         message_GetObject(wdev->ai->Common_MyID)->priority + 1);
        } else if (iter.name[0] == 's' && iter.name[1] == 'd' && iter.name[2] == 'h') {
            gun_msg.Type = WDEV_GUN_SDH;
            gun_msg.l3dParam = gun_params[1];
            child = message_CreateObject(worlddevastator_GunHandler, &gun_msg, OBJ_UMEM_LARGE,
                                         message_GetObject(wdev->ai->Common_MyID)->priority + 1);
        } else if (iter.name[0] == 't' && iter.name[1] == 'p' && iter.name[2] == 't') {
            gun_msg.Type = WDEV_GUN_TPT;
            gun_msg.l3dParam = gun_params[0];
            child = message_CreateObject(worlddevastator_GunHandler, &gun_msg, OBJ_UMEM_LARGE,
                                         message_GetObject(wdev->ai->Common_MyID)->priority + 1);
        } else if (iter.name[0] == 'b' && iter.name[1] == 't' && iter.name[2] == 'g') {
            gun_msg.Type = WDEV_GUN_BTG;
            gun_msg.l3dParam = gun_params[2];
            child = message_CreateObject(worlddevastator_GunHandler, &gun_msg, OBJ_UMEM_LARGE,
                                         message_GetObject(wdev->ai->Common_MyID)->priority + 1);
        } else {
            continue;
        }
        if (child != NODE_NIL) {
            message_Send(child, MSG_UPDATE, &time_step);
            wdev->ChildIDs[wdev->NumChildren] = child;
            wdev->NumChildren++;
            if (wdev->NumChildren >= MAX_CHILD_OBJECTS) {
                _assert("wdev->NumChildren < MAX_CHILD_OBJECTS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 881);
            }
        }
    }

    /* note: the level record has one number for the generator's health, but four are copied; the other three
       are the members behind it */
    gsys_memcpy(gen_msg.Health, wdev->l3dParam->GeneratorHealth, sizeof(gen_msg.Health));
    gen_msg.scale = wdev->l3dParam->scaling.x;
    gen_msg.ParentID = wdev->ai->Common_MyID;
    object_GetPoint(wdev->inst, "shld", 0, &gen_msg.common, NULL, 0);
    wdev->GeneratorID = message_CreateObject(worlddevastator_ShldGenHandler, &gen_msg, OBJ_UMEM_LARGE,
                                             message_GetObject(wdev->ai->Common_MyID)->priority + 1);
    if (wdev->GeneratorID == NODE_NIL) {
        _assert("wdev->GeneratorID != NODE_NIL",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 891);
    }
    message_Send(wdev->GeneratorID, MSG_UPDATE, &time_step);
}

/* Moves the World Devastator along its own vertical axis by a sine of the time, up to a quarter of the level
   record's BobHeight either way in each call. The offset is added to the position as it is: what the calls
   before added is not taken back here. */
void __cdecl worlddevastator_UpdateBob(WDEV_OBJECT_VARS *wdev, float dt)
{
    hal_vec3 world_offset;
    hal_matrix mtx;
    hal_vec3 offset;

    /* the phase runs from -1 to 1, one wave */
    wdev->BobPhase = dt * wdev->BobSpeed + wdev->BobPhase;
    if (wdev->BobPhase > 1.0f) {
        wdev->BobPhase -= 2.0f;
    }
    obj_common_MakeMatrix(&mtx, &wdev->common, 1.0f);
    mtx.pos[0] = mtx.pos[1] = mtx.pos[2] = 0.0f;
    offset.x = offset.z = 0.0f;
    offset.y = (float)(sin(wdev->BobPhase * PI) * wdev->l3dParam->BobHeight * 0.25);
    offset.y *= ai_movement_GetBobScale(wdev->ai, dt); /* not in the original */
    hal_mtx_TransformPoint(&mtx, &offset, &world_offset);
    wdev->common.pos.x += world_offset.x;
    wdev->common.pos.y += world_offset.y;
    wdev->common.pos.z += world_offset.z;
}

/* Pulls the craft of player 0 towards the intake, the model's point "vacu0", while it is inside the cone of
   VacuumCos around the point's direction and nearer than VacuumRange: the speed is the square of
   (VacuumRange - distance) * VacuumPull. dt is not used. */
void __cdecl worlddevastator_ApplyVacuum(WDEV_OBJECT_VARS *wdev, float dt)
{
    obj_common intake;
    hal_vec3 to_player;
    float pull; /* the distance first */
    obj_common *player;
    float cosine;

    object_GetPoint(wdev->inst, "vacu0", 0, &intake, NULL, 0);
    player = add_craft_GetPlayerPos(0);
    to_player.x = player->pos.x - intake.pos.x;
    to_player.y = player->pos.y - intake.pos.y;
    to_player.z = player->pos.z - intake.pos.z;
    pull = hal_vec_Normalize(&to_player);
    cosine = hal_vec_Dot(&intake.dir, &to_player);
    if (cosine > wdev->VacuumCos && pull < wdev->VacuumRange) {
        pull = wdev->VacuumRange - pull;
        pull *= wdev->VacuumPull;
        pull = -pull * pull;
        to_player.x *= pull;
        to_player.y *= pull;
        to_player.z *= pull;
        craft_SetExternalVelocity(0, &to_player);
    }
}

/* Tilts the World Devastator's directions as the vortices it has lost make it lean, and sets Destroyed when
   those left cannot hold it. With one lost it leans over to TiltAmount degrees about the line through that
   one's two neighbors and stays so. With two opposite ones lost it swings to and fro about the line through
   them. With two neighbors, three or all four lost it is destroyed, and leans to TiltAmount degrees. For
   1 / TiltRate seconds from the second loss on, the tilt is blended with that of the first. The tilt turns the
   directions as they are: what the calls before did to them is not taken back here. */
void __cdecl worlddevastator_UpdateDamageTilt(WDEV_OBJECT_VARS *wdev, float dt)
{
    /* the axis runs from the one point to the other */
    hal_vec3 from;
    hal_vec3 to;
    hal_matrix mtx;
    hal_vec3 rotated;
    hal_quat tilt;
    float angle;

    obj_common_MakeMatrix(&mtx, &wdev->common, 1.0f);
    switch (wdev->NumLostVortices) {
    case 0:
        break;

    case 1:
        wdev->FirstLostMask = wdev->LostVortices;
        if (wdev->LostVortices & (VORTEX_BIT(0) | VORTEX_BIT(2))) {
            if (wdev->LostVortices & VORTEX_BIT(0)) {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &from);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[3], &to);
            } else {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &to);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[3], &from);
            }
        } else {
            if (wdev->LostVortices & VORTEX_BIT(1)) {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &to);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &from);
            } else {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &from);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &to);
            }
        }
        wdev->TiltAxis.x = to.x - from.x;
        wdev->TiltAxis.y = to.y - from.y;
        wdev->TiltAxis.z = to.z - from.z;
        /* the tilt is a sine of the phase, a quarter of a wave from 0 to 0.5 */
        wdev->TiltPhase = dt * wdev->TiltRate + wdev->TiltPhase;
        if (wdev->TiltPhase > 0.5f) {
            wdev->TiltPhase = 0.5f;
        }
        wdev->TiltAngle = (float)(sin(wdev->TiltPhase * PI) * wdev->TiltAmount);
        hal_quat_SetAxisAngleNormalized(&wdev->TiltQuat, &wdev->TiltAxis, wdev->TiltAngle);
        hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.dir, &rotated);
        wdev->common.dir = rotated;
        hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.down, &rotated);
        wdev->common.down = rotated;
        break;

    case 2:
        /* note: from and to are set for each two of the four vortices, which the two lost ones are, and for no
           other value */
        switch (wdev->LostVortices) {
        case VORTEX_BIT(0) | VORTEX_BIT(1):
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &to);
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &from);
            wdev->Destroyed = true;
            break;
        case VORTEX_BIT(2) | VORTEX_BIT(3):
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &from);
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &to);
            wdev->Destroyed = true;
            break;
        case VORTEX_BIT(1) | VORTEX_BIT(2):
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &from);
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &to);
            wdev->Destroyed = true;
            break;
        case VORTEX_BIT(0) | VORTEX_BIT(3):
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &to);
            hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &from);
            wdev->Destroyed = true;
            break;
        case VORTEX_BIT(0) | VORTEX_BIT(2):
            if (wdev->FirstLostMask & VORTEX_BIT(0)) {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &from);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &to);
            } else {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[0], &to);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[2], &from);
            }
            break;
        case VORTEX_BIT(1) | VORTEX_BIT(3):
            if (wdev->FirstLostMask & VORTEX_BIT(1)) {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &to);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[3], &from);
            } else {
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[1], &from);
                hal_mtx_TransformPoint(&mtx, &wdev->VortexOffsets[3], &to);
            }
            break;
        }
        wdev->TiltAxis.x = to.x - from.x;
        wdev->TiltAxis.y = to.y - from.y;
        wdev->TiltAxis.z = to.z - from.z;
        wdev->TiltPhase = dt * wdev->TiltRate + wdev->TiltPhase;
        if (wdev->TiltPhase > 0.5f) {
            if (wdev->Destroyed) {
                wdev->TiltPhase = 0.5f;
            } else {
                /* a whole wave back: the swing goes on */
                wdev->TiltPhase -= 2.0f;
            }
        }
        angle = (float)(sin(wdev->TiltPhase * PI) * wdev->TiltAmount);
        wdev->TiltAngle = angle;
        wdev->TiltBlend = dt * wdev->TiltRate + wdev->TiltBlend;
        if (wdev->TiltBlend < 1.0f) {
            hal_quat_SetAxisAngleNormalized(&wdev->NewTiltQuat, &wdev->TiltAxis, wdev->TiltAngle);
            hal_quat_Slerp(&wdev->TiltQuat, &wdev->NewTiltQuat, wdev->TiltBlend, &tilt);
            hal_quat_RotateVector(&tilt, &wdev->common.dir, &rotated);
            wdev->common.dir = rotated;
            hal_quat_RotateVector(&tilt, &wdev->common.down, &rotated);
            wdev->common.down = rotated;
        } else {
            hal_quat_SetAxisAngleNormalized(&wdev->TiltQuat, &wdev->TiltAxis, wdev->TiltAngle);
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.dir, &rotated);
            wdev->common.dir = rotated;
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.down, &rotated);
            wdev->common.down = rotated;
        }
        break;

    case 3:
    case 4:
        /* the axis stays what it was */
        wdev->Destroyed = true;
        wdev->TiltPhase = dt * wdev->TiltRate + wdev->TiltPhase;
        if (wdev->TiltPhase > 0.5f) {
            wdev->TiltPhase = 0.5f;
        }
        angle = (float)(sin(wdev->TiltPhase * PI) * wdev->TiltAmount);
        wdev->TiltAngle = angle;
        wdev->TiltBlend = dt * wdev->TiltRate + wdev->TiltBlend;
        if (wdev->TiltBlend < 1.0f) {
            hal_quat_SetAxisAngleNormalized(&wdev->NewTiltQuat, &wdev->TiltAxis, wdev->TiltAngle);
            hal_quat_Slerp(&wdev->TiltQuat, &wdev->NewTiltQuat, wdev->TiltBlend, &tilt);
            hal_quat_RotateVector(&tilt, &wdev->common.dir, &rotated);
            wdev->common.dir = rotated;
            hal_quat_RotateVector(&tilt, &wdev->common.down, &rotated);
            wdev->common.down = rotated;
            obj_common_Orthonormalize(&wdev->common);
        } else {
            hal_quat_SetAxisAngleNormalized(&wdev->TiltQuat, &wdev->TiltAxis, wdev->TiltAngle);
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.dir, &rotated);
            wdev->common.dir = rotated;
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.down, &rotated);
            wdev->common.down = rotated;
            obj_common_Orthonormalize(&wdev->common);
        }
        break;
    }
}

/* Lets the destroyed World Devastator fall for dt seconds. It goes on from BaseCommon, the placement before
   the last update's tilt and bob, and keeps the new one there. When its position reaches the ground it stays on it and is
   WDEV_STATE_CRASHED: the objects attached at its vortices are deleted, each gun gets a hit of DAMAGE_ALL, and
   dust and the crash's sounds start. */
void __cdecl worlddevastator_UpdateFall(WDEV_OBJECT_VARS *wdev, float dt)
{
    DAMAGE_MSG hit;
    int i;
    float height;

    gsys_memcpy(&wdev->common, &wdev->BaseCommon, sizeof(obj_common));
    wdev->common.vel.y = 0.7f * dt + wdev->common.vel.y;
    wdev->common.pos.x = wdev->common.vel.x * dt + wdev->common.pos.x;
    wdev->common.pos.y = wdev->common.vel.y * dt + wdev->common.pos.y;
    wdev->common.pos.z = wdev->common.vel.z * dt + wdev->common.pos.z;
    height = hmap_GetHeight(wdev->common.pos.x, wdev->common.pos.z, &hmap_reserved, NULL);
    if (height <= wdev->common.pos.y) { /* y points down */
        wdev->common.pos.y = height;
        wdev->State = WDEV_STATE_CRASHED;
        wdev->ScaleY = wdev->scale;
        wdev->ScaleYMin = wdev->scale * 0.9f;
        for (i = 0; i < NUM_VORTICES; i++) {
            if (wdev->AttachedIDs[i] != NODE_NIL) {
                message_DeleteObject(wdev->AttachedIDs[i]);
                wdev->AttachedIDs[i] = NODE_NIL;
            }
        }
        hit.ShotID = NODE_NIL;
        hit.ShooterID = NODE_NIL;
        hit.Weapon = 7;
        hit.Damage = DAMAGE_ALL;
        hit.Hit = NULL;
        for (i = 0; i < wdev->NumChildren; i++) {
            if (wdev->ChildIDs[i] != NODE_NIL) {
                message_Send(wdev->ChildIDs[i], MSG_DAMAGE, &hit);
                wdev->ChildIDs[i] = NODE_NIL;
            }
        }
        worlddevastator_CreateLandingDust(wdev);
        worlddevastator_PlayCrashSound(wdev);
    }
    gsys_memcpy(&wdev->BaseCommon, &wdev->common, sizeof(obj_common));
}

/* Plays the two sounds of the crash at the World Devastator. */
void __cdecl worlddevastator_PlayCrashSound(WDEV_OBJECT_VARS *wdev)
{
    sndAddEmitter(NULL, &wdev->common.pos.x, &wdev->common.vel.x, 25.0f, 0.8f, 0, FX_WDEV_CRASH, MAX_VOLUME, 100);
    sndAddEmitter(NULL, &wdev->common.pos.x, &wdev->common.vel.x, 25.0f, 0.8f, 0, FX_ATAT_CRASH, MAX_VOLUME, 100);
}

/* Raises twelve clouds of dust, or of spray, from the ground under the edges of the World Devastator's model
   box, scaled by 1.05: three along each edge. */
void __cdecl worlddevastator_CreateLandingDust(WDEV_OBJECT_VARS *wdev)
{
    hal_vec3 corner;
    hal_vec3 side;   /* the box's edge across the World Devastator */
    hal_vec3 length; /* the one along its direction */
    hal_vec3 pos;
    int i;

    sfx_jens_GetObjectBoxFace(wdev->ai->Common_MyID, &corner, &side, &length, 1.05f);
    /* the two edges across: at their start, one third and two thirds */
    for (i = 0; i < 3; i++) {
        pos.x = side.x / 3.0f * (float)i + corner.x;
        pos.z = side.z / 3.0f * (float)i + corner.z;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        worlddevastator_CreateDustEmitter(&pos);
        pos.x = corner.x + length.x + side.x / 3.0f * (float)i;
        pos.z = corner.z + length.z + side.z / 3.0f * (float)i;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        worlddevastator_CreateDustEmitter(&pos);
    }
    /* the two along: at one, two and three fifths */
    for (i = 1; i < 4; i++) {
        pos.x = length.x / 5.0f * (float)i + corner.x;
        pos.z = length.z / 5.0f * (float)i + corner.z;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        worlddevastator_CreateDustEmitter(&pos);
        pos.x = corner.x + side.x + length.x / 5.0f * (float)i;
        pos.z = corner.z + side.z + length.z / 5.0f * (float)i;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        worlddevastator_CreateDustEmitter(&pos);
    }
}

/* Creates an emitter at pos of four sprites, two a second, that rise and grow from 10 to 15 in the three
   seconds each lives: spray where the ground at pos is liquid, else dust. */
void __cdecl worlddevastator_CreateDustEmitter(hal_vec3 *pos)
{
    float start_size;
    float end_size;
    particle_desc desc;

    start_size = 10.0f;
    end_size = 15.0f;
    desc.cull_radius = 5.0f;
    desc.pos = *pos;
    desc.velocity.x = 0.0f;
    desc.velocity.y = -3.0f;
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
    desc.rate = 2.0f;
    desc.rate_random = 0.0f;
    desc.rate_decay = 0.0f;
    desc.life = 3.0f;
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
    desc.count = 4;
    desc.mesh_flags = EFFECT_MESH_FORMAT;
    desc.flags = PARTICLE_TRANSPARENT;
    particle_CreateEmitter(&desc);
}

/* Levels the World Devastator on the ground, at up to three degrees a second, and in the same time presses it
   down: ScaleY goes to ScaleYMin, nine tenths of the full scale, in about three seconds.
   note: once it is nearly level, or when it lies exactly upside down, ScaleY stays where it is too. */
void __cdecl worlddevastator_UpdateCrashed(WDEV_OBJECT_VARS *wdev, float dt)
{
    hal_vec3 rotated;
    hal_vec3 world_down;
    float angle; /* between the two down vectors; its cosine first */

    world_down.x = 0.0f;
    world_down.y = 1.0f;
    world_down.z = 0.0f;
    angle = hal_vec_Dot(&world_down, &wdev->common.down);
    if (angle < 0.9996f) {
        hal_vec_Cross(&wdev->TiltAxis, &wdev->common.down, &world_down);
        if (hal_vec_Length(&wdev->TiltAxis) > 1e-05f) {
            angle = hal_Acos(angle) * DEG_PER_RAD;
            if (3.0f * dt < angle) {
                angle = 3.0f * dt;
            }
            hal_quat_SetAxisAngleNormalized(&wdev->TiltQuat, &wdev->TiltAxis, angle);
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.dir, &rotated);
            wdev->common.dir = rotated;
            hal_quat_RotateVector(&wdev->TiltQuat, &wdev->common.down, &rotated);
            wdev->common.down = rotated;
            obj_common_Orthonormalize(&wdev->common);
            wdev->ScaleY -= (wdev->scale - wdev->ScaleYMin) * dt * 0.33f;
            if (wdev->ScaleY < wdev->ScaleYMin) {
                wdev->ScaleY = wdev->ScaleYMin;
            }
        }
    }
}

/* Lets the vacuum suck something up from the ground, every 0.4 seconds, where the original counts each call as a
   thirtieth of one: up to ten pieces of debris (worlddevastator_DebrisHandler) and forty sprites of dust, from
   the ground under a place in front of one of the model's intakes. The intakes are the points "vacu0", "vacu1",
   "vacu2", "vacu4" and "vacu5", chosen at random, the first three times as often as each other one. Two forces
   act on each emitter: one pulls to the intake, the other, a weaker one three units in front of it, pushes
   away. */
void __cdecl worlddevastator_SpawnVacuumDebris(WDEV_OBJECT_VARS *wdev)
{
    ushort emitter;
    particle_desc desc;
    float random;
    float start_size;
    float end_size;
    hal_vec3 ground_pos;
    char point_name[8];
    obj_common point;

    wdev->DebrisTimer -= frame_time_Frames(frame_time_GetStep()) / 30.0f;
    if (wdev->DebrisTimer <= 0.0f) {
        wdev->DebrisTimer = 0.4f;
        point_name[0] = 'v';
        point_name[1] = 'a';
        point_name[2] = 'c';
        point_name[3] = 'u';
        point_name[4] = (char)(rand() % 7 + '0');
        if (point_name[4] == '3' || point_name[4] == '6') {
            point_name[4] = '0';
        }
        point_name[5] = '\0';
        object_GetPoint(wdev->inst, point_name, 0, &point, NULL, 0);
        ground_pos.x = point.dir.x * 6.0f + point.pos.x;
        ground_pos.z = point.dir.z * 6.0f + point.pos.z;
        ground_pos.y = hmap_GetHeight(ground_pos.x, ground_pos.z, &hmap_reserved, NULL);

        /* note: an emitter keeps pointers to its forces, so these new ones act on the emitters of the calls
           before too, as long as those live */
        /* on the debris: */
        wdev->DebrisAttached[0].pos = point.pos;
        wdev->DebrisAttached[0].accel.x = 0.0f;
        wdev->DebrisAttached[0].accel.y = 0.0f;
        wdev->DebrisAttached[0].accel.z = 0.0f;
        wdev->DebrisAttached[0].radius_sq = 144.0f;
        wdev->DebrisAttached[0].pull = 60.0f;
        wdev->DebrisAttached[0].positional = true;
        wdev->DebrisAttached[1].pos.x = point.dir.x * 3.0f + point.pos.x;
        wdev->DebrisAttached[1].pos.y = point.dir.y * 3.0f + point.pos.y;
        wdev->DebrisAttached[1].pos.z = point.dir.z * 3.0f + point.pos.z;
        wdev->DebrisAttached[1].accel.x = 0.0f;
        wdev->DebrisAttached[1].accel.y = 0.0f;
        wdev->DebrisAttached[1].accel.z = 0.0f;
        wdev->DebrisAttached[1].radius_sq = 60.0f;
        wdev->DebrisAttached[1].pull = -24.0f;
        wdev->DebrisAttached[1].positional = true;
        /* on the dust: */
        wdev->DebrisAttached[2].pos = point.pos;
        wdev->DebrisAttached[2].accel.x = 0.0f;
        wdev->DebrisAttached[2].accel.y = 0.0f;
        wdev->DebrisAttached[2].accel.z = 0.0f;
        wdev->DebrisAttached[2].radius_sq = 160.0f;
        wdev->DebrisAttached[2].pull = 80.0f;
        wdev->DebrisAttached[2].positional = true;
        wdev->DebrisAttached[3].pos.x = point.dir.x * 3.0f + point.pos.x;
        wdev->DebrisAttached[3].pos.y = point.dir.y * 3.0f + point.pos.y;
        wdev->DebrisAttached[3].pos.z = point.dir.z * 3.0f + point.pos.z;
        wdev->DebrisAttached[3].accel.x = 0.0f;
        wdev->DebrisAttached[3].accel.y = 0.0f;
        wdev->DebrisAttached[3].accel.z = 0.0f;
        wdev->DebrisAttached[3].radius_sq = 60.0f;
        wdev->DebrisAttached[3].pull = -35.0f;
        wdev->DebrisAttached[3].positional = true;

        start_size = (float)((RANDOM_UP_TO(1.5f) + 0.5) * 0.7f);
        end_size = (float)((RANDOM_UP_TO(1.5f) + 0.5) * 0.3f);
        desc.cull_radius = 5.0f;
        desc.pos = ground_pos;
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
        desc.radius = 2.0f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.rate = 10.0f;
        desc.rate_random = 0.0f;
        desc.rate_decay = 0.0f;
        desc.life = 1.8f;
        desc.life_random = 0.0f;
        desc.drag = 0.8f;
        desc.field_0x58 = 1.0f;
        desc.field_0x5c = 0.0f;
        desc.frames = &particle_mats[14];
        desc.num_frames = 1;
        desc.colors = particle_colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.start_size = (ushort)(int)(256.0f * start_size);
        desc.end_size = (ushort)(int)(256.0f * end_size);
        desc.count = (ushort)(int)desc.rate;
        desc.mesh_flags = EFFECT_MESH_FORMAT;
        desc.flags = PARTICLE_TRANSPARENT;
        desc.flags |= PARTICLE_OBJECT;
        desc.handler = worlddevastator_DebrisHandler;
        emitter = particle_CreateEmitter(&desc);
        particle_AddAttachment(emitter, &wdev->DebrisAttached[0]);
        particle_AddAttachment(emitter, &wdev->DebrisAttached[1]);

        random = (float)(RANDOM_UP_TO(1.0f) + 0.6f);
        start_size = 0.7f * random;
        end_size = 0.1f;
        desc.cull_radius = 5.0f;
        desc.pos = ground_pos;
        desc.velocity.x = 0.0f;
        desc.velocity.y = -1.8f;
        desc.velocity.z = 0.0f;
        desc.speed_random = 0.0f;
        desc.dir.x = 0.0f;
        desc.dir.y = 0.0f;
        desc.dir.z = 1.0f;
        desc.side.x = 1.0f;
        desc.side.y = 0.0f;
        desc.side.z = 0.0f;
        desc.radius = 0.8f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.rate = 40.0f;
        desc.rate_random = 0.0f;
        desc.rate_decay = 0.0f;
        desc.life = 1.0f;
        desc.life_random = 0.0f;
        desc.drag = 0.8f;
        desc.field_0x58 = 1.0f;
        desc.field_0x5c = 0.0f;
        desc.frames = &particle_mats[14];
        desc.num_frames = 1;
        desc.colors = particle_colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.start_size = (ushort)(int)(256.0f * start_size);
        desc.end_size = (ushort)(int)(256.0f * end_size);
        desc.count = (ushort)(int)desc.rate;
        desc.mesh_flags = EFFECT_MESH_FORMAT;
        desc.flags = PARTICLE_TRANSPARENT;
        emitter = particle_CreateEmitter(&desc);
        particle_AddAttachment(emitter, &wdev->DebrisAttached[2]);
        particle_AddAttachment(emitter, &wdev->DebrisAttached[3]);
    }
}

/* The message handler of a piece of debris that the vacuum sucks up, a particle of the emitter that
   worlddevastator_SpawnVacuumDebris creates: the model "debris1", which spins about a random axis at up to 180
   degrees a second either way. data is a particle_msg for MSG_NEW and MSG_DRAW, the only messages that use it.
   Returns 1 always. */
int __cdecl worlddevastator_DebrisHandler(message_obj *obj, ushort msg, void *data)
{
    WDEV_DEBRIS_OBJECT_VARS *debris = obj->data;
    particle_msg *new_msg;
    particle_msg *draw_msg;
    hal_quat rot;
    float dt;
    float scale; /* for MSG_NEW its change over the particle's life */

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        debris->inst = object_CreateInstance("debris1");
        if (debris->inst == NULL) {
            _assert("debris->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 1450);
        }
        debris->common.pos.x = new_msg->emitter->desc.pos.x + new_msg->particle->pos.x;
        debris->common.pos.y = new_msg->emitter->desc.pos.y + new_msg->particle->pos.y;
        debris->common.pos.z = new_msg->emitter->desc.pos.z + new_msg->particle->pos.z;
        debris->common.dir.x = 0.0f;
        debris->common.dir.y = 0.0f;
        debris->common.dir.z = 1.0f;
        debris->common.down.x = 0.0f;
        debris->common.down.y = 1.0f;
        debris->common.down.z = 0.0f;
        debris->Scale = (float)new_msg->emitter->desc.start_size / 256.0f * 0.2f;
        scale = (float)new_msg->emitter->desc.end_size / 256.0f * 0.2f - debris->Scale;
        if (new_msg->particle->life != 0.0f) {
            debris->ScaleRate = scale / new_msg->particle->life;
        } else {
            debris->ScaleRate = 0.0f;
        }
        do {
            debris->SpinAxis.x = RANDOM_PLUS_MINUS(1.0f);
            debris->SpinAxis.y = RANDOM_PLUS_MINUS(1.0f);
            debris->SpinAxis.z = RANDOM_PLUS_MINUS(1.0f);
        } while (hal_vec_Length(&debris->SpinAxis) == 0.0f);
        hal_vec_Normalize(&debris->SpinAxis);
        debris->SpinSpeed = RANDOM_PLUS_MINUS(180.0f);
        break;

    case MSG_DELETE:
        object_FreeInstance(debris->inst);
        break;

    case MSG_DRAW:
        draw_msg = data;
        dt = draw_msg->dt;
        debris->common.pos.x = draw_msg->emitter->desc.pos.x + draw_msg->particle->pos.x;
        debris->common.pos.y = draw_msg->emitter->desc.pos.y + draw_msg->particle->pos.y;
        debris->common.pos.z = draw_msg->emitter->desc.pos.z + draw_msg->particle->pos.z;
        hal_quat_SetAxisAngle(&rot, &debris->SpinAxis, debris->SpinSpeed * dt);
        hal_quat_RotateVector(&rot, &debris->common.dir, &debris->common.dir);
        hal_quat_RotateVector(&rot, &debris->common.down, &debris->common.down);
        /* note: the new scale is not stored, and dt is only the time since the last draw, so the piece stays
           near its first size instead of going over to the emitter's end_size */
        scale = debris->ScaleRate * dt + debris->Scale;
        if (scale != 0.0f) {
            obj_common_MakeMatrix(&debris->inst->parts[0].matrix, &debris->common, scale);
            object_DrawInstance(draw_msg->draw->view, debris->inst, &debris->common.pos, 1.0f);
        }
        break;
    }
    return 1;
}

/* a random number from -range up to, but not reaching, range */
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

/* The message handler of a World Devastator's gun of any type. The gun keeps the place and the direction
   it was created with relative to the object ParentID, whose placement and velocity it reads on each
   update. Out of health, it sends that object AI_EVENT_PART_LOST, goes through two small blasts, and
   deletes itself with a large one. Returns 1. */
int __cdecl worlddevastator_GunHandler(message_obj *obj, ushort msg, void *data)
{
    WDEV_GUN_OBJECT_VARS *wgun;

    wgun = obj->data;
    switch (msg) {
    case MSG_NEW: {
        WDEV_GUN_NEW_MSG *gun_msg;
        char *model;
        float invScale;
        obj_common *parent;
        hal_matrix parentMtx;
        hal_matrix invMtx;
        hal_vec3 offset;
        obj_common rel;

        gun_msg = data;
        model = NULL;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(WDEV_GUN_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(WDEV_GUN_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2266);
        }
        wgun->l3dParam = gun_msg->l3dParam;
        switch (gun_msg->Type) {
        case WDEV_GUN_TPT:
            model = "tpt";
            break;
        case WDEV_GUN_BTG:
            model = "btg";
            break;
        case WDEV_GUN_SDH:
            model = "sdh";
            break;
        case WDEV_GUN_SPT:
            model = "spt";
            break;
        case WDEV_GUN_BTM:
            model = "btm";
            break;
        }
        wgun->inst = object_CreateInstance(model);
        if (wgun->inst == NULL) {
            _assert("wgun->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2280);
        }
        wgun->Type = gun_msg->Type;
        wgun->common = gun_msg->common;
        wgun->common.vel.x = wgun->common.vel.y = wgun->common.vel.z = 0.0f;
        invScale = 1.0f / wgun->inst->obj->scale;
        wgun->scale = invScale * gun_msg->scale;
        obj_common_MakeMatrix(&wgun->inst->parts[0].matrix, &wgun->common, wgun->scale);
        obj->common = &wgun->common;
        obj->inst = wgun->inst;
        wgun->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        wgun->side_node = message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        wgun->tnode_Top =
            object_FindTNode(wgun->inst, worlddevastator_gun_types[wgun->Type].TopName, &wgun->tmpl_Top);
        wgun->tnode_Barrel =
            object_FindTNode(wgun->inst, worlddevastator_gun_types[wgun->Type].BarrelName, &wgun->tmpl_Barrel);
        wgun->tnode_Rohr =
            object_FindTNode(wgun->inst, worlddevastator_gun_types[wgun->Type].RohrName, &wgun->tmpl_Rohr);
        wgun->Yaw = 0.0f;
        wgun->Pitch = 0.0f;
        wgun->radius = wgun->inst->obj->radius * wgun->scale;
        ai_sys_Create(&wgun->ai, 0, obj, worlddevastator_InitGunAI, NULL);

        /* RelMatrix: the gun's placement as seen from the parent */
        wgun->ParentID = gun_msg->ParentID;
        parent = message_GetCommon(gun_msg->ParentID);
        obj_common_MakeMatrix(&parentMtx, parent, 1.0f);
        parentMtx.pos[0] = parentMtx.pos[1] = parentMtx.pos[2] = 0.0f;
        hal_mtx_Invert(&invMtx, &parentMtx);
        offset.x = wgun->common.pos.x - parent->pos.x;
        offset.y = wgun->common.pos.y - parent->pos.y;
        offset.z = wgun->common.pos.z - parent->pos.z;
        hal_mtx_TransformPoint(&invMtx, &offset, &rel.pos);
        hal_mtx_TransformPoint(&invMtx, &wgun->common.dir, &rel.dir);
        hal_mtx_TransformPoint(&invMtx, &wgun->common.down, &rel.down);
        obj_common_MakeMatrix(&wgun->RelMatrix, &rel, 1.0f);
        break;
    }

    case MSG_DELETE:
        ai_sys_Destroy(&wgun->ai);
        object_FreeInstance(wgun->inst);
        break;

    case MSG_UPDATE: {
        float dt;
        obj_common *parent;
        hal_matrix parentMtx;
        hal_matrix worldMtx;

        dt = *(float *)data;
        parent = message_GetCommon(wgun->ParentID);
        obj_common_MakeMatrix(&parentMtx, parent, 1.0f);
        hal_mtx_Multiply(&parentMtx, &wgun->RelMatrix, &worldMtx);
        obj_common_SetFromMatrix(&wgun->common, &worldMtx);
        wgun->common.vel = parent->vel;
        switch (wgun->State) {
        case WDEV_GUN_STATE_ACTIVE:
            worlddevastator_UpdateGunRecoil(wgun, dt * 4.0f);
            ai_UpdateTarget(wgun->ai, wgun->l3dParam->TargetClass, wgun->l3dParam->TargetClass2, dt);
            worlddevastator_AimGun(wgun, dt);
            if (worlddevastator_IsTargetInGunCone(wgun) == true) {
                ai_UpdateGun(wgun->ai, dt, 0, 0);
            }
            break;

        case WDEV_GUN_STATE_EXPLODING:
            worlddevastator_UpdateGunRecoil(wgun, dt * 4.0f);
            wgun->ExplosionTimer -= dt;
            if (wgun->ExplosionTimer <= 0.0f) {
                wgun->Explosions--;
                if (wgun->Explosions > 0) {
                    hal_vec3 blastPos;

                    wgun->ExplosionTimer = (float)(rand() % 3) * 0.033333335f;
                    sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 24.0f, 0.4f, 0, FX_ARMOR_HIT, 126,
                                  60);
                    blastPos.x = RANDOM_PLUS_MINUS(wgun->radius / 2.0f) + wgun->common.pos.x;
                    blastPos.y = (float)(wgun->common.pos.y - fabs(RANDOM_PLUS_MINUS(wgun->radius / 2.0f)));
                    blastPos.z = RANDOM_PLUS_MINUS(wgun->radius / 2.0f) + wgun->common.pos.z;
                    explosions_CreateDefaultExplosion(&blastPos);
                } else {
                    explosions_CreateExplosion(&wgun->common.pos, wgun->radius * 5.0f);
                    sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 24.0f, 0.6f, 0,
                                  FX_EXPLOSION, 125, 80);
                    message_DeleteObject(obj->id);
                    return 1;
                }
            }
            break;
        }
        ai_sys_CheckRemove(wgun->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;
        hal_matrix *mtx;
        hob_tnode *tmpl;

        draw = data;
        obj_common_MakeMatrix(&wgun->inst->parts[0].matrix, &wgun->common, wgun->scale);
        switch (wgun->Type) {
        default:
            mtx = &wgun->tnode_Top->matrix;
            tmpl = wgun->tmpl_Top;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateY(mtx, wgun->Yaw);
            TNODE_END_MATRIX(mtx, tmpl);

            mtx = &wgun->tnode_Barrel->matrix;
            tmpl = wgun->tmpl_Barrel;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateX(mtx, wgun->Pitch);
            TNODE_END_MATRIX(mtx, tmpl);

            mtx = &wgun->tnode_Rohr->matrix;
            tmpl = wgun->tmpl_Rohr;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_Translate(mtx, 0.0f, 0.0f,
                              wgun->RecoilAmount * worlddevastator_gun_types[wgun->Type].Recoil);
            TNODE_END_MATRIX(mtx, tmpl);
            break;

        case WDEV_GUN_BTM: /* the barrel and the "Rohr" are the two arms; this launcher shows no recoil */
            mtx = &wgun->tnode_Top->matrix;
            tmpl = wgun->tmpl_Top;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateY(mtx, wgun->Yaw);
            TNODE_END_MATRIX(mtx, tmpl);

            mtx = &wgun->tnode_Barrel->matrix;
            tmpl = wgun->tmpl_Barrel;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateX(mtx, wgun->Pitch);
            TNODE_END_MATRIX(mtx, tmpl);

            mtx = &wgun->tnode_Rohr->matrix;
            tmpl = wgun->tmpl_Rohr;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateX(mtx, wgun->Pitch);
            TNODE_END_MATRIX(mtx, tmpl);
            break;

        case WDEV_GUN_SDH: /* the top stands still, and the barrel turns both ways */
            mtx = &wgun->tnode_Barrel->matrix;
            tmpl = wgun->tmpl_Barrel;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_RotateX(mtx, wgun->Pitch);
            hal_mtx_RotateY(mtx, wgun->Yaw);
            TNODE_END_MATRIX(mtx, tmpl);

            mtx = &wgun->tnode_Rohr->matrix;
            tmpl = wgun->tmpl_Rohr;
            TNODE_BEGIN_MATRIX(mtx, tmpl);
            hal_mtx_Translate(mtx, 0.0f, 0.0f,
                              wgun->RecoilAmount * worlddevastator_gun_types[wgun->Type].Recoil);
            TNODE_END_MATRIX(mtx, tmpl);
            break;
        }
        object_DrawInstance(draw->view, wgun->inst, &wgun->common.pos, wgun->radius);
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(wgun->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 24.0f, 0.4f, 0, FX_ARMOR_HIT, 126, 60);
            if (ai_ApplyDamage(wgun->ai, hit->Damage) <= 0) {
                AI_EVENT_MSG event;

                wgun->State = WDEV_GUN_STATE_EXPLODING;
                wgun->Explosions = 3;
                wgun->ExplosionTimer = 0.0f;
                message_LeaveGroup(wgun->hit_node, obj);
                message_LeaveGroup(wgun->side_node, obj);
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    wgun->l3dParam->DestroyEvent.SetFlag, wgun->l3dParam->DestroyEvent.SetFlag_to,
                    wgun->l3dParam->DestroyEvent.ModCount, wgun->l3dParam->DestroyEvent.ModAmount,
                    wgun->l3dParam->DestroyEvent_ModCount2, wgun->l3dParam->DestroyEvent_ModAmount2);
                ai_ClearTarget(wgun->ai);
                ai_MakeUntargetable(obj);
                event.Type = AI_EVENT_PART_LOST;
                event.Kind.Part.ID = obj->id;
                event.Kind.Part.Kind = WDEV_PART_GUN;
                message_Send(wgun->ParentID, MSG_AI_EVENT, &event);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}

/* Sets up the AI that ai_sys_Create has made for a gun, from the gun's level record and Type, which have
   to be set: state, health, turning speed, recoil, targeting, side, and gun 0 with the fire function of
   the type. For all types but the missile launcher, the view and the fire cone reach no farther than 50 in
   the record's units, 12.5 in the world's, and no wider than 70 degrees to each side, whatever the record
   says. vars and data are not read. */
void __cdecl worlddevastator_InitGunAI(message_obj *obj, void *vars, void *data)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    l3d_wdev_gun *l3dParam;
    float viewAngle;
    float viewRange;
    float fireAngle;
    float fireRange;

    wgun = obj->data;
    l3dParam = wgun->l3dParam;
    wgun->State = WDEV_GUN_STATE_ACTIVE;
    /* no generator made it, but so the AI keeps a health of its own: guns of a type share the level record */
    wgun->ai->FromGenerator = true;
    ai_SetupHealth(wgun->ai, l3dParam->Health, NULL);
    wgun->TrackingSpeed = l3dParam->TrackingSpeed[game_difficulty];
    wgun->TrackingSpeed *= 30.0f;
    if (!(wgun->TrackingSpeed > 0.0f)) {
        _assert("wgun->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 336);
    }
    wgun->RecoilTime = 1.0f;
    wgun->RecoilAmount = 0.0f;
    wgun->ShotPoint = 0;
    viewAngle = l3dParam->ViewAngle[game_difficulty];
    viewRange = l3dParam->ViewRange[game_difficulty];
    fireAngle = l3dParam->FireAngle[game_difficulty];
    fireRange = l3dParam->FireRange[game_difficulty];
    if (wgun->Type != WDEV_GUN_BTM) {
        if (viewRange > 50.0f) {
            viewRange = 50.0f;
        }
        if (fireRange > 50.0f) {
            fireRange = 50.0f;
        }
        if (viewAngle > 70.0f) {
            viewAngle = 70.0f;
        }
        if (fireAngle > 70.0f) {
            fireAngle = 70.0f;
        }
    }
    ai_SetupTargeting(wgun->ai, viewAngle, viewRange, fireAngle, fireRange);
    switch (wgun->Type) {
    case WDEV_GUN_TPT:
        ai_SetupGun(wgun->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    worlddevastator_FireTpt, 0, worlddevastator_gun_types[wgun->Type].ShotSpeed, 15.0f, 0.0f);
        break;
    case WDEV_GUN_BTG:
        ai_SetupGun(wgun->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    worlddevastator_FireBtg, 0, worlddevastator_gun_types[wgun->Type].ShotSpeed, 15.0f, 0.0f);
        break;
    case WDEV_GUN_SDH:
        ai_SetupGun(wgun->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    worlddevastator_FireSdh, 0, worlddevastator_gun_types[wgun->Type].ShotSpeed, 15.0f, 0.0f);
        break;
    case WDEV_GUN_SPT:
        ai_SetupGun(wgun->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    worlddevastator_FireSpt, 0, worlddevastator_gun_types[wgun->Type].ShotSpeed, 15.0f, 0.0f);
        break;
    case WDEV_GUN_BTM:
        ai_SetupGun(wgun->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    worlddevastator_FireBtm, 0, worlddevastator_gun_types[wgun->Type].ShotSpeed, 50.0f, 0.0f);
        wgun->MissilesLeft = l3dParam->Missiles[game_difficulty];
        break;
    }
    ai_SetSide(wgun->ai, SIDE_ENEMY);
}

/* Fire function of the guns of type WDEV_GUN_TPT: fires a laser from each of the two points "a_b" at once,
   when both lines of fire are clear (a target or the ground ahead does not block one), and plays one sound
   and starts the recoil for the pair; else does nothing. shot is not read. Returns 0. */
int __cdecl worlddevastator_FireTpt(message_obj *obj, int shot)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    obj_common muzzle0;
    obj_common muzzle1;
    hal_matrix mtx;
    float blockDist0;
    float blockDist1;

    wgun = obj->data;
    object_GetPoint(wgun->inst, "a_b", 0, &muzzle0, &mtx, 0);
    object_GetPoint(wgun->inst, "a_b", 1, &muzzle1, &mtx, 1);
    if (ai_IsLineOfFireClearAhead(wgun->ai, &muzzle0, 0.5f, 0, &blockDist0) == true &&
        ai_IsLineOfFireClearAhead(wgun->ai, &muzzle1, 0.5f, 0, &blockDist1) == true) {
        ai_FireWeapon(wgun->ai, 2, &muzzle0, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, blockDist0);
        ai_FireWeapon(wgun->ai, 2, &muzzle1, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, blockDist1);
        sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 12.0f, 0.3f, 0, FX_GTURRET_LASER, 110, 60);
        wgun->RecoilTime = 0.0f;
    }
    return 0;
}

/* The fire function of gun type 2 (model "sdh"): fires a laser from each of the two gun points at once
   and starts the recoil, when both lines of fire are clear; else does nothing. shot is not read.
   Returns 0. */
int __cdecl worlddevastator_FireSdh(message_obj *obj, int shot)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    obj_common muzzle0;
    obj_common muzzle1;
    hal_matrix mtx;
    float block_dist0;
    float block_dist1;

    wgun = obj->data;
    object_GetPoint(wgun->inst, "a_b", 0, &muzzle0, &mtx, 0);
    object_GetPoint(wgun->inst, "a_b", 1, &muzzle1, &mtx, 1);
    if (ai_IsLineOfFireClearAhead(wgun->ai, &muzzle0, 0.5f, 0, &block_dist0) == true
        && ai_IsLineOfFireClearAhead(wgun->ai, &muzzle1, 0.5f, 0, &block_dist1) == true) {
        ai_FireWeapon(wgun->ai, 2, &muzzle0, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, block_dist0);
        ai_FireWeapon(wgun->ai, 2, &muzzle1, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, block_dist1);
        sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 12.0f, 0.3f, 0, FX_GTURRET_LASER, 110, 60);
        wgun->RecoilTime = 0.0f;
    }
    return 0;
}

/* The fire function of gun type 3 (model "spt"): a salvo of three lasers, 1/15 second apart. Fires one from
   the gun point of the number shot and starts the recoil, when the line of fire is clear, and has the next
   of the salvo queued unless shot is 2, the last. Returns 0. */
int __cdecl worlddevastator_FireSpt(message_obj *obj, int shot)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    obj_common muzzle;
    float block_dist;

    wgun = obj->data;
    switch (shot) {
    default:
        ai_QueueGunShot(wgun->ai, 0.06666667f, 0);
        object_GetPoint(wgun->inst, "a_b_c", shot, &muzzle, NULL, 0);
        break;
    case 2:
        object_GetPoint(wgun->inst, "a_b_c", shot, &muzzle, NULL, 0);
        break;
    }
    if (ai_IsLineOfFireClearAhead(wgun->ai, &muzzle, 0.5f, 0, &block_dist) == true) {
        ai_FireWeapon(wgun->ai, 2, &muzzle, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 12.0f, 0.3f, 0, FX_GTURRET_LASER, 110, 60);
        wgun->RecoilTime = 0.0f;
    }
    return 0;
}

/* The fire function of gun type 1 (model "btg"): a pair of lasers, 1/30 second apart. Fires one from the gun
   point of the number shot, 0 or 1, and starts the recoil, when the line of fire is clear; shot 0 has the
   second queued. Returns 0. */
int __cdecl worlddevastator_FireBtg(message_obj *obj, int shot)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    obj_common muzzle;
    float block_dist;

    wgun = obj->data;
    switch (shot) {
    case 0:
        ai_QueueGunShot(wgun->ai, 0.033333335f, 0);
        /* fall through */
    case 1:
        object_GetPoint(wgun->inst, "a_b", shot, &muzzle, NULL, 0);
        break;
    }
    /* note: with any other shot, muzzle would be used without having been set */
    if (ai_IsLineOfFireClearAhead(wgun->ai, &muzzle, 0.5f, 0, &block_dist) == true) {
        ai_FireWeapon(wgun->ai, 2, &muzzle, &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                      worlddevastator_gun_types[wgun->Type].ShotSpeed, block_dist);
        sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 12.0f, 0.3f, 0, FX_GTURRET_LASER, 110, 60);
        wgun->RecoilTime = 0.0f;
    }
    return 0;
}

/* The fire function of gun type 4 (model "btm"), the missile launcher: fires a missile from the next of its
   four points when the line of fire is clear, and with Homing in the level record tells it the target and a
   delay. Fires nothing, and stays at its point, while a flag the level record names is not set or a counter it
   names is too low, or when the target is below a quarter of the record's HeightLimit (y points down); with the
   line of fire blocked it goes on to the next point without a shot. The AI has to have a target once flag and
   counter allow the shot. shot is not read. Returns 1 when this call fires the last missile,
   after which the gun is not fired again, else 0. */
int __cdecl worlddevastator_FireBtm(message_obj *obj, int shot)
{
    WDEV_GUN_OBJECT_VARS *wgun;
    obj_common muzzle; /* the target's placement first */
    float block_dist;
    int empty;

    wgun = obj->data;
    empty = 0;
    if ((wgun->l3dParam->ValidateFlag != 0 && !game_flags[wgun->l3dParam->ValidateFlag])
        || (wgun->l3dParam->ValidateCounter != 0
            && game_counters[wgun->l3dParam->ValidateCounter] < wgun->l3dParam->ValidateCount)) {
        return 0;
    }
    if (ai_GetTargetCommon(wgun->ai, &muzzle)->pos.y > wgun->l3dParam->HeightLimit * 0.25f) {
        return 0;
    }
    object_GetPoint(wgun->inst, wgun->ShotPoint < 2 ? "a_b" : "c_d", wgun->ShotPoint & 1, &muzzle, NULL, 0);
    wgun->ShotPoint = (short)((wgun->ShotPoint + 1) % 4);
    if (ai_IsLineOfFireClearAhead(wgun->ai, &muzzle, 0.5f, 0, &block_dist) == true) {
        MISSILE_MSG mc;
        ushort missile;

        mc.Type = WEAPON_SET_TARGET;
        mc.TargetID = ai_GetTargetID(wgun->ai);
        mc.SteerInterval = 0.0f;
        mc.SteerInterval = wgun->l3dParam->SteerInterval[game_difficulty] * 0.033333335f; /* from 1/30 seconds */
        mc.MaxActiveTime = 0.0f;
        mc.MaxSpeed = 0.0f;
        mc.TurnRate = -1.0f;
        mc.AvoidGround = 0;
        missile = ai_FireWeapon(wgun->ai, WEAPON_ENEMY_MISSILE, &muzzle,
                                &worlddevastator_gun_types[wgun->Type].ShotScale, 0,
                                worlddevastator_gun_types[wgun->Type].ShotSpeed, block_dist);
        if (wgun->l3dParam->Homing) {
            message_Send(missile, MSG_WEAPON_SET, &mc);
            mc.Type = WEAPON_SET_HOMING_DELAY;
            mc.Value = wgun->l3dParam->HomingDelay;
            message_Send(missile, MSG_WEAPON_SET, &mc);
        }
        sndAddEmitter(NULL, &wgun->common.pos.x, &wgun->common.vel.x, 12.0f, 0.3f, 0, FX_GTURRET_LASER, 110, 60);
        wgun->MissilesLeft--;
        if (wgun->MissilesLeft == 0) {
            empty = 1;
        }
    }
    return empty;
}

/* Turns the gun (Yaw and Pitch, in degrees) towards where a shot would meet the target, by at most
   TrackingSpeed degrees a second, and keeps both within the limits of the gun's type. A gun that is no more
   than 0.001 degrees off stays as it is. Without a target in view the AI's target is dropped and the gun does not
   move. */
void __cdecl worlddevastator_AimGun(WDEV_GUN_OBJECT_VARS *wgun, float dt)
{
    if (ai_HasTarget(wgun->ai) == true && ai_IsTargetInView(wgun->ai) == true) {
        obj_common target_common;
        obj_common *target;
        hal_vec3 lead_pos;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_vec3 aim_vec;    /* the way to the target in the gun's own space, then where the gun points */
        hal_vec3 target_dir; /* the direction to the target there, then the gun's new direction */
        hal_vec3 vec;        /* the axis of the turn, then the new direction without its height, without its yaw */
        hal_quat rot;
        float angle;

        target = ai_GetTargetCommon(wgun->ai, &target_common);
        ai_LeadTarget(&wgun->common, target, worlddevastator_gun_types[wgun->Type].ShotSpeed, &lead_pos);
        obj_common_MakeMatrix(&mtx, &wgun->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &lead_pos, &aim_vec);
        aim_vec.x += worlddevastator_gun_types[wgun->Type].GunOffset[0] * wgun->scale;
        aim_vec.y += worlddevastator_gun_types[wgun->Type].GunOffset[1] * wgun->scale;
        aim_vec.z += worlddevastator_gun_types[wgun->Type].GunOffset[2] * wgun->scale;
        hal_vec_NormalizeCopy(&target_dir, &aim_vec);
        hal_mtx_SetRotateX(&mtx, wgun->Pitch);
        hal_mtx_RotateY(&mtx, wgun->Yaw);
        hal_mtx_TransformPoint(&mtx, &worlddevastator_forward, &aim_vec);
        angle = hal_Acos(hal_vec_Dot(&aim_vec, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (wgun->TrackingSpeed * dt < angle) {
                angle = wgun->TrackingSpeed * dt;
            }
            hal_vec_Cross(&vec, &aim_vec, &target_dir);
            hal_vec_Normalize(&vec);
            hal_quat_SetAxisAngle(&rot, &vec, angle);
            hal_quat_RotateVector(&rot, &aim_vec, &target_dir);
            vec.x = target_dir.x;
            vec.y = 0.0f;
            vec.z = target_dir.z;
            angle = worlddevastator_GetYaw(&worlddevastator_forward, &vec);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &target_dir, &vec);
            vec.x = 0.0f;
            wgun->Yaw = angle;
            wgun->Pitch = worlddevastator_GetPitch(&worlddevastator_forward, &vec);
            if (wgun->Yaw > worlddevastator_gun_types[wgun->Type].MaxYaw) {
                wgun->Yaw = worlddevastator_gun_types[wgun->Type].MaxYaw;
            } else if (wgun->Yaw < worlddevastator_gun_types[wgun->Type].MinYaw) {
                wgun->Yaw = worlddevastator_gun_types[wgun->Type].MinYaw;
            }
            if (wgun->Pitch > worlddevastator_gun_types[wgun->Type].MaxPitch) {
                wgun->Pitch = worlddevastator_gun_types[wgun->Type].MaxPitch;
            } else if (wgun->Pitch < worlddevastator_gun_types[wgun->Type].MinPitch) {
                wgun->Pitch = worlddevastator_gun_types[wgun->Type].MinPitch;
            }
        }
    } else {
        ai_ClearTarget(wgun->ai);
    }
}

/* Returns the angle between ref and dir in degrees, negative when the cross product of the two without their
   heights points to negative y: with ref along z, when dir.x is negative. The angle itself is the one in
   space, so it is a yaw only for two vectors without height. Neither vector has to be normalized. */
float __cdecl worlddevastator_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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

/* Returns the angle between ref and dir in degrees, negative when dir.y is positive, which is downwards. It is
   a pitch only for a level ref and a dir that has the same heading. Neither vector has to be normalized. */
float __cdecl worlddevastator_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Returns whether the gun's AI has a target and it is in the fire cone of the gun as it is aimed. The AI tests
   the cone from the object's placement, which gets the directions turned by Pitch and Yaw for the test and
   its old value back.
   note: Pitch and Yaw turn about the axes of the world, not about those of the gun's mounting. */
bool __cdecl worlddevastator_IsTargetInGunCone(WDEV_GUN_OBJECT_VARS *wgun)
{
    bool in_cone;
    obj_common saved_common;
    hal_matrix mtx;

    in_cone = false;
    if (ai_HasTarget(wgun->ai) == true) {
        saved_common = wgun->common;
        hal_mtx_SetRotateX(&mtx, wgun->Pitch);
        hal_mtx_RotateY(&mtx, wgun->Yaw);
        hal_mtx_TransformPoint(&mtx, &saved_common.dir, &wgun->common.dir);
        hal_mtx_TransformPoint(&mtx, &saved_common.down, &wgun->common.down);
        if (ai_IsTargetInFireCone(wgun->ai) == true) {
            in_cone = true;
        }
        wgun->common = saved_common;
    }
    return in_cone;
}

/* Moves the recoil on by dt, which the caller scales: RecoilTime runs from 0, where a shot sets it, to 1,
   while RecoilAmount rises from 0 to 1 until 0.2 and falls back to 0 until 1. Does nothing once RecoilTime
   is 1. */
void __cdecl worlddevastator_UpdateGunRecoil(WDEV_GUN_OBJECT_VARS *wgun, float dt)
{
    if (wgun->RecoilTime < 1.0f) {
        wgun->RecoilTime += dt;
        if (wgun->RecoilTime > 1.0f) {
            wgun->RecoilTime = 1.0f;
            wgun->RecoilAmount = 0.0f;
        } else if (wgun->RecoilTime < 0.2f) {
            wgun->RecoilAmount = wgun->RecoilTime * 5.0f;
        } else {
            wgun->RecoilAmount = 1.0f - (wgun->RecoilTime - 0.2f) * 1.25f;
        }
    }
}

/* The object handler of the World Devastator's shield generator (model "shldgen"), which MSG_NEW sets up from a
   WDEV_SHLD_GEN_NEW_MSG. It rides on its parent, the World Devastator, as it stood to it when it was created.
   Damage that leaves no health takes it out of the groups it can be hit and aimed at in and tells the parent;
   the next update blows it up and deletes it. The parent has to exist at MSG_NEW and at each MSG_UPDATE.
   Always returns 1. */
int __cdecl worlddevastator_ShldGenHandler(message_obj *obj, ushort msg, void *data)
{
    WDEV_SHLD_GEN_OBJECT_VARS *wgen;

    wgen = obj->data;
    switch (msg) {
    case MSG_NEW: {
        WDEV_SHLD_GEN_NEW_MSG *new_msg;
        float scale;
        obj_common *parent;
        hal_matrix parent_mtx;
        hal_matrix inv_mtx;
        hal_vec3 offset;
        obj_common rel; /* the placement in the parent's space; vel is not set */

        new_msg = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(WDEV_SHLD_GEN_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(WDEV_SHLD_GEN_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2679);
        }
        wgen->inst = object_CreateInstance("shldgen");
        if (wgen->inst == NULL) {
            _assert("wgen->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2682);
        }
        wgen->common = new_msg->common;
        wgen->common.vel.x = wgen->common.vel.y = wgen->common.vel.z = 0.0f;
        scale = 1.0f / wgen->inst->obj->scale;
        wgen->scale = scale * new_msg->scale;
        obj_common_MakeMatrix(&wgen->inst->parts[0].matrix, &wgen->common, wgen->scale);
        obj->common = &wgen->common;
        obj->inst = wgen->inst;
        wgen->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        wgen->side_node = message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        wgen->radius = wgen->inst->obj->radius * wgen->scale;
        /* note: ai_sys_Create takes its data for an OBJGEN_NEW_MSG and keeps two floats of the message's
           direction as the pointers to a generator's counters */
        ai_sys_Create(&wgen->ai, 0, obj, worlddevastator_InitShldGenAI, new_msg);

        wgen->ParentID = new_msg->ParentID;
        parent = message_GetCommon(new_msg->ParentID);
        obj_common_MakeMatrix(&parent_mtx, parent, 1.0f);
        parent_mtx.pos[0] = parent_mtx.pos[1] = parent_mtx.pos[2] = 0.0f;
        hal_mtx_Invert(&inv_mtx, &parent_mtx);
        offset.x = wgen->common.pos.x - parent->pos.x;
        offset.y = wgen->common.pos.y - parent->pos.y;
        offset.z = wgen->common.pos.z - parent->pos.z;
        hal_mtx_TransformPoint(&inv_mtx, &offset, &rel.pos);
        hal_mtx_TransformPoint(&inv_mtx, &wgen->common.dir, &rel.dir);
        hal_mtx_TransformPoint(&inv_mtx, &wgen->common.down, &rel.down);
        obj_common_MakeMatrix(&wgen->RelMatrix, &rel, 1.0f);
        wgen->snd_on = 1;
        sndAddEmitterEx(&wgen->loop_snd, &wgen->common.pos.x, &wgen->common.vel.x, 18.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_WDEV_PART_LOOP, 1,
                        125, 80);
        break;
    }

    case MSG_DELETE:
        if (wgen->snd_on == 1) {
            sndRemoveEmitter(&wgen->loop_snd);
        }
        ai_sys_Destroy(&wgen->ai);
        object_FreeInstance(wgen->inst);
        break;

    case MSG_UPDATE: {
        float dt;
        obj_common *parent;
        hal_matrix parent_mtx;
        hal_matrix world_mtx;

        dt = *(float *)data;
        (void)dt; /* note: read and not used */
        parent = message_GetCommon(wgen->ParentID);
        obj_common_MakeMatrix(&parent_mtx, parent, 1.0f);
        hal_mtx_Multiply(&parent_mtx, &wgen->RelMatrix, &world_mtx);
        obj_common_SetFromMatrix(&wgen->common, &world_mtx);
        wgen->common.vel = parent->vel;
        switch (wgen->State) {
        case SHLD_GEN_STATE_ACTIVE:
            break;
        case SHLD_GEN_STATE_DESTROYED: {
            int num_debris;
            int i;

            num_debris = rand() % 3 + 7;
            for (i = 0; i < num_debris; i++) {
                hal_vec3 debris_pos;
                hal_vec3 debris_vel;
                float debris_life;
                float debris_size;
                float debris_rate;

                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, wgen->radius / 3.0f, 60, 0, 0);
                debris_pos.x += wgen->common.pos.x;
                debris_pos.y += wgen->common.pos.y;
                debris_pos.z += wgen->common.pos.z;
                sfx_holger_ScaleRandom(&debris_vel, 1.5f, 3.0f);
                debris_life = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 320.0f) + 0.2f);
                debris_size = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 64.0f) + 1.5f);
                debris_rate = (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 12.8f) + 12.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, debris_rate, debris_size, debris_life);
                sfx_jens_CreateSparks(&debris_pos, 0.1f, 2.0f);
            }
            sfx_holger_CreateShock(SHOCK_EXPLOSION, &wgen->common.pos, NULL, NULL, wgen->scale * 25.0f,
                                   wgen->scale * 30.0f, 1.0f, 1.0f);
            sfx_holger_CreateShock(SHOCK_ION_EXPLOSION, &wgen->common.pos, NULL, NULL, wgen->scale * 22.0f,
                                   wgen->scale * 34.0f, 1.0f, 0.8f);
            explosions_CreateExplosion(&wgen->common.pos, wgen->radius * 4.0f);
            sndAddEmitter(NULL, &wgen->common.pos.x, &wgen->common.vel.x, 24.0f, 0.7f, 0, FX_EXPLOSION,
                          MAX_VOLUME, 80);
            message_DeleteObject(obj->id);
            return 1;
        }
        }
        ai_sys_CheckRemove(wgen->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        obj_common_MakeMatrix(&wgen->inst->parts[0].matrix, &wgen->common, wgen->scale);
        object_DrawInstance(draw->view, wgen->inst, &wgen->common.pos, wgen->radius);
        if (wgen->snd_on) {
            sndUpdateEmitter(&wgen->loop_snd, &wgen->common.pos.x, &wgen->common.vel.x, 125);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        /* once the health is below 0, damage of weapon 7 has no effect */
        if (hit->Weapon != 7 || ai_GetHealth(wgen->ai) >= 0) {
            sfx_jens_CreateHitEffect(hit);
            sndAddEmitter(NULL, &wgen->common.pos.x, &wgen->common.vel.x, 20.0f, 0.4f, 0, FX_ARMOR_HIT, 120, 60);
            if (ai_ApplyDamage(wgen->ai, hit->Damage) <= 0) {
                AI_EVENT_MSG event;

                wgen->State = SHLD_GEN_STATE_DESTROYED;
                message_LeaveGroup(wgen->hit_node, obj);
                message_LeaveGroup(wgen->side_node, obj);
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                ai_MakeUntargetable(obj);
                event.Type = AI_EVENT_PART_LOST;
                event.Kind.Part.ID = obj->id;
                event.Kind.Part.Kind = WDEV_PART_GENERATOR;
                message_Send(wgen->ParentID, MSG_AI_EVENT, &event);
                if (wgen->snd_on == 1) {
                    sndRemoveEmitter(&wgen->loop_snd);
                }
                wgen->snd_on = 0;
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}

/* Sets up the AI that ai_sys_Create has made for a shield generator: the health for the current difficulty
   from data, the generator's WDEV_SHLD_GEN_NEW_MSG, the enemy's side and the state. Marked as made by an object
   generator, the AI keeps a health of its own. vars is not read. */
void __cdecl worlddevastator_InitShldGenAI(message_obj *obj, void *vars, void *data)
{
    WDEV_SHLD_GEN_OBJECT_VARS *wgen;
    WDEV_SHLD_GEN_NEW_MSG *new_msg;

    wgen = obj->data;
    new_msg = data;
    wgen->ai->FromGenerator = 1;
    ai_SetupHealth(wgen->ai, new_msg->Health, NULL);
    ai_SetSide(wgen->ai, SIDE_ENEMY);
    wgen->State = SHLD_GEN_STATE_ACTIVE;
}

/* The object handler of one of the World Devastator's four vortices (model "vortex"), which MSG_NEW sets up from
   a WDEV_VORTEX_NEW_MSG. It hangs from the point "0<Index + 1>" of its parent's instance, or during a cutscene
   of the instance the message gave, and turns by 2 degrees each update, whatever the time step. Its height
   follows the ground: scale.y is the point's height above the ground plus 0.7, divided by base_scale, and
   during a cutscene 2.2 to 2.8 times that. After AI_EVENT_VORTEX_END its height shrinks to nothing; then it
   tells the parent, except during a cutscene, and deletes itself. A hit shows and sounds, but takes nothing off
   the vortex. Outside of a cutscene the parent has to exist at each MSG_UPDATE. Always returns 1. */
int __cdecl worlddevastator_VortexHandler(message_obj *obj, ushort msg, void *data)
{
    WDEV_VORTEX_OBJECT_VARS *vortex;

    vortex = obj->data;
    switch (msg) {
    case MSG_NEW: {
        WDEV_VORTEX_NEW_MSG *new_msg;
        float model_scale;
        hal_vec3 spray_scale;

        new_msg = data;
        obj->data = gsys_malloc(sizeof(WDEV_VORTEX_OBJECT_VARS), 0);
        vortex = obj->data;
        if (obj->data == NULL) {
            _assert("obj->data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2913);
        }
        obj->flags |= OBJ_NO_AUTO_AIM;
        vortex->inst = object_CreateInstance("vortex");
        if (vortex->inst == NULL) {
            _assert("vortex->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldDevastator.c", 2918);
        }
        object_SetMeshFormat(vortex->inst, NULL, HAL_MESH_NO_FOG, 0);
        vortex->common = new_msg->common;
        vortex->common.vel.x = vortex->common.vel.y = vortex->common.vel.z = 0.0f;
        /* note: the generator and the guns divide by the model's scale here */
        model_scale = vortex->inst->obj->scale;
        vortex->base_scale = model_scale * new_msg->scale.x;
        vortex->scale.x = model_scale * new_msg->scale.x;
        vortex->scale.y = model_scale * new_msg->scale.y;
        vortex->scale.z = model_scale * new_msg->scale.z;
        obj_common_MakeMatrixPerAxis(&vortex->inst->parts[0].matrix, &vortex->common, &vortex->scale);
        obj->common = &vortex->common;
        obj->inst = vortex->inst;
        vortex->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        vortex->side_node = message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        vortex->radius = vortex->inst->obj->radius * model_scale * new_msg->scale.y * 100.0f;
        vortex->Ending = 0;
        vortex->ParentID = new_msg->parent;
        vortex->cutscene_inst = new_msg->inst;
        vortex->Index = new_msg->index;
        vortex->SpinAngle = 0.0f;
        vortex->snd_on = 1;
        sndAddEmitterEx(&vortex->loop_snd, &vortex->common.pos.x, &vortex->common.vel.x, 10.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                        FX_WDEV_PART_LOOP, 1, 120, 40);
        spray_scale.x = 0.9f * vortex->base_scale;
        spray_scale.y = 0.6f * vortex->base_scale;
        spray_scale.z = 0.9f * vortex->base_scale;
        vortex->SprayID = sfx_jens_CreateWaterSpray(obj->id, &spray_scale);
        break;
    }

    case MSG_DELETE:
        if (vortex->snd_on == 1) {
            sndRemoveEmitter(&vortex->loop_snd);
        }
        object_FreeInstance(vortex->inst);
        break;

    case MSG_UPDATE: {
        float dt;
        char point_name[8];
        hal_quat spin;

        dt = *(float *)data;
        point_name[0] = '0';
        point_name[1] = (char)(vortex->Index + '1');
        point_name[2] = '\0';
        object_GetPoint(cutscene_playing ? vortex->cutscene_inst : message_GetObject(vortex->ParentID)->inst,
                        point_name, 0, &vortex->common, NULL, 0);
        vortex->common.down.x = -vortex->common.down.x;
        vortex->common.down.y = -vortex->common.down.y;
        vortex->common.down.z = -vortex->common.down.z;
        if (!cutscene_playing) {
            obj_common *parent;

            parent = message_GetCommon(vortex->ParentID);
            vortex->common.vel = parent->vel;
        } else {
            vortex->common.vel.x = 0.0f;
            vortex->common.vel.y = 0.0f;
            vortex->common.vel.z = 0.0f;
        }
        vortex->SpinAngle = (float)fmod(vortex->SpinAngle + 2.0f * frame_time_Frames(dt), 360.0); /* the original: 2 in each call */
        hal_quat_SetAxisAngle(&spin, &vortex->common.down, vortex->SpinAngle);
        hal_quat_RotateVector(&spin, &vortex->common.dir, &vortex->common.dir);
        if (!vortex->Ending) {
            float ground_y;

            ground_y = hmap_GetHeight(vortex->common.pos.x, vortex->common.pos.z, &hmap_reserved, NULL);
            vortex->scale.y = (ground_y - vortex->common.pos.y + 0.7f) / vortex->base_scale;
            if (cutscene_playing) {
                vortex->scale.y = (float)(vortex->scale.y * (sin(game_time * 3.0f) * 0.3f + 2.5f));
            }
            if (vortex->scale.y <= 0.0f) {
                vortex->scale.y = 0.001f;
            }
        } else {
            if (vortex->SprayID != NODE_NIL) {
                message_DeleteObject(vortex->SprayID);
                vortex->SprayID = NODE_NIL;
            }
            vortex->scale.y -= 3.0f * dt;
            if (vortex->scale.y <= 0.0f) {
                if (!cutscene_playing) {
                    AI_EVENT_MSG event;

                    event.Type = AI_EVENT_PART_LOST;
                    event.Kind.Part.ID = obj->id;
                    event.Kind.Part.Kind = WDEV_PART_VORTEX;
                    message_Send(vortex->ParentID, MSG_AI_EVENT, &event);
                }
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        vortex->radius = vortex->inst->obj->radius * vortex->scale.y;
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        obj_common_MakeMatrixPerAxis(&vortex->inst->parts[0].matrix, &vortex->common, &vortex->scale);
        if (cutscene_playing) {
            /* into the view's list without a test whether it is in view */
            vortex->inst->parts[0].next = draw->view->nodes;
            if (vortex->inst->parts[0].next != NULL) {
                vortex->inst->parts[0].next->prev = &vortex->inst->parts[0];
            }
            vortex->inst->parts[0].prev = NULL;
            draw->view->nodes = &vortex->inst->parts[0];
        } else {
            object_DrawInstance(draw->view, vortex->inst, &vortex->common.pos, 100.0f);
        }
        if (vortex->snd_on) {
            sndUpdateEmitter(&vortex->loop_snd, &vortex->common.pos.x, &vortex->common.vel.x, 120);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (hit->Hit != NULL) {
            explosions_CreateIonExplosion(&hit->Hit->pos, 0.4f);
        }
        sndAddEmitter(NULL, &vortex->common.pos.x, &vortex->common.vel.x, 20.0f, 0.4f, 0, FX_ARMOR_HIT, 120, 80);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }

    case MSG_AI_EVENT: {
        AI_EVENT_MSG *event;

        event = data;
        switch (event->Type) {
        case AI_EVENT_VORTEX_END:
            vortex->Ending = 1;
            break;
        }
        break;
    }
    }
    return 1;
}
