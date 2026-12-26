#include "rs3d_decls.h"

/* vwing.c: the V-wing as the player's craft: its handler for the messages the game sends it, its flight and
   its weapons. Its special key starts a boost: six seconds at VWING_BOOST_SPEED, then six more at no more
   than its mid speed, and in all twelve the throttle, the brakes and the thrust key do not change the speed.
   Its two laser guns heat up when they are fired together, not when they take turns; once overheated they
   stop in either mode until they have cooled down and the fire button has been let go. The two flaps of the
   model turn with the steering. */

/* Messages an object handler gets, with what data points to. */
#ifndef MSG_NEW
#define MSG_NEW 1 /* what the creator passed */
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* DRAW_MSG */
#endif
#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* DAMAGE_MSG */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12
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

/* Indexes into group_ids. */
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

#ifndef CRAFT_VWING
#define CRAFT_VWING 3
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

/* player_craft.fire_mode: both guns at once; with 0 they take turns. The V-wing's guns then have a
   quarter of the delay between shots, and heat up. */
#ifndef FIRE_MODE_LINKED
#define FIRE_MODE_LINKED 1
#endif

/* game_loop_flags: the craft's handler takes MSG_DELETE only. */
#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4
#endif

/* Bits of current_game.Cheats[0]. */
#ifndef CHEAT_CAR
#define CHEAT_CAR 0x2 /* the car (pl_crafts/rmobil) in the V-wing's place */
#endif
#ifndef CHEAT_LOW_HEALTH
#define CHEAT_LOW_HEALTH 0x40 /* the player's craft has a health of 40 */
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

/* Bits of hob_tnode.flags: which of the node's members count. */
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

#ifndef SHADOW_TYPE_VWING
#define SHADOW_TYPE_VWING 1
#endif
#ifndef SHADOW_TYPE_VEHICLE
#define SHADOW_TYPE_VEHICLE 11 /* the shadow of the car, of trains, a convoy vehicle and the AT-AT */
#endif

#ifndef WEAPON_LASER
#define WEAPON_LASER 0
#endif

#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 2
#endif
#ifndef FX_BOOST
#define FX_BOOST 37 /* the start of the V-wing's boost; the X-wing's closing wings play it too */
#endif

/* Force-feedback effects; their names in pc_cifr_effect_names. */
#ifndef EFFECT_START_SPECIAL_V
#define EFFECT_START_SPECIAL_V 6 /* "StartSpecial_V" */
#endif
#ifndef EFFECT_END_SPECIAL_V
#define EFFECT_END_SPECIAL_V 7 /* "EndSpecial_V" */
#endif
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8 /* "PrimaryWeapon" */
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9 /* "SecondaryWeapon" */
#endif
#ifndef EFFECT_AXIS_Y
#define EFFECT_AXIS_Y 0x2
#endif

#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x0008 /* queued only while the queue is empty */
#endif

/* game_state.Level: "16: Calamari" in the list of the level names, which counts from 1 */
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
/* A clip id that is another one in the level Calamari. */
#ifndef SPEECH_BY_LEVEL
#define SPEECH_BY_LEVEL(id, calamari_id) (current_game.Level == LEVEL_CALAMARI ? (calamari_id) : (id))
#endif
/* The V-wing's clips, named for when they are played. */
#ifndef SPEECH_VWING_BOOST
#define SPEECH_VWING_BOOST SPEECH_BY_LEVEL(SPEECH_LU00R42, SPEECH_WE00R55) /* the boost starts */
#endif
#ifndef SPEECH_VWING_LINKED
#define SPEECH_VWING_LINKED SPEECH_BY_LEVEL(SPEECH_LU00R43, SPEECH_WE00R56) /* the fire mode becomes FIRE_MODE_LINKED */
#endif
#ifndef SPEECH_VWING_STILL_HOT
#define SPEECH_VWING_STILL_HOT SPEECH_BY_LEVEL(SPEECH_LU00R44, SPEECH_WE00R57) /* the fire button is down on overheated guns in FIRE_MODE_LINKED */
#endif
#ifndef SPEECH_VWING_OVERHEATED_1
#define SPEECH_VWING_OVERHEATED_1 SPEECH_BY_LEVEL(SPEECH_LU00R45, SPEECH_WE00R58) /* the guns have just overheated */
#endif
#ifndef SPEECH_VWING_OVERHEATED_2
#define SPEECH_VWING_OVERHEATED_2 SPEECH_BY_LEVEL(SPEECH_LU00R46, SPEECH_WE00R59) /* right behind it */
#endif
#ifndef SPEECH_VWING_BOOST_BUSY
#define SPEECH_VWING_BOOST_BUSY SPEECH_BY_LEVEL(SPEECH_LU00R47, SPEECH_WE00R60) /* the boost key is down before boost_timer is over */
#endif

#ifndef VWING_MIN_SPEED
#define VWING_MIN_SPEED 2.25f
#endif
#ifndef VWING_MID_SPEED
#define VWING_MID_SPEED 3.0f
#endif
#ifndef VWING_MAX_SPEED
#define VWING_MAX_SPEED 4.5f
#endif
#ifndef VWING_BOOST_SPEED
#define VWING_BOOST_SPEED 6.0f
#endif
#ifndef VWING_BRAKE_STEP
#define VWING_BRAKE_STEP 1.0f /* what the brakes take in 1/30 second, and what a slow craft gets back */
#endif
#ifndef VWING_THRUST_STEP
#define VWING_THRUST_STEP 0.45f
#endif
#ifndef VWING_DIST_STEP
#define VWING_DIST_STEP 0.375f
#endif
#ifndef VWING_CAMERA_DIST
#define VWING_CAMERA_DIST 0.375f
#endif

/* Seconds: what boost_timer starts with, and what is left of it when the boost itself ends. */
#ifndef BOOST_TIME
#define BOOST_TIME 12.0f
#endif
#ifndef BOOST_RECOVERY_TIME
#define BOOST_RECOVERY_TIME 6.0f
#endif

#ifndef VWING_SHOT_SPEED
#define VWING_SHOT_SPEED 12.5f
#endif
#ifndef VWING_DEG_PER_RAD
#define VWING_DEG_PER_RAD 57.295776f
#endif

/* VWING_VARS.heat: above the first the guns overheat, and they fire again once it is below the second. */
#ifndef GUN_HEAT_MAX
#define GUN_HEAT_MAX 100.0f
#endif
#ifndef GUN_HEAT_READY
#define GUN_HEAT_READY 30.0f
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_LU00R42
#define SPEECH_LU00R42 299
#endif
#ifndef SPEECH_LU00R43
#define SPEECH_LU00R43 300
#endif
#ifndef SPEECH_LU00R44
#define SPEECH_LU00R44 301
#endif
#ifndef SPEECH_LU00R45
#define SPEECH_LU00R45 302
#endif
#ifndef SPEECH_LU00R46
#define SPEECH_LU00R46 303
#endif
#ifndef SPEECH_LU00R47
#define SPEECH_LU00R47 304
#endif
#ifndef SPEECH_WE00R55
#define SPEECH_WE00R55 527
#endif
#ifndef SPEECH_WE00R56
#define SPEECH_WE00R56 528
#endif
#ifndef SPEECH_WE00R57
#define SPEECH_WE00R57 529
#endif
#ifndef SPEECH_WE00R58
#define SPEECH_WE00R58 530
#endif
#ifndef SPEECH_WE00R59
#define SPEECH_WE00R59 531
#endif
#ifndef SPEECH_WE00R60
#define SPEECH_WE00R60 532
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as a V-wing, with cool
   guns and no boost running, and finds the model's flaps; the craft's inst and player have to be set. flags
   become the craft's: PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for one that is put back. */
void __cdecl vwing_InitVars(VWING_VARS *vv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    vv->player = player;
    cv->type = CRAFT_VWING;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 150);
    cv->max_health = cv->health;
    cv->speed = VWING_MID_SPEED;
    cv->target_speed = VWING_MID_SPEED;
    cv->accel = 0.15f;
    cv->decel = 0.33333334f;
    cv->stick_gain = 1.6f;
    cv->bank_gain = 1.5f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 20.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
    cv->pitch_rate = -45.0f;
    cv->heading_rate = 50.0f;
    cv->max_bank = 45.0f;
    cv->max_pitch = 75.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 1.75f;
    cv->hit_roll_kick = 20.0f;
    cv->hit_roll_decay = 10.0f;
    cv->field_0x144 = 60.0f;
    cv->hit_pitch_kick = 10.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 50.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.25f;
    cv->pitch_dead_zone = 0.25f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    cv->fire_timer = 0.0f;
    cv->fire_delay = 0.2f;
    cv->linked_fire_delay = 0.05f;
    vv->heat = 0.0f;
    vv->overheated = 0;
    vv->wait_release = 0;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.2f;
    cv->boost_timer = 0.0f;

    vv->flap_l_tn = object_FindTNode(cv->inst, "f_trns_l", &vv->flap_l_node);
    if (vv->flap_l_tn == NULL) {
        _assert("vv->flap_l_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\vwing.c", 147);
    }
    vv->flap_r_tn = object_FindTNode(cv->inst, "f_trns_r", &vv->flap_r_node);
    if (vv->flap_r_tn == NULL) {
        _assert("vv->flap_r_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\vwing.c", 149);
    }

    vv->target = NODE_NIL;
    throttle_SetConstants(VWING_MIN_SPEED, VWING_MID_SPEED, VWING_MAX_SPEED, VWING_DIST_STEP, VWING_BRAKE_STEP,
                          VWING_THRUST_STEP, cv);
}

/* Flies the V-wing on by dt seconds. While it is alive the throttle, the brakes and the thrust key set its
   target speed and speed, and the thrust key, or the throttle above its mid speed without the brakes,
   switches the mode trails on; the brakes let it turn faster. KEYFN_SPECIAL starts the boost, with its sound,
   force feedback and trails, and the first time with a remark: for 6 seconds the craft flies at VWING_BOOST_SPEED,
   then for another 6 at VWING_MID_SPEED at most. In these 12 seconds the throttle, the brakes and the thrust key do not change
   the speed, the craft turns more slowly, and the key brings a remark at most.
   In any case craft_Update then moves the craft, the chase cameras are set up, and the two flaps turn with
   the steering, in opposite directions. */
void __cdecl vwing_Update(VWING_VARS *vv, float dt)
{
    player_craft *cv = &players[vv->player].craft;
    float cam_dist = VWING_CAMERA_DIST;
    bool banked = false;
    float target_speed;
    float speed_scale;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;
    hal_vec3 right;
    hal_vec3 up;
    hal_vec3 vec;
    hal_vec3 snd_pos;
    hal_matrix *mtx;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        if (!controller_IsPressed(vv->player, KEYFN_BRAKES) && !controller_IsPressed(vv->player, KEYFN_THRUST) &&
            cv->boost_timer == 0.0) {
            throttle_Update(&target_speed, &cam_dist, (bool)(int)vwing_boost_brake, dt);
            vwing_boost_brake = 0.0f;
        }

        /* note: nothing reads whether the craft's x axis points up */
        right.x = players[cv->player].craft.matrix.rot[0];
        right.y = players[cv->player].craft.matrix.rot[3];
        right.z = players[cv->player].craft.matrix.rot[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        if (hal_vec_Dot(&right, &up) > 0.0f) {
            banked = true;
        }
        (void)banked;

        if (controller_IsPressed(vv->player, KEYFN_BRAKES) && !controller_IsPressed(vv->player, KEYFN_THRUST) &&
            cv->boost_timer == 0.0f) {
            target_speed -= VWING_BRAKE_STEP * frames;
            cam_dist -= VWING_DIST_STEP;
            cv->heading_rate = 90.0f;
        } else {
            cv->heading_rate = 50.0f;
        }
        if (cv->boost_timer > 0.0f) {
            cv->heading_rate = 30.0f;
        }
        if (target_speed < VWING_MIN_SPEED) {
            target_speed = VWING_MIN_SPEED;
        }
        if (controller_IsPressed(vv->player, KEYFN_THRUST) && !controller_IsPressed(vv->player, KEYFN_BRAKES) &&
            cv->boost_timer == 0.0f) {
            target_speed += VWING_THRUST_STEP * frames;
            cam_dist += VWING_DIST_STEP;
        }

        if (((throttle_GetDirection() > 0 && !controller_IsPressed(vv->player, KEYFN_BRAKES)) ||
             controller_IsPressed(vv->player, KEYFN_THRUST)) &&
            cv->boost_timer == 0.0f) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* the trails without a limit get half a second more */
            trails_SetMode(0, 1, 0.5f);
        }

        /* with the throttle centered and neither key down, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(vv->player, KEYFN_BRAKES) && !controller_IsPressed(vv->player, KEYFN_THRUST) &&
            cv->speed < VWING_MID_SPEED && cv->boost_timer == 0.0f) {
            target_speed += VWING_BRAKE_STEP * frames;
            if (target_speed > VWING_MID_SPEED) {
                target_speed = VWING_MID_SPEED;
            }
        }
        if (target_speed > VWING_MAX_SPEED) {
            target_speed = VWING_MAX_SPEED;
        }

        if (cv->boost_timer > 0.0f) {
            if (cv->boost_timer > BOOST_RECOVERY_TIME) {
                target_speed = VWING_BOOST_SPEED;
            } else if (target_speed > VWING_MID_SPEED) {
                target_speed = VWING_MID_SPEED;
                pc_cifr_PlayEffect(EFFECT_END_SPECIAL_V, -1, -1, -1, EFFECT_AXIS_Y);
                /* for the next call of throttle_Update, which comes after boost_timer is over */
                vwing_boost_brake = 1.0f;
            }
            cv->boost_timer -= dt;
            if (cv->boost_timer < 0.0f) {
                cv->boost_timer = 0.0f;
            }
            if (controller_IsPressed(vv->player, KEYFN_SPECIAL)) {
                craft_PlaySpeechOnce(SPEECH_VWING_BOOST_BUSY, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
            }
        } else if (controller_IsPressed(vv->player, KEYFN_SPECIAL)) {
            cv->boost_timer = BOOST_TIME;

            /* note: the same sound is started twice, both times 1 behind the craft */
            mtx = &players[vv->player].craft.matrix;
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = -1.0f;
            hal_mtx_TransformPoint(mtx, &vec, &snd_pos);
            vec.x = mtx->rot[2];
            vec.y = mtx->rot[5];
            vec.z = mtx->rot[8];
            sndAddEmitter(NULL, &snd_pos.x, &vec.x, 20.0f, 0.0f, 0, FX_BOOST, 120, 0);
            mtx = &players[vv->player].craft.matrix;
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = -1.0f;
            hal_mtx_TransformPoint(mtx, &vec, &snd_pos);
            vec.x = mtx->rot[2];
            vec.y = mtx->rot[5];
            vec.z = mtx->rot[8];
            sndAddEmitter(NULL, &snd_pos.x, &vec.x, 20.0f, 0.0f, 0, FX_BOOST, 120, 0);

            craft_PlaySpeechOnce(SPEECH_VWING_BOOST, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
            pc_cifr_PlayEffect(EFFECT_START_SPECIAL_V, -1, -1, -1, EFFECT_AXIS_Y);
            trails_SetMode(0, 2, 10.799999f);
        }
        throttle_UpdateFeedback(target_speed, cv->speed, 1.0f, cv->boost_timer == 0.0,
                                target_speed == VWING_BOOST_SPEED);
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
    /* note: this drops the distance that the throttle, the brakes and the thrust have set above */
    cam_dist = VWING_CAMERA_DIST;
    if (cv->speed > 2.8125f) {
        speed_scale = cv->speed / 2.0f;
    } else {
        speed_scale = 1.0f;
    }
    /* note: and this the scale by the speed */
    speed_scale = 1.0f;
    camera_UpdateChase(vv->player, cam_dist, VWING_CAMERA_DIST, &players[vv->player].craft.matrix, speed_scale, dt);

    vwing_RotateTNodeX(vv->flap_l_tn, vv->flap_l_node, axis_values[cv->player][AXISFN_TURN] * 45.0f);
    vwing_RotateTNodeX(vv->flap_r_tn, vv->flap_r_node, axis_values[cv->player][AXISFN_TURN] * -45.0f);
}

/* Rebuilds the matrix of tn, an instance's node, from its template node with a further rotation of angle
   degrees about the x axis: after the template's own scale and rotation, and about its pivot where it has
   one. */
void __cdecl vwing_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle)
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

/* Fires one laser shot, from point 0 of the model's "a_b" points for an even gun and point 1 for an odd one,
   with its force feedback but without its sound, and stores where it starts in pos. light false fires it
   without a light. In the cockpit view the start is moved by vwing_cockpit_gun_offsets. In the mode
   FIRE_MODE_LINKED it is also moved by 0.015 to the side that roll, in degrees about the point's
   direction, gives. With a target in vv the shot is turned towards vv->aim by a part of the angle to it: in the
   cockpit view 0.8 of it, or 0.6 in FIRE_MODE_LINKED, in the other views 0.4, or nothing in
   FIRE_MODE_LINKED. */
void __cdecl vwing_FireLaser(VWING_VARS *vv, uint gun, float roll, bool light, hal_vec3 *pos)
{
    player_craft *cv = &players[vv->player].craft;
    obj_common point;
    hal_vec3 side;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_quat rot;
    float angle;

    object_GetPoint(cv->inst, "a_b", gun & 1, &point, NULL, 0);
    if (viewports[vv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &vwing_cockpit_gun_offsets[gun & 1], cv);
    }
    if (players[vv->player].craft.fire_mode == FIRE_MODE_LINKED) {
        hal_quat_SetAxisAngle(&rot, &point.dir, roll);
        hal_quat_RotateVector(&rot, &point.down, &side);
        point.pos.x += side.x * 0.015f;
        point.pos.y += side.y * 0.015f;
        point.pos.z += side.z * 0.015f;
        if (viewports[vv->player].cam->mode != CAMERA_MODE_COCKPIT) {
            goto fire;
        }
    }
    if (vv->target != NODE_NIL) {
        dir.x = vv->aim.x - point.pos.x;
        dir.y = vv->aim.y - point.pos.y;
        dir.z = vv->aim.z - point.pos.z;
        hal_vec_Normalize(&dir);
        angle = hal_Acos(hal_vec_Dot(&point.dir, &dir)) * VWING_DEG_PER_RAD;
        hal_vec_Cross(&axis, &point.dir, &dir);
        if (viewports[vv->player].cam->mode != CAMERA_MODE_COCKPIT) {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.4f);
        } else if (players[vv->player].craft.fire_mode != FIRE_MODE_LINKED) {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.8f);
        } else {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.6f);
        }
        dir = point.dir;
        hal_quat_RotateVector(&rot, &dir, &point.dir);
        dir = point.down;
        hal_quat_RotateVector(&rot, &dir, &point.down);
    }

fire:
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &vwing_shot_scale, light, VWING_SHOT_SPEED, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    *pos = point.pos;
}

/* Runs the V-wing's weapons and trails for dt seconds. While it is alive, and once the time since the last
   laser shot is over, it fires the lasers, one after the other or both at once by the fire mode, and
   the secondary weapon, and the fire mode key changes the mode. Firing both heats the guns up. When
   they overheat they stop, in both modes, until they have cooled down to GUN_HEAT_READY and the button has
   been up; they cool while it is up, or while it is down on guns that are too hot.
   In any case it looks for a target ahead and keeps its id in vv->target, NODE_NIL for none, and the point
   to aim at in vv->aim. */
void __cdecl vwing_UpdateWeapons(VWING_VARS *vv, float dt)
{
    player_craft *cv = &players[vv->player].craft;
    ushort target;
    hal_vec3 muzzle;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else {
            if (controller_IsPressed(vv->player, KEYFN_FIRE_MAIN)) {
                if (players[vv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                    if (vv->heat < GUN_HEAT_READY || !vv->overheated) {
                        vv->overheated = 0;
                        if (!vv->wait_release) {
                            cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                            /* one shot in six has a light */
                            vwing_FireLaser(vv, 0, vv->gun_roll, vv->shot_count % 6 == 0, &muzzle);
                            vv->shot_count++;
                            vwing_FireLaser(vv, 1, -vv->gun_roll, vv->shot_count % 6 == 0, &muzzle);
                            vv->shot_count++;
                            vv->gun_roll += 800.0f * (dt + frame_time_Rest(dt));
                            if (vv->gun_roll > 360.0f) {
                                vv->gun_roll -= 360.0f;
                            }
                            /* by the frame of the shot, or 1/30 second if it is shorter. In the original by the frame
                               alone, so that at a high rate the guns hardly ever overheated */
                            vv->heat += 100.0f * (dt + frame_time_Rest(dt));
                            if (vv->heat > GUN_HEAT_MAX) {
                                vv->overheated = 1;
                                craft_PlaySpeechOnce(SPEECH_VWING_OVERHEATED_1, SPEECH_SUBTITLE);
                                craft_PlaySpeechOnce(SPEECH_VWING_OVERHEATED_2, SPEECH_SUBTITLE);
                            }
                            /* one sound for both, from where the second shot starts */
                            sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
                        }
                    } else {
                        vwing_CoolLasers(vv, dt);
                        vv->wait_release = 1;
                        craft_PlaySpeechOnce(SPEECH_VWING_STILL_HOT, SPEECH_SUBTITLE);
                    }
                } else {
                    if (vv->heat < GUN_HEAT_READY || !vv->overheated) {
                        vv->overheated = 0;
                        if (!vv->wait_release) {
                            cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                            vwing_FireLaser(vv, cv->gun, 0.0f, true, &muzzle);
                            cv->gun ^= 1;
                            sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
                        }
                    } else {
                        vwing_CoolLasers(vv, dt);
                        vv->wait_release = 1;
                    }
                }
            } else {
                vwing_CoolLasers(vv, dt);
                vv->wait_release = 0;
            }

            /* note: target stays unset here unless a homing weapon fires with a lock */
            if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                    (uchar)controller_IsPressed(vv->player, KEYFN_FIRE_SECONDARY), &target,
                                    cv->obj_id)) {
                weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, cv->gun, target);
                pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
            }
            if (controller_IsPressed(vv->player, KEYFN_FIRE_MODE)) {
                cv->fire_mode ^= 1;
                cv->gun = 0;
                vv->gun_roll = 0.0f;
                vv->shot_count = 0;
                if (players[vv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                    craft_PlaySpeech(SPEECH_VWING_LINKED, SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
                }
            }
        }
    }

    /* within about 9 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &vv->aim, vv->target, 10.0f, 0.987f, VWING_SHOT_SPEED);
    if (target != NODE_NIL) {
        vv->target = target;
    } else {
        vv->target = NODE_NIL;
    }
    trails_Update(0, dt);
}

/* Cools the guns for dt seconds: their heat falls by 20 a second, down to 0. */
void __cdecl vwing_CoolLasers(VWING_VARS *vv, float dt)
{
    if (vv->heat > 0.0f) {
        vv->heat -= dt * 20.0f;
        if (vv->heat < 0.0f) {
            vv->heat = 0.0f;
        }
    }
}

/* Object handler of the player's V-wing; it returns 1 for every message. With GAME_LOOP_FREEZE_PLAYER set it
   takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, trails and shadow, and creates the objects of its engine sound and
   its effects.
   MSG_RESTART: puts the craft back at a start, respawning.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows;
   nothing while the craft is hidden. With CHEAT_CAR each draw scales the matrix of the model's root part by
   1.4 in place; craft_UpdateMatrix sets the matrix again as the craft moves. */
int __cdecl vwing_Handler(message_obj *obj, ushort msg, void *data)
{
    VWING_VARS *vv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        vv = gsys_malloc(sizeof(VWING_VARS), 0);
        obj->data = vv;
        if (vv == NULL) {
            _assert("vv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\vwing.c", 674);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("vwing");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\vwing.c", 683);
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
        vwing_InitVars(vv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &vwing_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = (current_game.Cheats[0] & CHEAT_CAR) ? shadows_Create(0.13f, 0.26f, SHADOW_TYPE_VEHICLE)
                                                          : shadows_Create(0.2f, 0.15f, SHADOW_TYPE_VWING);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[vv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        vwing_InitVars(vv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[vv->player].craft;
        pc_cifr_LoadCraftEffects(-1);
        craft_StopEffects(cv);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        vwing_Update(vv, *dt);
        vwing_UpdateWeapons(vv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[vv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;
        hal_matrix scale_mtx;

        cv = &players[vv->player].craft;
        object_FreeBoundSphereSlot(cv->inst);
        if (!(cv->flags & PLAYER_CRAFT_HIDDEN)) {
            if (viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT) {
                if (current_game.Cheats[0] & CHEAT_CAR) {
                    hal_mtx_SetScale(&scale_mtx, 1.4f, 1.4f, 1.4f);
                    hal_mtx_Multiply(&cv->inst->parts[0].matrix, &scale_mtx, &cv->inst->parts[0].matrix);
                }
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
