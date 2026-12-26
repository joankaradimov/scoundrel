#include "rs3d_decls.h"

/* speeder.c: the player's snowspeeder: its flight, its lasers, its flaps, its tow cable and its object
   handler. In the place of a secondary weapon it has a harpoon for the legs of an AT-AT: once the craft has
   flown SPEEDER_TOW_LAPS laps round them, the walker is told that it is wound up and falls. Until then the
   cable is dropped at a second press of the button, or when the craft does not follow the legs round or gets
   too far above or below where the harpoon was shot. The craft flies at half its speeds while it tows. The
   cable itself is towcable.c's; the snowspeeder and the walker tell each other about the tow by AI events. */

/* the messages of the handler */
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
#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12
#endif

/* AI_EVENT_MSG.Type, between the snowspeeder and the AT-AT it tows */
#ifndef AI_EVENT_TOW_START
#define AI_EVENT_TOW_START 12 /* the harpoon is shot: the walker stops */
#endif
#ifndef AI_EVENT_TOW_END
#define AI_EVENT_TOW_END 13 /* the cable is dropped: the walker goes on */
#endif
#ifndef AI_EVENT_TOW_DONE
#define AI_EVENT_TOW_DONE 14 /* Kind.Tow; to the walker: the cable is wound round its legs; back: it falls */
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

/* indexes into group_ids */
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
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

/* game_loop_flags */
#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4
#endif
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100
#endif

/* current_game.Options */
#ifndef OPTION_CRAFT_ROLLS
#define OPTION_CRAFT_ROLLS 0x2000000
#endif

/* current_game.Cheats[0] */
#ifndef CHEAT_LOW_HEALTH
#define CHEAT_LOW_HEALTH 0x40 /* the craft has a health of 40 */
#endif
#ifndef CHEAT_FAST_BRAKE_TURNS
#define CHEAT_FAST_BRAKE_TURNS 0x20000000 /* a side brake turns twice as fast while the throttle is above its dead zone */
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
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

#ifndef SHADOW_TYPE_SPEEDER
#define SHADOW_TYPE_SPEEDER 4
#endif
#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif

/* force-feedback effects, with their names in pc_cifr_effect_names */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8 /* "PrimaryWeapon" */
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9 /* "SecondaryWeapon" */
#endif
#ifndef EFFECT_ACTIVATE_TOW
#define EFFECT_ACTIVATE_TOW 10 /* "ActivateTow"; played here when the cable is let go or dropped */
#endif
#ifndef EFFECT_AXIS_Y
#define EFFECT_AXIS_Y 0x2
#endif

#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 2
#endif
#ifndef FX_SCND_REFUSE
#define FX_SCND_REFUSE 0x67
#endif
#ifndef FX_SPEEDER_HARPOON
#define FX_SPEEDER_HARPOON 0x6a
#endif

/* flags of a clip for the speech queue */
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x1
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x8
#endif

/* speech clips: the level Calamari has its own */
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
#ifndef SPEECH_BY_LEVEL
#define SPEECH_BY_LEVEL(id, calamari_id) (current_game.Level == LEVEL_CALAMARI ? (calamari_id) : (id))
#endif
#ifndef SPEECH_TOW_IN_RANGE
#define SPEECH_TOW_IN_RANGE SPEECH_BY_LEVEL(SPEECH_LU00R36, SPEECH_WE00R49) /* an AT-AT is near enough for the harpoon */
#endif
#ifndef SPEECH_TOW_DONE
#define SPEECH_TOW_DONE SPEECH_BY_LEVEL(SPEECH_LU00R39, SPEECH_WE00R52) /* the cable is wound up and let go */
#endif
#ifndef SPEECH_TOW_TWO_LAPS
#define SPEECH_TOW_TWO_LAPS SPEECH_BY_LEVEL(SPEECH_LU00R41, SPEECH_WE00R54)
#endif

/* The snowspeeder's speeds, which are half as high while it tows. */
#ifndef SPEEDER_TOW_SCALED
#define SPEEDER_TOW_SCALED(sv, value) ((sv)->towing == 0 ? (value) : (value) * 0.5f)
#endif
#ifndef SPEEDER_MIN_SPEED
#define SPEEDER_MIN_SPEED(sv) SPEEDER_TOW_SCALED(sv, 1.875f)
#endif
#ifndef SPEEDER_MID_SPEED
#define SPEEDER_MID_SPEED(sv) SPEEDER_TOW_SCALED(sv, 2.625f)
#endif
#ifndef SPEEDER_MAX_SPEED
#define SPEEDER_MAX_SPEED(sv) SPEEDER_TOW_SCALED(sv, 3.5625f)
#endif

#ifndef SPEEDER_CAMERA_DIST
#define SPEEDER_CAMERA_DIST 0.046875f
#endif
#ifndef SPEEDER_DIST_STEP
#define SPEEDER_DIST_STEP 0.09375f
#endif
#ifndef SPEEDER_HEADING_RATE
#define SPEEDER_HEADING_RATE 35.0f
#endif
#ifndef SPEEDER_BRAKE_HEADING_RATE
#define SPEEDER_BRAKE_HEADING_RATE 60.0f /* with one side brake, while the craft leans to that side */
#endif
#ifndef SPEEDER_BRAKE_TIME
#define SPEEDER_BRAKE_TIME 0.5f /* seconds in which a brake flap opens or closes */
#endif
#ifndef SPEEDER_SHOT_SPEED
#define SPEEDER_SHOT_SPEED 12.5f
#endif
#ifndef SPEEDER_HARPOON_RANGE
#define SPEEDER_HARPOON_RANGE 2.5f /* from the craft to the AT-AT's position */
#endif
#ifndef SPEEDER_UNLIMITED_HARPOONS
#define SPEEDER_UNLIMITED_HARPOONS 0xff /* SPEEDER_VARS.harpoons_left */
#endif
#ifndef SPEEDER_TOW_LAPS
#define SPEEDER_TOW_LAPS 3 /* laps round the legs that bring the walker down */
#endif

#ifndef HALF_PI
#define HALF_PI 1.5707964f
#endif
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below the one nearest to 180 / pi */
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_LU00R36
#define SPEECH_LU00R36 293
#endif
#ifndef SPEECH_LU00R39
#define SPEECH_LU00R39 296
#endif
#ifndef SPEECH_LU00R41
#define SPEECH_LU00R41 298
#endif
#ifndef SPEECH_WE00R49
#define SPEECH_WE00R49 521
#endif
#ifndef SPEECH_WE00R52
#define SPEECH_WE00R52 524
#endif
#ifndef SPEECH_WE00R54
#define SPEECH_WE00R54 526
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as a snowspeeder, finds
   the model's four flaps, and puts the tow cable and the harpoon back to unused; the craft's inst and player
   have to be set. flags become the craft's: PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for
   one that is put back.
   note: sv->towing is read before it is cleared. A craft that respawns after it was lost while towing starts
   at half the speed and gets half the acceleration and deceleration; for a new one the byte is what the block
   from gsys_malloc held. */
void __cdecl speeder_InitVars(SPEEDER_VARS *sv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    sv->player = player;
    cv->type = CRAFT_SPEEDER;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 150);
    cv->max_health = cv->health;
    cv->speed = SPEEDER_MID_SPEED(sv);
    cv->target_speed = SPEEDER_MID_SPEED(sv);
    cv->accel = SPEEDER_MAX_SPEED(sv) / 10.0f / 3.0f;
    cv->decel = SPEEDER_MAX_SPEED(sv) / 10.0f / 3.0f;
    cv->stick_gain = 1.4f;
    cv->bank_gain = 1.8f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->field_0x10c = 1.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
    cv->pitch_rate = -40.0f;
    cv->heading_rate = SPEEDER_HEADING_RATE;
    cv->max_bank = 35.0f;
    cv->max_pitch = 35.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 3.0f;
    cv->hit_roll_kick = 20.0f;
    cv->hit_roll_decay = 10.0f;
    cv->field_0x144 = 60.0f;
    cv->hit_pitch_kick = 10.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 40.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.2f;
    cv->pitch_dead_zone = 0.15f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    cv->fire_timer = 0.0f;
    cv->field_0x170 = 0.0f;
    cv->fire_delay = 0.137f;
    cv->linked_fire_delay = 0.0f;
    cv->field_0x174 = 0.0f;
    current_game.Options[player] &= ~OPTION_CRAFT_ROLLS;
    sv->brake_l_t = 0.0f;
    sv->brake_r_t = 0.0f;

    sv->flap_a = object_FindTNode(cv->inst, "botrns_l", &sv->flap_a_node);
    if (sv->flap_a == NULL) {
        _assert("sv->flap_a != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 147);
    }
    sv->flap_b = object_FindTNode(cv->inst, "botrns_r", &sv->flap_b_node);
    if (sv->flap_b == NULL) {
        _assert("sv->flap_b != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 149);
    }
    sv->flap_c = object_FindTNode(cv->inst, "uptrns_l", &sv->flap_c_node);
    if (sv->flap_c == NULL) {
        _assert("sv->flap_c != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 151);
    }
    sv->flap_d = object_FindTNode(cv->inst, "uptrns_r", &sv->flap_d_node);
    if (sv->flap_d == NULL) {
        _assert("sv->flap_d != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 153);
    }

    cv->field_0x194 = 4;
    towcable_Reset();
    sv->harpoon_out = 0;
    sv->towing = 0;
    sv->fire_latch = 0;
    sv->harpoons_left = SPEEDER_UNLIMITED_HARPOONS;
    cable_cut_scene = false;
    sv->target = NODE_NIL;
    throttle_SetConstants(SPEEDER_MIN_SPEED(sv), SPEEDER_MID_SPEED(sv), SPEEDER_MAX_SPEED(sv), SPEEDER_DIST_STEP,
                          SPEEDER_MAX_SPEED(sv) / 10.0f, SPEEDER_MAX_SPEED(sv) / 10.0f, cv);
}

/* Flies the snowspeeder on by dt seconds. While it is alive the throttle, the brakes and the thrust key set its
   target speed and speed. The two side brakes slow it down too, and one alone turns it faster while the craft
   leans to its side. The lower flaps open with the brakes, each with its side's, and both with a throttle below its
   dead zone; the upper ones open with the steering, one for each direction, and are closed while the camera is
   rotated. A craft that is not alive has all four closed. In any case craft_Update then runs, which moves the
   craft except in a cut scene, and the chase cameras are set up. */
void __cdecl speeder_Update(SPEEDER_VARS *sv, float dt)
{
    bool x_axis_up = false;
    int brake_turn = 1;
    player_craft *cv = &players[sv->player].craft;
    float cam_dist = SPEEDER_CAMERA_DIST;
    float target_speed;
    float turn;
    float accel;
    float decel;
    float speed_scale;
    hal_vec3 x_axis;
    hal_vec3 up;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;

        x_axis.x = players[cv->player].craft.matrix.rot[0];
        x_axis.y = players[cv->player].craft.matrix.rot[3];
        x_axis.z = players[cv->player].craft.matrix.rot[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        if (hal_vec_Dot(&x_axis, &up) > 0.0f) {
            x_axis_up = true;
        }
        cv->heading_rate = SPEEDER_HEADING_RATE;

        if (throttle_GetDirection() > 0 &&
            (!controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) ||
             !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) &&
            !controller_IsPressed(sv->player, KEYFN_BRAKES) && !controller_IsPressed(sv->player, KEYFN_THRUST)) {
            if (!controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) &&
                !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) {
                throttle_Update(&target_speed, &cam_dist, false, dt);
            } else if (current_game.Cheats[0] & CHEAT_FAST_BRAKE_TURNS) {
                brake_turn = 2;
            }
        }

        if (throttle_GetDirection() < 0 && !controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) &&
            !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE) && !controller_IsPressed(sv->player, KEYFN_BRAKES) &&
            !controller_IsPressed(sv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
            sv->brake_l_t += dt;
            if (sv->brake_l_t > SPEEDER_BRAKE_TIME) {
                sv->brake_l_t = SPEEDER_BRAKE_TIME;
            }
            sv->brake_r_t += dt;
            if (sv->brake_r_t > SPEEDER_BRAKE_TIME) {
                sv->brake_r_t = SPEEDER_BRAKE_TIME;
            }
        } else if (controller_IsPressed(sv->player, KEYFN_BRAKES)) {
            target_speed = SPEEDER_MIN_SPEED(sv);
            cam_dist -= SPEEDER_DIST_STEP;
            sv->brake_l_t += dt;
            if (sv->brake_l_t > SPEEDER_BRAKE_TIME) {
                sv->brake_l_t = SPEEDER_BRAKE_TIME;
            }
            cam_dist -= SPEEDER_DIST_STEP;
            sv->brake_r_t += dt;
            if (sv->brake_r_t > SPEEDER_BRAKE_TIME) {
                sv->brake_r_t = SPEEDER_BRAKE_TIME;
            }
        } else if (!controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) &&
                   !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) {
            sv->brake_l_t -= dt;
            if (sv->brake_l_t < 0.0f) {
                sv->brake_l_t = 0.0f;
            }
            cv->heading_rate = SPEEDER_HEADING_RATE;
            sv->brake_r_t -= dt;
            if (sv->brake_r_t < 0.0f) {
                sv->brake_r_t = 0.0f;
            }
        } else {
            if (controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE)) {
                target_speed = (SPEEDER_MID_SPEED(sv) - SPEEDER_MIN_SPEED(sv)) / 3.0f + SPEEDER_MIN_SPEED(sv);
                cam_dist -= SPEEDER_DIST_STEP;
                sv->brake_l_t += dt;
                if (sv->brake_l_t > SPEEDER_BRAKE_TIME) {
                    sv->brake_l_t = SPEEDER_BRAKE_TIME;
                }
                if (x_axis_up && !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) {
                    cv->heading_rate = (float)brake_turn * SPEEDER_BRAKE_HEADING_RATE;
                }
            } else {
                sv->brake_l_t -= dt;
                if (sv->brake_l_t < 0.0f) {
                    sv->brake_l_t = 0.0f;
                }
                cv->heading_rate = SPEEDER_HEADING_RATE;
            }
            if (controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) {
                target_speed = (SPEEDER_MID_SPEED(sv) - SPEEDER_MIN_SPEED(sv)) / 3.0f + SPEEDER_MIN_SPEED(sv);
                cam_dist -= SPEEDER_DIST_STEP;
                sv->brake_r_t += dt;
                if (sv->brake_r_t > SPEEDER_BRAKE_TIME) {
                    sv->brake_r_t = SPEEDER_BRAKE_TIME;
                }
                /* a level craft counts as leaning to this side */
                if (!x_axis_up && !controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE)) {
                    cv->heading_rate = (float)brake_turn * SPEEDER_BRAKE_HEADING_RATE;
                }
            } else {
                sv->brake_r_t -= dt;
                if (sv->brake_r_t < 0.0f) {
                    sv->brake_r_t = 0.0f;
                }
            }
            if (controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) &&
                controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE)) {
                target_speed = SPEEDER_MIN_SPEED(sv);
            }
        }

        speeder_RotateMatrixX(&sv->flap_a->matrix, sv->flap_a_node, sv->brake_l_t / SPEEDER_BRAKE_TIME * -90.0f);
        speeder_RotateMatrixX(&sv->flap_b->matrix, sv->flap_b_node, sv->brake_r_t / SPEEDER_BRAKE_TIME * -90.0f);
        if (!controller_IsPressed(sv->player, KEYFN_CAMERA_ROTATE)) {
            turn = axis_values[sv->player][AXISFN_TURN];
            if (turn < 0.0f) {
                turn = (float)(1.0 - cos(-turn * HALF_PI));
                speeder_RotateMatrixX(&sv->flap_c->matrix, sv->flap_c_node, turn * 45.0f);
                speeder_RotateMatrixX(&sv->flap_d->matrix, sv->flap_d_node, 0.0f);
            } else {
                turn = (float)(1.0 - cos(turn * HALF_PI));
                speeder_RotateMatrixX(&sv->flap_c->matrix, sv->flap_c_node, 0.0f);
                speeder_RotateMatrixX(&sv->flap_d->matrix, sv->flap_d_node, turn * 45.0f);
            }
        } else {
            speeder_RotateMatrixX(&sv->flap_c->matrix, sv->flap_c_node, 0.0f);
            speeder_RotateMatrixX(&sv->flap_d->matrix, sv->flap_d_node, 0.0f);
        }

        if (controller_IsPressed(sv->player, KEYFN_THRUST)) {
            target_speed = SPEEDER_MAX_SPEED(sv);
            cam_dist += 0.1875f;
        }
        /* without a brake, the thrust key or a throttle below its dead zone, a slow craft comes back to its mid
           speed */
        if (throttle_GetDirection() > -1 && !controller_IsPressed(sv->player, KEYFN_BRAKES) &&
            !controller_IsPressed(sv->player, KEYFN_RIGHT_BRAKE) &&
            !controller_IsPressed(sv->player, KEYFN_LEFT_BRAKE) && !controller_IsPressed(sv->player, KEYFN_THRUST) &&
            cv->speed < SPEEDER_MID_SPEED(sv)) {
            target_speed = SPEEDER_MID_SPEED(sv);
        }
        if (target_speed < SPEEDER_MIN_SPEED(sv)) {
            target_speed = SPEEDER_MIN_SPEED(sv);
        }
        if (target_speed > SPEEDER_MAX_SPEED(sv)) {
            target_speed = SPEEDER_MAX_SPEED(sv);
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
    } else {
        speeder_RotateMatrixX(&sv->flap_a->matrix, sv->flap_a_node, 0.0f);
        speeder_RotateMatrixX(&sv->flap_b->matrix, sv->flap_b_node, 0.0f);
        speeder_RotateMatrixX(&sv->flap_c->matrix, sv->flap_c_node, 0.0f);
        speeder_RotateMatrixX(&sv->flap_d->matrix, sv->flap_d_node, 0.0f);
    }

    craft_Update(cv, dt);
    /* note: this drops the distance that the throttle, the brakes and the thrust have set above */
    cam_dist = SPEEDER_CAMERA_DIST;
    if ((SPEEDER_MAX_SPEED(sv) - SPEEDER_MIN_SPEED(sv)) * 0.25f + SPEEDER_MIN_SPEED(sv) < cv->speed) {
        speed_scale = cv->speed / 2.0f;
    } else {
        speed_scale = 1.0f;
    }
    /* note: this drops the scale taken from the speed */
    if (sv->towing != 0) {
        speed_scale = 0.75f;
    } else {
        speed_scale = 1.0f;
    }
    camera_UpdateChase(sv->player, cam_dist, SPEEDER_CAMERA_DIST, &players[sv->player].craft.matrix, speed_scale,
                       dt);
}

/* Sets m to the transform of the template node, with a turn by angle degrees about X between the node's scale
   and its own rotation. awing_RotateTNodeX does the same but turns after the node's rotation. */
void __cdecl speeder_RotateMatrixX(hal_matrix *m, hob_tnode *node, float angle)
{
    hal_mtx_SetIdentity(m);
    if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, -node->pivot.x, -node->pivot.y, -node->pivot.z);
    }
    if (node->flags & HOB_TNODE_SCALE) {
        hal_mtx_Scale(m, node->scale.x, node->scale.y, node->scale.z);
    }
    hal_mtx_RotateX(m, angle);
    if (node->flags & HOB_TNODE_ROTATION) {
        hal_mtx_RotateQuat(m, &node->rot);
    }
    if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                          node->offset.z + node->pivot.z);
    } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x, node->offset.y, node->offset.z);
    } else if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, node->pivot.x, node->pivot.y, node->pivot.z);
    }
}

/* Fires both lasers at once, from the model's two points "ab", with their force feedback and one sound halfway
   between them. In the cockpit view the starts are moved by speeder_cockpit_gun_offsets and the shots turned
   towards the target (speeder_AimShot). fire_delay is not read. */
void __cdecl speeder_FireLasers(SPEEDER_VARS *sv, player_craft *cv, float fire_delay)
{
    obj_common point;
    hal_matrix mtx;
    hal_vec3 mid;

    if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        object_GetPoint(cv->inst, "ab", 0, &point, &mtx, 0);
        cockpit_AddLocalOffset(&point.pos, &speeder_cockpit_gun_offsets[0], cv);
        speeder_AimShot(sv, &point);
        weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &speeder_shot_scale, 1, SPEEDER_SHOT_SPEED, cv->shot_power);
        mid = point.pos;
        object_GetPoint(cv->inst, "ab", 1, &point, &mtx, 1);
        cockpit_AddLocalOffset(&point.pos, &speeder_cockpit_gun_offsets[1], cv);
        speeder_AimShot(sv, &point);
        weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &speeder_shot_scale, 1, SPEEDER_SHOT_SPEED, cv->shot_power);
    } else {
        object_GetPoint(cv->inst, "ab", 0, &point, &mtx, 0);
        weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &speeder_shot_scale, 1, SPEEDER_SHOT_SPEED, cv->shot_power);
        mid = point.pos;
        object_GetPoint(cv->inst, "ab", 1, &point, &mtx, 1);
        weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &speeder_shot_scale, 1, SPEEDER_SHOT_SPEED, cv->shot_power);
    }
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    mid.x = (point.pos.x + mid.x) * 0.5f;
    mid.y = (point.pos.y + mid.y) * 0.5f;
    mid.z = (point.pos.z + mid.z) * 0.5f;
    sndAddEmitter(NULL, &mid.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
}

/* Turns a shot that starts at shot->pos towards the aim point of the snowspeeder's target, by 0.6 of the angle
   between its direction and that point: dir and down both turn. Nothing happens without a target. */
void __cdecl speeder_AimShot(SPEEDER_VARS *sv, obj_common *shot)
{
    float angle;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_quat rot;

    if (sv->target != NODE_NIL) {
        dir.x = sv->aim.x - shot->pos.x;
        dir.y = sv->aim.y - shot->pos.y;
        dir.z = sv->aim.z - shot->pos.z;
        hal_vec_Normalize(&dir);
        angle = hal_Acos(hal_vec_Dot(&shot->dir, &dir)) * RAD_TO_DEG;
        hal_vec_Cross(&axis, &shot->dir, &dir);
        hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.6f);
        dir = shot->dir;
        hal_quat_RotateVector(&rot, &dir, &shot->dir);
        dir = shot->down;
        hal_quat_RotateVector(&rot, &dir, &shot->down);
    }
}

/* Runs the snowspeeder's weapons and trails for dt seconds. While it is alive, the main fire button fires the
   lasers, and a press of the secondary one shoots the harpoon at the nearest leg point of an AT-AT that is in
   range and no more than 1.5 above or below the craft, once the last cable is idle or falling, or drops the
   cable that is out. The cable is also
   dropped when the craft does not follow the legs round (towcable_CheckWrap) or is more than 2.6 higher or
   lower than where the harpoon was shot. Half a second after the last of SPEEDER_TOW_LAPS laps the walker is
   told that it is wound up, and the cable is let go.
   In any case the secondary weapon's slot runs as if its button were up, so that it never fires, and a
   target ahead is looked for, whose id and aim point are kept in sv for speeder_AimShot. */
void __cdecl speeder_UpdateWeapons(SPEEDER_VARS *sv, float dt)
{
    player_craft *cv = &players[sv->player].craft;
    float dist;
    AI_EVENT_MSG event;
    obj_common point;
    ushort target;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(sv->player, KEYFN_FIRE_MAIN)) {
            cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
            speeder_FireLasers(sv, cv, cv->fire_delay);
        }

        object_GetPoint(cv->inst, "scnd", 0, &point, NULL, 0);
        if (sv->harpoon_out == 0 && craft_speech_timer <= 0.0f) {
            sv->tow_target = atat_FindNearestPoint(SPEEDER_HARPOON_RANGE, &dist, sv->points, &sv->point_idx);
            /* note: craft_speech_once_ids does not have this clip, so that it is passed on each time, and there
               is no mark to clear */
            if (sv->tow_target != NODE_NIL) {
                craft_PlaySpeechOnce(SPEECH_TOW_IN_RANGE, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
            } else {
                craft_ResetSpeechOnce(SPEECH_TOW_IN_RANGE);
            }
        }

        if (controller_IsPressed(sv->player, KEYFN_FIRE_SECONDARY)) {
            if (sv->fire_latch == 0) {
                sv->fire_latch = 1;
                if (sv->harpoon_out == 0 && towcable_IsFree()) {
                    if (sv->harpoons_left != 0) {
                        sv->tow_target =
                            atat_FindNearestPoint(SPEEDER_HARPOON_RANGE, &dist, sv->points, &sv->point_idx);
                        if (sv->tow_target != NODE_NIL) {
                            if (fabs(sv->points[0].pos.y - cv->common.pos.y) <= 1.5) {
                                towcable_Start(&point, NULL, sv->wrap_state);
                                sv->harpoon_out = 1;
                                sv->towing = 1;
                                sv->lap_speech_done = 0;
                                sv->tow_timer = 0.0f;
                                sv->wrap_laps = 0;
                                sv->tow_start = cv->common.pos;
                                /* note: the sound's velocity is the point's vel, which object_GetPoint does not
                                   fill in */
                                sndAddEmitter(NULL, &sv->points[0].pos.x, &sv->points[0].vel.x, 20.0f, 0.2f, 0,
                                              FX_SPEEDER_HARPOON, 120, 60);
                                pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, EFFECT_AXIS_Y);
                                camera_StartCableCam(cv->player, sv->tow_target);
                                event.Type = AI_EVENT_TOW_START;
                                message_Send(sv->tow_target, MSG_AI_EVENT, &event);
                                if (sv->harpoons_left != SPEEDER_UNLIMITED_HARPOONS) {
                                    sv->harpoons_left--;
                                }
                            } else {
                                sv->towing = 0;
                            }
                        } else {
                            sv->towing = 0;
                        }
                        /* note: the sound of a refused shot, also when the harpoon was shot */
                        sndFXStart(FX_SCND_REFUSE, 90, 255);
                    } else {
                        sndFXStart(FX_SCND_REFUSE, 90, 255);
                    }
                } else if (sv->harpoon_out != 0) {
                drop_cable:
                    if (sv->towing != 0) {
                        event.Type = AI_EVENT_TOW_END;
                        message_Send(sv->tow_target, MSG_AI_EVENT, &event);
                        pc_cifr_PlayEffect(EFFECT_ACTIVATE_TOW, -1, -1, -1, EFFECT_AXIS_Y);
                    }
                    towcable_Drop();
                    sv->harpoon_out = 0;
                    sv->towing = 0;
                    camera_Select(cv->player, cv->cam_num, true);
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                }
            }
        } else {
            sv->fire_latch = 0;
        }

        if (sv->harpoon_out != 0) {
            camera_UpdateCableCam(cv->player, dt);
        }
        /* a cable dropped from below comes here a second time in the same call */
        towcable_Update(&point.pos, sv->points, dt);
        if (sv->towing != 0) {
            if (!towcable_CheckWrap(&cv->common.pos, sv->wrap_state, sv->points, 3.2f, &sv->wrap_laps)) {
                goto drop_cable;
            }
            if (fabs(sv->tow_start.y - cv->common.pos.y) > 2.6f) {
                goto drop_cable;
            }
            if (sv->wrap_laps >= SPEEDER_TOW_LAPS) {
                sv->tow_timer += dt;
            }
            if (sv->wrap_laps == 2 && sv->lap_speech_done == 0) {
                sv->lap_speech_done = 1;
                craft_PlaySpeech(SPEECH_TOW_TWO_LAPS, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
            }
            if (sv->tow_timer > 0.5f) {
                event.Type = AI_EVENT_TOW_DONE;
                event.Kind.Tow.ObjectID = cv->obj_id;
                event.Kind.Tow.CableID = towcable_GetCableId();
                message_Send(sv->tow_target, MSG_AI_EVENT, &event);
                towcable_Release();
                sv->harpoon_out = 0;
                sv->towing = 0;
                /* note: both ways pass the same clip */
                if ((rand() & 7) == 0) {
                    craft_PlaySpeech(SPEECH_TOW_DONE, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
                } else {
                    craft_PlaySpeech(SPEECH_TOW_DONE, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
                }
                pc_cifr_PlayEffect(EFFECT_ACTIVATE_TOW, -1, -1, -1, EFFECT_AXIS_Y);
                camera_RequestCableCam(cv->player);
                game_loop_flags &= ~GAME_LOOP_NO_HUD;
            }
        }
    }

    weapons2_UpdateFire(0, dt, &cv->common, cv->inst, 0, &target, cv->obj_id);
    /* within about 9 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &sv->aim, sv->target, 10.0f, 0.987f, SPEEDER_SHOT_SPEED);
    if (target != NODE_NIL) {
        sv->target = target;
    } else {
        sv->target = NODE_NIL;
    }
    trails_Update(0, dt);
}

/* Object handler of the player's snowspeeder; it returns 1 for every message.
   During the cut scene of the tow cable (cable_cut_scene) only the cable and the trails go on: MSG_UPDATE moves
   and MSG_DRAW draws the cable, and MSG_DELETE releases what the craft holds, but for the force-feedback
   effects.
   Else, and with GAME_LOOP_FREEZE_PLAYER set for MSG_DELETE only:
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, tow cable, trails and shadow, and creates the objects of its engine
   sound and its effects.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows and the
   cable; nothing while the craft is hidden.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_RESTART: puts the craft back at a start, respawning.
   In both cases AI_EVENT_TOW_DONE, from the walker that falls, lets the cable fall that it names. */
int __cdecl speeder_Handler(message_obj *obj, ushort msg, void *data)
{
    SPEEDER_VARS *sv = obj->data;
    player_craft *cv;

    if (cable_cut_scene) {
        switch (msg) {
        case MSG_DELETE:
            cv = &players[sv->player].craft;
            craft_StopEffects(cv);
            gsys_free(cv->shadow);
            object_FreeInstance(cv->inst);
            weapons2_Free();
            trails_Free(0);
            towcable_Free();
            break;
        case MSG_UPDATE: {
            float *dt = data;
            obj_common point;

            cv = &players[sv->player].craft;
            object_GetPoint(cv->inst, "scnd", 0, &point, NULL, 0);
            towcable_Update(&point.pos, sv->points, *dt);
            trails_Update(0, *dt);
            break;
        }
        case MSG_AI_EVENT: {
            AI_EVENT_MSG *event = data;

            if (event->Type == AI_EVENT_TOW_DONE) {
                towcable_EndCable(event->Kind.Tow.CableID);
            }
            break;
        }
        case MSG_DRAW: {
            DRAW_MSG *draw = data;

            cv = &players[sv->player].craft;
            object_FreeBoundSphereSlot(cv->inst);
            towcable_Draw(draw);
            break;
        }
        }
        return 1;
    }

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        sv = gsys_malloc(sizeof(SPEEDER_VARS), 0);
        obj->data = sv;
        speeder_vars = sv;
        if (sv == NULL) {
            _assert("sv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 911);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("snowspeeder");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\speeder.c", 920);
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
        speeder_InitVars(sv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        towcable_Init();
        trails_Init(cv, 0, &speeder_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.125f, 0.125f, SHADOW_TYPE_SPEEDER);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[sv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        speeder_InitVars(sv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[sv->player].craft;
        pc_cifr_LoadCraftEffects(-1);
        craft_StopEffects(cv);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        towcable_Free();
        break;
    case MSG_UPDATE: {
        float *dt = data;

        speeder_Update(sv, *dt);
        speeder_UpdateWeapons(sv, *dt);
        break;
    }
    case MSG_AI_EVENT: {
        AI_EVENT_MSG *event = data;

        if (event->Type == AI_EVENT_TOW_DONE) {
            towcable_EndCable(event->Kind.Tow.CableID);
        }
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[sv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[sv->player].craft;
        object_FreeBoundSphereSlot(cv->inst);
        if (!(cv->flags & PLAYER_CRAFT_HIDDEN)) {
            if (viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT) {
                object_DrawInstance(draw->view, cv->inst, &cv->common.pos, 1.0f);
                if (!(cv->flags & PLAYER_CRAFT_NO_SHADOW)) {
                    shadows_Draw(draw->lists[1], draw->view, &cv->common, cv->shadow);
                }
            }
            weapons2_Draw(0, draw, &cv->common);
            towcable_Draw(draw);
        }
        break;
    }
    }
    return 1;
}

/* Tells the AT-AT that the snowspeeder is towing that the tow is over. Nothing happens when the player flies
   another craft or tows nothing. The cable and the snowspeeder's own variables stay as they are. */
void __cdecl speeder_EndTow(void)
{
    AI_EVENT_MSG event;

    if (add_craft_GetPlayerCraft(0) == CRAFT_SPEEDER && speeder_vars->harpoon_out != 0 && speeder_vars->towing != 0) {
        event.Type = AI_EVENT_TOW_END;
        message_Send(speeder_vars->tow_target, MSG_AI_EVENT, &event);
    }
}
