/* registry.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char registry_software[104] = "Software";
char registry_company[104] = "LucasArts Entertainment Company";
char registry_product[104] = "Generic Product";
char registry_version[104] = "v1.0";
LecShare_ModuleInterface registry_lecmodule_interface = {
    .Register = timer_register,
    .Unregister = registry_unregister,
    .Startup = registry_startup,
    .Shutdown = registry_shutdown
};
registry_services registry_interface = {
    .set_entry = registry_set_entry,
    .read_value = registry_read_value,
    .write_value = registry_write_value,
    .read_data = registry_read_data,
    .write_data = registry_write_data,
    .read_string = (registry_services_read_string_fn *)registry_read_data,
    .write_string = registry_write_string
};
LecShare_ServiceTable *registry_lecshare;
char *registry_module_config;
char registry_class_software[1];
char registry_class_company[1];
char registry_class_product[1];
char registry_class_version[1];
