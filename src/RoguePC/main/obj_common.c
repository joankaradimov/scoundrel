#include "rs3d_decls.h"

/* obj_common: the placement of an object in the world: its position, the unit vectors dir (ahead) and down
   at right angles to each other, and its velocity. The functions turn the record obj_common into a matrix,
   with a scale, and back, set or read its direction as angles in degrees, and make the two vectors
   perpendicular again after a change; none of them touches the velocity. */

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* Snaps a component to zero where its magnitude is below 1e-7. */
#define SNAP_TO_ZERO(v) if (fabs(v) < 1e-7f) (v) = 0.0f

/* Builds m from an obj_common: rotation columns down x dir, down and dir, each times scale,
   translation pos. */
void __cdecl obj_common_MakeMatrix(hal_matrix *m, obj_common *common, float scale)
{
    m->rot[0] = (common->down.y * common->dir.z - common->down.z * common->dir.y) * scale;
    m->rot[3] = (common->down.z * common->dir.x - common->down.x * common->dir.z) * scale;
    m->rot[6] = (common->down.x * common->dir.y - common->down.y * common->dir.x) * scale;
    m->rot[1] = common->down.x * scale;
    m->rot[4] = common->down.y * scale;
    m->rot[7] = common->down.z * scale;
    m->rot[2] = common->dir.x * scale;
    m->rot[5] = common->dir.y * scale;
    m->rot[8] = common->dir.z * scale;
    m->pos[0] = common->pos.x;
    m->pos[1] = common->pos.y;
    m->pos[2] = common->pos.z;
}

/* The same with a scale per axis: x scales the column down x dir, y down and z dir. */
void __cdecl obj_common_MakeMatrixPerAxis(hal_matrix *m, obj_common *common, hal_vec3 *scale)
{
    m->rot[0] = (common->down.y * common->dir.z - common->down.z * common->dir.y) * scale->x;
    m->rot[3] = (common->down.z * common->dir.x - common->down.x * common->dir.z) * scale->x;
    m->rot[6] = (common->down.x * common->dir.y - common->down.y * common->dir.x) * scale->x;
    m->rot[1] = common->down.x * scale->y;
    m->rot[4] = common->down.y * scale->y;
    m->rot[7] = common->down.z * scale->y;
    m->rot[2] = common->dir.x * scale->z;
    m->rot[5] = common->dir.y * scale->z;
    m->rot[8] = common->dir.z * scale->z;
    m->pos[0] = common->pos.x;
    m->pos[1] = common->pos.y;
    m->pos[2] = common->pos.z;
}

/* The inverse of obj_common_MakeMatrix: takes pos, dir and down from m and orthonormalizes the
   pair, which drops the matrix's scale. */
void __cdecl obj_common_SetFromMatrix(obj_common *common, hal_matrix *m)
{
    common->pos.x = m->pos[0];
    common->pos.y = m->pos[1];
    common->pos.z = m->pos[2];
    common->dir.x = m->rot[2];
    common->dir.y = m->rot[5];
    common->dir.z = m->rot[8];
    common->down.x = m->rot[1];
    common->down.y = m->rot[4];
    common->down.z = m->rot[7];
    obj_common_Orthonormalize(common);
}

/* Normalizes dir, then makes down a unit vector perpendicular to it. */
void __cdecl obj_common_Orthonormalize(obj_common *common)
{
    hal_vec3 side;

    hal_vec_Normalize(&common->dir);
    hal_vec_Cross(&side, &common->down, &common->dir);
    hal_vec_Normalize(&side);
    hal_vec_Cross(&common->down, &common->dir, &side);
}

/* Orthonormalizes dir and down, then snaps each of their components that is nearly zero to zero. */
void __cdecl obj_common_OrthonormalizeSnap(obj_common *common)
{
    obj_common_Orthonormalize(common);
    SNAP_TO_ZERO(common->dir.x);
    SNAP_TO_ZERO(common->dir.y);
    SNAP_TO_ZERO(common->dir.z);
    SNAP_TO_ZERO(common->down.x);
    SNAP_TO_ZERO(common->down.y);
    SNAP_TO_ZERO(common->down.z);
}

/* Sets dir and down from rotation angles in degrees, applied about x, then y, then z. */
void __cdecl obj_common_SetAngles(obj_common *common, float x, float y, float z)
{
    hal_matrix mtx;

    hal_mtx_SetRotateX(&mtx, x);
    hal_mtx_RotateY(&mtx, y);
    hal_mtx_RotateZ(&mtx, z);
    common->dir.x = mtx.rot[2];
    common->dir.y = mtx.rot[5];
    common->dir.z = mtx.rot[8];
    common->down.x = mtx.rot[1];
    common->down.y = mtx.rot[4];
    common->down.z = mtx.rot[7];
}

/* Converts dir and down to angles in degrees from which obj_common_SetAngles makes the same dir:
   hpr[1] the heading about y, hpr[0] the pitch left once the heading is undone, and hpr[2] the
   roll, which is only ever 0 or, upside down, 180. With 180 the other two are negated, since
   obj_common_SetAngles applies the roll last. */
void __cdecl obj_common_GetAngles(obj_common *common, float *hpr)
{
    hal_matrix mtx;
    hal_vec3 rotated;
    hal_vec3 down;

    hpr[1] = hal_Atan2(common->dir.x, common->dir.z) * DEG_PER_RAD;
    hal_mtx_SetRotateY(&mtx, -hpr[1]);
    hal_mtx_TransformPoint(&mtx, &common->dir, &rotated);
    hal_mtx_TransformPoint(&mtx, &common->down, &down);
    rotated.x = 0.0f;
    hpr[0] = -hal_Atan2(rotated.y, rotated.z) * DEG_PER_RAD;
    hal_mtx_SetRotateX(&mtx, -hpr[0]);
    hal_mtx_TransformPoint(&mtx, &down, &rotated);
    if (rotated.y < 0.0f) {
        hpr[2] = 180.0f;
        hpr[0] = -hpr[0];
        hpr[1] = -hpr[1];
    } else {
        hpr[2] = 0.0f;
    }
}

/* Unused: returns 1 when point lies in the axis-aligned box from an L3D record's position to
   position + scaling, 0 when not; the y range counts only when ignore_y is zero. */
int __cdecl obj_common_IsPointInBox(hal_vec3 *point, l3d_object *box, int ignore_y)
{
    if (point->x < box->position.x)
        return 0;
    if (box->position.x + box->scaling.x < point->x)
        return 0;
    if (point->z < box->position.z)
        return 0;
    if (box->position.z + box->scaling.z < point->z)
        return 0;
    if (!ignore_y) {
        if (point->y < box->position.y)
            return 0;
        if (box->position.y + box->scaling.y < point->y)
            return 0;
    }
    return 1;
}
