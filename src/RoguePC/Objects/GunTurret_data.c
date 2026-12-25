/* GunTurret.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 gunturret_forward = {.z = 1.0f};
hal_vec3 gunturret_shot_scale = {.x = 2.0f, .y = 2.0f, .z = 4.0f};
float gunturret_gun_heights[5] = {18.0f, 18.4053f, 20.5f, 19.0f, 22.0f};
float gunturret_pitch_limits[5][2] = {{45.0f}, {45.0f}, {45.0f, -2e+01f}, {5.0f, -5.0f}, {45.0f, -45.0f}};
