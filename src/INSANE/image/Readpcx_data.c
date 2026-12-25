/* Readpcx.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readpcx_lecmodule_interface = {
    .Register = img_readpcx_Register,
    .Unregister = img_readpcx_Unregister,
    .Startup = img_readpcx_Startup,
    .Shutdown = img_readpcx_Shutdown
};
readanim_services img_readpcx_interface = {
    .Info = img_readpcx_Info,
    .Open = img_readpcx_Open,
    .Close = img_readpcx_Close,
    .GetInfo = img_readpcx_GetInfo,
    .GetFrame = img_readpcx_GetFrame,
    .Load = img_readpcx_Load,
    .Recognize = img_readpcx_Recognize
};
memory_services *img_readpcx_memory;
file_services *img_readpcx_file;
LecShare_ServiceTable *img_readpcx_lecshare;
char *img_readpcx_module_config;
