/* hal_d3d.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

GUID IID_IDirectDrawGammaControl = {
    .Data1 = 0x69c11c3e,
    .Data2 = 46187,
    .Data3 = 4561,
    .Data4 = {173, 122, 0, 192, 79, 194, 155, 78}
};
GUID GUID_MiscellaneousCallbacks = {
    .Data1 = 0xefd60cc0u,
    .Data2 = 18919,
    .Data3 = 4560,
    .Data4 = {136, 157, 0, 170, 0, 187, 183, 106}
};
GUID GUID_D3DCallbacks2 = {
    .Data1 = 0xba584e1,
    .Data2 = 28854,
    .Data3 = 4560,
    .Data4 = {136, 157, 0, 170, 0, 187, 183, 106}
};
GUID GUID_D3DCallbacks3 = {
    .Data1 = 0xddf41230u,
    .Data2 = 60426,
    .Data3 = 4560,
    .Data4 = {169, 182, 0, 170, 0, 192, 153, 62}
};
GUID GUID_NonLocalVidMemCaps = {
    .Data1 = 0x86c4fa80u,
    .Data2 = 36228,
    .Data3 = 4560,
    .Data4 = {148, 232, 0, 192, 79, 195, 65, 55}
};
GUID GUID_D3DExtendedCaps = {
    .Data1 = 0x7de41f80,
    .Data2 = 40339,
    .Data3 = 4560,
    .Data4 = {137, 171, 0, 160, 201, 5, 65, 41}
};
GUID GUID_ZPixelFormats = {
    .Data1 = 0x93869880u,
    .Data2 = 14031,
    .Data3 = 4561,
    .Data4 = {155, 27, 0, 170, 0, 187, 184, 174}
};
GUID GUID_DDMoreSurfaceCaps = {
    .Data1 = 0x3b8a0466,
    .Data2 = 62057,
    .Data3 = 4561,
    .Data4 = {136, 11, 0, 192, 79, 217, 48, 197}
};
GUID GUID_D3DParseUnknownCommandCallback = {
    .Data1 = 0x2e04ffa0,
    .Data2 = 39140,
    .Data3 = 4561,
    .Data4 = {140, 225, 0, 160, 201, 6, 41, 168}
};
GUID IID_IDirect3D = {.Data1 = 0x3bba0080, .Data2 = 9249, .Data3 = 4559, .Data4 = {163, 26, 0, 170, 0, 185, 51, 86}};
GUID IID_IDirect3D2 = {
    .Data1 = 0x6aae1ec1,
    .Data2 = 26154,
    .Data3 = 4560,
    .Data4 = {136, 157, 0, 170, 0, 187, 183, 106}
};
GUID IID_IDirect3D3 = {
    .Data1 = 0xbb223240u,
    .Data2 = 59179,
    .Data3 = 4560,
    .Data4 = {169, 180, 0, 170, 0, 192, 153, 62}
};
GUID IID_IDirect3DRampDevice = {
    .Data1 = 0xf2086b20u,
    .Data2 = 9631,
    .Data3 = 4559,
    .Data4 = {163, 26, 0, 170, 0, 185, 51, 86}
};
GUID IID_IDirect3DRGBDevice = {
    .Data1 = 0xa4665c60u,
    .Data2 = 9843,
    .Data3 = 4559,
    .Data4 = {163, 26, 0, 170, 0, 185, 51, 86}
};
GUID IID_IDirect3DHALDevice = {
    .Data1 = 0x84e63de0u,
    .Data2 = 18090,
    .Data3 = 4559,
    .Data4 = {129, 111, 0, 0, 192, 32, 21, 110}
};
float hal_d3d_one = 1.0f;
float hal_d3d_maxalpha = 255.0f;
float hal_d3d_posscale = 0.00390625f;
byte hal_d3d_clipbits[6] = {32, 2, 4, 8, 16, 1};
DDCAPS *hal_d3d_enumcaps;
float *hal_d3d_projmatrix;
D3DTLVERTEX hal_d3d_primverts[4];
boot_display_mode *hal_d3d_modelist;
boot_display_mode hal_d3d_modes[4][255];
uint hal_d3d_max_screen = 2048;
ushort hal_d3d_desktop_width; /* the two are not in the original: the screen's size before the game changes it */
ushort hal_d3d_desktop_height;
short hal_d3d_sorttri_cur;
short hal_d3d_sorttri_prev;
short hal_d3d_sorttri_num;
short hal_d3d_sorttri_head;
float hal_d3d_xform[16];
byte hal_d3d_sorttri_order;
D3DTLVERTEX hal_d3d_rectverts[4];
int hal_d3d_cliplist_a[10];
int hal_d3d_cliplist_b[10];
D3DTLVERTEX hal_d3d_clipverts[9];
hal_d3d_sorttri hal_d3d_sorttris[128];
byte hal_d3d_device_num;
byte hal_d3d_lockmode;
