#include "rs3d_decls.h"

/* ywing.c: the Y-wing as the player's craft: its handler for the messages the game sends it, its flight and
   its weapons. Besides its two lasers and its secondary weapon it has an ion cannon with unlimited ammo, the
   second slot of weapons2.c, which the special key charges and fires. The ion turret of the model turns by
   itself towards a target ahead (ywing_AimGun), and back to straight ahead without one. */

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
#define MSG_RESTART 12 /* to a player's craft; other objects give the number other meanings */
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
#define GROUP_PLAYER 1 /* index into group_ids, as is the next */
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef SHADOW_TYPE_YWING
#define SHADOW_TYPE_YWING 3
#endif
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
#ifndef FIRE_MODE_LINKED
#define FIRE_MODE_LINKED 1 /* both lasers at once; with 0 they take turns */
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
#ifndef SCND_ION_CANNON
#define SCND_ION_CANNON 1
#endif
#ifndef UNLIMITED_AMMO
#define UNLIMITED_AMMO 255
#endif
#ifndef FX_CRAFT_LASER
#define FX_CRAFT_LASER 2
#endif
#ifndef EFFECT_SPECIAL_Y
#define EFFECT_SPECIAL_Y 5 /* "Special_Y" */
#endif
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8 /* "PrimaryWeapon" */
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9 /* "SecondaryWeapon" */
#endif

#ifndef YWING_MIN_SPEED
#define YWING_MIN_SPEED 1.6875f
#endif
#ifndef YWING_MID_SPEED
#define YWING_MID_SPEED 2.25f
#endif
#ifndef YWING_MAX_SPEED
#define YWING_MAX_SPEED 3.375f
#endif
#ifndef YWING_BRAKE_STEP
#define YWING_BRAKE_STEP 0.1125f /* what the brakes take off the target speed in 1/30 second */
#endif
#ifndef YWING_THRUST_STEP
#define YWING_THRUST_STEP 0.075f /* what the thrust key adds to it in 1/30 second */
#endif
#ifndef YWING_DIST_STEP
#define YWING_DIST_STEP 0.375f
#endif
#ifndef YWING_CAMERA_DIST
#define YWING_CAMERA_DIST 0.28125f
#endif
#ifndef TURRET_YAW_RATE
#define TURRET_YAW_RATE 15.0f /* degrees a second */
#endif
#ifndef TURRET_MAX_PITCH
#define TURRET_MAX_PITCH 22.5f /* degrees */
#endif
#ifndef COCKPIT_TILT_TIME
#define COCKPIT_TILT_TIME 2.0f /* seconds */
#endif
#ifndef YWING_DEG_PER_RAD
#define YWING_DEG_PER_RAD 57.295776f /* the float just below the one nearest to 180 / pi */
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as a Y-wing, and finds
   the model's ion turret; the craft's inst and player have to be set. flags become the craft's:
   PLAYER_CRAFT_ALIVE for a new craft, PLAYER_CRAFT_RESPAWNING for one that is put back. */
void __cdecl ywing_InitVars(YWING_VARS *yv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    yv->player = player;
    cv->type = CRAFT_YWING;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 350);
    cv->max_health = cv->health;
    cv->speed = YWING_MID_SPEED;
    cv->target_speed = YWING_MID_SPEED;
    cv->accel = 0.025f;
    cv->decel = 0.1125f;
    cv->stick_gain = 1.3f;
    cv->bank_gain = 2.0f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -40.0f;
    cv->pitch_rate = -35.0f;
    cv->heading_rate = 60.0f;
    cv->max_bank = 60.0f;
    cv->max_pitch = 180.0f;
    cv->pitch_level_rate = 0.75f;
    cv->roll_level_rate = 2.0f;
    cv->hit_roll_kick = 10.0f;
    cv->hit_roll_decay = 5.0f;
    cv->field_0x144 = 40.0f;
    cv->hit_pitch_kick = 5.0f;
    cv->hit_pitch_decay = 5.0f;
    cv->field_0x154 = 40.0f;
    cv->field_0x11c = 0.0f;
    cv->steer_dead_zone = 0.1f;
    cv->pitch_dead_zone = 0.15f;
    cv->heading_delta = 0.0f;
    cv->pitch_delta = 0.0f;
    cv->roll_delta = 0.0f;
    cv->gun = 0;
    cv->fire_timer = 0.0f;
    cv->fire_delay = 0.25f;
    cv->linked_fire_delay = 0.5f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.25f;

    yv->target = NODE_NIL;
    yv->gun_yaw_target = 0.0f;
    yv->gun_yaw = 0.0f;
    yv->gun_tn = object_FindTNode(cv->inst, "tpgn_trn", &yv->gun_node);
    if (yv->gun_tn == NULL) {
        _assert("yv->gun_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\ywing.c", 139);
    }
    throttle_SetConstants(YWING_MIN_SPEED, YWING_MID_SPEED, YWING_MAX_SPEED, YWING_DIST_STEP, YWING_BRAKE_STEP,
                          YWING_THRUST_STEP, cv);
}

/* Flies the Y-wing on by dt seconds. While it is alive the throttle, the brakes and the thrust key set its
   target speed and speed, and the thrust key, or the throttle above its mid speed without the brakes,
   switches the mode trails on. In any case craft_Update then moves the craft and the chase cameras are set
   up. */
void __cdecl ywing_Update(YWING_VARS *yv, float dt)
{
    player_craft *cv = &players[yv->player].craft;
    float cam_dist = YWING_CAMERA_DIST;
    float target_speed;
    float speed_scale;
    float frames; /* how many thirtieths of a second dt is */
    float accel;
    float decel;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        target_speed = cv->target_speed;
        /* not in the original, which changes the speed by a whole step in each frame, however short that is */
        frames = frame_time_Frames(dt);
        if (!controller_IsPressed(yv->player, KEYFN_BRAKES) && !controller_IsPressed(yv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(yv->player, KEYFN_BRAKES) && !controller_IsPressed(yv->player, KEYFN_THRUST)) {
            target_speed -= YWING_BRAKE_STEP * frames;
            cam_dist -= YWING_DIST_STEP;
        }
        if (target_speed < YWING_MIN_SPEED) {
            target_speed = YWING_MIN_SPEED;
        }
        if (controller_IsPressed(yv->player, KEYFN_THRUST)) {
            target_speed += YWING_THRUST_STEP * frames;
            cam_dist += YWING_DIST_STEP;
        }

        if ((throttle_GetDirection() > 0 && !controller_IsPressed(yv->player, KEYFN_BRAKES)) ||
            controller_IsPressed(yv->player, KEYFN_THRUST)) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* the trails without a limit get half a second more */
            trails_SetMode(0, 1, 0.5f);
        }

        if (target_speed > YWING_MAX_SPEED) {
            target_speed = YWING_MAX_SPEED;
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
    /* note: this drops the distance that the throttle, the brakes and the thrust have set above, and the
       scale worked out from the speed is dropped for 1 at once */
    cam_dist = YWING_CAMERA_DIST;
    speed_scale = (cv->speed - YWING_MIN_SPEED) / 5.0625f + 1.0f;
    speed_scale = 1.0f;
    camera_UpdateChase(yv->player, cam_dist, YWING_CAMERA_DIST, &players[yv->player].craft.matrix, speed_scale, dt);
}

/* Fires one laser shot from the model's point "a" of index 0 for an even gun and 1 for an odd one, with its
   force feedback but without its sound, and stores where it starts in pos. In the cockpit view the start is
   moved by ywing_cockpit_gun_offsets. */
void __cdecl ywing_FireLaser(YWING_VARS *yv, uint gun, hal_vec3 *pos)
{
    player_craft *cv = &players[yv->player].craft;
    obj_common point;

    object_GetPoint(cv->inst, "a", gun & 1, &point, NULL, 0);
    if (viewports[yv->player].cam->mode == CAMERA_MODE_COCKPIT) {
        cockpit_AddLocalOffset(&point.pos, &ywing_cockpit_gun_offsets[gun & 1], cv);
    }
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &ywing_shot_scale, 1, 12.5f, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    *pos = point.pos;
}

/* Turns the ion turret for dt seconds towards the target awing_FindTargetAnySide finds, whose id it keeps in
   yv->target; without one towards straight ahead. It aims at the point ahead of a moving target that the
   function gives. The yaw moves at TURRET_YAW_RATE at most. The pitch is taken at once, in the craft's frame:
   that of an aim point above the gun, up to TURRET_MAX_PITCH, and 0 for one below. */
void __cdecl ywing_AimGun(player_craft *cv, YWING_VARS *yv, float dt)
{
    ushort target;
    hal_vec3 aim_point;
    hal_vec3 gun_pos;
    hal_vec3 dir;
    hal_matrix mtx;
    hal_matrix inv_mtx;
    obj_common point;
    float dir_y;
    float level_len;
    float pitch;

    target = awing_FindTargetAnySide(&cv->common, &aim_point, yv->target, 11.0f, 0.965f, 10.0f);
    if (target != NODE_NIL) {
        yv->target = target;
        obj_common_MakeMatrix(&mtx, &cv->common, 1.0f);
        hal_mtx_Invert(&inv_mtx, &mtx);
        object_GetPoint(cv->inst, "scnd", 0, &point, NULL, 0);
        if (viewports[yv->player].cam->mode == CAMERA_MODE_COCKPIT) {
            cockpit_AddLocalOffset(&point.pos, &ywing_cockpit_scnd_offset, cv);
        }

        /* the direction from the gun to the aim point in the craft's frame, where y points down */
        hal_mtx_TransformPoint(&inv_mtx, &aim_point, &dir);
        hal_mtx_TransformPoint(&inv_mtx, &point.pos, &gun_pos);
        dir.x -= gun_pos.x;
        dir.y -= gun_pos.y;
        dir.z -= gun_pos.z;
        hal_vec_Normalize(&dir);
        dir_y = dir.y;
        dir.y = 0.0f;
        level_len = hal_vec_Normalize(&dir); /* the cosine of the pitch */
        yv->gun_yaw_target = hal_Asin(hal_vec_Dot(&dir, &ywing_x_axis)) * YWING_DEG_PER_RAD;
        if (dir_y < 0.0f) {
            pitch = hal_Acos(level_len) * YWING_DEG_PER_RAD;
            if (pitch > TURRET_MAX_PITCH) {
                pitch = TURRET_MAX_PITCH;
            }
        } else {
            pitch = 0.0f;
        }
    } else {
        yv->gun_yaw_target = 0.0f;
        pitch = 0.0f;
    }

    if (yv->gun_yaw < yv->gun_yaw_target) {
        yv->gun_yaw += TURRET_YAW_RATE * dt;
        if (yv->gun_yaw > yv->gun_yaw_target) {
            yv->gun_yaw = yv->gun_yaw_target;
        }
    } else {
        yv->gun_yaw -= TURRET_YAW_RATE * dt;
        if (yv->gun_yaw < yv->gun_yaw_target) {
            yv->gun_yaw = yv->gun_yaw_target;
        }
    }
    ywing_RotateTNodeXY(yv->gun_tn, yv->gun_node, yv->gun_yaw, pitch);
}

/* Builds the matrix of the part tn from its template node, turned by pitch degrees about X and then by yaw
   degrees about Y, both about the part's pivot where it has one. */
void __cdecl ywing_RotateTNodeXY(hal_node *tn, hob_tnode *node, float yaw, float pitch)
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
    hal_mtx_RotateX(m, pitch);
    hal_mtx_RotateY(m, yaw);
    if ((node->flags & HOB_TNODE_OFFSET) && (node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x + node->pivot.x, node->offset.y + node->pivot.y,
                          node->offset.z + node->pivot.z);
    } else if ((node->flags & HOB_TNODE_OFFSET) && !(node->flags & HOB_TNODE_PIVOT)) {
        hal_mtx_Translate(m, node->offset.x, node->offset.y, node->offset.z);
    } else if (node->flags & HOB_TNODE_PIVOT) {
        hal_mtx_Translate(m, node->pivot.x, node->pivot.y, node->pivot.z);
    }
}

/* Runs the Y-wing's weapons and trails for dt seconds. While it is alive it fires the lasers, one after the
   other or both at once by the fire mode, the secondary weapon of slot 0 and, with KEYFN_SPECIAL, the ion
   cannon of slot 1, and the fire mode key changes the mode. In any case the ion turret is aimed. The craft's
   cockpit object has to exist. */
void __cdecl ywing_UpdateWeapons(YWING_VARS *yv, float dt)
{
    player_craft *cv = &players[yv->player].craft;
    COCKPIT_VARS *cockpit = message_GetObject(players[cv->player].craft.cockpit_id)->data;
    hal_vec3 muzzle;
    ushort target;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(yv->player, KEYFN_FIRE_MAIN)) {
            if (players[yv->player].craft.fire_mode == FIRE_MODE_LINKED) {
                cv->fire_timer += cv->linked_fire_delay + frame_time_Rest(dt);
                ywing_FireLaser(yv, cv->gun, &muzzle);
                ywing_FireLaser(yv, cv->gun + 1, &muzzle);
                /* note: ywing_FireLaser takes the lowest bit of gun only; the 2 shows in the index of the
                   point that weapons2_Fire is given below */
                cv->gun ^= 2;
            } else {
                cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
                ywing_FireLaser(yv, cv->gun, &muzzle);
                cv->gun = (cv->gun + 1) & 1;
            }
            sndAddEmitter(NULL, &muzzle.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_LASER, 90, 40);
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(yv->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, cv->gun, target);
            if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT) {
                /* cockpit_Handler draws the cockpit only while this is 0 */
                cockpit->tilt_time = COCKPIT_TILT_TIME;
            }
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (weapons2_UpdateFire(1, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(yv->player, KEYFN_SPECIAL), &target, cv->obj_id)) {
            weapons2_Fire(1, cv->obj_id, &cv->common, cv->inst, SCND_ION_CANNON, cv->gun, target);
            pc_cifr_PlayEffect(EFFECT_SPECIAL_Y, -1, -1, -1, 0);
        }
        if (controller_IsPressed(yv->player, KEYFN_FIRE_MODE)) {
            cv->fire_mode ^= 1;
            cv->gun = 0;
        }
    }
    ywing_AimGun(cv, yv, dt);
    trails_Update(0, dt);
}

/* Object handler of a player's Y-wing; it returns 1 for every message. With GAME_LOOP_FREEZE_PLAYER set it
   takes MSG_DELETE only.
   MSG_NEW: data points to the player's number, a float. It allocates the variables, places the craft at its
   start and sets it up with its weapons, trails and shadow, and creates the objects of its engine sound and
   its effects. Only a number of 0 or more makes it that player's craft, alive.
   MSG_RESTART: puts the craft back at a start, respawning.
   MSG_DELETE: releases what the craft holds.
   MSG_UPDATE: moves the craft and runs its weapons.
   MSG_DAMAGE: craft_TakeHit; the shot, if the message names one, is deleted whether it did damage or not.
   MSG_DRAW: draws the craft and its shadow, but not in the cockpit view, then what weapons2_Draw shows for
   slot 0; nothing while the craft is hidden. */
int __cdecl ywing_Handler(message_obj *obj, ushort msg, void *data)
{
    YWING_VARS *yv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        yv = gsys_malloc(sizeof(YWING_VARS), 0);
        obj->data = yv;
        if (yv == NULL) {
            _assert("yv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\ywing.c", 541);
        }
        /* note: with a number of -1 or less this is a record before the first of players */
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("ywing");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\ywing.c", 551);
        }
        cv->obj_id = obj->id;
        obj->inst = cv->inst;
        obj->common = &cv->common;
        if (*player >= 0.0f) {
            players[(int)*player].craft_id = obj->id;
            cv->player = (int)*player;
            flags = PLAYER_CRAFT_ALIVE;
        } else {
            flags = 0;
        }
        craft_PlaceAtStart(cv, NULL);
        ywing_InitVars(yv, (int)*player, flags);
        weapons2_InitSlot(1, SCND_ION_CANNON, UNLIMITED_AMMO, false);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &ywing_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.15f, 0.3f, SHADOW_TYPE_YWING);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[yv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        ywing_InitVars(yv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[yv->player].craft;
        pc_cifr_LoadCraftEffects(-1);
        craft_StopEffects(cv);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        ywing_Update(yv, *dt);
        ywing_UpdateWeapons(yv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[yv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[yv->player].craft;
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
