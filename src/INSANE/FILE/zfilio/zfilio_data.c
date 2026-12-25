/* zfilio.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int zfilio_extension_count = 1;
char *zfilio_extensions[50] = {".gz"};
uint zfilio_debug_flags = 1;
LecShare_ModuleInterface zfilio_lecmodule_interface = {
    .Register = zfilio_register,
    .Unregister = zfilio_unregister,
    .Startup = zfilio_startup,
    .Shutdown = zfilio_shutdown
};
filio_services zfilio_interface = {
    .open = zfilio_open,
    .close = zfilio_close,
    .read = zfilio_read,
    .write = zfilio_write,
    .tell = zfilio_tell,
    .seek = zfilio_seek,
    .flush = zfilio_flush
};
memory_services *zfilio_memory;
LecShare_ServiceTable *zfilio_lecshare;
virtherc_services *zfilio_virtherc;
char *zfilio_module_config;
