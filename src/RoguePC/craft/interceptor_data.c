/* interceptor.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 interceptor_shot_scale = {.x = 2.0f, .y = 2.0f, .z = 4.0f};
hal_vec3 interceptor_cockpit_gun_offsets[4] = {
    {.x = 0.4f, .y = -0.3f},
    {.x = -0.4f, .y = 0.3f},
    {.x = 0.4f, .y = 0.3f},
    {.x = -0.4f, .y = -0.3f}
};
trail_desc interceptor_trail_desc;
