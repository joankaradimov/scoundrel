#include "rs3d_decls.h"

/* obj@0x5686b0: turns a hal_matrix by an angle in degrees about the X axis; the rotation is applied after
   what the matrix did before, so its position turns too. */

/* Rotates a matrix by angle degrees about X: this = RotX(angle) * this. */
void __fastcall hal_mtx_RotateX(hal_matrix *this, float angle)
{
    float s;
    float c;
    hal_matrix r;

    angle *= 0.017453292f; /* degrees to radians */
    s = (float)sin(angle);
    c = (float)cos(angle);
    r.rot[0] = 1.0f;
    r.rot[1] = 0.0f;
    r.rot[2] = 0.0f;
    r.rot[3] = 0.0f;
    r.rot[4] = c;
    r.rot[5] = -s;
    r.rot[6] = 0.0f;
    r.rot[7] = s;
    r.rot[8] = c;
    r.pos[0] = 0.0f;
    r.pos[1] = 0.0f;
    r.pos[2] = 0.0f;
    hal_mtx_Multiply(&r, this, this);
}
