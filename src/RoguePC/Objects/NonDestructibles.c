#include "rs3d_decls.h"

/* nondestructibles.c: what stands in a level and cannot be destroyed: the pillars of the train tracks, the
   landing platform and other obstacles, and the targets that only a torpedo affects. A hit shows and sounds
   but takes nothing off; a torpedo's hit on such a target sets off the event of its level record, a change
   of a game flag and of game counters, and does so each time. */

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

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* message_obj.flags: the searches for a target of auto-aiming guns and missiles pass the object over */
#endif
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6 /* indexes into group_ids, as are the next */
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_RADAR_ENEMY_BUILDINGS
#define GROUP_RADAR_ENEMY_BUILDINGS 19
#endif
#ifndef GROUP_RADAR_OTHER_BUILDINGS
#define GROUP_RADAR_OTHER_BUILDINGS 21
#endif

#ifndef L3D_TYPE_TRAIN_PILLAR
#define L3D_TYPE_TRAIN_PILLAR 0x33
#endif
#ifndef L3D_TYPE_TORPEDO_TARGET
#define L3D_TYPE_TORPEDO_TARGET 0x4f /* a building of the enemy whose record's DestroyEvent a torpedo's hit sets off */
#endif
#ifndef OBJECT_INST_KEEP_SPHERE
#define OBJECT_INST_KEEP_SPHERE 0x20
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Y
#define OBJECT_INST_LARGEST_SCALE_Y 0x400
#endif
#ifndef OBJECT_INST_LARGEST_SCALE_Z
#define OBJECT_INST_LARGEST_SCALE_Z 0x800
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff /* sfx_glow.kind */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 0xc /* a craft on the ground; a shot in a building, a pillar or a trooper */
#endif
#ifndef SPEECH_LU25I14
#define SPEECH_LU25I14 347 /* clip id */
#endif
#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x0008 /* queued only while the queue is empty */
#endif

/* Object handler of what cannot be destroyed: the train's pillars, the landing platform and the base types 0x4b
   and L3D_TYPE_TORPEDO_TARGET. It returns 1 for every message.
   MSG_NEW: data is the level record, an l3d_obstacle. It places the model with the record's angles and
   scales, and joins the groups; the record's NoRadar keeps it off the radar.
   MSG_DELETE: puts the record back on the map grid, and releases the glows and the model.
   MSG_UPDATE: deletes the object once it has been out of range for more than MAX_UPDATES_OUT_OF_RANGE
   updates in a row, and runs the glows while the model is in view.
   MSG_DRAW: draws the model and its glows.
   MSG_DAMAGE: shows and sounds the hit, or, for a torpedo's on an L3D_TYPE_TORPEDO_TARGET, sets off the
   record's DestroyEvent, each time anew. Weapon 7, the damage of an AI object that runs into this one
   (ai_movement_CheckCollision) and of mission_DamageObject, does neither. The shot, if the message names
   one, is deleted. */
int __cdecl nondestructibles_Handler(message_obj *obj, ushort msg, void *data)
{
    OBSTACLE_OBJECT_VARS *obstacle = obj->data;

    switch (msg) {
    case MSG_NEW: {
        l3d_obstacle *l3dParam = data;
        float max_scale;

        obj->common = &obstacle->common;
        obj_common_SetAngles(&obstacle->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        obstacle->common.pos.x = l3dParam->position.x;
        obstacle->common.pos.y = l3dParam->position.y;
        obstacle->common.pos.z = l3dParam->position.z;
        obstacle->common.vel.x = obstacle->common.vel.y = obstacle->common.vel.z = 0.0f;
        obstacle->OutOfRangeCount = 0;
        obstacle->l3dParam = l3dParam;
        obstacle->inst = object_CreateInstance(l3dParam->ModelName);
        if (obstacle->inst == NULL) {
            _assert("obstacle->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\NonDestructibles.c", 150);
        }
        obstacle->inst->flags |= OBJECT_INST_KEEP_SPHERE;
        obj_common_MakeMatrixPerAxis(&obstacle->inst->parts[0].matrix, &obstacle->common, &l3dParam->scaling);
        obj->inst = obstacle->inst;

        /* the radius grows with the largest of the three scales */
        if (obstacle->l3dParam->scaling.x < obstacle->l3dParam->scaling.y) {
            if (obstacle->l3dParam->scaling.z < obstacle->l3dParam->scaling.y) {
                obstacle->inst->flags |= OBJECT_INST_LARGEST_SCALE_Y;
                max_scale = obstacle->l3dParam->scaling.y;
            } else {
                obstacle->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
                max_scale = obstacle->l3dParam->scaling.z;
            }
        } else if (obstacle->l3dParam->scaling.x < obstacle->l3dParam->scaling.z) {
            obstacle->inst->flags |= OBJECT_INST_LARGEST_SCALE_Z;
            max_scale = obstacle->l3dParam->scaling.z;
        } else {
            max_scale = obstacle->l3dParam->scaling.x;
        }
        obstacle->radius = obstacle->inst->obj->radius * max_scale;

        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        if (l3dParam->BaseType != L3D_TYPE_TORPEDO_TARGET) {
            obj->flags |= OBJ_NO_AUTO_AIM;
            obstacle->TorpedoTarget = 0;
            if (l3dParam->NoRadar == 0) {
                message_JoinGroup(group_ids[GROUP_RADAR_OTHER_BUILDINGS], obj);
            }
            message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        } else {
            obstacle->TorpedoTarget = 1;
            if (l3dParam->NoRadar == 0) {
                message_JoinGroup(group_ids[GROUP_RADAR_ENEMY_BUILDINGS], obj);
            }
            message_JoinGroup(group_ids[GROUP_ENEMY_BUILDINGS], obj);
        }
        sfx_holger_InitGlows(&obstacle->glow, obstacle->inst);
        obstacle->Visible = 1;
        obstacle->SpeechPlayed = 0;
        break;
    }
    case MSG_DELETE:
        obstacle->l3dParam->ID = NODE_NIL;
        l3d_AddMapNode(obstacle->l3dParam, &obstacle->common.pos);
        sfx_holger_FreeGlows(&obstacle->glow, obstacle->inst);
        object_FreeInstance(obstacle->inst);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        if (l3d_IsObjectInRange(&obstacle->common)) {
            obstacle->OutOfRangeCount = 0;
        } else {
            obstacle->OutOfRangeCount += (char)frame_time_Count(*dt); /* the original counts each update */
            if (obstacle->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (obstacle->Visible && obstacle->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&obstacle->glow, obstacle->inst, *dt);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        obstacle->Visible =
            (uchar)object_DrawInstance(draw->view, obstacle->inst, &obstacle->common.pos, obstacle->radius);
        if (obstacle->Visible && obstacle->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&obstacle->glow, obstacle->inst, draw);
        }
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;
        l3d_obstacle *l3dParam;

        if (hit->Weapon != 7) {
            if (hit->Weapon == WEAPON_TORPEDO && obstacle->TorpedoTarget == 1) {
                l3dParam = obstacle->l3dParam;
                worldobjects_SetFlagAndModCounters(l3dParam->DestroyEvent.SetFlag, l3dParam->DestroyEvent.SetFlag_to,
                                                   l3dParam->DestroyEvent.ModCount, l3dParam->DestroyEvent.ModAmount,
                                                   l3dParam->DestroyEvent_ModCount2,
                                                   l3dParam->DestroyEvent_ModAmount2);
            } else {
                sfx_jens_CreateHitEffect(hit);
                nondestructibles_PlaySound(obstacle, FX_IMPACT);
                nondestructibles_PlayHitSpeech(obstacle, hit);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    }
    return 1;
}

/* Plays sound effect fx_id at the obstacle. */
void __cdecl nondestructibles_PlaySound(OBSTACLE_OBJECT_VARS *obstacle, ushort fx_id)
{
    sndAddEmitter(NULL, &obstacle->common.pos.x, &obstacle->common.vel.x, 24.0f, 0.8f, 0, fx_id, MAX_VOLUME, 80);
}

/* Queues the clip SPEECH_LU25I14 the first time player 0 hits this L3D_TYPE_TRAIN_PILLAR; nothing happens
   for the other base types. The hit counts as the first even where the queue does not take the clip. */
void __cdecl nondestructibles_PlayHitSpeech(OBSTACLE_OBJECT_VARS *obstacle, DAMAGE_MSG *hit)
{
    switch (obstacle->l3dParam->BaseType) {
    case L3D_TYPE_TRAIN_PILLAR:
        if (hit->ShooterID == add_craft_GetPlayerID(0) && !obstacle->SpeechPlayed) {
            obstacle->SpeechPlayed = 1;
            SpeechQueueLine(SPEECH_LU25I14, CRAFT_SPEECH_VOLUME, 0.0f, SPEECH_IF_EMPTY);
        }
        break;
    }
}
