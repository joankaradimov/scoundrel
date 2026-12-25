#include "rs3d_decls.h"

/* obj@0x568900: makes a hal_matrix the rotation by an angle in degrees about the Z axis, with the position
   zero. The game uses it for the roll of the player's craft and of objects that fly along a spline, and for
   the wings of the wingmen's craft. */

/* a degree in radians: pi / 180 */
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* Sets the matrix to a rotation of angle degrees about the z axis, with a zero position. */
void __fastcall hal_mtx_SetRotateZ(hal_matrix *this, float angle)
{
    float rad;      /* the angle in radians */
    float sn;       /* its sine */
    float c;        /* its cosine */

    /* the stores keep the original's order, which is its optimizer's schedule */
    this->rot[8] = 1.0f;
    rad = angle * DEG_TO_RAD;
    /* the original takes the sine of the product as the FPU holds it and the cosine of the copy it has stored: one value, rad, since the HAL thread sets the FPU to single precision before it runs the game (boot_InitFpu), and the product is rounded to a float at once */
    sn = (float)sin(rad);
    c = (float)cos(rad);
    this->rot[0] = c;
    this->rot[1] = -sn;
    this->rot[4] = c;
    this->rot[3] = sn;
    this->pos[0] = 0.0f;
    this->rot[5] = 0.0f;
    this->rot[2] = 0.0f;
    this->pos[2] = 0.0f;
    this->pos[1] = 0.0f;
    this->rot[7] = 0.0f;
    this->rot[6] = 0.0f;
}
