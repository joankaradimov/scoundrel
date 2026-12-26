#include "rs3d_decls.h"

/* xwing.c: the X-wing as the player's craft: its handler for the messages the game sends it, its flight and
   its weapons. The special key closes the wings and opens them again, which the brakes do too. With closed
   wings the craft goes for a top speed half as high again, but neither its lasers nor its secondary weapon
   fire. wing_state and wing_t of its XWING_VARS say how far the wings are; a copy of the two for each player
   answers xwing_AreWingsOpen, which trails.c and weapons2.c ask. Its four lasers fire one after the other,
   in pairs or all at once. */

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3  /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4  /* data: DRAW_MSG */
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5  /* data: DAMAGE_MSG */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12  /* other objects give the number other meanings */
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef PLAYER_PRIORITY
#define PLAYER_PRIORITY 100
#endif
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1  /* indexes into group_ids */
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1  /* player_craft.flags */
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
#ifndef FIRE_MODE_LINKED
#define FIRE_MODE_LINKED 1  /* player_craft.fire_mode: two guns at once; with 0 the guns take turns */
#endif
#ifndef FIRE_MODE_ALL
#define FIRE_MODE_ALL 2  /* all four guns at once */
#endif
#ifndef NUM_FIRE_MODES
#define NUM_FIRE_MODES 3
#endif
#ifndef XWING_NUM_GUNS
#define XWING_NUM_GUNS 4
#endif
#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4  /* game_loop_flags: the craft's handler takes MSG_DELETE only */
#endif
#ifndef CHEAT_LOW_HEALTH
#define CHEAT_LOW_HEALTH 0x40  /* current_game.Cheats[0]: the player's craft has a health of 40 */
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif
#ifndef SHADOW_TYPE_XWING
#define SHADOW_TYPE_XWING 2
#endif
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif
#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 2
#endif
#ifndef FX_XWING_LASER_LINKED
#define FX_XWING_LASER_LINKED 3  /* two guns at once */
#endif
#ifndef FX_XWING_LASER_ALL
#define FX_XWING_LASER_ALL 4  /* all four guns at once */
#endif
#ifndef FX_WINGS_OPEN
#define FX_WINGS_OPEN 0x1f /* of an X-wing, the player's or a wingman's */
#endif
#ifndef FX_WINGS_CLOSE
#define FX_WINGS_CLOSE 0x20
#endif
#ifndef FX_BOOST
#define FX_BOOST 0x25 /* the start of the V-wing's boost; here played along with the sound of the closing wings, in every view */
#endif
#ifndef FX_XWING_COCKPIT_OPEN
#define FX_XWING_COCKPIT_OPEN 0x37  /* the wings, heard in the cockpit view */
#endif
#ifndef FX_XWING_COCKPIT_CLOSE
#define FX_XWING_COCKPIT_CLOSE 0x4d
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef EFFECT_START_SPECIAL
#define EFFECT_START_SPECIAL 3  /* "StartSpecial" */
#endif
#ifndef EFFECT_END_SPECIAL
#define EFFECT_END_SPECIAL 4  /* "EndSpecial" */
#endif
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8  /* "PrimaryWeapon" */
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9  /* "SecondaryWeapon" */
#endif
#ifndef EFFECT_AXIS_Y
#define EFFECT_AXIS_Y 0x2
#endif
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
#ifndef SPEECH_LU00R51
#define SPEECH_LU00R51 308  /* the clip for a trigger pulled with closed wings */
#endif
#ifndef SPEECH_NO_LINE
#define SPEECH_NO_LINE 652  /* the clip id craft_PlaySpeechOnce does nothing for */
#endif
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x1
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x8  /* queued only while the queue is empty */
#endif
#ifndef XWING_MIN_SPEED
#define XWING_MIN_SPEED 2.25f
#endif
#ifndef XWING_MID_SPEED
#define XWING_MID_SPEED 2.625f
#endif
#ifndef XWING_MAX_SPEED
#define XWING_MAX_SPEED 3.75f
#endif
#ifndef XWING_SPEED_STEP
#define XWING_SPEED_STEP 0.1875f
#endif
#ifndef XWING_DIST_STEP
#define XWING_DIST_STEP 0.375f
#endif
#ifndef XWING_CAMERA_DIST
#define XWING_CAMERA_DIST 0.28125f
#endif
#ifndef XWING_STICK_GAIN
#define XWING_STICK_GAIN 1.6f  /* with open wings */
#endif
#ifndef XWING_MAX_BANK
#define XWING_MAX_BANK 60.0f
#endif
#ifndef WINGS_OPEN
#define WINGS_OPEN 0  /* XWING_VARS.wing_state: open, or on their way from there */
#endif
#ifndef WINGS_CLOSED
#define WINGS_CLOSED 1  /* closed, or on their way from there */
#endif
#ifndef WINGS_CLOSED_T
#define WINGS_CLOSED_T 0.95f  /* above this wing_t closed wings count as closed */
#endif
#ifndef WING_ANGLE
#define WING_ANGLE 10.0f  /* degrees that each pair of wings is turned by when open */
#endif
#ifndef XWING_SHOT_SPEED
#define XWING_SHOT_SPEED 12.5f
#endif
#ifndef XWING_DEG_PER_RAD
#define XWING_DEG_PER_RAD 57.295776f
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif

/* Whether player's X-wing has its wings open. They count as closed only in the state WINGS_CLOSED with
   wing_t above WINGS_CLOSED_T, so as open while they close, and again soon after they have started to
   open. xwing_InitVars and, for a craft that is alive, xwing_UpdateWeapons store the two values read here. */
bool __cdecl xwing_AreWingsOpen(byte player)
{
    bool open;

    if (xwing_wing_state[player] == WINGS_CLOSED && xwing_wing_t[player] > WINGS_CLOSED_T) {
        open = false;
    } else {
        open = true;
    }
    return open;
}

/* Sets up the flight constants, the health and the weapons' timing of player's craft as an X-wing with
   open wings, and finds the model's two pairs of wings; the craft's inst and player have to be set.
   flags become the craft's: PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for one that is
   put back. */
void __cdecl xwing_InitVars(XWING_VARS *xv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    xv->player = player;
    cv->type = CRAFT_XWING;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 150);
    cv->max_health = cv->health;
    cv->speed = XWING_MID_SPEED;
    cv->target_speed = XWING_MID_SPEED;
    cv->accel = 0.0625f;
    cv->decel = 0.0625f;
    cv->stick_gain = XWING_STICK_GAIN;
    cv->bank_gain = 1.75f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -30.0f;
    cv->pitch_rate = -30.0f;
    cv->heading_rate = 40.0f;
    cv->max_bank = XWING_MAX_BANK;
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
    cv->fire_delay = 0.1f;
    cv->linked_fire_delay = 0.5f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.1f;
    controller_SetHoldTime(xv->player, KEYFN_THRUST, 0);

    xv->wing_t = 0.0f;
    xv->wing_state = WINGS_OPEN;
    xwing_wing_state[xv->player] = xv->wing_state;
    xwing_wing_t[xv->player] = xv->wing_t;
    xv->speed_scale = 1.0f;
    xv->wing_a = object_FindTNode(cv->inst, "wngrot_a", NULL);
    if (xv->wing_a == NULL) {
        _assert("xv->wing_a != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\xwing.c", 175);
    }
    xv->wing_b = object_FindTNode(cv->inst, "wngrot_b", NULL);
    if (xv->wing_b == NULL) {
        _assert("xv->wing_b != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\xwing.c", 177);
    }
    rsmath_SetMatrixRotation(&xv->wing_a->matrix, 0.0f, 0.0f, -WING_ANGLE);
    rsmath_SetMatrixRotation(&xv->wing_b->matrix, 0.0f, 0.0f, WING_ANGLE);

    xv->fire_side = 0;
    xv->target = NODE_NIL;
    xv->closed_fire_held = 0;
    throttle_SetConstants(XWING_MIN_SPEED, XWING_MID_SPEED, XWING_MAX_SPEED, XWING_DIST_STEP, XWING_SPEED_STEP,
                          XWING_SPEED_STEP, cv);
}

/* Flies the X-wing on by dt seconds. While it is alive the throttle, the brakes, the thrust key and the
   roll key set its target speed and speed, and the thrust key, or the throttle above its mid speed without the
   brakes, switches the mode trails on while the wings are open. KEYFN_SPECIAL closes open wings and opens
   closed ones, which the brakes do too; either takes a second. From the start of the closing to the end
   of the opening the craft goes for its top speed, which grows with wing_t to one and a half times that of
   open wings. In any case craft_Update then moves the craft, and the chase cameras are set up. */
void __cdecl xwing_Update(XWING_VARS *xv, float dt)
{
    player_craft *cv = &players[xv->player].craft;
    float wing_angle = 0.0f;
    float cam_dist;
    float cam_scale;
    float target_speed;
    float thrust_time;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        cam_dist = XWING_CAMERA_DIST;
        if (!controller_IsPressed(xv->player, KEYFN_BRAKES) && !controller_IsPressed(xv->player, KEYFN_THRUST) &&
            xv->wing_state == WINGS_OPEN) {
            throttle_Update(&target_speed, &cam_dist, (bool)(int)xwing_brake_request, dt);
            xwing_brake_request = 0.0f;
        }
        if (controller_IsPressed(xv->player, KEYFN_BRAKES) && !controller_IsPressed(xv->player, KEYFN_THRUST)) {
            target_speed -= XWING_SPEED_STEP * frames;
            cam_dist -= XWING_DIST_STEP;
        }
        if (controller_IsPressed(xv->player, KEYFN_ROLL) && !(current_game.Options[xv->player] & OPTION_CTRL_REL)) {
            cv->max_bank = 85.0f;
            target_speed -= XWING_SPEED_STEP * frames;
            cam_dist -= XWING_DIST_STEP;
        } else {
            cv->max_bank = XWING_MAX_BANK;
        }
        if (target_speed < XWING_MIN_SPEED * xv->speed_scale) {
            target_speed = XWING_MIN_SPEED * xv->speed_scale;
        }
        target_speed += controller_GetHoldTime(xv->player, KEYFN_THRUST) / 1.0f * XWING_SPEED_STEP * frames;
        /* note: nothing reads this value */
        thrust_time = controller_GetHoldTime(xv->player, KEYFN_THRUST) / 1.0f;
        if (thrust_time > 1.0f) {
            thrust_time = 1.0f;
        }

        if (((throttle_GetDirection() > 0 && !controller_IsPressed(xv->player, KEYFN_BRAKES)) ||
             controller_IsPressed(xv->player, KEYFN_THRUST)) &&
            xwing_AreWingsOpen((byte)xv->player)) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* the trails without a limit get half a second more */
            trails_SetMode(0, 1, 0.5f);
        }

        /* with the throttle centered and neither key down, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(xv->player, KEYFN_BRAKES) && !controller_IsPressed(xv->player, KEYFN_THRUST) &&
            cv->speed < XWING_MID_SPEED) {
            target_speed += XWING_SPEED_STEP * frames;
            if (target_speed > XWING_MID_SPEED * xv->speed_scale) {
                target_speed = XWING_MID_SPEED * xv->speed_scale;
            }
        }
        if (xv->wing_t != 0.0f) {
            target_speed = XWING_MAX_SPEED * xv->speed_scale;
        }
        if (target_speed > XWING_MAX_SPEED * xv->speed_scale) {
            target_speed = XWING_MAX_SPEED * xv->speed_scale;
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= XWING_MAX_SPEED * xv->speed_scale) {
            cam_dist = 0.0f;
        }
        throttle_UpdateFeedback(target_speed, cv->speed, xv->speed_scale, xv->wing_state == WINGS_OPEN,
                                xv->wing_t > 0.0f);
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

        if (xv->wing_state == WINGS_OPEN) {
            if (xv->wing_t == 0.0f) {
                if (controller_IsPressed(xv->player, KEYFN_SPECIAL)) {
                    if (viewports[xv->player].cam->mode == CAMERA_MODE_COCKPIT) {
                        sndFXStart(FX_XWING_COCKPIT_CLOSE, 120, SND_PAN_CENTER);
                    } else {
                        sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.0f, 0,
                                      FX_WINGS_CLOSE, 90, 0);
                    }
                    xv->wing_t += dt;
                    sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.4f, 0,
                                  FX_BOOST, 122, 0);
                    pc_cifr_PlayEffect(EFFECT_START_SPECIAL, -1, -1, -1, EFFECT_AXIS_Y);
                    trails_SetMode(0, 2, 1.5f);
                }
            } else {
                xv->wing_t += dt;
                if (xv->wing_t > 1.0f) {
                    xv->wing_t = 1.0f;
                    xv->wing_state = WINGS_CLOSED;
                    cv->stick_gain = XWING_STICK_GAIN * 0.8f;
                }
            }
        } else {
            if (xv->wing_t == 1.0f) {
                if (controller_IsPressed(xv->player, KEYFN_SPECIAL) ||
                    controller_IsPressed(xv->player, KEYFN_BRAKES)) {
                    if (viewports[xv->player].cam->mode == CAMERA_MODE_COCKPIT) {
                        sndFXStart(FX_XWING_COCKPIT_OPEN, 120, SND_PAN_CENTER);
                    } else {
                        sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.0f, 0,
                                      FX_WINGS_OPEN, 90, 0);
                    }
                    xv->wing_t -= dt;
                    pc_cifr_PlayEffect(EFFECT_END_SPECIAL, -1, -1, -1, EFFECT_AXIS_Y);
                }
            } else {
                xv->wing_t -= dt;
                if (xv->wing_t < 0.0f) {
                    xv->wing_t = 0.0f;
                    xv->wing_state = WINGS_OPEN;
                    cv->stick_gain = XWING_STICK_GAIN;
                    /* the next throttle_Update brakes from the high speed instead of dropping it at once */
                    xwing_brake_request = 1.0f;
                }
            }
        }
        xv->speed_scale = xv->wing_t * 0.5f + 1.0f;
        wing_angle = (1.0f - xv->wing_t) * WING_ANGLE;
        rsmath_SetMatrixRotation(&xv->wing_a->matrix, 0.0f, 0.0f, -wing_angle);
        rsmath_SetMatrixRotation(&xv->wing_b->matrix, 0.0f, 0.0f, wing_angle);
    }

    craft_Update(cv, dt);
    cam_scale = xv->speed_scale;
    /* note: this drops the distance that the throttle, the brakes and the roll key have set above */
    cam_dist = XWING_CAMERA_DIST;
    camera_UpdateChase(xv->player, cam_dist, XWING_CAMERA_DIST, &players[xv->player].craft.matrix, cam_scale, dt);
}

/* Fires one laser shot from gun 0 to 3, with its force feedback but without its sound: the guns 0 and 1
   are at the model's points "a", 2 and 3 at its points "b". Where pos is not NULL it gets the place the shot
   starts at. In the cockpit view that place is moved by xwing_cockpit_gun_offsets. With a target in xv->target
   the shot is turned towards xv->aim, by 0.8 of the angle to it in the cockpit view and by 0.4 in the others. */
void __cdecl xwing_FireLaser(XWING_VARS *xv, uint gun, hal_vec3 *pos)
{
    player_craft *cv = &players[xv->player].craft;
    char *point_name;
    obj_common point;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_quat rot;
    float angle;

    if (gun & 2) {
        point_name = "b";
    } else {
        point_name = "a";
    }
    object_GetPoint(cv->inst, point_name, gun & 1, &point, NULL, 0);
    if (viewports[xv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &xwing_cockpit_gun_offsets[gun], cv);
    }
    if (xv->target != NODE_NIL) {
        dir.x = xv->aim.x - point.pos.x;
        dir.y = xv->aim.y - point.pos.y;
        dir.z = xv->aim.z - point.pos.z;
        hal_vec_Normalize(&dir);
        angle = hal_Acos(hal_vec_Dot(&point.dir, &dir)) * XWING_DEG_PER_RAD;
        hal_vec_Cross(&axis, &point.dir, &dir);
        if (viewports[xv->player].cam->mode == CAMERA_MODE_COCKPIT) {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.8f);
        } else {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.4f);
        }
        dir = point.dir;
        hal_quat_RotateVector(&rot, &dir, &point.dir);
        dir = point.down;
        hal_quat_RotateVector(&rot, &dir, &point.down);
    }
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &xwing_shot_scale, 1, XWING_SHOT_SPEED, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    if (pos != NULL) {
        *pos = point.pos;
    }
}

/* Runs the X-wing's weapons and trails for dt seconds. While it is alive it fires the lasers, one after the
   other, in pairs or all four by the fire mode, and the secondary weapon, and the fire mode key goes on to
   the next mode. In the state WINGS_CLOSED, which lasts until the wings are fully open, the lasers do not
   fire. The first update there that finds the trigger down, newly pulled or still held from before the wings
   closed, asks for a speech line instead if the wings count as closed by then, but not in the level Calamari;
   the next one can only follow once the trigger has been let go. In any case it looks for a target ahead and
   keeps its id in xv->target and where to aim in xv->aim. */
void __cdecl xwing_UpdateWeapons(XWING_VARS *xv, float dt)
{
    player_craft *cv = &players[xv->player].craft;
    ushort target;
    hal_vec3 muzzle;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        xwing_wing_state[xv->player] = xv->wing_state;
        xwing_wing_t[xv->player] = xv->wing_t;
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(xv->player, KEYFN_FIRE_MAIN)) {
            if (xv->wing_state != WINGS_CLOSED) {
                if (players[xv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                    cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                    xwing_FireLaser(xv, cv->gun, NULL);
                    xwing_FireLaser(xv, cv->gun + 1, NULL);
                    cv->gun ^= 2;
                    sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0,
                                  FX_XWING_LASER_LINKED, 90, 40);
                } else if (players[xv->player].craft.fire_mode == FIRE_MODE_ALL) {
                    cv->fire_timer = (float)(cv->fire_timer + cv->linked_fire_delay * 1.5) + frame_time_Rest(dt);
                    xwing_FireLaser(xv, 0, NULL);
                    xwing_FireLaser(xv, 1, NULL);
                    xwing_FireLaser(xv, 2, NULL);
                    xwing_FireLaser(xv, 3, NULL);
                    sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0,
                                  FX_XWING_LASER_ALL, 90, 40);
                } else {
                    cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                    xwing_FireLaser(xv, cv->gun, &muzzle);
                    cv->gun = (cv->gun + 1) & (XWING_NUM_GUNS - 1);
                    sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
                }
            } else if (!xv->closed_fire_held) {
                xv->closed_fire_held = 1;
                if (xv->wing_t > WINGS_CLOSED_T) {
                    craft_PlaySpeechOnce(current_game.Level == LEVEL_CALAMARI ? SPEECH_NO_LINE : SPEECH_LU00R51,
                                         SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
                }
            }
        } else {
            xv->closed_fire_held = 0;
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(xv->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, xv->fire_side, target);
            xv->fire_side ^= 1;
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (controller_IsPressed(xv->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode++;
            if (cv->fire_mode >= NUM_FIRE_MODES) {
                cv->fire_mode = 0;
            }
            cv->gun = 0;
        }
    }

    /* within some 7 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &xv->aim, xv->target,
                                     viewports[xv->player].cam->mode == CAMERA_MODE_COCKPIT ? 16.0f : 9.0f, 0.992f,
                                     XWING_SHOT_SPEED);
    if (target != NODE_NIL) {
        xv->target = target;
    } else {
        xv->target = NODE_NIL;
    }
    trails_Update(0, dt);
}

/* Object handler of the player's X-wing; it returns 1 for every message. With GAME_LOOP_FREEZE_PLAYER set it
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
int __cdecl xwing_Handler(message_obj *obj, ushort msg, void *data)
{
    XWING_VARS *xv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        xv = gsys_malloc(sizeof(XWING_VARS), 0);
        obj->data = xv;
        if (xv == NULL) {
            _assert("xv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\xwing.c", 668);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("xwing");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\xwing.c", 677);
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
        xwing_InitVars(xv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &xwing_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.25f, 0.25f, SHADOW_TYPE_XWING);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[xv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        xwing_InitVars(xv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[xv->player].craft;
        pc_cifr_LoadCraftEffects(-1);
        craft_StopEffects(cv);
        weapons2_Free();
        trails_Free(0);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        xwing_Update(xv, *dt);
        xwing_UpdateWeapons(xv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[xv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[xv->player].craft;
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
