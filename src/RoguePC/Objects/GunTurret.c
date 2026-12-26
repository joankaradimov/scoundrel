#include "rs3d_decls.h"

/* gunturret.c: the gun turrets that stand in a level: the twin laser turret, the missile turret, the mega
   turret, the single laser turret, and one whose level record chooses between lasers and missiles. A turret
   has its AI look for a target, turns its guns toward where a shot would meet it, and fires; a level's
   script can switch a whole class of them off through turret_active. One whose health is used up goes
   through a few blasts and stays as its destroyed model. */

/* message_obj.flags */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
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
#ifndef MSG_DAMAGE_REQUEST
#define MSG_DAMAGE_REQUEST 7 /* data: DAMAGE_REQUEST_MSG */
#endif
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif

/* AI_EVENT_MSG.Type */
#ifndef AI_EVENT_SET_SIDE
#define AI_EVENT_SET_SIDE 8 /* Kind.Data[0]: the new side */
#endif

#ifndef SIDE_ENEMY
#define SIDE_ENEMY 1
#endif
#ifndef TARGET_CLASS_NONE
#define TARGET_CLASS_NONE 6
#endif

/* indexes into group_ids */
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_FRIENDLY_BUILDINGS
#define GROUP_FRIENDLY_BUILDINGS 8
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
#define GROUP_RADAR_FRIENDLY_UNITS 22 /* in radar_blip_groups, as is the next */
#endif
#ifndef GROUP_RADAR_ENEMY_UNITS
#define GROUP_RADAR_ENEMY_UNITS 23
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

/* l3d_gturret.BaseType; any other value makes a GTURRET_TWIN_LASER */
#ifndef L3D_TYPE_GTURRET_MISSILE
#define L3D_TYPE_GTURRET_MISSILE 0x1e
#endif
#ifndef L3D_TYPE_GTURRET_MEGA
#define L3D_TYPE_GTURRET_MEGA 0x28
#endif
#ifndef L3D_TYPE_GTURRET_SINGLE_LASER
#define L3D_TYPE_GTURRET_SINGLE_LASER 0x41
#endif
#ifndef L3D_TYPE_GTURRET_LASER_OR_MISSILE
#define L3D_TYPE_GTURRET_LASER_OR_MISSILE 0x42
#endif

/* GTURRET_OBJECT_VARS.Type */
#ifndef GTURRET_TWIN_LASER
#define GTURRET_TWIN_LASER 0 /* i_gtu_hi */
#endif
#ifndef GTURRET_MISSILE
#define GTURRET_MISSILE 1 /* i_mtu_hi */
#endif
#ifndef GTURRET_MEGA
#define GTURRET_MEGA 2 /* megaturret; two lasers too */
#endif
#ifndef GTURRET_SINGLE_LASER
#define GTURRET_SINGLE_LASER 3 /* r_tur_hi */
#endif
#ifndef GTURRET_LASER_OR_MISSILE
#define GTURRET_LASER_OR_MISSILE 4 /* b_ttu_hi; the level record chooses */
#endif

/* GTURRET_OBJECT_VARS.State */
#ifndef GTURRET_STATE_START
#define GTURRET_STATE_START 0 /* until the first search for a target */
#endif
#ifndef GTURRET_STATE_ACTIVE
#define GTURRET_STATE_ACTIVE 1
#endif
#ifndef GTURRET_STATE_EXPLODING
#define GTURRET_STATE_EXPLODING 2 /* out of health, with Explosions blasts to come */
#endif
#ifndef GTURRET_STATE_DESTROYED
#define GTURRET_STATE_DESTROYED 3 /* shown by the destroyed model */
#endif

/* weapon types */
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
/* MISSILE_MSG.Type */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif

/* sound effects */
#ifndef FX_GTURRET_LASER
#define FX_GTURRET_LASER 0x16
#endif
#ifndef FX_GTURRET_EXPLOSION
#define FX_GTURRET_EXPLOSION 0x26
#endif
#ifndef FX_GTURRET_MOTOR
#define FX_GTURRET_MOTOR 0x27
#endif
#ifndef FX_ARMOR_HIT
#define FX_ARMOR_HIT 0x2a /* a shot hits armor */
#endif
#ifndef FX_GTURRET_MISSILE
#define FX_GTURRET_MISSILE 0x30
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

#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17 /* game_level: the second bonus level */
#endif

#ifndef MAX_UPDATES_OUT_OF_RANGE
#define MAX_UPDATES_OUT_OF_RANGE 20
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* the speeds a turret's shots fly at */
#ifndef GTURRET_LASER_SPEED
#define GTURRET_LASER_SPEED 10.0f
#endif
#ifndef GTURRET_MISSILE_SPEED
#define GTURRET_MISSILE_SPEED 5.0f
#endif

/* RecoilTime at which the barrels are all the way back; at 1 they are in place again */
#ifndef RECOIL_BACK_TIME
#define RECOIL_BACK_TIME 0.2f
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
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif

/* The message handler of a gun turret of any type. A turret whose level record has no health left for
   the difficulty is created as its destroyed model, which only GROUP_EFFECTS holds. One that loses its
   health goes through three to five blasts and changes to that model. Returns 1. */
int __cdecl gunturret_Handler(message_obj *obj, ushort msg, void *data)
{
    GTURRET_OBJECT_VARS *turret;

    turret = obj->data;
    switch (msg) {
    case MSG_NEW: {
        l3d_gturret *l3dParam;
        short type;
        int health;
        char *model;
        float inv_scale;
        char *body_name;
        char *guns_name;
        char *barrels_name;

        l3dParam = data;
        if ((obj->flags & OBJ_UMEM_SMALL) && sizeof(GTURRET_OBJECT_VARS) > OBJ_UMEM_SMALL_SIZE) {
            _assert("sizeof(GTURRET_OBJECT_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 805);
        }
        switch (l3dParam->BaseType) {
        default:
            type = GTURRET_TWIN_LASER;
            break;
        case L3D_TYPE_GTURRET_MISSILE:
            type = GTURRET_MISSILE;
            break;
        case L3D_TYPE_GTURRET_MEGA:
            type = GTURRET_MEGA;
            break;
        case L3D_TYPE_GTURRET_SINGLE_LASER:
            type = GTURRET_SINGLE_LASER;
            break;
        case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
            type = GTURRET_LASER_OR_MISSILE;
            break;
        }
        turret->l3dParam = l3dParam;
        health = turret->l3dParam->Health[game_difficulty];
        switch (type) {
        default:
            model = health > 0 ? "i_gtu_hi" : "i_gtu_hi_dst";
            break;
        case GTURRET_MISSILE:
            model = health > 0 ? "i_mtu_hi" : "i_gtu_hi_dst";
            break;
        case GTURRET_MEGA:
            model = health > 0 ? "megaturret" : "megaturdst";
            break;
        case GTURRET_SINGLE_LASER:
            model = health > 0 ? "r_tur_hi" : "r_tur_dst";
            break;
        case GTURRET_LASER_OR_MISSILE:
            model = health > 0 ? "b_ttu_hi" : "b_ttu_dst";
            break;
        }
        turret->inst = object_CreateInstance(model);
        if (turret->inst == NULL) {
            _assert("turret->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 850);
        }
        turret->common.pos.x = l3dParam->position.x;
        turret->common.pos.y = l3dParam->position.y;
        turret->common.pos.z = l3dParam->position.z;
        obj_common_SetAngles(&turret->common, l3dParam->rotation.x, l3dParam->rotation.y, l3dParam->rotation.z);
        turret->common.vel.x = turret->common.vel.y = turret->common.vel.z = 0.0f;
        inv_scale = 1.0f / turret->inst->obj->scale;
        turret->scale = inv_scale * l3dParam->scaling.x;
        hal_mtx_SetScale(&turret->inst->parts[0].matrix, l3dParam->scaling.x, l3dParam->scaling.y,
                         l3dParam->scaling.z);
        hal_mtx_RotateX(&turret->inst->parts[0].matrix, l3dParam->rotation.x);
        hal_mtx_RotateY(&turret->inst->parts[0].matrix, l3dParam->rotation.y);
        hal_mtx_RotateZ(&turret->inst->parts[0].matrix, l3dParam->rotation.z);
        hal_mtx_Translate(&turret->inst->parts[0].matrix, turret->common.pos.x, turret->common.pos.y,
                          turret->common.pos.z);
        obj->common = &turret->common;
        obj->inst = turret->inst;
        if (health > 0) {
            turret->hit_node = message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
            turret->radar_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS], obj);
            switch (type) {
            default:
                body_name = "top_tran";
                guns_name = "barrel_t";
                barrels_name = "rohr_tra";
                break;
            case GTURRET_MISSILE:
            case GTURRET_MEGA:
                body_name = "top_tran";
                guns_name = "barrel_t";
                barrels_name = "barrels";
                break;
            }
            turret->tnode_Body = object_FindTNode(turret->inst, body_name, &turret->body_node);
            if (turret->tnode_Body == NULL) {
                _assert("turret->tnode_Body != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 896);
            }
            turret->tnode_Guns = object_FindTNode(turret->inst, guns_name, &turret->guns_node);
            if (turret->tnode_Guns == NULL) {
                _assert("turret->tnode_Guns != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 898);
            }
            turret->tnode_Barrels = object_FindTNode(turret->inst, barrels_name, &turret->barrels_node);
            if (turret->tnode_Barrels == NULL) {
                _assert("turret->tnode_Barrels != NULL",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 900);
            }
            turret->side_node = message_JoinGroup(
                group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_BUILDINGS : GROUP_FRIENDLY_BUILDINGS], obj);
            if (l3dParam->Class5Target != 0) {
                turret->class5_node = message_JoinGroup(
                    group_ids[l3dParam->Side == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5], obj);
            } else {
                turret->class5_node = NODE_NIL;
            }
        } else {
            message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        }
        turret->radius = turret->inst->obj->radius * turret->scale;
        turret->Type = type;
        ai_sys_Create(&turret->ai, 0, obj, gunturret_InitAI, NULL);
        turret->Yaw = 0.0f;
        turret->Pitch = 0.0f;
        turret->updates_out_of_range = 0;
        turret->snd_on = false;
        break;
    }

    case MSG_DELETE:
        gunturret_StopTurretSound(turret);
        /* note: DestroyEvent starts with its counter, where ai_ReleaseL3DParam takes a flag */
        ai_ReleaseL3DParam(turret->ai, false, (l3d_object *)turret->l3dParam, false,
                           &turret->l3dParam->DestroyEvent);
        ai_sys_Destroy(&turret->ai);
        object_FreeInstance(turret->inst);
        break;

    case MSG_UPDATE: {
        float dt;

        dt = *(float *)data;
        turret->ExplosionTimer -= dt;
        switch (turret->State) {
        case GTURRET_STATE_START:
            gunturret_UpdateTarget(turret, 10.0f);
            break;

        case GTURRET_STATE_ACTIVE: {
            int active_index;

            active_index = 0;
            switch (turret->Type) { /* entry 3 of turret_active is the radar dish's */
            case GTURRET_TWIN_LASER:
                active_index = 0;
                break;
            case GTURRET_MISSILE:
                active_index = 1;
                break;
            case GTURRET_MEGA:
                active_index = 2;
                break;
            case GTURRET_SINGLE_LASER:
                active_index = 4;
                break;
            case GTURRET_LASER_OR_MISSILE:
                active_index = 5;
                break;
            }
            if (turret_active[active_index] == true) {
                hal_vec3 saved_dir;
                hal_matrix aim_mtx;
                bool target_in_cone;

                gunturret_UpdateTarget(turret, dt);
                gunturret_AimTurret(turret, dt);
                /* the AI tests its cone along dir, which takes the guns' direction for the call */
                saved_dir = turret->common.dir;
                hal_mtx_SetRotateX(&aim_mtx, turret->Pitch);
                hal_mtx_RotateY(&aim_mtx, turret->Yaw + 180.0f);
                hal_mtx_TransformPoint(&aim_mtx, &saved_dir, &turret->common.dir);
                target_in_cone = ai_IsTargetInFireCone(turret->ai);
                turret->common.dir = saved_dir;
                if (target_in_cone) {
                    ai_UpdateGun(turret->ai, dt, 0, 0);
                }
            }
            break;
        }

        case GTURRET_STATE_EXPLODING:
            /* note: the second time in this update, so the timer runs at double speed */
            turret->ExplosionTimer -= dt;
            if (turret->ExplosionTimer <= 0.0) {
                hal_vec3 blast_pos;

                turret->ExplosionTimer = (float)(fabs(RANDOM_PLUS_MINUS(0.08f)) + 0.1f);
                blast_pos.x = RANDOM_PLUS_MINUS(0.16f) * 4.0f + turret->common.pos.x;
                blast_pos.y = (float)(turret->common.pos.y - fabs(RANDOM_PLUS_MINUS(0.2f) * 4.0f));
                blast_pos.z = RANDOM_PLUS_MINUS(0.16f) * 4.0f + turret->common.pos.z;
                explosions_CreateDefaultExplosion(&blast_pos);
                gunturret_PlayHitSound(turret);
                turret->Explosions--;
                if (turret->Explosions <= 0) {
                    int count;
                    int i;
                    hal_vec3 debris_pos;
                    hal_vec3 debris_vel;
                    float life;
                    float size;
                    float rate;

                    explosions_CreateExplosion(&turret->common.pos, turret->radius * 3.0f);
                    weapons_CreateExplosionLight(&turret->common.pos);
                    gunturret_PlayExplosionSound(turret);
                    turret->State = GTURRET_STATE_DESTROYED;
                    gunturret_CreateDestroyedInstance(turret);
                    obj->inst = NULL;
                    message_LeaveGroup(turret->hit_node, obj);
                    if (turret->Type != GTURRET_MEGA) {
                        count = rand() % 4 + 3;
                    } else {
                        count = rand() % 3 + 5;
                    }
                    for (i = 0; i < count; i++) {
                        sfx_holger_GetRandomDir(&debris_pos, &debris_vel, turret->radius / 2.0f, 60, 0, 0);
                        debris_pos.x += turret->common.pos.x;
                        debris_pos.y += turret->common.pos.y;
                        debris_pos.z += turret->common.pos.z;
                        sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
                        if (turret->Type != GTURRET_MEGA) {
                            life = (float)(fabs(RANDOM_PLUS_MINUS(0.3f)) + 0.3f);
                            size = (float)(fabs(RANDOM_PLUS_MINUS(1.5f)) + 2.0f);
                            rate = (float)(fabs(RANDOM_PLUS_MINUS(5.0f)) + 12.0f);
                        } else {
                            life = (float)(fabs(RANDOM_PLUS_MINUS(0.5f)) + 0.5f);
                            size = (float)(fabs(RANDOM_PLUS_MINUS(2.5f)) + 3.0f);
                            rate = (float)(fabs(RANDOM_PLUS_MINUS(8.0f)) + 18.0f);
                        }
                        sfx_holger_CreateDebris(&debris_pos, &debris_vel, rate, size, life);
                    }
                }
            }
            break;
        }
        if (turret->Type != GTURRET_MISSILE) {
            gunturret_UpdateRecoil(turret, dt * 4.0f);
        }
        if (l3d_IsObjectInRange(&turret->common)) {
            turret->updates_out_of_range = 0;
        } else {
            turret->updates_out_of_range += (char)frame_time_Count(dt); /* the original counts each update */
            if (turret->updates_out_of_range > MAX_UPDATES_OUT_OF_RANGE) {
                message_DeleteObject(obj->id);
                return 1;
            }
        }
        ai_sys_CheckRemove(turret->ai);
        break;
    }

    case MSG_DRAW: {
        DRAW_MSG *draw;

        draw = data;
        if (turret->State != GTURRET_STATE_DESTROYED) {
            hal_matrix *mtx;
            hob_tnode *node;

            mtx = &turret->tnode_Body->matrix;
            node = turret->body_node;
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_RotateY(mtx, turret->Yaw);
            TNODE_END_MATRIX(mtx, node);

            mtx = &turret->tnode_Guns->matrix;
            node = turret->guns_node;
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_RotateX(mtx, turret->Pitch);
            TNODE_END_MATRIX(mtx, node);

            mtx = &turret->tnode_Barrels->matrix;
            node = turret->barrels_node;
            TNODE_BEGIN_MATRIX(mtx, node);
            hal_mtx_Translate(mtx, 0.0f, 0.0f, turret->RecoilAmount * 4.0f);
            TNODE_END_MATRIX(mtx, node);
        }
        if (turret->snd_on) {
            ushort pitch_bend;

            sndUpdateEmitter(&turret->loop_snd, &turret->common.pos.x, &turret->common.vel.x, 100);
            pitch_bend = turret->snd_pitch;
            sndFXPitchBend(sndEmitterVoiceID(&turret->loop_snd), pitch_bend);
        }
        object_DrawInstance(draw->view, turret->inst, &turret->common.pos, turret->radius);
        break;
    }

    case MSG_DAMAGE: {
        DAMAGE_MSG *hit;

        hit = data;
        if (ai_GetHealth(turret->ai) > 0) {
            sfx_jens_CreateHitEffect(hit);
            gunturret_PlayHitSound(turret);
            if (ai_ApplyDamage(turret->ai, hit->Damage) <= 0) {
                gunturret_StopTurretSound(turret);
                turret->State = GTURRET_STATE_EXPLODING;
                turret->ExplosionTimer = 0.0f;
                turret->Explosions = rand() % 3 + 3;
                if (game_level != LEVEL_SILVER_BONUS) {
                    sfx_jens_CreateSmoke(&turret->common.pos, NODE_NIL, 1.6f, 0.7f, 1.2f, 1.5f);
                }
                message_LeaveGroup(turret->radar_node, obj);
                message_LeaveGroup(turret->side_node, obj);
                if (turret->class5_node != NODE_NIL) {
                    message_LeaveGroup(turret->class5_node, obj);
                }
                message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
                worldobjects_SetFlagAndModCounters(
                    turret->l3dParam->DestroyEvent.SetFlag, turret->l3dParam->DestroyEvent.SetFlag_to,
                    turret->l3dParam->DestroyEvent.ModCount, turret->l3dParam->DestroyEvent.ModAmount,
                    turret->l3dParam->DestroyEvent_ModCount2, turret->l3dParam->DestroyEvent_ModAmount2);
                ai_CountKill(obj);
                ai_ClearTarget(turret->ai);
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
        case AI_EVENT_SET_SIDE:
            if (ai_GetHealth(turret->ai) > 0) {
                message_LeaveGroup(turret->radar_node, obj);
                turret->radar_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_RADAR_ENEMY_UNITS : GROUP_RADAR_FRIENDLY_UNITS],
                    obj);
                message_LeaveGroup(turret->side_node, obj);
                /* note: the vehicles' groups, while MSG_NEW joins the buildings' */
                turret->side_node = message_JoinGroup(
                    group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_VEHICLES : GROUP_FRIENDLY_VEHICLES], obj);
                if (turret->class5_node != NODE_NIL) {
                    message_LeaveGroup(turret->class5_node, obj);
                    if (turret->l3dParam->Class5Target != 0) {
                        turret->class5_node = message_JoinGroup(
                            group_ids[event->Kind.Data[0] == SIDE_ENEMY ? GROUP_ENEMY_CLASS5 : GROUP_FRIENDLY_CLASS5],
                            obj);
                    }
                }
                ai_SetSide(turret->ai, event->Kind.Data[0]);
            }
            break;
        }
    }
        /* fall through */
        /* note: an event is no DAMAGE_REQUEST_MSG, but is handed on as one */
    case MSG_DAMAGE_REQUEST:
        ai_HandleDamageRequest(obj, data);
        break;

    case MSG_GET_TYPE: {
        OBJECT_TYPE_MSG *answer;

        answer = data;
        answer->Type = turret->l3dParam->BaseType;
        return 1;
    }
    }
    return 1;
}

/* Sets up the AI that ai_sys_Create has made for a turret, from the turret's level record and Type, which
   have to be set: health, state, recoil, targeting, side, and gun 0 with the fire function of the type.
   vars and data are not read. */
void __cdecl gunturret_InitAI(message_obj *obj, void *vars, void *data)
{
    GTURRET_OBJECT_VARS *turret;
    l3d_gturret *l3dParam;

    turret = obj->data;
    if (ai_SetupHealth(turret->ai, turret->l3dParam->Health, turret->l3dParam) > 0) {
        turret->State = GTURRET_STATE_START;
    } else {
        turret->State = GTURRET_STATE_DESTROYED;
    }
    turret->ExplosionTimer = 0.0f;
    turret->RecoilTime = 1.0f;
    turret->RecoilAmount = 0.0f;
    turret->ShotPoint = 0;
    turret->TrackingSpeed = turret->l3dParam->TrackingSpeed[game_difficulty];
    if (!(turret->TrackingSpeed > 0.0f)) {
        _assert("turret->TrackingSpeed > 0.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 167);
    }
    ai_SetupTargeting(turret->ai, turret->l3dParam->ViewAngle[game_difficulty],
                      turret->l3dParam->ViewRange[game_difficulty], turret->l3dParam->FireAngle[game_difficulty],
                      turret->l3dParam->FireRange[game_difficulty]);
    ai_SetSide(turret->ai, turret->l3dParam->Side);
    l3dParam = turret->l3dParam;
    switch (turret->Type) {
    case GTURRET_MISSILE:
        ai_SetupGun(turret->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    gunturret_FireMissiles, 0, GTURRET_MISSILE_SPEED, 50.0f, l3dParam->Spread[game_difficulty]);
        break;
    case GTURRET_SINGLE_LASER:
        ai_SetupGun(turret->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    gunturret_FireLaser, 0, GTURRET_LASER_SPEED, 15.0f, l3dParam->Spread[game_difficulty]);
        break;
    case GTURRET_LASER_OR_MISSILE:
        ai_SetupGun(turret->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    gunturret_FireLasersOrMissiles, 0, GTURRET_LASER_SPEED, 50.0f,
                    l3dParam->Spread[game_difficulty]);
        break;
    default:
        ai_SetupGun(turret->ai, l3dParam->BurstTime, l3dParam->PauseTime, l3dParam->Shots, l3dParam->Jitter,
                    gunturret_FireTwinLasers, 0, GTURRET_LASER_SPEED, 15.0f, l3dParam->Spread[game_difficulty]);
        break;
    }
}

/* Plays the sound of the turret's last and biggest explosion where it stands. */
void __cdecl gunturret_PlayExplosionSound(GTURRET_OBJECT_VARS *turret)
{
    sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 25.0f, 0.8f, 0, FX_GTURRET_EXPLOSION, MAX_VOLUME,
                  90);
}

/* Plays the sound of a hit on the turret; each blast of a turret that explodes has it too. */
void __cdecl gunturret_PlayHitSound(GTURRET_OBJECT_VARS *turret)
{
    sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 24.0f, 0.5f, 0, FX_ARMOR_HIT, MAX_VOLUME, 80);
}

/* Stops the sound of the turret's motor, if it is on. */
void __cdecl gunturret_StopTurretSound(GTURRET_OBJECT_VARS *turret)
{
    if (turret->snd_on == true) {
        turret->snd_on = false;
        sndRemoveEmitter(&turret->loop_snd);
    }
}

/* The fire function of GTURRET_TWIN_LASER and GTURRET_MEGA: fires a laser from each of the two gun points
   and starts the recoil, but only when both have a clear line of fire. shot is not read. Returns 0: the
   gun stays in use. */
int __cdecl gunturret_FireTwinLasers(message_obj *obj, int shot)
{
    GTURRET_OBJECT_VARS *turret;
    obj_common muzzle1;
    obj_common muzzle2;
    hal_matrix mtx;
    float block_dist1;
    float block_dist2;

    turret = obj->data;
    object_GetPoint(turret->inst, "a_b", 0, &muzzle1, &mtx, 0);
    object_GetPoint(turret->inst, "a_b", 1, &muzzle2, &mtx, 1);
    ai_ApplySpread(turret->ai, &muzzle1, false);
    ai_ApplySpread(turret->ai, &muzzle2, true);
    if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true &&
        ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
        ai_FireWeapon(turret->ai, 2, &muzzle1, &gunturret_shot_scale, 1, GTURRET_LASER_SPEED, block_dist1);
        ai_FireWeapon(turret->ai, 2, &muzzle2, &gunturret_shot_scale, 0, GTURRET_LASER_SPEED, block_dist2);
        turret->RecoilTime = 0.0f;
        sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 18.0f, 0.5f, 0, FX_GTURRET_LASER, MAX_VOLUME,
                      40);
    }
    return 0;
}

/* The fire function of GTURRET_SINGLE_LASER: fires a laser when the line of fire is clear, without a
   recoil. shot is not read. Returns 0: the gun stays in use. */
int __cdecl gunturret_FireLaser(message_obj *obj, int shot)
{
    GTURRET_OBJECT_VARS *turret;
    obj_common muzzle;
    float block_dist;

    turret = obj->data;
    object_GetPoint(turret->inst, "a", 0, &muzzle, NULL, 0);
    ai_ApplySpread(turret->ai, &muzzle, false);
    if (ai_IsLineOfFireClear(turret->ai, &muzzle, 0, &block_dist) == true) {
        ai_FireWeapon(turret->ai, WEAPON_LASER, &muzzle, &gunturret_shot_scale, 1, GTURRET_LASER_SPEED, block_dist);
        sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 15.0f, 0.5f, 0, FX_GTURRET_LASER, MAX_VOLUME,
                      40);
    }
    return 0;
}

/* The fire function of GTURRET_MISSILE: fires a missile from each of the two gun points that has a clear
   line of fire, or with SingleShot in the level record from one of them, in turn, and tells the missiles
   their target when the record has Homing. Fires nothing when the target is below the record's HeightLimit,
   a height in quarters of the world's unit (y points down), or no missile is left. The missiles come off the
   record's own count, whether or not they can be fired. The AI has to have a target. shot is not read.
   Returns 1 when this call uses the count up, after which the gun is not fired again, else 0; a count that
   was used up before gives 0 too. */
int __cdecl gunturret_FireMissiles(message_obj *obj, int shot)
{
    GTURRET_OBJECT_VARS *turret;
    l3d_gturret_missiles *l3dParam;
    obj_common muzzle1; /* the target's placement first */
    obj_common muzzle2;
    hal_matrix mtx;
    float block_dist1;
    float block_dist2;
    int *ammo;
    int empty;
    MISSILE_MSG mc;
    ushort missile1;
    ushort missile2;

    turret = obj->data;
    l3dParam = (l3d_gturret_missiles *)turret->l3dParam;
    if (ai_GetTargetCommon(turret->ai, &muzzle1)->pos.y > l3dParam->HeightLimit * 0.25f) {
        return 0;
    }
    ammo = &l3dParam->Missiles[game_difficulty];
    empty = 0;
    if (*ammo > 0) {
        *ammo -= l3dParam->SingleShot ? 1 : 2;
        if (*ammo <= 0) {
            empty = 1;
        }
        mc.Type = WEAPON_SET_TARGET;
        mc.TargetID = ai_GetTargetID(turret->ai);
        mc.SteerInterval = l3dParam->SteerInterval[game_difficulty] * 0.033333335f; /* from 1/30 seconds */
        mc.MaxActiveTime = 0.0f;
        mc.MaxSpeed = 0.0f;
        mc.TurnRate = -1.0f;
        mc.AvoidGround = 2;
        object_GetPoint(turret->inst, "a_b", 0, &muzzle1, &mtx, 0);
        object_GetPoint(turret->inst, "a_b", 1, &muzzle2, &mtx, 1);
        ai_ApplySpread(turret->ai, &muzzle1, false);
        ai_ApplySpread(turret->ai, &muzzle2, true);
        missile1 = missile2 = NODE_NIL;
        if (!l3dParam->SingleShot) {
            if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true) {
                missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle1, NULL, 0, GTURRET_MISSILE_SPEED,
                                         block_dist1);
                weapons_CreateExplosionLightColor(&muzzle1.pos, 128);
            }
            if (ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
                missile2 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle2, NULL, 0, GTURRET_MISSILE_SPEED,
                                         block_dist2);
                weapons_CreateExplosionLightColor(&muzzle2.pos, 128);
            }
        } else {
            turret->ShotPoint ^= 1;
            if (turret->ShotPoint) {
                if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true) {
                    missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle1, NULL, 0,
                                             GTURRET_MISSILE_SPEED, block_dist1);
                    weapons_CreateExplosionLightColor(&muzzle1.pos, 128);
                }
            } else {
                if (ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
                    missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle2, NULL, 0,
                                             GTURRET_MISSILE_SPEED, block_dist2);
                    weapons_CreateExplosionLightColor(&muzzle2.pos, 128);
                }
            }
        }
        if (l3dParam->Homing) {
            if (missile1 != NODE_NIL) {
                message_Send(missile1, MSG_WEAPON_SET, &mc);
            }
            if (missile2 != NODE_NIL) {
                message_Send(missile2, MSG_WEAPON_SET, &mc);
            }
        }
        if (missile1 != NODE_NIL || missile2 != NODE_NIL) {
            sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 19.0f, 0.5f, 0, FX_GTURRET_MISSILE,
                          MAX_VOLUME, 40);
        }
    }
    return empty;
}

/* The fire function of GTURRET_LASER_OR_MISSILE. Without UseMissiles in the level record it is
   gunturret_FireTwinLasers without the recoil; with it, it is gunturret_FireMissiles without the light at
   the gun points. shot is not read. Returns 0 always: the gun stays in use when the missiles are gone. */
int __cdecl gunturret_FireLasersOrMissiles(message_obj *obj, int shot)
{
    GTURRET_OBJECT_VARS *turret;
    l3d_gturret_lasers_or_missiles *l3dParam;
    obj_common muzzle1; /* for missiles the target's placement first */
    obj_common muzzle2;
    hal_matrix mtx;
    float block_dist1;
    float block_dist2;
    int *ammo;
    int empty;
    MISSILE_MSG mc;
    ushort missile1;
    ushort missile2;

    turret = obj->data;
    l3dParam = (l3d_gturret_lasers_or_missiles *)turret->l3dParam;
    if (!l3dParam->UseMissiles) {
        object_GetPoint(turret->inst, "a_b", 0, &muzzle1, &mtx, 0);
        object_GetPoint(turret->inst, "a_b", 1, &muzzle2, &mtx, 1);
        ai_ApplySpread(turret->ai, &muzzle1, false);
        ai_ApplySpread(turret->ai, &muzzle2, true);
        if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true &&
            ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
            ai_FireWeapon(turret->ai, 2, &muzzle1, &gunturret_shot_scale, 1, GTURRET_LASER_SPEED, block_dist1);
            ai_FireWeapon(turret->ai, 2, &muzzle2, &gunturret_shot_scale, 0, GTURRET_LASER_SPEED, block_dist2);
            sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 18.0f, 0.5f, 0, FX_GTURRET_LASER,
                          MAX_VOLUME, 40);
        }
    } else {
        if (ai_GetTargetCommon(turret->ai, &muzzle1)->pos.y > l3dParam->HeightLimit * 0.25f) {
            return 0;
        }
        ammo = &l3dParam->Missiles[game_difficulty];
        empty = 0;
        if (*ammo > 0) {
            *ammo -= l3dParam->SingleShot ? 1 : 2;
            if (*ammo <= 0) {
                empty = 1;
            }
            (void)empty; /* note: nothing reads it here, so the gun is not told that the missiles are gone */
            mc.Type = WEAPON_SET_TARGET;
            mc.TargetID = ai_GetTargetID(turret->ai);
            mc.SteerInterval = l3dParam->SteerInterval[game_difficulty] * 0.033333335f; /* from 1/30 seconds */
            mc.MaxActiveTime = 0.0f;
            mc.MaxSpeed = 0.0f;
            mc.TurnRate = -1.0f;
            mc.AvoidGround = 2;
            object_GetPoint(turret->inst, "a_b", 0, &muzzle1, &mtx, 0);
            object_GetPoint(turret->inst, "a_b", 1, &muzzle2, &mtx, 1);
            ai_ApplySpread(turret->ai, &muzzle1, false);
            ai_ApplySpread(turret->ai, &muzzle2, true);
            missile1 = missile2 = NODE_NIL;
            if (!l3dParam->SingleShot) {
                if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true) {
                    missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle1, NULL, 0,
                                             GTURRET_MISSILE_SPEED, block_dist1);
                }
                if (ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
                    missile2 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle2, NULL, 0,
                                             GTURRET_MISSILE_SPEED, block_dist2);
                }
            } else {
                turret->ShotPoint ^= 1;
                if (turret->ShotPoint) {
                    if (ai_IsLineOfFireClear(turret->ai, &muzzle1, 0, &block_dist1) == true) {
                        missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle1, NULL, 0,
                                                 GTURRET_MISSILE_SPEED, block_dist1);
                    }
                } else {
                    if (ai_IsLineOfFireClear(turret->ai, &muzzle2, 0, &block_dist2) == true) {
                        missile1 = ai_FireWeapon(turret->ai, WEAPON_ENEMY_MISSILE, &muzzle2, NULL, 0,
                                                 GTURRET_MISSILE_SPEED, block_dist2);
                    }
                }
            }
            if (l3dParam->Homing) {
                if (missile1 != NODE_NIL) {
                    message_Send(missile1, MSG_WEAPON_SET, &mc);
                }
                if (missile2 != NODE_NIL) {
                    message_Send(missile2, MSG_WEAPON_SET, &mc);
                }
            }
            if (missile1 != NODE_NIL || missile2 != NODE_NIL) {
                sndAddEmitter(NULL, &turret->common.pos.x, &turret->common.vel.x, 19.0f, 0.5f, 0, FX_GTURRET_MISSILE,
                              MAX_VOLUME, 40);
            }
        }
    }
    return 0;
}

/* Lets the AI search for a target of the level record's TargetClass when its search is due, dt seconds
   after the last call, and makes the turret active, whether or not one is found. */
void __cdecl gunturret_UpdateTarget(GTURRET_OBJECT_VARS *turret, float dt)
{
    ai_UpdateTarget(turret->ai, turret->l3dParam->TargetClass, TARGET_CLASS_NONE, dt);
    turret->State = GTURRET_STATE_ACTIVE;
}

/* Turns the guns (Yaw and Pitch) towards where a shot would meet the target, by at most TrackingSpeed
   degrees for each 1/30 second of dt, and keeps Pitch within gunturret_pitch_limits of the turret's type.
   The motor's sound is on while the guns were more than 10 degrees off before the turn. Without a target in
   view nothing happens, and the sound stays as it is. */
void __cdecl gunturret_AimTurret(GTURRET_OBJECT_VARS *turret, float dt)
{
    hal_vec3 saved_dir;
    hal_matrix aim_mtx;
    bool target_in_view;

    /* the AI tests its cone along dir, which takes the guns' direction for the calls */
    saved_dir = turret->common.dir;
    hal_mtx_SetRotateX(&aim_mtx, turret->Pitch);
    hal_mtx_RotateY(&aim_mtx, turret->Yaw + 180.0f);
    hal_mtx_TransformPoint(&aim_mtx, &saved_dir, &turret->common.dir);
    target_in_view = ai_HasTarget(turret->ai) == true && ai_IsTargetInView(turret->ai) == true;
    turret->common.dir = saved_dir;

    if (target_in_view == true) {
        obj_common target_buf;
        obj_common *target;
        hal_vec3 lead_pos;
        hal_matrix mtx;
        hal_matrix inv_mtx;
        hal_vec3 aim_dir;    /* first the target's place seen from the guns */
        hal_vec3 target_dir; /* then the guns' new direction */
        float angle;

        target = ai_GetTargetCommon(turret->ai, &target_buf);
        /* note: GTURRET_LASER_OR_MISSILE leads by the lasers' speed when it fires missiles too */
        switch (turret->Type) {
        case GTURRET_MISSILE:
            ai_LeadTarget(&turret->common, target, GTURRET_MISSILE_SPEED, &lead_pos);
            break;
        default:
            ai_LeadTarget(&turret->common, target, GTURRET_LASER_SPEED, &lead_pos);
            break;
        }

        /* the direction from the guns to the target, in the turret's own space */
        obj_common_MakeMatrix(&mtx, &turret->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &lead_pos, &aim_dir);
        aim_dir.y += gunturret_gun_heights[turret->Type] * turret->scale;
        hal_vec_NormalizeCopy(&target_dir, &aim_dir);

        /* the direction the guns have now */
        hal_mtx_SetRotateX(&mtx, turret->Pitch + 180.0f);
        hal_mtx_RotateY(&mtx, turret->Yaw);
        hal_mtx_TransformPoint(&mtx, &gunturret_forward, &aim_dir);

        angle = hal_Acos(hal_vec_Dot(&aim_dir, &target_dir)) * DEG_PER_RAD;
        if (angle > 0.001f) {
            bool motor_on;
            hal_vec3 axis; /* then the new direction, for each of the two angles */
            hal_quat rot;

            motor_on = false;
            if (angle > 10.0f) {
                motor_on = true;
            }
            if (dt * 30.0f * turret->TrackingSpeed < angle) {
                angle = dt * 30.0f * turret->TrackingSpeed;
            }
            hal_vec_Cross(&axis, &aim_dir, &target_dir);
            hal_vec_Normalize(&axis);
            hal_quat_SetAxisAngle(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &aim_dir, &target_dir);

            axis.x = target_dir.x;
            axis.y = 0.0f;
            axis.z = target_dir.z;
            angle = gunturret_GetYaw(&gunturret_forward, &axis);
            hal_mtx_SetRotateY(&mtx, -angle + 180.0f);
            hal_mtx_TransformPoint(&mtx, &target_dir, &axis);
            axis.x = 0.0f;
            turret->Yaw = angle + 180.0f;
            turret->Pitch = gunturret_GetPitch(&gunturret_forward, &axis) + 180.0f;
            if (turret->Pitch > 180.0f) {
                if (360.0f - turret->Pitch > gunturret_pitch_limits[turret->Type][0]) {
                    turret->Pitch = 360.0f - gunturret_pitch_limits[turret->Type][0];
                }
            } else if (-turret->Pitch < gunturret_pitch_limits[turret->Type][1]) {
                turret->Pitch = -gunturret_pitch_limits[turret->Type][1];
            }
            if (motor_on) {
                gunturret_StartTurretSound(turret);
            } else {
                gunturret_StopTurretSound(turret);
            }
        } else {
            gunturret_StopTurretSound(turret);
        }
    }
}

/* Returns the angle in degrees between ref and dir, negative when the shorter turn from ref to dir, both
   taken without their y, has an axis with a negative y. note: the angle itself is that of the whole vectors.
   Neither may be of length 0. */
float __cdecl gunturret_GetYaw(hal_vec3 *ref, hal_vec3 *dir)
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
float __cdecl gunturret_GetPitch(hal_vec3 *ref, hal_vec3 *dir)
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

/* Starts the sound of the turret's motor, unless it is on. */
void __cdecl gunturret_StartTurretSound(GTURRET_OBJECT_VARS *turret)
{
    if (!turret->snd_on) {
        turret->snd_on = true;
        turret->snd_pitch = 0x2000; /* no bend */
        sndAddEmitterEx(&turret->loop_snd, &turret->common.pos.x, &turret->common.vel.x, 8.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, FX_GTURRET_MOTOR, 1,
                        100, 40);
    }
}

/* Frees the turret's instance and puts one of its type's destroyed model in its place. The object's own inst
   is left to the caller. */
void __cdecl gunturret_CreateDestroyedInstance(GTURRET_OBJECT_VARS *turret)
{
    l3d_gturret *l3dParam;

    object_FreeInstance(turret->inst);
    switch (turret->Type) {
    case GTURRET_MEGA:
        turret->inst = object_CreateInstance("megaturdst");
        break;
    case GTURRET_SINGLE_LASER:
        turret->inst = object_CreateInstance("r_tur_dst");
        break;
    case GTURRET_LASER_OR_MISSILE:
        turret->inst = object_CreateInstance("b_ttu_dst");
        break;
    default:
        turret->inst = object_CreateInstance("i_gtu_hi_dst");
        break;
    }
    if (turret->inst == NULL) {
        _assert("turret->inst", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\GunTurret.c", 730);
    }
    l3dParam = turret->l3dParam;
    hal_mtx_SetScale(&turret->inst->parts[0].matrix, l3dParam->scaling.x, l3dParam->scaling.y, l3dParam->scaling.z);
    hal_mtx_RotateX(&turret->inst->parts[0].matrix, l3dParam->rotation.x);
    hal_mtx_RotateY(&turret->inst->parts[0].matrix, l3dParam->rotation.y);
    hal_mtx_RotateZ(&turret->inst->parts[0].matrix, l3dParam->rotation.z);
    hal_mtx_Translate(&turret->inst->parts[0].matrix, turret->common.pos.x, turret->common.pos.y,
                      turret->common.pos.z);
}

/* Moves the recoil on by dt, in units of its whole length: RecoilAmount goes from 0 to 1 by RECOIL_BACK_TIME
   and is back at 0 when RecoilTime gets to 1. Nothing happens after that; RecoilTime 0 starts a new one. */
void __cdecl gunturret_UpdateRecoil(GTURRET_OBJECT_VARS *turret, float dt)
{
    if (turret->RecoilTime < 1.0f) {
        turret->RecoilTime += dt;
        if (turret->RecoilTime > 1.0f) {
            turret->RecoilTime = 1.0f;
            turret->RecoilAmount = 0.0f;
        } else if (turret->RecoilTime < RECOIL_BACK_TIME) {
            turret->RecoilAmount = turret->RecoilTime * 5.0f;
        } else {
            turret->RecoilAmount = 1.0f - (turret->RecoilTime - RECOIL_BACK_TIME) * 1.25f;
        }
    }
}
