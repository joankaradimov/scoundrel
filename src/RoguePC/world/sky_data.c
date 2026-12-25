/* sky.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3s sky_cloud_vertices[4] = {
    {.x = -128, .z = -128},
    {.x = 128, .z = -128},
    {.x = 128, .z = 128},
    {.x = -128, .z = 128}
};
float sky_cloud_tilts[4] = {5.0f, -5.0f, 21.0f, -21.0f};
