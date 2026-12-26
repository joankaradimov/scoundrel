#include "rs3d_decls.h"

/* radardish.c: the radar dish (the model "b_lrsp"), a building whose dish turns toward the target its AI has
   found, or just goes round when there is none or the level record says SpinOnly. It does not shoot. Like
   the classes of gun turrets, the dishes have an entry in turret_active that would stop them all, but no
   level clears it. */

/* Messages of an object's handler. */
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the level record, here an l3d_rdish */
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

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif

/* Indexes into group_ids. */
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
/* Three of the groups that the radar shows as blips, no two of them in the same color. */
#ifndef GROUP_RADAR_ENEMY_BUILDINGS
#define GROUP_RADAR_ENEMY_BUILDINGS 19
#endif
#ifndef GROUP_RADAR_FRIENDLY_BUILDINGS
#define GROUP_RADAR_FRIENDLY_BUILDINGS 20
#endif
#ifndef GROUP_RADAR_OTHER_BUILDINGS
#define GROUP_RADAR_OTHER_BUILDINGS 21
#endif

#ifndef SIDE_FRIENDLY
#define SIDE_FRIENDLY 0
#endif
#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif

/* RDISH_OBJECT_VARS.State */
#ifndef RDISH_STATE_ACTIVE
#define RDISH_STATE_ACTIVE 1
#endif
#ifndef RDISH_STATE_DESTROYED
#define RDISH_STATE_DESTROYED 2 /* the next update blows it up and deletes it */
#endif

#ifndef TURRET_CLASS_RADAR_DISH
#define TURRET_CLASS_RADAR_DISH 3 /* an index into turret_active */
#endif
#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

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
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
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
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* sound effects; the first two are the gun turret's, which the dish shares */
#ifndef FX_GTURRET_EXPLOSION
#define FX_GTURRET_EXPLOSION 0x26
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_RDISH_MOTOR
#define FX_RDISH_MOTOR 0x4b
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* The radar dish's message handler; obj->data has to be memory for an RDISH_OBJECT_VARS. It always
   returns 1.
   - MSG_NEW: sets the dish up from its level record data, an l3d_rdish, whose address it keeps.
   - MSG_DELETE: gives back what the dish holds, and its level record.
   - MSG_UPDATE: turns the dish while its switch in turret_active is 1. A dish that MSG_DAMAGE has
     destroyed explodes and is deleted instead. One out of range for more than MAX_UPDATES_OUT_OF_RANGE
     updates in a row is deleted too.
   - MSG_DRAW: poses the two moving parts, draws the model and its glows, and moves the motor's sound,
     if on, to the dish's place.
   - MSG_DAMAGE: takes the damage off the health, if there is any left, and deletes the shot in any
     case. With none left the dish leaves its groups for GROUP_EFFECTS, and the flag and counters of its
     DestroyEvent change.
   - MSG_DAMAGE_REQUEST: ai_HandleDamageRequest.
   Any other message does nothing. */
int __cdecl radardish_Handler(message_obj *obj, ushort msg, void *data)
{
    RDISH_OBJECT_VARS *rdish = obj->data;
    l3d_rdish *l3dParam;
    float inv_scale;
    int health;
    float dt;
    hal_vec3 center;
    float blast_size;
    int count;
    int i;
    hal_vec3 debris_pos;
    hal_vec3 debris_vel;
    float debris_rate;
    float debris_size;
    float debris_life;
    DRAW_MSG *draw;
    hal_matrix *mtx;
    hob_tnode *tn;
    DAMAGE_MSG *hit;

    switch (msg) {
    case MSG_NEW:
        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) != 0) {
            _assert("sizeof(RDISH_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\RadarDish.c", 361);
        }
        rdish->l3dParam = l3dParam;
        rdish->inst = object_CreateInstance("b_lrsp");
        if (rdish->inst == NULL) {
            _assert("rdish->inst != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\RadarDish.c", 367);
        }

        rdish->common.pos.x = l3dParam->position.x;
        rdish->common.pos.y = l3dParam->position.y;
        rdish->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&rdish->common, l3dParam->rotation.x, l3dParam->rotation.y + 180.0f,
                             l3dParam->rotation.z);
        rdish->common.vel.x = rdish->common.vel.y = rdish->common.vel.z = 0.0f;

        inv_scale = 1.0f / rdish->inst->obj->scale;
        rdish->Scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&rdish->inst->parts[0].matrix, inv_scale * l3dParam->scaling.x,
                         inv_scale * l3dParam->scaling.y, inv_scale * l3dParam->scaling.z);
        hal_mtx_RotateX(&rdish->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&rdish->inst->parts[0].matrix, l3dParam->rotation.y + 180.0f);
        hal_mtx_RotateZ(&rdish->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&rdish->inst->parts[0].matrix, rdish->common.pos.x, rdish->common.pos.y,
                          rdish->common.pos.z);
        obj->common = &rdish->common;
        obj->inst = rdish->inst;

        rdish->HitGroupNode = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        rdish->RadarGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY      ? GROUP_RADAR_ENEMY_BUILDINGS
                      : l3dParam->Side == SIDE_FRIENDLY ? GROUP_RADAR_FRIENDLY_BUILDINGS
                                                        : GROUP_RADAR_OTHER_BUILDINGS],
            obj);
        rdish->DishOffsetY = rdish->Scale / 0.05f * -4.0f;

        rdish->tnode_Dish = object_FindTNode(rdish->inst, "top_tran", &rdish->node_Dish);
        if (rdish->tnode_Dish == NULL) {
            _assert("rdish->tnode_Dish != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\RadarDish.c", 395);
        }
        rdish->tnode_Antenna = object_FindTNode(rdish->inst, "dish", &rdish->node_Antenna);
        if (rdish->tnode_Antenna == NULL) {
            _assert("rdish->tnode_Antenna != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\RadarDish.c", 397);
        }

        /* note: the groups of the vehicles, though the radar shows the dish with the buildings */
        rdish->SideGroupNode = message_JoinGroup(
            group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES],
            obj);
        if (l3dParam->Class5Target != 0) {
            rdish->Class5GroupNode = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                obj);
        } else {
            rdish->Class5GroupNode = NODE_NIL;
        }

        rdish->Radius = rdish->inst->obj->radius * rdish->Scale;
        rdish->Yaw = 0.0f;
        rdish->Pitch = 0.0f;
        rdish->OutOfRangeCount = 0;
        rdish->snd_on = 0;
        ai_sys_Create(&rdish->ai, 0, obj, radardish_InitAI, NULL);
        sfx_holger_InitGlows(&rdish->glow, rdish->inst);
        break;

    case MSG_DELETE:
        radardish_StopMotorSound(rdish);
        l3dParam = rdish->l3dParam;
        health = ai_GetHealth(rdish->ai);
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(rdish->ai, health <= 0, (l3d_object *)l3dParam, false,
                           &l3dParam->DestroyEvent);
        ai_sys_Destroy(&rdish->ai);
        sfx_holger_FreeGlows(&rdish->glow, rdish->inst);
        object_FreeInstance(rdish->inst);
        break;

    case MSG_UPDATE:
        dt = *(float *)data;
        switch (rdish->State) {
        case 0:
            break;
        case RDISH_STATE_ACTIVE:
            if (turret_active[TURRET_CLASS_RADAR_DISH] == 1) {
                if (rdish->l3dParam->SpinOnly != 0) {
                    rdish->Yaw =
                        (float)fmod(dt * 30.0f * rdish->TrackingSpeed + rdish->Yaw, 360.0);
                } else {
                    ai_UpdateTarget(rdish->ai, rdish->l3dParam->TargetClass, TARGET_CLASS_NONE,
                                    dt);
                    radardish_AimDish(rdish, dt);
                }
            }
            break;
        case RDISH_STATE_DESTROYED:
            bound_GetWorldCenter(rdish->inst, &center);
            blast_size = rdish->Scale * 20.0f;
            explosions_CreateExplosion(&center, rdish->Radius * 3.0f);
            weapons_CreateExplosionLight(&rdish->common.pos);
            sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &center, NULL, NULL,
                                   0.75f * blast_size, 1.2f * blast_size, 1.0f, 0.4f);
            sfx_jens_CreateSmoke(&center, NODE_NIL, 1.6f, 2.5f * blast_size, 1.5f, 1.0f);
            count = rand() % 3 + 7;
            for (i = 0; i < count; i++) {
                sfx_holger_GetRandomDir(&debris_pos, &debris_vel, rdish->Radius / 3.0f, 60, 0, 0);
                debris_pos.x += center.x;
                debris_pos.y += center.y;
                debris_pos.z += center.z;
                sfx_holger_ScaleRandom(&debris_vel, 1.5f, 3.0f);
                debris_life =
                    (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 320.0f) + 0.2f);
                debris_size =
                    (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 42.666668f) + 2.5f);
                debris_rate =
                    (float)(fabs(((float)(rand() & 0x7f) - 64.0f) / 12.8f) + 12.0f);
                sfx_holger_CreateDebris(&debris_pos, &debris_vel, debris_rate, debris_size,
                                        debris_life);
            }
            shadows_CreateMark(&rdish->common, 35.0f * rdish->Scale, 35.0f * rdish->Scale,
                               SHADOW_TYPE_MARK);
            radardish_PlayExplosionSound(rdish);
            message_DeleteObject(obj->id);
            return 1;
        }

        if (l3d_IsObjectInRange(&rdish->common) != 0) {
            rdish->OutOfRangeCount = 0;
        } else {
            rdish->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (rdish->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(rdish->ai);
        if (rdish->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&rdish->glow, rdish->inst, *(float *)data);
        }
        break;

    case MSG_DRAW:
        draw = data;

        /* the part that turns about the vertical axis */
        mtx = &rdish->tnode_Dish->matrix;
        tn = rdish->node_Dish;
        hal_mtx_SetIdentity(mtx);
        if ((tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, -tn->pivot.x, -tn->pivot.y, -tn->pivot.z);
        }
        if ((tn->flags & HOB_TNODE_SCALE) != 0) {
            hal_mtx_Scale(mtx, tn->scale.x, tn->scale.y, tn->scale.z);
        }
        if ((tn->flags & HOB_TNODE_ROTATION) != 0) {
            hal_mtx_RotateQuat(mtx, &tn->rot);
        }
        hal_mtx_RotateY(mtx, rdish->Yaw);
        if ((tn->flags & HOB_TNODE_OFFSET) != 0 && (tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tn->offset.x + tn->pivot.x, tn->offset.y + tn->pivot.y,
                              tn->offset.z + tn->pivot.z);
        } else if ((tn->flags & HOB_TNODE_OFFSET) != 0 && (tn->flags & HOB_TNODE_PIVOT) == 0) {
            hal_mtx_Translate(mtx, tn->offset.x, tn->offset.y, tn->offset.z);
        } else if ((tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tn->pivot.x, tn->pivot.y, tn->pivot.z);
        }

        /* the part that tilts */
        mtx = &rdish->tnode_Antenna->matrix;
        tn = rdish->node_Antenna;
        hal_mtx_SetIdentity(mtx);
        if ((tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, -tn->pivot.x, -tn->pivot.y, -tn->pivot.z);
        }
        if ((tn->flags & HOB_TNODE_SCALE) != 0) {
            hal_mtx_Scale(mtx, tn->scale.x, tn->scale.y, tn->scale.z);
        }
        if ((tn->flags & HOB_TNODE_ROTATION) != 0) {
            hal_mtx_RotateQuat(mtx, &tn->rot);
        }
        hal_mtx_RotateX(mtx, rdish->Pitch);
        if ((tn->flags & HOB_TNODE_OFFSET) != 0 && (tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tn->offset.x + tn->pivot.x, tn->offset.y + tn->pivot.y,
                              tn->offset.z + tn->pivot.z);
        } else if ((tn->flags & HOB_TNODE_OFFSET) != 0 && (tn->flags & HOB_TNODE_PIVOT) == 0) {
            hal_mtx_Translate(mtx, tn->offset.x, tn->offset.y, tn->offset.z);
        } else if ((tn->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tn->pivot.x, tn->pivot.y, tn->pivot.z);
        }

        obj_common_MakeMatrix(&rdish->inst->parts[0].matrix, &rdish->common, rdish->Scale);
        if (object_DrawInstance(draw->view, rdish->inst, &rdish->common.pos, rdish->Radius) != 0 &&
            rdish->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&rdish->glow, rdish->inst, draw);
        }
        if (rdish->snd_on != 0) {
            sndUpdateEmitter(&rdish->loop_snd, &rdish->common.pos.x, &rdish->common.vel.x, 100);
        }
        break;

    case MSG_DAMAGE:
        hit = data;
        if (ai_GetHealth(rdish->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            radardish_PlayHitSound(rdish);
            if (ai_GetSide(rdish->ai) == SIDE_ENEMY && !cutscene_playing) {
                sm_AddActivity(500);
            }
            if (ai_ApplyDamage(rdish->ai, hit->Damage) <= 0) {
                rdish->State = RDISH_STATE_DESTROYED;
                message_LeaveGroup(rdish->HitGroupNode, obj);
                message_LeaveGroup(rdish->RadarGroupNode, obj);
                message_LeaveGroup(rdish->SideGroupNode, obj);
                if (rdish->Class5GroupNode != NODE_NIL) {
                    message_LeaveGroup(rdish->Class5GroupNode, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(rdish->l3dParam->DestroyEvent.SetFlag,
                                                   rdish->l3dParam->DestroyEvent.SetFlag_to,
                                                   rdish->l3dParam->DestroyEvent.ModCount,
                                                   rdish->l3dParam->DestroyEvent.ModAmount,
                                                   rdish->l3dParam->DestroyEvent_ModCount2,
                                                   rdish->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(rdish->ai);
                ai_MakeUntargetable(obj);
                radardish_StopMotorSound(rdish);
            }
        }
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;

    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;
    }
    return 1;
}

/* Sets up the dish's AI from its level record, for ai_sys_Create: its health, its side, and a target
   search with a view cone but an empty fire cone. The dish becomes active. The record's TrackingSpeed
   has to be above 0. vars and data are not read. */
void __cdecl radardish_InitAI(message_obj *obj, void *vars, void *data)
{
    RDISH_OBJECT_VARS *rdish = obj->data;

    rdish->State = RDISH_STATE_ACTIVE;
    rdish->TrackingSpeed = rdish->l3dParam->TrackingSpeed;
    if (rdish->TrackingSpeed <= 0.0f) {
        _assert("rdish->TrackingSpeed > 0.0f",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\RadarDish.c", 139);
    }
    ai_SetupHealth(rdish->ai, rdish->l3dParam->Health, rdish->l3dParam);
    ai_SetupTargeting(rdish->ai, rdish->l3dParam->ViewAngle, rdish->l3dParam->ViewRange, 0.0f,
                      0.0f);
    ai_SetSide(rdish->ai, rdish->l3dParam->Side);
}

/* Plays the sound of the dish's explosion at its place. */
void __cdecl radardish_PlayExplosionSound(RDISH_OBJECT_VARS *rdish)
{
    sndAddEmitter(NULL, &rdish->common.pos.x, &rdish->common.vel.x, 24.0f, 0.5f, 0,
                  FX_GTURRET_EXPLOSION, MAX_VOLUME, 80);
}

/* Plays the sound of a hit on the dish at its place. */
void __cdecl radardish_PlayHitSound(RDISH_OBJECT_VARS *rdish)
{
    sndAddEmitter(NULL, &rdish->common.pos.x, &rdish->common.vel.x, 20.0f, 0.5f, 0,
                  FX_ARMOR_HIT, MAX_VOLUME, 80);
}

/* Ends the loop sound of the dish's motor, if it is on. */
void __cdecl radardish_StopMotorSound(RDISH_OBJECT_VARS *rdish)
{
    if (rdish->snd_on == 1) {
        rdish->snd_on = 0;
        sndRemoveEmitter(&rdish->loop_snd);
    }
}

/* Turns the dish for a time step of dt seconds, by at most TrackingSpeed degrees for each thirtieth
   of a second: toward the AI's target when that is in view, else on about the vertical axis. Toward
   a target, Pitch is kept from -50 to 24, and the motor's sound starts when the dish is more than 10
   degrees off and ends when it points at the target. Without one the sound stays as it is. */
void __cdecl radardish_AimDish(RDISH_OBJECT_VARS *rdish, float dt)
{
    obj_common *target;
    hal_matrix mtx;
    hal_matrix invMtx;
    hal_vec3 aimDir;
    hal_vec3 targetDir;
    hal_vec3 vec;
    hal_quat rot;
    float angle;

    if (ai_HasTarget(rdish->ai) == true && ai_IsTargetInView(rdish->ai) == true) {
        /* the target's direction from the dish, in the building's own axes */
        target = ai_GetTargetCommon(rdish->ai, NULL);
        obj_common_MakeMatrix(&mtx, &rdish->common, 1.0f);
        hal_mtx_Invert(&invMtx, &mtx);
        hal_mtx_TransformPoint(&invMtx, &target->pos, &aimDir);
        aimDir.y -= rdish->DishOffsetY;
        hal_vec_NormalizeCopy(&targetDir, &aimDir);

        /* the direction the dish points in now */
        hal_mtx_SetRotateX(&mtx, rdish->Pitch);
        hal_mtx_RotateY(&mtx, rdish->Yaw);
        hal_mtx_TransformPoint(&mtx, &radardish_forward, &aimDir);

        angle = hal_Acos(hal_vec_Dot(&aimDir, &targetDir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            if (angle > 10.0f) {
                radardish_StartMotorSound(rdish);
            }
            if (dt * 30.0f * rdish->TrackingSpeed < angle) {
                angle = dt * 30.0f * rdish->TrackingSpeed;
            }
            hal_vec_Cross(&vec, &aimDir, &targetDir);
            hal_vec_Normalize(&vec);
            hal_quat_SetAxisAngle(&rot, &vec, angle);
            hal_quat_RotateVector(&rot, &aimDir, &targetDir);

            /* the yaw of the new direction, then the pitch that is left without it */
            vec.x = targetDir.x;
            vec.y = 0.0f;
            vec.z = targetDir.z;
            angle = radardish_GetYaw(&radardish_forward, &vec);
            hal_mtx_SetRotateY(&mtx, -angle);
            hal_mtx_TransformPoint(&mtx, &targetDir, &vec);
            vec.x = 0.0f;
            rdish->Yaw = angle;
            rdish->Pitch = -radardish_GetPitch(&radardish_forward, &vec);
            if (rdish->Pitch > 24.0f) {
                rdish->Pitch = 24.0f;
            } else if (rdish->Pitch < -50.0f) {
                rdish->Pitch = -50.0f;
            }
        } else {
            radardish_StopMotorSound(rdish);
        }
    } else {
        rdish->Yaw = (float)fmod(dt * 30.0f * rdish->TrackingSpeed + rdish->Yaw, 360.0);
    }
}

/* Returns the angle between ref and dir in degrees, negative when the cross product of their
   projections on the XZ plane, ref's first, has a negative y. The angle is that of the vectors
   themselves, not of the projections. Neither may have the length 0. */
float __cdecl radardish_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float refLen;
    float dirLen;
    float angle;
    hal_vec3 flatRef;
    hal_vec3 flatDir;
    hal_vec3 cross;

    dot = hal_vec_Dot(ref, dir);
    refLen = hal_vec_Length(ref);
    dirLen = hal_vec_Length(dir);
    angle = dot / (dirLen * refLen);
    angle = hal_Acos(angle) * DEG_PER_RAD;

    flatRef = *ref;
    flatRef.y = 0.0f;
    flatDir = *dir;
    flatDir.y = 0.0f;
    hal_vec_Cross(&cross, &flatRef, &flatDir);
    return cross.y < 0.0f ? -angle : angle;
}

/* Returns the angle between ref and dir in degrees, negative when dir has a positive y. Neither may
   have the length 0. */
float __cdecl radardish_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
{
    float dot;
    float refLen;
    float dirLen;
    float angle;

    dot = hal_vec_Dot(ref, dir);
    refLen = hal_vec_Length(ref);
    dirLen = hal_vec_Length(dir);
    angle = dot / (dirLen * refLen);
    angle = hal_Acos(angle) * DEG_PER_RAD;
    return dir->y > 0.0f ? -angle : angle;
}

/* Starts the loop sound of the dish's motor, unless it is on. */
void __cdecl radardish_StartMotorSound(RDISH_OBJECT_VARS *rdish)
{
    if (rdish->snd_on == 0) {
        rdish->snd_on = 1;
        sndAddEmitterEx(&rdish->loop_snd, &rdish->common.pos.x, &rdish->common.vel.x, 8.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE,
                        FX_RDISH_MOTOR, 1, 100, 40);
    }
}
