#include "rs3d_decls.h"

/* t16.c: the player's T-16 skyhopper: its flight, its weapons and its object handler. No part of it turns
   with the steering, and its lasers are not turned toward a target: the two fire in turn, whatever the fire
   mode is, with 0.7 times the craft's shot power. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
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
#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10 /* to a shot; data: MISSILE_MSG */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12 /* to a player's craft: it respawns */
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef PLAYER_PRIORITY
#define PLAYER_PRIORITY 100 /* of the objects that stand for the player */
#endif

/* Indexes into group_ids. */
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4 /* game_loop_flags: the craft's handler takes MSG_DELETE only */
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif
#ifndef CHEAT_LOW_HEALTH
#define CHEAT_LOW_HEALTH 0x40 /* current_game.Cheats[0]: the player's craft has a health of 40, whatever its type */
#endif

/* Bits of player_craft.flags. */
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

#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef WEAPON_SET_POWER
#define WEAPON_SET_POWER 1 /* MISSILE_MSG.Type: multiplies the shot's power by Value */
#endif
#ifndef FX_T16_LASER
#define FX_T16_LASER 0x31 /* the T-16's laser */
#endif
#ifndef SHADOW_TYPE_T16
#define SHADOW_TYPE_T16 6
#endif

/* Force-feedback effects. */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8 /* "PrimaryWeapon" */
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9 /* "SecondaryWeapon" */
#endif

/* The T-16's speeds and what changes the asked one: T16_BRAKE_RATE and T16_THRUST_RATE are what
   throttle_SetConstants gets as decel and accel. */
#ifndef T16_MIN_SPEED
#define T16_MIN_SPEED 1.875f
#endif
#ifndef T16_MID_SPEED
#define T16_MID_SPEED 3.0f
#endif
#ifndef T16_MAX_SPEED
#define T16_MAX_SPEED 6.0f
#endif
#ifndef T16_BRAKE_RATE
#define T16_BRAKE_RATE 0.3f
#endif
#ifndef T16_THRUST_RATE
#define T16_THRUST_RATE 0.6f
#endif
#ifndef T16_CAM_DIST
#define T16_CAM_DIST 0.375f /* the chase camera's distance */
#endif

/* Sets up a player's craft as a T-16, for a new craft and for one that respawns: its health, speeds,
   steering, reactions to hits and guns, and the throttle. flags becomes the craft's flags.
   craft_InitVars, which is called from here, reads them and the craft's player, which has to be set by
   then, and with PLAYER_CRAFT_RESPAWNING the craft's node too. */
void __cdecl t16_InitVars(T16_VARS *tv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    tv->player = player;
    cv->type = CRAFT_T16;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 80);
    cv->max_health = cv->health;
    cv->speed = T16_MID_SPEED;
    cv->target_speed = T16_MID_SPEED;
    tv->speed_scale = 1.0f;
    cv->accel = 0.2f;
    cv->decel = 0.1f;
    cv->stick_gain = 1.8f;
    cv->bank_gain = 2.0f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -30.0f;
    cv->pitch_rate = -35.0f;
    cv->heading_rate = 30.0f;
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
    cv->fire_delay = 0.3f;
    cv->linked_fire_delay = 0.5f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.3f;
    controller_SetHoldTime(tv->player, KEYFN_THRUST, 0);
    throttle_SetConstants(T16_MIN_SPEED, T16_MID_SPEED, T16_MAX_SPEED, T16_CAM_DIST, T16_BRAKE_RATE, T16_THRUST_RATE,
                          cv);
}

/* Per-frame flight update of the T-16, dt in seconds. While the craft is alive, works out the speed that
   the throttle axis, the brakes and the thrust control ask for, between T16_MIN_SPEED and T16_MAX_SPEED,
   and gives the craft that speed. The mode trails are on while thrust is held, or while the axis asks for
   more than the mid speed without the brakes, and get half a second more after that. Then moves the craft
   (craft_Update) and updates the chase camera, alive or not. */
void __cdecl t16_Update(T16_VARS *tv, float dt)
{
    player_craft *cv = &players[tv->player].craft;
    float target_speed;
    float cam_dist;
    float thrust_time;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;
    float cam_speed_scale;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        cam_dist = T16_CAM_DIST;
        if (!controller_IsPressed(tv->player, KEYFN_BRAKES) && !controller_IsPressed(tv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(tv->player, KEYFN_BRAKES) && !controller_IsPressed(tv->player, KEYFN_THRUST)) {
            target_speed -= T16_BRAKE_RATE * frames;
            cam_dist -= T16_CAM_DIST;
        }
        if (T16_MIN_SPEED * tv->speed_scale > target_speed) {
            target_speed = T16_MIN_SPEED * tv->speed_scale;
        }

        target_speed += controller_GetHoldTime(tv->player, KEYFN_THRUST) / 1.0f * T16_THRUST_RATE * frames;
        /* note: nothing reads thrust_time; the line above takes the hold time without this limit */
        thrust_time = controller_GetHoldTime(tv->player, KEYFN_THRUST) / 1.0f;
        if (thrust_time > 1.0f) {
            thrust_time = 1.0f;
        }

        if ((throttle_GetDirection() > 0 && !controller_IsPressed(tv->player, KEYFN_BRAKES)) ||
            controller_IsPressed(tv->player, KEYFN_THRUST)) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* trails without a time limit get one now */
            trails_SetMode(0, 1, 0.5f);
        }

        /* with the axis at its center and neither control held, a slow craft goes back to the mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(tv->player, KEYFN_BRAKES) && !controller_IsPressed(tv->player, KEYFN_THRUST) &&
            cv->speed < T16_MID_SPEED) {
            target_speed += 0.3f * frames;
            if (T16_MID_SPEED * tv->speed_scale < target_speed) {
                target_speed = T16_MID_SPEED * tv->speed_scale;
            }
        }

        /* note: cam_dist is set anew below, so nothing comes of these limits nor of the changes above */
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (T16_MAX_SPEED * tv->speed_scale <= cv->speed) {
            cam_dist = 0.0f;
        }
        if (T16_MAX_SPEED * tv->speed_scale < target_speed) {
            target_speed = T16_MAX_SPEED * tv->speed_scale;
        }
        throttle_UpdateFeedback(target_speed, cv->speed, tv->speed_scale, true, false);
        cv->target_speed = target_speed;

        /* note: each of the two steps sets the speed to target_speed where its own limit is not passed, so
           the second undoes the limit of the first and the speed is always target_speed in the end */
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
        tv->speed_scale = 1.0f;
    }

    craft_Update(cv, dt);
    cam_speed_scale = (cv->speed - T16_MIN_SPEED * tv->speed_scale) /
                          ((T16_MAX_SPEED - T16_MIN_SPEED) * tv->speed_scale) + 1.0f;
    cam_dist = T16_CAM_DIST;
    camera_UpdateChase(tv->player, cam_dist, T16_CAM_DIST, &players[tv->player].craft.matrix, cam_speed_scale, dt);
}

/* Fires a laser shot of 0.7 times the craft's shot power from one of the model's two "a_b" points, the one
   the lowest bit of gun numbers, with its force-feedback effect and sound. */
void __cdecl t16_FireLaser(T16_VARS *tv, uint gun)
{
    player_craft *cv = &players[tv->player].craft;
    obj_common point;
    MISSILE_MSG msg;
    ushort shot_id;

    object_GetPoint(cv->inst, "a_b", gun & 1, &point, NULL, 0);
    shot_id = weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &t16_shot_scale, 1, 12.5f, cv->shot_power);
    msg.Type = WEAPON_SET_POWER;
    msg.Value = 0.7f;
    message_Send(shot_id, MSG_WEAPON_SET, &msg);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    sndAddEmitter(NULL, &point.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_T16_LASER, 100, 50);
}

/* Per-frame update of the T-16's weapons and trails, dt in seconds. While the craft is alive: the main fire
   button, held down, fires the two lasers in turn, one shot each fire_delay; the secondary weapon runs in
   slot 0; and the fire-mode button counts fire_mode round from 0 to 3. The trails are updated in any case. */
void __cdecl t16_UpdateWeapons(T16_VARS *tv, float dt)
{
    player_craft *cv = &players[tv->player].craft;
    ushort target_id;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(tv->player, KEYFN_FIRE_MAIN)) {
            cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
            t16_FireLaser(tv, cv->gun);
            cv->gun ^= 1;
        }

        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(tv->player, KEYFN_FIRE_SECONDARY), &target_id,
                                cv->obj_id)) {
            /* note: target_id is only set where a homing weapon fires with a lock */
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, cv->gun, target_id);
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }

        /* note: nothing else of the T-16 reads fire_mode: its guns fire the same way whatever it is */
        if (controller_IsPressed(tv->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode = (cv->fire_mode + 1) & 3;
            cv->gun = 0;
        }
    }
    trails_Update(0, dt);
}

/* Object handler of a player's T-16; it returns 1 for every message. While GAME_LOOP_FREEZE_PLAYER is set it
   takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. Creates the craft's instance, variables, trails,
   shadow, engine sound and effects, and puts it at the level's start. Only a number of 0 or more makes it
   that player's craft, alive.
   MSG_DELETE: releases the craft's effects, shadow, instance and trails, its secondary weapon's markers and
   sound, and the force-feedback effects.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DRAW: draws the craft, unless it is seen from its cockpit, with its shadow, and the marks of the
   secondary weapon; nothing while the craft is hidden.
   MSG_DAMAGE: the craft takes the hit, and the shot, where there is one, is deleted.
   MSG_RESTART: the craft respawns, at the restart point nearest to it where one is in force, else at the
   level's start. */
int __cdecl t16_Handler(message_obj *obj, ushort msg, void *data)
{
    T16_VARS *tv = obj->data;
    player_craft *cv;
    float *player_num;
    ushort flags;
    ushort engine_sound[2]; /* the craft's object id and its type */
    float *dt;
    DAMAGE_MSG *hit;
    DRAW_MSG *draw;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }

    switch (msg) {
    case MSG_NEW:
        player_num = data;
        tv = gsys_malloc(sizeof(T16_VARS), 0);
        obj->data = tv;
        if (tv == NULL) {
            _assert("tv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\t16.c", 438);
        }
        /* note: with a number of -1 or less this is a record before the first of players */
        cv = &players[(int)*player_num].craft;
        cv->inst = object_CreateInstance("t16");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\t16.c", 447);
        }
        cv->obj_id = obj->id;
        obj->inst = cv->inst;
        obj->common = &cv->common;
        if (*player_num >= 0.0f) {
            players[(int)*player_num].craft_id = obj->id;
            cv->player = (int)*player_num;
            flags = PLAYER_CRAFT_ALIVE;
        } else {
            flags = 0;
        }
        craft_PlaceAtStart(cv, NULL);
        t16_InitVars(tv, (int)*player_num, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &t16_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.25f, 0.25f, SHADOW_TYPE_T16);
        engine_sound[0] = obj->id;
        engine_sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, engine_sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;

    case MSG_RESTART:
        cv = &players[tv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        t16_InitVars(tv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;

    case MSG_DELETE:
        /* tv is freed by message_DeleteObject, since the object is created with OBJ_UMEM_OWN */
        cv = &players[tv->player].craft;
        pc_cifr_LoadCraftEffects(-1);
        craft_StopEffects(cv);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;

    case MSG_UPDATE:
        dt = data;
        t16_Update(tv, *dt);
        t16_UpdateWeapons(tv, *dt);
        break;

    case MSG_DAMAGE:
        hit = data;
        cv = &players[tv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;

    case MSG_DRAW:
        draw = data;
        cv = &players[tv->player].craft;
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
    return 1;
}
