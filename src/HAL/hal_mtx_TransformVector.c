#include "rs3d_decls.h"

/* obj@0x5689d0: takes a direction through a hal_matrix: the rotation alone, the matrix's position left out.
   hal_mtx_TransformPoint is the same for a point. */

/* Rotates v by the matrix's 3x3 part, ignoring its position, and writes the result to out. */
void __fastcall hal_mtx_TransformVector(hal_matrix *m, hal_vec3 *v, hal_vec3 *out)
{
    /* v is copied whole before out is written, so out may be v: two callers, ai_movement_ProbeObstacles and
       camera_UpdateOrbit, pass one vector as both. */
    hal_vec3 in = *v;

    /* note: each component sums its three products from the last to the first, as the original does: the z and y products are added first and the x product last. Summed from the first to the last they would be grouped the other way and could round differently. */
    out->x = in.z * m->rot[2] + in.y * m->rot[1] + in.x * m->rot[0];
    out->y = in.z * m->rot[5] + in.y * m->rot[4] + in.x * m->rot[3];
    out->z = in.z * m->rot[8] + in.y * m->rot[7] + in.x * m->rot[6];
}
