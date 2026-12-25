/* directory.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface directory_lecmodule_interface = {
    .Register = directory_register,
    .Unregister = directory_unregister,
    .Startup = directory_startup,
    .Shutdown = directory_shutdown
};
directory_services directory_interface = {
    .list = directory_list,
    .get_cwd = directory_get_cwd,
    .get_parent = directory_get_parent,
    .resolve = directory_resolve,
    .get_drives = directory_get_drives,
    .exists = directory_exists,
    .rename = directory_rename,
    .remove = directory_remove
};
file_services *directory_file;
LecShare_ServiceTable *directory_lecshare;
char *directory_module_config;
