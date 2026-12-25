#include "rs3d_decls.h"

/* obj@0x5682e0: the product of two of the HAL's transforms. A hal_matrix is a 3x3 matrix rot, row after row,
   and a position pos, and takes a point v to rot x v + pos; the product a * b applies b first and then a.
   The HAL's functions that rotate or scale a matrix in place are made with it. */

/* out = a * b for 4x3 matrices (b applied first): out.rot = a.rot x b.rot, out.pos = a.rot x b.pos + a.pos;
   out may be a or b. */
void __fastcall hal_mtx_Multiply(hal_matrix *a, hal_matrix *b, hal_matrix *out)
{
    hal_matrix a_copy;
    hal_matrix b_copy;
    int row;
    int col;

    /* Both inputs are copied whole before out is written, so out may be a or b. */
    a_copy = *a;
    b_copy = *b;
    for (row = 0; row < 3; row++) {
        /* Each sum takes its three products in the order the instructions add them: k = 0, then 2, then 1. */
        for (col = 0; col < 3; col++) {
            out->rot[row * 3 + col] = b_copy.rot[0 * 3 + col] * a_copy.rot[row * 3 + 0]
                                    + b_copy.rot[2 * 3 + col] * a_copy.rot[row * 3 + 2]
                                    + b_copy.rot[1 * 3 + col] * a_copy.rot[row * 3 + 1];
        }
        out->pos[row] = b_copy.pos[0] * a_copy.rot[row * 3 + 0]
                      + b_copy.pos[2] * a_copy.rot[row * 3 + 2]
                      + b_copy.pos[1] * a_copy.rot[row * 3 + 1]
                      + a_copy.pos[row];
    }
}
