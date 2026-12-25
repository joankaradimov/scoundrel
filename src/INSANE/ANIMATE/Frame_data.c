/* Frame.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int animframe_overlay_index = -1;
int animframe_preload_pos = 8;
LecShare_ModuleInterface animframe_lecmodule_interface = {
    .Register = animframe_register,
    .Unregister = animframe_unregister,
    .Startup = animframe_startup,
    .Shutdown = animframe_shutdown
};
animframe_services animframe_interface = {
    .reset = animframe_reset,
    .setup = animframe_setup,
    .parse_blocks = animframe_parse_blocks,
    .display = animframe_display,
    .preload = animframe_preload,
    .read_preload = animframe_read_preload
};
debug_services animframe_debug_interface = {
    .info = animframe_debug_info,
    .setflags = animframe_debug_setflags,
    .getflags = animframe_debug_getflags
};
int animframe_flobdec_flags[100];
flobdec_services *animframe_flobdec[100];
uint animframe_flobdec_ids[100];
char *animframe_module_config;
uint animframe_fade_palette[256];
uint animframe_debug_flags;
int animframe_num_flobdec;
byte *animframe_overlay_buffer;
byte *animframe_preload_buffer;
int animframe_overlay_size;
int animframe_preload_size;
int animframe_preload_used;
uint animframe_fade_steps;
int animframe_preload_last_chunk;
int animframe_preload_first_word;
memory_services *animframe_memory;
bitmap_services *animframe_bitmap;
LecShare_ServiceTable *animframe_lecshare;
virtherc_services *animframe_virtherc;
video_services *animframe_video;
