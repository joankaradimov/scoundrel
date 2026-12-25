#include "rs3d_decls.h"

/* obj@0x568bb0: the quaternion of a rotation by an angle in degrees about one of the coordinate axes or its
   opposite, chosen by number (CARDINAL_AXIS_X and the five after it). It saves the caller an axis vector. */

/* the axes of hal_quat_SetCardinalAxisAngle */
#ifndef CARDINAL_AXIS_X
#define CARDINAL_AXIS_X 0
#endif
#ifndef CARDINAL_AXIS_Y
#define CARDINAL_AXIS_Y 1
#endif
#ifndef CARDINAL_AXIS_Z
#define CARDINAL_AXIS_Z 2
#endif
#ifndef CARDINAL_AXIS_NEG_X
#define CARDINAL_AXIS_NEG_X 3
#endif
#ifndef CARDINAL_AXIS_NEG_Y
#define CARDINAL_AXIS_NEG_Y 4
#endif
#ifndef CARDINAL_AXIS_NEG_Z
#define CARDINAL_AXIS_NEG_Z 5
#endif

/* half a degree in radians: pi / 360 */
#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif

/* Sets q to the rotation of angle degrees about one of the six signed cardinal axes (0 = +x, 1 = +y, 2 = +z,
   3 = -x, 4 = -y, 5 = -z): w = cos(angle/2), xyz = sin(angle/2) * that axis. */
void __fastcall hal_quat_SetCardinalAxisAngle(hal_quat *q, byte axis, float angle)
{
    float half_angle;   /* angle / 2, in radians */
    float s;            /* sin(half_angle) */

    /* the original multiplies first, before the stores below, and keeps the product in ST0 for both FCOS and FSIN */
    half_angle = angle * HALF_DEG_TO_RAD;
    /* the stores keep the original's order: z, y, x */
    q->z = 0.0f;
    q->y = 0.0f;
    q->x = 0.0f;
    switch (axis) {
    case CARDINAL_AXIS_X:
        q->x = 1.0f;
        break;
    case CARDINAL_AXIS_Y:
        q->y = 1.0f;
        break;
    case CARDINAL_AXIS_Z:
        q->z = 1.0f;
        break;
    case CARDINAL_AXIS_NEG_X:
        q->x = -1.0f;
        break;
    case CARDINAL_AXIS_NEG_Y:
        q->y = -1.0f;
        break;
    case CARDINAL_AXIS_NEG_Z:
        q->z = -1.0f;
        break;
    }
    /* note: an axis above 5 sets no component, so q ends as (cos(angle/2), 0, 0, 0), a unit quaternion only where
       angle is a multiple of 360 degrees. Of the 14 call sites, 13 pass 0, 1 or 2; the one in
       train_UpdateFall passes the byte at 0xc4 of its TRAIN_OBJECT_VARS, which train_Handler sets to 2 or 5. */
    q->w = (float)cos(half_angle);
    s = (float)sin(half_angle);
    q->x *= s;
    q->y *= s;
    q->z *= s;
}
