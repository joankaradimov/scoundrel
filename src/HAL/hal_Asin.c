#include "rs3d_decls.h"

/* obj@0x568020: the HAL's arcsine in radians, a short series in place of the runtime's function, off by less
   than 0.0001; beyond 0.999999 on either side it gives a right angle, which is off by up to 0.0014. The
   HAL's arccosine and arc tangent are made from it, and the game uses it for the angles of directions. */

/* Arcsine in radians: +-pi/2 beyond +-0.999999, a 9th-order series below 0.7071, pi/2 - asin(sqrt(1 - x^2)) above. */
float __stdcall hal_Asin(float x)
{
    bool direct;    /* 1: the result is the series of x itself; 0: of sqrt(1 - x*x), taken from +-pi/2 */
    float y;        /* the series' argument, then its sum */
    float y2;
    float y3;
    float y5;
    float y7;
    float y9;

    if (x > 0.999999f) {
        return 1.5707964f;          /* pi/2 */
    }
    if (x < -0.999999f) {
        return -1.5707964f;
    }
    if (x < 0.70710677f && x > -0.70710677f) {
        direct = true;
        y = x;
    } else {
        /* asin(x) = +-(pi/2 - asin(sqrt(1 - x*x))): the series' argument stays below 0.7071 */
        direct = false;
        y = (float)sqrt(1.0f - x * x);
        if (x < 0.0f) {
            y = -y;
        }
    }
    if (y >= 0.001f || y <= -0.001f) {
        /* asin(y) = y + y^3/6 + 3y^5/40 + 15y^7/336 + ...; within 0.001 of 0, y is taken as its own arcsine */
        y2 = y * y;
        y3 = y2 * y;
        y5 = y3 * y2;
        y7 = y5 * y2;
        y9 = y7 * y2;
        /* note: the y^9 coefficient 0.047446 is not the series' 35/1152 = 0.0303819: with it the sum's
           largest error on [0, 0.7071] is 6.5e-5 where the series' own coefficient leaves 8.2e-4 */
        y += y9 * 0.047446f + y7 * 0.04464286f + y5 * 0.075f + y3 * 0.16666667f;
    }
    if (!direct) {
        if (x < 0.0f) {
            y = -1.5707964f - y;
        } else {
            y = 1.5707964f - y;
        }
    }
    return y;
}
