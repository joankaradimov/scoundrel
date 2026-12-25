#include "rs3d_decls.h"

/* gui_request: the window system's message box, a text with up to three buttons, which waits for the answer.
   The front end's editor asks its yes-or-no questions and shows its errors with it, and the file requester
   has a deletion confirmed. */

#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif

#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif

/* colors of a style, by index */
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

/* flags of the window */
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

/* flags of the widgets */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif
#ifndef GUI_SCALE_X
#define GUI_SCALE_X 0x40
#endif
#ifndef GUI_SCALE_WIDTH
#define GUI_SCALE_WIDTH 0x100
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
/* the alignment of a label: x is the middle of its text */
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif

/* what the buttons have in common: each a third of the window wide, placed along its lower edge from the right */
#ifndef REQUEST_BUTTON_FLAGS
#define REQUEST_BUTTON_FLAGS \
    (GUI_SCALE_X | GUI_SCALE_WIDTH | GUI_FROM_RIGHT | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS)
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Shows a message box over the middle of the screen, with a title, the text that format and the
   arguments after it make, and up to three buttons, and runs it until it is answered. A button whose
   label is NULL is left out; key1, key2 and key3 are the keys that press the buttons. style NULL is
   the default one. Returns 0 for button1, 1 for button2 or the window's close box, 2 for button3 or
   Escape, or the error of gui_create_window. Nothing checks that the text fits in its 516
   characters. */
int __cdecl gui_request(void *style, char *title, char *button1, char *button2, char *button3, int key1, int key2,
                        int key3, char *format, ...)
{
    int content_width;
    int text_height;
    void *window;
    winobj *box;
    int text_width;
    int err;
    int y;
    int x;
    int height;
    char text[516];
    int pressed3;
    int width;
    int key;
    int button_height;
    int button_width;
    int pressed2;
    int pressed1;
    uint buttons;
    va_list args;

    button_height = GUI_UNIT;
    button_width = GUI_UNIT * 2;
    pressed1 = 0;
    pressed2 = 0;
    pressed3 = 0;
    window = NULL;
    if (style == NULL) {
        style = gui_default_style;
    }
    mouse_input->Show();

    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);

    button_height = gui_fit_label_height(button_height, button1);
    button_height = gui_fit_label_height(button_height, button2);
    button_height = gui_fit_label_height(button_height, button3) + 8;
    button_width = gui_fit_label_width(button_width, button1);
    button_width = gui_fit_label_width(button_width, button2);
    button_width = gui_fit_label_width(button_width, button3) + 8;
    text_height = gui_text->get_height(gui_font, text);
    text_width = gui_text->get_width(gui_font, text);

    content_width = text_width > button_width * 3 ? text_width : button_width * 3;
    width = content_width + GUI_UNIT * 4;
    if (width > gui_root->draw.width) {
        width = gui_root->draw.width;
    } else if (width < gui_root->draw.width * 3 / 5) {
        width = gui_root->draw.width * 3 / 5;
    }
    height = text_height + button_height + GUI_UNIT * 4;
    if (height > gui_root->draw.height) {
        height = gui_root->draw.height;
    } else if (height < gui_root->draw.height / 3) {
        height = gui_root->draw.height / 3;
    }
    x = gui_root->draw.width / 2 - width / 2;
    y = gui_root->draw.height / 2 - height / 2;

    err = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, x, y, width, height, gui_close_flag_proc, &pressed2,
                            GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG | GUI_WINDOW_MODAL
                                | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_ACTIVATE,
                            style, NULL, title);
    if (err != 0) {
        return err;
    }
    box = window;
    /* note: a label created with a button's type, which has no effect: nothing reads a label's type */
    gui_create_label(NULL, GUI_TYPE_BUTTON, window, 500, (box->inner_draw.height - button_height - text_height) / 2, 1,
                     1, NULL, NULL, GUI_INSIDE_MARGINS | GUI_SCALE_X, style, text, GUI_STYLE_TEXT, GUI_STYLE_INSET_FACE,
                     TEXT_ALIGN_CENTER);
    if (button1 != NULL) {
        gui_create_button(NULL, GUI_TYPE_BUTTON, window, -6, -2, 330, button_height, gui_flag_proc, &pressed1,
                          REQUEST_BUTTON_FLAGS | GUI_BUTTON_DOUBLE_FRAME, style, button1, key1);
    }
    if (button2 != NULL) {
        gui_create_button(NULL, GUI_TYPE_BUTTON, window, -337, -2, 330, button_height, gui_flag_proc, &pressed2,
                          REQUEST_BUTTON_FLAGS | GUI_BUTTON_INNER_FRAME, style, button2, key2);
    }
    if (button3 != NULL) {
        gui_create_button(NULL, GUI_TYPE_BUTTON, window, -668, -2, 330, button_height, gui_flag_proc, &pressed3,
                          REQUEST_BUTTON_FLAGS | GUI_BUTTON_INNER_FRAME, style, button3, key3);
    }
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        gui_process_input(x, y, buttons, key);
    } while (key != KEY_ESCAPE && !pressed1 && !pressed2 && !pressed3);

    winobj_free(&window);
    mouse_input->Restore();
    return pressed1 ? 0 : pressed2 ? 1 : 2;
}
