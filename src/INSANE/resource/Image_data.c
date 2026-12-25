/* Image.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface imagebank_lecmodule_interface = {
    .Register = imagebank_register,
    .Unregister = imagebank_unregister,
    .Startup = imagebank_startup,
    .Shutdown = imagebank_shutdown
};
imagebank_services imagebank_interface = {
    .create = imagebank_create,
    .free = imagebank_free,
    .insert = imagebank_insert,
    .remove = imagebank_remove,
    .get_width = imagebank_get_width,
    .get_height = imagebank_get_height,
    .get_count = imagebank_get_count,
    .get_bitmap = imagebank_get_bitmap
};
memory_services *imagebank_memory;
bitmap_services *bitmap_storage;
LecShare_ServiceTable *imagebank_lecshare;
char *imagebank_module_config;
