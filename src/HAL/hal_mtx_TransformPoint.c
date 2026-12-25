#include "rs3d_decls.h"

/* obj@0x568950: takes a point through a hal_matrix: the rotation first, then the matrix's position added.
   hal_mtx_TransformVector is the same for a direction, without the position. */

/* Transforms the point v by matrix m into out: out = m.rot x v + m.pos (v may be out). */
void __fastcall hal_mtx_TransformPoint(hal_matrix *m, hal_vec3 *v, hal_vec3 *out)
{
    /* v is copied whole before the first store, so that out may be v (some callers pass one address as both) */
    hal_vec3 point = *v;

    /* Each row adds its terms in the original's order, the z term first and the translation last: floating-point addition is not associative, so another order can round differently. */
    out->x = point.z * m->rot[2] + point.y * m->rot[1] + point.x * m->rot[0] + m->pos[0];
    out->y = point.z * m->rot[5] + point.y * m->rot[4] + point.x * m->rot[3] + m->pos[1];
    out->z = point.z * m->rot[8] + point.y * m->rot[7] + point.x * m->rot[6] + m->pos[2];
}
