/* speeder.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 speeder_shot_scale = {.x = 0.9f, .y = 0.9f, .z = 1.8f};
hal_vec3 speeder_cockpit_gun_offsets[2] = {{.x = -0.19f, .z = -0.3f}, {.x = 0.19f, .z = -0.3f}};
SPEEDER_VARS *speeder_vars;
trail_desc speeder_trail_desc;
