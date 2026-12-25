/* camera.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

COCKPIT_LOOK_LIMIT cockpit_look_limits[9] = {
    {.max_pan = 45.0f, .min_tilt = -4e+01f, .max_tilt = 3.0f},
    {.max_pan = 47.0f, .min_tilt = -27.0f, .max_tilt = 1e+01f},
    {.max_pan = 6e+01f, .min_tilt = -45.0f, .max_tilt = 1e+01f},
    {.max_pan = 6e+01f, .min_tilt = -8.0f, .max_tilt = 1e+01f},
    {.max_pan = 5e+01f, .min_tilt = -25.0f, .max_tilt = 1e+01f},
    {.max_pan = 59.0f, .min_tilt = -45.0f, .max_tilt = 8.0f},
    {.max_pan = 25.0f, .min_tilt = -28.0f, .max_tilt = 1e+01f},
    {.max_pan = 3e+01f, .min_tilt = -2e+01f, .max_tilt = 1e+01f},
    {.max_pan = 6e+01f, .min_tilt = -45.0f, .max_tilt = 15.0f}
};
int viewport_rects[1][4] = {{320, 240, 160, 120}};
camera_desc awing_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -1.75f, .z = -1.5f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 6.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.0f, .z = -5.0f},
        .target_offset = {.y = -0.5f, .z = 8.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 4.0f,
        .offset = {.y = -4.5f, .z = -6.0f},
        .target_offset = {.y = -0.75f, .z = 6.0f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.0f, .z = -12.0f},
        .target_offset = {.y = -0.5f, .z = 0.25f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.z = 6.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 3.5f, .y = -1.9f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -3.5f, .y = -1.9f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 3.5f}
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
        .offset = {.y = -8.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = -2.0f, .y = -2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc falcon_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f, .offset = {.x = 3.5f, .y = -1.5f}},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -5.6875f, .z = -10.5f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 4.0f,
        .pos = {.y = -2.0f},
        .offset = {.y = -6.125f, .z = -17.85f},
        .target_offset = {.y = -0.875f, .z = 8.75f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 3.5f,
        .offset = {.y = -9.625f, .z = -26.25f},
        .target_offset = {.y = -1.3125f, .z = 17.5f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -3.9375f, .z = -0.35f},
        .target_offset = {.y = -0.875f, .z = 0.4375f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -8.0f, .z = 38.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 18.0f, .y = -4.75f},
        .target_offset = {.y = 2.0f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -8.0f, .z = -8.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -18.0f, .y = -4.75f},
        .target_offset = {.y = 2.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -4.0f, .z = 18.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 32.0f, .z = 4.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -32.0f, .z = 4.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -89.0f},
        .offset = {.y = -36.0f, .z = 4.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = -2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc speeder_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 2, .type = 3, .speed = 7.0f, .offset = {.y = -1.95f, .z = -1.5f}},
    {.mode = 1, .type = 3, .speed = 8.0f, .offset = {.y = -2.25f, .z = -0.1f}, .target_offset = {.z = 0.15f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 4.5f,
        .offset = {.y = -2.5f, .z = -0.7f},
        .target_offset = {.y = -0.75f, .z = 0.15f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 2.0f,
        .offset = {.y = -2.25f, .z = -0.2f},
        .target_offset = {.z = 0.15f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.z = 8.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 3.5f, .y = -2.0f},
        .target_offset = {.y = 0.5f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.25f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -3.5f, .y = -2.0f},
        .target_offset = {.y = 0.5f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 4.5f}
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
        .offset = {.y = -8.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = -2.0f, .y = -2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc t16_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {
        .mode = 2,
        .type = 3,
        .speed = 8.0f,
        .offset = {.y = -7.5f, .z = -7.0f},
        .target_offset = {.y = -4.0f, .z = 1e+01f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 4.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -12.0f, .z = -2.0f},
        .target_offset = {.y = -5.5f, .z = 1e+01f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 3.5f,
        .offset = {.y = -15.5f, .z = -15.0f},
        .target_offset = {.y = -0.75f, .z = 3.5f}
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
        .offset = {.y = -3.0f, .z = 16.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 1e+01f, .y = -1.75f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -12.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -1e+01f, .y = -1.75f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 1e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 12.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -12.0f}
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
camera_desc ywing_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -2.2f, .z = -1.7f}, .target_offset = {.z = 5.0f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 8.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -4.5f, .z = -6.0f},
        .target_offset = {.y = -0.5f, .z = 4.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 8.0f,
        .offset = {.y = -1e+01f, .z = -8.0f},
        .target_offset = {.y = 1.75f, .z = 6.0f}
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
        .offset = {.z = 1e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 2.0f, .y = -2.0f, .z = -3.0f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -2.0f, .y = -2.0f, .z = -3.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 3.5f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 1e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -1e+01f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -6e+01f},
        .offset = {.y = -12.0f, .z = -4.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = 2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc vwing_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -1.5f, .z = -1.0f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 8.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -3.0f, .z = -0.2f},
        .target_offset = {.y = -1.5f, .z = 4.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 6.0f,
        .offset = {.y = -3.75f, .z = -1.7f},
        .target_offset = {.y = -2.75f, .z = 1e+01f}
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
        .offset = {.z = 6.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -90.1f},
        .offset = {.x = 3.5f, .y = -2.0f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -4.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -3.5f, .y = -2.0f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 3.5f}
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
        .offset = {.y = -8.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = -2.0f, .y = 2.0f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc naboo_cameras[16] = {
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 2, .type = 3, .speed = 8.0f, .offset = {.y = -3.5f, .z = -0.5f}},
    {
        .mode = 1,
        .type = 3,
        .speed = 8.5f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.5f, .z = -1.5f},
        .target_offset = {.y = -0.5f, .z = 8.25f}
    },
    {
        .mode = 1,
        .type = 3,
        .speed = 4.0f,
        .offset = {.y = -4.5f, .z = -4.0f},
        .target_offset = {.y = -0.75f, .z = 6.0f}
    },
    {
        .mode = 1,
        .type = 3,
        .flags = 10,
        .speed = 1.75f,
        .pos = {.y = -2.0f},
        .offset = {.y = -2.0f, .z = -12.0f},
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
        .offset = {.x = 3.0f, .y = -2.0f, .z = 0.8f}
    },
    {.mode = 2, .type = 1, .flags = 2048, .speed = 1.0f, .pos = {.y = -1.5f}, .offset = {.y = -2.25f, .z = -5.0f}},
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 90.1f},
        .offset = {.x = -3.0f, .y = -2.0f, .z = 0.8f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 1.8e+02f},
        .offset = {.y = -2.0f, .z = 4.5f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = -9e+01f},
        .offset = {.x = 8.0f, .z = -0.7f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.x = 9e+01f},
        .offset = {.x = -8.0f, .z = -0.7f}
    },
    {
        .mode = 2,
        .type = 1,
        .flags = 2048,
        .speed = 1.0f,
        .pos = {.y = -1.5f},
        .hpr = {.y = -89.0f},
        .offset = {.y = -8.0f}
    },
    {.type = 2, .flags = 64, .speed = 4.0f, .pos = {.x = 2.0f, .y = -0.5f, .z = 5.0f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}},
    {.mode = 3, .type = 1, .speed = 1.0f, .pos = {.y = -1.5f}}
};
camera_desc *craft_camera_tables[9] = {
    xwing_cameras, ywing_cameras, awing_cameras, vwing_cameras, speeder_cameras, falcon_cameras, interceptor_cameras,
    t16_cameras, naboo_cameras
};
char *cable_cam_name = "__cable_cam";
ushort cable_cam_target = 65535;
hal_matrix identity_matrix = {.rot = {1.0f, 0, 0, 0, 1.0f, 0, 0, 0, 1.0f}};
hal_matrix cable_cam_matrix;
hal_light viewport_lights[1][2];
camera_viewport *main_viewport;
