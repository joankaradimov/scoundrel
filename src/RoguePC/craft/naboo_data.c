/* naboo.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 naboo_shot_scale = {.x = 2.0f, .y = 2.0f, .z = 4.0f};
trail_loc naboo_trail_locs[4] = {
    {.name = "trl", .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "trl", .node = 1, .flags = 2, .width = 0.5f, .length = 0.75f},
    {.name = "glwa", .flags = 17, .width = 4.0f, .length = 0.8f},
    {.name = "glwa", .node = 1, .flags = 17, .width = 4.0f, .length = 0.8f}
};
trail_desc naboo_trail_desc = {.num_locs = 4, .locs = naboo_trail_locs};
hal_vec3 naboo_cockpit_gun_offsets[2] = {
    {.x = -0.35f, .y = -0.07f, .z = -1.0f},
    {.x = 0.35f, .y = -0.07f, .z = -1.0f}
};
