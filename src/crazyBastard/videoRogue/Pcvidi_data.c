/* Pcvidi.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface rogue_video_lecmodule_interface = {
    .Register = video_Register,
    .Unregister = video_Unregister,
    .Startup = video_Startup,
    .Shutdown = video_Shutdown
};
video_services rogue_video_interface = {
    .GetSize = vid_video_GetSize,
    .GetBitmap = vid_video_GetBitmap,
    .Blit = vid_video_Blit,
    .Grab = vid_video_Grab,
    .PaletteShow = vid_PaletteShow,
    .PaletteShowRange = vid_PaletteShowRange,
    .PaletteFillRange = vid_PaletteFillRange,
    .PaletteGet = vid_PaletteGet,
    .PaletteSetGamma = vid_PaletteSetGamma,
    .PaletteGetGamma = vid_PaletteGetGamma,
    .BlitLookup = vid_video_BlitLookup
};
sprite_services rogue_video_sprite_interface = {
    .Alloc = vid_sprite_Alloc,
    .Free = vid_sprite_Free,
    .SetImage = vid_sprite_SetImage,
    .GetBitmap = vid_sprite_GetBitmap,
    .Show = vid_sprite_Show,
    .Hide = vid_sprite_Hide,
    .Move = vid_sprite_Move
};
int video_mode = 19;
int INT_00609aa0 = 1;
int video_gamma = 128;
hal_lock_info lockInfo;
ushort video_fb_width;
LecShare_ServiceTable *rogue_video_lecshare;
byte video_gamma_ramp[256];
ushort video_fb_height;
char *rogue_video_module_config;
HANDLE video_lock_mutex;
int video_fb_locked;
byte video_buffer_in_use;
int video_lock_count;
memory_services *rogue_video_memory;
timer_services *rogue_video_timer;
uint video_palette[256];
bitmap video_bitmap;
int video_bitmap_valid;
int video_blit_count;
int video_sprite_busy;
int INT_007085e0;
int INT_007085e4;
