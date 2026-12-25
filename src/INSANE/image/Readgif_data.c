/* Readgif.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_readgif_lecmodule_interface = {
    .Register = img_readgif_Register,
    .Unregister = img_readgif_Unregister,
    .Startup = img_readgif_Startup,
    .Shutdown = img_readgif_Shutdown
};
readanim_services img_readgif_interface = {
    .Info = img_readgif_Info,
    .Open = img_readgif_Open,
    .Close = img_readgif_Close,
    .GetInfo = img_readgif_GetInfo,
    .GetFrame = img_readgif_GetFrame,
    .Load = img_readgif_Load,
    .Recognize = img_readgif_Recognize
};
img_readgif_interlace_pass img_readgif_interlace_passes[4] = {
    {.row_step = 8},
    {.first_row = 4, .row_step = 8},
    {.first_row = 2, .row_step = 4},
    {.first_row = 1, .row_step = 2}
};
memory_services *img_readgif_memory;
file_services *img_readgif_file;
LecShare_ServiceTable *img_readgif_lecshare;
char *img_readgif_module_config;
