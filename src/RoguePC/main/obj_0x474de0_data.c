/* obj_0x474de0.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float view_dist_lo = 16.0f;
float view_dist_hi = 24.0f;
gsys_keystate *snap_keys = &keyboard_state;
gsys_keystate *debug_keys = &keyboard_state;
uchar aspect_dirty = 1;
float detail_presets[6][6] = {
    {256.0f},
    {256.0f, 49.0f, 30.25f},
    {1e+04f, 10201.0f, 10404.0f},
    {1e+04f, 10201.0f, 10404.0f, 196.0f, 210.25f},
    {1e+04f, 10201.0f, 10404.0f, 10609.0f, 10816.0f},
    {576.0f, 256.0f, 225.0f, 121.0f, 1e+02f}
};
int detail_level = -1;
char debug_key_msg[256];
int screen_width;
float screen_aspect;
float view_dist_lo_prev;
float view_dist_hi_prev;
int screen_height;
uchar snap_key_down;
uchar debug_key_down;
