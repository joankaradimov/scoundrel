#include "rs3d_decls.h"

/* obj@0x568c50: the quaternion of a rotation by an angle in degrees about an axis of any length. A zero axis
   or a zero angle gives the identity, so callers need not test for either; hal_quat_SetAxisAngle is the
   version for an axis known to be a unit vector. */

/* half a degree in radians: pi / 360 */
#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif

/* Sets q to the rotation of angle degrees about axis of any length (divided by its length); the
   identity when angle or the axis is zero. */
void __fastcall hal_quat_SetAxisAngleNormalized(hal_quat *q, hal_vec3 *axis, float angle)
{
    float half_angle = angle * HALF_DEG_TO_RAD;
    float len = hal_vec_Length(axis);
    double scale;

    if (half_angle == 0.0f || len == 0.0f) {
        q->w = 1.0f;
        q->x = q->y = q->z = 0.0f;
        return;
    }
    q->w = (float)cos(half_angle);
    scale = sin(half_angle) / len;
    q->x = (float)(scale * axis->x);
    q->y = (float)(scale * axis->y);
    q->z = (float)(scale * axis->z);
}
