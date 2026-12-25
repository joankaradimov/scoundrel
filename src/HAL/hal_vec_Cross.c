#include "rs3d_decls.h"

/* obj@0x568b20: the cross product of two vectors, which may be written over either of them. */

/* out = a x b (the inputs are copied first, so out may be a or b). */
void __fastcall hal_vec_Cross(hal_vec3 *out, hal_vec3 *a, hal_vec3 *b)
{
    /* Both inputs are copied whole before out is written, so out may be a or b: camera_UpdateOrientation passes one
       vector as out and a, sfx_holger_TrailHandler one as out and b. */
    hal_vec3 a_copy = *a;
    hal_vec3 b_copy = *b;

    /* Each product keeps the order the instructions load its operands in (FLD, then FMUL); each difference is the
       first product less the second. */
    out->x = b_copy.z * a_copy.y - b_copy.y * a_copy.z;
    out->y = b_copy.x * a_copy.z - a_copy.x * b_copy.z;
    out->z = a_copy.x * b_copy.y - b_copy.x * a_copy.y;
}
