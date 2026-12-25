/* rsmath.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

camera_desc xwing_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -1.95f, .z = -3.5f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 7.0f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.25f, .z = -5.2f},
        .target_offset = {.y = -0.5f, .z = 10.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 5.0f,
        .offset = {.y = -3.5f, .z = -15.0f},
        .target_offset = {.y = -0.75f, .z = 5.0f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.25f, .z = -0.2f},
        .target_offset = {.y = -0.5f, .z = 0.25f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 8.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 3.0f, .y = -1.75f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -3.0f, .y = -1.75f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -4.0f, .z = 3.5f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 8.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -8.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -89.0f},
        .offset = {.y = -12.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = 2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
float rsmath_lod_dists[4] = {8.0f, 22.0f};
camera_desc rsmath_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {
        .mode = 2,
        .type = 3,
        .speed = 8.0f,
        .offset = {.x = 1e+01f, .y = -15.0f, .z = -3e+01f},
        .target_offset = {.x = -1e+01f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 4,
        .speed = 4.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -22.0f, .z = -22.0f},
        .target_offset = {.y = -8.0f, .z = 11.0f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 6,
        .speed = 3.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -28.0f, .z = -28.0f},
        .target_offset = {.y = -12.0f, .z = 15.0f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 2,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -3e+01f, .z = -45.0f},
        .target_offset = {.y = -2e+01f, .z = 2e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 32.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 8.0f, .y = -5.25f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -1e+01f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -8.0f, .y = -5.25f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 7.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 32.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -32.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -89.0f},
        .offset = {.y = -24.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = 2.0f, .z = 5.0f}}
};
