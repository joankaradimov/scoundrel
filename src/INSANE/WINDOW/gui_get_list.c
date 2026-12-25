#include "rs3d_decls.h"

/* gui_get_list: the window system's dialog for choosing one row of a list, whose texts it gets from the
   caller row by row. The front end's editor chooses database records and fields, objects and map nodes with
   it. */

/* the widgets' types */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_CUSTOM
#define GUI_TYPE_CUSTOM 10
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif

/* gui_create_window's flags */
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

/* gui_create_button's flags, and where a widget lies in its parent */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif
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

/* the messages a widget's callback gets */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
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
#ifndef GUI_STYLE_SELECTED_TEXT
#define GUI_STYLE_SELECTED_TEXT 7
#endif

/* what the keyboard service answers */
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif
#ifndef KEY_up
#define KEY_up 0x148
#endif
#ifndef KEY_pgup
#define KEY_pgup 0x149
#endif
#ifndef KEY_down
#define KEY_down 0x150
#endif
#ifndef KEY_pgdn
#define KEY_pgdn 0x151
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Runs the list dialog until the user ends it. style NULL is the default style. The list has count
   rows, each row_lines lines of text high; text_proc gives the text of a row by its index, or NULL
   for a row to leave empty. *selection is the row selected at first, brought into the list's range
   (with count 0 it becomes -1, or 0 where it was negative); it gets the chosen row only when the user
   says Okay. Returns 0 for that, 1 when the user cancels, or gui_create_window's error. */
uint __cdecl gui_get_list(void *style, char *title, int count, int row_lines, int *selection,
                          dialog_services_get_list_text text_proc)
{
    void *win;
    winobj *rows;
    gui_get_list_dialog list;
    char *okay_text;
    char *cancel_text;
    int okay_key;
    int cancel_key;
    int okay;
    int cancel;
    int button_width;
    int button_height;
    int width;
    int height;
    int x;
    int y;
    uint buttons;
    int key;
    int err;

    okay = 0;
    cancel = 0;
    win = NULL;
    button_height = GUI_UNIT;
    button_width = GUI_UNIT * 2;
    okay_text = "Okay";
    cancel_text = "Cancel";
    okay_key = 'o';
    cancel_key = 'c';
    if (style == NULL) {
        style = gui_default_style;
    }
    button_height = gui_fit_label_height(button_height, okay_text);
    button_height = gui_fit_label_height(button_height, cancel_text) + 8;
    button_width = gui_fit_label_width(button_width, okay_text);
    button_width = gui_fit_label_width(button_width, cancel_text) + 8;

    list.top = 0;
    list.visible = 10;
    list.count = count;
    list.text_proc = text_proc;
    list.style = style;
    list.selected = *selection > count - 1 ? count - 1 : *selection < 0 ? 0 : *selection;

    mouse_input->Show();
    width = gui_root->draw.width * 4 / 5;
    height = gui_root->draw.height * 4 / 5;
    x = gui_root->draw.width / 2 - width / 2;
    y = gui_root->draw.height / 2 - height / 2;
    err = gui_create_window(&win, GUI_TYPE_WINDOW, NULL, x, y, width, height, gui_close_flag_proc,
                            &cancel,
                            GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG |
                                GUI_WINDOW_MODAL | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_ACTIVATE,
                            style, NULL, title);
    if (err != 0) {
        return err; /* note: without the mouse service's Restore for the Show above */
    }
    gui_create_button(NULL, GUI_TYPE_BUTTON, win, -2, -2, button_width, button_height,
                      gui_flag_proc, &okay,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT |
                          GUI_BUTTON_DOUBLE_FRAME,
                      style, okay_text, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, win, -4 - button_width, -2, button_width,
                      button_height, gui_flag_proc, &cancel,
                      GUI_INSIDE_MARGINS | GUI_FROM_BOTTOM | GUI_FROM_RIGHT | GUI_BUTTON_INNER_FRAME,
                      style, cancel_text, cancel_key);
    gui_create_custom(&list.rows_widget, GUI_TYPE_CUSTOM, win, 2, 2, -10 - GUI_UNIT,
                      -button_height - 6, gui_get_list_rows_proc, &list,
                      GUI_INSIDE_MARGINS | GUI_ADD_HEIGHT | GUI_ADD_WIDTH | 0x1);
    list.row_height = row_lines * gui_char_height + 2;
    rows = list.rows_widget;
    list.visible = rows->draw.height / list.row_height;
    gui_create_scroll(NULL, GUI_SCROLL_VERTICAL, win, -2, 2, GUI_UNIT + 4, -6 - button_height,
                      gui_get_list_scroll_proc, &list,
                      GUI_INSIDE_MARGINS | GUI_FROM_RIGHT | GUI_ADD_HEIGHT, style, list.top,
                      list.count - list.visible < 0 ? 0 : list.count - list.visible, list.visible,
                      list.visible > list.count ? list.visible : list.count, 1);
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        if (gui_process_input(x, y, buttons, key) != 0) {
            /* note: the keys that move the selection leave the scroll bar's value as it is */
            switch (key) {
            case KEY_up:
                if (list.selected > 0) {
                    list.selected--;
                    if (list.selected >= list.top + list.visible) {
                        list.top = list.selected - list.visible + 1;
                    }
                    if (list.selected < list.top) {
                        list.top = list.selected;
                    }
                }
                winobj_draw(list.rows_widget, NULL, 0);
                winobj_refresh(list.rows_widget, NULL, 0);
                break;

            case KEY_down:
                if (list.selected < list.count - 1) {
                    list.selected++;
                    if (list.selected >= list.top + list.visible) {
                        list.top = list.selected - list.visible + 1;
                    }
                    if (list.selected < list.top) {
                        list.top = list.selected;
                    }
                }
                winobj_draw(list.rows_widget, NULL, 0);
                winobj_refresh(list.rows_widget, NULL, 0);
                break;

            case KEY_pgup:
                list.top -= list.visible;
                if (list.top < 0) {
                    list.top = 0;
                }
                if (list.selected >= list.top + list.visible) {
                    list.selected = list.top + list.visible - 1;
                }
                winobj_draw(list.rows_widget, NULL, 0);
                winobj_refresh(list.rows_widget, NULL, 0);
                break;

            case KEY_pgdn:
                list.top += list.visible;
                if (list.top > list.count - list.visible) {
                    list.top = list.count - list.visible;
                }
                if (list.top < 0) {
                    list.top = 0;
                }
                if (list.selected < list.top) {
                    list.selected = list.top;
                }
                winobj_draw(list.rows_widget, NULL, 0);
                winobj_refresh(list.rows_widget, NULL, 0);
                break;

            case KEY_RETURN:
                okay = 1;
                break;
            }
        }
    } while (key != KEY_ESCAPE && okay == 0 && cancel == 0);

    winobj_free(&win);
    if (okay != 0) {
        *selection = list.selected;
    }
    mouse_input->Restore();
    return okay == 0;
}

/* The callback of the list dialog's scroll bar; user is the dialog's gui_get_list_dialog. On
   GUI_MSG_ACTION, whatever its code, the bar's value becomes the first row shown, the selected
   row is brought among the rows shown, and these are drawn again; it returns 1. Any other message
   gets 0. */
int __cdecl gui_get_list_scroll_proc(void *win, int msg, int code, void *user, void *value, int p6,
                                     int p7, int p8)
{
    gui_get_list_dialog *list;

    if (msg == GUI_MSG_ACTION) {
        list = user;
        list->top = (int)value;
        if (list->selected >= list->top + list->visible) {
            list->selected = list->top + list->visible - 1;
        }
        if (list->selected < list->top) {
            list->selected = list->top;
        }
        winobj_draw(list->rows_widget, NULL, 0);
        winobj_refresh(list->rows_widget, NULL, 0);
        return 1;
    }
    return 0;
}

/* The callback of the widget that shows the list dialog's rows; user is the dialog's
   gui_get_list_dialog. On WINOBJ_MSG_DRAW it draws the rows in sight, the selected one on a
   background of its own. On GUI_MSG_BUTTON_DOWN it selects the row at y, a screen coordinate, if
   there is one. Returns 2 for these two messages, 0 for any other. */
int __cdecl gui_get_list_rows_proc(void *win, int msg, int code, void *user, void *p5, int y, int p7,
                                   int p8)
{
    winobj *window;
    gui_get_list_dialog *list;
    char *text;
    int row_y;
    int row;

    window = win;
    if (msg == WINOBJ_MSG_DRAW) {
        list = user;
        row_y = 4;
        bitmap_draw_bevel_rect(window->draw_bitmap, &window->draw, window->draw.x, window->draw.y,
                               window->draw.width, window->draw.height,
                               list->style[GUI_STYLE_SHADOW], list->style[GUI_STYLE_HILITE],
                               list->style[GUI_STYLE_HILITE]);
        if (list->text_proc != NULL) {
            for (row = list->top; row < list->count && row < list->top + list->visible; row++) {
                if (row == list->selected) {
                    bitmap_fill_rect(window->draw_bitmap, &window->draw, window->draw.x + 2,
                                     window->draw.y + row_y + 2, window->draw.width,
                                     list->row_height, list->style[GUI_STYLE_INSET_FACE]);
                }
                text = list->text_proc(row);
                if (text != NULL) {
                    /* note: the row's text is the format itself, so a % in it is not safe */
                    if (row == list->selected) {
                        gui_text->printf(gui_font, window->draw_bitmap, &window->draw,
                                         window->draw.x + 4, window->draw.y + row_y + 4,
                                         list->style[GUI_STYLE_SELECTED_TEXT],
                                         list->style[GUI_STYLE_INSET_FACE], 0, NULL, text);
                    } else {
                        gui_text->printf(gui_font, window->draw_bitmap, &window->draw,
                                         window->draw.x + 4, window->draw.y + row_y + 4,
                                         list->style[GUI_STYLE_TEXT], list->style[GUI_STYLE_FACE],
                                         0, NULL, text);
                    }
                }
                row_y += list->row_height;
            }
        }
        return 2;
    }
    if (msg == GUI_MSG_BUTTON_DOWN) {
        list = user;
        row = (y - window->screen.y - 4) / list->row_height + list->top;
        if (row >= list->top && row < list->count && row < list->top + list->visible) {
            list->selected = row;
            winobj_draw(list->rows_widget, NULL, 0);
            winobj_refresh(list->rows_widget, NULL, 0);
        }
        return 2;
    }
    return 0;
}
