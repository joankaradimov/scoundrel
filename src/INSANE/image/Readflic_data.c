/* Readflic.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface fle_flic_lecmodule_interface = {
    .Register = fle_flic_Register,
    .Unregister = fle_flic_Unregister,
    .Startup = fle_flic_Startup,
    .Shutdown = fle_flic_Shutdown
};
readanim_services fle_flic_interface = {
    .Info = fle_flic_Info,
    .Open = fle_flic_Open,
    .Close = fle_flic_Close,
    .GetInfo = fle_flic_GetInfo,
    .GetFrame = fle_flic_read_frame,
    .Load = fle_flic_Load,
    .Recognize = fle_flic_Recognize
};
memory_services *fle_flic_memory;
file_services *fle_flic_file;
LecShare_ServiceTable *fle_flic_lecshare;
char *fle_flic_module_config;
