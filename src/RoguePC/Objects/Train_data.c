/* Train.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float train_lod_dists[2] = {8.0f, 2e+01f};
hal_vec3 train_forward = {.z = 1.0f};
TRAIN_SHADOW_TYPE train_shadow_types[5] = {
    {.fade_dist = 7.0f, .light_shift = 1.0f, .size_z = 8.2f, .size_x = 2.5f, .opacity = 0.85f, .type = 11},
    {.fade_dist = 7.0f, .light_shift = 1.0f, .size_z = 8.2f, .size_x = 2.5f, .opacity = 0.85f, .type = 11},
    {.fade_dist = 7.0f, .light_shift = 1.0f, .size_z = 8.2f, .size_x = 2.5f, .opacity = 0.85f, .type = 11},
    {.fade_dist = 7.0f, .light_shift = 1.0f, .size_z = 8.2f, .size_x = 2.5f, .opacity = 0.85f, .type = 11},
    {.fade_dist = 7.0f, .light_shift = 1.0f, .size_z = 8.2f, .size_x = 2.5f, .opacity = 0.85f, .type = 11}
};
TRAIN_SHOT_TYPE train_shot_types[5] = {
    {
        .ShotScale = {
            {.x = 1.0f, .y = 1.0f, .z = 1.0f},
            {.x = 1.0f, .y = 1.0f, .z = 1.0f},
            {.x = 1.0f, .y = 1.0f, .z = 1.0f}
        },
        .ShotSpeed = {1e+01f, 1e+01f, 5.0f}
    },
    {
        .ShotScale = {
            {.x = 1.5f, .y = 1.5f, .z = 1.5f},
            {.x = 1.5f, .y = 1.5f, .z = 1.5f},
            {.x = 1.0f, .y = 1.0f, .z = 1.0f}
        },
        .ShotSpeed = {1e+01f, 1e+01f, 1e+01f}
    }
};
TRAIN_GUN_TYPE train_gun_types[5] = {
    {
        .BarrelNames = {"tp_trn", "tp_trn_2"},
        .RohrNames = {"br_trn", "br_trn_2"},
        .GunOffsets = {{0, 2.2f, -0.985f}, {0, 0.4f}},
        .MaxPitch = {1.8e+02f, 2e+01f},
        .MinPitch = {0, -1e+01f},
        .Recoil = {1.2f, 0.5f}
    },
    {
        .TopNames = {"tp_trn", "tp_trn_2", "tp_trn_3"},
        .BarrelNames = {"br_trn", "br_trn_2", "arm_trn"},
        .GunOffsets = {{0, 2.85f, -4.536f}, {0, 2.85f, 4.536f}, {0, 3.8f}},
        .BaseAngle = {0, 1.8e+02f, 1.8e+02f},
        .MaxYaw = {1.2e+02f, 1.2e+02f, 181.0f},
        .MinYaw = {-1.2e+02f, -1.2e+02f, -181.0f},
        .MaxPitch = {45.0f, 45.0f, 45.0f},
        .Recoil = {0.8f, -0.8f}
    }
};
float train_rebel_last_speech;
float train_last_speech;
