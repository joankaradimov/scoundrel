#include "rs3d_decls.h"

/* obj@0x5685f0: scales a hal_matrix along the three axes; the scale is applied after what the matrix did
   before, so its position is scaled too. */

/* Scales a matrix by (x, y, z): this = diag(x, y, z) * this. */
void __fastcall hal_mtx_Scale(hal_matrix *this, float x, float y, float z)
{
    hal_matrix scale;

    scale.rot[0] = x;
    scale.rot[1] = 0.0f;
    scale.rot[2] = 0.0f;
    scale.rot[3] = 0.0f;
    scale.rot[4] = y;
    scale.rot[5] = 0.0f;
    scale.rot[6] = 0.0f;
    scale.rot[7] = 0.0f;
    scale.rot[8] = z;
    scale.pos[0] = 0.0f;
    scale.pos[1] = 0.0f;
    scale.pos[2] = 0.0f;
    hal_mtx_Multiply(&scale, this, this);
}
