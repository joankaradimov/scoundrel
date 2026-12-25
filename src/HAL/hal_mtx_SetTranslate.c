#include "rs3d_decls.h"

/* obj@0x5685b0: makes a hal_matrix a pure translation, the identity rotation with the given position. */

/* Sets the matrix to the identity rotation with (x, y, z) as its position. */
void __fastcall hal_mtx_SetTranslate(hal_matrix *this, float x, float y, float z)
{
    /* The stores are in the program's order, which its optimizer scheduled: the identity's diagonal from the
       last element back, then the six zeros, then the position's y, x and z. */
    this->rot[8] = 1.0f;
    this->rot[4] = 1.0f;
    this->rot[0] = 1.0f;
    this->rot[2] = 0.0f;
    this->rot[1] = 0.0f;
    this->rot[5] = 0.0f;
    this->rot[3] = 0.0f;
    this->rot[7] = 0.0f;
    this->rot[6] = 0.0f;
    this->pos[1] = y;
    this->pos[0] = x;
    this->pos[2] = z;
}
