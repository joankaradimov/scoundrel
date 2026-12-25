#include "rs3d_decls.h"

/* obj@0x568ac0: writes a vector made one unit long into another and gives back the length of the first. A
   zero vector is not caught: it is divided by zero. */

/* Writes v normalised into out and returns v's length. */
float __fastcall hal_vec_NormalizeCopy(hal_vec3 *out, hal_vec3 *v)
{
    float len;

    len = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    /* note: no guard for a zero-length v: each component of out is then 0 / 0 */
    out->x = v->x / len;
    out->y = v->y / len;
    out->z = v->z / len;
    return len;
}
