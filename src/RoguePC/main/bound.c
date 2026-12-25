#include "rs3d_decls.h"

/* bound: tests of a ray against an object's model, for shots, collisions, the AI and the camera's line of
   sight. A ray runs from origin to origin + ray, and a hit is given as a fraction of it; the instance's
   bounding sphere is tested first, then the boxes and cylinders of its collision shapes, where the model has
   any. The spheres' places in the world are kept in bound_sphere_cache, an entry for each instance that has
   a slot; object_DrawInstance and object_FreeBoundSphereSlot give the slot back, but for an instance that is
   to keep it, so that the sphere is worked out anew after the object has moved. */

/* hob_collide_shape.kind */
#ifndef HOB_SHAPE_BOX
#define HOB_SHAPE_BOX 0
#endif
#ifndef HOB_SHAPE_CYLINDER
#define HOB_SHAPE_CYLINDER 1
#endif
/* hob_collide_shape.part of the entry that ends a list of shapes */
#ifndef HOB_SHAPES_END
#define HOB_SHAPES_END 0xff
#endif
/* object_inst.flags: the instance's bounding sphere has twice the object's radius */
#ifndef OBJECT_INST_DOUBLE_SPHERE
#define OBJECT_INST_DOUBLE_SPHERE 0x40
#endif

/* Ray origin + t*ray, t up to 1, against an instance: its world bounding sphere first, then its
   collision shapes where it has any. Fills hit when it is not null; 1 on a hit, else 0. For an
   instance without shapes, a ray that starts inside the sphere hits it with a t below 0. */
int __cdecl bound_RayHitInstance(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray, ray_hit *hit)
{
    bound_sphere *sphere;
    float dx, dy, dz;
    float proj;
    float dist2;
    float disc;
    float ray_len;
    float dist;

    sphere = bound_GetWorldSphere(inst);
    dx = sphere->center.x - origin->x;
    dy = sphere->center.y - origin->y;
    dz = sphere->center.z - origin->z;
    proj = dx * ray->x + dy * ray->y + dz * ray->z;
    dist2 = dx * dx + dy * dy + dz * dz;
    if (dist2 > sphere->radius2 && proj < 0.0f)
        return 0;

    disc = (sphere->radius2 - dist2)
         + proj * proj / (ray->x * ray->x + ray->y * ray->y + ray->z * ray->z);
    if (disc > 0.0f) {
        ray_len = (float)sqrt(ray->x * ray->x + ray->y * ray->y + ray->z * ray->z);
        dist = (float)(proj / ray_len - sqrt(disc));
        if (dist <= ray_len) {
            if (inst->obj->collide_shapes == NULL) {
                if (hit != NULL) {
                    hit->t = dist / ray_len;
                    hit->pos.x = ray->x * hit->t + origin->x;
                    hit->pos.y = ray->y * hit->t + origin->y;
                    hit->pos.z = ray->z * hit->t + origin->z;
                    /* note: this normal points into the sphere */
                    hit->normal.x = sphere->center.x - hit->pos.x;
                    hit->normal.y = sphere->center.y - hit->pos.y;
                    hit->normal.z = sphere->center.z - hit->pos.z;
                    hal_vec_Normalize(&hit->normal);
                    hit->dist = (float)sqrt((ray->x * ray->x + ray->y * ray->y + ray->z * ray->z)
                                            * hit->t * hit->t);
                    hit->volume = (float)(4.1887903f * sphere->radius2 * sqrt(sphere->radius2));
                    hit->part_name = NULL;
                }
                return 1;
            }
            if (bound_RayHitShapes(inst, origin, ray, hit))
                return 1;
        }
    }
    return 0;
}

/* Ray origin + t*ray against the instance's collision shapes, each in its part's world matrix: a
   box between the corners lo and hi, by its three pairs of faces, or an upright cylinder that
   reaches down from lo, the center of its upper end (y points down), with its height in hi.x and its
   squared radius in hi.y, by its caps and its side. Fills hit for the first shape of the list that
   is hit, not the nearest, when hit is not null; 1 on a hit, else 0. */
int __cdecl bound_RayHitShapes(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray, ray_hit *hit)
{
    hob_collide_shape *shape;
    hob_part_name *part_name;
    hal_matrix *mtx;
    hal_matrix mtx_buf[2];
    uint part;
    int face;               /* 0 to 2: the lo faces, 3 to 5: the hi faces */
    float t_near, t_far;
    float t_lo, t_hi;
    hal_vec3 rel;           /* the lo corner, or the cylinder's upper end, from the ray's origin */
    hal_vec3 pt;            /* the hi corner from the ray's origin, or the cylinder's upper end */
    float nx, ny, nz;
    float speed;
    float scale;
    float bottom;           /* the height of the cylinder's lower end, from the ray's origin */
    float radius2;
    float off_x;
    float dot, dist2;
    float len2, len;
    float disc;
    float t;

    part = 0;
    mtx = &inst->parts[0].matrix;
    for (shape = inst->obj->collide_shapes; shape->part != HOB_SHAPES_END; shape++) {
        if (shape->part != part) {
            part = shape->part;
            mtx = bound_GetNodeWorldMatrix(&inst->parts[part], mtx_buf);
        }

        if (shape->kind == HOB_SHAPE_BOX) {
            hal_mtx_TransformPoint(mtx, &shape->lo, &rel);
            rel.x -= origin->x;
            rel.y -= origin->y;
            rel.z -= origin->z;
            hal_mtx_TransformPoint(mtx, &shape->hi, &pt);
            pt.x -= origin->x;
            pt.y -= origin->y;
            pt.z -= origin->z;

            /* the faces across the box's x axis */
            nz = (float)(1.0 / sqrt(mtx->rot[0] * mtx->rot[0] + mtx->rot[3] * mtx->rot[3]
                                    + mtx->rot[6] * mtx->rot[6]));
            nx = nz * mtx->rot[0];
            ny = mtx->rot[3] * nz;
            nz *= mtx->rot[6];
            speed = nx * ray->x + ny * ray->y + nz * ray->z;
            if (speed != 0.0f) {
                if (speed >= 0.0f) {
                    t_near = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    t_far = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    face = 0;
                } else {
                    t_far = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    t_near = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    face = 3;
                }
            } else {
                t_lo = nx * rel.x + ny * rel.y + nz * rel.z;
                t_hi = nx * pt.x + ny * pt.y + nz * pt.z;
                if ((t_lo >= 0.0f && t_hi >= 0.0f) || (t_lo < 0.0f && t_hi < 0.0f))
                    continue;
                t_far = 10000.0f;
                t_near = -10000.0f;
                face = ray->y != 0.0f ? 1 : 2;
            }

            /* across its y axis */
            nz = (float)(1.0 / sqrt(mtx->rot[1] * mtx->rot[1] + mtx->rot[4] * mtx->rot[4]
                                    + mtx->rot[7] * mtx->rot[7]));
            nx = nz * mtx->rot[1];
            ny = mtx->rot[4] * nz;
            nz *= mtx->rot[7];
            speed = nx * ray->x + ny * ray->y + nz * ray->z;
            if (speed != 0.0f) {
                if (speed >= 0.0f) {
                    t_lo = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    if (t_lo > t_near) {
                        t_near = t_lo;
                        face = 1;
                    }
                    t_hi = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    if (t_hi < t_far)
                        t_far = t_hi;
                } else {
                    t_lo = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    if (t_lo < t_far)
                        t_far = t_lo;
                    t_hi = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    if (t_hi > t_near) {
                        t_near = t_hi;
                        face = 4;
                    }
                }
                if (t_far < t_near)
                    continue;
            } else {
                t_lo = nx * rel.x + ny * rel.y + nz * rel.z;
                t_hi = nx * pt.x + ny * pt.y + nz * pt.z;
                if ((t_lo >= 0.0f && t_hi >= 0.0f) || (t_lo < 0.0f && t_hi < 0.0f))
                    continue;
            }

            /* across its z axis */
            nz = (float)(1.0 / sqrt(mtx->rot[2] * mtx->rot[2] + mtx->rot[5] * mtx->rot[5]
                                    + mtx->rot[8] * mtx->rot[8]));
            nx = nz * mtx->rot[2];
            ny = mtx->rot[5] * nz;
            nz *= mtx->rot[8];
            speed = nx * ray->x + ny * ray->y + nz * ray->z;
            if (speed != 0.0f) {
                if (speed >= 0.0f) {
                    t_lo = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    if (t_lo > t_near) {
                        t_near = t_lo;
                        face = 2;
                    }
                    t_hi = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    if (t_hi < t_far)
                        t_far = t_hi;
                } else {
                    t_lo = (nx * rel.x + ny * rel.y + nz * rel.z) / speed;
                    if (t_lo < t_far)
                        t_far = t_lo;
                    t_hi = (nx * pt.x + ny * pt.y + nz * pt.z) / speed;
                    if (t_hi > t_near) {
                        t_near = t_hi;
                        face = 5;
                    }
                }
            } else {
                t_lo = nx * rel.x + ny * rel.y + nz * rel.z;
                t_hi = nx * pt.x + ny * pt.y + nz * pt.z;
                if ((t_lo >= 0.0f && t_hi >= 0.0f) || (t_lo < 0.0f && t_hi < 0.0f))
                    continue;
            }

            if (t_far > t_near && t_near <= 1.0f && t_far >= 0.0f) {
                if (hit == NULL)
                    return 1;
                if (t_near < 0.0f) {
                    /* the ray starts inside the box */
                    t_near = 0.0f;
                    hal_vec_NormalizeCopy(&hit->normal, ray);
                    hit->pos = *origin;
                    hit->dist = 0.0f;
                    hit->t = 0.0f;
                } else {
                    if (face >= 3) {
                        face -= 3;
                        scale = (float)(-1.0 / sqrt(mtx->rot[face] * mtx->rot[face]
                                                    + mtx->rot[face + 3] * mtx->rot[face + 3]
                                                    + mtx->rot[face + 6] * mtx->rot[face + 6]));
                    } else {
                        scale = (float)(1.0 / sqrt(mtx->rot[face] * mtx->rot[face]
                                                   + mtx->rot[face + 3] * mtx->rot[face + 3]
                                                   + mtx->rot[face + 6] * mtx->rot[face + 6]));
                    }
                    hit->normal.x = mtx->rot[face] * scale;
                    hit->normal.y = mtx->rot[face + 3] * scale;
                    hit->normal.z = mtx->rot[face + 6] * scale;
                    hit->t = t_near;
                    hit->pos.x = ray->x * t_near + origin->x;
                    hit->pos.y = ray->y * t_near + origin->y;
                    hit->pos.z = ray->z * t_near + origin->z;
                }
                hit->dist = (float)(t_near * sqrt(ray->x * ray->x + ray->y * ray->y
                                                  + ray->z * ray->z));
                /* the box's edges in the world */
                rel.x = (float)((shape->hi.x - shape->lo.x)
                                * sqrt(mtx->rot[0] * mtx->rot[0] + mtx->rot[3] * mtx->rot[3]
                                       + mtx->rot[6] * mtx->rot[6]));
                rel.y = (float)((shape->hi.y - shape->lo.y)
                                * sqrt(mtx->rot[1] * mtx->rot[1] + mtx->rot[4] * mtx->rot[4]
                                       + mtx->rot[7] * mtx->rot[7]));
                rel.z = (float)((shape->hi.z - shape->lo.z)
                                * sqrt(mtx->rot[2] * mtx->rot[2] + mtx->rot[5] * mtx->rot[5]
                                       + mtx->rot[8] * mtx->rot[8]));
                hit->volume = rel.x * rel.y * rel.z;
                goto found;
            }
        } else if (shape->kind == HOB_SHAPE_CYLINDER) {
            hal_mtx_TransformPoint(mtx, &shape->lo, &pt);
            rel.x = pt.x - origin->x;
            rel.y = pt.y - origin->y;
            rel.z = pt.z - origin->z;
            scale = (float)sqrt(mtx->rot[1] * mtx->rot[1] + mtx->rot[4] * mtx->rot[4]
                                + mtx->rot[7] * mtx->rot[7]);
            bottom = shape->hi.x * scale + rel.y;
            radius2 = (mtx->rot[0] * mtx->rot[0] + mtx->rot[3] * mtx->rot[3]
                       + mtx->rot[6] * mtx->rot[6]) * shape->hi.y;

            /* the caps */
            if (ray->y != 0.0f) {
                t_lo = rel.y / ray->y;
                t_hi = bottom / ray->y;
                if (t_lo < t_hi) {
                    t_near = t_lo;
                    t_far = t_hi;
                } else {
                    t_near = t_hi;
                    t_far = t_lo;
                }
                if (t_near > 0.0f && t_near < 1.0f) {
                    off_x = rel.x - ray->x * t_near;
                    /* note: the program keeps this offset in the variable of the lower cap's height,
                       so a ray that misses the cap tests and measures the inside case below with
                       the offset */
                    bottom = rel.z - ray->z * t_near;
                    dist2 = off_x * off_x + bottom * bottom;
                    if (dist2 < radius2) {
                        if (hit == NULL)
                            return 1;
                        hit->t = t_near;
                        hit->pos.x = ray->x * t_near + origin->x;
                        hit->pos.y = ray->y * t_near + origin->y;
                        hit->pos.z = ray->z * t_near + origin->z;
                        hit->normal.x = 0.0f;
                        hit->normal.z = 0.0f;
                        hit->normal.y = ray->y < 0.0f ? -1.0f : 1.0f;
                        hit->dist = (float)(t_near * sqrt(ray->x * ray->x + ray->y * ray->y
                                                          + ray->z * ray->z));
                        hit->volume = (float)(3.1415927f * radius2 * shape->hi.x
                                              * sqrt(mtx->rot[1] * mtx->rot[1]
                                                     + mtx->rot[4] * mtx->rot[4]
                                                     + mtx->rot[7] * mtx->rot[7]));
                        goto found;
                    }
                }
            } else {
                if (rel.y > 0.0f || bottom < 0.0f)
                    continue;
                t_near = -1000.0f;
                t_far = 1000.0f;
            }

            dot = rel.x * ray->x + rel.z * ray->z;
            dist2 = rel.x * rel.x + rel.z * rel.z;
            if (dist2 < radius2 && rel.y < 0.0f && bottom >= 0.0f) {
                /* the ray starts inside the cylinder */
                if (hit == NULL)
                    return 1;
                hit->dist = 0.0f;
                hit->t = 0.0f;
                hit->pos = *origin;
                hit->normal.x = rel.x;
                hit->normal.z = rel.z;
                hit->normal.y = 0.0f;
                hal_vec_Normalize(&hit->normal);
                hit->volume = 3.1415927f * radius2 * (bottom - rel.y);
                goto found;
            }

            /* the side */
            if (dist2 > radius2 && dot < 0.0f)
                continue;
            len2 = ray->x * ray->x + ray->z * ray->z;
            if (len2 == 0.0f)
                continue;
            disc = (radius2 - dist2) + dot * dot / len2;
            if (disc > 0.0f) {
                len = (float)sqrt(len2);
                disc = (float)sqrt(disc);
                t = (dot / len - disc) / len;
                if (t >= 0.0f && t < 1.0f && t > t_near && t < t_far) {
                    if (hit == NULL)
                        return 1;
                    hit->t = t;
                    hit->pos.x = ray->x * t + origin->x;
                    hit->pos.y = ray->y * t + origin->y;
                    hit->pos.z = ray->z * t + origin->z;
                    hit->normal.x = pt.x - hit->pos.x;
                    hit->normal.y = 0.0f;
                    hit->normal.z = pt.z - hit->pos.z;
                    hal_vec_Normalize(&hit->normal);
                    hit->dist = (float)(t * sqrt(ray->x * ray->x + ray->y * ray->y
                                                 + ray->z * ray->z));
                    hit->volume = (float)(3.1415927f * radius2 * shape->hi.x
                                          * sqrt(mtx->rot[1] * mtx->rot[1]
                                                 + mtx->rot[4] * mtx->rot[4]
                                                 + mtx->rot[7] * mtx->rot[7]));
                    goto found;
                }
            }
        } else {
            break;
        }
    }
    return 0;

found:
    hit->part_name = NULL;
    part_name = inst->obj->part_names;
    if (part_name != NULL) {
        for (; part_name->name[0] != '\0'; part_name++) {
            if (part_name->index == part) {
                hit->part_name = part_name->name;
                break;
            }
        }
    }
    return 1;
}

/* The node's world matrix: its own where it has no parent, else the product up through its parents,
   built in turn in the two matrices at tmp. */
hal_matrix * __cdecl bound_GetNodeWorldMatrix(hal_node *node, hal_matrix *tmp)
{
    uint depth;
    hal_matrix *prev;
    hal_matrix *world;

    depth = 0;
    if (node->parent == NULL)
        return &node->matrix;

    /* the node has a parent, so the loop runs at least once and sets world */
    prev = &node->matrix;
    while ((node = node->parent) != NULL) {
        depth++;
        world = &tmp[depth & 1];
        hal_mtx_Multiply(&node->matrix, prev, world);
        prev = world;
    }
    return world;
}

/* The instance's world bounding sphere: the cached one its slot names, a new cache entry from the
   stack of free slots, or the shared temporary when none is free. */
bound_sphere * __cdecl bound_GetWorldSphere(object_inst *inst)
{
    bound_sphere *sphere;

    if (inst->slot == 0) {
        if (bound_sphere_free_count > 0) {
            inst->slot = bound_sphere_free[bound_sphere_free_count];
            bound_sphere_free_count--;
            sphere = &bound_sphere_cache[inst->slot - 1];
            hal_mtx_TransformPoint(&inst->parts[0].matrix, &inst->obj->bound_center,
                                   &sphere->center);
            sphere->radius2 = (inst->parts[0].matrix.rot[1] * inst->parts[0].matrix.rot[1]
                               + inst->parts[0].matrix.rot[4] * inst->parts[0].matrix.rot[4]
                               + inst->parts[0].matrix.rot[7] * inst->parts[0].matrix.rot[7])
                            * ((inst->flags & OBJECT_INST_DOUBLE_SPHERE) ? inst->obj->bound_radius2 * 4.0f
                                                    : inst->obj->bound_radius2);
            return sphere;
        }
        hal_mtx_TransformPoint(&inst->parts[0].matrix, &inst->obj->bound_center,
                               &bound_sphere_temp.center);
        bound_sphere_temp.radius2 = (inst->parts[0].matrix.rot[1] * inst->parts[0].matrix.rot[1]
                                     + inst->parts[0].matrix.rot[4] * inst->parts[0].matrix.rot[4]
                                     + inst->parts[0].matrix.rot[7] * inst->parts[0].matrix.rot[7])
                                  * ((inst->flags & OBJECT_INST_DOUBLE_SPHERE) ? inst->obj->bound_radius2 * 4.0f
                                                          : inst->obj->bound_radius2);
        return &bound_sphere_temp;
    }
    return &bound_sphere_cache[inst->slot - 1];
}

/* How far along origin to origin + ray the ray enters the instance's world bounding sphere, as a
   fraction of the ray, or -1 when it does not. Below 0 too when the ray starts inside the sphere. */
float __cdecl bound_GetRaySphereEntry(object_inst *inst, hal_vec3 *origin, hal_vec3 *ray)
{
    bound_sphere *sphere;
    float dx, dy, dz;
    float proj;
    float dist2;
    float disc;
    float ray_len;
    float dist;

    sphere = bound_GetWorldSphere(inst);
    dx = sphere->center.x - origin->x;
    dy = sphere->center.y - origin->y;
    dz = sphere->center.z - origin->z;
    proj = dx * ray->x + dy * ray->y + dz * ray->z;
    dist2 = dx * dx + dy * dy + dz * dz;
    if (dist2 > sphere->radius2 && proj < 0.0f)
        return -1.0f;

    disc = (sphere->radius2 - dist2)
         + proj * proj / (ray->x * ray->x + ray->y * ray->y + ray->z * ray->z);
    if (disc > 0.0f) {
        ray_len = (float)sqrt(ray->x * ray->x + ray->y * ray->y + ray->z * ray->z);
        dist = (float)(proj / ray_len - sqrt(disc));
        if (dist <= ray_len)
            return dist / ray_len;
    }
    return -1.0f;
}

/* The world position of the instance's bounding-sphere centre. */
void __cdecl bound_GetWorldCenter(object_inst *inst, hal_vec3 *out)
{
    hal_mtx_TransformPoint(&inst->parts[0].matrix, &inst->obj->bound_center, out);
}
