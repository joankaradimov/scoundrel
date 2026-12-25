/* Convoy.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float convoy_lod_dists[2] = {19.0f};
hal_vec3 convoy_forward = {.z = 1.0f};
CONVOY_SHADOW_TYPE convoy_shadow_types[3] = {
    {
        .fade_dist = 1.0f,
        .light_shift = 1.0f,
        .size_z = 42.0f,
        .size_x = 8.0f,
        .dir_offset = -1.0f,
        .opacity = 0.85f,
        .type = 10
    },
    {
        .fade_dist = 1.0f,
        .light_shift = 1.0f,
        .size_z = 42.0f,
        .size_x = 8.0f,
        .dir_offset = -1.0f,
        .opacity = 0.85f,
        .type = 10
    },
    {.fade_dist = 1.0f, .light_shift = 1.0f, .size_z = 18.0f, .size_x = 8.0f, .opacity = 0.85f, .type = 11}
};
CONVOY_SHOT_TYPE convoy_shot_types[4] = {
    {.ShotScale = {.x = 0.5f, .y = 0.5f, .z = 1.0f}, .ShotSpeed = 1e+01f},
    {.ShotScale = {.x = 0.5f, .y = 0.5f, .z = 1.0f}, .ShotSpeed = 1e+01f},
    {.ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.5f}, .ShotSpeed = 1e+01f},
    {.ShotScale = {.x = 0.5f, .y = 0.5f, .z = 0.5f}, .ShotSpeed = 1e+01f}
};
CONVOY_GUNS convoy_guns[3] = {
    {
        .TopName = {"top_tran"},
        .RohrName = {"rohr_tra"},
        .GunOffset = {{0, 8.13333f}},
        .MaxYaw = {181.0f},
        .MinYaw = {-181.0f},
        .MaxPitch = {45.0f},
        .Recoil = {1.2f}
    },
    {
        .TopName = {"top_tran"},
        .RohrName = {"rohr_tra"},
        .GunOffset = {{0, 8.13333f}},
        .MaxYaw = {181.0f},
        .MinYaw = {-181.0f},
        .MaxPitch = {45.0f},
        .Recoil = {1.2f}
    },
    {
        .TopName = {"top_tran", "top_tr2"},
        .RohrName = {"barrel_t", "rohr_tr2"},
        .GunOffset = {{0, 7.69f}, {0, 12.16f}},
        .MaxYaw = {1e+02f, 181.0f},
        .MinYaw = {-1e+02f, -181.0f},
        .MaxPitch = {45.0f, 45.0f},
        .Recoil = {1.2f, 1.2f}
    }
};
float convoy_next_speech_time;
