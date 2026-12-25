/* trails.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

hal_rgba trails_speed_color = {.r = 255, .g = 255, .b = 255, .a = 105};
hal_rgba trails_mode1_colors[4] = {
    {.r = 255, .g = 255, .b = 255, .a = 85},
    {.r = 255, .g = 50, .b = 50, .a = 85},
    {.g = 190, .b = 255, .a = 85},
    {.r = 255, .g = 255, .b = 90, .a = 100}
};
hal_rgba trails_mode2_colors[4] = {
    {.r = 255, .g = 255, .b = 255, .a = 100},
    {.r = 255, .g = 50, .b = 50, .a = 100},
    {.g = 190, .b = 255, .a = 100},
    {.r = 255, .g = 255, .b = 90, .a = 120}
};
trail_length_desc trails_length_descs[9] = {
    {
        .min_speed = 2.25f,
        .max_speed = 3.75f,
        .base_length = 0.95f,
        .length_span = 0.18f,
        .accel_length = 1.8f,
        .brake_length = 0.5f,
        .grow_rate = 2.0f,
        .shrink_rate = 0.35f,
        .max_accel = 15.0f
    },
    {
        .min_speed = 1.6875f,
        .max_speed = 3.375f,
        .base_length = 0.95f,
        .length_span = 0.18f,
        .accel_length = 2.6f,
        .brake_length = 0.9f,
        .grow_rate = 2.0f,
        .shrink_rate = 0.35f,
        .max_accel = 15.0f
    },
    {
        .min_speed = 2.25f,
        .max_speed = 5.625f,
        .base_length = 0.95f,
        .length_span = 0.18f,
        .accel_length = 1.8f,
        .brake_length = 0.5f,
        .grow_rate = 2.0f,
        .shrink_rate = 0.35f,
        .max_accel = 15.0f
    },
    {
        .min_speed = 2.25f,
        .max_speed = 4.5f,
        .base_length = 0.95f,
        .length_span = 0.24f,
        .accel_length = 0.98f,
        .brake_length = 1.5f,
        .grow_rate = 25.0f,
        .shrink_rate = 0.4f,
        .max_accel = 15.0f
    },
    {0},
    {
        .min_speed = 2.25f,
        .max_speed = 5.625f,
        .base_length = 0.95f,
        .length_span = 0.18f,
        .accel_length = 1.8f,
        .brake_length = 0.5f,
        .grow_rate = 2.0f,
        .shrink_rate = 0.35f,
        .max_accel = 15.0f
    },
    {0},
    {
        .min_speed = 1.875f,
        .max_speed = 6.0f,
        .base_length = 0.95f,
        .length_span = 0.18f,
        .accel_length = 1.8f,
        .brake_length = 0.5f,
        .grow_rate = 2.0f,
        .shrink_rate = 0.35f,
        .max_accel = 15.0f
    }
};
hal_vec3 trails_y_axis = {.y = 1.0f};
hob_snode *trails_glow_snodes[2];
byte trails_num_glows;
byte trails_num_glow_faces;
hal_vec3s *trails_glow_verts[4][4];
hal_vec3s trails_glow_rest[4][4];
hal_vec3s trails_glow_centers[4];
float trails_last_speed;
float trails_length;
trail_info trail[1];
