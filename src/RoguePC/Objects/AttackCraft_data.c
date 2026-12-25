/* AttackCraft.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float attackcraft_lod_dists_2[2] = {8.0f};
float attackcraft_lod_dists_3[2] = {8.0f, 16.0f};
hal_vec3 attackcraft_forward = {.z = 1.0f};
ACRAFT_SHOT_TYPE attackcraft_shot_types[2] = {
    {
        .ShotScale = {{.x = 1.0f, .y = 1.0f, .z = 1.0f}, {.x = 1.0f, .y = 1.0f, .z = 1.0f}},
        .ShotSpeed = {1e+01f, 1e+01f}
    },
    {
        .ShotScale = {{.x = 1.0f, .y = 1.0f, .z = 1.0f}, {.x = 1.0f, .y = 1.0f, .z = 1.0f}},
        .ShotSpeed = {1e+01f, 1e+01f}
    }
};
ACRAFT_GUN_TYPE attackcraft_gun_types[2] = {
    {
        .TopName = {NULL, "top_trn"},
        .BarrelName = {"brrl_trn", "rohr_trn"},
        .GunOffset = {{0, 5.30429f, -8.10552f}, {0, 5.02924f, 8.63213f}},
        .BaseAngle = {0, 1.8e+02f},
        .MaxYaw = {0, 135.0f},
        .MinYaw = {0, -135.0f},
        .MaxPitch = {45.0f, 6e+01f},
        .Recoil = {0.5f, -1.0f}
    },
    {
        .BarrelName = {"gun_2", "gun_1"},
        .GunOffset = {{6.77026f, 27.5899f, 14.8706f}, {-6.77026f, 27.5899f, 14.8706f}},
        .MaxPitch = {2e+01f, 2e+01f},
        .MinPitch = {-7e+01f, -7e+01f},
        .Recoil = {2.0f, 2.0f}
    }
};
ACRAFT_SHADOW_TYPE attackcraft_shadow_types[2];
