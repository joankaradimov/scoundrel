#include "rs3d_decls.h"

/* math_utility.c: a few mathematical helpers, for the front end, the cutscenes and the objects that fly
   along splines: the place and the turn of an object that follows a spline, banking in the curves or
   upright; easing in and out; interpolation between two points; and a test whether a box can be seen in a
   view. Angles are in degrees. */

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* Writes the point at the start of spline, plus offset, into pos. */
void __cdecl math_utility_PlaceOnSplineStart(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos)
{
    hal_GetSplinePoint(spline, pos, 0.0f);
    pos->x += offset->x;
    pos->y += offset->y;
    pos->z += offset->z;
}

/* Places a position and a rotation on a spline, then clears the roll, so the result stays upright. */
void __cdecl math_utility_PlaceOnSplineUpright(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos, hal_vec3 *rot, float t)
{
    math_utility_PlaceOnSpline(spline, offset, pos, rot, 1.0f, 1.0f, t);
    rot->z = 0.0f;
}

/* Not in the original. Returns the roll of something that banks into a curve, a frame after it had the roll last. change
   is what the curve adds in this frame, and a part of the roll dies away. In the original that is a sixteenth in each
   frame, however short it is, so that at a high frame rate hardly anything rolls. Here it goes by the time of the frame,
   and change gets the weight with which a steady curve ends at the same roll as with frames of 1/30 second. */
float __cdecl math_utility_Bank(float last, float change)
{
    float frames = frame_time_Frames(frame_time_GetStep());
    float keep = frame_time_Keep(0.9375f, frame_time_GetStep());

    if (frames > 0.0f) {
        change *= 15.0f * (1.0f - keep) / frames;
    }
    return change + last * keep;
}

/* Puts pos and rot on the spline at t, which is first moved from 0 to 1 into 0.001 to 1: pos gets the point
   plus offset, rot the tangent's pitch and heading and a roll, in degrees. rot is read too, for the
   heading and the roll of the last call: the new roll is the last one plus bank times the change of
   heading, a little less, so it dies away once the heading is steady. scale, the object's, is not used. */
void __cdecl math_utility_PlaceOnSpline(hal_spline *spline, hal_vec3 *offset, hal_vec3 *pos, hal_vec3 *rot, float bank,
                                        float scale, float t)
{
    hal_vec3 prev_point;
    hal_vec3 point;
    hal_vec3 tangent;
    hal_vec3 dir;
    hal_matrix inv_heading;
    float old_heading = rot->y;
    float roll;

    (void)scale;
    t = t * 0.999f + 0.001f;
    hal_GetSplinePoint(spline, &prev_point, t - 0.0009f);
    prev_point.x += offset->x;
    prev_point.y += offset->y;
    prev_point.z += offset->z;
    hal_GetSplinePoint(spline, &point, t);
    point.x += offset->x;
    point.y += offset->y;
    point.z += offset->z;
    tangent.x = point.x - prev_point.x;
    tangent.y = point.y - prev_point.y;
    tangent.z = point.z - prev_point.z;
    *pos = point;

    /* the heading, from the tangent laid flat */
    dir = tangent;
    dir.y = 0.0f;
    hal_vec_Normalize(&dir);
    if (dir.x < 0.0f && dir.z < 0.0f) {
        rot->y = (float)(fabs(hal_Asin(-dir.x) * DEG_PER_RAD) - 180.0);
    } else if (dir.x >= 0.0f && dir.z < 0.0f) {
        rot->y = (float)(-fabs(hal_Asin(dir.x) * DEG_PER_RAD) - 180.0);
    } else if (dir.x < 0.0f && dir.z >= 0.0f) {
        rot->y = (float)-fabs(hal_Asin(-dir.x) * DEG_PER_RAD);
    } else {
        rot->y = (float)fabs(hal_Asin(dir.x) * DEG_PER_RAD);
    }

    /* the pitch, from the tangent turned back by the heading */
    hal_mtx_SetRotateY(&inv_heading, -rot->y);
    hal_mtx_TransformPoint(&inv_heading, &tangent, &dir);
    dir.x = 0.0f;
    hal_vec_Normalize(&dir);
    if (dir.y < 0.0f && dir.z < 0.0f) {
        rot->x = (float)(fabs(hal_Asin(-dir.z) * DEG_PER_RAD) - 270.0);
    } else if (dir.y >= 0.0f && dir.z < 0.0f) {
        rot->x = (float)(-fabs(hal_Asin(-dir.z) * DEG_PER_RAD) - 90.0);
    } else if (dir.y < 0.0f && dir.z >= 0.0f) {
        rot->x = (float)(-fabs(hal_Asin(dir.z) * DEG_PER_RAD) - 270.0);
    } else {
        rot->x = (float)(fabs(hal_Asin(dir.z) * DEG_PER_RAD) - 90.0);
    }

    /* the roll: the last one, and the change of heading */
    roll = rot->y - old_heading;
    if (roll > 180.0f) {
        roll -= 360.0f;
    }
    if (roll < -180.0f) {
        roll += 360.0f;
    }
    rot->z = math_utility_Bank(rot->z, roll * bank); /* the original: (roll * bank + rot->z) * 0.9375f */
}

/* Quadratic ease-in and ease-out of t, clamped to 0 to 1. */
float __cdecl math_utility_EaseInOut(float t)
{
    float eased;

    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    if (t <= 0.5f) {
        eased = 2.0f * t * t;
    } else {
        eased = 1.0f - (1.0f - t) * 2.0f * (1.0f - t);
    }
    return eased;
}

/* Tests whether the box min to max, placed by m, can be seen in view. A corner counts (not with edges_only)
   where |x| and |y| are below |z|, in front of the viewer or behind, or where z is 0; an edge counts where
   one of its ends lies beyond the near plane and it is not wholly outside one side of a narrower pyramid.
   The view's own field of view is not used, nor is name. */
bool __cdecl math_utility_IsBoxVisible(hal_view *view, hal_matrix *m, hal_vec3 *min, hal_vec3 *max, bool edges_only,
                                       char *name)
{
    hal_matrix model_view;
    hal_vec3 corners[8];
    hal_vec3 projected;
    byte outcode_a;
    byte outcode_b;
    byte i;

    (void)name;
    hal_mtx_Multiply(&view->matrix, m, &model_view);
    for (i = 0; i < 8; i++) {
        corners[i].x = math_utility_box_corners[i].x < 0.0f ? min->x : max->x;
        corners[i].y = math_utility_box_corners[i].y < 0.0f ? min->y : max->y;
        corners[i].z = math_utility_box_corners[i].z < 0.0f ? min->z : max->z;
        hal_mtx_TransformPoint(&model_view, &corners[i], &corners[i]);
        if (!edges_only) {
            if (corners[i].z != 0.0f) {
                projected.x = 1.0f / corners[i].z * corners[i].x;
                projected.y = 1.0f / corners[i].z * corners[i].y;
                /* note: always about 1, not the depth, so the near test after it passes for any near plane
                   nearer than 1 */
                projected.z = 1.0f / corners[i].z * corners[i].z;
            } else {
                return true;
            }
            if (projected.z > view->near_clip && fabs(projected.x) < 1.0 && fabs(projected.y) < 1.0) {
                return true;
            }
        }
        /* the edges are tested against a pyramid of 3/4 the width and height */
        corners[i].x *= 1.3333334f;
        corners[i].y *= 1.3333334f;
    }

    for (i = 0; i < 12; i++) {
        outcode_a = outcode_b = 0;
        if (corners[math_utility_box_edges[i][0]].z > view->near_clip ||
            corners[math_utility_box_edges[i][1]].z > view->near_clip) {
            if (-corners[math_utility_box_edges[i][0]].z > corners[math_utility_box_edges[i][0]].x) {
                outcode_a |= 1;
            }
            if (corners[math_utility_box_edges[i][0]].x > corners[math_utility_box_edges[i][0]].z) {
                outcode_a |= 2;
            }
            if (-corners[math_utility_box_edges[i][0]].z > corners[math_utility_box_edges[i][0]].y) {
                outcode_a |= 4;
            }
            if (corners[math_utility_box_edges[i][0]].y > corners[math_utility_box_edges[i][0]].z) {
                outcode_a |= 8;
            }
            if (-corners[math_utility_box_edges[i][1]].z > corners[math_utility_box_edges[i][1]].x) {
                outcode_b |= 1;
            }
            if (corners[math_utility_box_edges[i][1]].x > corners[math_utility_box_edges[i][1]].z) {
                outcode_b |= 2;
            }
            if (-corners[math_utility_box_edges[i][1]].z > corners[math_utility_box_edges[i][1]].y) {
                outcode_b |= 4;
            }
            if (corners[math_utility_box_edges[i][1]].y > corners[math_utility_box_edges[i][1]].z) {
                outcode_b |= 8;
            }
            if ((outcode_a & outcode_b) == 0) {
                return true;
            }
        }
    }
    return false;
}

/* Linear interpolation: writes from * (1 - t) + to * t into dst; t must lie within 0 and 1. */
void __cdecl math_utility_LerpVec(hal_vec3 *dst, hal_vec3 *from, hal_vec3 *to, float t)
{
    float from_weight = 1.0f - t;

    if (t < 0.0f || t > 1.0f) {
        _assert("t >= 0.0f && t <= 1.0f", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\math_utility.c", 191);
    }
    dst->x = from->x * from_weight + to->x * t;
    dst->y = from->y * from_weight + to->y * t;
    dst->z = from->z * from_weight + to->z * t;
}
