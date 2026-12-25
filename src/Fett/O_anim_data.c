/* O_anim.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface swe_anim_lecmodule_interface = {
    .Register = swe_AnimRegister,
    .Unregister = swe_AnimUnregister,
    .Startup = swe_AnimStartup,
    .Shutdown = swe_AnimShutdown
};
scrobject_services swe_anim_interface = {
    .Describe = swe_AnimDescribe,
    .Alloc = (scrobject_services_Alloc_fn *)swe_AnimAlloc,
    .Free = (scrobject_services_Free_fn *)swe_AnimFree,
    .Load = (scrobject_services_Load_fn *)swe_AnimLoad,
    .Save = (scrobject_services_Save_fn *)swe_AnimSave,
    .BeginUpdateLinks = swe_AnimBeginUpdateLinks,
    .EndUpdateLinks = swe_AnimEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_AnimUpdateLinks,
    .Update = (scrobject_services_Update_fn *)swe_AnimUpdate,
    .Animate = (scrobject_services_Animate_fn *)swe_AnimAnimate,
    .Draw = (scrobject_services_Draw_fn *)swe_AnimDraw,
    .Modify = (scrobject_services_Modify_fn *)swe_AnimModify,
    .Properties = (scrobject_services_Properties_fn *)swe_AnimProperties,
    .Import = (scrobject_services_Import_fn *)swe_AnimImportBackgroundAnimation,
    .Export = swe_AnimExport,
    .Drag = swe_AnimDrag,
    .Activate = swe_AnimActivate,
    .SetVal = (scrobject_services_SetVal_fn *)swe_AnimSetVal,
    .GetVal = (scrobject_services_GetVal_fn *)swe_AnimGetVal
};
gui_file_filter swe_anim_import_filter = {.count = 3, .patterns = {"*.snm", "*.snt", "*.*"}};
int swe_anim_blit_skip = 1;
LecShare_ServiceTable *swe_anim_lecshare;
char swe_anim_line[200];
char *swe_anim_module_config;
bitmap *swe_anim_draw_bitmap;
void *swe_anim_blit_table;
int swe_anim_blitting;
