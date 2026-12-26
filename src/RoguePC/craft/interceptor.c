#include "rs3d_decls.h"

/* interceptor.c: the player's TIE interceptor: its flight, its weapons and its object handler. Its four
   lasers fire one, two or all at once by the fire mode, and in the cockpit view their shots are turned
   toward the target found ahead. */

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

#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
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

/* player_craft.fire_mode; with 0 the four guns take turns */
#ifndef FIRE_MODE_LINKED
#define FIRE_MODE_LINKED 1 /* two guns at once, the two pairs in turn */
#endif
#ifndef FIRE_MODE_ALL
#define FIRE_MODE_ALL 2 /* all four guns at once */
#endif
#ifndef NUM_FIRE_MODES
#define NUM_FIRE_MODES 3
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
#ifndef SHADOW_TYPE_TIE_INTER
#define SHADOW_TYPE_TIE_INTER 7
#endif

#ifndef FX_TIE_LASER
#define FX_TIE_LASER 0xb
#endif

/* force-feedback effects */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9
#endif

#ifndef INTERCEPTOR_MIN_SPEED
#define INTERCEPTOR_MIN_SPEED 2.25f
#endif
#ifndef INTERCEPTOR_MID_SPEED
#define INTERCEPTOR_MID_SPEED 3.375f /* the speed it starts with, and the throttle's in the dead zone */
#endif
#ifndef INTERCEPTOR_MAX_SPEED
#define INTERCEPTOR_MAX_SPEED 4.5f
#endif
#ifndef INTERCEPTOR_SPEED_STEP
#define INTERCEPTOR_SPEED_STEP 0.225f /* the change of the target speed in 1/30 second: down by the brakes, up back to the mid speed */
#endif
#ifndef INTERCEPTOR_THRUST_STEP
#define INTERCEPTOR_THRUST_STEP 0.45f /* the most the throttle adds to the target speed in 1/30 second; the thrust control adds it for each second it has been held */
#endif
#ifndef INTERCEPTOR_CAM_DIST
#define INTERCEPTOR_CAM_DIST 0.375f /* the chase camera's distance, and the step the brakes and the throttle change it by */
#endif
#ifndef INTERCEPTOR_SHOT_SPEED
#define INTERCEPTOR_SHOT_SPEED 12.5f
#endif
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below the one nearest to 180 / pi */
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as a TIE interceptor, and
   iv; the craft's player has to be set. flags become the craft's: PLAYER_CRAFT_ALIVE for a new craft,
   PLAYER_CRAFT_RESPAWNING for one that is put back, whose node has to be set too. */
void __cdecl interceptor_InitVars(INTERCEPTOR_VARS *iv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    iv->player = player;
    cv->type = CRAFT_TIE_INTER;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 50);
    cv->max_health = cv->health;
    cv->speed = INTERCEPTOR_MID_SPEED;
    cv->target_speed = INTERCEPTOR_MID_SPEED;
    iv->speed_scale = 1.0f;
    cv->accel = 0.15f;
    cv->decel = 0.075f;
    cv->stick_gain = 1.6f;
    cv->bank_gain = 2.0f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -35.0f;
    cv->pitch_rate = -45.0f;
    cv->heading_rate = 40.0f;
    cv->max_bank = 60.0f;
    cv->max_pitch = 180.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 2.0f;
    cv->hit_roll_kick = 20.0f;
    cv->hit_roll_decay = 10.0f;
    cv->field_0x144 = 60.0f;
    cv->hit_pitch_kick = 10.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 40.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.1f;
    cv->pitch_dead_zone = 0.1f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    cv->fire_timer = 0.0f;
    cv->fire_delay = 0.08f;
    cv->linked_fire_delay = 0.32f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.08f;

    controller_SetHoldTime(iv->player, KEYFN_THRUST, 0);
    iv->target = NODE_NIL;
    throttle_SetConstants(INTERCEPTOR_MIN_SPEED, INTERCEPTOR_MID_SPEED, INTERCEPTOR_MAX_SPEED, INTERCEPTOR_CAM_DIST,
                          INTERCEPTOR_SPEED_STEP, INTERCEPTOR_THRUST_STEP, cv);
}

/* Flies the TIE interceptor on by dt seconds. While it is alive the throttle, the brakes and the thrust control
   set its target speed and speed; the thrust control adds the more the longer it has been held. In any case
   craft_Update then runs, which moves the craft but does nothing in a cut scene, and the chase cameras are
   set up. */
void __cdecl interceptor_Update(INTERCEPTOR_VARS *iv, float dt)
{
    player_craft *cv = &players[iv->player].craft;
    float cam_dist;
    float target_speed;
    float speed_scale;
    float thrust;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        cam_dist = INTERCEPTOR_CAM_DIST;
        if (!controller_IsPressed(iv->player, KEYFN_BRAKES) && !controller_IsPressed(iv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(iv->player, KEYFN_BRAKES) && !controller_IsPressed(iv->player, KEYFN_THRUST)) {
            target_speed -= INTERCEPTOR_SPEED_STEP * frames;
            cam_dist -= INTERCEPTOR_CAM_DIST;
        }
        if (target_speed < INTERCEPTOR_MIN_SPEED * iv->speed_scale) {
            target_speed = INTERCEPTOR_MIN_SPEED * iv->speed_scale;
        }

        target_speed += controller_GetHoldTime(iv->player, KEYFN_THRUST) / 1.0f * INTERCEPTOR_THRUST_STEP * frames;
        /* note: the hold time, limited to 1, which nothing uses */
        thrust = controller_GetHoldTime(iv->player, KEYFN_THRUST) / 1.0f;
        if (thrust > 1.0f) {
            thrust = 1.0f;
        }

        /* with the throttle centered and neither control down, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(iv->player, KEYFN_BRAKES) && !controller_IsPressed(iv->player, KEYFN_THRUST) &&
            cv->speed < INTERCEPTOR_MID_SPEED) {
            target_speed += INTERCEPTOR_SPEED_STEP * frames;
            if (target_speed > INTERCEPTOR_MID_SPEED * iv->speed_scale) {
                target_speed = INTERCEPTOR_MID_SPEED * iv->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= INTERCEPTOR_MAX_SPEED * iv->speed_scale) {
            cam_dist = 0.0f;
        }
        if (target_speed > INTERCEPTOR_MAX_SPEED * iv->speed_scale) {
            target_speed = INTERCEPTOR_MAX_SPEED * iv->speed_scale;
        }
        throttle_UpdateFeedback(target_speed, cv->speed, iv->speed_scale, true, false);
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
        iv->speed_scale = 1.0f;
    }

    craft_Update(cv, dt);
    /* 1 at the min speed, 2 at the max speed */
    speed_scale = (cv->speed - INTERCEPTOR_MIN_SPEED * iv->speed_scale) /
                      ((INTERCEPTOR_MAX_SPEED - INTERCEPTOR_MIN_SPEED) * iv->speed_scale) +
                  1.0f;
    /* note: this drops the distance that the throttle and the brakes have set above */
    cam_dist = INTERCEPTOR_CAM_DIST;
    camera_UpdateChase(iv->player, cam_dist, INTERCEPTOR_CAM_DIST, &players[iv->player].craft.matrix, speed_scale, dt);
}

/* Fires one laser shot from one of the model's four gun points, with its force feedback and its sound: gun 0 and
   1 are the points "a_b", 2 and 3 the points "c_d"; the bits of gun above these two do not count. In the cockpit
   view the start is moved by interceptor_cockpit_gun_offsets, and while iv has a target the shot is turned
   towards iv->aim by 0.8 of the angle to it. */
void __cdecl interceptor_FireLaser(INTERCEPTOR_VARS *iv, uint gun)
{
    player_craft *cv = &players[iv->player].craft;
    obj_common point;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_quat rot;
    float angle;

    if (gun & 2) {
        object_GetPoint(cv->inst, "c_d", gun & 1, &point, NULL, 0);
    } else {
        object_GetPoint(cv->inst, "a_b", gun & 1, &point, NULL, 0);
    }
    if (viewports[iv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &interceptor_cockpit_gun_offsets[gun & 3], cv);
        if (iv->target != NODE_NIL) {
            dir.x = iv->aim.x - point.pos.x;
            dir.y = iv->aim.y - point.pos.y;
            dir.z = iv->aim.z - point.pos.z;
            hal_vec_Normalize(&dir);
            angle = hal_Acos(hal_vec_Dot(&point.dir, &dir)) * RAD_TO_DEG;
            hal_vec_Cross(&axis, &point.dir, &dir);
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.8f);
            dir = point.dir;
            hal_quat_RotateVector(&rot, &dir, &point.dir);
            dir = point.down;
            hal_quat_RotateVector(&rot, &dir, &point.down);
        }
    }
    /* weapon type 2 is a laser */
    weapons_Fire(2, cv->obj_id, &point, &interceptor_shot_scale, 1, INTERCEPTOR_SHOT_SPEED, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    sndAddEmitter(NULL, &point.pos.x, &cv->common.vel.x, 15.0f, 0.2f, 0, FX_TIE_LASER, 110, 60);
}

/* Runs the TIE interceptor's weapons and trails for dt seconds. While it is alive it fires the lasers, one, two
   or all four at once by the fire mode, and the secondary weapon, and the fire mode control changes the mode.
   In any case it looks for a target ahead for the lasers and keeps its id in iv->target, NODE_NIL for none, and
   the place to aim at in iv->aim, both for the next update's shots. */
void __cdecl interceptor_UpdateWeapons(INTERCEPTOR_VARS *iv, float dt)
{
    player_craft *cv = &players[iv->player].craft;
    ushort target;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(iv->player, KEYFN_FIRE_MAIN)) {
            if (players[iv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                interceptor_FireLaser(iv, cv->gun);
                interceptor_FireLaser(iv, cv->gun + 1);
                cv->gun ^= 2;
            } else if (players[iv->player].craft.fire_mode == FIRE_MODE_ALL) {
                cv->fire_timer = (float)(cv->fire_timer + cv->linked_fire_delay * 1.5) + frame_time_Rest(dt);
                interceptor_FireLaser(iv, 0);
                interceptor_FireLaser(iv, 1);
                interceptor_FireLaser(iv, 2);
                interceptor_FireLaser(iv, 3);
            } else {
                cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                interceptor_FireLaser(iv, cv->gun);
                cv->gun = (cv->gun + 1) & 3;
            }
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(iv->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, cv->gun, target);
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (controller_IsPressed(iv->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode++;
            if (cv->fire_mode >= NUM_FIRE_MODES) {
                cv->fire_mode = 0;
            }
            cv->gun = 0;
        }
    }

    /* within about 7 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &iv->aim, iv->target, 8.0f, 0.992f, INTERCEPTOR_SHOT_SPEED);
    if (target != NODE_NIL) {
        iv->target = target;
    } else {
        iv->target = NODE_NIL;
    }
    trails_Update(0, dt);
}

/* Object handler of the player's TIE interceptor; it returns 1 for every message. With GAME_LOOP_FREEZE_PLAYER
   set it takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, trails and shadow, and creates the objects of its engine sound and
   its effects.
   MSG_RESTART: puts the craft back at a start, respawning.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows;
   nothing while the craft is hidden. */
int __cdecl interceptor_Handler(message_obj *obj, ushort msg, void *data)
{
    INTERCEPTOR_VARS *iv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        iv = gsys_malloc(sizeof(INTERCEPTOR_VARS), 0);
        obj->data = iv;
        if (iv == NULL) {
            _assert("iv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\interceptor.c", 479);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("tie_inter");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\interceptor.c", 488);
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
        interceptor_InitVars(iv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &interceptor_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.125f, 0.125f, SHADOW_TYPE_TIE_INTER);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[iv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        interceptor_InitVars(iv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[iv->player].craft;
        craft_StopEffects(cv);
        pc_cifr_LoadCraftEffects(-1);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        interceptor_Update(iv, *dt);
        interceptor_UpdateWeapons(iv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[iv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[iv->player].craft;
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
