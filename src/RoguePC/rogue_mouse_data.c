/* rogue_mouse.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

uint rogue_mouse_palette[256] = {
    0xff000000u, 0xff6a0000u, 0xff008500u, 0xffa59d73u, 0xff3838a1u, 0xff70007au, 0xffb8b0d0u, 0xffd6d6d6u,
    0xffacadaau, 0xff955555u, 0xff00bc00u, 0xffc8c4bdu, 0xff0000ebu, 0xffc07fffu, 0xffdfdbeau, 0xffffffffu,
    0xff1f3500u, 0xff000035u, 0xff000000u, 0xff615b3eu, 0xff000000u, 0xff000000u, 0xff7060a0u, 0xff000000u,
    0xff000000u, 0xff000000u, 0xff000000u, 0xff000000u, 0xff000000u, 0xff000000u, 0xff00cfeau, 0xff000000u,
    0xff4a4a4au, 0xffc9ae8eu, 0xffbb98a9u, 0xffb89866u, 0xff4a4a4au, 0xff4a4a4au, 0xffcdcdcdu, 0xfff3c2f5u,
    0xfff3c0f5u, 0xfff3b7f4u, 0xfff2b4f3u, 0xfff3b9f4u, 0xffe8c5c1u, 0xffd5d3e4u, 0xffc1bce5u, 0xff4a4a4au,
    0xff4a4a4au, 0xff606ab7u, 0xffd4a0aeu, 0xff4a4a4au, 0xffca8d8eu, 0xffc299a2u, 0xff7ccde3u, 0xffc8e6c0u,
    0xff4a4a4au, 0xfff2bdf4u, 0xfff2b2f3u, 0xffa2dfe6u, 0xffc2bcaeu, 0xffbdb6a7u, 0xffb7b0a0u, 0xffb1aa98u,
    0xff4a4a4au, 0xff4a4a4au, 0xff4a4a4au, 0xffa2dfe6u, 0xffa2fbe6u, 0xffc7dba0u, 0xfff3c4f5u, 0xfff1aff2u,
    0xfff1adf2u, 0xffc6c6c6u, 0xffcfcfcfu, 0xff4a4a4au, 0xffae9077u, 0xffa4c7ecu, 0xffcfcfcfu, 0xff98bc53u,
    0xffaecb76u, 0xff8986cfu, 0xff8f86cfu, 0xff9286cfu, 0xff9786cfu, 0xff9c86cfu, 0xffa086cfu, 0xffa586cfu,
    0xffaa86cfu, 0xffae86cfu, 0xffb386cfu, 0xffb886cfu, 0xffbb86cfu, 0xffc086cfu, 0xffc686cfu, 0xffc986cfu,
    0xffce86cfu, 0xffcf86c9u, 0xffcf86c6u, 0xffcf86c0u, 0xffcf86bbu, 0xffcf86b8u, 0xffcf86b3u, 0xffcf86aeu,
    0xffcf86aau, 0xffcf86a5u, 0xffcf86a0u, 0xffcf869cu, 0xffcf8697u, 0xffcf8692u, 0xffcf868fu, 0xffcf8689u,
    0xffcf8686u, 0xffcf9486u, 0xffcfa186u, 0xffcfaf86u, 0xffcfbd86u, 0xffcfcb86u, 0xffc6cf86u, 0xffb8cf86u,
    0xffaacf86u, 0xff9ccf86u, 0xff8fcf86u, 0xff86cf8bu, 0xff86cf99u, 0xff86cfa7u, 0xff86cfb4u, 0xff86cfc2u,
    0xff86cfd0u, 0xff86c9cfu, 0xff86c4cfu, 0xff86bfcfu, 0xff86bbcfu, 0xff86b4cfu, 0xff86afcfu, 0xff86accfu,
    0xff86a5cfu, 0xff86a1cfu, 0xff869ccfu, 0xff8697cfu, 0xff8692cfu, 0xff868fcfu, 0xff8689cfu, 0xff8686cfu,
    0xff7f3232u, 0xff863535u, 0xff8f3838u, 0xff964e3bu, 0xff9d543eu, 0xffa55f40u, 0xffad6b44u, 0xffb77a48u,
    0xffba864fu, 0xffbc9257u, 0xffbf9e5eu, 0xffc3ac66u, 0xffc5b46eu, 0xffc8bf75u, 0xffcbc67cu, 0xffcfd086u,
    0xff535370u, 0xff585677u, 0xff625b80u, 0xff655f8au, 0xff6e6493u, 0xff77659cu, 0xff8068a3u, 0xff8a6ca9u,
    0xff9272afu, 0xff9b77b4u, 0xffa378b9u, 0xffab7abfu, 0xffb57cc3u, 0xffbd7fc8u, 0xffc683ccu, 0xffce86cfu,
    0xff585858u, 0xff843333u, 0xff8c3737u, 0xff953a3au, 0xff9c3d3du, 0xffa34040u, 0xffaa4343u, 0xffb44747u,
    0xffb84d4du, 0xffbb5454u, 0xffbe5b5bu, 0xffc36666u, 0xffc56e6eu, 0xffc87575u, 0xffcb7c7cu, 0xffcf8686u,
    0xff585858u, 0xff338433u, 0xff378c37u, 0xff3a953au, 0xff3d9c3du, 0xff40a340u, 0xff43aa43u, 0xff47b447u,
    0xff4db84du, 0xff54bb54u, 0xff5bbe5bu, 0xff66c366u, 0xff6ec56eu, 0xff75c875u, 0xff7ccb7cu, 0xff86cf86u,
    0xff32327fu, 0xff353586u, 0xff38388fu, 0xff3b4c96u, 0xff3e549du, 0xff405fa5u, 0xff4469adu, 0xff4877b7u,
    0xff4f84bau, 0xff5792bcu, 0xff5e9ebfu, 0xff66aac3u, 0xff6eb2c5u, 0xff75bdc8u, 0xff7cc5cbu, 0xff86cfd0u,
    0xff585858u, 0xff333384u, 0xff37378cu, 0xff3a3a95u, 0xff3d3d9cu, 0xff4040a3u, 0xff4343aau, 0xff4747b4u,
    0xff4d4db8u, 0xff5454bbu, 0xff5b5bbeu, 0xff6666c3u, 0xff6e6ec5u, 0xff7575c8u, 0xff7c7ccbu, 0xff8686cfu,
    0xff000000u, 0xff0f0f0fu, 0xffd8e9efu, 0xffc5dae8u, 0xffc5dae8u, 0xffa9dae8u, 0xffe0ddf2u, 0xffe0ddf2u,
    0xffe0ddf2u, 0xffe0ddf2u, 0xffb4b4b4u, 0xffbdbdbdu, 0xffcacacau, 0xffeabde5u, 0xffeaeaeau, 0x808080
};
LecShare_ModuleInterface rogue_mouse_lecmodule_interface = {
    .Register = rogue_mouse_Register,
    .Unregister = rogue_mouse_Unregister,
    .Startup = rogue_mouse_Startup,
    .Shutdown = rogue_mouse_Shutdown
};
mouse_services rogue_mouse_interface = {
    .SetXY = rogue_mouse_SetXY,
    .SetPointer = rogue_mouse_SetPointer,
    .SetPointerImage = rogue_mouse_SetPointerImage,
    .Show = rogue_mouse_Show,
    .Hide = rogue_mouse_Hide,
    .Restore = rogue_mouse_Restore,
    .Read = rogue_mouse_Read,
    .WaitButton = rogue_mouse_WaitButton
};
int INT_0060af00 = -1;
int INT_0060af04 = -1;
int rogue_mouse_screen_width = 320;
int rogue_mouse_screen_height = 200;
int rogue_mouse_width = 320;
int rogue_mouse_height = 200;
int rogue_mouse_clamped_width = 640;
int rogue_mouse_clamped_height = 480;
uint rogue_mouse_pointer_width = 16;
uint rogue_mouse_pointer_height = 16;
byte rogue_mouse_shape_pixels[3][256] = {
    {
        0, 0, 255, 255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 0, 15, 15, 0, 255, 255, 255, 0, 15, 15, 15, 0,
        255, 255, 0, 15, 15, 15, 15, 0, 255, 0, 15, 15, 15, 15, 15, 0, 0, 15, 15, 15, 0, 0, 0, 0, 15, 0, 15, 15, 255,
        255, 0, 0, 0, 0, 15, 0, 255, 255, 255, 255, 0, 0, 0, 255
    },
    {
        255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255,
        255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 0, 0, 0, 0, 255,
        255, 255, 0, 0, 0, 0, 15, 15, 15, 15, 255, 255, 255, 15, 15, 15, 15, 0, 0, 0, 0, 255, 255, 255, 0, 0, 0, 0,
        255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255,
        255, 255, 0, 15, 0, 255, 255, 255, 255, 255, 255, 255, 255, 0, 15, 0, 255, 255, 255, 255
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 7, 7, 15, 15, 15, 7, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 0, 255, 0,
        8, 0, 0, 0, 0, 0, 7, 0, 255, 255, 255, 0, 8, 6, 6, 6, 7, 0, 255, 255, 255, 255, 255, 0, 8, 14, 7, 0, 255,
        255, 255, 255, 255, 255, 255, 0, 7, 0, 255, 255, 255, 255, 255, 255, 255, 0, 8, 0, 7, 0, 255, 255, 255, 255,
        255, 0, 8, 0, 0, 0, 7, 0, 255, 255, 255, 0, 8, 0, 0, 6, 6, 0, 7, 0, 255, 0, 8, 6, 6, 6, 6, 14, 6, 6, 8, 0, 0,
        8, 8, 7, 7, 15, 15, 15, 7, 8
    }
};
int rogue_mouse_shape_width[3] = {7, 11, 11};
int rogue_mouse_shape_height[3] = {10, 11, 13};
int rogue_mouse_shape_hot_x[3] = {0, 5, 6};
int rogue_mouse_shape_hot_y[3] = {0, 5, 5};
bitmap *rogue_mouse_shape_bitmap;
gsys_mousestate *rogue_mouse_state;
bitmap_services *rogue_mouse_bitmap;
LecShare_ServiceTable *rogue_mouse_lecshare;
int rogue_mouse_new_z;
int rogue_mouse_last_x;
int rogue_mouse_new_y;
int rogue_mouse_last_z;
int rogue_mouse_wait_y;
int rogue_mouse_last_y;
int rogue_mouse_new_x;
char *rogue_mouse_module_config;
uint rogue_mouse_wait_buttons;
int INT_00658774;
int rogue_mouse_wait_x;
video_services *rogue_mouse_video;
sprite_services *rogue_mouse_sprite;
int rogue_mouse_ready;
int rogue_mouse_in_sprite_call;
int rogue_mouse_moved;
int rogue_mouse_hot_x;
int rogue_mouse_hot_y;
int rogue_mouse_visible[16];
int rogue_mouse_visible_top;
int rogue_mouse_use_count;
int rogue_mouse_x;
int rogue_mouse_y;
uint rogue_mouse_buttons;
uint rogue_mouse_buttons_held;
int rogue_mouse_z;
int INT_006587f4;
int INT_006587f8;
int rogue_mouse_pointer_sprite;
int rogue_mouse_used;
int rogue_mouse_shape_sprite;
int rogue_mouse_image_sprite;
int rogue_mouse_prev_x;
int rogue_mouse_prev_y;
int rogue_mouse_prev_z;
