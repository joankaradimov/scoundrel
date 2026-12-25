/* weapons2.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

byte weapons2_lock_marker_centers[5][2] = {{20, 20}, {10, 14}, {22, 14}, {16, 11}, {16, 11}};
float weapons2_lock_marker_offsets[5][2] = {{0}, {-11.0f}, {11.0f}, {0, -11.0f}, {0, 11.0f}};
char *overlay_names[10] = {
    "ov/ov_target", "ov/ov_track", "ov/ov_bomb", "ov/ov_lockc", "ov/ov_lockl", "ov/ov_lockr", "ov/ov_lockt",
    "ov/ov_lockb", "ov/ov_mtarget", "ov/ov_mtrack"
};
float weapons2_missile_speed[2] = {9.0f, 11.0f};
float weapons2_missile_power[2] = {1.0f, 1.7f};
float weapons2_torpedo_speed[2] = {9.0f, 11.0f};
float weapons2_torpedo_power[2] = {1.0f, 1.7f};
float weapons2_homing_missile_max_speed[2] = {9.0f, 11.0f};
float weapons2_homing_missile_turn_rate[2] = {1e+01f, 11.0f};
float weapons2_homing_missile_power[2] = {1.0f, 1.7f};
float weapons2_homing_torpedo_max_speed[2] = {7.5f, 9.5f};
float weapons2_homing_torpedo_turn_rate[2] = {9.0f, 1e+01f};
float weapons2_homing_torpedo_power[2] = {1.5f, 2.2f};
float weapons2_cluster_missile_speed[2] = {9.0f, 11.0f};
float weapons2_cluster_missile_power[2] = {1.0f, 1.7f};
float weapons2_bomb_power[2] = {1.0f, 1.7f};
ushort weapons2_lock_groups[5] = {31, 5, 6, 7, 65535};
hal_vec3 weapons2_missile_shot_scale = {.x = 1.0f, .y = 1.0f, .z = 1.0f};
hal_vec3 weapons2_cockpit_scnd_offset = {.y = -0.1f, .z = -1.2f};
WEAPONS2_VARS weapons2_vars[2];
