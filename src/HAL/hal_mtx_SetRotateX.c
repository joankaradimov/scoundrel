#include "rs3d_decls.h"

/* obj@0x568740: makes a hal_matrix the rotation by an angle in degrees about the X axis, with the position
   zero. */

/* a degree in radians: pi / 180 */
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* Sets the matrix this (a hal_matrix) to a rotation of angle degrees about X with a zero translation. */
void __fastcall hal_mtx_SetRotateX(hal_matrix *this, float angle)
{
    float s;
    float c;

    this->rot[0] = 1.0f;
    /* the product is stored back into angle as a float */
    angle *= DEG_TO_RAD;
    /* The original takes the sine of the product as the FPU holds it and the cosine of angle read back: one value, the float this source has, since the HAL thread sets the FPU to single precision before it runs the game (boot_InitFpu), and the product is rounded to a float at once. The original rounds the sine and the cosine once, to a float, where it stores them; here they go through a double, which can differ in the float's last bit. */
    s = (float)sin(angle);
    c = (float)cos(angle);
    /* rot[0..2] = (1, 0, 0), rot[3..5] = (0, c, -s), rot[6..8] = (0, s, c), pos = (0, 0, 0); the stores keep the
       code's order */
    this->rot[4] = c;
    this->rot[5] = -s;
    this->rot[8] = c;
    this->rot[7] = s;
    this->pos[0] = 0.0f;
    this->rot[2] = 0.0f;
    this->rot[1] = 0.0f;
    this->pos[2] = 0.0f;
    this->pos[1] = 0.0f;
    this->rot[6] = 0.0f;
    this->rot[3] = 0.0f;
}
