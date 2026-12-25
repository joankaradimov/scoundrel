/* Cache.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int cache_total_available = 5000000;
int cache_maximum_file_size = 2000000;
LecShare_ModuleInterface cache_lecmodule_interface = {
    .Register = cache_register,
    .Unregister = cache_unregister,
    .Startup = cache_startup,
    .Shutdown = cache_shutdown
};
filio_services cache_interface = {
    .open = cache_open,
    .close = cache_close,
    .read = cache_read,
    .write = cache_write,
    .tell = cache_tell,
    .seek = (filio_services_seek_fn *)cache_seek,
    .flush = (filio_services_flush_fn *)cache_flush
};
debug_services cache_debug_interface = {
    .info = cache_debug_info,
    .setflags = cache_debug_setflags,
    .getflags = cache_debug_getflags
};
memory_services *cache_memory;
int cache_total_used;
LecShare_ServiceTable *cache_lecshare;
list_header cache_handles;
filio_services *cache_filio;
list_header cache_entries;
virtherc_services *cache_virtherc;
char *cache_module_config;
uint cache_debug_flags;
