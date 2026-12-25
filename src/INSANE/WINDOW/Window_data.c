/* Window.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface gui_lecmodule_interface = {
    .Register = gui_register,
    .Unregister = gui_unregister,
    .Startup = gui_startup,
    .Shutdown = gui_shutdown
};
gui_services gui_interface = {
    .poll = gui_poll,
    .process_input = gui_process_input,
    .set_font = gui_set_font,
    .get_font = gui_get_font,
    .field_0x10 = FUN_00556c01,
    .field_0x14 = FUN_00556c06,
    .winobj_alloc = winobj_alloc,
    .winobj_free = winobj_free,
    .winobj_purge = winobj_purge,
    .winobj_resolve_rect = winobj_resolve_rect,
    .winobj_set_margins = winobj_set_margins,
    .winobj_get_active = winobj_get_active,
    .winobj_activate = winobj_activate,
    .winobj_move = winobj_move,
    .winobj_resize = winobj_resize,
    .winobj_draw = winobj_draw,
    .winobj_refresh = winobj_refresh,
    .create_window = gui_create_window,
    .create_custom = gui_create_custom,
    .create_button = gui_create_button,
    .create_label = gui_create_label,
    .create_box = gui_create_box,
    .create_choice = gui_create_choice,
    .create_palette = gui_create_palette,
    .create_menu = gui_create_menu,
    .create_string = gui_create_string,
    .create_edit = gui_create_edit,
    .create_scroll = gui_create_scroll,
    .create_file_list = gui_create_file_list,
    .dialog = {
        .get_file = gui_get_file,
        .get_values = gui_get_values,
        .get_choice = gui_get_choice,
        .request = gui_request,
        .get_string = gui_get_string,
        .get_alnum = gui_get_alnum,
        .get_number = gui_get_number,
        .get_edit = gui_get_edit,
        .get_list = gui_get_list,
        .form = gui_form,
        .bar_open = gui_bar_open,
        .bar_update = gui_bar_update,
        .bar_close = gui_bar_close
    }
};
dialog_services gui_dialog_interface = {
    .get_file = gui_get_file,
    .get_values = gui_get_values,
    .get_choice = gui_get_choice,
    .request = gui_request,
    .get_string = gui_get_string,
    .get_alnum = gui_get_alnum,
    .get_number = gui_get_number,
    .get_edit = gui_get_edit,
    .get_list = gui_get_list,
    .form = gui_form,
    .bar_open = gui_bar_open,
    .bar_update = gui_bar_update,
    .bar_close = gui_bar_close
};
byte gui_default_style[8] = {7, 8, 3, 0, 0, 14, 1, 6};
char *gui_module_config;
int gui_open_count;
uint gui_last_buttons;
int gui_last_y;
int gui_last_x;
