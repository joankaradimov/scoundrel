/* Cdstream.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface streamer_lecmodule_interface = {
    .Register = streamer_register,
    .Unregister = streamer_unregister,
    .Startup = streamer_startup,
    .Shutdown = streamer_shutdown
};
streamer_services streamer_interface = {
    .create = streamer_create,
    .destroy = streamer_destroy,
    .open = streamer_open,
    .is_ready = streamer_is_ready,
    .fill = streamer_fill,
    .get_frame = streamer_get_frame,
    .close = streamer_close,
    .get_fill = streamer_get_fill
};
memory_services *streamer_memory;
LecShare_ServiceTable *streamer_lecshare;
filio_services *streamer_filio;
char *streamer_module_config;
int streamer_frame_pending;
