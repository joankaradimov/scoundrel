/* vwing.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 vwing_shot_scale = {.x = 1.0f, .y = 1.0f, .z = 2.0f};
trail_loc vwing_trail_locs[4] = {
    {.name = "trl", .flags = 3, .width = 0.8f, .length = 0.5f},
    {.name = "trl", .node = 1, .flags = 3, .width = 0.8f, .length = 0.5f},
    {.name = "glwa", .flags = 17, .width = 4.0f, .length = 0.8f},
    {.name = "glwa", .node = 1, .flags = 17, .width = 4.0f, .length = 0.8f}
};
trail_desc vwing_trail_desc = {.num_locs = 4, .locs = vwing_trail_locs};
hal_vec3 vwing_cockpit_gun_offsets[2] = {
    {.x = -0.55f, .y = -0.07f, .z = -1.0f},
    {.x = 0.55f, .y = -0.07f, .z = -1.0f}
};
float vwing_boost_brake;
