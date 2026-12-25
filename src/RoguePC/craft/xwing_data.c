/* xwing.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 xwing_shot_scale = {.x = 2.0f, .y = 2.0f, .z = 4.0f};
trail_loc xwing_trail_locs[8] = {
    {.name = "trl1", .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "trl2", .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "trl3", .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "trl4", .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "glwa", .flags = 17, .width = 4.0f, .length = 0.4f},
    {.name = "glwa", .node = 1, .flags = 17, .width = 4.0f, .length = 0.4f},
    {.name = "glwb", .flags = 17, .width = 4.0f, .length = 0.4f},
    {.name = "glwb", .node = 1, .flags = 17, .width = 4.0f, .length = 0.4f}
};
trail_desc xwing_trail_desc = {.num_locs = 8, .locs = xwing_trail_locs};
hal_vec3 xwing_cockpit_gun_offsets[4] = {
    {.x = -0.5f, .y = -0.4f, .z = -0.8f},
    {.x = 0.5f, .y = -0.1f, .z = -0.8f},
    {.x = -0.5f, .y = -0.1f, .z = -0.8f},
    {.x = 0.5f, .y = -0.4f, .z = -0.8f}
};
int xwing_wing_state[4];
float xwing_wing_t[4];
float xwing_brake_request;
