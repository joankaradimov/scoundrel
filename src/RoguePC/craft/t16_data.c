/* t16.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

trail_loc t16_trail_locs[4] = {
    {.name = "trl", .flags = 3, .width = 0.8f, .length = 0.5f},
    {.name = "trl", .node = 1, .flags = 3, .width = 0.8f, .length = 0.5f},
    {.name = "trl", .node = 2, .flags = 3, .width = 0.8f, .length = 0.5f},
    {.name = "glwa", .flags = 17, .width = 4.0f, .length = 0.4f}
};
trail_desc t16_trail_desc = {.num_locs = 4, .locs = t16_trail_locs};
hal_vec3 t16_shot_scale = {.x = 1.0f, .y = 1.0f, .z = 1.5f};
