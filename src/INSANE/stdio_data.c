/* stdio.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface stdio_lecmodule_interface = {
    .Register = stdio_register,
    .Unregister = stdio_unregister,
    .Startup = stdio_startup,
    .Shutdown = stdio_shutdown
};
filio_services stdio_interface = {
    .open = (filio_services_open_fn *)stdio_open,
    .close = (filio_services_close_fn *)stdio_close,
    .read = (filio_services_read_fn *)stdio_read,
    .write = (filio_services_write_fn *)stdio_write,
    .tell = (filio_services_tell_fn *)stdio_tell,
    .seek = (filio_services_seek_fn *)stdio_seek,
    .flush = (filio_services_flush_fn *)stdio_flush
};
LecShare_ServiceTable *stdio_lecshare;
char *stdio_module_config;
