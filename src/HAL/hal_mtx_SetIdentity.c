#include "rs3d_decls.h"

/* obj@0x568550: sets a hal_matrix to the identity, no rotation and position zero. */

/* Sets the 4x3 matrix m to identity: rot to the 3x3 unit matrix, pos to zero. */
void __fastcall hal_mtx_SetIdentity(hal_matrix *m)
{
    /* the diagonal, from the last row to the first */
    m->rot[8] = 1.0f;
    m->rot[4] = 1.0f;
    m->rot[0] = 1.0f;

    /* the other nine to zero in three groups, as the original stores them: pos[k] first, then the
       two elements of row k off the diagonal, the higher index first */
    m->pos[0] = 0.0f;
    m->rot[2] = 0.0f;
    m->rot[1] = 0.0f;

    m->pos[1] = 0.0f;
    m->rot[5] = 0.0f;
    m->rot[3] = 0.0f;

    m->pos[2] = 0.0f;
    m->rot[7] = 0.0f;
    m->rot[6] = 0.0f;
}
