#include "rs3d_decls.h"

/* obj@0x568d90: turns a vector by a quaternion, which has to be a unit one: any other scales the vector as
   well, by the square of the quaternion's length. */

/* Rotates v by the unit quaternion q into out (q v q*). */
void __fastcall hal_quat_RotateVector(hal_quat *q, hal_vec3 *v, hal_vec3 *out)
{
    float tw;
    float tx;
    float ty;
    float tz;

    /* t = q (0, v), the product of q and the pure quaternion v. The terms of each sum stand in the order the
       original evaluates them: floating-point addition does not associate, so the order is part of the result. */
    tw = -(q->y * v->y + v->z * q->z + q->x * v->x);
    tx = q->w * v->x + q->y * v->z - q->z * v->y;
    ty = q->w * v->y + v->x * q->z - q->x * v->z;
    tz = q->w * v->z + q->x * v->y - q->y * v->x;

    /* out = the vector part of t q*, where q* = (q->w, -q->x, -q->y, -q->z) */
    out->x = tx * q->w - tw * q->x + tz * q->y - ty * q->z;
    out->y = ty * q->w - tw * q->y + tx * q->z - tz * q->x;
    out->z = tz * q->w - tw * q->z + ty * q->x - tx * q->y;
}
