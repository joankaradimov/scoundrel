/* d3d_texture.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

GUID IID_IDirect3DTexture2 = {
    .Data1 = 0x93281502u,
    .Data2 = 36088,
    .Data3 = 4560,
    .Data4 = {137, 171, 0, 160, 201, 5, 65, 41}
};
hal_d3d_card_mode hal_d3d_card_modes[4] = {
    {.vendor_id = 4098, .device_id = 18256, .texcoord_mode = 1},
    {.vendor_id = 4818, .device_id = 24, .texcoord_mode = 2},
    {.vendor_id = 4451, .device_id = 8192, .texcoord_mode = 3}
};
int hal_d3d_format_map[12];
hal_d3d_texformat hal_d3d_texformats[16];
uchar hal_d3d_texformat_num;
uchar hal_d3d_texcoord_mode;
