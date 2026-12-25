/* O_field.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface swe_string_lecmodule_interface = {
    .Register = swe_StringRegister,
    .Unregister = swe_StringUnregister,
    .Startup = swe_StringStartup,
    .Shutdown = swe_StringShutdown
};
scrobject_services swe_string_interface = {
    .Describe = swe_StringDescribe,
    .Alloc = swe_StringAlloc,
    .Free = swe_StringFree,
    .Load = swe_StringLoad,
    .Save = swe_StringSave,
    .BeginUpdateLinks = swe_StringBeginUpdateLinks,
    .EndUpdateLinks = swe_StringEndUpdateLinks,
    .UpdateLinks = (scrobject_services_UpdateLinks_fn *)swe_StringUpdateLinks,
    .Update = swe_StringUpdate,
    .Animate = swe_StringAnimate,
    .Draw = swe_StringDraw,
    .Modify = swe_StringModify,
    .Properties = swe_StringProperties,
    .Import = swe_StringImport,
    .Export = swe_StringExport,
    .Drag = swe_StringDrag,
    .Activate = swe_StringActivate,
    .SetVal = swe_StringSetVal,
    .GetVal = swe_StringGetVal
};
LecShare_ServiceTable *swe_string_lecshare;
char swe_string_line[200];
char *swe_string_module_config;
