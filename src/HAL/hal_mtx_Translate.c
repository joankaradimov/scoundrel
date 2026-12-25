#include "rs3d_decls.h"

/* obj@0x568580: moves a hal_matrix by a vector, which is added to its position: a translation that is
   applied after what the matrix did before. */

/* Adds (x, y, z) to the translation of the matrix this (a hal_matrix): a translation applied after it. */
void __fastcall hal_mtx_Translate(hal_matrix *this, float x, float y, float z)
{

    this->pos[0] = x + this->pos[0];
    this->pos[1] = y + this->pos[1];
    this->pos[2] = z + this->pos[2];
}
