#include "rs3d_decls.h"

/* getbar.c: the window system's progress window: a line of text, a bar and a button to stop. The front end
   opens one while it indexes a database or writes a sorted or filtered copy; it does not look at the answer
   of gui_bar_update, so the Cancel button there stops nothing. */

#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif

/* gui_create_window's flags */
#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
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

/* gui_create_button's flags */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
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

/* the colors of a style */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Opens a progress bar window in the middle of the root window and returns its handle for
   gui_bar_update and gui_bar_close, or NULL where it cannot be made. style NULL is the default
   style; button is the label of the button that asks to stop, key its key, and with button NULL
   there is none, only the window's close box. style, title and button are kept by their address, so
   they have to last as long as the window. */
void *__cdecl gui_bar_open(void *style, char *title, char *button, int key)
{
    int button_width;
    int button_height;
    int width;
    int height;
    int x;
    int y;
    int err;
    gui_bar *bar;

    button_height = GUI_UNIT;
    button_width = GUI_UNIT * 2;
    if (style == NULL) {
        style = gui_default_style;
    }
    button_height = gui_fit_label_height(button_height, button) + 8;
    button_width = gui_fit_label_width(button_width, button) + 8;

    bar = gui_memory->alloc(sizeof(gui_bar), "F:\\btm\\INSANE\\source\\WINDOW\\getbar.c", 55);
    if (bar != NULL) {
        bar->style = style;
        bar->cancelled = 0;
        width = gui_root->draw.width * 3 / 5;
        height = gui_root->draw.height / 4;
        x = gui_root->draw.width / 2 - width / 2;
        y = gui_root->draw.height / 2 - height / 2;
        err = gui_create_window(&bar->win, GUI_TYPE_WINDOW, NULL, x, y, width, height,
                                gui_close_flag_proc, &bar->cancelled,
                                GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG |
                                    GUI_WINDOW_INNER_FRAME | GUI_WINDOW_ACTIVATE,
                                style, NULL, title);
        if (err != 0) {
            return NULL; /* note: bar is not freed */
        }
        if (bar->win != NULL) {
            if (button != NULL) {
                gui_create_button(NULL, GUI_TYPE_BUTTON, bar->win, -2, -2, button_width,
                                  button_height, gui_flag_proc, &bar->cancelled,
                                  GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT |
                                      GUI_BUTTON_INNER_FRAME,
                                  style, button, key);
            }
            winobj_draw(bar->win, NULL, 0);
            winobj_refresh(bar->win, NULL, 0);
            return bar;
        }
        if (bar != NULL) {
            gui_memory->free(bar, "F:\\btm\\INSANE\\source\\WINDOW\\getbar.c", 82);
        }
        bar = NULL;
    }
    return NULL;
}

/* Draws the bar filled to value of total, value kept within 0 and total, and the text that format
   and its arguments make, and passes the mouse and the next key to the windows. Returns 1 once the
   button or the window's close box was used, at this call or an earlier one, else 0. handle is
   gui_bar_open's, not NULL; total must not be 0, and the text has to fit in 516 bytes. */
int __cdecl gui_bar_update(void *handle, int value, int total, char *format, ...)
{
    gui_bar *bar;
    winobj *win;
    bitmap *bitmap;
    bitmap_clip_rect *rect;
    int x;
    int y;
    int width;
    int height;
    char text[516];
    va_list args;

    bar = handle;
    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);

    win = bar->win;
    rect = &win->draw;
    bitmap = win->draw_bitmap;
    x = win->draw.x;
    y = win->draw.y;
    width = win->draw.width;
    height = win->draw.height;
    if (value < 0) {
        value = 0;
    }
    if (value > total) {
        value = total;
    }
    winobj_draw(bar->win, NULL, 0);
    gui_text->draw(gui_font, bitmap, rect, x + width / 2, y + 30, bar->style[GUI_STYLE_TEXT],
                   bar->style[GUI_STYLE_INSET_FACE], TEXT_ALIGN_CENTER, rect, text);
    /* the sunken trough, then the raised bar in it */
    bitmap_draw_bevel_rect(bitmap, NULL, x + width / 8, y + height / 2 - GUI_UNIT / 2,
                           width * 3 / 4, GUI_UNIT + 4, bar->style[GUI_STYLE_SHADOW],
                           bar->style[GUI_STYLE_FACE], bar->style[GUI_STYLE_HILITE]);
    bitmap_draw_bevel_rect(bitmap, NULL, x + width / 8 + 2, y + height / 2 - GUI_UNIT / 2 + 2,
                           (width * 3 / 4 - 4) * value / total, GUI_UNIT,
                           bar->style[GUI_STYLE_HILITE], bar->style[GUI_STYLE_FACE],
                           bar->style[GUI_STYLE_SHADOW]);
    winobj_refresh(bar->win, NULL, 0);
    gui_poll();
    return bar->cancelled;
}

/* Closes a progress bar window and frees its record. bar is gui_bar_open's handle; with NULL nothing
   happens. */
void __cdecl gui_bar_close(void *bar)
{
    winobj_free(bar); /* the window's pointer is the record's first member */
    if (bar != NULL) {
        gui_memory->free(bar, "F:\\btm\\INSANE\\source\\WINDOW\\getbar.c", 148);
    }
    bar = NULL;
}
