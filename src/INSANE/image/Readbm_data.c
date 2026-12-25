/* Readbm.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readbm_lecmodule_interface = {
    .Register = img_readbm_Register,
    .Unregister = img_readbm_Unregister,
    .Startup = img_readbm_Startup,
    .Shutdown = img_readbm_Shutdown
};
readanim_services img_readbm_interface = {
    .Info = img_readbm_Info,
    .Open = img_readbm_Open,
    .Close = img_readbm_Close,
    .GetInfo = img_readbm_GetInfo,
    .GetFrame = img_readbm_GetFrame,
    .Load = img_readbm_Load,
    .Recognize = img_readbm_Recognize
};
memory_services *img_readbm_memory;
file_services *img_readbm_file;
bitmap_services *img_readbm_bitmap;
LecShare_ServiceTable *img_readbm_lecshare;
char *img_readbm_module_config;
