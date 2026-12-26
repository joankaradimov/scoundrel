#include "rs3d_decls.h"

/* falcon.c: the player's Millennium Falcon: its flight, its weapons, its two turrets and its object handler.
   The lasers fire two shots at a time from two groups of points in turn, the same way in every fire mode. Of
   the turrets, one on top and one below, each turns toward a target of its own on its side of the craft; the
   angles are in degrees from 0 to 360. */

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

#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef SHADOW_TYPE_FALCON
#define SHADOW_TYPE_FALCON 5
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
#ifndef FX_FALCON_LASER
#define FX_FALCON_LASER 0x2f
#endif

/* force-feedback effects */
#ifndef EFFECT_FIRE_LASER
#define EFFECT_FIRE_LASER 8
#endif
#ifndef EFFECT_FIRE_SECONDARY
#define EFFECT_FIRE_SECONDARY 9
#endif

/* craft_PlaySpeechOnce */
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001 /* shows its subtitle */
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x0008 /* queued only while the queue is empty */
#endif
#ifndef SPEECH_NO_LINE
#define SPEECH_NO_LINE 652 /* the clip id that is never queued */
#endif
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
/* the clip id of a remark, which is another one in the level Calamari */
#ifndef SPEECH_BY_LEVEL
#define SPEECH_BY_LEVEL(id, calamari_id) (current_game.Level == LEVEL_CALAMARI ? (calamari_id) : (id))
#endif

/* falcon_Update multiplies most of the speeds by FALCON_VARS.speed_scale, which this file only sets to 1 */
#ifndef FALCON_MIN_SPEED
#define FALCON_MIN_SPEED 2.25f
#endif
#ifndef FALCON_MID_SPEED
#define FALCON_MID_SPEED 3.0f /* the speed it starts with, and the throttle's in the dead zone */
#endif
#ifndef FALCON_MAX_SPEED
#define FALCON_MAX_SPEED 5.625f
#endif
#ifndef FALCON_SPEED_STEP
#define FALCON_SPEED_STEP 0.09375f /* what brakes take off the target speed in 1/30 second, and what brings it back to the mid speed */
#endif
#ifndef FALCON_THRUST_STEP
#define FALCON_THRUST_STEP 0.1875f /* what thrust adds in 1/30 second, times the hold time over THRUST_FULL_TIME */
#endif
#ifndef THRUST_FULL_TIME
#define THRUST_FULL_TIME 1.0f /* seconds */
#endif
#ifndef FALCON_DIST_STEP
#define FALCON_DIST_STEP 0.65625f
#endif
#ifndef FALCON_CAMERA_DIST
#define FALCON_CAMERA_DIST 0.65625f
#endif
#ifndef FALCON_SHOT_SPEED
#define FALCON_SHOT_SPEED 12.5f
#endif

/* indexes into the turrets' arrays of FALCON_VARS */
#ifndef TURRET_TOP
#define TURRET_TOP 0
#endif
#ifndef TURRET_BOTTOM
#define TURRET_BOTTOM 1
#endif
#ifndef NUM_TURRETS
#define NUM_TURRETS 2
#endif
#ifndef TURRET_TURN_RATE
#define TURRET_TURN_RATE 70.0f /* degrees a second */
#endif

/* falcon_RotateTNode: the axis to turn about */
#ifndef TNODE_AXIS_Y
#define TNODE_AXIS_Y 0
#endif
#ifndef TNODE_AXIS_X
#define TNODE_AXIS_X 1
#endif

#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below the one nearest to 180 / pi */
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_LU00R50
#define SPEECH_LU00R50 307
#endif

/* Sets up the flight constants, the health and the weapons' timing of player's craft as the Falcon, and
   its turrets; the craft's inst and player have to be set. flags become the craft's: PLAYER_CRAFT_ALIVE
   for a new craft, PLAYER_CRAFT_RESPAWNING for one that is put back. */
void __cdecl falcon_InitVars(FALCON_VARS *fv, int player, ushort flags)
{
    player_craft *cv = &players[player].craft;

    cv->flags = flags;
    fv->player = player;
    cv->type = CRAFT_FALCON;
    craft_InitVars(cv);
    cv->health = (float)((current_game.Cheats[0] & CHEAT_LOW_HEALTH) ? 40 : 400);
    cv->max_health = cv->health;
    cv->speed = FALCON_MID_SPEED;
    cv->target_speed = FALCON_MID_SPEED;
    fv->speed_scale = 1.0f;
    cv->accel = 0.0625f;
    cv->decel = 0.03125f;
    cv->stick_gain = 1.3f;
    cv->bank_gain = 2.0f;
    cv->field_0x104 = 15.0f;
    cv->max_altitude = 10.0f;
    cv->hit_roll = 0.0f;
    cv->hit_pitch = 0.0f;
    cv->roll_rate = -30.0f;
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
    cv->fire_delay = 0.1f;
    cv->linked_fire_delay = 0.5f;
    cv->field_0x170 = 0.0f;
    cv->field_0x174 = 0.1f;
    controller_SetHoldTime(fv->player, KEYFN_THRUST, 0);
    falcon_InitGuns(cv, fv);
    throttle_SetConstants(FALCON_MIN_SPEED, FALCON_MID_SPEED, FALCON_MAX_SPEED, FALCON_DIST_STEP, FALCON_SPEED_STEP,
                          FALCON_THRUST_STEP, cv);
}

/* Flies the Falcon on by dt seconds. While it is alive the throttle, the brakes and the thrust key set its
   target speed and speed, and the thrust key, or the throttle above its mid speed without the brakes,
   switches the mode trails on. In any case craft_Update then runs, which moves the craft but does nothing
   in a cut scene, and the chase cameras are set up. */
void __cdecl falcon_Update(FALCON_VARS *fv, float dt)
{
    player_craft *cv = &players[fv->player].craft;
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
        cam_dist = FALCON_CAMERA_DIST;
        if (!controller_IsPressed(fv->player, KEYFN_BRAKES) && !controller_IsPressed(fv->player, KEYFN_THRUST)) {
            throttle_Update(&target_speed, &cam_dist, false, dt);
        }
        if (controller_IsPressed(fv->player, KEYFN_BRAKES) && !controller_IsPressed(fv->player, KEYFN_THRUST)) {
            target_speed -= FALCON_SPEED_STEP * frames;
            cam_dist -= FALCON_DIST_STEP;
        }
        if (FALCON_MIN_SPEED * fv->speed_scale > target_speed) {
            target_speed = FALCON_MIN_SPEED * fv->speed_scale;
        }
        /* the longer the thrust key is held, the more it adds */
        target_speed += controller_GetHoldTime(fv->player, KEYFN_THRUST) / THRUST_FULL_TIME * FALCON_THRUST_STEP * frames;
        /* note: nothing reads this limited value; the line above goes on growing after THRUST_FULL_TIME */
        thrust = controller_GetHoldTime(fv->player, KEYFN_THRUST) / THRUST_FULL_TIME;
        if (thrust > 1.0f) {
            thrust = 1.0f;
        }

        if ((throttle_GetDirection() > 0 && !controller_IsPressed(fv->player, KEYFN_BRAKES)) ||
            controller_IsPressed(fv->player, KEYFN_THRUST)) {
            if (trails_GetPrevMode(0) == 0) {
                trails_SetMode(0, 1, 0.0f);
            }
        } else if (trails_GetPrevMode(0) == 1 && trails_GetTimer(0) == 0.0f) {
            /* the trails without a limit get half a second more */
            trails_SetMode(0, 1, 0.5f);
        }

        /* with the throttle centered and neither key down, a slow craft comes back to its mid speed */
        if (!controller_IsAxisActive(JOYSTICK, AXISFN_ACCEL) && !controller_IsAxisActive(MOUSE, AXISFN_ACCEL) &&
            !controller_IsPressed(fv->player, KEYFN_BRAKES) && !controller_IsPressed(fv->player, KEYFN_THRUST) &&
            cv->speed < FALCON_MID_SPEED) {
            target_speed += FALCON_SPEED_STEP * frames;
            if (FALCON_MID_SPEED * fv->speed_scale < target_speed) {
                target_speed = FALCON_MID_SPEED * fv->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (FALCON_MAX_SPEED * fv->speed_scale <= cv->speed) {
            cam_dist = 0.0f;
        }
        if (FALCON_MAX_SPEED * fv->speed_scale < target_speed) {
            target_speed = FALCON_MAX_SPEED * fv->speed_scale;
        }
        throttle_UpdateFeedback(target_speed, cv->speed, fv->speed_scale, true, false);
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
        fv->speed_scale = 1.0f;
    }

    craft_Update(cv, dt);
    speed_scale = (cv->speed - FALCON_MIN_SPEED * fv->speed_scale) /
                      ((FALCON_MAX_SPEED - FALCON_MIN_SPEED) * fv->speed_scale) +
                  1.0f;
    /* note: this drops the distance worked out above */
    cam_dist = FALCON_CAMERA_DIST;
    camera_UpdateChase(fv->player, cam_dist, FALCON_CAMERA_DIST, &players[fv->player].craft.matrix, speed_scale, dt);
}

/* Fires two laser shots, from the first two points of the model's point group falcon_point_names[gun] ("a_b"
   for 0, "c_d" for 1), with one sound at the second point and one force-feedback effect. Each call also hands
   speech clip 307 to craft_PlaySpeechOnce, which passes it on only while it is not marked as played; in the level
   Calamari there is no clip. */
void __cdecl falcon_FireLaser(FALCON_VARS *fv, uchar gun)
{
    player_craft *cv = &players[fv->player].craft;
    obj_common point;
    hal_matrix mtx;

    object_GetPoint(cv->inst, falcon_point_names[gun], 0, &point, &mtx, 0);
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &falcon_shot_scale, 1, FALCON_SHOT_SPEED, cv->shot_power);
    object_GetPoint(cv->inst, falcon_point_names[gun], 1, &point, &mtx, 1);
    weapons_Fire(WEAPON_LASER, cv->obj_id, &point, &falcon_shot_scale, 1, FALCON_SHOT_SPEED, cv->shot_power);
    pc_cifr_PlayEffect(EFFECT_FIRE_LASER, -1, -1, -1, 0);
    sndAddEmitter(NULL, &point.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_FALCON_LASER, 110, 60);
    craft_PlaySpeechOnce(SPEECH_BY_LEVEL(SPEECH_LU00R50, SPEECH_NO_LINE), SPEECH_SUBTITLE | SPEECH_IF_EMPTY);
}

/* Returns angle turned towards target by TURRET_TURN_RATE for dt seconds, all in degrees from 0 to 360, the
   shorter way round; target itself where the two numbers are at most 0.35 apart, which 359.9 and 0 are not.
   note: the step is not limited to what is left, so one of more than 0.35 degrees can go past target. */
float __cdecl falcon_StepTurretAngle(float angle, float target, float dt)
{
    float step;

    if (fabs(target - angle) > 0.35f) {
        if (target > angle) {
            step = target - angle > 180.0f ? -TURRET_TURN_RATE * dt : TURRET_TURN_RATE * dt;
        } else {
            step = angle - target > 180.0f ? TURRET_TURN_RATE * dt : -TURRET_TURN_RATE * dt;
        }
        angle += step;
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle > 360.0f) {
            angle -= 360.0f;
        }
    } else {
        angle = target;
    }
    return angle;
}

/* Finds the parts of the two turrets in the craft's model, each turret's base and its barrels, and keeps for
   each turret the transform of the parts above its base, without the model's first part, and the base's pivot.
   The turrets start without a target, at the angles 0. cv->inst has to be set. */
void __cdecl falcon_InitGuns(player_craft *cv, FALCON_VARS *fv)
{
    fv->gun_t1_tn = object_FindTNode(cv->inst, "top_trns", &fv->gun_t1_node);
    if (fv->gun_t1_tn == NULL) {
        _assert("fv->gun_t1_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 433);
    }
    fv->gun_t2_tn = object_FindTNode(cv->inst, "rohr_t_1", &fv->gun_t2_node);
    if (fv->gun_t2_tn == NULL) {
        _assert("fv->gun_t2_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 435);
    }
    fv->gun_b1_tn = object_FindTNode(cv->inst, "top_tr_2", &fv->gun_b1_node);
    if (fv->gun_b1_tn == NULL) {
        _assert("fv->gun_b1_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 438);
    }
    fv->gun_b2_tn = object_FindTNode(cv->inst, "rohr_t_2", &fv->gun_b2_node);
    if (fv->gun_b2_tn == NULL) {
        _assert("fv->gun_b2_tn != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 440);
    }

    falcon_BuildParentMatrix(&fv->turret_base[TURRET_TOP], fv->gun_t1_tn, cv->inst->parts);
    falcon_BuildParentMatrix(&fv->turret_base[TURRET_BOTTOM], fv->gun_b1_tn, cv->inst->parts);
    if (fv->gun_t1_node->flags & HOB_TNODE_PIVOT) {
        fv->turret_pivot[TURRET_TOP] = fv->gun_t1_node->pivot;
    } else {
        fv->turret_pivot[TURRET_TOP].z = 0.0f;
        fv->turret_pivot[TURRET_TOP].y = 0.0f;
        fv->turret_pivot[TURRET_TOP].x = 0.0f;
    }
    if (fv->gun_b1_node->flags & HOB_TNODE_PIVOT) {
        fv->turret_pivot[TURRET_BOTTOM] = fv->gun_b1_node->pivot;
    } else {
        fv->turret_pivot[TURRET_BOTTOM].z = 0.0f;
        fv->turret_pivot[TURRET_BOTTOM].y = 0.0f;
        fv->turret_pivot[TURRET_BOTTOM].x = 0.0f;
    }
    fv->target[TURRET_TOP] = fv->target[TURRET_BOTTOM] = NODE_NIL;
    fv->yaw[TURRET_TOP] = fv->yaw[TURRET_BOTTOM] = 0.0f;
    fv->yaw_target[TURRET_TOP] = fv->yaw_target[TURRET_BOTTOM] = 0.0f;
    fv->pitch[TURRET_TOP] = fv->pitch[TURRET_BOTTOM] = 0.0f;
    fv->pitch_target[TURRET_TOP] = fv->pitch_target[TURRET_BOTTOM] = 0.0f;
}

/* Stores in out the product of the matrices of node's parents, from the nearest up to stop, whose own is not
   in it, or up to the last one: the transform from the frame node stands in to that of stop. */
void __cdecl falcon_BuildParentMatrix(hal_matrix *out, hal_node *node, hal_node *stop)
{
    hal_node *parent;
    hal_matrix tmp;

    hal_mtx_SetIdentity(out);
    for (parent = node->parent; parent != NULL && parent != stop; parent = parent->parent) {
        tmp = *out;
        hal_mtx_Multiply(&parent->matrix, &tmp, out);
    }
}

/* Aims the two turrets, the top one at targets above the craft and the bottom one at those below, and turns
   them for dt seconds. Each looks for a target of its own ahead of the craft, led for the speed of the
   craft's shots, and sets the angles to it; without a target they go back to 0. Then the matrices of the
   turrets' parts are set. */
void __cdecl falcon_AimTurrets(player_craft *cv, FALCON_VARS *fv, float dt)
{
    uint turret;
    ushort target;
    hal_vec3 aim_point;
    hal_vec3 target_local;
    hal_vec3 dir;
    hal_matrix turret_mtx;
    hal_matrix inv_mtx;
    float dir_y;
    float flat_len;

    for (turret = 0; turret < NUM_TURRETS; turret++) {
        /* within about 27 degrees of straight ahead; side 1 is above the craft, 2 below */
        target = awing_FindTarget(&cv->common, &aim_point, fv->target[turret], 18.0f, 0.89f, FALCON_SHOT_SPEED,
                                  (byte)(turret + 1));
        if (target != NODE_NIL) {
            fv->target[turret] = target;
            hal_mtx_Multiply(&cv->inst->parts[0].matrix, &fv->turret_base[turret], &turret_mtx);
            hal_mtx_Invert(&inv_mtx, &turret_mtx);
            hal_mtx_TransformPoint(&inv_mtx, &aim_point, &target_local);
            dir.x = target_local.x - fv->turret_pivot[turret].x;
            dir.y = target_local.y - fv->turret_pivot[turret].y;
            dir.z = target_local.z - fv->turret_pivot[turret].z;
            hal_vec_Normalize(&dir);
            dir_y = dir.y;
            dir.y = 0.0f;
            flat_len = hal_vec_Normalize(&dir); /* the cosine of the angle up or down */
            fv->yaw_target[turret] = hal_Acos(dir.z) * RAD_TO_DEG;
            if (dir.x < 0.0f) {
                fv->yaw_target[turret] = 360.0f - fv->yaw_target[turret];
            }
            /* y points down: the top turret only points up, the bottom one only down */
            if ((dir_y < 0.0f && turret == TURRET_TOP) || (dir_y > 0.0f && turret == TURRET_BOTTOM)) {
                fv->pitch_target[turret] = hal_Acos(flat_len) * RAD_TO_DEG;
            } else {
                fv->pitch_target[turret] = 0.0f;
            }
        } else {
            fv->yaw_target[turret] = 0.0f;
            fv->pitch_target[turret] = 0.0f;
        }
        fv->yaw[turret] = falcon_StepTurretAngle(fv->yaw[turret], fv->yaw_target[turret], dt);
        fv->pitch[turret] = falcon_StepTurretAngle(fv->pitch[turret], fv->pitch_target[turret], dt);
    }

    falcon_RotateTNode(fv->gun_t1_tn, fv->gun_t1_node, fv->yaw[TURRET_TOP], TNODE_AXIS_Y);
    falcon_RotateTNode(fv->gun_t2_tn, fv->gun_t2_node, fv->pitch[TURRET_TOP], TNODE_AXIS_X);
    falcon_RotateTNode(fv->gun_b1_tn, fv->gun_b1_node, fv->yaw[TURRET_BOTTOM], TNODE_AXIS_Y);
    falcon_RotateTNode(fv->gun_b2_tn, fv->gun_b2_node, -fv->pitch[TURRET_BOTTOM], TNODE_AXIS_X);
}

/* Sets the matrix of tn, an instance's part, to the transform of its template node with a rotation of angle
   degrees added after the template's own scale and rotation, about the template's pivot where it has one.
   axis is TNODE_AXIS_Y or TNODE_AXIS_X; with any other value there is no such rotation. */
void __cdecl falcon_RotateTNode(hal_node *tn, hob_tnode *node, float angle, uchar axis)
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
    switch (axis) {
    case TNODE_AXIS_Y:
        hal_mtx_RotateY(m, angle);
        break;
    case TNODE_AXIS_X:
        hal_mtx_RotateX(m, angle);
        break;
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

/* Runs the Falcon's weapons, turrets and trails for dt seconds. While it is alive it fires the lasers, two
   shots at a time from its two point groups in turn, and the secondary weapon. In any case the turrets are
   aimed and the trails updated. */
void __cdecl falcon_UpdateWeapons(FALCON_VARS *fv, float dt)
{
    player_craft *cv = &players[fv->player].craft;
    ushort target;

    if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
        /* note: the frame of a shot does not count, so in the original the guns fire faster the shorter the frames
           are. frame_time_Rest makes up for it */
        if (cv->fire_timer > 0.0f) {
            cv->fire_timer -= dt;
        } else if (controller_IsPressed(fv->player, KEYFN_FIRE_MAIN)) {
            cv->fire_timer += cv->fire_delay + frame_time_Rest(dt);
            falcon_FireLaser(fv, (uchar)cv->gun);
            cv->gun ^= 1;
        }

        /* note: target stays unset here unless a homing weapon fires with a lock */
        if (weapons2_UpdateFire(0, dt, &cv->common, cv->inst,
                                (uchar)controller_IsPressed(fv->player, KEYFN_FIRE_SECONDARY), &target,
                                cv->obj_id)) {
            weapons2_Fire(0, cv->obj_id, &cv->common, cv->inst, cv->scnd_type, cv->gun, target);
            pc_cifr_PlayEffect(EFFECT_FIRE_SECONDARY, -1, -1, -1, 0);
        }
        if (controller_IsPressed(fv->player, KEYFN_FIRE_MODE)) {
            /* note: the Falcon's lasers fire the same way in all four modes */
            cv->fire_mode = (cv->fire_mode + 1) & 3;
            cv->gun = 0;
        }
    }
    falcon_AimTurrets(cv, fv, dt);
    trails_Update(0, dt);
}

/* Object handler of the player's Millennium Falcon; it returns 1 for every message. With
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
int __cdecl falcon_Handler(message_obj *obj, ushort msg, void *data)
{
    FALCON_VARS *fv = obj->data;
    player_craft *cv;

    if (msg != MSG_DELETE && (game_loop_flags & GAME_LOOP_FREEZE_PLAYER)) {
        return 1;
    }
    switch (msg) {
    case MSG_NEW: {
        float *player = data;
        ushort flags;
        ushort sound[2]; /* what craft_EngineSoundHandler reads: the craft's id and its type */

        fv = gsys_malloc(sizeof(FALCON_VARS), 0);
        obj->data = fv;
        if (fv == NULL) {
            _assert("fv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 621);
        }
        cv = &players[(int)*player].craft;
        cv->inst = object_CreateInstance("falcon");
        if (cv->inst == NULL) {
            _assert("cv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\falcon.c", 630);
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
        falcon_InitVars(fv, (int)*player, flags);
        cv->scnd_type = weapons2_InitPlayerSlot(0);
        trails_Init(cv, 0, &falcon_trail_desc);
        message_JoinGroup(group_ids[GROUP_PLAYER], obj);
        message_JoinGroup(group_ids[GROUP_HIT_TARGETS], obj);
        cv->shadow = shadows_Create(0.6125f, 0.6125f, SHADOW_TYPE_FALCON);
        sound[0] = obj->id;
        sound[1] = cv->type;
        message_CreateObject(craft_EngineSoundHandler, sound, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        message_CreateObject(craft_fx_Handler, &obj->id, OBJ_UMEM_SMALL, PLAYER_PRIORITY);
        break;
    }
    case MSG_RESTART:
        cv = &players[fv->player].craft;
        cv->flags &= ~PLAYER_CRAFT_DEAD;
        cv->flags |= PLAYER_CRAFT_RESPAWNING;
        cv->state_timer = 2.0f;
        craft_PlaceAtStart(cv, &cv->common.pos);
        falcon_InitVars(fv, cv->player, PLAYER_CRAFT_RESPAWNING);
        weapons2_Reset();
        trails_Reset(0);
        break;
    case MSG_DELETE:
        cv = &players[fv->player].craft;
        craft_StopEffects(cv);
        pc_cifr_LoadCraftEffects(-1);
        gsys_free(cv->shadow);
        object_FreeInstance(cv->inst);
        weapons2_Free();
        trails_Free(0);
        break;
    case MSG_UPDATE: {
        float *dt = data;

        falcon_Update(fv, *dt);
        falcon_UpdateWeapons(fv, *dt);
        break;
    }
    case MSG_DAMAGE: {
        DAMAGE_MSG *hit = data;

        cv = &players[fv->player].craft;
        craft_TakeHit(cv, hit);
        if (hit->ShotID != NODE_NIL) {
            message_DeleteObject(hit->ShotID);
        }
        break;
    }
    case MSG_DRAW: {
        DRAW_MSG *draw = data;

        cv = &players[fv->player].craft;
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
