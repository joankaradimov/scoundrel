/* Bitmap.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface bitmap_lecmodule_interface = {
    .Register = bitmap_register,
    .Unregister = bitmap_unregister,
    .Startup = bitmap_startup,
    .Shutdown = bitmap_shutdown
};
bitmap_services bitmap_interface = {.alloc = bitmap_alloc, .create = bitmap_create, .free = bitmap_free};
memory_services *bitmap_memory;
LecShare_ServiceTable *bitmap_lecshare;
char *bitmap_module_config;
video_services *bitmap_video;
