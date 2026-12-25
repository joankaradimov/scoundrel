#include "rs3d_decls.h"

/* obj@0x568a50: the length of a vector. */

/* Returns the length of v. */
float __fastcall hal_vec_Length(hal_vec3 *v)
{
    /* the original's order: x*x and y*y are added first, z*z last */
    return (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}
