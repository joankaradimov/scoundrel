#include "rs3d_decls.h"

/* obj@0x568400: the inverse of a hal_matrix, of any that has one: scales are undone as well as rotations.
   The game uses it to take a point or a direction of the world into an object's own space, and the HAL's
   node drawing to have a mesh lit in its own space. A matrix whose determinant is 0 is not caught. */

/* Inverts the 4x3 matrix m into out: out.rot = adjugate(m.rot) / det(m.rot), out.pos = -(out.rot x m.pos); out must not be m. */
void __fastcall hal_mtx_Invert(hal_matrix *out, hal_matrix *m)
{
    float cof0;     /* the cofactor of m->rot[0], then out->rot[0] */
    float cof1;     /* the cofactor of m->rot[1], then out->rot[3] */
    float cof2;     /* the cofactor of m->rot[2], then out->rot[6] */
    float inv_det;  /* 1 over the determinant of m->rot */

    /* The cofactors of m->rot[0], [1] and [2], along which the determinant is expanded. The original adds
       the terms of [2] and [1] first and the term of [0] last, the grouping C reads in the sum below. */
    cof0 = m->rot[4] * m->rot[8] - m->rot[7] * m->rot[5];
    cof1 = -(m->rot[3] * m->rot[8] - m->rot[6] * m->rot[5]);
    cof2 = m->rot[7] * m->rot[3] - m->rot[6] * m->rot[4];
    inv_det = 1.0f / (cof2 * m->rot[2] + cof1 * m->rot[1] + cof0 * m->rot[0]);

    /* out->rot: the adjugate over the determinant, out->rot[0], [3] and [6] from the three cofactors
       above, then the other six. */
    cof0 *= inv_det;
    out->rot[0] = cof0;
    cof1 = inv_det * cof1;
    out->rot[3] = cof1;
    cof2 = inv_det * cof2;
    out->rot[6] = cof2;
    out->rot[1] = -((m->rot[1] * m->rot[8] - m->rot[7] * m->rot[2]) * inv_det);
    out->rot[4] = (m->rot[0] * m->rot[8] - m->rot[6] * m->rot[2]) * inv_det;
    out->rot[7] = -((m->rot[7] * m->rot[0] - m->rot[6] * m->rot[1]) * inv_det);
    out->rot[2] = (m->rot[1] * m->rot[5] - m->rot[4] * m->rot[2]) * inv_det;
    out->rot[5] = -((m->rot[0] * m->rot[5] - m->rot[3] * m->rot[2]) * inv_det);
    out->rot[8] = (m->rot[4] * m->rot[0] - m->rot[3] * m->rot[1]) * inv_det;

    /* out->pos = -(out->rot x m->pos), the scaled cofactors standing for out->rot[0], [3] and [6]. */
    out->pos[0] = -(cof0 * m->pos[0]) - m->pos[1] * out->rot[1] - m->pos[2] * out->rot[2];
    out->pos[1] = -(cof1 * m->pos[0]) - m->pos[1] * out->rot[4] - m->pos[2] * out->rot[5];
    out->pos[2] = -(cof2 * m->pos[0]) - m->pos[1] * out->rot[7] - out->rot[8] * m->pos[2];
}
