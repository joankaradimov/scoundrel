/* Symbol.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface symtable_lecmodule_interface = {
    .Register = symtable_register,
    .Unregister = symtable_unregister,
    .Startup = symtable_startup,
    .Shutdown = symtable_shutdown
};
clami_symtable_services symtable_interface = {
    .symtable_reset = symtable_reset,
    .symtable_create = symtable_create,
    .symtable_free = symtable_free,
    .symtable_savestate = symtable_savestate,
    .symtable_loadstate = symtable_loadstate,
    .variable_alloc_str = variable_allocstr,
    .variable_alloc = variable_alloc,
    .variable_free = variable_free,
    .variable_find_str = variable_findstr,
    .variable_find = variable_find,
    .variable_getval = variable_getval,
    .variable_setval = variable_setval,
    .variable_rename = variable_rename,
    .variable_resize = variable_resize,
    .symtable_dump = symtable_dump
};
int symtable_max = 100;
byte variable_type_size[16] = {1, 1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 1, 1};
memory_services *symtable_memory;
file_services *symtable_file;
int symtable_max_option;
LecShare_ServiceTable *symtable_lecshare;
virtherc_services *symtable_virtherc;
char *symtable_module_config;
int symtable_used;
clami_symtable *symtable_table;
