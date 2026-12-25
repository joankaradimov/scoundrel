/* Link.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface swe_link_lecmodule_interface = {
    .Register = swe_LinkRegister,
    .Unregister = swe_LinkUnregister,
    .Startup = swe_LinkStartup,
    .Shutdown = swe_LinkShutdown
};
debug_services swe_link_debug_interface = {
    .info = swe_LinkDebugDescribe,
    .setflags = swe_LinkDebugSetFlags,
    .getflags = swe_LinkDebugGetFlags
};
int swe_link_underline_x = -1;
int swe_link_underline_y = -1;
animres_services swe_link_animres;
list_header swe_link_local_links;
LecShare_ServiceTable *swe_link_lecshare;
list_header swe_link_index;
char *swe_link_module_config;
byte swe_link_first_chars[65536];
list_header swe_link_user_index;
uint swe_link_debug_flags;
int swe_link_last_owner;
int swe_link_hilite_owner;
int swe_link_hilite_changed;
link *swe_link_hilite_link;
char *swe_link_last_char;
int swe_link_cell_offset;
