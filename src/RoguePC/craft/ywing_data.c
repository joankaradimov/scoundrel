/* ywing.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 ywing_shot_scale = {.x = 1.2f, .y = 1.2f, .z = 1.8f};
trail_loc ywing_trail_locs[2] = {
    {.name = "glwa", .flags = 17, .width = 6.0f, .length = 0.6f},
    {.name = "glwa", .node = 1, .flags = 17, .width = 6.0f, .length = 0.6f}
};
trail_desc ywing_trail_desc = {.num_locs = 2, .locs = ywing_trail_locs};
hal_vec3 ywing_cockpit_gun_offsets[2] = {{.x = -0.1f, .z = -0.3f}, {.x = 0.1f, .z = -0.3f}};
hal_vec3 ywing_x_axis = {.x = 1.0f};
hal_vec3 ywing_cockpit_scnd_offset = {.y = -0.1f, .z = -1.2f};
