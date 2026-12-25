/* WorldDevastator.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 worlddevastator_forward = {.z = 1.0f};
WDEV_GUN_TYPE worlddevastator_gun_types[5] = {
    {
        .TopName = "top_tran",
        .BarrelName = "barrel_t",
        .RohrName = "rohr_tra",
        .GunOffset = {0.064567f, 7.99805f, -0.1937f},
        .ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.0f},
        .ShotSpeed = 1e+01f,
        .MinYaw = -181.0f,
        .MaxYaw = 181.0f,
        .MaxPitch = 6e+01f,
        .Recoil = -2.0f
    },
    {
        .TopName = "top_tran",
        .BarrelName = "barrel_t",
        .RohrName = "rohr_tra",
        .GunOffset = {1.74563f, 6.63377f},
        .ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.0f},
        .ShotSpeed = 1e+01f,
        .MinYaw = -181.0f,
        .MaxYaw = 181.0f,
        .MinPitch = -1e+01f,
        .MaxPitch = 181.0f,
        .Recoil = -2.0f
    },
    {
        .TopName = "top_tran",
        .BarrelName = "barrel_t",
        .RohrName = "rohr_tra",
        .GunOffset = {0, 0, 0.802509f},
        .ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.0f},
        .ShotSpeed = 1e+01f,
        .MinYaw = -25.0f,
        .MaxYaw = 25.0f,
        .MinPitch = -7.0f,
        .MaxPitch = 7.0f,
        .Recoil = -2.0f
    },
    {
        .TopName = "top_tran",
        .BarrelName = "barrel_t",
        .RohrName = "rohr_tra",
        .GunOffset = {-3.30829f, 13.6873f},
        .ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.0f},
        .ShotSpeed = 1e+01f,
        .MinYaw = -181.0f,
        .MaxYaw = 181.0f,
        .MinPitch = -2e+01f,
        .MaxPitch = 7e+01f,
        .Recoil = -2.0f
    },
    {
        .TopName = "top_tran",
        .BarrelName = "larm_tra",
        .RohrName = "rarm_tra",
        .GunOffset = {-3.27379f, 5.40009f},
        .ShotScale = {.x = 1.0f, .y = 1.0f, .z = 1.0f},
        .ShotSpeed = 5.0f,
        .MinYaw = -181.0f,
        .MaxYaw = 181.0f,
        .MaxPitch = 7e+01f
    }
};
bool worlddevastator_cycles_added;
