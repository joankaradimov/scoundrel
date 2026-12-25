#include "rs3d_decls.h"

/* obj@0x568130: the HAL's arc tangent of two arguments, the angle of the direction (x, y) in radians,
   counted from 0 up to 2*pi and not from -pi to pi as the runtime's atan2 does. */

/* Returns the angle of (x, y) in radians, from 0 to 2*pi: 0 along +x, pi/2 along +y; 0 for (0, 0). It is 2*pi, not 0,
   where y is just below 0 and x is positive. */
float __stdcall hal_Atan2(float y, float x)
{
    float len;

    len = x * x + y * y;
    if (len <= 0.0f) {
        return 0.0f;
    }
    len = (float)sqrt(len);
    x /= len;
    y /= len;

    /* the arcsine of the smaller of the two, where it is the more exact */
    if (fabs(x) > fabs(y)) {
        if (y >= 0.0f) {
            if (x >= 0.0f) {
                return hal_Asin(y);
            }
            return 3.1415927f - hal_Asin(y);
        }
        if (x >= 0.0f) {
            return 6.2831855f - hal_Asin(-y);
        }
        return hal_Asin(-y) + 3.1415927f;
    }
    if (y >= 0.0f) {
        if (x >= 0.0f) {
            return 1.5707964f - hal_Asin(x);
        }
        return hal_Asin(-x) + 1.5707964f;
    }
    if (x >= 0.0f) {
        return hal_Asin(x) + 4.712389f;
    }
    return 4.712389f - hal_Asin(-x);
}
