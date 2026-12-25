/* Writtga.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_writetga_lecmodule_interface = {
    .Register = img_writetga_Register,
    .Unregister = img_writetga_Unregister,
    .Startup = img_writetga_Startup,
    .Shutdown = img_writetga_Shutdown
};
writeanim_services img_writetga_interface = {
    .Info = img_writetga_Info,
    .Open = img_writetga_Open,
    .Close = img_writetga_Close,
    .field_0xc = FUN_0053642a,
    .PutFrame = img_writetga_PutFrame,
    .Save = img_writetga_Save,
    .Recognize = img_writetga_CheckExtension,
    .field_0x1c = FUN_00536812,
    .field_0x20 = FUN_0053681a
};
memory_services *img_writetga_memory;
file_services *img_writetga_file;
bitmap_services *img_writetga_bitmap;
LecShare_ServiceTable *img_writetga_lecshare;
char *img_writetga_module_config;
