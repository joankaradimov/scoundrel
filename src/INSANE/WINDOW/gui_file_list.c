#include "rs3d_decls.h"

/* gui_file_list: the file-list widget of the window system, which the file requester (gui_get_file) is built
   around: the current path, the "Drives" and "Goto..." buttons and the filter menu above a grid of names
   with a scroll bar beside it. The grid shows a row of entries that all stand for the parent directory, then
   the directories, then the files that match the filter's current pattern, or the drives in their place. The
   caller owns the filter, whose current pattern the widget changes; it learns of a click or a new path
   through its callback. */

/* A widget's flags, and the window flags they become. */
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
#endif
#ifndef GUI_SCALE_X
#define GUI_SCALE_X 0x40
#endif
#ifndef GUI_SCALE_Y
#define GUI_SCALE_Y 0x80
#endif
#ifndef GUI_SCALE_WIDTH
#define GUI_SCALE_WIDTH 0x100
#endif
#ifndef GUI_SCALE_HEIGHT
#define GUI_SCALE_HEIGHT 0x200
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
#ifndef WINOBJ_IN_PARENT_BITMAP
#define WINOBJ_IN_PARENT_BITMAP 0x2
#endif
#ifndef WINOBJ_SCALE_X
#define WINOBJ_SCALE_X 0x100
#endif
#ifndef WINOBJ_SCALE_Y
#define WINOBJ_SCALE_Y 0x200
#endif
#ifndef WINOBJ_SCALE_WIDTH
#define WINOBJ_SCALE_WIDTH 0x400
#endif
#ifndef WINOBJ_SCALE_HEIGHT
#define WINOBJ_SCALE_HEIGHT 0x800
#endif
#ifndef WINOBJ_ADD_WIDTH
#define WINOBJ_ADD_WIDTH 0x1000
#endif
#ifndef WINOBJ_ADD_HEIGHT
#define WINOBJ_ADD_HEIGHT 0x2000
#endif
#ifndef WINOBJ_FROM_RIGHT
#define WINOBJ_FROM_RIGHT 0x4000
#endif
#ifndef WINOBJ_FROM_BOTTOM
#define WINOBJ_FROM_BOTTOM 0x8000
#endif
#ifndef WINOBJ_INSIDE_MARGINS
#define WINOBJ_INSIDE_MARGINS 0x10000
#endif
/* The bit of the draw message's state, p6, that the active window gets. */
#ifndef WINOBJ_STATE_ACTIVE
#define WINOBJ_STATE_ACTIVE 0x4
#endif

/* Widget types. */
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_MENU_SELECT
#define GUI_TYPE_MENU_SELECT 0x1f
#endif
#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif

/* Messages, and the codes of those that have one. */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef WINOBJ_MSG_LAYOUT
#define WINOBJ_MSG_LAYOUT 4
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_PATH_CHANGED
#define GUI_MSG_PATH_CHANGED 9
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_MSG_GET
#define GUI_MSG_GET 12
#endif
#ifndef GUI_MSG_FOCUS
#define GUI_MSG_FOCUS 14
#endif
#ifndef GUI_ACTION_FILE_CLICK
#define GUI_ACTION_FILE_CLICK 3
#endif
#ifndef GUI_ACTION_FILE_DOUBLE_CLICK
#define GUI_ACTION_FILE_DOUBLE_CLICK 28
#endif
#ifndef GUI_CHANGED_PATH
#define GUI_CHANGED_PATH 14
#endif
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
#endif
#ifndef GUI_SET_PAGE_TOTAL
#define GUI_SET_PAGE_TOTAL 16
#endif
#ifndef GUI_SET_MENU_ITEM
#define GUI_SET_MENU_ITEM 0x14
#endif
#ifndef GUI_SET_PATH
#define GUI_SET_PATH 0x16
#endif
#ifndef GUI_GET_PATH
#define GUI_GET_PATH 0x1a
#endif
#ifndef GUI_GET_FILE
#define GUI_GET_FILE 0x1b
#endif

/* The colors of a style. */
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
#ifndef GUI_STYLE_ACTIVE
#define GUI_STYLE_ACTIVE 6
#endif

/* Keys. */
#ifndef KEY_LINE_FEED
#define KEY_LINE_FEED 0xa
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_up
#define KEY_up 0x148
#endif
#ifndef KEY_pgup
#define KEY_pgup 0x149
#endif
#ifndef KEY_left
#define KEY_left 0x14b
#endif
#ifndef KEY_right
#define KEY_right 0x14d
#endif
#ifndef KEY_down
#define KEY_down 0x150
#endif
#ifndef KEY_pgdn
#define KEY_pgdn 0x151
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif

/* What the directory service's list leaves out. */
#ifndef DIRECTORY_SKIP_DIRS
#define DIRECTORY_SKIP_DIRS 0x1
#endif
#ifndef DIRECTORY_SKIP_FILES
#define DIRECTORY_SKIP_FILES 0x2
#endif

/* The sizes of the list's tables. */
#ifndef GUI_FILE_PATH_SIZE
#define GUI_FILE_PATH_SIZE 200
#endif
#ifndef GUI_FILE_MAX_ENTRIES
#define GUI_FILE_MAX_ENTRIES 500
#endif
#ifndef GUI_FILE_MAX_DRIVES
#define GUI_FILE_MAX_DRIVES 26
#endif

/* Half a second of the timer's clock, which counts 1193180 to a second. It moves in steps of a sixtieth, one
   every 16 ms, so the time is a little shorter in fact. */
#ifndef GUI_DOUBLE_CLICK_TIME
#define GUI_DOUBLE_CLICK_TIME 596590
#endif

/* Sends a message to a window's procedure; the result is the procedure's, or 0 where the window has
   none. */
#ifndef GUI_SEND
#define GUI_SEND(win, msg, code, user, p5, p6, p7, p8)                                             \
    (((winobj *)(win))->proc != NULL                                                               \
         ? ((winobj *)(win))->proc(win, msg, code, user, p5, p6, p7, p8)                           \
         : 0)
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* The height of the path's row: 8 pixels of 320, at least 10. */
#ifndef GUI_FILE_PATH_HEIGHT
#define GUI_FILE_PATH_HEIGHT ((gui_root->screen.width * 8) / 320 < 10 ? 10 : (gui_root->screen.width * 8) / 320)
#endif

/* The right end of the row of two buttons and a menu, each a third of the widget; the thirds cancel
   out, and it is the widget's width less 4. */
#ifndef GUI_FILE_RIGHT
#define GUI_FILE_THIRD(width) (((width) - 2) / 3)
#define GUI_FILE_RIGHT(width)                                                                      \
    (GUI_FILE_THIRD(width) + GUI_FILE_THIRD(width) + 3 +                                           \
     ((width) - 2 - (GUI_FILE_THIRD(width) + GUI_FILE_THIRD(width) + 4)) - 1)
#endif

/* The top of the grid's box, below the path and the buttons. */
#ifndef GUI_FILE_TOP
#define GUI_FILE_TOP (GUI_FILE_PATH_HEIGHT + 2 + GUI_UNIT)
#endif

/* Creates a file-list widget and stores its window through win unless that is NULL. With a parent
   it draws into the parent's bitmap; style NULL is the default style. filter has to stay valid as
   long as the widget does: its patterns fill the filter menu, and the widget changes its current
   one. The directory is not read here but at the widget's first message. Returns winobj_alloc's
   status, 0 when the widget was created; what creating its bar, buttons and menu returns is not
   looked at. */
int __cdecl gui_create_file_list(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback, void *user, uint flags, void *style, gui_file_filter *filter)
{
    gui_file_list *list;
    uint win_flags;
    int err = 0;
    void *window;

    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0) |
                (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0) |
                (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0) |
                (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0) |
                (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0) |
                (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0) |
                (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0) |
                (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0) |
                (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0) |
                (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&window, parent, x, y, width, height, gui_file_list_proc, NULL, win_flags, NULL, sizeof(gui_file_list));
    if (err == 0) {
        list = ((winobj *)window)->widget;
        if (win != NULL) {
            *win = window;
        }
        list->callback = callback;
        list->flags = flags;
        list->user = user;
        list->type = (uchar)type;
        list->style = style != NULL ? style : gui_default_style;
        list->filter = filter;
        list->cell_height = gui_char_height;
        list->cell_width = gui_char_width * 18;
        list->grid.width = GUI_FILE_RIGHT(((winobj *)window)->draw.width) - GUI_UNIT - 8;
        list->grid.height = ((winobj *)window)->draw.height - GUI_FILE_TOP - 8;
        list->num_columns = list->grid.width / list->cell_width;
        list->num_rows = list->grid.height / list->cell_height;
        if (list->num_rows < 1) {
            list->num_rows = 1;
        }
        if (list->num_columns < 1) {
            list->num_columns = 1;
        }

        gui_create_scroll(&list->scroll_bar, GUI_SCROLL_VERTICAL, window,
                          GUI_FILE_RIGHT(((winobj *)window)->draw.width) - GUI_UNIT + 2 - ((winobj *)window)->draw.width + GUI_UNIT,
                          GUI_FILE_TOP, GUI_UNIT,
                          ((winobj *)window)->draw.height - GUI_FILE_TOP - 2 - ((winobj *)window)->draw.height,
                          gui_file_list_scroll_proc, window, GUI_FROM_RIGHT | GUI_ADD_HEIGHT, style,
                          0, 100, 10, 100, 1);
        /* Positions and widths of the three are thousandths of the widget's width. */
        gui_create_button(&list->drives_button, GUI_TYPE_BUTTON, window, 0, GUI_FILE_PATH_HEIGHT, 333, GUI_UNIT,
                          gui_file_list_drives_proc, window, GUI_SCALE_X | GUI_SCALE_WIDTH, style,
                          "Drives", KEY_MOD_ALT | 'd');
        gui_create_button(&list->goto_button, GUI_TYPE_BUTTON, window, 334, GUI_FILE_PATH_HEIGHT, 333, GUI_UNIT,
                          gui_file_list_goto_proc, window, GUI_SCALE_X | GUI_SCALE_WIDTH, style,
                          "Goto...", KEY_MOD_ALT | 'g');
        gui_create_menu(&list->filter_menu, GUI_TYPE_MENU_SELECT, window, 667, GUI_FILE_PATH_HEIGHT, 333, GUI_UNIT,
                        gui_file_list_filter_proc, window, GUI_SCALE_X | GUI_SCALE_WIDTH, style,
                        "\x1c", KEY_MOD_ALT | 'f', list->filter->patterns, list->filter->count, NULL);
        GUI_SEND(list->filter_menu, GUI_MSG_SET, GUI_SET_MENU_ITEM, NULL, (void *)list->filter->current, 0, 0, 0);
        gui_directory->get_cwd(list->path, GUI_FILE_PATH_SIZE - 1);
        list->loaded = 0;
    }
    return err;
}

/* The file list's message procedure. The first message of any kind reads the directory and the
   drives. Each message goes to the owner's callback first: when that returns 1 nothing more is done
   and 1 is returned, and another value but 0 is the result of a message that is not answered with
   one of its own here. GUI_MSG_SET with GUI_SET_PATH moves to the path in p5 and selects the entry
   named p6 (none where the list has no such entry), each unless NULL, and redraws the window in user
   (NULL is the root window).
   GUI_MSG_GET copies the path, or the selected entry's name ("" without a selection), to the buffer
   in p5. */
int __cdecl gui_file_list_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    gui_file_list *list = ((winobj *)win)->widget;
    int result = 0;
    int cb_result;
    bitmap_clip_rect *rect;
    int entry;

    if (list->loaded == 0) {
        list->loaded = 1;
        gui_file_list_read_dir(win, list);
        gui_file_list_read_drives(win, list);
        if (list->flags & GUI_ACTIVATE) {
            winobj_activate(win);
        }
    }
    if (list->callback != NULL) {
        /* note: the owner gets the message's user here, not its own, list->user, as from the other widgets */
        cb_result = list->callback(win, msg, code, user, p5, p6, p7, p8);
        if (cb_result == 1) {
            return cb_result;
        }
        if (cb_result != result) {
            result = cb_result;
        }
    }

    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_file_list_draw(win, list, p5, p6);
        if ((list->flags & GUI_AFTER_DRAW) && list->callback != NULL) {
            list->callback(win, GUI_MSG_AFTER_DRAW, code, list->user, p5, p6, p7, p8);
        }
        return 2;
    case WINOBJ_MSG_LAYOUT:
        rect = (bitmap_clip_rect *)p6;
        list->grid.width = GUI_FILE_RIGHT(rect->width) - GUI_UNIT - 8;
        list->grid.height = rect->height - GUI_FILE_TOP - 8;
        list->num_columns = list->grid.width / list->cell_width;
        list->num_rows = list->grid.height / list->cell_height;
        if (list->num_rows < 1) {
            list->num_rows = 1;
        }
        if (list->num_columns < 1) {
            list->num_columns = 1;
        }
        break;
    case GUI_MSG_FOCUS:
        gui_file_list_click(win, list, 0, 0, 0, 0);
        return 1;
    case GUI_MSG_BUTTON_DOWN:
        gui_file_list_click(win, list, (int)p5, p6, p7, p8);
        return 1;
    case GUI_MSG_KEY:
        if (list->active && gui_file_list_key(win, list, (int)p5) == 0) {
            return 1;
        }
        break;
    case GUI_MSG_SET:
        if (code == GUI_SET_PATH) {
            if (p5 != NULL) {
                gui_directory->resolve(list->path, list->path, p5, GUI_FILE_PATH_SIZE);
                gui_file_list_read_dir(win, list);
            }
            if (p6 != 0) {
                list->selected = -1;
                for (entry = list->first_dir; entry < list->num_entries; entry++) {
                    if (_strcmpi(list->files[entry], (char *)p6) == 0) {
                        list->selected = entry;
                    }
                }
                gui_file_list_update_scroll(win, list);
            }
            winobj_draw(user, NULL, 0);
            winobj_refresh(user, NULL, 0);
        }
        return 1;
    case GUI_MSG_GET:
        if (code == GUI_GET_PATH) {
            strcpy(p5, list->path);
        } else if (code == GUI_GET_FILE) {
            if (list->selected >= 0) {
                strcpy(p5, list->files[list->selected]);
            } else {
                strcpy(p5, "");
            }
        }
        break;
    }
    return result;
}

/* Draws the file list: its frame, the path (highlighted while the widget is the active one), and
   the grid's visible entries, directories in another color than files and the selected one inverted.
   It also keeps in the list whether it is active and where the grid lies, for keys and clicks. clip
   NULL draws all of it; where clip misses the grid no entries are drawn. */
void __cdecl gui_file_list_draw(winobj *win, gui_file_list *list, bitmap_clip_rect *clip, uint state)
{
    bitmap *dest = win->draw_bitmap;
    int x = win->draw.x;
    int y = win->draw.y;
    int width = win->draw.width;
    int height = win->draw.height;
    bitmap_clip_rect grid;
    bitmap_clip_rect cell;
    int row;
    int column;
    int entry;

    bitmap_draw_bevel_rect(dest, clip, x, y, width, height, list->style[GUI_STYLE_HILITE], list->style[GUI_STYLE_FACE], list->style[GUI_STYLE_SHADOW]);
    list->active = state & WINOBJ_STATE_ACTIVE;
    if (list->active) {
        bitmap_fill_rect(dest, clip, x + 2, y + 2, width - 4, GUI_UNIT - 4, list->style[GUI_STYLE_INSET_FACE]);
        gui_text->draw(gui_font, dest, clip, x + 3, y + 3, list->style[GUI_STYLE_ACTIVE], list->style[GUI_STYLE_INSET_FACE], 0, NULL, list->path);
    } else {
        gui_text->draw(gui_font, dest, clip, x + 3, y + 3, list->style[GUI_STYLE_TEXT], list->style[GUI_STYLE_FACE], 0, NULL, list->path);
    }
    bitmap_draw_bevel_rect(dest, clip, x + 2, y + GUI_FILE_TOP,
                           GUI_FILE_RIGHT(win->draw.width) - GUI_UNIT - 2,
                           win->draw.height - GUI_FILE_TOP - 2,
                           list->style[GUI_STYLE_SHADOW], list->style[GUI_STYLE_HILITE], list->style[GUI_STYLE_HILITE]);

    list->grid.x = win->draw.x + 5;
    list->grid.y = win->draw.y + GUI_FILE_TOP + 3;
    grid = list->grid;
    if (clip != NULL && rect_intersect(&grid, &grid, clip) != 0) {
        return;
    }
    clip = &grid;
    /* note: the cells are laid out from the clipped rectangle, so a clip that cuts off the grid's
       left or top edge moves the entries */
    for (row = 0, entry = list->top_entry; row < list->num_rows; row++) {
        for (column = 0; column < list->num_columns; column++, entry++) {
            if (entry < list->num_entries) {
                cell.x = grid.x + column * list->cell_width;
                cell.y = grid.y + row * list->cell_height;
                cell.width = list->cell_width;
                cell.height = list->cell_height;
                rect_intersect(&cell, &cell, &grid);
                gui_text->draw(gui_font, dest, &cell, grid.x + column * list->cell_width, grid.y + row * list->cell_height,
                               list->style[entry >= list->first_file ? GUI_STYLE_TEXT : GUI_STYLE_ACTIVE],
                               list->style[GUI_STYLE_HILITE], 0, NULL, list->files[entry]);
                if (entry == list->selected) {
                    bitmap_xor_rect(dest, &cell, grid.x + column * list->cell_width - 1, grid.y + row * list->cell_height - 1,
                                    list->cell_width + 1, list->cell_height + 1,
                                    list->style[GUI_STYLE_HILITE] ^ list->style[GUI_STYLE_ACTIVE]);
                }
            }
        }
    }
}

/* Moves the selection with the arrow and page keys, or acts on it for Return and line feed, then
   scrolls it into view and redraws. An arrow or page key without a selection selects the first
   entry. Returns 0 for a key it handled, even where the selection could not move, and -1 for any
   other, for which it does nothing. */
int __cdecl gui_file_list_key(void *win, gui_file_list *list, int key)
{
    switch (key) {
    case KEY_left:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected - 1 >= 0) {
            list->selected--;
        }
        break;
    case KEY_right:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected + 1 < list->num_entries) {
            list->selected++;
        }
        break;
    case KEY_up:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected - list->num_columns >= 0) {
            list->selected -= list->num_columns;
        }
        break;
    case KEY_down:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected + list->num_columns < list->num_entries) {
            list->selected += list->num_columns;
        } else {
            list->selected = list->num_entries - 1;
        }
        break;
    case KEY_pgup:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected - list->num_columns * list->num_rows >= 0) {
            list->selected -= list->num_columns * list->num_rows;
        } else {
            list->selected = 0;
        }
        break;
    case KEY_pgdn:
        if (list->selected < 0) {
            list->selected = 0;
        } else if (list->selected + list->num_columns * list->num_rows < list->num_entries) {
            list->selected += list->num_columns * list->num_rows;
        } else {
            list->selected = list->num_entries - 1;
        }
        break;
    case KEY_LINE_FEED:
    case KEY_RETURN:
        /* As if clicked a moment ago: the file acted on last counts as double-clicked. */
        list->click_time = gui_timer->get_time() - 1;
        gui_file_list_select(win, list);
        break;
    default:
        return -1;
    }
    gui_file_list_update_scroll(win, list);
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
    return 0;
}

/* Activates the widget and, unless select is 0, takes x and y (screen coordinates) as a click: it
   selects the entry there, acts on it when it is a file or was selected already, and redraws. A
   click beside the entries only redraws. prev_buttons is not read. */
void __cdecl gui_file_list_click(winobj *win, gui_file_list *list, int x, int y, int select, int prev_buttons)
{
    int column;
    int row;
    int entry;

    winobj_activate(win);
    if (select == 0) {
        return;
    }
    x -= win->screen.x - win->draw.x;
    y -= win->screen.y - win->draw.y;
    if (x >= list->grid.x && x < list->grid.x + list->grid.width &&
        y >= list->grid.y && y < list->grid.y + list->grid.height) {
        column = (x - list->grid.x) / list->cell_width;
        row = (y - list->grid.y) / list->cell_height;
        if (column >= 0 && row >= 0 && column < list->num_columns && row < list->num_rows) {
            entry = list->top_entry + row * list->num_columns + column;
            if (entry < list->num_entries) {
                if (entry >= list->first_file || list->selected == entry) {
                    list->selected = entry;
                    gui_file_list_select(win, list);
                } else {
                    list->selected = entry;
                }
            }
        }
    }
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
}

/* Acts on the selected entry. The parent entry or a directory changes the path, reads the list
   again and tells the owner's callback GUI_MSG_PATH_CHANGED. A file is reported to the callback as
   GUI_MSG_ACTION with its index among the files: as a double click when the file acted on last had
   the same place in the list and less than half a second has passed since click_time, as a click
   otherwise. Without a selection nothing happens. */
void __cdecl gui_file_list_select(void *win, gui_file_list *list)
{
    int now;

    if (list->selected >= 0 && list->selected < list->first_file) {
        if (list->selected < list->first_dir) {
            gui_directory->get_parent(list->path, list->path);
            gui_file_list_read_dir(win, list);
            if (list->callback != NULL) {
                list->callback(win, GUI_MSG_PATH_CHANGED, GUI_CHANGED_PATH, list->user, NULL, 0, 0, 0);
            }
        } else {
            gui_directory->resolve(list->path, list->path, list->files[list->selected], GUI_FILE_PATH_SIZE);
            gui_file_list_read_dir(win, list);
            if (list->callback != NULL) {
                list->callback(win, GUI_MSG_PATH_CHANGED, GUI_CHANGED_PATH, list->user, NULL, 0, 0, 0);
            }
        }
    }
    if (list->selected >= list->first_file && list->selected < list->num_entries) {
        now = gui_timer->get_time();
        if (list->callback != NULL) {
            list->callback(win, GUI_MSG_ACTION,
                           list->click_entry == list->selected && now > list->click_time && now < list->click_time + GUI_DOUBLE_CLICK_TIME
                               ? GUI_ACTION_FILE_DOUBLE_CLICK
                               : GUI_ACTION_FILE_CLICK,
                           list->user, (void *)(list->selected - list->first_file), 0, 0, 0);
        }
        list->click_time = now;
        list->click_entry = list->selected;
    }
}

/* Scrolls the grid by whole rows until the selected entry, if there is one, is in view, then sets
   the scroll bar's value, maximum, page and total from the rows. It does not redraw the list. win
   is not read. */
void __cdecl gui_file_list_update_scroll(void *win, gui_file_list *list)
{
    int total_rows = (list->num_entries + list->num_columns - 1) / list->num_columns;

    if (list->selected >= 0 && list->selected < list->num_entries) {
        if (list->selected < list->top_entry) {
            list->top_entry = list->selected - list->selected % list->num_columns;
        } else if (list->selected > list->top_entry + list->num_columns * list->num_rows - 1) {
            list->top_entry = list->selected - list->selected % list->num_columns - list->num_columns * (list->num_rows - 1);
            if (list->top_entry < 0) {
                list->top_entry = 0;
            }
        }
    }
    GUI_SEND(list->scroll_bar, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL, (void *)(list->top_entry / list->num_columns),
             total_rows - list->num_rows < 0 ? 0 : total_rows - list->num_rows, 0, 0);
    GUI_SEND(list->scroll_bar, GUI_MSG_SET, GUI_SET_PAGE_TOTAL, NULL, (void *)list->num_rows,
             total_rows > list->num_rows ? total_rows : list->num_rows, 0, 0);
}

/* The scroll bar's callback: when the bar moves, the row p5 becomes the first visible one of the
   file list in win, which is drawn again, and the result is 1; for any other message it is 2. */
int __cdecl gui_file_list_scroll_proc(void *bar, int msg, int code, void *win, void *p5, int p6, int p7, int p8)
{
    gui_file_list *list;

    if (msg == GUI_MSG_ACTION) {
        list = ((winobj *)win)->widget;
        list->top_entry = list->num_columns * (int)p5;
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
        return 1;
    }
    return 2;
}

/* The "Drives" button's callback: when it is pressed, the file list in list_win shows the drives in
   place of the directory, or the directory again when it shows the drives, and the result is 1; for
   any other message it is 2. The drives count as directories, with no parent entry before them. */
int __cdecl gui_file_list_drives_proc(void *win, int msg, int code, void *list_win, void *p5, int p6, int p7, int p8)
{
    gui_file_list *list = ((winobj *)list_win)->widget;
    int drive;

    if (msg == GUI_MSG_ACTION) {
        if (list->first_dir != 0) {
            /* note: the selection stays, whatever entry it now is */
            for (drive = 0; drive < list->num_drives; drive++) {
                strcpy(list->files[drive], list->drives[drive]);
            }
            list->first_file = list->num_drives;
            list->num_entries = list->first_file;
            list->first_dir = 0;
            list->top_entry = 0;
        } else {
            gui_file_list_read_dir(list_win, list);
        }
        gui_file_list_update_scroll(list_win, list);
        winobj_activate(list_win);
        winobj_draw(list_win, NULL, 0);
        winobj_refresh(list_win, NULL, 0);
        return 1;
    }
    return 2;
}

/* The "Goto..." button's callback: when it is pressed, it asks for a path and, if the dialog
   returns 0, moves the file list in list_win there, from its present path. The result is 1 for a
   press, whatever the dialog returned, and 2 for any other message. */
int __cdecl gui_file_list_goto_proc(void *win, int msg, int code, void *list_win, void *p5, int p6, int p7, int p8)
{
    gui_file_list *list;
    char path[204];

    if (msg == GUI_MSG_ACTION) {
        list = ((winobj *)list_win)->widget;
        if (gui_get_string(list->style, "Enter Path", GUI_FILE_PATH_SIZE, path, list->path) == 0) {
            gui_directory->resolve(list->path, list->path, path, GUI_FILE_PATH_SIZE);
            gui_file_list_read_dir(list_win, ((winobj *)list_win)->widget);
            winobj_activate(list_win);
            winobj_draw(list_win, NULL, 0);
            winobj_refresh(list_win, NULL, 0);
        }
        return 1;
    }
    return 2;
}

/* The filter menu's callback: when an item is chosen, its pattern becomes the filter's current one,
   the file list in list_win is read again, and the result is 1; for any other message it is 2. */
int __cdecl gui_file_list_filter_proc(void *win, int msg, int code, void *list_win, void *item, int p6, int p7, int p8)
{
    gui_file_list *list;

    if (msg == GUI_MSG_ACTION) {
        list = ((winobj *)list_win)->widget;
        list->filter->current = (int)item;
        gui_file_list_read_dir(list_win, ((winobj *)list_win)->widget);
        winobj_activate(list_win);
        winobj_draw(list_win, NULL, 0);
        winobj_refresh(list_win, NULL, 0);
        return 1;
    }
    return 2;
}

/* Fills the list's table of drives and their number. win is not read. */
void __cdecl gui_file_list_read_drives(void *win, gui_file_list *list)
{
    list->num_drives = gui_directory->get_drives(list->drives[0], GUI_FILE_MAX_DRIVES, 0);
}

/* Reads the directory of the list's path again: a row of parent entries, one in each column, then
   the directories, then the files that match the filter's current pattern. Nothing is selected
   afterwards and the grid is at its top. The scroll bar is set, the list not redrawn. Returns 0. */
int __cdecl gui_file_list_read_dir(void *win, gui_file_list *list)
{
    int count = list->num_columns;
    int index;

    list->first_dir = count;
    list->selected = -1;
    list->top_entry = 0;
    for (index = 0; index < count; index++) {
        strcpy(list->files[index], "- PARENT -");
    }
    count += gui_directory->list(list->path, list->files[count], GUI_FILE_MAX_ENTRIES - count, "*.*", DIRECTORY_SKIP_FILES);
    list->first_file = count;
    count += gui_directory->list(list->path, list->files[count], GUI_FILE_MAX_ENTRIES - count,
                                 list->filter->patterns[list->filter->current], DIRECTORY_SKIP_DIRS);
    list->num_entries = count;
    gui_file_list_update_scroll(win, list);
    return 0;
}
