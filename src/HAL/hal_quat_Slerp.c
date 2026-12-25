#include "rs3d_decls.h"

/* obj@0x568f60: a quaternion between two others, for blending rotations: the key frames of model animations,
   the World Devastator's tilt, and a limit on how fast an object of the AI turns. Unless the two are nearly
   equal, its weights are those of a spherical interpolation only where they are a right angle apart as
   quaternions; below that they are somewhat off, even at the two ends, and well above it far off, so that
   the result is in general not a unit quaternion. */

/* Interpolates between the quaternions from and to by t into out: linearly where they are nearly equal, through a
   quaternion perpendicular to from where they are nearly opposite, and else with weights meant for a spherical
   interpolation, whose division stands inside the sine by mistake (see the note there). */
void __fastcall hal_quat_Slerp(hal_quat *from, hal_quat *to, float t, hal_quat *out)
{
    double dot;         /* the cosine of the angle between from and to */
    double theta;       /* the angle */
    double sin_theta;   /* its sine, taken as sqrt(1 - dot * dot) */
    double w_from;      /* from's weight */
    double w_to;        /* the weight of to, or of the quaternion perpendicular to from */

    /* the original's order: the products of y and of x added first, then z's, then w's */
    dot = from->y * to->y + from->x * to->x + to->z * from->z + from->w * to->w;
    if (dot + 1.0 > 1e-05) {
        if (1.0 - dot > 1e-05) {
            theta = acos(dot);
            sin_theta = sqrt(1.0 - dot * dot);
            /* note: the division by sin_theta is inside the sine; a spherical interpolation takes
               sin((1 - t) * theta) / sin_theta and sin(t * theta) / sin_theta */
            w_from = sin((1.0f - t) * theta / sin_theta);
            w_to = sin(t * theta / sin_theta);
        } else {
            /* nearly equal: linear weights */
            w_from = 1.0f - t;
            w_to = t;
        }
        out->x = (float)(from->x * w_from + to->x * w_to);
        out->y = (float)(from->y * w_from + to->y * w_to);
        out->z = (float)(to->z * w_to + from->z * w_from);
        out->w = (float)(from->w * w_from + to->w * w_to);
    } else {
        /* nearly opposite: out first holds a quaternion perpendicular to from, then the interpolation toward it */
        out->x = -from->y;
        out->y = from->x;
        out->z = -from->w;
        out->w = from->z;
        w_from = sin((1.0f - t) * 1.570796327);     /* 1.570796327: pi/2 to ten digits, a double */
        w_to = sin(t * 1.570796327);
        out->x = (float)(from->x * w_from + out->x * w_to);
        out->y = (float)(from->y * w_from + out->y * w_to);
        out->z = (float)(out->z * w_to + from->z * w_from);
        /* note: out->w is not weighted here: it keeps from->z, while the other branch weights all four members */
    }
}
