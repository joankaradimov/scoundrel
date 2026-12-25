/* Debug.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface swe_debug_lecmodule_interface = {
    .Register = swe_DebugRegister,
    .Unregister = swe_DebugUnregister,
    .Startup = swe_DebugStartup,
    .Shutdown = swe_DebugShutdown
};
int swe_debug_module;
LecShare_ServiceTable *swe_debug_lecshare;
char *swe_debug_module_names[20];
debug_services *swe_debug_modules[20];
void *swe_debug_window;
int swe_debug_show;
char *swe_debug_module_config;
int swe_debug_window_x;
int swe_debug_window_y;
int swe_debug_window_width;
int swe_debug_window_height;
int swe_debug_num_modules;
