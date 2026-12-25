#include "rs3d_decls.h"

/* obj@0x568b00: the dot product of two vectors. */

/* Returns the dot product of a and b. */
float __fastcall hal_vec_Dot(hal_vec3 *a, hal_vec3 *b)
{
    /* The products are summed from z down to x, in the order the original adds them: (z + y) + x.
       Floating-point addition does not associate, so x + y + z would be another computation. */
    return a->z * b->z + a->y * b->y + a->x * b->x;
}
