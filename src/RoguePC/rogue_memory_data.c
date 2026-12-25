/* rogue_memory.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface rogue_memory_lecmodule_interface = {
    .Register = rogue_memory_Register,
    .Unregister = rogue_memory_Unregister
};
memory_services rogue_memory_interface = {
    .alloc = (memory_services_alloc_fn *)rogue_memory_Alloc,
    .free = (memory_services_free_fn *)rogue_memory_Free,
    .realloc = (memory_services_realloc_fn *)rogue_memory_Realloc
};
memory_services rogue_memory_debug_interface = {
    .alloc = (memory_services_alloc_fn *)rogue_memory_Alloc,
    .free = (memory_services_free_fn *)rogue_memory_Free,
    .realloc = (memory_services_realloc_fn *)rogue_memory_Realloc
};
LecShare_ServiceTable *rogue_memory_lecshare;
char *rogue_memory_module_config;
int rogue_memory_usage;
int rogue_memory_log_count;
