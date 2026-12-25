#include "rs3d_decls.h"

/* obj@0x568ce0: the quaternion of a rotation by an angle in degrees about an axis that has to be a unit
   vector; hal_quat_SetAxisAngleNormalized takes an axis of any length. */

/* half a degree in radians: pi / 360 */
#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif

/* Sets q to the rotation of angle degrees about the unit vector axis: w = cos(angle/2), xyz = sin(angle/2) * axis. */
void __fastcall hal_quat_SetAxisAngle(hal_quat *q, hal_vec3 *axis, float angle)
{
    /* the code multiplies once and hands the same value to the cosine and to the sine */
    float half_angle = angle * HALF_DEG_TO_RAD;
    float sin_half;     /* the original keeps it on the x87 stack and never rounds it to a float */

    q->w = (float)cos(half_angle);
    sin_half = (float)sin(half_angle);
    q->x = sin_half * axis->x;
    q->y = sin_half * axis->y;
    q->z = sin_half * axis->z;
}
