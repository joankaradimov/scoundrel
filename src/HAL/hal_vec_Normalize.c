#include "rs3d_decls.h"

/* obj@0x568a80: makes a vector one unit long in place and gives back the length it had. A zero vector is not
   caught: it is divided by zero. */

/* Normalises v in place and returns its former length. */
float __fastcall hal_vec_Normalize(hal_vec3 *v)
{
    float len;

    /* the original's order: x*x + y*y first, z*z added last */
    len = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    /* note: no test for a zero length: a zero vector is divided by 0 */
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return len;
}
