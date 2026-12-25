/* insane_virtherc.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface virtherc_lecmodule_interface = {
    .Register = virtherc_register,
    .Unregister = virtherc_unregister,
    .Startup = virtherc_startup,
    .Shutdown = virtherc_shutdown
};
virtherc_services virtherc_interface = {
    .set_cursor = virtherc_set_cursor,
    .get_cursor = virtherc_get_cursor,
    .putc = virtherc_putc,
    .printf = virtherc_printf,
    .printf_nowrap = virtherc_printf_nowrap,
    .fill_rect = virtherc_fill_rect,
    .get_height = virtherc_get_height,
    .get_width = virtherc_get_width,
    .get_row = virtherc_get_row
};
memory_services *virtherc_memory;
bitmap_services *virtherc_bitmap;
LecShare_ServiceTable *virtherc_lecshare;
int virtherc_width;
int virtherc_height;
bitmap *virtherc_screen;
int virtherc_cursor_x;
int virtherc_cursor_y;
char virtherc_text_buffer[1000];
char *virtherc_module_config;
