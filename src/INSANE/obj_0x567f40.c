#include "rs3d_decls.h"

/* obj@0x567f40: what the ready-made dialogs of INSANE's gui and its progress bar (getbar.c) share: the size
   a button needs for its label, and the callbacks of their buttons and windows, which set a flag of the
   dialog when a button is pressed or the window's close button is. The dialogs wait in a loop for such a
   flag. */

#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5                /* to the owner's callback: the user worked the widget */
#endif
/* GUI_MSG_ACTION's code from a frame window */
#ifndef GUI_ACTION_CLOSE
#define GUI_ACTION_CLOSE 0x1e           /* the close button was pressed */
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Returns the larger of size and the text height of label in the GUI font, or size when label is NULL. */
int __cdecl gui_fit_label_height(int size, char *label)
{
    int text_height;

    if (label != NULL) {
        text_height = gui_text->get_height(gui_font, label);
        if (text_height > size) {
            return text_height;
        }
    }
    return size;
}

/* Returns the larger of size and the text width of label in the GUI font plus a margin of max(16, root window
   width / 40), or size when label is NULL. */
int __cdecl gui_fit_label_width(int size, char *label)
{
    int margin;
    int width;

    if (label != NULL) {
        margin = GUI_UNIT;
        width = gui_text->get_width(gui_font, label) + margin;
        if (width > size) {
            return width;
        }
    }
    return size;
}

/* The callback of the buttons of the gui's dialogs: sets the int user points to to 1 on GUI_MSG_ACTION, whatever
   its code. Returns 0. */
int __cdecl gui_flag_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    int *flag = user;

    if (msg == GUI_MSG_ACTION) {
        *flag = 1;
    }
    return 0;
}

/* The callback of the windows of the gui's dialogs: sets the int user points to to 1 when the window's close button
   is pressed. Returns 0. */
int __cdecl gui_close_flag_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    int *flag = user;

    if (msg == GUI_MSG_ACTION && code == GUI_ACTION_CLOSE) {
        *flag = 1;
    }
    return 0;
}
