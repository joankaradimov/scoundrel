/* cockpit.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_vec3 cockpit_view_offsets[9] = {
    {.y = 6.24f, .z = 7.9f},
    {.y = 1.2f, .z = 3.9f},
    {.y = 1.3f, .z = 3.8f},
    {.y = 1.5f, .z = 3.0f},
    {.y = 1.98f, .z = 2.47f},
    {.x = 13.25f, .y = 0.5f, .z = -1.36f},
    {.z = 1.0f},
    {.y = 3.5f, .z = 0.7f},
    {.y = 6.51f, .z = 8.8f}
};
char *cockpit_models[10] = {"c_xwg", "c_ywg", "c_awg", "c_vwg", "c_spdr", "c_fal", "c_tie", "c_t16", "c_kolsch"};
float cockpit_scales[9] = {
    0.05f, 0.1f, 0.1388889f, 0.13157895f, 0.05882353f, 0.07692308f, 0.055555556f, 0.071428575f, 0.05882353f
};
float cockpit_near_clips[9] = {
    0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f, 0.1171875f
};
float cockpit_far_clips[9] = {
    39.0625f, 27.34375f, 27.34375f, 27.34375f, 31.25f, 31.25f, 35.15625f, 27.34375f, 35.15625f
};
float cockpit_near_clip = 0.1171875f;
float cockpit_far_clip = 93.75f;
float cockpit_blink_times[3][4] = {{1.0f, 0.1f, 0.5f, 0.2f}, {0.5f, 0.1f, 1.5f, 0.6f}, {1.5f, 0.1f, 0.2f, 0.2f}};
COCKPIT_LAMP cockpit_xwing_lamps[7] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_ywing_lamps[7] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg3r", .blink = 2},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_awing_lamps[7] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_vwing_lamps[7] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 1},
    {.name = "ckpg3g"}
};
COCKPIT_LAMP cockpit_snowspeeder_lamps[6] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_falcon_lamps[6] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg3g", .blink = 1}
};
COCKPIT_LAMP cockpit_tieinter_lamps[6] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_t16_lamps[7] = {
    {.name = "ckpg1r", .blink = 2},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 1},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg2w", .blink = 1}
};
COCKPIT_LAMP cockpit_koelsch_lamps[7] = {
    {.name = "ckpg1r", .blink = 1},
    {.name = "ckpg1g"},
    {.name = "ckpg1w", .blink = 1},
    {.name = "ckpg2r", .blink = 2},
    {.name = "ckpg2g", .blink = 2},
    {.name = "ckpg2w"}
};
hal_rgba cockpit_lamp_color_w = {.r = 255, .g = 255, .b = 255, .a = 255};
hal_rgba cockpit_lamp_color_g = {.r = 255, .g = 255, .a = 255};
hal_rgba cockpit_lamp_color_r = {.r = 255, .a = 255};
COCKPIT_LAMP *cockpit_lamps[9] = {
    cockpit_xwing_lamps, cockpit_ywing_lamps, cockpit_awing_lamps, cockpit_vwing_lamps, cockpit_snowspeeder_lamps,
    cockpit_falcon_lamps, cockpit_tieinter_lamps, cockpit_t16_lamps, cockpit_koelsch_lamps
};
COCKPIT_VARS *cockpit_vars;
float cockpit_tilt_time;
