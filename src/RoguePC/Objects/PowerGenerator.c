#include "rs3d_decls.h"

/* powergenerator.c: the power generator, a building with turning parts and an energy beam. Only its eight
   "cb_trns" parts can be damaged, each with a health of its own; each is blown off when that is gone, and
   with the last one the generator collapses, its main part and its base fly off as objects of their own and
   explode, and the generator is deleted. A generator in a cutscene has no AI, and in the one after the level
   it is shown with one of the eight parts left. */

#ifndef SOURCE_FILE
#define SOURCE_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\PowerGenerator.c"
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

#ifndef MSG_NEW
#define MSG_NEW 1 /* data: what the creator passed, here the level record */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2 /* data: NULL */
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
#ifndef MSG_DETACH_DRAW
#define MSG_DETACH_DRAW 14 /* to a detached part; data: DRAW_MSG */
#endif
#ifndef MSG_DETACH_END
#define MSG_DETACH_END 15 /* from a detached part to its parent; data: SFX_DETACH_END_MSG */
#endif

#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100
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

#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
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

#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif

#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif

#ifndef SHOCK_SMALL
#define SHOCK_SMALL 0
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_ION_EXPLOSION
#define SHOCK_ION_EXPLOSION 3
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif

/* the parts cb_trns1 to cb_trns8, which are shot off one by one */
#ifndef PGEN_NUM_CBS
#define PGEN_NUM_CBS 8
#endif

/* the parts that break off in the collapse: indexes into part_ids, landed_ids and PartLandPos */
#ifndef PGEN_PART_MAIN
#define PGEN_PART_MAIN 0 /* maintrns */
#endif
#ifndef PGEN_PART_BASE
#define PGEN_PART_BASE 1 /* base */
#endif
#ifndef PGEN_NUM_PARTS
#define PGEN_NUM_PARTS 2
#endif

/* PGEN_OBJECT_VARS.state */
#ifndef PGEN_RUNNING
#define PGEN_RUNNING 0
#endif
#ifndef PGEN_COLLAPSING
#define PGEN_COLLAPSING 1 /* the last cb part is gone */
#endif

/* Starts a part's matrix with what its template has: the pivot moved to the origin, then the scale
   and the rotation. The caller adds its own motion, then TNODE_MATRIX_END moves the part back. */
#define TNODE_MATRIX_BEGIN(mtx, tmpl)                                                              \
    do {                                                                                           \
        hal_mtx_SetIdentity(mtx);                                                                  \
        if (((tmpl)->flags & HOB_TNODE_PIVOT) != 0) {                                              \
            hal_mtx_Translate(mtx, -(tmpl)->pivot.x, -(tmpl)->pivot.y, -(tmpl)->pivot.z);          \
        }                                                                                          \
        if (((tmpl)->flags & HOB_TNODE_SCALE) != 0) {                                              \
            hal_mtx_Scale(mtx, (tmpl)->scale.x, (tmpl)->scale.y, (tmpl)->scale.z);                 \
        }                                                                                          \
        if (((tmpl)->flags & HOB_TNODE_ROTATION) != 0) {                                           \
            hal_mtx_RotateQuat(mtx, &(tmpl)->rot);                                                 \
        }                                                                                          \
    } while (0)

/* Ends it: back from the pivot, and by the template's offset. */
#define TNODE_MATRIX_END(mtx, tmpl)                                                                \
    do {                                                                                           \
        if (((tmpl)->flags & HOB_TNODE_OFFSET) != 0 && ((tmpl)->flags & HOB_TNODE_PIVOT) != 0) {   \
            hal_mtx_Translate(mtx, (tmpl)->offset.x + (tmpl)->pivot.x,                             \
                              (tmpl)->offset.y + (tmpl)->pivot.y,                                  \
                              (tmpl)->offset.z + (tmpl)->pivot.z);                                 \
        } else if (((tmpl)->flags & HOB_TNODE_OFFSET) != 0 &&                                      \
                   ((tmpl)->flags & HOB_TNODE_PIVOT) == 0) {                                       \
            hal_mtx_Translate(mtx, (tmpl)->offset.x, (tmpl)->offset.y, (tmpl)->offset.z);          \
        } else if (((tmpl)->flags & HOB_TNODE_PIVOT) != 0) {                                       \
            hal_mtx_Translate(mtx, (tmpl)->pivot.x, (tmpl)->pivot.y, (tmpl)->pivot.z);             \
        }                                                                                          \
    } while (0)
#ifndef FX_LARGE_EXPLOSION
#define FX_LARGE_EXPLOSION 0x23 /* of a train's car, a yacht, the World Devastator and the generator itself */
#endif

/* Message handler of a power generator: a model whose base, main part and eight cb parts turn, with
   an energy beam of its own model. MSG_NEW takes the level record in data and creates the rest; the
   other messages need what it made. Shots take health from the cb part they hit, and only from it.
   A part without health left is gone from the model at once, in an explosion, and with the eighth the
   generator collapses: its main part and base break off, fly on as objects of their own and blow up
   in the update after each has reported its end, and the update that finds both blown up deletes the
   object. A generator created during a cutscene has no AI record, and in one after the level it
   starts with a single cb part left. Always returns 1. */
int __cdecl powergenerator_Handler(message_obj *obj, ushort msg, void *data)
{
    PGEN_OBJECT_VARS *pgen = obj->data;

    switch (msg) {
    case MSG_NEW: {
        l3d_pgen *l3dObj = data;
        float invScale;
        char nodeName[16];
        int i;

        obj->data = gsys_malloc(sizeof(PGEN_OBJECT_VARS), 0);
        pgen = obj->data;
        obj->flags |= OBJ_NO_AUTO_AIM;
        pgen->l3dParam = l3dObj;
        pgen->inst = object_CreateInstance(l3dObj->ModelName);
        if (pgen->inst == NULL) {
            _assert("pgen->inst != NULL", SOURCE_FILE, 202);
        }
        pgen->binst = object_CreateInstance("engybeam");
        if (pgen->binst == NULL) {
            _assert("pgen->binst != NULL", SOURCE_FILE, 204);
        }
        object_SetMeshFormat(pgen->binst, NULL, HAL_MESH_NO_FOG, 0);

        pgen->common.pos.x = l3dObj->position.x;
        pgen->common.pos.y = l3dObj->position.y;
        pgen->common.pos.z = l3dObj->position.z;
        obj_common_SetAngles(&pgen->common, l3dObj->rotation.x, l3dObj->rotation.y, l3dObj->rotation.z);
        pgen->common.vel.x = pgen->common.vel.y = pgen->common.vel.z = 0.0f;
        invScale = 1.0f / pgen->inst->obj->scale;
        pgen->scale = invScale * l3dObj->scaling.x;
        hal_mtx_SetScale(&pgen->inst->parts[0].matrix, invScale * l3dObj->scaling.x,
                         invScale * l3dObj->scaling.y, invScale * l3dObj->scaling.z);
        hal_mtx_RotateX(&pgen->inst->parts[0].matrix, l3dObj->rotation.x);
        hal_mtx_RotateY(&pgen->inst->parts[0].matrix, l3dObj->rotation.y);
        hal_mtx_RotateZ(&pgen->inst->parts[0].matrix, l3dObj->rotation.z);
        hal_mtx_Translate(&pgen->inst->parts[0].matrix, pgen->common.pos.x, pgen->common.pos.y,
                          pgen->common.pos.z);
        obj->common = &pgen->common;
        obj->inst = pgen->inst;

        pgen->base_tn = object_FindTNode(pgen->inst, "base", &pgen->base_node);
        pgen->main_tn = object_FindTNode(pgen->inst, "maintrns", &pgen->main_node);
        pgen->top_tn = object_FindTNode(pgen->inst, "top_top", &pgen->top_node);
        strcpy(nodeName, "cb_trns1");
        for (i = 0; i < PGEN_NUM_CBS; i++) {
            pgen->cb_tn[i] = object_FindTNode(pgen->inst, nodeName, &pgen->cb_node[i]);
            nodeName[7]++;
        }
        strcpy(nodeName, "cb1");
        for (i = 0; i < PGEN_NUM_CBS; i++) {
            pgen->cb_ids[i] = message_CreateAttachedNode(obj->id, nodeName, NULL);
            nodeName[2]++;
        }

        object_GetPoint(pgen->inst, "03", 0, &pgen->beam_frame, NULL, 0);
        pgen->beam_frame.down.x = -pgen->beam_frame.down.x;
        pgen->beam_frame.down.y = -pgen->beam_frame.down.y;
        pgen->beam_frame.down.z = -pgen->beam_frame.down.z;
        pgen->beam_scale.x = 1.8f * pgen->scale;
        pgen->beam_scale.y = 1.5f;
        pgen->beam_scale.z = 1.8f * pgen->scale;

        pgen->class_node = message_JoinGroup(
            group_ids[l3dObj->Side == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
        if (l3dObj->Class5Target != 0) {
            pgen->class5_node = message_JoinGroup(
                group_ids[l3dObj->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
        } else {
            pgen->class5_node = NODE_NIL;
        }
        pgen->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        pgen->side_node = message_JoinGroup(
            group_ids[l3dObj->Side == SIDE_ENEMY      ? GROUP_RADAR_ENEMY_BUILDINGS
                      : l3dObj->Side != SIDE_FRIENDLY ? GROUP_RADAR_OTHER_BUILDINGS
                                                      : GROUP_RADAR_FRIENDLY_BUILDINGS],
            obj);

        pgen->radius = pgen->inst->obj->radius * pgen->scale;
        pgen->main_angle = 0.0f;
        pgen->base_angle = 0.0f;
        pgen->cb_angle = 0.0f;
        pgen->collapse_time = 0.0f;
        pgen->collapse = 0.0f;
        pgen->part_ids[PGEN_PART_BASE] = NODE_NIL;
        pgen->part_ids[PGEN_PART_MAIN] = NODE_NIL;
        pgen->landed_ids[PGEN_PART_BASE] = NODE_NIL;
        pgen->landed_ids[PGEN_PART_MAIN] = NODE_NIL;
        pgen->PartsExploded = 0;
        pgen->cbs_destroyed = 0;
        pgen->OutOfRangeCount = 0;
        pgen->snd_on = 1;
        sndAddEmitterEx(&pgen->loop_snd, &pgen->common.pos.x, &pgen->common.vel.x, 14.0f, 0.6f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, 20, 1,
                        MAX_VOLUME, 60);

        if (!cutscene_playing) {
            ai_sys_Create(&pgen->ai, 0, obj, powergenerator_InitAI, NULL);
        } else {
            /* note: cb_health is set only below, so that in any other cutscene it holds what the
               memory had */
            pgen->state = PGEN_RUNNING;
            if (cutscene_after_level) {
                for (i = 0; i < PGEN_NUM_CBS - 1; i++) {
                    char pointName[4];
                    char detachName[12];
                    SFX_DETACH_NEW_MSG detach;

                    pgen->cb_health[i] = -1;
                    /* note: nothing reads this name */
                    pointName[0] = 'c';
                    pointName[1] = 'b';
                    pointName[2] = (char)(i + '1');
                    pointName[3] = '\0';
                    sfx_obj_InitDetachMsg(&detach);
                    detach.lifetime = 0.0f;
                    sprintf(detachName, "cb_trns%d", i + 1);
                    sfx_obj_CreateDetach(&detach, obj, detachName);
                    message_DeleteObject(pgen->cb_ids[i]);
                    pgen->cb_ids[i] = NODE_NIL;
                }
                pgen->cb_health[PGEN_NUM_CBS - 1] = 1;
                pgen->cbs_destroyed = PGEN_NUM_CBS - 1;
            }
        }
        sfx_holger_InitGlows(&pgen->glow, pgen->inst);
        break;
    }

    case MSG_DELETE:
        /* note: the beam's instance binst is not freed */
        if (pgen->snd_on == 1) {
            pgen->snd_on = 0;
            sndRemoveEmitter(&pgen->loop_snd);
        }
        if (!cutscene_playing) {
            /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
            ai_ReleaseL3DParam(pgen->ai, pgen->state == PGEN_COLLAPSING, (l3d_object *)pgen->l3dParam,
                               false, &pgen->l3dParam->DestroyEvent);
            ai_sys_Destroy(&pgen->ai);
        }
        sfx_holger_FreeGlows(&pgen->glow, pgen->inst);
        object_FreeInstance(pgen->inst);
        break;

    case MSG_UPDATE: {
        float dt = *(float *)data;
        float spin;

        sfx_jens_UpdateBlobBursts();
        switch (pgen->state) {
        case PGEN_RUNNING:
            spin = pgen->l3dParam->SpinSpeed * dt * 30.0f;
            pgen->base_angle = (float)fmod(pgen->base_angle + spin, 360.0);
            pgen->main_angle = (float)fmod(pgen->main_angle - spin, 360.0);
            pgen->cb_angle = (float)fmod(2.0f * spin + pgen->cb_angle, 360.0);
            break;
        case PGEN_COLLAPSING:
            pgen->collapse_time += dt / 1.5f;
            if (pgen->collapse_time > 1.0f) {
                pgen->collapse_time = 1.0f;
            }
            pgen->collapse = math_utility_EaseInOut(pgen->collapse_time);
            spin = pgen->l3dParam->SpinSpeed * dt * 30.0f * (1.0f - pgen->collapse);
            pgen->base_angle = (float)fmod(pgen->base_angle + spin, 360.0);
            pgen->main_angle = (float)fmod(pgen->main_angle - spin, 360.0);
            if (pgen->landed_ids[PGEN_PART_MAIN] != NODE_NIL) {
                pgen->PartLandPos[PGEN_PART_MAIN].y -= 6.0f;
                powergenerator_ExplodePart(pgen, PGEN_PART_MAIN);
            }
            if (pgen->landed_ids[PGEN_PART_BASE] != NODE_NIL) {
                powergenerator_ExplodePart(pgen, PGEN_PART_BASE);
            }
            if (pgen->PartsExploded == PGEN_NUM_PARTS) {
                message_DeleteObject(obj->id);
                return 1;
            }
            break;
        }

        if (pgen->l3dParam->OnMapGrid == 0 || l3d_IsObjectInRange(&pgen->common) != 0) {
            pgen->OutOfRangeCount = 0;
        } else {
            pgen->OutOfRangeCount += (char)frame_time_Count(dt); /* the original counts each update */
            if (pgen->OutOfRangeCount > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        if (pgen->glow.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&pgen->glow, pgen->inst, *(float *)data);
        }
        if (!cutscene_playing) {
            ai_sys_CheckRemove(pgen->ai);
        }
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *drawMsg = data;
        hal_matrix *mtx;
        hob_tnode *node;
        hal_vec3 beamScale;
        int j;

        mtx = &pgen->base_tn->matrix;
        node = pgen->base_node;
        TNODE_MATRIX_BEGIN(mtx, node);
        hal_mtx_RotateY(mtx, pgen->base_angle);
        TNODE_MATRIX_END(mtx, node);

        mtx = &pgen->main_tn->matrix;
        node = pgen->main_node;
        TNODE_MATRIX_BEGIN(mtx, node);
        hal_mtx_RotateY(mtx, pgen->main_angle);
        TNODE_MATRIX_END(mtx, node);

        mtx = &pgen->top_tn->matrix;
        node = pgen->top_node;
        TNODE_MATRIX_BEGIN(mtx, node);
        hal_mtx_Translate(mtx, 0.0f, pgen->collapse * 2.0f, 0.0f);
        TNODE_MATRIX_END(mtx, node);

        for (j = 0; j < PGEN_NUM_CBS; j++) {
            if (pgen->cb_health[j] > 0) {
                mtx = &pgen->cb_tn[j]->matrix;
                node = pgen->cb_node[j];
                TNODE_MATRIX_BEGIN(mtx, node);
                hal_mtx_RotateY(mtx, pgen->cb_angle);
                TNODE_MATRIX_END(mtx, node);
            }
        }

        obj_common_MakeMatrix(&pgen->inst->parts[0].matrix, &pgen->common, pgen->scale);
        if (object_DrawInstance(drawMsg->view, pgen->inst, &pgen->common.pos, pgen->radius) != 0 &&
            pgen->glow.kind != GLOW_NONE) {
            sfx_holger_DrawGlows(&pgen->glow, pgen->inst, drawMsg);
        }

        object_GetPoint(pgen->inst, "03", 0, &pgen->beam_frame, NULL, 0);
        pgen->beam_frame.down.x = -pgen->beam_frame.down.x;
        pgen->beam_frame.down.y = -pgen->beam_frame.down.y;
        pgen->beam_frame.down.z = -pgen->beam_frame.down.z;
        beamScale.x = (1.0f - pgen->collapse) * pgen->beam_scale.x;
        beamScale.y = (1.0f - pgen->collapse) * pgen->beam_scale.y;
        beamScale.z = (1.0f - pgen->collapse) * pgen->beam_scale.z;
        if (beamScale.y > 0.0f) {
            obj_common_MakeMatrixPerAxis(&pgen->binst->parts[0].matrix, &pgen->beam_frame, &beamScale);
            object_DrawInstance(drawMsg->view, pgen->binst, &pgen->beam_frame.pos, pgen->radius);
        }

        for (j = 0; j < PGEN_NUM_PARTS; j++) {
            if (pgen->part_ids[j] != NODE_NIL) {
                message_Send(pgen->part_ids[j], MSG_DETACH_DRAW, data);
            }
        }
        if (pgen->snd_on != 0) {
            sndUpdateEmitter(&pgen->loop_snd, &pgen->common.pos.x, &pgen->common.vel.x, MAX_VOLUME);
        }
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *dmg = data;
        char *hitPart;
        int cbIndex;
        bool alive;

        if (!cutscene_playing) {
            alive = ai_GetHealth(pgen->ai) > 0;
        } else {
            alive = true;
        }
        if (alive == true) {
            sfx_jens_CreateHitEffect(dmg);
            if (dmg->Hit != NULL && (hitPart = dmg->Hit->part_name) != NULL) {
                if (hitPart[0] == 'c' && hitPart[1] == 'b' && hitPart[2] == '_') {
                    cbIndex = hitPart[7] - '1';
                    if (pgen->cb_health[cbIndex] > 0) {
                        sndAddEmitter(NULL, &pgen->common.pos.x, &pgen->common.vel.x, 24.0f, 0.4f, 0,
                                      FX_ARMOR_HIT, 120, 60);
                        pgen->cb_health[cbIndex] -= dmg->Damage;
                        if (pgen->cb_health[cbIndex] <= 0) {
                            char pointName[4];
                            obj_common hitPoint;
                            SFX_DETACH_NEW_MSG detach;

                            pointName[0] = 'c';
                            pointName[1] = 'b';
                            pointName[2] = (char)(cbIndex + '1');
                            pointName[3] = '\0';
                            object_GetPoint(pgen->inst, pointName, 0, &hitPoint, NULL, 0);
                            sfx_holger_CreateShock(SHOCK_EXPLOSION, &hitPoint.pos, NULL, NULL,
                                                   pgen->scale * 1.3f, pgen->scale * 1.9f, 0.8f, 0.6f);
                            sfx_holger_CreateShock(SHOCK_EXPLOSION, &hitPoint.pos, NULL, NULL,
                                                   pgen->scale * 1.1f, pgen->scale * 2.0f, 0.8f, 0.5f);
                            sfx_holger_CreateShock(SHOCK_ION_EXPLOSION, &hitPoint.pos, NULL, NULL,
                                                   pgen->scale * 0.9f, pgen->scale * 2.2f, 0.8f, 0.45f);
                            explosions_CreateExplosion(&hitPoint.pos, pgen->scale * 4.0f);
                            sndAddEmitter(NULL, &pgen->common.pos.x, &pgen->common.vel.x, 24.0f, 0.6f, 0,
                                          FX_LARGE_EXPLOSION, 125, 80);
                            if (pgen->cb_ids[cbIndex] != NODE_NIL) {
                                message_DeleteObject(pgen->cb_ids[cbIndex]);
                            }
                            pgen->cb_ids[cbIndex] = NODE_NIL;
                            sfx_obj_InitDetachMsg(&detach);
                            detach.lifetime = 0.0f;
                            sfx_obj_CreateDetach(&detach, obj, hitPart);
                            pgen->cbs_destroyed++;

                            if (pgen->cbs_destroyed == PGEN_NUM_CBS) {
                                pgen->state = PGEN_COLLAPSING;
                                sfx_obj_InitDetachMsg(&detach);
                                detach.offset.x = 0.0f;
                                detach.offset.y = 0.0f;
                                detach.offset.z = 0.0f;
                                detach.vel.x = -0.5f;
                                detach.vel.y = -2.8f;
                                detach.vel.z = 0.5f;
                                detach.gravity = 2.4f;
                                detach.spin = 5.0f;
                                detach.lifetime = 2.5f;
                                pgen->part_ids[PGEN_PART_MAIN] =
                                    sfx_obj_CreateDetach(&detach, obj, "maintrns");
                                detach.vel.x = 0.2f;
                                detach.vel.y = 0.2f;
                                detach.vel.z = 0.9f;
                                detach.gravity = 1.3f;
                                detach.spin = 45.0f;
                                detach.lifetime = 3.4f;
                                pgen->part_ids[PGEN_PART_BASE] =
                                    sfx_obj_CreateDetach(&detach, obj, "base");

                                if (!cutscene_playing) {
                                    message_LeaveGroup(pgen->side_node, obj);
                                    message_LeaveGroup(pgen->class_node, obj);
                                    if (pgen->class5_node != NODE_NIL) {
                                        message_LeaveGroup(pgen->class5_node, obj);
                                    }
                                    message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                                    worldobjects_SetFlagAndModCounters(
                                        pgen->l3dParam->DestroyEvent.SetFlag,
                                        pgen->l3dParam->DestroyEvent.SetFlag_to,
                                        pgen->l3dParam->DestroyEvent.ModCount,
                                        pgen->l3dParam->DestroyEvent.ModAmount,
                                        pgen->l3dParam->DestroyEvent_ModCount2,
                                        pgen->l3dParam->DestroyEvent_ModAmount2);
                                    ai_CountKill(obj);
                                    ai_MakeUntargetable(obj);
                                }
                                if (pgen->snd_on == 1) {
                                    pgen->snd_on = 0;
                                    sndRemoveEmitter(&pgen->loop_snd);
                                }
                            }
                        }
                    }
                } else {
                    sndAddEmitter(NULL, &pgen->common.pos.x, &pgen->common.vel.x, 18.0f, 0.4f, 0,
                                  FX_ARMOR_HIT, 120, 60);
                }
            } else {
                sndAddEmitter(NULL, &pgen->common.pos.x, &pgen->common.vel.x, 18.0f, 0.4f, 0,
                              FX_ARMOR_HIT, 120, 60);
            }
        }
        if (dmg->ShotID != NODE_NIL) {
            message_DeleteObject(dmg->ShotID);
        }
        break;
    }

    case MSG_DETACH_END: {
        SFX_DETACH_END_MSG *endMsg = data;
        int k;

        for (k = 0; k < PGEN_NUM_PARTS; k++) {
            if (pgen->part_ids[k] == endMsg->id) {
                pgen->landed_ids[k] = pgen->part_ids[k];
                pgen->PartLandPos[k] = endMsg->pos;
                endMsg->id = NODE_NIL;
                return 1;
            }
        }
        break;
    }

    case MSG_DAMAGE_REQUEST: {
        DAMAGE_REQUEST_MSG *request = data;

        if (!cutscene_playing) {
            ai_HandleDamageRequest(obj, request);
        }
        break;
    }
    }
    return 1;
}

/* Sets up the AI record that powergenerator_Handler creates: the generator runs, each cb part has
   the level record's health for the difficulty, as the AI itself, and the AI is on the record's
   side. Called with the object's variables and their ai set; vars and data are not read. */
void __cdecl powergenerator_InitAI(message_obj *obj, void *vars, void *data)
{
    PGEN_OBJECT_VARS *pgen = obj->data;
    int part;

    pgen->state = PGEN_RUNNING;
    for (part = 0; part < PGEN_NUM_CBS; part++) {
        pgen->cb_health[part] = pgen->l3dParam->Health[game_difficulty];
    }
    ai_SetupHealth(pgen->ai, pgen->l3dParam->Health, pgen->l3dParam);
    ai_SetSide(pgen->ai, pgen->l3dParam->Side);
}

/* Blows up part (PGEN_PART_MAIN or PGEN_PART_BASE) at its PartLandPos: twelve pieces of debris, an
   explosion with every other one, and four shock waves. Then deletes the part's object, clears its
   ids and counts it in PartsExploded. landed_ids[part] must hold the object. */
void __cdecl powergenerator_ExplodePart(PGEN_OBJECT_VARS *pgen, uchar part)
{
    hal_vec3 worldDown;
    hal_rgba color;
    hal_vec3 pos;
    hal_vec3 vel;
    float life;
    float size;
    float rate;
    uchar i;

    worldDown.x = 0.0f;
    worldDown.y = 1.0f;
    worldDown.z = 0.0f;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 128;
    for (i = 0; i < 12; i++) {
        sfx_holger_GetRandomDir(&pos, &vel, 1.5f, 120, 0, 0);
        pos.x = pgen->PartLandPos[part].x + pos.x;
        pos.y = pgen->PartLandPos[part].y + pos.y;
        pos.z = pgen->PartLandPos[part].z + pos.z;
        sfx_holger_ScaleRandom(&vel, 2.0f, 4.0f);
        life = (float)((fabs(((rand() & 0x7f) - 64.0f) / 320.0f) + 0.6f) * 1.5);
        size = (float)((fabs(((rand() & 0x7f) - 64.0f) / 128.0f) + 1.0) * 3.0 + 6.0);
        rate = (float)(fabs(((rand() & 0x7f) - 64.0f) / 12.8f) + 12.0);
        sfx_holger_CreateDebris(&pos, &vel, rate, size, life);
        if ((i & 1) != 0) {
            sfx_holger_GetRandomDir(&pos, &vel, 5.0f, 120, 0, 0);
            sfx_holger_ScaleRandom(&pos, 0.25f, 1.5f);
            pos.x = pgen->PartLandPos[part].x + pos.x;
            pos.y = pgen->PartLandPos[part].y + pos.y;
            pos.z = pgen->PartLandPos[part].z + pos.z;
            explosions_CreateExplosion(&pos, ((rand() & 0x7f) - 64.0f) / 16.0f + 10.0f);
        }
    }
    sfx_holger_CreateShock(SHOCK_SMALL, &pgen->PartLandPos[part], &worldDown, &color, 0.5f, 15.0f, 1.5f,
                           0.5f);
    sfx_holger_CreateShock(SHOCK_SMALL, &pgen->PartLandPos[part], &worldDown, &color, 0.5f, 14.0f, 1.5f,
                           1.0f);
    sfx_holger_CreateShock(SHOCK_SMALL, &pgen->PartLandPos[part], &worldDown, &color, 0.5f, 13.0f, 1.5f,
                           1.5f);
    sfx_holger_CreateShock(SHOCK_EXPLOSION, &pgen->PartLandPos[part], &worldDown, &color, 0.5f, 12.0f,
                           0.75f, 0.25f);
    message_DeleteObject(pgen->landed_ids[part]);
    pgen->landed_ids[part] = NODE_NIL;
    pgen->part_ids[part] = NODE_NIL;
    pgen->PartsExploded++;
}
