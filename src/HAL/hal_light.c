#include "rs3d_decls.h"

/* hal_light: the HAL's lighting, done in software for both back ends: the display list's light commands fill
   it, and it works out the colours of a face's vertices when the face is drawn. A view's lights are copies
   in 32 records, on a list of the view's own lights and one of the lights of the mesh being drawn; the rest
   are on a free list. For each mesh the lights are transformed by the inverse of the mesh's matrix in the
   world, so that they are summed in the space of its vertices and normals. The sums are cached by the
   normal's index until the next light matrix comes, so vertices that share a normal also share what a point
   or spot light gave the first of them. */

/* hal_light.type */
#define LIGHT_AMBIENT 0
#define LIGHT_DIRECTIONAL 1
#define LIGHT_POINT 2
#define LIGHT_SPOT 3

/* the flags of hal_LightVertices, a face's own; with neither of the last two one vertex is lit, whatever
   HAL_FACE_QUAD says */
#define HAL_FACE_QUAD 0x8            /* four vertices, not three */
#define HAL_FACE_VERTEX_COLORS 0x10  /* a colour per vertex, not one for all */
#define HAL_FACE_VERTEX_NORMALS 0x20 /* a normal per vertex, not one for all */

#define LIGHT_NUM 32
#define LIGHT_CACHE_MASK 0x3ff
#define FIXED_8_SCALE 0.00390625f       /* 1 / 256 */
#define HALF_DEG_TO_RAD 0.008726646f    /* pi / 360 */

/* Lights one vertex, or the 3 or 4 vertices of a triangle or quad: sums the lights of both light
   lists for each vertex normal (cached per normal) and scales the vertex colours into colors, 4
   floats per vertex. */
void __fastcall hal_LightVertices(float *colors, ushort *positions, uchar *vertex_colors, ushort *normals, uint flags)
{
    int last_vertex;
    uint color_per_vertex;
    uint normal_per_vertex;
    int vertex;
    uchar *color;
    uint normal_index;
    int cache_slot;
    uint cache_bit;
    int cache_word;
    float spec_exponent;
    float ambient[3];
    float diffuse[3];
    float specular[3];
    int light_list;
    hal_light *light;
    hal_vec3 *float_vecs;
    short (*fixed_vecs)[4];
    hal_vec3 *normal;
    hal_vec3 normal_buf;
    hal_vec3 *position;
    hal_vec3 position_buf;
    hal_vec3 light_dir;
    float dist;
    float n_dot_l;
    float atten;
    float scale;
    float lit_r;
    float lit_g;
    float lit_b;

    if (flags & (HAL_FACE_VERTEX_COLORS | HAL_FACE_VERTEX_NORMALS)) {
        last_vertex = ((flags & HAL_FACE_QUAD) | 0x10) >> 3;
    } else {
        last_vertex = 0;
    }

    color_per_vertex = flags & HAL_FACE_VERTEX_COLORS;
    normal_per_vertex = flags & HAL_FACE_VERTEX_NORMALS;
    for (vertex = 0; vertex <= last_vertex; vertex++) {
        color = &vertex_colors[(color_per_vertex ? vertex : 0) * 4];
        colors[0] = (float)color[0];
        colors[1] = (float)color[1];
        colors[2] = (float)color[2];
        colors[3] = (float)color[3];

        normal_index = normals[normal_per_vertex ? vertex : 0];
        spec_exponent = (float)hal_light_params->spec_exponent;
        cache_slot = normal_index & LIGHT_CACHE_MASK;
        cache_bit = 1 << (cache_slot & 0x1f);
        cache_word = cache_slot >> 5;

        /* note: the sums are kept by the normal alone, so the vertices that share one also share what the
           point and spot lights gave at the position of the first of them */
        if ((hal_light_cache_valid[cache_word] & cache_bit) &&
            hal_light_cache[cache_slot].normal_index == normal_index &&
            (hal_light_cache[cache_slot].spec_exponent == spec_exponent || hal_light_params->specular == 0.0f)) {
            ambient[0] = hal_light_cache[cache_slot].ambient[0];
            ambient[1] = hal_light_cache[cache_slot].ambient[1];
            ambient[2] = hal_light_cache[cache_slot].ambient[2];
            diffuse[0] = hal_light_cache[cache_slot].diffuse[0];
            diffuse[1] = hal_light_cache[cache_slot].diffuse[1];
            diffuse[2] = hal_light_cache[cache_slot].diffuse[2];
            specular[0] = hal_light_cache[cache_slot].specular[0];
            specular[1] = hal_light_cache[cache_slot].specular[1];
            specular[2] = hal_light_cache[cache_slot].specular[2];
        } else {
            diffuse[0] = diffuse[1] = diffuse[2] = 0.0f;
            ambient[0] = ambient[1] = ambient[2] = 0.0f;
            specular[0] = specular[1] = specular[2] = 0.0f;

            for (light_list = 0; light_list < 2; light_list++) {
                /* note: no default, as in the program; light_list is only 0 or 1, so light is always set */
                switch (light_list) {
                case 0:
                    light = hal_view_lights;
                    break;
                case 1:
                    light = hal_local_lights;
                    break;
                }
                for (; light != NULL; light = light->next) {
                    switch (light->type) {
                    case LIGHT_AMBIENT:
                        ambient[0] += light->color[0];
                        ambient[1] += light->color[1];
                        ambient[2] += light->color[2];
                        break;

                    case LIGHT_DIRECTIONAL:
                        if (hal_light_norm_float) {
                            float_vecs = hal_light_normals;
                            normal = &float_vecs[normal_index];
                        } else {
                            fixed_vecs = hal_light_normals;
                            normal = &normal_buf;
                            normal_buf.x = (float)fixed_vecs[normal_index][0] * FIXED_8_SCALE;
                            normal_buf.y = (float)fixed_vecs[normal_index][1] * FIXED_8_SCALE;
                            normal_buf.z = (float)fixed_vecs[normal_index][2] * FIXED_8_SCALE;
                        }
                        n_dot_l = light->model_dir.z * normal->z + light->model_dir.y * normal->y +
                                  light->model_dir.x * normal->x;
                        if (n_dot_l > 0.0f) {
                            diffuse[0] = n_dot_l * light->color[0] + diffuse[0];
                            diffuse[1] = n_dot_l * light->color[1] + diffuse[1];
                            diffuse[2] = n_dot_l * light->color[2] + diffuse[2];
                            scale = n_dot_l / (spec_exponent - n_dot_l * spec_exponent + n_dot_l);
                            specular[0] = scale * light->color[0] + specular[0];
                            specular[1] = scale * light->color[1] + specular[1];
                            specular[2] = scale * light->color[2] + specular[2];
                        }
                        break;

                    case LIGHT_POINT:
                        if (hal_light_norm_float) {
                            float_vecs = hal_light_normals;
                            normal = &float_vecs[normal_index];
                        } else {
                            fixed_vecs = hal_light_normals;
                            normal = &normal_buf;
                            normal_buf.x = (float)fixed_vecs[normal_index][0] * FIXED_8_SCALE;
                            normal_buf.y = (float)fixed_vecs[normal_index][1] * FIXED_8_SCALE;
                            normal_buf.z = (float)fixed_vecs[normal_index][2] * FIXED_8_SCALE;
                        }
                        if (hal_light_pos_float) {
                            float_vecs = hal_light_positions;
                            position = &float_vecs[*positions];
                        } else {
                            fixed_vecs = hal_light_positions;
                            position = &position_buf;
                            position_buf.x = (float)fixed_vecs[*positions][0] * FIXED_8_SCALE;
                            position_buf.y = (float)fixed_vecs[*positions][1] * FIXED_8_SCALE;
                            position_buf.z = (float)fixed_vecs[*positions][2] * FIXED_8_SCALE;
                        }
                        light_dir.x = position->x - light->model_pos.x;
                        light_dir.y = position->y - light->model_pos.y;
                        light_dir.z = position->z - light->model_pos.z;
                        dist = hal_vec_Normalize(&light_dir);
                        if (light->radius != 0.0f && dist >= light->model_radius) {
                            break;
                        }
                        n_dot_l = light_dir.z * normal->z + light_dir.y * normal->y + light_dir.x * normal->x;
                        if (!(n_dot_l > 0.0f)) {
                            break;
                        }
                        if (light->radius != 0.0f) {
                            atten = (light->model_radius - dist) / light->model_radius;
                            scale = atten * n_dot_l;
                        } else {
                            atten = 1.0f;
                            scale = n_dot_l;
                        }
                        diffuse[0] = scale * light->color[0] + diffuse[0];
                        diffuse[1] = scale * light->color[1] + diffuse[1];
                        diffuse[2] = scale * light->color[2] + diffuse[2];
                        scale = n_dot_l / (spec_exponent - n_dot_l * spec_exponent + n_dot_l) * atten;
                        specular[0] = scale * light->color[0] + specular[0];
                        specular[1] = scale * light->color[1] + specular[1];
                        specular[2] = scale * light->color[2] + specular[2];
                        break;

                    case LIGHT_SPOT:
                        if (hal_light_norm_float) {
                            float_vecs = hal_light_normals;
                            normal = &float_vecs[normal_index];
                        } else {
                            fixed_vecs = hal_light_normals;
                            normal = &normal_buf;
                            normal_buf.x = (float)fixed_vecs[normal_index][0] * FIXED_8_SCALE;
                            normal_buf.y = (float)fixed_vecs[normal_index][1] * FIXED_8_SCALE;
                            normal_buf.z = (float)fixed_vecs[normal_index][2] * FIXED_8_SCALE;
                        }
                        if (hal_light_pos_float) {
                            float_vecs = hal_light_positions;
                            position = &float_vecs[*positions];
                        } else {
                            fixed_vecs = hal_light_positions;
                            position = &position_buf;
                            position_buf.x = (float)fixed_vecs[*positions][0] * FIXED_8_SCALE;
                            position_buf.y = (float)fixed_vecs[*positions][1] * FIXED_8_SCALE;
                            position_buf.z = (float)fixed_vecs[*positions][2] * FIXED_8_SCALE;
                        }
                        light_dir.x = position->x - light->model_pos.x;
                        light_dir.y = position->y - light->model_pos.y;
                        light_dir.z = position->z - light->model_pos.z;
                        dist = hal_vec_Normalize(&light_dir);
                        if (light->radius != 0.0f && dist >= light->model_radius) {
                            break;
                        }
                        n_dot_l = light_dir.z * normal->z + light_dir.y * normal->y + light_dir.x * normal->x;
                        if (!(n_dot_l > 0.0f)) {
                            break;
                        }
                        if (light_dir.z * light->model_dir.z + light_dir.y * light->model_dir.y +
                                light_dir.x * light->model_dir.x <
                            light->cos_half_angle) {
                            break;
                        }
                        if (light->radius != 0.0f) {
                            atten = (light->model_radius - dist) / light->model_radius;
                            scale = atten * n_dot_l;
                        } else {
                            atten = 1.0f;
                            scale = n_dot_l;
                        }
                        diffuse[0] = scale * light->color[0] + diffuse[0];
                        diffuse[1] = scale * light->color[1] + diffuse[1];
                        diffuse[2] = scale * light->color[2] + diffuse[2];
                        scale = n_dot_l / (spec_exponent - n_dot_l * spec_exponent + n_dot_l) * atten;
                        specular[0] = scale * light->color[0] + specular[0];
                        specular[1] = scale * light->color[1] + specular[1];
                        specular[2] = scale * light->color[2] + specular[2];
                        break;
                    }
                }
            }

            hal_light_cache[cache_slot].ambient[0] = ambient[0];
            hal_light_cache[cache_slot].ambient[1] = ambient[1];
            hal_light_cache[cache_slot].ambient[2] = ambient[2];
            hal_light_cache[cache_slot].diffuse[0] = diffuse[0];
            hal_light_cache[cache_slot].diffuse[1] = diffuse[1];
            hal_light_cache[cache_slot].diffuse[2] = diffuse[2];
            hal_light_cache[cache_slot].specular[0] = specular[0];
            hal_light_cache[cache_slot].specular[1] = specular[1];
            hal_light_cache[cache_slot].specular[2] = specular[2];
            hal_light_cache[cache_slot].spec_exponent = spec_exponent;
            hal_light_cache[cache_slot].normal_index = (ushort)normal_index;
            hal_light_cache_valid[cache_word] |= cache_bit;
        }

        lit_r = ambient[0] * hal_light_params->ambient + diffuse[0] * hal_light_params->diffuse;
        lit_g = ambient[1] * hal_light_params->ambient + diffuse[1] * hal_light_params->diffuse;
        lit_b = ambient[2] * hal_light_params->ambient + diffuse[2] * hal_light_params->diffuse;
        if (lit_r < 1.0f) {
            colors[0] = lit_r * colors[0];
        }
        if (lit_g < 1.0f) {
            colors[1] = lit_g * colors[1];
        }
        if (lit_b < 1.0f) {
            colors[2] = lit_b * colors[2];
        }

        if (hal_light_params->specular != 0.0f) {
            colors[0] = specular[0] * hal_light_params->specular * 255.0f + colors[0];
            if (colors[0] > 255.0f) {
                colors[0] = 255.0f;
            }
            colors[1] = specular[1] * hal_light_params->specular * 255.0f + colors[1];
            if (colors[1] > 255.0f) {
                colors[1] = 255.0f;
            }
            colors[2] = specular[2] * hal_light_params->specular * 255.0f + colors[2];
            if (colors[2] > 255.0f) {
                colors[2] = 255.0f;
            }
        }

        colors += 4;
        positions++;
    }
}

/* Stores the vertex position and normal arrays of the mesh being drawn and their float-or-fixed flags
   for hal_LightVertices, and their counts, which nothing reads. */
void __fastcall hal_SetLightArrays(void *positions, uint vtx_num, byte pos_float, void *normals, uint norm_num, byte norm_float)
{
    hal_light_positions = positions;
    hal_light_vtx_num = vtx_num;
    hal_light_pos_float = pos_float;
    hal_light_normals = normals;
    hal_light_norm_num = norm_num;
    hal_light_norm_float = norm_float;
}

/* Installs the matrix the frame's lights are transformed by and empties the lighting cache. */
void __fastcall hal_SetLightMatrix(hal_matrix *matrix)
{
    hal_light_matrix = *matrix;
    memset(hal_light_cache_valid, 0, sizeof(hal_light_cache_valid));
}

/* Installs the material whose ambient, diffuse and specular scales hal_LightVertices applies. */
void __fastcall hal_SetLightParams(hal_material_desc *params)
{
    hal_light_params = params;
}

/* Links all light records onto the free list and empties the view and local light lists. */
void __cdecl hal_ResetLights(void)
{
    int i;

    hal_light_free = hal_lights;
    hal_lights[0].prev = NULL;
    for (i = 0; i < LIGHT_NUM - 1; i++) {
        hal_lights[i].next = &hal_lights[i + 1];
        hal_lights[i + 1].prev = &hal_lights[i];
    }
    hal_lights[LIGHT_NUM - 1].next = NULL;
    hal_view_lights = NULL;
    hal_local_lights = NULL;
}

/* Returns the whole local light list to the free list and empties it. */
void __cdecl hal_FreeLocalLights(void)
{
    hal_light *last;
    hal_light *light;

    if (hal_local_lights != NULL) {
        last = hal_local_lights;
        for (light = hal_local_lights->next; light != NULL; light = light->next) {
            last = light;
        }
        last->next = hal_light_free;
        if (hal_light_free != NULL) {
            hal_light_free->prev = last;
        }
        hal_light_free = hal_local_lights;
        hal_local_lights = NULL;
    }
}

/* Copies a light into the first free record and links that at the head of the view light list or of
   the mesh-local one; with no record free the light is dropped. */
void __fastcall hal_AddLight(hal_light *light, byte view_light)
{
    hal_light *node;
    hal_light **list;

    node = hal_light_free;
    list = view_light ? &hal_view_lights : &hal_local_lights;
    if (node != NULL) {
        hal_light_free = node->next;
        if (hal_light_free != NULL) {
            hal_light_free->prev = NULL;
        }
        *node = *light;
        node->next = *list;
        if (*list != NULL) {
            (*list)->prev = node;
        }
        node->prev = NULL;
        *list = node;
    }
}

/* Transforms every light of both light lists into the space of the mesh that is drawn next, by the inverse of its
   node's matrix (hal_light_matrix). */
void __cdecl hal_TransformLights(void)
{
    hal_light *light;

    for (light = hal_view_lights; light != NULL; light = light->next) {
        hal_TransformLight(light, &hal_light_matrix);
    }
    for (light = hal_local_lights; light != NULL; light = light->next) {
        hal_TransformLight(light, &hal_light_matrix);
    }
}

/* Transforms a light by m, into the space of the mesh it is to light: the direction of directional and spot lights, the
   position and range of point and spot lights, and the cosine of half a spot light's cone angle, which
   the light holds in degrees. A radius of 0 stands for no limit and leaves model_radius alone. */
void __fastcall hal_TransformLight(hal_light *light, hal_matrix *m)
{
    hal_vec3 range;
    hal_vec3 model_range;

    switch (light->type) {
    case LIGHT_DIRECTIONAL:
        hal_mtx_TransformVector(m, &light->dir, &light->model_dir);
        hal_vec_Normalize(&light->model_dir);
        break;

    case LIGHT_POINT:
        hal_mtx_TransformPoint(m, &light->pos, &light->model_pos);
        if (light->radius != 0.0f) {
            range.x = light->radius;
            range.y = range.z = 0.0f;
            hal_mtx_TransformVector(m, &range, &model_range);
            light->model_radius = hal_vec_Length(&model_range);
        }
        break;

    case LIGHT_SPOT:
        hal_mtx_TransformPoint(m, &light->pos, &light->model_pos);
        hal_mtx_TransformVector(m, &light->dir, &light->model_dir);
        hal_vec_Normalize(&light->model_dir);
        if (light->radius != 0.0f) {
            range.x = light->radius;
            range.y = range.z = 0.0f;
            hal_mtx_TransformVector(m, &range, &model_range);
            light->model_radius = hal_vec_Length(&model_range);
        }
        light->cos_half_angle = (float)cos(light->angle * HALF_DEG_TO_RAD);
        break;
    }
}
