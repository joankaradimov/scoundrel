#include "rs3d_decls.h"

/* obj@0x568790: turns a hal_matrix by an angle in degrees about the Y axis; the rotation is applied after
   what the matrix did before, so its position turns too. */

/* a degree in radians: pi / 180 */
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* Rotates a matrix by angle degrees about Y: this = RotY(angle) * this. */
void __fastcall hal_mtx_RotateY(hal_matrix *this, float angle)
{
    float s;
    float c;
    hal_matrix r;

    angle *= DEG_TO_RAD;
    s = (float)sin(angle);
    c = (float)cos(angle);
    r.rot[0] = c;
    r.rot[1] = 0.0f;
    r.rot[2] = s;
    r.rot[3] = 0.0f;
    r.rot[4] = 1.0f;
    r.rot[5] = 0.0f;
    r.rot[6] = -s;
    r.rot[7] = 0.0f;
    r.rot[8] = c;
    r.pos[0] = 0.0f;
    r.pos[1] = 0.0f;
    r.pos[2] = 0.0f;
    hal_mtx_Multiply(&r, this, this);
}
