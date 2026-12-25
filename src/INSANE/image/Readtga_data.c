/* Readtga.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readtga_lecmodule_interface = {
    .Register = img_readtga_Register,
    .Unregister = img_readtga_Unregister,
    .Startup = img_readtga_Startup,
    .Shutdown = img_readtga_Shutdown
};
readanim_services img_readtga_interface = {
    .Info = img_readtga_Info,
    .Open = img_readtga_Open,
    .Close = img_readtga_Close,
    .GetInfo = img_readtga_GetInfo,
    .GetFrame = img_readtga_GetFrame,
    .Load = img_readtga_Load,
    .Recognize = img_readtga_Recognize
};
memory_services *img_readtga_memory;
file_services *img_readtga_file;
bitmap_services *img_readtga_bitmap;
LecShare_ServiceTable *img_readtga_lecshare;
char *img_readtga_module_config;
