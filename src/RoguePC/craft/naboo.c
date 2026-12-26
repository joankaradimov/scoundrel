#include "rs3d_decls.h"

/* naboo.c: the player's Naboo starfighter: its flight, its weapons, its two flaps and its object handler.
   Its two lasers fire in turn or together by the fire mode, and their shots are turned toward the target
   found ahead, more so in the cockpit view. Without the relative control option, the roll control lets the
   craft bank farther and takes a little of its speed. */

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

#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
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
#ifndef SHADOW_TYPE_NABOO
#define SHADOW_TYPE_NABOO 8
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

#ifndef FX_NABOO_LASER
#define FX_NABOO_LASER 113
#endif

/* force-feedback effects */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9
#endif

#ifndef NABOO_MIN_SPEED
#define NABOO_MIN_SPEED 1.6875f
#endif
#ifndef NABOO_MID_SPEED
#define NABOO_MID_SPEED 3.0f /* the speed it starts with, and the throttle's in the dead zone */
#endif
#ifndef NABOO_MAX_SPEED
#define NABOO_MAX_SPEED 6.0f
#endif
#ifndef NABOO_SPEED_STEP
#define NABOO_SPEED_STEP 0.3f /* the change of the target speed in 1/30 second: down by the brakes and by the roll control, up back to the mid speed */
#endif
#ifndef NABOO_CAM_DIST
#define NABOO_CAM_DIST 0.375f /* the chase camera's distance, and the step the controls change it by */
#endif
#ifndef NABOO_SHOT_SPEED
#define NABOO_SHOT_SPEED 15.0f
#endif
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below the one nearest to 180 / pi */
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as a Naboo starfighter,
   and finds the model's two flaps; the craft's inst and player have to be set. flags become the craft's:
   PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for one that is put back, whose node has to
   be set too. */
void __cdecl naboo_InitVars(NABOO_VARS *nv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    nv->player = player;
    cv->type = CRAFT_NABOO;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 150);
    cv->max_health = cv->health;
    cv->speed = NABOO_MID_SPEED;
    cv->target_speed = NABOO_MID_SPEED;
    cv->accel = 0.1f;
    cv->decel = 0.1f;
    cv->stick_gain = 1.6f;
    cv->bank_gain = 3.0f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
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
    controller_SetHoldTime(nv->player, KEYFN_THRUST, 0);
    nv->fire_side = 0;
    nv->target = NODE_NIL;

    nv->flap_l_tn = object_FindTNode(cv->inst, "f_trns_l", &nv->flap_l_node);
    if (nv->flap_l_tn == NULL) {
        _assert("nv->flap_l_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\naboo.c", 156);
    }
    nv->flap_r_tn = object_FindTNode(cv->inst, "f_trns_r", &nv->flap_r_node);
    if (nv->flap_r_tn == NULL) {
        _assert("nv->flap_r_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\naboo.c", 158);
    }
    throttle_SetConstants(NABOO_MIN_SPEED, NABOO_MID_SPEED, NABOO_MAX_SPEED, NABOO_CAM_DIST, NABOO_SPEED_STEP,
                          NABOO_SPEED_STEP, cv);
}

/* Flies the Naboo starfighter on by dt seconds. While it is alive the throttle axis, the brakes, the roll
   control and the thrust control set its target speed and speed, up to NABOO_MAX_SPEED. Unless OPTION_CTRL_REL
   is set, the roll control also lets it bank up to 85 degrees instead of 60. Like the brakes it then takes
   NABOO_SPEED_STEP off the target speed in 1/30 second, but the throttle, which only the brakes and the thrust
   control leave out, makes up for that in the next one. In any case craft_Update then moves the craft, the
   chase cameras are updated, and the two flaps turn with the steering, in opposite directions. */
void __cdecl naboo_Update(NABOO_VARS *nv, float dt)
{
    player_craft *cv = &players[nv->player].craft;
    float target_speed;
    float cam_dist;
    float thrust_time;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;
    float speed_scale;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        cam_dist = NABOO_CAM_DIST;
        if (!controller_IsPressed(nv->player, KEYFN_BRAKES) && !controller_IsPressed(nv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(nv->player, KEYFN_BRAKES) && !controller_IsPressed(nv->player, KEYFN_THRUST)) {
            target_speed -= NABOO_SPEED_STEP * frames;
            cam_dist -= NABOO_CAM_DIST;
        }
        if (controller_IsPressed(nv->player, KEYFN_ROLL) && !(current_game.Options[nv->player] & OPTION_CTRL_REL)) {
            cv->max_bank = 85.0f;
            target_speed -= NABOO_SPEED_STEP * frames;
            cam_dist -= NABOO_CAM_DIST;
        } else {
            cv->max_bank = 60.0f;
        }
        if (target_speed < NABOO_MIN_SPEED) {
            target_speed = NABOO_MIN_SPEED;
        }

        target_speed += controller_GetHoldTime(nv->player, KEYFN_THRUST) / 1.0f * NABOO_SPEED_STEP * frames;
        /* note: nothing reads thrust_time; the line above takes the hold time without this limit */
        thrust_time = controller_GetHoldTime(nv->player, KEYFN_THRUST) / 1.0f;
        if (thrust_time > 1.0f) {
            thrust_time = 1.0f;
        }

        /* with the throttle axis centered and neither control held, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(nv->player, KEYFN_BRAKES) && !controller_IsPressed(nv->player, KEYFN_THRUST) &&
            cv->speed < NABOO_MID_SPEED) {
            target_speed += NABOO_SPEED_STEP * frames;
            if (target_speed > NABOO_MID_SPEED) {
                target_speed = NABOO_MID_SPEED;
            }
        }
        if (target_speed > NABOO_MAX_SPEED) {
            target_speed = NABOO_MAX_SPEED;
        }
        /* note: cam_dist is set anew below, so nothing comes of these limits nor of the changes above */
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= NABOO_MAX_SPEED) {
            cam_dist = 0.0f;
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
    speed_scale = (cv->speed - NABOO_MIN_SPEED) / (NABOO_MAX_SPEED - NABOO_MIN_SPEED) + 1.0f;
    cam_dist = NABOO_CAM_DIST;
    camera_UpdateChase(nv->player, cam_dist, NABOO_CAM_DIST, &players[nv->player].craft.matrix, speed_scale, dt);
    naboo_RotateTNodeX(nv->flap_l_tn, nv->flap_l_node, axis_values[cv->player][AXISFN_TURN] * 45.0f);
    naboo_RotateTNodeX(nv->flap_r_tn, nv->flap_r_node, axis_values[cv->player][AXISFN_TURN] * -45.0f);
}

/* Sets the matrix of an instance's node tn from its template node, turned by angle degrees about X. Unlike
   awing_RotateTNodeX it turns the part before the template's own rotation, so about the part's own X axis. */
void __cdecl naboo_RotateTNodeX(hal_node *tn, hob_tnode *node, float angle)
{
    hal_matrix *m = &tn->matrix;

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

/* Fires one laser shot from the model's point "a_b" 0 for an even gun and 1 for an odd one, with its force
   feedback but without its sound, and stores where it starts in pos, unless that is NULL. In the cockpit view
   the start is moved by naboo_cockpit_gun_offsets. While nv has a target, the shot is turned towards nv->aim,
   by 0.8 of the angle to it in the cockpit view and by 0.4 of it in the others. */
void __cdecl naboo_FireLaser(NABOO_VARS *nv, uint gun, hal_vec3 *pos)
{
    player_craft *cv = &players[nv->player].craft;
    obj_common point;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_quat rot;
    float angle;

    object_GetPoint(cv->inst, "a_b", gun & 1, &point, NULL, 0);
    if (viewports[nv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &naboo_cockpit_gun_offsets[gun & 1], cv);
    }
    if (nv->target != NODE_NIL) {
        dir.x = nv->aim.x - point.pos.x;
        dir.y = nv->aim.y - point.pos.y;
        dir.z = nv->aim.z - point.pos.z;
        hal_vec_Normalize(&dir);
        angle = hal_Acos(hal_vec_Dot(&point.dir, &dir)) * RAD_TO_DEG;
        hal_vec_Cross(&axis, &point.dir, &dir);
        if (viewports[nv->player].cam->mode != CAMERA_MODE_COCKPIT) {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.4f);
        } else {
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle * 0.8f);
        }
        dir = point.dir;
        hal_quat_RotateVector(&rot, &dir, &point.dir);
        dir = point.down;
        hal_quat_RotateVector(&rot, &dir, &point.down);
    }
    /* weapon type 2 is a laser */
    weapons_Fire(2, cv->obj_id, &point, &naboo_shot_scale, 1, NABOO_SHOT_SPEED, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    if (pos != NULL) {
        *pos = point.pos;
    }
}

/* Runs the Naboo starfighter's weapons and trails for dt seconds. While it is alive it fires the lasers, one
   after the other or both at once by the fire mode, and the secondary weapon, and the fire mode control
   changes the mode. In any case it looks for a target ahead for the lasers and keeps its id in nv->target,
   NODE_NIL for none, and the place to aim at in nv->aim, both for the next update's shots. */
void __cdecl naboo_UpdateWeapons(NABOO_VARS *nv, float dt)
{
    player_craft *cv = &players[nv->player].craft;
    ushort target;
    hal_vec3 muzzle;
    float range;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(nv->player, KEYFN_FIRE_MAIN)) {
            if (players[nv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                naboo_FireLaser(nv, cv->gun, NULL);
                naboo_FireLaser(nv, cv->gun + 1, NULL);
                /* one sound for the two shots, at the craft */
                sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_NABOO_LASER, 90, 40);
            } else {
                cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                naboo_FireLaser(nv, cv->gun, &muzzle);
                cv->gun ^= 1;
                sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_NABOO_LASER, 90, 40);
            }
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(nv->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, nv->fire_side, target);
            nv->fire_side ^= 1;
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (controller_IsPressed(nv->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode ^= 1;
            cv->gun = 0;
        }
    }

    /* note: the range is the same in the cockpit view and in the others */
    if (viewports[nv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        range = 8.0f;
    } else {
        range = 8.0f;
    }
    /* within about 7 degrees of straight ahead */
    target = awing_FindTargetAnySide(&cv->common, &nv->aim, nv->target, range, 0.992f, NABOO_SHOT_SPEED);
    if (target != NODE_NIL) {
        nv->target = target;
    } else {
        nv->target = NODE_NIL;
    }
    trails_Update(0, dt);
}

/* Object handler of the player's Naboo starfighter; it returns 1 for every message. With
   GAME_LOOP_FREEZE_PLAYER set it takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, trails and shadow, and creates the objects of its engine sound and
   its effects.
   MSG_RESTART: puts the craft back at a start, respawning.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows;
   nothing while the craft is hidden. */
int __cdecl naboo_Handler(message_obj *obj, ushort msg, void *data)
{
    NABOO_VARS *nv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        nv = gsys_malloc(sizeof(NABOO_VARS), 0);
        obj->data = nv;
        if (nv == NULL) {
            _assert("nv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\naboo.c", 524);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("koelsch");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\naboo.c", 533);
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
        naboo_InitVars(nv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &naboo_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.15f, 0.25f, SHADOW_TYPE_NABOO);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[nv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        naboo_InitVars(nv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[nv->player].craft;
        craft_StopEffects(cv);
        pc_cifr_LoadCraftEffects(-1);
        weapons2_Free();
        trails_Free(0);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        naboo_Update(nv, *dt);
        naboo_UpdateWeapons(nv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[nv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[nv->player].craft;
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
