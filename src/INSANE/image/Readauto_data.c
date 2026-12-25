/* Readauto.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readauto_lecmodule_interface = {
    .Register = img_readauto_Register,
    .Unregister = img_readauto_Unregister,
    .Startup = img_readauto_Startup,
    .Shutdown = img_readauto_Shutdown
};
readanim_services img_readauto_interface = {
    .Info = img_readauto_Info,
    .Open = img_readauto_Open,
    .Close = img_readauto_Close,
    .GetInfo = img_readauto_GetInfo,
    .GetFrame = img_readauto_GetFrame,
    .Load = img_readauto_Load,
    .Recognize = img_readauto_Recognize
};
memory_services *img_readauto_memory;
file_services *img_readauto_file;
LecShare_ServiceTable *img_readauto_lecshare;
char *img_readauto_module_config;
