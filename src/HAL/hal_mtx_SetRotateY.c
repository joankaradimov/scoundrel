#include "rs3d_decls.h"

/* obj@0x568820: makes a hal_matrix the rotation by an angle in degrees about the Y axis, with the position
   zero. */

/* a degree in radians: pi / 180 */
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* Sets the matrix this (a hal_matrix) to a rotation of angle degrees about Y with a zero translation. */
void __fastcall hal_mtx_SetRotateY(hal_matrix *this, float angle)
{
    float radians;  /* the angle in radians */
    float s;        /* its sine */
    float c;        /* its cosine */

    /* The rows are (c, 0, s), (0, 1, 0), (-s, 0, c) and the translation is zero; the statements keep the original's order, which is its optimizer's schedule. */
    radians = angle * DEG_TO_RAD;
    this->rot[4] = 1.0f;
    /* The original keeps the product in an FPU register and takes both the sine and the cosine of it. It is a float all the same: the HAL thread sets the FPU to single precision before it runs the game (boot_InitFpu), so the product is rounded to a float at once. The sine is stored as a float, the cosine stays in the FPU until its two stores. */
    s = (float)sin(radians);
    c = (float)cos(radians);
    this->rot[2] = s;
    this->pos[0] = 0.0f;
    this->rot[3] = 0.0f;
    this->rot[1] = 0.0f;
    this->pos[2] = 0.0f;
    this->pos[1] = 0.0f;
    this->rot[7] = 0.0f;
    this->rot[5] = 0.0f;
    this->rot[0] = c;
    this->rot[6] = -s;
    this->rot[8] = c;
}
