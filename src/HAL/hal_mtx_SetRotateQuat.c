#include "rs3d_decls.h"

/* obj@0x568e40: makes a hal_matrix the rotation of a quaternion, with the position zero. The quaternion's
   length does not matter, since it is divided out. */

/* Writes the rotation of the quaternion q into out as a 3x3 matrix with a zero position; the quaternion need not be a
   unit one, as the elements are scaled by 2 / |q|^2. Note that the matrix is the second argument here, not the first
   as in the other hal_mtx_Set functions. */
void __fastcall hal_mtx_SetRotateQuat(hal_quat *q, hal_matrix *out)
{
    float scale;
    float xs, ys, zs;
    float wx, wy, wz;
    float xx, xy, xz;
    float yy, yz, zz;

    scale = 2.0f / (q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);
    xs = scale * q->x;
    ys = scale * q->y;
    zs = scale * q->z;
    wx = xs * q->w;
    wy = ys * q->w;
    wz = zs * q->w;
    xx = xs * q->x;
    xy = ys * q->x;
    xz = zs * q->x;
    yy = ys * q->y;
    yz = zs * q->y;
    zz = zs * q->z;

    /* the rotation column by column (rot[3 * row + column]), with the zero position stored before its last element,
       in the original's order of stores */
    out->rot[0] = 1.0f - (zz + yy);
    out->rot[3] = xy + wz;
    out->rot[6] = xz - wy;
    out->rot[1] = xy - wz;
    out->rot[4] = 1.0f - (zz + xx);
    out->rot[7] = yz + wx;
    out->rot[2] = xz + wy;
    out->rot[5] = yz - wx;
    out->pos[2] = 0.0f;
    out->pos[1] = 0.0f;
    out->pos[0] = 0.0f;
    out->rot[8] = 1.0f - (yy + xx);
}
