#include "rs3d_decls.h"

/* obj@0x568d10: the product of two quaternions, a * b: as rotations, b is applied first and then a. */

/* Quaternion product out = a * b. */
void __fastcall hal_quat_Multiply(hal_quat *a, hal_quat *b, hal_quat *out)
{
    /* the vector parts: x, y, z of a quaternion lie as a vector's do */
    hal_vec3 *av = (hal_vec3 *)&a->x;
    hal_vec3 *bv = (hal_vec3 *)&b->x;
    hal_vec3 cross;
    float ww = a->w * b->w;

    out->w = ww - hal_vec_Dot(av, bv);
    hal_vec_Cross(&cross, av, bv);
    out->x = a->w * bv->x + av->x * b->w + cross.x;
    out->y = a->w * bv->y + av->y * b->w + cross.y;
    out->z = a->w * bv->z + av->z * b->w + cross.z;
}
