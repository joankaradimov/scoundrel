/* awing.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 awing_shot_scale = {.x = 1.0f, .y = 1.0f, .z = 2.0f};
trail_loc awing_trail_locs[6] = {
    {.name = "trl2", .flags = 1, .width = 0.5f, .length = 0.4f},
    {.name = "trl2", .node = 1, .flags = 1, .width = 0.5f, .length = 0.4f},
    {.name = "trl2", .flags = 2, .width = 0.4f, .length = 0.25f},
    {.name = "trl2", .node = 1, .flags = 2, .width = 0.4f, .length = 0.25f},
    {.name = "glwa", .flags = 49, .width = 4.0f, .length = 0.2f},
    {.name = "glwb", .flags = 49, .width = 4.0f, .length = 0.2f}
};
trail_desc awing_trail_desc = {.num_locs = 6, .locs = awing_trail_locs};
ushort awing_target_groups[5] = {31, 5, 6, 7, 65535};
hal_vec3 awing_cockpit_gun_offsets[2] = {
    {.x = -0.35f, .y = -0.1f, .z = -0.75f},
    {.x = 0.35f, .y = -0.1f, .z = -0.75f}
};
hal_vec3 awing_neg_y_axis = {.y = -1.0f};
hal_vec3 awing_x_axis = {.x = 1.0f};
