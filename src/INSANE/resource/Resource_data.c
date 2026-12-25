/* Resource.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface resource_lecmodule_interface = {
    .Register = resource_register,
    .Unregister = resource_unregister,
    .Startup = resource_startup,
    .Shutdown = resource_shutdown
};
resource_services resource_interface = {.load = resource_load, .free = resource_free};
memory_services *resource_memory;
file_services *resource_file;
LecShare_ServiceTable *resource_lecshare;
char *resource_module_config;
