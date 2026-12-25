/* Code.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

clami_native script_default_natives[2] = {{.name = "sleep", .func = sleep, .flags = 1}};
clami_constant script_default_constants[3] = {{.name = "TRUE", .value = 1}, {.name = "FALSE"}};
clami_native *script_natives_option = script_default_natives;
clami_constant *script_constants_option = script_default_constants;
LecShare_ModuleInterface script_lecmodule_interface = {
    .Register = script_register,
    .Unregister = script_unregister,
    .Startup = script_startup,
    .Shutdown = script_shutdown
};
clami_script_services script_interface = {
    .code_freeall = code_freeall,
    .code_create = code_create,
    .code_free = code_free,
    .code_savestate = code_savestate,
    .code_loadstate = code_loadstate,
    .code_load = code_load,
    .code_save = code_save,
    .code_get_source = code_getsource,
    .code_is_running = code_isrunning,
    .code_run = code_run,
    .code_stop_owner = code_stopowner,
    .code_is_owner_running = code_isownerrunning,
    .code_run_threads = code_runthreads,
    .code_get_native_count = code_getnativecount,
    .code_get_native = code_getnative,
    .code_get_constant_count = code_getconstantcount,
    .code_get_constant = code_getconstant
};
debug_services script_debug_interface = {
    .info = script_debug_info,
    .setflags = script_debug_setflags,
    .getflags = script_debug_getflags
};
int code_max = 100;
int thread_max = 100;
int code_autocompile = 1;
memory_services *script_memory;
int script_max_threads_option;
file_services *script_file;
clami_constant *code_constants;
LecShare_ServiceTable *script_lecshare;
clami_native *code_natives;
char code_line_buffer[200];
int code_num_natives;
virtherc_services *script_virtherc;
int script_max_code_option;
char *script_module_config;
int code_num_constants;
clami_symtable_services *script_symtable;
clami_code **code_table;
clami_thread *thread_table;
uint script_debug_flags;
int thread_single_step;
