/* score.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *score_craft_overlays[10] = {
    "ov/ov_xwing", "ov/ov_ywing", "ov/ov_awing", "ov/ov_vwing", "ov/ov_spdr", "ov/ov_falcon", "ov/ov_intercept",
    "ov/ov_t16", "ov/ov_koelsch"
};
char *score_missile_names[4] = {"missl", "clust", "torp", "bomb"};
hal_rgba score_missile_level_colors[3] = {
    {.r = 35, .g = 186, .b = 31, .a = 255},
    {.r = 209, .g = 184, .b = 7, .a = 255},
    {.r = 243, .g = 32, .b = 1, .a = 255}
};
hal_rgba score_missile_colors[3] = {
    {.r = 60, .g = 222, .b = 31, .a = 255},
    {.r = 255, .g = 255, .b = 74, .a = 255},
    {.r = 254, .g = 71, .b = 61, .a = 255}
};
hal_rgba score_health_ramp[6][2] = {
    {{.r = 80, .g = 90, .b = 254, .a = 255}, {.r = 80, .g = 90, .b = 254, .a = 255}},
    {{.r = 79, .g = 217, .b = 38, .a = 255}, {.r = 79, .g = 217, .b = 38, .a = 255}},
    {{.r = 255, .g = 255, .a = 255}, {.r = 79, .g = 217, .b = 38, .a = 255}},
    {{.r = 255, .g = 128, .a = 255}, {.r = 255, .g = 255, .a = 255}},
    {{.r = 234, .a = 255}, {.r = 255, .g = 128, .a = 255}},
    {{.r = 234, .a = 255}, {.r = 234, .a = 255}}
};
byte score_objective_texts[20][4] = {
    {67, 68, 69, 70},
    {71},
    {72, 73},
    {74, 75, 76, 77},
    {78, 79, 80},
    {81, 82, 83},
    {84, 85, 86},
    {87, 88, 89},
    {90, 91},
    {92, 93},
    {94, 95},
    {96, 97, 98, 99},
    {100, 101},
    {103, 102},
    {104, 105, 106, 107},
    {108, 109},
    {110},
    {111, 112},
    {114, 115, 116}
};
byte score_objective_speech[21][4] = {
    {0, 1, 2, 3},
    {4, 255, 255, 255},
    {5, 6, 255, 255},
    {7, 8, 9, 10},
    {11, 12, 13, 255},
    {14, 15, 16, 255},
    {17, 18, 19, 255},
    {20, 21, 22, 255},
    {23, 24, 255, 255},
    {25, 26, 255, 255},
    {27, 28, 255, 255},
    {29, 30, 31, 32},
    {33, 34, 255, 255},
    {36, 35, 255, 255},
    {37, 38, 39, 40},
    {41, 42, 255, 255},
    {255, 255, 255, 255},
    {255, 255, 255, 255},
    {255, 255, 255, 255},
    {255, 255, 255, 255},
    {255, 255, 255, 255}
};
score_menu_item score_pause_page0[14] = {
    {.flags = 8192, .text_id = 36},
    {.flags = 4096, .text_id = 2},
    {.flags = 8208},
    {.flags = 8208, .text_id = 1},
    {.flags = 8208, .text_id = 2},
    {.flags = 8208, .text_id = 3},
    {.flags = 32768, .text_id = 32},
    {.flags = 4096, .text_id = 2},
    {.flags = 16449, .text_id = 33},
    {.flags = 16417, .text_id = 34, .arg = 3},
    {.flags = 16417, .text_id = 35, .arg = 5},
    {.flags = 16417, .text_id = 46, .arg = 1},
    {.flags = 16417, .text_id = 47, .arg = 2},
    {.flags = 65535}
};
score_menu_item score_pause_page1[11] = {
    {.flags = 8192, .text_id = 46},
    {.flags = 4096, .text_id = 2},
    {.flags = 16389, .text_id = 37, .arg = 2},
    {.flags = 16389, .text_id = 38, .arg = 1},
    {.flags = 16645, .text_id = 40, .arg = 6},
    {.flags = 16389, .text_id = 39, .arg = 8},
    {.flags = 16389, .text_id = 43, .arg = 4},
    {.flags = 16389, .text_id = 42, .arg = 5},
    {.flags = 4096, .text_id = 1},
    {.flags = 16417, .text_id = 57},
    {.flags = 65535}
};
score_menu_item score_pause_page2[21] = {
    {.flags = 8192, .text_id = 47},
    {.flags = 4096, .text_id = 2},
    {.flags = 16897, .text_id = 51},
    {.flags = 17408},
    {.flags = 18432},
    {.flags = 18432, .arg = 1},
    {.flags = 4096, .text_id = 1},
    {.flags = 16897, .text_id = 52, .arg = 1},
    {.flags = 17408, .text_id = 1},
    {.flags = 18432, .text_id = 1},
    {.flags = 18432, .text_id = 1, .arg = 1},
    {.flags = 4096, .text_id = 1},
    {.flags = 16897, .text_id = 53, .arg = 2},
    {.flags = 17408, .text_id = 2},
    {.flags = 18432, .text_id = 2},
    {.flags = 18432, .text_id = 2, .arg = 1},
    {.flags = 4096, .text_id = 1},
    {.flags = 16649, .text_id = 41, .arg = 4},
    {.flags = 4096, .text_id = 1},
    {.flags = 16417, .text_id = 57},
    {.flags = 65535}
};
score_menu_item score_pause_page3[9] = {
    {.flags = 4096, .text_id = 12},
    {.flags = 32768, .text_id = 34},
    {.flags = 4096, .text_id = 4},
    {.flags = 8192, .text_id = 48},
    {.flags = 4096, .text_id = 2},
    {.flags = 16513, .text_id = 49},
    {.flags = 4096, .text_id = -2},
    {.flags = 16417, .text_id = 50},
    {.flags = 65535}
};
score_menu_item score_pause_page4[9] = {
    {.flags = 4096, .text_id = 12},
    {.flags = 32768, .text_id = 35},
    {.flags = 4096, .text_id = 4},
    {.flags = 8192, .text_id = 48},
    {.flags = 4096, .text_id = 2},
    {.flags = 0x14001, .text_id = 49},
    {.flags = 4096, .text_id = -2},
    {.flags = 16417, .text_id = 50},
    {.flags = 65535}
};
hal_light score_logo_lights[2] = {
    {.next = &score_logo_lights[1], .type = 1, .dir = {.z = 1.0f}, .color = {0.25f, 0.25f, 0.25f}},
    {
        .prev = score_logo_lights,
        .type = 1,
        .dir = {.x = -0.5f, .y = 0.5f, .z = 4.0f},
        .color = {1.0f, 1.0f, 1.0f},
        .radius = 1e+01f
    }
};
ushort score_hud_obj;
hal_rgba score_wipe_color;
