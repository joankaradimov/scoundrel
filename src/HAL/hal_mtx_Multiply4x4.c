#include "rs3d_decls.h"

/* obj@0x568390: the product of a 4x4 matrix and a hal_matrix. Both back ends, Glide and Direct3D, combine
   the projection with a mesh's matrix by it when they execute a display list. */

/* out = a * m, for a 4x4 left operand and the 4x3 matrix m taken as a 4x4 with (0,0,0,1) as its last row. Name
   inferred. */
void __fastcall hal_mtx_Multiply4x4(float *a, hal_matrix *m, float *out)
{
    int row;
    int col;

    /* a and out are 4x4 matrices of floats, row after row; m->rot is a 3x3 matrix, rot[k * 3 + col] in its row k.
       Each sum adds its products in the original's order, which decides its rounding: the rotation's rows 2, 0,
       then 1, and pos[1], pos[0], then pos[2]. */
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 3; col++) {
            out[row * 4 + col] = m->rot[6 + col] * a[row * 4 + 2] + m->rot[col] * a[row * 4 + 0]
                                 + a[row * 4 + 1] * m->rot[3 + col];
        }
        out[row * 4 + 3] = m->pos[1] * a[row * 4 + 1] + m->pos[0] * a[row * 4 + 0]
                           + m->pos[2] * a[row * 4 + 2] + a[row * 4 + 3];
    }
}
