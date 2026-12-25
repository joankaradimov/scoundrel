/* Dirty.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface swe_dirtyrect_lecmodule_interface = {
    .Register = swe_DirtyRectRegister,
    .Unregister = swe_DirtyRectUnregister,
    .Startup = swe_DirtyRectStartup,
    .Shutdown = swe_DirtyRectShutdown
};
debug_services swe_dirtyrect_debug_interface = {
    .info = swe_DirtyRectDebugDescribe,
    .setflags = swe_DirtyRectDebugSetFlags,
    .getflags = swe_DirtyRectDebugGetFlags
};
LecShare_ServiceTable *swe_dirtyrect_lecshare;
virtherc_services *swe_dirtyrect_virtherc;
bitmap_clip_rect dirty_rects[50];
char *swe_dirtyrect_module_config;
int num_dirty_rects;
uint swe_dirtyrect_debug_flags;
