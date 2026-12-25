#include "rs3d_decls.h"

/* obj@0x569100: the HAL's visibility test, whether a sphere or a point lies at least partly in a view, which
   the game asks before it draws an object or an effect; it also gives the distance into the view. The near
   plane hides nothing: what lies between it and the eye can be in view. The module keeps the cotangent of
   half the field of view it last computed, for as long as the views it is asked about have the same one. */

/* half a degree in radians: pi / 360 */
#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif

/* Returns whether a sphere (a point when radius is 0) transformed by m (NULL: the view's matrix)
   reaches into the view's frustum, storing its center's view depth in *depth, whatever the result,
   when depth is not NULL. near_clip refuses nothing: a sphere whose center is nearer is tested as if
   its center lay at near_clip, a point where it is. The sphere is tested as a circle against the
   view's rectangle, both on the projection plane. */
bool __fastcall hal_IsSphereVisible(hal_view *view, hal_matrix *m, hal_vec3 *center, float radius,
                                    float *depth)
{
    hal_vec3 pos;
    hal_vec3 diag;
    double half_fov;
    double cot;
    double scale;
    double aspect;
    double proj_radius;
    double right;    /* the rectangle's right edge, from the circle's center */
    float proj_x;
    float proj_y;
    float left;
    float bottom;
    float top;

    if (m == NULL) {
        m = &view->matrix;
    }
    hal_mtx_TransformPoint(m, center, &pos);
    if (depth != NULL) {
        *depth = pos.z;
    }

    if (radius != 0.0f) {
        hal_mtx_TransformVector(m, &hal_vis_diag, &diag);
        radius = (float)(sqrt(diag.z * diag.z + diag.y * diag.y + diag.x * diag.x) * radius);
        if (pos.z + radius <= 0.0f) {
            return false;
        }
        if (pos.z < view->near_clip) {
            pos.z = view->near_clip;
        }
        if (pos.z - radius >= view->far_clip) {
            return false;
        }

        /* the cotangent of half the field of view, kept from the last call */
        if (view->fov == hal_vis_fov) {
            cot = hal_vis_cot;
        } else {
            hal_vis_fov = view->fov;
            half_fov = view->fov * HALF_DEG_TO_RAD;
            cot = cos(half_fov) / sin(half_fov);
            hal_vis_cot = (float)cot;
        }

        scale = cot / pos.z;
        proj_x = (float)(pos.x * scale);
        proj_y = (float)(pos.y * scale);
        proj_radius = scale * radius;
        aspect = (double)view->width / view->height
                 * ((double)hal_display_height / hal_screen_width) * hal_aspect;
        left = (float)(-aspect - proj_x);
        bottom = -1.0f - proj_y;
        right = aspect - proj_x;
        top = 1.0f - proj_y;

        if (right < 0.0) {
            if (top < 0.0f) {
                return proj_radius * proj_radius > right * right + top * top;
            }
            if (bottom > 0.0f) {
                return proj_radius * proj_radius > right * right + bottom * bottom;
            }
            return proj_radius > fabs(right);
        }
        if (left > 0.0f) {
            if (top < 0.0f) {
                return proj_radius * proj_radius > left * left + top * top;
            }
            if (bottom > 0.0f) {
                return proj_radius * proj_radius > left * left + bottom * bottom;
            }
            return left < proj_radius;
        }
        if (top < 0.0f) {
            return proj_radius > fabs(top);
        }
        if (bottom > 0.0f) {
            return bottom < proj_radius;
        }
        return true;
    }

    if (pos.z <= 0.0f || pos.z >= view->far_clip) {
        return false;
    }
    if (view->fov == hal_vis_fov) {
        cot = hal_vis_cot;
    } else {
        hal_vis_fov = view->fov;
        half_fov = view->fov * HALF_DEG_TO_RAD;
        cot = cos(half_fov) / sin(half_fov);
        hal_vis_cot = (float)cot;
    }
    scale = cot / pos.z;
    aspect = (double)view->width / view->height
             * ((double)hal_display_height / hal_screen_width) * hal_aspect;
    proj_x = (float)(pos.x * scale / aspect);
    proj_y = (float)(pos.y * scale);
    return proj_x > -1.0f && proj_x < 1.0f && proj_y > -1.0f && proj_y < 1.0f;
}
