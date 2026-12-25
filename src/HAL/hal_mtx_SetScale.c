#include "rs3d_decls.h"

/* obj@0x568670: makes a hal_matrix a pure scale along the three axes, with the position zero. */

/* Sets the matrix this (a hal_matrix) to the scale diag(x, y, z) with a zero translation. */
void __fastcall hal_mtx_SetScale(hal_matrix *this, float x, float y, float z)
{
    /* the diagonal, in the order the code stores it: x, z, then y (each a dword copy of the argument) */
    this->rot[0] = x;
    this->rot[8] = z;
    this->rot[4] = y;

    /* the other nine to zero in three groups, as the original stores them: pos[k] first, then the two elements of rot[3k] .. rot[3k+2] off the diagonal, the higher index first */
    this->pos[0] = 0.0f;
    this->rot[2] = 0.0f;
    this->rot[1] = 0.0f;

    this->pos[1] = 0.0f;
    this->rot[5] = 0.0f;
    this->rot[3] = 0.0f;

    this->pos[2] = 0.0f;
    this->rot[7] = 0.0f;
    this->rot[6] = 0.0f;
}
