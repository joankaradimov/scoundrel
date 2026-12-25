/* readjpeg.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readjpeg_lecmodule_interface = {
    .Register = img_readjpeg_Register,
    .Unregister = img_readjpeg_Unregister,
    .Startup = img_readjpeg_Startup,
    .Shutdown = img_readjpeg_Shutdown
};
readanim_services img_readjpeg_interface = {
    .Info = img_readjpeg_Info,
    .Open = img_readjpeg_Open,
    .Close = img_readjpeg_Close,
    .GetInfo = img_readjpeg_GetInfo,
    .GetFrame = img_readjpeg_GetFrame,
    .Load = img_readjpeg_Load,
    .Recognize = img_readjpeg_Recognize
};
memory_services *img_readjpeg_memory;
jpeg_error_mgr img_readjpeg_error_mgr;
file_services *img_readjpeg_file;
bitmap_services *img_readjpeg_bitmap;
LecShare_ServiceTable *img_readjpeg_lecshare;
char *img_readjpeg_module_config;
