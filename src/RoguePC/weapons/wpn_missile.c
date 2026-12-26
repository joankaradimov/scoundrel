#include "rs3d_decls.h"

/* wpn_missile.c: the missiles, torpedoes and cluster missiles that weapons_Fire creates, the player's and
   the enemies'. Each is an object with a MISSILE_VARS: it flies straight on or homes on the target it was
   given, and once its active time is over it falls to the ground, or, a cluster missile, splits into seven
   missiles. One that is after the player sounds a warning, a beep that gets faster and then a continuous
   tone. The four emitters of the fly-by sound are shared by all missiles in flight. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif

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
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG, whose Type is one of WEAPON_SET_* */
#endif
#ifndef MSG_GET_TYPE
#define MSG_GET_TYPE 11 /* data: OBJECT_TYPE_MSG, for the answer */
#endif
#ifndef MSG_DLIGHT_SET
#define MSG_DLIGHT_SET 0x1000
#endif

/* what MSG_WEAPON_SET sets (Type) */
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif
#ifndef WEAPON_SET_POWER
#define WEAPON_SET_POWER 1 /* multiplies it by Value */
#endif
#ifndef WEAPON_SET_MAX_SPEED
#define WEAPON_SET_MAX_SPEED 3 /* and multiplies the power by Value */
#endif
#ifndef WEAPON_SET_HOMING_DELAY
#define WEAPON_SET_HOMING_DELAY 4
#endif
#ifndef WEAPON_SET_FROM_SPLIT
#define WEAPON_SET_FROM_SPLIT 5 /* marks a missile that came out of a cluster missile */
#endif

/* what missiles answer to MSG_GET_TYPE */
#ifndef OBJECT_TYPE_MISSILE
#define OBJECT_TYPE_MISSILE 0x1002
#endif
#ifndef OBJECT_TYPE_TORPEDO
#define OBJECT_TYPE_TORPEDO 0x1003
#endif
#ifndef OBJECT_TYPE_CLUSTER_MISSILE
#define OBJECT_TYPE_CLUSTER_MISSILE 0x1004
#endif

/* indexes into group_ids */
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef GROUP_ATTACHED
#define GROUP_ATTACHED 31
#endif
#ifndef GROUP_LIST_END
#define GROUP_LIST_END 0xff /* ends a list of such indexes */
#endif

#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef WEAPON_CLUSTER_MISSILE
#define WEAPON_CLUSTER_MISSILE 14
#endif
#ifndef MAX_WEAPON_POWER
#define MAX_WEAPON_POWER 65535.0f
#endif

#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif

#ifndef DLIGHT_SET_POS
#define DLIGHT_SET_POS 0x1
#endif
#ifndef DLIGHT_SET_COLOR
#define DLIGHT_SET_COLOR 0x2
#endif
#ifndef DLIGHT_RAMP
#define DLIGHT_RAMP 0x100
#endif
#ifndef WPN_LIGHT_COLORS
#define WPN_LIGHT_COLORS 16 /* the colors of wpn_explo_colors one light runs through */
#endif
#ifndef MISSILE_LIGHT_RADIUS
#define MISSILE_LIGHT_RADIUS 1.3f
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

#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* the fly-by sounds */
#ifndef NUM_MISSILE_SNDS
#define NUM_MISSILE_SNDS 4
#endif
#ifndef MISSILE_NO_SND
#define MISSILE_NO_SND 0xff /* MISSILE_VARS.snd_slot */
#endif
#ifndef MISSILE_SND_DIST
#define MISSILE_SND_DIST 1.5f
#endif

#ifndef NUM_SPLIT_MISSILES
#define NUM_SPLIT_MISSILES 7
#endif

#ifndef MAX_PITCH_STEP
#define MAX_PITCH_STEP 15.0f /* degrees in 1/30 second */
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef FX_VEHICLE_EXPLOSION
#define FX_VEHICLE_EXPLOSION 0x21 /* of the walkers, the vehicles and the TIEs */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 0x22 /* of a craft, a shuttle, a building or the combat vehicle */
#endif

/* The handler of a missile's or a torpedo's object, whose data is a MISSILE_VARS; returns 1.
   MSG_NEW: data is a WEAPON_NEW_MSG. The missile starts ahead of the launch position, with a light and a trail.
   MSG_DELETE: gives back the light, the sounds and the model.
   MSG_UPDATE: data points to the seconds since the last one. The missile flies straight on, or homes on the
   target it was given once it is homing_delay old, until it is MaxActiveTime old. From then on it falls, but a
   cluster missile splits and is deleted. It explodes and is deleted on the ground, and when a message handler
   of what it hit has set ShotID to NODE_NIL.
   MSG_DRAW: data is a DRAW_MSG.
   MSG_DAMAGE: data is a DAMAGE_MSG. Only WEAPON_ENEMY_MISSILE can be shot down; the shot is deleted with it.
   MSG_WEAPON_SET: data is a MISSILE_MSG. A target of NODE_NIL changes nothing; a cluster missile takes any
   WEAPON_SET_TARGET as the word that its split missiles are to look for targets, and nothing else from it.
   MSG_GET_TYPE: data is an OBJECT_TYPE_MSG, whose Type is set. */
int __cdecl wpn_missile_Handler(message_obj *missile, ushort msg, void *data)
{
    MISSILE_VARS *mv;
    WEAPON_NEW_MSG *new_msg;
    obj_common *launch;
    float offset;
    hal_rgba *trail_colors;
    DLIGHT_MSG light;
    hal_vec3 trail_offset;
    float *step;
    float dt;
    ushort id;
    message_obj *obj;
    obj_common target_common;
    ray_hit hit;
    DAMAGE_MSG damage_msg;
    float ground_height;
    hal_vec3 snd_vel;
    float delta;
    float dist_sq;
    DRAW_MSG *draw_msg;
    DAMAGE_MSG *shot_msg;
    MISSILE_MSG *mc;
    float new_power;
    OBJECT_TYPE_MSG *type_msg;

    mv = missile->data;
    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        if ((missile->flags & OBJ_UMEM_SMALL) && !(sizeof(MISSILE_VARS) <= OBJ_UMEM_SMALL_SIZE)) {
            _assert("sizeof(MISSILE_VARS) <= OBJ_UMEM_SMALL_SIZE",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\wpn_missile.c", 469);
        }
        mv->inst = object_CreateInstance(wpn_model_names[new_msg->Type]);
        if (mv->inst == NULL) {
            _assert("mv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\wpn_missile.c", 472);
        }
        mv->inst->lod_dists = &wpn_missile_lod_dist;
        missile->common = &mv->common;
        missile->inst = mv->inst;

        launch = new_msg->Launch;
        mv->scale.x = new_msg->Scale[0];
        mv->scale.y = new_msg->Scale[1];
        mv->scale.z = new_msg->Scale[2];
        mv->common.dir = launch->dir;
        mv->common.down = launch->down;
        mv->common.vel.x = launch->dir.x * new_msg->Speed;
        mv->common.vel.y = launch->dir.y * new_msg->Speed;
        mv->common.vel.z = launch->dir.z * new_msg->Speed;
        offset = (float)(sqrt(mv->inst->obj->bound_radius2) * mv->scale.z);
        /* and a thirtieth of a second further */
        mv->common.pos.x = launch->dir.x * offset + launch->pos.x + mv->common.vel.x * 1.0f / 30.0f;
        mv->common.pos.y = launch->dir.y * offset + launch->pos.y + mv->common.vel.y * 1.0f / 30.0f;
        mv->common.pos.z = launch->dir.z * offset + launch->pos.z + mv->common.vel.z * 1.0f / 30.0f;
        mv->Speed = hal_vec_Length(&mv->common.vel);
        mv->extra_speed = 0.0f;
        mv->power = new_msg->Power;
        mv->owner = new_msg->Owner;
        mv->age = 0.0f;
        mv->homing_delay = 0.2f;
        mv->type = (short)new_msg->Type;
        mv->has_target = 0;
        mv->homing = 0;
        mv->target_node = NODE_NIL;
        mv->burnt_out = 0;
        mv->SteerTimer = 0.0f;
        mv->SteerInterval = 0.0f;
        mv->AvoidGround = 1;
        switch (mv->type) {
        case WEAPON_CLUSTER_MISSILE:
            mv->MaxActiveTime = 0.2f;
            mv->splits = 1;
            break;
        default:
            mv->MaxActiveTime = 3.0f;
            mv->splits = 0;
            break;
        }
        if (cutscene_playing) {
            mv->MaxActiveTime = 0.8f;
        }
        mv->from_split = 0;
        mv->split_homing = 0;
        mv->TurnRate = 5.0f;
        mv->MaxSpeed = 5.0f;
        mv->at_player = 0;
        mv->beep_timer = 0.0f;
        mv->snd_slot = MISSILE_NO_SND;
        mv->snd_on = 0;

        light.Pos[0] = mv->common.pos.x;
        light.Pos[1] = mv->common.pos.y;
        light.Pos[2] = mv->common.pos.z;
        light.Radius = MISSILE_LIGHT_RADIUS;
        light.Color.ramp = wpn_explo_colors;
        light.RampStart = wpn_light_first_colors[mv->type];
        light.RampEnd = (uchar)(wpn_light_first_colors[mv->type] + WPN_LIGHT_COLORS);
        light.RampRate = 60.0f;
        light.Flags = DLIGHT_RAMP;
        mv->light_id =
            message_CreateObject(tile_light_DLightHandler, &light, OBJ_UMEM_LARGE, (char)(missile->priority + 10));

        switch (mv->type) {
        case WEAPON_MISSILE:
        case WEAPON_CLUSTER_MISSILE:
            trail_colors = &particle_colors[80];
            message_JoinGroup(group_ids[3], missile);
            break;
        case WEAPON_TORPEDO:
            trail_colors = &particle_colors[96];
            message_JoinGroup(group_ids[3], missile);
            if (new_msg->Owner == add_craft_GetPlayerID(0) && add_craft_GetPlayerCraft(0) == CRAFT_NABOO) {
                trail_colors = &particle_colors[104];
                if (mv->light_id != NODE_NIL) {
                    light.Color.ramp = wpn_explo_colors;
                    light.RampStart = 48;
                    light.RampEnd = 48 + WPN_LIGHT_COLORS;
                    light.RampRate = 60.0f;
                    light.Flags = DLIGHT_RAMP | DLIGHT_SET_COLOR;
                    message_Send(mv->light_id, MSG_DLIGHT_SET, &light);
                }
            }
            break;
        default:
            trail_colors = &particle_colors[88];
            message_JoinGroup(group_ids[4], missile);
            break;
        }
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], missile);
        trail_offset.x = trail_offset.y = 0.0f;
        trail_offset.z = -0.1f;
        mv->trail_id = sfx_holger_CreateTrail(missile->id, 0.03f, 12, &trail_offset, trail_colors, 0, 1);
        break;

    case MSG_DELETE:
        if (mv->light_id != NODE_NIL) {
            message_DeleteObject(mv->light_id);
        }
        wpn_missile_StopWarningSound(mv);
        if (mv->snd_slot != MISSILE_NO_SND) {
            sndRemoveEmitter(&wpn_missile_snd_slots[mv->snd_slot]);
            wpn_missile_free_slots[wpn_missile_num_free_slots] = mv->snd_slot;
            wpn_missile_num_free_slots++;
        }
        /* note: a target set for a missile that is not homing yet stays in the list */
        if (mv->homing == 1 && mv->target_node != NODE_NIL &&
            message_GetFirstObject(mv->target_node, NULL) != NODE_NIL) {
            message_LeaveGroup(mv->target, message_GetObject(mv->target));
        }
        object_FreeInstance(mv->inst);
        break;

    case MSG_UPDATE:
        step = data;
        dt = *step;
        mv->age += dt;
        if (mv->age >= mv->homing_delay && mv->has_target == 1) {
            mv->homing = 1;
        }
        if (mv->burnt_out == 0) {
            if (mv->age >= mv->MaxActiveTime) {
                mv->burnt_out = 1;
                mv->extra_speed = 0.0f;
                wpn_missile_StopWarningSound(mv);
                if (mv->trail_id != NODE_NIL) {
                    sfx_holger_FadeOutTrail(mv->trail_id);
                }
                if (mv->splits != 0) {
                    wpn_missile_Split(mv, dt);
                    message_DeleteObject(missile->id);
                    return 1;
                }
            }

            id = NODE_NIL;
            if (mv->homing != 0 && mv->target_node != NODE_NIL) {
                id = message_GetFirstObject(mv->target_node, NULL);
                if (id == NODE_NIL) {
                    mv->homing = 0;
                }
            }
            if (id != NODE_NIL) {
                obj = message_GetObject(id);
                if (obj->inst != NULL) {
                    target_common = *obj->common;
                    bound_GetWorldCenter(obj->inst, &target_common.pos);
                    wpn_missile_UpdateHoming(mv, &target_common.pos, dt);
                } else {
                    if (obj->common == NULL) {
                        _assert("obj->common != NULL",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\wpn_missile.c", 686);
                    }
                    wpn_missile_UpdateHoming(mv, &obj->common->pos, dt);
                }
            } else {
                mv->common.pos.x += mv->common.vel.x * dt;
                mv->common.pos.y += mv->common.vel.y * dt;
                mv->common.pos.z += mv->common.vel.z * dt;
            }

            /* in its first second a missile does not hit who fired it */
            id = weapons_FindFirstHit(&mv->common, missile->id, dt, mv->age < 1.0f ? mv->owner : NODE_NIL,
                                      group_ids[GROUP_HIT_TARGETS], &hit);
            if (id != NODE_NIL) {
                if (mv->owner == add_craft_GetPlayerID(0)) {
                    current_level_stats.ShotsHit++;
                }
                damage_msg.ShotID = missile->id;
                damage_msg.ShooterID = mv->owner;
                damage_msg.Weapon = (ushort)mv->type;
                damage_msg.Damage = mv->power;
                damage_msg.Hit = &hit;
                message_Send(id, MSG_DAMAGE, &damage_msg);
                if (damage_msg.ShotID == NODE_NIL) {
                    goto explode;
                }
            }
        } else {
            wpn_missile_UpdateFall(mv, dt);
        }

        ground_height = hmap_GetHeight(mv->common.pos.x, mv->common.pos.z, &hmap_reserved, NULL);
        if (ground_height <= mv->common.pos.y) {
            mv->common.pos.y = ground_height;
        explode:
            snd_vel.x = 0.0f;
            snd_vel.y = 0.0f;
            snd_vel.z = 0.0f;
            explosions_CreateDefaultExplosion(&mv->common.pos);
            sndAddEmitter(NULL, &mv->common.pos.x, &snd_vel.x, 24.0f, 0.5f, 0, FX_VEHICLE_EXPLOSION, 125, 80);
            weapons_CreateExplosionLight(&mv->common.pos);
            message_DeleteObject(missile->id);
            return 1;
        }

        if (mv->light_id != NODE_NIL) {
            light.Pos[0] = mv->common.pos.x;
            light.Pos[1] = mv->common.pos.y;
            light.Pos[2] = mv->common.pos.z;
            light.Radius = MISSILE_LIGHT_RADIUS;
            light.Flags = DLIGHT_SET_POS;
            message_Send(mv->light_id, MSG_DLIGHT_SET, &light);
        }

        delta = mv->common.pos.x - listener_pos[0];
        dist_sq = delta * delta;
        delta = mv->common.pos.y - listener_pos[1];
        dist_sq += delta * delta;
        delta = mv->common.pos.z - listener_pos[2];
        dist_sq += delta * delta;
        if (mv->snd_slot != MISSILE_NO_SND) {
            if (dist_sq > MISSILE_SND_DIST * MISSILE_SND_DIST) {
                sndRemoveEmitter(&wpn_missile_snd_slots[mv->snd_slot]);
                wpn_missile_free_slots[wpn_missile_num_free_slots] = mv->snd_slot;
                wpn_missile_num_free_slots++;
                mv->snd_slot = MISSILE_NO_SND;
            } else {
                sndUpdateEmitter(&wpn_missile_snd_slots[mv->snd_slot], &mv->common.pos.x, &mv->common.vel.x, 80);
            }
        } else if (wpn_missile_num_free_slots > 0 && dist_sq < MISSILE_SND_DIST * MISSILE_SND_DIST) {
            wpn_missile_num_free_slots--;
            mv->snd_slot = wpn_missile_free_slots[wpn_missile_num_free_slots];
            sndAddEmitterEx(&wpn_missile_snd_slots[mv->snd_slot], &mv->common.pos.x, &mv->common.vel.x,
                            MISSILE_SND_DIST, 0.5f,
                            SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE |
                                SND_EMITTER_DOPPLERFX,
                            51, 10, 80, 20);
        }
        break;

    case MSG_DRAW:
        draw_msg = data;
        obj_common_MakeMatrixPerAxis(&mv->inst->parts[0].matrix, &mv->common, &mv->scale);
        object_DrawInstance(draw_msg->view, mv->inst, &mv->common.pos, 1.0f);
        if (mv->snd_on != 0) {
            sndUpdateEmitter(&mv->loop_snd, &mv->common.pos.x, &mv->common.vel.x, 40);
        }
        break;

    case MSG_WEAPON_SET:
        mc = data;
        switch (mc->Type) {
        case WEAPON_SET_TARGET:
            if (mv->type == WEAPON_CLUSTER_MISSILE) {
                mv->split_homing = 1;
                return 1;
            }
            if (mc->TargetID != NODE_NIL) {
                if (mv->target_node == NODE_NIL) {
                    mv->target_node = message_AllocNode(missile);
                }
                if (mv->target_node != NODE_NIL) {
                    /* note: a target set before stays in the list */
                    mv->target = message_JoinGroup(mv->target_node, message_GetObject(mc->TargetID));
                    if (mv->target != NODE_NIL) {
                        mv->has_target = 1;
                        mv->SteerInterval = mc->SteerInterval;
                        if (mc->MaxActiveTime < 0.0f) {
                            _assert("mc->MaxActiveTime >= 0.0f",
                                    "D:\\Scoundrel\\Code\\RoguePC\\src\\weapons\\wpn_missile.c", 831);
                        }
                        if (mc->MaxActiveTime != 0.0f) {
                            mv->MaxActiveTime = mc->MaxActiveTime;
                        } else {
                            mv->MaxActiveTime = 12.0f;
                        }
                        if (mc->AvoidGround == 0 || mc->AvoidGround == 1) {
                            mv->AvoidGround = (char)mc->AvoidGround;
                        } else {
                            mv->AvoidGround = 1;
                        }
                        if (mc->MaxSpeed > 0.0f) {
                            mv->MaxSpeed = mc->MaxSpeed;
                        }
                        if (mc->TurnRate >= 0.0f) {
                            mv->TurnRate = mc->TurnRate;
                        }
                        if (mc->TargetID == add_craft_GetPlayerID(0)) {
                            mv->at_player = 1;
                        }
                    }
                }
            }
            break;

        case WEAPON_SET_MAX_SPEED:
            mv->MaxSpeed = mc->Value;
            /* fall through */
            /* note: the new speed scales the power too, as if a break were missing */
        case WEAPON_SET_POWER:
            new_power = mv->power * mc->Value;
            if (new_power > MAX_WEAPON_POWER) {
                new_power = MAX_WEAPON_POWER;
            }
            mv->power = (ushort)(int)new_power;
            break;

        case WEAPON_SET_HOMING_DELAY:
            mv->homing_delay = mc->Value;
            break;

        case WEAPON_SET_FROM_SPLIT:
            mv->from_split = 1;
            break;
        }
        break;

    case MSG_DAMAGE:
        shot_msg = data;
        if (mv->type == WEAPON_ENEMY_MISSILE) {
            if (shot_msg->Hit != NULL) {
                explosions_CreateExplosion(&shot_msg->Hit->pos, 0.4f);
            }
            /* note: the position is passed for the direction too */
            sndAddEmitter(NULL, &mv->common.pos.x, &mv->common.pos.x, 20.0f, 0.4f, 0, FX_EXPLOSION, 120, 80);
            if (shot_msg->ShotID != NODE_NIL) {
                message_DeleteObject(shot_msg->ShotID);
            }
            message_DeleteObject(missile->id);
        }
        return 1;

    case MSG_GET_TYPE:
        type_msg = data;
        switch (mv->type) {
        case WEAPON_MISSILE:
        case WEAPON_ENEMY_MISSILE:
            type_msg->Type = OBJECT_TYPE_MISSILE;
            break;
        case WEAPON_TORPEDO:
            type_msg->Type = OBJECT_TYPE_TORPEDO;
            break;
        case WEAPON_CLUSTER_MISSILE:
            type_msg->Type = OBJECT_TYPE_CLUSTER_MISSILE;
            break;
        }
        return 1;
    }
    return 1;
}

/* Ends the warning loop of wpn_missile_StartWarningSound; nothing happens when it is not on. */
void __cdecl wpn_missile_StopWarningSound(MISSILE_VARS *mv)
{
    if (mv->snd_on == 1) {
        mv->snd_on = 0;
        sndRemoveEmitter(&mv->loop_snd);
    }
}

/* Moves a missile that homes on targetPos by dt seconds. Each time SteerInterval has run down it turns toward
   targetPos, by TurnRate degrees at most, which is the turn of 1/30 second however long the interval is; without
   an interval it does so all the time. It sounds the warning when it is after the player; and with AvoidGround it
   pulls its nose up when the ground is near. Closer than 4 to targetPos, AvoidGround is switched off, until a
   target is set again. The speed grows in each 1/30 second, by 0.4 more each time, up to MaxSpeed.
   The original takes dt for the time of a turn, also where frames are shorter than the interval, so that such a
   missile hardly turned at a high rate; and it raises the speed in each call, however short that is. */
void __cdecl wpn_missile_UpdateHoming(MISSILE_VARS *mv, hal_vec3 *targetPos, float dt)
{
    hal_vec3 to_target;
    hal_vec3 dir; /* to the target; then the result of each rotation */
    hal_vec3 axis;
    hal_quat rot;
    float max_turn;
    float angle;
    hal_vec3 ahead;
    float clearance;
    float pitch;
    hal_vec3 flat_dir;
    hal_vec3 down;
    hal_vec3 pitch_axis;
    hal_quat pitch_rot;
    float frames;       /* how many thirtieths of a second dt is */
    float steer_dt;     /* the time to steer for */
    float steer_frames; /* the same in thirtieths of a second */
    float look_frames;
    float max_pitch;

    frames = frame_time_Frames(dt);
    mv->SteerTimer -= dt;
    if (mv->SteerTimer <= 0.0f) {
        steer_dt = dt;
        steer_frames = frames;
        if (frames < 1.0f) {
            /* the time since it last steered, but no more than 1/30 second */
            steer_dt = mv->SteerInterval - mv->SteerTimer;
            if (steer_dt > 1.0f / 30.0f) {
                steer_dt = 1.0f / 30.0f;
            }
            steer_frames = frame_time_Frames(steer_dt);
            /* what the interval has run over counts for the next one */
            mv->SteerTimer += mv->SteerInterval;
            if (mv->SteerTimer < 0.0f) {
                mv->SteerTimer = 0.0f;
            }
        } else {
            mv->SteerTimer = mv->SteerInterval;
        }
        to_target.x = targetPos->x - mv->common.pos.x;
        to_target.y = targetPos->y - mv->common.pos.y;
        to_target.z = targetPos->z - mv->common.pos.z;
        if (mv->at_player != 0) {
            wpn_missile_UpdateWarningSound(mv, hal_vec_Length(&to_target), steer_dt);
        }
        if (hal_vec_Length(&to_target) < 4.0f) {
            mv->AvoidGround = 0;
        }

        hal_vec_NormalizeCopy(&dir, &to_target);
        hal_vec_Cross(&axis, &mv->common.dir, &dir);
        if (hal_vec_Length(&axis) > 0.00001f) {
            max_turn = mv->TurnRate * 30.0f * steer_dt;
            angle = hal_Acos(hal_vec_Dot(&dir, &mv->common.dir)) * DEG_PER_RAD;
            if (angle > max_turn) {
                angle = max_turn;
            } else if (angle < -max_turn) {
                angle = -max_turn;
            }
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &mv->common.dir, &dir);
            mv->common.dir = dir;
            hal_quat_RotateVector(&rot, &mv->common.down, &dir);
            mv->common.down = dir;
            obj_common_Orthonormalize(&mv->common);
        }

        if (mv->AvoidGround == 1) {
            /* the original looks less far ahead the shorter the frame is */
            look_frames = frames < 1.0f ? 1.0f : 30.0f * dt;
            /* note: the place to look at lies further ahead the slower the missile is: the velocity divides here */
            ahead.x = (mv->common.vel.x == 0.0f ? 0.0f : 1.0f / mv->common.vel.x) * 4.0f * look_frames +
                      mv->common.pos.x;
            ahead.y = (mv->common.vel.y == 0.0f ? 0.0f : 1.0f / mv->common.vel.y) * 4.0f * look_frames +
                      mv->common.pos.y;
            ahead.z = (mv->common.vel.z == 0.0f ? 0.0f : 1.0f / mv->common.vel.z) * 4.0f * look_frames +
                      mv->common.pos.z;
            clearance = hmap_GetHeight(ahead.x, ahead.z, &hmap_reserved, NULL) - mv->common.pos.y;
            if (clearance < 0.1f) {
                pitch = (mv->TurnRate + 2.0f) * mv->Speed * (30.0f * steer_dt);
                max_pitch = MAX_PITCH_STEP * steer_frames;
                flat_dir.x = mv->common.dir.x;
                flat_dir.y = 0.0f;
                flat_dir.z = mv->common.dir.z;
                down.x = 0.0f;
                down.y = 1.0f;
                down.z = 0.0f;
                hal_vec_Normalize(&flat_dir);
                hal_vec_Cross(&pitch_axis, &down, &flat_dir);
                if (hal_vec_Length(&pitch_axis) > 0.000001f) {
                    if (pitch < 0.0f) {
                        hal_quat_SetAxisAngleNormalized(&pitch_rot, &pitch_axis,
                                                        pitch < -max_pitch ? -max_pitch : pitch);
                        hal_quat_RotateVector(&pitch_rot, &mv->common.dir, &dir);
                        mv->common.dir = dir;
                        hal_quat_RotateVector(&pitch_rot, &mv->common.down, &dir);
                        mv->common.down = dir;
                        obj_common_Orthonormalize(&mv->common);
                    } else if (pitch > 0.0f) {
                        hal_quat_SetAxisAngleNormalized(&pitch_rot, &pitch_axis,
                                                        pitch > max_pitch ? max_pitch : pitch);
                        hal_quat_RotateVector(&pitch_rot, &mv->common.dir, &dir);
                        mv->common.dir = dir;
                        hal_quat_RotateVector(&pitch_rot, &mv->common.down, &dir);
                        mv->common.down = dir;
                        obj_common_Orthonormalize(&mv->common);
                    }
                }
            }
        }
    }

    /* in a whole frame, as in the original: extra_speed grows by 0.4, and Speed by the new extra_speed */
    mv->Speed += (mv->extra_speed + 0.2f * (frames + 1.0f)) * frames;
    mv->extra_speed += 0.4f * frames;
    if (mv->Speed > mv->MaxSpeed) {
        mv->Speed = mv->MaxSpeed;
    }
    mv->common.vel.x = mv->common.dir.x * mv->Speed;
    mv->common.vel.y = mv->common.dir.y * mv->Speed;
    mv->common.vel.z = mv->common.dir.z * mv->Speed;
    mv->common.pos.x += mv->common.vel.x * dt;
    mv->common.pos.y += mv->common.vel.y * dt;
    mv->common.pos.z += mv->common.vel.z * dt;
}

/* Warns of a missile that is dist away from the player: a beep each time beep_timer has run down, which is set
   to dist / 25 seconds then; at 6 or closer the continuous loop instead. dt is what the timer loses in this
   call. */
void __cdecl wpn_missile_UpdateWarningSound(MISSILE_VARS *mv, float dist, float dt)
{
    mv->beep_timer -= dt;
    if (dist > 6.0f) {
        if (mv->beep_timer <= 0.0f) {
            wpn_missile_StopWarningSound(mv);
            mv->beep_timer = dist / 25.0f;
            sndAddEmitter(NULL, &mv->common.pos.x, &mv->common.vel.x, 24.0f, 0.1f, 0, 64, MAX_VOLUME, 40);
        }
    } else {
        mv->beep_timer = 0.0f;
        wpn_missile_StartWarningSound(mv);
    }
}

/* Starts the continuous warning loop at the missile, unless it is on already. */
void __cdecl wpn_missile_StartWarningSound(MISSILE_VARS *mv)
{
    if (mv->snd_on == 0) {
        mv->snd_on = 1;
        sndAddEmitterEx(&mv->loop_snd, &mv->common.pos.x, &mv->common.vel.x, 24.0f, 0.1f,
                        SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE, 65, 1,
                        MAX_VOLUME, 40);
    }
}

/* Moves a burnt-out missile by dt seconds: turns its nose down, by MAX_PITCH_STEP degrees at most in 1/30 second,
   and adds a fall speed to its velocity that grows by 0.4 in that time. The original does both in every call,
   however short dt is. */
void __cdecl wpn_missile_UpdateFall(MISSILE_VARS *mv, float dt)
{
    float angle;
    hal_quat rot;
    hal_vec3 down;
    hal_vec3 vec; /* the axis; then the result of each rotation */
    float frames; /* how many thirtieths of a second dt is */

    frames = frame_time_Frames(dt);
    down.x = 0.0f;
    down.y = 1.0f;
    down.z = 0.0f;
    angle = hal_Acos(hal_vec_Dot(&down, &mv->common.dir)) * DEG_PER_RAD;
    if (fabs(angle) > 1.0) {
        hal_vec_Cross(&vec, &mv->common.dir, &down);
        if (hal_vec_Length(&vec) > 0.00001f) {
            /* note: the axis is as long as the sine of the angle to down, where hal_quat_SetAxisAngle wants a
               unit vector, so the turn is smaller than the angle says, except from level flight */
            if (angle < 0.0f) {
                hal_quat_SetAxisAngle(&rot, &vec, (angle < -MAX_PITCH_STEP ? -MAX_PITCH_STEP : angle) * frames);
            } else if (angle > 0.0f) {
                hal_quat_SetAxisAngle(&rot, &vec, (angle > MAX_PITCH_STEP ? MAX_PITCH_STEP : angle) * frames);
            }
            hal_quat_RotateVector(&rot, &mv->common.dir, &vec);
            mv->common.dir = vec;
            hal_quat_RotateVector(&rot, &mv->common.down, &vec);
            mv->common.down = vec;
            obj_common_Orthonormalize(&mv->common);
        }
    }
    mv->extra_speed += 0.4f * frames;
    mv->common.vel.x = mv->common.dir.x * mv->Speed;
    mv->common.vel.y = mv->common.dir.y * mv->Speed + mv->extra_speed;
    mv->common.vel.z = mv->common.dir.z * mv->Speed;
    mv->common.pos.x += mv->common.vel.x * dt;
    mv->common.pos.y += mv->common.vel.y * dt;
    mv->common.pos.z += mv->common.vel.z * dt;
}

/* Fires the NUM_SPLIT_MISSILES missiles a cluster missile splits into, one straight on and six in a cone of
   6.25 degrees around it, at the missile's speed and for its owner. With split_homing each gets a target of
   those in front, or none does when there are none, and split_homing is cleared. Returns true. The caller
   deletes the missile; dt is not used. */
bool __cdecl wpn_missile_Split(MISSILE_VARS *mv, float dt)
{
    ushort targets[8];
    int count;
    int i;
    hal_quat tilt;
    MISSILE_MSG msg;
    hal_vec3 axis;
    hal_quat spin;
    obj_common launch;
    hal_quat rot;
    ushort id;

    (void)dt;
    if (mv->split_homing == 0 ||
        (count = wpn_missile_FindTargets(&mv->common, NUM_SPLIT_MISSILES, 35.0f, 35.0f, targets)) == 0) {
        mv->split_homing = 0;
        count = NUM_SPLIT_MISSILES;
    }
    if (count != 0) {
        msg.SteerInterval = 0.0f;
        msg.MaxActiveTime = 15.0f;
        msg.MaxSpeed = 10.0f;
        msg.TurnRate = 7.5f;
        msg.AvoidGround = 1;
        launch.pos = mv->common.pos;
        for (i = 0; i < NUM_SPLIT_MISSILES; i++) {
            if (i == 0) {
                launch.dir = mv->common.dir;
                launch.down = mv->common.down;
                launch.vel = launch.dir;
                hal_vec_Cross(&axis, &mv->common.down, &mv->common.dir);
                hal_quat_SetAxisAngle(&tilt, &axis, 6.25f);
            } else {
                hal_quat_SetAxisAngle(&spin, &mv->common.dir, i * 60.0f);
                hal_quat_Multiply(&spin, &tilt, &rot);
                hal_quat_RotateVector(&rot, &mv->common.dir, &launch.dir);
                hal_quat_RotateVector(&rot, &mv->common.down, &launch.down);
                launch.vel = launch.dir;
            }
            id = weapons_Fire(WEAPON_MISSILE, mv->owner, &launch, &wpn_missile_split_scale, 0, mv->Speed, 1.0f);
            if (mv->split_homing != 0) {
                msg.Type = WEAPON_SET_TARGET;
                msg.TargetID = targets[i];
                message_Send(id, MSG_WEAPON_SET, &msg);
            }
            msg.Type = WEAPON_SET_FROM_SPLIT;
            message_Send(id, MSG_WEAPON_SET, &msg);
        }
        return true;
    }
    return false;
}

/* Fills ids with count targets for missiles that start at common: enemies and attached objects within maxRange
   and angle degrees of its direction, the best first, but for those with OBJ_NO_AUTO_AIM. When there are
   some, but fewer than count, they are repeated in turn and count is returned; else the number found is, which
   can be more than count. With 0 the ids mean nothing. count is 32 at most. */
int __cdecl wpn_missile_FindTargets(obj_common *common, int count, float maxRange, float angle, ushort *ids)
{
    uchar groups[8];
    AI_CONE_QUERY query;
    int i;
    int found;

    groups[0] = GROUP_ATTACHED;
    groups[1] = GROUP_ENEMY_FLYERS;
    groups[2] = GROUP_ENEMY_BUILDINGS;
    groups[3] = GROUP_ENEMY_VEHICLES;
    groups[4] = GROUP_LIST_END;
    query.Pos = common->pos;
    query.Dir = common->dir;
    query.Angle = angle;
    query.MaxRange = maxRange;
    query.MinRange = 0.0f;
    query.IgnoreID = NODE_NIL;
    query.Groups = groups;
    query.SkipFlagged = 1;
    found = ai_FindTargetsInCone(&query);
    if (found > 0 && found < count) {
        for (i = 0; found < count; found++, i++) {
            query.IDs[found] = query.IDs[i];
        }
    }
    gsys_memcpy(ids, query.IDs, count * sizeof(ushort));
    return found;
}

/* Makes all the slots of the missiles' fly-by sounds free. It does not remove sounds that play in them. */
void __cdecl wpn_missile_InitSndSlots(void)
{
    int i;

    for (i = 0; i < NUM_MISSILE_SNDS; i++) {
        wpn_missile_free_slots[i] = (byte)i;
    }
    wpn_missile_num_free_slots = NUM_MISSILE_SNDS;
}
