/* main_frontend.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

main_frontend_screen_config main_frontend_screen_configs[16] = {
    {
        .Width = 640,
        .Height = 340,
        .BorderTop = 70,
        .BorderBottom = 70,
        .Voices = 20,
        .Music = 14,
        .Sfx = 6,
        .field_0xc = 22050
    },
    {
        .Width = 640,
        .Height = 340,
        .BorderTop = 70,
        .BorderBottom = 70,
        .Voices = 18,
        .Music = 14,
        .Sfx = 5,
        .field_0xc = 22050
    },
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 20, .Sfx = 6, .field_0xc = 22050},
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 20, .Sfx = 4, .field_0xc = 22050},
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 20, .Sfx = 4, .field_0xc = 22050},
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 16, .Sfx = 4, .field_0xc = 22050},
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 16, .Sfx = 4, .field_0xc = 22050},
    {
        .Width = 640,
        .Height = 300,
        .BorderTop = 90,
        .BorderBottom = 90,
        .Voices = 32,
        .Music = 32,
        .Sfx = 1,
        .field_0xc = 22050
    },
    {.Width = 320, .Height = 240, .Voices = 20, .Music = 16, .Sfx = 4, .field_0xc = 22050},
    {
        .Width = 640,
        .Height = 300,
        .BorderTop = 90,
        .BorderBottom = 90,
        .Voices = 32,
        .Music = 32,
        .Sfx = 1,
        .field_0xc = 22050
    },
    {.Width = 640, .Height = 480, .Voices = 17, .Music = 16, .Sfx = 1, .field_0xc = 22050},
    {
        .Width = 640,
        .Height = 300,
        .BorderTop = 90,
        .BorderBottom = 90,
        .Voices = 17,
        .Music = 16,
        .Sfx = 1,
        .field_0xc = 22050
    },
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 20, .Sfx = 4, .field_0xc = 22050},
    {.Width = 640, .Height = 480, .Voices = 20, .Music = 20, .Sfx = 4, .field_0xc = 22050}
};
uchar main_frontend_demo_levels[6] = {0, 5, 7, 10, 11, 17};
hal_view main_frontend_choose_view = {
    .width = 320,
    .height = 240,
    .center_x = 160,
    .center_y = 120,
    .fov = 45.0f,
    .near_clip = 0.0390625f,
    .far_clip = 93.75f
};
boot_config main_frontend_saved_config;
ushort main_frontend_screen;
