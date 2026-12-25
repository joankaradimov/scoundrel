#include "rs3d_decls.h"

/* obj@0x568110: the HAL's arccosine in radians, pi/2 less the HAL's arcsine (hal_Asin). The game takes
   angles between two directions with it. */

/* Arccosine in radians. */
float __stdcall hal_Acos(float x)
{
    return 1.5707964f - hal_Asin(x);
}
