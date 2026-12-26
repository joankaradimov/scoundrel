#include "rs3d_decls.h"

/* awing.c: the player's A-wing: its flight, its weapons, its moving parts and its object handler. Its two
   guns pitch toward the target ahead, and its flaps and engines turn with the steering. The search for that
   target, awing_FindTarget, also serves every other player craft but the T-16; it prefers the target it is
   given, so that a gun stays on the one it has. */

/* message_Send: the messages the handler takes */
#ifndef MSG_NEW
#define MSG_NEW 1 /* data: the player's number, a float */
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
#ifndef MSG_RESTART
#define MSG_RESTART 12 /* here: put the craft back at a start */
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* the searches for a target of auto-aiming guns and missiles pass the object over */
#endif

#ifndef PLAYER_PRIORITY
#define PLAYER_PRIORITY 100 /* of the objects that belong to the player's craft */
#endif

/* indexes into group_ids */
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

/* ends awing_target_groups */
#ifndef TARGET_GROUPS_END
#define TARGET_GROUPS_END 0xffff
#endif

#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef SHADOW_TYPE_AWING
#define SHADOW_TYPE_AWING 0
#endif

/* player_craft.flags */
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1
#endif
#ifndef PLAYER_CRAFT_DEAD
#define PLAYER_CRAFT_DEAD 0x20
#endif
#ifndef PLAYER_CRAFT_RESPAWNING
#define PLAYER_CRAFT_RESPAWNING 0x40
#endif
#ifndef PLAYER_CRAFT_NO_SHADOW
#define PLAYER_CRAFT_NO_SHADOW 0x80
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif

/* player_craft.fire_mode */
#ifndef FIRE_MODE_LINKED
#define FIRE_MODE_LINKED 1 /* both guns at once; with 0 they take turns */
#endif

#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4 /* game_loop_flags: the craft's handler takes MSG_DELETE only */
#endif
#ifndef CHEAT_LOW_HEALTH
#define CHEAT_LOW_HEALTH 0x40 /* current_game.Cheats[0]: the player's craft has a health of 40 */
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

/* hob_tnode.flags: the parts of the transform that the template has */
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

#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 2
#endif

/* force-feedback effects */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9
#endif

#ifndef AWING_MIN_SPEED
#define AWING_MIN_SPEED 2.25f
#endif
#ifndef AWING_MID_SPEED
#define AWING_MID_SPEED 3.0f /* the speed it starts with, and the throttle's in the dead zone */
#endif
#ifndef AWING_MAX_SPEED
#define AWING_MAX_SPEED 5.625f
#endif
#ifndef AWING_SPEED_STEP
#define AWING_SPEED_STEP 0.09375f /* what thrust and brakes change the target speed by in 1/30 second */
#endif
#ifndef AWING_DIST_STEP
#define AWING_DIST_STEP 0.375f
#endif
#ifndef AWING_CAMERA_DIST
#define AWING_CAMERA_DIST 0.28125f
#endif

#ifndef MAX_SHOT_YAW
#define MAX_SHOT_YAW 18.0f /* degrees: a gun's yaw from here on does not turn its shots */
#endif
#ifndef GUN_PITCH_RATE
#define GUN_PITCH_RATE 21.0f /* degrees a second */
#endif
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below the one nearest to 180 / pi */
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as an A-wing, and
   finds the model's flaps, engines and guns; the craft's inst and player have to be set. flags become the craft's:
   PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for one that is put back. */
void __cdecl awing_InitVars(AWING_VARS *av, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    av->player = player;
    cv->type = CRAFT_AWING;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 75);
    cv->max_health = cv->health;
    cv->speed = AWING_MID_SPEED;
    cv->target_speed = AWING_MID_SPEED;
    cv->accel = 0.046875f;
    cv->decel = 0.03125f;
    cv->stick_gain = 1.6f;
    cv->bank_gain = 1.8f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
    cv->pitch_rate = -38.23f;
    cv->heading_rate = 40.0f;
    cv->max_bank = 65.0f;
    cv->max_pitch = 180.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 2.0f;
    cv->hit_roll_kick = 20.0f;
    cv->hit_roll_decay = 10.0f;
    cv->field_0x144 = 60.0f;
    cv->hit_pitch_kick = 10.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 50.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.1f;
    cv->pitch_dead_zone = 0.1f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    av->fire_side = 0;
    cv->fire_timer = 0.0f;
    cv->fire_delay = 0.1f;
    cv->linked_fire_delay = 0.4f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.1f;

    av->flap_l_tn = object_FindTNode(cv->inst, "f_trns_l", &av->flap_l_node);
    if (av->flap_l_tn == NULL) {
        _assert("av->flap_l_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 141);
    }
    av->flap_r_tn = object_FindTNode(cv->inst, "f_trns_r", &av->flap_r_node);
    if (av->flap_r_tn == NULL) {
        _assert("av->flap_r_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 143);
    }
    av->eng_l_tn = object_FindTNode(cv->inst, "rot_b", &av->eng_l_node);
    if (av->eng_l_tn == NULL) {
        _assert("av->eng_l_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 146);
    }
    av->eng_r_tn = object_FindTNode(cv->inst, "rot_a", &av->eng_r_node);
    if (av->eng_r_tn == NULL) {
        _assert("av->eng_r_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 148);
    }
    av->gun_l_tn = object_FindTNode(cv->inst, "l_gn_trn", &av->gun_l_node);
    if (av->gun_l_tn == NULL) {
        _assert("av->gun_l_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 151);
    }
    av->gun_r_tn = object_FindTNode(cv->inst, "r_gn_trn", &av->gun_r_node);
    if (av->gun_r_tn == NULL) {
        _assert("av->gun_r_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 153);
    }

    av->target = NODE_NIL;
    av->gun_angle = 0.0f;
    av->gun_angle_target = 0.0f;
    throttle_SetConstants(AWING_MIN_SPEED, AWING_MID_SPEED, AWING_MAX_SPEED, AWING_DIST_STEP, AWING_SPEED_STEP,
                          AWING_SPEED_STEP, cv);
}

/* Flies the A-wing on by dt seconds. While it is alive the throttle, the brakes and the thrust key set its
   target speed and speed, and the thrust key, or the throttle above its mid speed without the brakes,
   switches the mode trails on. In any case craft_Update then moves the craft, the chase cameras are set up, and the flaps and the engines turn with the steering. The parts keep their
   angle while the camera is rotated and while the roll key makes the steering roll the craft. */
void __cdecl awing_Update(AWING_VARS *av, float dt)
{
    player_craft *cv = &players[av->player].craft;
    float cam_dist = AWING_CAMERA_DIST;
    float target_speed;
    float speed_scale;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        if (!controller_IsPressed(av->player, KEYFN_BRAKES) && !controller_IsPressed(av->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(av->player, KEYFN_BRAKES)) {
            target_speed -= AWING_SPEED_STEP * frames;
            cam_dist -= AWING_DIST_STEP;
        }
        if (target_speed < AWING_MIN_SPEED) {
            target_speed = AWING_MIN_SPEED;
        }
        if (controller_IsPressed(av->player, KEYFN_THRUST)) {
            target_speed += AWING_SPEED_STEP * frames;
            cam_dist += AWING_DIST_STEP;
        }

        if ((throttle_GetDirection() > 0 && !controller_IsPressed(av->player, KEYFN_BRAKES)) ||
            controller_IsPressed(av->player, KEYFN_THRUST)) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* the trails without a limit get half a second more */
            trails_SetMode(0, 1, 0.5f);
        }

        /* with the throttle centered and neither key down, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(av->player, KEYFN_BRAKES) && !controller_IsPressed(av->player, KEYFN_THRUST) &&
            cv->speed < AWING_MID_SPEED) {
            target_speed += AWING_SPEED_STEP * frames;
            if (target_speed > AWING_MID_SPEED) {
                target_speed = AWING_MID_SPEED;
            }
        }
        if (target_speed > AWING_MAX_SPEED) {
            target_speed = AWING_MAX_SPEED;
        }
        throttle_UpdateFeedback(target_speed, cv->speed, 1.0f, true, false);
        cv->target_speed = target_speed;

        /* note: neither step limits anything: a speed the first one leaves short of target_speed is set to it
           by the second, and one above target_speed is set to it by the first */
        accel = cv->accel;
        if (target_speed - cv->speed > accel) {
            cv->speed += accel;
        } else {
            cv->speed = target_speed;
        }
        decel = cv->decel;
        if (target_speed - cv->speed < -decel) {
            cv->speed -= decel;
        } else {
            cv->speed = target_speed;
        }
    }

    craft_Update(cv, dt);
    speed_scale = (cv->speed - AWING_MIN_SPEED) / (AWING_MAX_SPEED - AWING_MIN_SPEED) + 1.5f;
    /* note: this drops the distance that the throttle, the brakes and the thrust have set above */
    cam_dist = AWING_CAMERA_DIST;
    camera_UpdateChase(av->player, cam_dist, AWING_CAMERA_DIST, &players[av->player].craft.matrix, speed_scale, dt);

    if (!controller_IsPressed(av->player, KEYFN_CAMERA_ROTATE) &&
        (!controller_IsPressed(av->player, KEYFN_ROLL) ||
         (!(current_game.Options[av->player] & OPTION_CTRL_REL) && !game_loop_free_camera))) {
        awing_RotateTNodeY(av->flap_l_tn, av->flap_l_node, axis_values[cv->player][AXISFN_TURN] * -20.25f * 0.5f);
        awing_RotateTNodeY(av->eng_l_tn, av->eng_l_node, axis_values[cv->player][AXISFN_TURN] * -31.5f * 0.5f);
        awing_RotateTNodeY(av->flap_r_tn, av->flap_r_node, axis_values[cv->player][AXISFN_TURN] * -20.25f * 0.5f);
        awing_RotateTNodeY(av->eng_r_tn, av->eng_r_node, axis_values[cv->player][AXISFN_TURN] * -31.5f * 0.5f);
    }
}

/* Sets the matrix of tn, an instance's part, to the transform of its template node with a rotation of angle
   degrees about Y added after the template's own scale and rotation, about the template's pivot where it
   has one. */
void __cdecl awing_RotateTNodeY(hal_node *tn, hob_tnode *node, float angle)
{
    hal_matrix *m = &tn->matrix;

    hal_mtx_SetIdentity(m);
    if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, -node->pivot.x, -node->pivot.y, -node->pivot.z);
    }
    if (node->flags & HOB_TNODE_SCALE) {
        hal_mtx_Scale(m, node->scale.x, node->scale.y, node->scale.z);
    }
    if (node->flags & HOB_TNODE_ROTATION) {
        hal_mtx_RotateQuat(m, &node->rot);
    }
    hal_mtx_RotateY(m, angle);
    if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                          node->offset.z + node->pivot.z);
    } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x, node->offset.y, node->offset.z);
    } else if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, node->pivot.x, node->pivot.y, node->pivot.z);
    }
}

/* Picks a target for a gun at from that shoots along from->dir, and stores where to aim in aim_point. The
   objects of the groups in awing_target_groups count, but for those with OBJ_NO_AUTO_AIM, when they are
   - between 0.1 and 1.1 times range away from the point that lies 0.1 times range behind from;
   - within the cone about from->dir whose half angle has the cosine minCos, seen from the same point. With a
     speed that is not 0, the shot's, this and what follows are for the place where the object's velocity
     takes it in the time the shot needs for that distance;
   - with side 1 not on the side from->down points to, with side 2 not on the other one; any other side
     takes both.
   current is taken as soon as it is met among these, else the one with the smallest distance, which counts
   the more the farther the object is off the axis. Returns the target's id, or NODE_NIL,
   with aim_point left alone, when there is none. */
ushort __cdecl awing_FindTarget(obj_common *from, hal_vec3 *aim_point, ushort current, float range, float minCos,
                                float speed, byte side)
{
    float min_dist = range * 0.1f;
    hal_vec3 origin;
    ushort best;
    float best_score; /* set together with best, and read only once best is not NODE_NIL */
    int i;
    ushort id;
    message_iter iter;
    message_obj *obj;
    hal_vec3 pos;
    hal_vec3 lead;
    hal_vec3 dir;
    float dist;
    float time;
    float cosine;

    origin.x = from->pos.x - from->dir.x * min_dist;
    origin.y = from->pos.y - from->dir.y * min_dist;
    origin.z = from->pos.z - from->dir.z * min_dist;
    range *= 1.1f;
    best = NODE_NIL;
    for (i = 0; awing_target_groups[i] != TARGET_GROUPS_END; i++) {
        for (id = message_GetFirstObject(group_ids[awing_target_groups[i]], &iter); id != NODE_NIL;
             id = message_GetNextObject(&iter)) {
            obj = message_GetObject(id);
            if (obj->flags & OBJ_NO_AUTO_AIM) {
                continue;
            }
            if (obj->inst != NULL) {
                bound_GetWorldCenter(obj->inst, &pos);
            } else {
                pos = obj->common->pos;
            }
            dir.x = pos.x - origin.x;
            dir.y = pos.y - origin.y;
            dir.z = pos.z - origin.z;
            dist = hal_vec_Length(&dir);
            if (!(dist < range && dist > min_dist)) {
                continue;
            }
            dir.x /= dist;
            dir.y /= dist;
            dir.z /= dist;
            if (speed != 0.0f) {
                time = dist / speed;
                lead.x = obj->common->vel.x * time + pos.x;
                lead.y = obj->common->vel.y * time + pos.y;
                lead.z = obj->common->vel.z * time + pos.z;
                dir.x = lead.x - origin.x;
                dir.y = lead.y - origin.y;
                dir.z = lead.z - origin.z;
                hal_vec_Normalize(&dir);
            } else {
                lead = pos;
            }
            cosine = hal_vec_Dot(&dir, &from->dir);
            if (!(cosine > minCos)) {
                continue;
            }
            switch (side) {
            case 1:
                if (hal_vec_Dot(&from->down, &dir) > 0.0f) {
                    continue;
                }
                break;
            case 2:
                if (hal_vec_Dot(&from->down, &dir) < 0.0f) {
                    continue;
                }
                break;
            }
            if (id == current) {
                *aim_point = lead;
                return current;
            }
            /* the distance, times 1 on the axis and 181 at a right angle to it */
            dist *= (1.0f - cosine) * 180.0f + 1.0f;
            if (best != NODE_NIL && best_score < dist) {
                continue;
            }
            best = id;
            best_score = dist;
            *aim_point = lead;
        }
    }
    return best;
}

/* awing_FindTarget for a gun that can aim to both sides of from->down. */
ushort __cdecl awing_FindTargetAnySide(obj_common *from, hal_vec3 *aim_point, ushort current, float range,
                                       float minCos, float speed)
{
    return awing_FindTarget(from, aim_point, current, range, minCos, speed, 0);
}

/* Fires one laser shot, from the model's point "a" for an even gun and "b" for an odd one, with its force
   feedback but without its sound, and stores where it starts in pos. In the cockpit view the start is moved
   by awing_cockpit_gun_offsets, and the shot is turned inwards, to the other gun's side, by 0.8 times the
   gun's yaw, where that is negative for the even gun or positive for the odd one, and below MAX_SHOT_YAW. */
void __cdecl awing_FireLaser(AWING_VARS *av, int gun, hal_vec3 *pos)
{
    player_craft *cv = &players[av->player].craft;
    obj_common point;
    hal_vec3 dir;
    hal_quat rot;

    if (gun & 1) {
        object_GetPoint(cv->inst, "b", 0, &point, NULL, 0);
    } else {
        object_GetPoint(cv->inst, "a", 0, &point, NULL, 0);
    }
    if (viewports[av->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &awing_cockpit_gun_offsets[gun & 1], cv);
        if (gun & 1) {
            if (av->gun_r_yaw > 0.0f && av->gun_r_yaw < MAX_SHOT_YAW) {
                hal_quat_SetAxisAngle(&rot, &point.down, -av->gun_r_yaw * 0.8f);
                dir = point.dir;
                hal_quat_RotateVector(&rot, &dir, &point.dir);
            }
        } else {
            if (av->gun_l_yaw < 0.0f && av->gun_l_yaw > -MAX_SHOT_YAW) {
                hal_quat_SetAxisAngle(&rot, &point.down, -av->gun_l_yaw * 0.8f);
                dir = point.dir;
                hal_quat_RotateVector(&rot, &dir, &point.dir);
            }
        }
    }
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &awing_shot_scale, 1, 15.0f, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    *pos = point.pos;
}

/* Runs the A-wing's weapons and trails for dt seconds. While it is alive it fires the lasers, one after the
   other or both at once by the fire mode, and the secondary weapon, and the fire mode key changes the mode.
   In any case it looks for a target ahead, keeps its id in av->target and the angles to it in av, and turns
   the gun parts up or down towards it, at GUN_PITCH_RATE at most; without a target they go back to 0. */
void __cdecl awing_UpdateWeapons(AWING_VARS *av, float dt)
{
    player_craft *cv = &players[av->player].craft;
    ushort target;
    hal_vec3 muzzle;
    hal_vec3 target_pos;
    hal_vec3 aim_rel;
    hal_vec3 dir_l;
    hal_vec3 dir_r;
    hal_matrix mtx;
    hal_matrix inv_mtx;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(av->player, KEYFN_FIRE_MAIN)) {
            if (players[av->player].craft.fire_mode == FIRE_MODE_LINKED) {
                cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                awing_FireLaser(av, cv->gun, &muzzle);
                sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
                awing_FireLaser(av, cv->gun + 1, &muzzle);
                sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
                /* note: only the lowest bit of gun counts for the A-wing's two guns, so this changes nothing */
                cv->gun ^= 2;
            } else {
                cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                awing_FireLaser(av, cv->gun, &muzzle);
                cv->gun = (cv->gun + 1) & 1;
                sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
            }
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(av->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, av->fire_side, target);
            av->fire_side ^= 1;
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (controller_IsPressed(av->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode ^= 1;
            cv->gun = 0;
        }
    }

    /* within 15 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &target_pos, av->target, 10.0f, 0.9659258f, 15.0f);
    if (target != NODE_NIL) {
        av->target = target;
        obj_common_MakeMatrix(&mtx, &cv->common, 1.0f);
        if (viewports[av->player].cam->mode == CAMERA_MODE_COCKPIT) {
            mtx.pos[0] += cv->common.dir.x * awing_cockpit_gun_offsets[0].z;
            mtx.pos[1] += cv->common.dir.y * awing_cockpit_gun_offsets[0].z;
            mtx.pos[2] += cv->common.dir.z * awing_cockpit_gun_offsets[0].z;
        }
        hal_mtx_Invert(&inv_mtx, &mtx);
        hal_mtx_TransformPoint(&inv_mtx, &target_pos, &aim_rel);
        if (hal_vec_Length(&aim_rel) > 0.0f) {
            /* note: the angles are those seen from 0.4 to each side, but each gun gets the one from the side
               that awing_cockpit_gun_offsets does not have it on. For a target straight ahead
               awing_FireLaser, which turns by the negative angle, still turns the shots inwards. */
            dir_l.x = aim_rel.x + -0.4f;
            dir_l.y = 0.0f;
            dir_l.z = aim_rel.z;
            hal_vec_Normalize(&dir_l);
            av->gun_l_yaw = hal_Asin(hal_vec_Dot(&dir_l, &awing_x_axis)) * RAD_TO_DEG;
            dir_r.x = aim_rel.x + 0.4f;
            dir_r.y = 0.0f;
            dir_r.z = aim_rel.z;
            hal_vec_Normalize(&dir_r);
            av->gun_r_yaw = hal_Asin(hal_vec_Dot(&dir_r, &awing_x_axis)) * RAD_TO_DEG;
            aim_rel.x = 0.0f;
            hal_vec_Normalize(&aim_rel);
            av->gun_angle_target = hal_Asin(hal_vec_Dot(&aim_rel, &awing_neg_y_axis)) * RAD_TO_DEG;
            goto turn_guns;
        }
    }
    av->gun_r_yaw = 0.0f;
    av->gun_l_yaw = 0.0f;
    av->gun_angle_target = 0.0f;

turn_guns:
    if (av->gun_angle < av->gun_angle_target) {
        av->gun_angle += GUN_PITCH_RATE * dt;
        if (av->gun_angle > av->gun_angle_target) {
            av->gun_angle = av->gun_angle_target;
        }
    } else {
        av->gun_angle -= GUN_PITCH_RATE * dt;
        if (av->gun_angle < av->gun_angle_target) {
            av->gun_angle = av->gun_angle_target;
        }
    }
    awing_RotateTNodeX(av->gun_l_tn, av->gun_l_node, av->gun_angle);
    awing_RotateTNodeX(av->gun_r_tn, av->gun_r_node, av->gun_angle);
    trails_Update(0, dt);
}

/* awing_RotateTNodeY with the rotation about X. */
void __cdecl awing_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle)
{
    hal_matrix *m = &tn->matrix;

    hal_mtx_SetIdentity(m);
    if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, -node->pivot.x, -node->pivot.y, -node->pivot.z);
    }
    if (node->flags & HOB_TNODE_SCALE) {
        hal_mtx_Scale(m, node->scale.x, node->scale.y, node->scale.z);
    }
    if (node->flags & HOB_TNODE_ROTATION) {
        hal_mtx_RotateQuat(m, &node->rot);
    }
    hal_mtx_RotateX(m, angle);
    if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                          node->offset.z + node->pivot.z);
    } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x, node->offset.y, node->offset.z);
    } else if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, node->pivot.x, node->pivot.y, node->pivot.z);
    }
}

/* Object handler of the player's A-wing; it returns 1 for every message. With GAME_LOOP_FREEZE_PLAYER set it
   takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, trails and shadow, and creates the objects of its engine sound and
   its effects.
   MSG_RESTART: puts the craft back at a start, respawning.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows;
   nothing while the craft is hidden. */
int __cdecl awing_Handler(message_obj *obj, ushort msg, void *data)
{
    AWING_VARS *av = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        av = gsys_malloc(sizeof(AWING_VARS), 0);
        obj->data = av;
        if (av == NULL) {
            _assert("av != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 740);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("awing");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\awing.c", 749);
        }
        cv->obj_id = obj->id;
        obj->inst = cv->inst;
        obj->common = &cv->common;
        /* note: the test for a negative number comes after cv was taken from players with it */
        if (*player >= 0.0f) {
            players[(int)*player].craft_id = obj->id;
            cv->player = (int)*player;
            flags = PLAYER_CRAFT_ALIVE;
        } else {
            flags = 0;
        }
        craft_PlaceAtStart(cv, NULL);
        awing_InitVars(av, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &awing_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.125f, 0.125f, SHADOW_TYPE_AWING);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[av->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        awing_InitVars(av, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[av->player].craft;
        craft_StopEffects(cv);
        pc_cifr_LoadCraftEffects(-1);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        awing_Update(av, *dt);
        awing_UpdateWeapons(av, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[av->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[av->player].craft;
        object_FreeBoundSphereSlot(cv->inst);
        if (!(cv->flags & PLAYER_CRAFT_HIDDEN)) {
            if (viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT) {
                object_DrawInstance(draw->view, cv->inst, &cv->common.pos, 1.0f);
                if (!(cv->flags & PLAYER_CRAFT_NO_SHADOW)) {
                    shadows_Draw(draw->lists[1], draw->view, &cv->common, cv->shadow);
                }
            }
            weapons2_Draw(0, draw, &cv->common);
        }
        break;
    }
    }
    return 1;
}
