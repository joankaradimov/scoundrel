#include "rs3d_decls.h"

/* throttle: the throttle axis of the player's craft, and the force feedback that goes with its speed. Each
   craft type gives its min, mid and max speed when it is set up; from then on the axis asks for the mid
   speed in its dead zone and for more or less on either side of it. A higher speed than the present target
   speed is approached by a fixed step for each 1/30 second, and a lower one is taken at once, except in the two
   seconds after the X-wing's wings open again or the V-wing's boost ends: then the target speed falls by steps
   too. The force feedback is a steady effect whose strength follows the speed, and
   another one when the craft speeds up or slows down; each of the two needs a cheat of its own to be on. */

/* throttle_last_target while no target speed has been seen since throttle_SetConstants */
#ifndef THROTTLE_NO_TARGET
#define THROTTLE_NO_TARGET (-0xffff)
#endif

/* player_craft.type */
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif

/* current_game.Cheats[1]: the two cheats that turn on more force feedback */
#ifndef CHEAT_GFORCE_EFFECT
#define CHEAT_GFORCE_EFFECT 0x2
#endif
#ifndef CHEAT_ACCELERATION_EFFECTS
#define CHEAT_ACCELERATION_EFFECTS 0x4
#endif

/* force-feedback effects: indexes of pc_cifr_effect_names ("GForce", and "Acceleration2" twice) */
#ifndef EFFECT_GFORCE
#define EFFECT_GFORCE 0
#endif
#ifndef EFFECT_DECELERATION
#define EFFECT_DECELERATION 1
#endif
#ifndef EFFECT_ACCELERATION
#define EFFECT_ACCELERATION 2
#endif

/* the bit of pc_cifr_PlayEffect's axes that holds the joystick's Y axis */
#ifndef EFFECT_AXIS_Y
#define EFFECT_AXIS_Y 0x2
#endif

/* Takes over the throttle settings of the craft the player flies: its three speed steps, what
   throttle_Update adds to its *cam_dist in a call with the axis at 1 (dist_rate), the most the
   target speed rises in 1/30 second (accel), twice the step by which it falls in that time after braking
   (decel), and from cv the craft's type, acceleration and deceleration, which have to be set by
   then. max_speed has to differ from mid_speed. */
void __cdecl throttle_SetConstants(float min_speed, float mid_speed, float max_speed,
                                   float dist_rate, float decel, float accel, player_craft *cv)
{
    throttle_last_target = THROTTLE_NO_TARGET;
    throttle_dead_zone_neg = 0.2f;
    throttle_dead_zone_pos = 0.2f;
    throttle_span_below_mid = mid_speed - min_speed;
    throttle_span_above_mid = max_speed - mid_speed;
    throttle_spring_gain = (int)(5500.0f / (max_speed - mid_speed));
    throttle_min_speed = min_speed;
    throttle_mid_speed = mid_speed;
    throttle_max_speed = max_speed;
    throttle_dist_rate = dist_rate;
    throttle_brake_rate = decel;
    throttle_thrust_rate = accel;
    throttle_craft_type = cv->type;
    throttle_craft_accel = cv->accel;
    throttle_craft_decel = cv->decel;
}

/* Moves *target_speed towards the speed the throttle axis asks for: the mid speed inside the dead
   zone, and outside it one that grows with the axis to the max speed at 0.9 and falls to the min
   speed at -0.95, and goes past them up to the axis's ends at 1 and -1. An asked speed above
   *target_speed is approached by at most the thrust rate in 1/30 second. One below it is taken at once,
   except in the 2 seconds after a call with braking set: then *target_speed falls by half the brake
   rate in 1/30 second and stays where less than that is left. Also adds the axis times the distance rate to
   *cam_dist, twice for the speeder while the axis asks for more than the mid speed.
   In the original both steps are the same in each call, whatever dt is, so that a craft got faster and
   slower too quickly at more than 30 frames a second. */
void __cdecl throttle_Update(float *target_speed, float *cam_dist, bool braking, float dt)
{
    float target;
    float thrust_step = throttle_thrust_rate * frame_time_Frames(dt); /* the original does not multiply the two */
    float brake_step = throttle_brake_rate / 2.0f * frame_time_Frames(dt);

    if (throttle_GetDirection() < 0) {
        target = (axis_values[0][AXISFN_ACCEL] + throttle_dead_zone_neg) / (-0.95f + throttle_dead_zone_neg);
        target = throttle_mid_speed - target * throttle_span_below_mid;
    } else if (throttle_GetDirection() > 0) {
        target = (axis_values[0][AXISFN_ACCEL] - throttle_dead_zone_pos) / (0.9f - throttle_dead_zone_pos);
        target = target * throttle_span_above_mid + throttle_mid_speed;
    } else {
        target = throttle_mid_speed;
    }

    if (braking) {
        throttle_brake_timer = 2.0f;
    } else if (throttle_brake_timer > 0.0) {
        throttle_brake_timer -= dt;
    }

    if (target > *target_speed || throttle_brake_timer <= 0.0) {
        if (target - *target_speed > thrust_step) {
            *target_speed += thrust_step;
        } else {
            *target_speed = target;
        }
    } else if (throttle_brake_timer > 0.0 && *target_speed - target >= brake_step) {
        *target_speed -= brake_step;
    }

    *cam_dist += axis_values[0][AXISFN_ACCEL] * throttle_dist_rate;
    if (throttle_craft_type == CRAFT_SPEEDER && throttle_GetDirection() > 0) {
        *cam_dist += axis_values[0][AXISFN_ACCEL] * throttle_dist_rate;
    }
}

/* Returns the side of its dead zone the throttle axis is on: 1 where it asks for more than the mid
   speed, -1 where it asks for less, 0 inside the dead zone. */
int __cdecl throttle_GetDirection(void)
{
    if (axis_values[0][AXISFN_ACCEL] > throttle_dead_zone_pos) {
        return 1;
    }
    if (-throttle_dead_zone_neg > axis_values[0][AXISFN_ACCEL]) {
        return -1;
    }
    return 0;
}

/* Updates the joystick's force feedback from the craft's speed; does nothing while force feedback
   is disabled. Both parts wait for a cheat. The one keeps the "GForce" effect running, stops it when
   the cheat goes off, and sets its strength from the speed, at least 500, or 9500 with
   force_max_spring; the strength is set again only when the speed is more than 0.1 from the one it
   was last set for, or once when it then stands at the min speed or at the max speed and above. The
   other, only with allow_speed_fx, plays an effect in a call where the target speed is not the last
   call's (of which only the whole number is kept) and lies far enough above or below speed.
   speed_scale is what speed is divided by before it is compared with the speeds of
   throttle_SetConstants. */
void __cdecl throttle_UpdateFeedback(float target_speed, float speed, float speed_scale,
                                     bool allow_speed_fx, bool force_max_spring)
{
    float diff;
    int direction;
    float spring_step;
    int coefficient;

    diff = target_speed - speed;
    if (gsys_ff_disabled) {
        return;
    }

    if (!throttle_ff_idle_on && (current_game.Cheats[1] & CHEAT_GFORCE_EFFECT) != 0) {
        pc_cifr_PlayEffect(EFFECT_GFORCE, -1, -1, -1, 0);
        throttle_ff_idle_on = true;
    } else if (throttle_ff_idle_on && (current_game.Cheats[1] & CHEAT_GFORCE_EFFECT) == 0) {
        pc_cifr_StopEffectById(EFFECT_GFORCE);
        throttle_ff_idle_on = false;
    }

    if (throttle_last_target != THROTTLE_NO_TARGET && throttle_last_target != target_speed &&
        allow_speed_fx && (current_game.Cheats[1] & CHEAT_ACCELERATION_EFFECTS) != 0) {
        if (diff >= throttle_craft_accel * 0.9) {
            pc_cifr_PlayEffect(EFFECT_ACCELERATION, -1, 0, -1, EFFECT_AXIS_Y);
        } else if (diff <= -throttle_craft_decel * 0.9 ||
                   (throttle_craft_type == CRAFT_YWING && diff <= -throttle_craft_accel)) {
            /* degrees; the speeder's left brake alone makes it 135, its right brake alone 225 */
            direction = 180;
            if (throttle_craft_type == CRAFT_SPEEDER &&
                controller_IsPressed(0, KEYFN_LEFT_BRAKE)) {
                direction -= 45;
            }
            if (throttle_craft_type == CRAFT_SPEEDER &&
                controller_IsPressed(0, KEYFN_RIGHT_BRAKE)) {
                direction += 45;
            }
            pc_cifr_PlayEffect(EFFECT_DECELERATION, -1, direction, -1, EFFECT_AXIS_Y);
        }
    } else if ((throttle_last_target == THROTTLE_NO_TARGET || !throttle_ff_idle_on) &&
               (current_game.Cheats[1] & CHEAT_GFORCE_EFFECT) != 0) {
        /* note: in the first call after throttle_SetConstants this plays the effect again that the
           test above may have started just before */
        pc_cifr_PlayEffect(EFFECT_GFORCE, -1, -1, -1, 0);
        throttle_ff_idle_on = true;
    }

    if ((current_game.Cheats[1] & CHEAT_GFORCE_EFFECT) != 0) {
        throttle_spring_update = fabs(throttle_spring_speed - speed) > 0.1f;
        if (throttle_spring_update) {
            throttle_spring_held = false;
        } else if (!throttle_spring_held) {
            throttle_spring_update = speed / speed_scale >= throttle_max_speed ||
                                     speed / speed_scale == throttle_min_speed;
            throttle_spring_held = throttle_spring_update;
        }
        if (throttle_spring_update) {
            spring_step = (float)ceil(throttle_spring_gain *
                                      (speed / speed_scale - throttle_mid_speed));
            coefficient = (int)(1500.0f + spring_step);
            if (force_max_spring) {
                coefficient = 9500;
            } else if (coefficient < 500.0f) {
                coefficient = 500;
            }
            pc_cifr_SetConditionCoefficient(EFFECT_GFORCE, coefficient);
            throttle_spring_speed = speed;
        }
    }
    throttle_last_target = (int)target_speed;
}
