/* Writauto.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface img_writeauto_lecmodule_interface = {
    .Register = img_writeauto_Register,
    .Unregister = img_writeauto_Unregister,
    .Startup = img_writeauto_Startup,
    .Shutdown = img_writeauto_Shutdown
};
writeanim_services img_writeauto_interface = {
    .Info = img_writeauto_Info,
    .Open = img_writeauto_Open,
    .Close = img_writeauto_Close,
    .field_0xc = FUN_00536c79,
    .PutFrame = img_writeauto_PutFrame,
    .Save = img_writeauto_Save,
    .Recognize = img_writeauto_Recognize,
    .field_0x1c = FUN_00536d1b,
    .field_0x20 = FUN_00536d4f
};
memory_services *img_writeauto_memory;
file_services *img_writeauto_file;
LecShare_ServiceTable *img_writeauto_lecshare;
char *img_writeauto_module_config;
