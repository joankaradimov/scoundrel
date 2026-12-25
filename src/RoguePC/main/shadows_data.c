/* shadows.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_quad shadows_face_template[4] = {
    {.flags = 14, .mode = 0xa0c9005, .verts = {0, 3, 4, 1}, .uv = {0, 0, 0, 2048, 4096, 2048, 4096}},
    {.flags = 14, .mode = 0xa0c9005, .verts = {1, 4, 5, 2}, .uv = {4096, 0, 4096, 2048, 0, 2048}},
    {.flags = 14, .mode = 0xa0c9005, .verts = {3, 6, 7, 4}, .uv = {0, 2048, 0, 4096, 4096, 4096, 4096, 2048}},
    {.flags = 14, .mode = 0xa0c9005, .verts = {4, 7, 8, 5}, .uv = {4096, 2048, 4096, 4096, 0, 4096, 0, 2048}}
};
ushort shadows_ray_count;
uint shadows_ray_frame;
