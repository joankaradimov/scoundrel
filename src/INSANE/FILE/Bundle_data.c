/* Bundle.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

bundle_prompt_cb bundle_disk_prompt = bundle_prompt_disk;
char bundle_name_format[200] = "BUNDLE.%03d";
int bundle_num_search_paths = 1;
LecShare_ModuleInterface bundle_lecmodule_interface = {
    .Register = stdio_register,
    .Unregister = bundle_unregister,
    .Startup = bundle_startup,
    .Shutdown = bundle_shutdown
};
filio_services bundle_interface = {
    .open = bundle_open,
    .close = bundle_close,
    .read = bundle_read,
    .write = bundle_write,
    .tell = bundle_tell,
    .seek = bundle_seek,
    .flush = bundle_flush
};
debug_services bundle_debug_interface = {
    .info = bundle_debug_info,
    .setflags = bundle_debug_setflags,
    .getflags = bundle_debug_getflags
};
memory_services *bundle_memory;
LecShare_ServiceTable *bundle_lecshare;
filio_services *bundle_filio;
virtherc_services *bundle_virtherc;
char bundle_search_paths[5][200];
list_header bundle_list;
char *bundle_module_config;
uint bundle_debug_flags;
char bundle_root_dir[200];
char bundle_log_path[264];
void *bundle_log_file;
char bundle_unbundled_dir[200];
