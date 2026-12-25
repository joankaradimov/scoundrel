#include "rs3d_decls.h"

/* gui_get_choice: the window system's dialog that offers one button for each of a list of texts and returns
   the index of the one pressed. The front end's editor asks with it for the type of a new object, for what
   to do to a graphic and for the module whose debug flags to turn on. */

#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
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
#ifndef GUI_ADD_WIDTH
#define GUI_ADD_WIDTH 0x400 /* the width is added to the parent's */
#endif
#ifndef GUI_INSIDE_MARGINS
#define GUI_INSIDE_MARGINS 0x4000 /* the place is relative to the parent's inner rectangle */
#endif

#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

/* Runs a dialog with one button for each of the count labels, and returns the index of the one
   pressed. values, where it is not NULL, holds a shortcut key for each button; style NULL is the
   default style. Returns -1 when the dialog is closed or Escape is pressed before a choice, and
   gui_create_window's error when there is no window. count must not be 0: the height is divided by
   it. */
int __cdecl gui_get_choice(void *style, char *title, int count, char **labels, int *values)
{
    void *window = NULL;
    int closed = 0;
    winobj *win;
    int max_width;
    int text_size;
    int row_height;
    int win_width;
    int win_height;
    int x;
    int y;
    int i;
    int err;
    int key;
    uint buttons;

    if (style == NULL) {
        style = gui_default_style;
    }
    mouse_input->Show();
    gui_choice_result = -1;

    max_width = gui_root->draw.width / 3;
    text_size = gui_text->get_width(gui_font, title);
    if (text_size > max_width) {
        max_width = text_size;
    }
    row_height = (gui_root->screen.width * 8 / 320 < 16) ? 16 : gui_root->screen.width * 8 / 320;
    for (i = 0; i < count; i++) {
        text_size = gui_text->get_width(gui_font, labels[i]);
        if (text_size > max_width) {
            max_width = text_size;
        }
        text_size = gui_text->get_height(gui_font, labels[i]);
        if (text_size > row_height) {
            row_height = text_size;
        }
    }
    row_height += 8;
    win_width = max_width + 50;
    win_height = row_height * count
                 + ((gui_root->screen.width * 8 / 320 < 16) ? 16 : gui_root->screen.width * 8 / 320) * 5;
    x = gui_root->draw.width / 2 - win_width / 2;
    y = gui_root->draw.height / 2 - win_height / 2;

    err = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, x, y, win_width, win_height, gui_close_flag_proc, &closed,
                            GUI_WINDOW_ACTIVATE | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_MODAL | GUI_WINDOW_DRAG
                                | GUI_WINDOW_RESIZE | GUI_WINDOW_CLOSE_BUTTON,
                            style, NULL, title);
    if (err != 0) {
        /* note: the mouse pointer shown above is not restored on this way out */
        return err;
    }

    win = window;
    row_height = (win->inner_draw.height - 10) / count;
    for (i = 0; i < count; i++) {
        /* 0x1 makes a new window, string or text field the active window; a button does not read it */
        gui_create_button(NULL, GUI_TYPE_BUTTON, window, 10, i * row_height + 5, -20, row_height - 4,
                          gui_get_choice_proc, (void *)i,
                          GUI_INSIDE_MARGINS | GUI_ADD_WIDTH | GUI_BUTTON_INNER_FRAME | 0x1,
                          style, labels[i], (values != NULL) ? values[i] : 0);
    }
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        gui_process_input(x, y, buttons, key);
    } while (closed == 0 && key != KEY_ESCAPE && gui_choice_result < 0);

    winobj_free(&window);
    mouse_input->Restore();
    return gui_choice_result;
}

/* The callback of the dialog's buttons: a button pressed stores its index, which is its user value,
   in gui_choice_result. Returns 2 for every message, which leaves the button's own handling of it
   to go on. */
int __cdecl gui_get_choice_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    if (msg == GUI_MSG_ACTION) {
        gui_choice_result = (int)user;
    }
    return 2;
}
