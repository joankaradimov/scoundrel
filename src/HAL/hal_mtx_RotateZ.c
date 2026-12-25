#include "rs3d_decls.h"

/* obj@0x568870: turns a hal_matrix by an angle in degrees about the Z axis; the rotation is applied after
   what the matrix did before, so its position turns too. */

/* a degree in radians: pi / 180 */
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* Rotates a matrix by angle degrees about Z: this = RotZ(angle) * this. */
void __fastcall hal_mtx_RotateZ(hal_matrix *this, float angle)
{
    float s;
    float c;
    hal_matrix r;

    angle *= DEG_TO_RAD;
    s = (float)sin(angle);
    c = (float)cos(angle);
    r.rot[0] = c;
    r.rot[1] = -s;
    r.rot[2] = 0.0f;
    r.rot[3] = s;
    r.rot[4] = c;
    r.rot[5] = 0.0f;
    r.rot[6] = 0.0f;
    r.rot[7] = 0.0f;
    r.rot[8] = 1.0f;
    r.pos[0] = 0.0f;
    r.pos[1] = 0.0f;
    r.pos[2] = 0.0f;
    hal_mtx_Multiply(&r, this, this);
}
