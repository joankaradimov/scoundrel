/* memory.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface memory_lecmodule_interface = {.Register = memory_register, .Unregister = memory_unregister};
memory_services memory_interface = {
    .alloc = (memory_services_alloc_fn *)malloc,
    .free = (memory_services_free_fn *)free,
    .realloc = (memory_services_realloc_fn *)realloc
};
memory_services memory_debug_interface = {
    .alloc = memory_debug_alloc,
    .free = memory_debug_free,
    .realloc = memory_debug_realloc
};
list_header requests;
LecShare_ServiceTable *memory_lecshare;
char *memory_module_config;
int usage;
int maximum_usage;
