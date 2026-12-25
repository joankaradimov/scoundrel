/* Readilbm.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readilbm_lecmodule_interface = {
    .Register = img_readilbm_Register,
    .Unregister = img_readilbm_Unregister,
    .Startup = img_readilbm_Startup,
    .Shutdown = img_readilbm_Shutdown
};
readanim_services img_readilbm_interface = {
    .Info = img_readilbm_Info,
    .Open = img_readilbm_Open,
    .Close = img_readilbm_Close,
    .GetInfo = img_readilbm_GetInfo,
    .GetFrame = img_readilbm_GetFrame,
    .Load = img_readilbm_Load,
    .Recognize = img_readilbm_Recognize
};
byte img_readilbm_plane_masks[8] = {128, 64, 32, 16, 8, 4, 2, 1};
memory_services *img_readilbm_memory;
file_services *img_readilbm_file;
LecShare_ServiceTable *img_readilbm_lecshare;
byte img_readilbm_row_buffer[2000];
char *img_readilbm_module_config;
