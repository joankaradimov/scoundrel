#include "rs3d_decls.h"

/* gui_get_string: the window system's dialog for typing one line of text, with a variant for a number and
   one for letters and digits, which restrict what can be typed. The front end's editor asks for names with
   it, the file requester for a path or a new file name, and gui_form for a number. */

#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_STRING
#define GUI_TYPE_STRING 0x32
#endif

/* flags of every widget, as the gui_create functions take them */
#ifndef GUI_SCALE_Y
#define GUI_SCALE_Y 0x80
#endif
#ifndef GUI_ADD_WIDTH
#define GUI_ADD_WIDTH 0x400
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

#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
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
/* the string widget becomes the active window when it is created */
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif
#ifndef GUI_STRING_ALNUM
#define GUI_STRING_ALNUM 0x10000
#endif
#ifndef GUI_STRING_DECIMAL
#define GUI_STRING_DECIMAL 0x200000
#endif

#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_GET
#define GUI_MSG_GET 12
#endif
#ifndef GUI_GET_STRING
#define GUI_GET_STRING 24
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Asks for one line of text; gui_request_string says what the parameters and the result are. */
int __cdecl gui_get_string(void *style, char *title, int max_len, char *out, char *text)
{
    return gui_request_string(style, title, max_len, out, text, 0);
}

/* Runs the modal one-line input dialog: a window with the title, Okay, Cancel and a text field that
   starts with text. style NULL is the default style, and flags are GUI_STRING_ flags that restrict what
   can be typed. Okay or Return copies the field's text to out, which needs room for what
   max_len lets the field hold, and returns 0; Cancel, Escape or the close box returns 1, and a window
   that could not be made its error, both with out as it was. text may be out. */
int __cdecl gui_request_string(void *style, char *title, int max_len, char *out, char *text, uint flags)
{
    int okay = 0;
    int cancelled = 0;
    void *window = NULL;
    void *string_win;
    winobj *string;
    int button_h = GUI_UNIT;
    int button_w = GUI_UNIT * 2;
    char *okay_text = "Okay";
    char *cancel_text = "Cancel";
    int okay_key = 'o';
    int cancel_key = 'c';
    int win_w;
    int win_h;
    int x;
    int y;
    uint buttons;
    int key;
    int err;

    if (style == NULL) {
        style = gui_default_style;
    }
    button_h = gui_fit_label_height(button_h, okay_text);
    button_h = gui_fit_label_height(button_h, cancel_text) + 8;
    button_w = gui_fit_label_width(button_w, okay_text);
    button_w = gui_fit_label_width(button_w, cancel_text) + 8;
    mouse_input->Show();

    /* as wide as the text needs, between a half and four fifths of the screen */
    win_w = gui_char_width * max_len + GUI_UNIT * 2;
    win_w = win_w > gui_root->draw.width * 4 / 5 ? gui_root->draw.width * 4 / 5
          : win_w < gui_root->draw.width / 2     ? gui_root->draw.width / 2
                                                 : win_w;
    win_h = gui_root->draw.height / 4 + button_h + GUI_UNIT;
    x = gui_root->draw.width / 2 - win_w / 2;
    y = gui_root->draw.height / 2 - win_h / 2;
    err = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, x, y, win_w, win_h, gui_close_flag_proc, &cancelled,
                            GUI_WINDOW_ACTIVATE | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_MODAL | GUI_WINDOW_DRAG
                                | GUI_WINDOW_RESIZE | GUI_WINDOW_CLOSE_BUTTON,
                            style, NULL, title);
    if (err != 0) {
        return err;
    }

    /* note: none of the three widgets' results is tested, and string_win is unset where the last fails */
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -2, -2, button_w, button_h, gui_flag_proc, &okay,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT | GUI_BUTTON_DOUBLE_FRAME, style,
                      okay_text, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -4 - button_w, -2, button_w, button_h, gui_flag_proc, &cancelled,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT | GUI_BUTTON_INNER_FRAME, style,
                      cancel_text, cancel_key);
    gui_create_string(&string_win, GUI_TYPE_STRING, window, GUI_UNIT, 400, -GUI_UNIT * 2, GUI_UNIT + 4,
                      gui_request_string_proc, &okay, flags | (GUI_ADD_WIDTH | GUI_SCALE_Y | GUI_ACTIVATE), style,
                      text, max_len);
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        gui_process_input(x, y, buttons, key);
    } while (key != KEY_ESCAPE && okay == 0 && cancelled == 0);

    if (okay != 0) {
        string = string_win;
        if (string->proc != NULL) {
            string->proc(string, GUI_MSG_GET, GUI_GET_STRING, NULL, out, 0, 0, 0);
        }
    }
    winobj_free(&window);
    mouse_input->Restore();
    return okay == 0;
}

/* Callback of the dialog's text field: sets the caller's okay flag when Return is pressed. It returns 2
   for every message, with which the field goes on to handle the message itself. */
int __cdecl gui_request_string_proc(void *win, int msg, int code, void *user, void *key, int p6, int p7, int p8)
{
    int *okay = user;

    if (msg == GUI_MSG_KEY && (int)key == KEY_RETURN) {
        *okay = 1;
    }
    return 2;
}

/* gui_get_string for letters, digits and a leading minus sign only. */
int __cdecl gui_get_alnum(void *style, char *title, int max_len, char *out, char *text)
{
    return gui_request_string(style, title, max_len, out, text, GUI_STRING_ALNUM);
}

/* gui_get_string for a number: digits, '.' and a leading minus sign only. */
int __cdecl gui_get_number(void *style, char *title, int max_len, char *out, char *text)
{
    return gui_request_string(style, title, max_len, out, text, GUI_STRING_DECIMAL);
}
