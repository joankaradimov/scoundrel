#include "rs3d_decls.h"

/* hal_spline: Catmull-Rom splines through a list of points, evaluated at a time against the spline's list of
   knot times. A spline's Points has one point before the point of its first time and one after that of its
   last: the segment that ends at Times[seg] runs from Points[seg] to Points[seg + 1]. The routes of objects
   (math_utility.c) and of the hangar's camera (select_craft.c) are such splines. */

/* Writes the point of the spline at time t into point: finds the knot interval of t and evaluates its segment. */
void __fastcall hal_GetSplinePoint(hal_spline *spline, hal_vec3 *point, float t)
{
    float *times;
    int seg;    /* the index of the first time past t: t lies between times[seg - 1] and times[seg] */

    times = spline->Times;
    seg = 0;
    /* note: nothing bounds the search: the time list must end with a time past every t it is given. */
    while (times[seg] <= t) {
        seg++;
    }
    /* note: a t before the first time leaves seg at 0, and then times[-1] is read here and Points[-1] by the
       segment. */
    hal_EvalSplineSegment(spline, seg + 2, (t - times[seg - 1]) / (times[seg] - times[seg - 1]), point);
}

/* Evaluates one cubic segment, from Points[seg - 2] at frac 0 to Points[seg - 1] at frac 1: the Catmull-Rom weights
   of frac applied to the four control points Points[seg - 3] to Points[seg]. */
void __fastcall hal_EvalSplineSegment(hal_spline *spline, int seg, float frac, hal_vec3 *point)
{
    float powers[4];        /* frac^3, frac^2, frac, 1 */
    float result[4];        /* the weighted sum of the control points; its fourth component is not used */
    float weights[4];       /* the weights of the four control points */
    float control[4][4];    /* the control points seg - 3 to seg, one per row, their fourth component 0 */
    hal_vec3 *points;
    float square;           /* frac^2 */

    points = spline->Points;
    control[0][0] = points[seg - 3].x;
    control[0][1] = points[seg - 3].y;
    control[0][2] = points[seg - 3].z;
    control[0][3] = 0.0f;
    control[1][0] = points[seg - 2].x;
    control[1][1] = points[seg - 2].y;
    control[1][2] = points[seg - 2].z;
    control[1][3] = 0.0f;
    control[2][0] = points[seg - 1].x;
    control[2][1] = points[seg - 1].y;
    control[2][2] = points[seg - 1].z;
    control[2][3] = 0.0f;
    control[3][0] = points[seg].x;
    control[3][1] = points[seg].y;
    control[3][2] = points[seg].z;
    control[3][3] = 0.0f;

    square = frac * frac;
    powers[0] = square * frac;
    powers[1] = square;
    powers[2] = frac;
    powers[3] = 1.0f;

    /* weights = powers * basis, then result = weights * control: rows of 4 floats as hal_mtx_Transform4 takes them */
    hal_mtx_Transform4(weights, hal_spline_basis[0], powers);
    hal_mtx_Transform4(result, control[0], weights);
    point->x = result[0];
    point->y = result[1];
    point->z = result[2];
}

/* Writes into out v multiplied by the 4x4 matrix m as a row vector: the sum of m's rows weighted by v. */
void __fastcall hal_mtx_Transform4(float *out, float *m, float *v)
{
    /* m is row-major, m[4 * row + column]. Each sum adds its terms in the original's order, which is not the same in all four: floating-point addition is not associative, so the order is part of the result. */
    out[0] = m[12] * v[3] + m[8] * v[2] + m[4] * v[1] + m[0] * v[0];
    out[1] = m[13] * v[3] + m[1] * v[0] + m[9] * v[2] + m[5] * v[1];
    out[2] = m[14] * v[3] + m[2] * v[0] + m[10] * v[2] + m[6] * v[1];
    out[3] = m[15] * v[3] + m[3] * v[0] + m[11] * v[2] + m[7] * v[1];
}
