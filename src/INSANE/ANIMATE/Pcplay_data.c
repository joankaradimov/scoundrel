/* Pcplay.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface animplay_lecmodule_interface = {
    .Register = animplay_register,
    .Unregister = animplay_unregister,
    .Startup = animplay_startup,
    .Shutdown = animplay_shutdown
};
animplay_services animplay_interface = {
    .play = animplay_play,
    .open = animplay_open,
    .get_frame_time = animplay_get_frame_time,
    .next_frame = animplay_next_frame,
    .display = animplay_display,
    .close = animplay_close,
    .is_load_pending = animplay_is_load_pending,
    .abort = animplay_abort,
    .load = animplay_load,
    .set_state = animplay_set_state,
    .set_rate = animplay_set_rate,
    .reset_timer = animplay_reset_timer,
    .frame_due = animplay_frame_due
};
debug_services animplay_debug_interface = {
    .info = animplay_debug_info,
    .setflags = animplay_debug_setflags,
    .getflags = animplay_debug_getflags
};
int animplay_fill_blocks = 8;
bitmap_services *animplay_bitmap;
int INT_006b0f40;
int INT_006b0f44;
timer_services *animplay_timer;
char *animplay_module_config;
sound_services *animplay_sound;
uint animplay_debug_flags;
int animplay_sound_started;
virtherc_services *animplay_virtherc;
animframe_services *animplay_animframe;
streamer_services *animplay_streamer;
memory_services *animplay_memory;
