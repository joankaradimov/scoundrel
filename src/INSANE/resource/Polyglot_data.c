/* Polyglot.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface polyglot_lecmodule_interface = {
    .Register = polyglot_register,
    .Unregister = polyglot_unregister,
    .Startup = polyglot_startup,
    .Shutdown = polyglot_shutdown
};
polyglot_services polyglot_interface = {
    .open = (polyglot_services_open_fn *)polyglot_open,
    .close = (polyglot_services_close_fn *)polyglot_close,
    .translate = (polyglot_services_translate_fn *)polyglot_translate,
    .set = (polyglot_services_set_fn *)polyglot_set
};
memory_services *polyglot_memory;
file_services *polyglot_file;
polyglot_context *polyglot_default_context;
LecShare_ServiceTable *polyglot_lecshare;
char *polyglot_module_config;
