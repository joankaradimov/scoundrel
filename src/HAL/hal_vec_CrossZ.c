#include "rs3d_decls.h"

/* obj@0x568ba0: the z component of the cross product of two vectors, which tells to which side of the first
   the second lies in the x-y plane. hal_dl_AddBillboard asks it which way to turn a sprite that is aligned
   to an axis. */

/* Returns the z component of the cross product of a and b, a.x * b.y - a.y * b.x. */
float __fastcall hal_vec_CrossZ(hal_vec3 *a, hal_vec3 *b)
{
    /* Each product is written in the order the code loads its operands: b.y, then a.x; a.y, then b.x. */
    return b->y * a->x - a->y * b->x;
}
