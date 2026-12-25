#include "rs3d_decls.h"

/* getedit.c: the window system's dialog for editing a text of several lines, an edit widget with Okay and
   Cancel. The front end's editor uses it for the code of scripts, for script files and for the texts of its
   objects. The window's place and size are kept from one call to the next. */

/* Widget types. */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 0x1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_EDIT
#define GUI_TYPE_EDIT 0x3c
#endif

/* Flags of the gui_create functions, by the winobj flags they become. */
#ifndef GUI_ADD_WIDTH
#define GUI_ADD_WIDTH 0x400
#endif
#ifndef GUI_ADD_HEIGHT
#define GUI_ADD_HEIGHT 0x800
#endif
#ifndef GUI_FROM_RIGHT
#define GUI_FROM_RIGHT 0x1000
#endif
#ifndef GUI_FROM_BOTTOM
#define GUI_FROM_BOTTOM 0x2000
#endif
#ifndef GUI_INSIDE_MARGINS
#define GUI_INSIDE_MARGINS 0x4000
#endif
/* A flag of gui_create_edit: the edit becomes the active window. */
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif

#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
#endif
#ifndef GUI_WINDOW_MODAL
#define GUI_WINDOW_MODAL 0x8
#endif
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000
#endif
#ifndef GUI_WINDOW_RESIZE
#define GUI_WINDOW_RESIZE 0x20000
#endif
#ifndef GUI_WINDOW_CLOSE_BUTTON
#define GUI_WINDOW_CLOSE_BUTTON 0x80000
#endif

#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif

/* The message that has a widget return its text in a new block of memory. */
#ifndef GUI_MSG_GET_ALLOCATED
#define GUI_MSG_GET_ALLOCATED 13
#endif

#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Lets the user edit a text of up to max_lines lines in a window with the given title, and returns when
   the user is done. The edit starts with initial or, where that is NULL, with *text, so one of the two
   pointers has to be given; style NULL is the default style. Okay frees *text and stores the new text
   there, with a newline behind every line: a block the caller owns, or NULL when the edit has no lines
   or there is no memory for it; with text NULL the new text is lost. Returns 0 after Okay, also when the
   memory is missing, 1 after Cancel, the close button or Escape, which leave *text alone, and the error of
   gui_create_window when the window could not be made. The window's place and size are kept for the next
   call. */
uint __cdecl gui_get_edit(void *style, char *title, int max_lines, char **text, char *initial)
{
    int okay;
    int cancel;
    void *window;
    void *edit;
    int button_w;
    int button_h;
    char *okay_label;
    char *cancel_label;
    int okay_key;
    int cancel_key;
    int result;
    int key;
    uint buttons;
    winobj *edit_win;
    winobj *dialog;

    okay = 0;
    cancel = 0;
    window = NULL;
    button_h = GUI_UNIT;
    button_w = GUI_UNIT * 2;
    okay_label = "Okay";
    cancel_label = "Cancel";
    okay_key = 'o';
    cancel_key = 'c';
    if (style == NULL) {
        style = gui_default_style;
    }
    button_h = gui_fit_label_height(button_h, okay_label);
    button_h = gui_fit_label_height(button_h, cancel_label) + 8;
    button_w = gui_fit_label_width(button_w, okay_label);
    button_w = gui_fit_label_width(button_w, cancel_label) + 8;
    mouse_input->Show();

    /* the first time, or where the last window would not fit: seven eighths of the screen, centered */
    if (gui_get_edit_width == 0 || gui_get_edit_x + gui_get_edit_width > gui_root->draw.width
        || gui_get_edit_height == 0 || gui_get_edit_y + gui_get_edit_height > gui_root->draw.height) {
        gui_get_edit_width = gui_root->draw.width * 7 / 8;
        gui_get_edit_height = gui_root->draw.height * 7 / 8;
        gui_get_edit_x = gui_root->draw.width / 2 - gui_get_edit_width / 2;
        gui_get_edit_y = gui_root->draw.height / 2 - gui_get_edit_height / 2;
    }

    result = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, gui_get_edit_x, gui_get_edit_y,
                               gui_get_edit_width, gui_get_edit_height, gui_close_flag_proc, &cancel,
                               GUI_WINDOW_ACTIVATE | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_MODAL
                                   | GUI_WINDOW_DRAG | GUI_WINDOW_RESIZE | GUI_WINDOW_CLOSE_BUTTON,
                               style, NULL, title);
    if (result != 0) {
        /* note: the mouse pointer is not restored on this way out */
        return result;
    }
    gui_create_edit(&edit, GUI_TYPE_EDIT, window, 2, 2, -4, -button_h - 4, NULL, &okay,
                    GUI_ACTIVATE | GUI_ADD_WIDTH | GUI_ADD_HEIGHT | GUI_INSIDE_MARGINS, style,
                    initial != NULL ? initial : *text, max_lines);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -2, -2, button_w, button_h, gui_flag_proc, &okay,
                      GUI_BUTTON_DOUBLE_FRAME | GUI_FROM_RIGHT | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS,
                      style, okay_label, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -4 - button_w, -2, button_w, button_h, gui_flag_proc,
                      &cancel,
                      GUI_BUTTON_INNER_FRAME | GUI_FROM_RIGHT | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS,
                      style, cancel_label, cancel_key);
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        /* the window's place, not needed while it is open, holds the mouse's */
        mouse_input->Read(&gui_get_edit_x, &gui_get_edit_y, &buttons, 0);
        gui_process_input(gui_get_edit_x, gui_get_edit_y, buttons, key);
    } while (key != KEY_ESCAPE && okay == 0 && cancel == 0);

    if (okay != 0 && text != NULL) {
        if (*text != NULL) {
            if (*text != NULL) {
                gui_memory->free(*text, "F:\\btm\\INSANE\\source\\WINDOW\\Getedit.c", 130);
            }
            *text = NULL;
        }
        edit_win = edit;
        (void)(edit_win->proc != NULL
                   ? edit_win->proc(edit_win, GUI_MSG_GET_ALLOCATED, 0x19, NULL, text, 0, 0, 0)
                   : 0);
    }

    dialog = window;
    gui_get_edit_width = dialog->screen.width;
    gui_get_edit_height = dialog->screen.height;
    gui_get_edit_x = dialog->screen.x;
    gui_get_edit_y = dialog->screen.y;
    winobj_free(&window);
    mouse_input->Restore();
    return okay == 0;
}
