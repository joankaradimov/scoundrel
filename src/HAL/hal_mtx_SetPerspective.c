#include "rs3d_decls.h"

/* obj@0x568270: the perspective projection matrix, a 4x4, that hal_DrawView makes for each view. The field
   of view is the vertical one, in degrees; z, before any division by w, goes from 0 at the near plane to 1
   at the far plane, and w is the distance over that of the near plane. */

/* Builds a perspective projection matrix in the 4x4 out, cleared first, for a view of fov degrees: z maps to 0 at the
   near plane and 1 at the far plane, w is z/near_clip. */
void __fastcall hal_mtx_SetPerspective(float *out, float fov, float aspect, float near_clip, float far_clip)
{
    double tan_half_fov;
    double scale;
    float depth_range;

    memset(out, 0, 16 * sizeof(float));

    /* fov is in degrees: fov * pi / 360 is half of it in radians; both constants, pi and 1/360, are single-precision */
    tan_half_fov = tan(fov * 3.1415927f * 0.0027777778f);
    /* the 1.0 is a double constant */
    scale = 1.0 / (tan_half_fov * near_clip);
    out[0] = (float)(scale / aspect);           /* [0][0] = 1/(tan(fov/2) * near_clip * aspect) */
    out[5] = (float)scale;                      /* [1][1] = 1/(tan(fov/2) * near_clip) */

    depth_range = far_clip - near_clip;
    out[10] = 1.0f / depth_range;               /* [2][2] */
    out[11] = -(near_clip / depth_range);       /* [2][3] */
    out[14] = 1.0f / near_clip;                 /* [3][2] */
}
