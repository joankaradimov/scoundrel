/* stdfile.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface stdfile_lecmodule_interface = {
    .Register = stdfile_register,
    .Unregister = stdfile_unregister,
    .Startup = stdfile_startup,
    .Shutdown = stdfile_shutdown
};
file_services stdfile_interface = {
    .open = stdfile_open,
    .close = stdfile_close,
    .read = stdfile_read,
    .write = stdfile_write,
    .tell = stdfile_tell,
    .seek = stdfile_seek,
    .flush = stdfile_flush,
    .length = stdfile_length,
    .gets = stdfile_gets,
    .eof = stdfile_eof,
    .printf = stdfile_printf,
    .getc = stdfile_getc,
    .putc = stdfile_putc
};
LecShare_ServiceTable *stdfile_lecshare;
filio_services *stdfile_filio;
char *stdfile_module_config;
