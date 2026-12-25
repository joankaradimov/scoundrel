#include "rs3d_decls.h"

/* gui_menu: INSANE's pull-down menu: a button with the menu's title, or a box that shows the item selected
   with a button beside it, and the items that pop up from it. A '>' before an item's text puts it one level
   of submenu deeper. While a menu is open, gui_menu_popup runs a loop of its own, one call for each open
   level, until an item is chosen or the menu closes. The menu bar of Sweet's editor, the text field's "Edit"
   menu and the menus in the gui's form and file dialogs are made with it. */

/* flags of the gui_create functions */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_MODAL
#define GUI_MODAL 0x8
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

/* flags of winobj_alloc */
#ifndef WINOBJ_IN_PARENT_BITMAP
#define WINOBJ_IN_PARENT_BITMAP 0x2
#endif
#ifndef WINOBJ_MODAL
#define WINOBJ_MODAL 0x4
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

/* widget types */
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
/* a menu that shows its selected item in a box beside its button */
#ifndef GUI_TYPE_MENU_SELECT
#define GUI_TYPE_MENU_SELECT 0x1f
#endif

/* messages, and the codes of GUI_MSG_ACTION and GUI_MSG_SET */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_ACTION_SELECT
#define GUI_ACTION_SELECT 1
#endif
#ifndef GUI_SET_LABEL
#define GUI_SET_LABEL 0x12
#endif
#ifndef GUI_SET_MENU_LABEL
#define GUI_SET_MENU_LABEL 0x13
#endif
#ifndef GUI_SET_MENU_ITEM
#define GUI_SET_MENU_ITEM 0x14
#endif

/* a flag of winobj_draw */
#ifndef GUI_STATE_HELD
#define GUI_STATE_HELD 0x1
#endif

/* the colors of a style, by index */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif
#ifndef GUI_STYLE_TEXT_ON
#define GUI_STYLE_TEXT_ON 5
#endif

#ifndef TEXT_ALIGN_MIDDLE
#define TEXT_ALIGN_MIDDLE 0x40
#endif

#ifndef KEY_up
#define KEY_up 0x148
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

/* what closes a pop-up the mouse works: until the pointer has been on an item, only its lying outside
   both the pop-up and the rectangle it opened from; after that the release of the button held
   there, or the next press where none was held. A submenu closes on leaving whichever it is */
#ifndef MENU_CLOSE_ON_LEAVE
#define MENU_CLOSE_ON_LEAVE 0
#endif
#ifndef MENU_CLOSE_ON_RELEASE
#define MENU_CLOSE_ON_RELEASE 1
#endif
#ifndef MENU_CLOSE_ON_PRESS
#define MENU_CLOSE_ON_PRESS 2
#endif

/* one '>' before an item's text for each level it lies below the top one */
#ifndef MENU_LEVEL_MARK
#define MENU_LEVEL_MARK '>'
#endif

/* the rate the timer service's clock is taken to have; it runs about 4 percent faster (timer_tick) */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif
/* the wait between two looks at the mouse and the keyboard */
#ifndef POLL_TICKS
#define POLL_TICKS (TIMER_TICKS_PER_SECOND / 30)
#endif

/* Creates a pull-down menu: a button with the title, and key as its shortcut (0 for none), that
   pops the items up. With type GUI_TYPE_MENU_SELECT the button takes the right end of the
   rectangle, as wide as its title needs but no narrower than it is high, and the selected item
   (none at first) shows in the rest; with any other type the button fills the rectangle. items
   holds count texts, each with one '>' before it per level of submenu; keys, one key per item, or
   NULL. Both are kept, not copied. callback gets every message of the menu, and GUI_MSG_ACTION with
   the index of the item chosen; style NULL is gui_default_style. Stores the window through win
   where that is not NULL. Returns 0, or winobj_alloc's error. */
int __cdecl gui_create_menu(void **win, int type, void *parent, int x, int y, int width, int height,
                            gui_proc callback, void *user, uint flags, void *style, char *title,
                            int key, char **items, int count, int *keys)
{
    void *window;
    winobj *menu_window;
    gui_menu *menu;
    uint win_flags;
    int err = 0;
    int item;
    int item_height;
    int button_width;

    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0) |
                (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0) |
                (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0) |
                (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0) |
                (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0) |
                (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0) |
                (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0) |
                (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0) |
                (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0) |
                (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0) |
                (flags & GUI_MODAL ? WINOBJ_MODAL : 0);
    err = winobj_alloc(&window, parent, x, y, width, height, gui_menu_proc, user, win_flags, NULL,
                       sizeof(gui_menu));
    if (err == 0) {
        menu_window = window;
        menu = menu_window->widget;
        if (win != NULL) {
            *win = window;
        }
        menu->callback = callback;
        menu->flags = flags;
        menu->user = user;
        menu->type = (byte)type;
        menu->style = style != NULL ? style : gui_default_style;
        menu->selected = -1;
        menu->items = items;
        menu->count = count;
        menu->keys = keys;

        menu->row_height = gui_root->screen.width * 8 / 320 < 10 ? 10
                                                                 : gui_root->screen.width * 8 / 320;
        for (item = 0; item < menu->count; item++) {
            item_height = gui_text->get_height(gui_font, menu->items[item]) + 4;
            if (item_height > menu->row_height) {
                menu->row_height = item_height;
            }
        }

        menu_window = window;
        width = menu_window->draw.width;
        height = menu_window->draw.height;
        if (type == GUI_TYPE_MENU_SELECT) {
            button_width = gui_text->get_width(gui_font, title) + 3;
            button_width = button_width > width    ? width
                           : button_width < height ? height
                                                   : button_width;
            menu->button_width = button_width;
            gui_create_button(&menu->button, GUI_TYPE_BUTTON, window, 0, 0, button_width, height,
                              gui_menu_button_proc, window, GUI_FROM_RIGHT | GUI_BUTTON_INNER_FRAME, style,
                              title, key);
        } else {
            gui_create_button(&menu->button, GUI_TYPE_BUTTON, window, 0, 0, 0, 0,
                              gui_menu_button_proc, window, GUI_ADD_WIDTH | GUI_ADD_HEIGHT, style,
                              title, key);
        }
    }
    return err;
}

/* Message proc of the menu widget. It offers every message to the owner's callback first and returns
   1 at once where that does. On the draw message a menu of GUI_TYPE_MENU_SELECT draws the box with
   its selected item, clipped to the rectangle p5 points to; another passes the owner
   GUI_MSG_AFTER_DRAW where its flags ask for it. GUI_MSG_SET with GUI_SET_MENU_LABEL gives the
   button the label p5 with the key p6; with GUI_SET_MENU_ITEM it selects item p5, or none where p5
   is not below the item count, and redraws the menu. Returns 1 for a message it took, else the
   owner's result. */
int __cdecl gui_menu_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_menu *menu = window->widget;
    winobj *button;
    bitmap_clip_rect *clip;
    bitmap *bitmap;
    int x;
    int y;
    int width;
    int height;
    int callback_result;
    int result = 0;

    if (menu->callback != NULL) {
        callback_result = menu->callback(win, msg, code, menu->user, p5, p6, p7, p8);
        if (callback_result == 1) {
            return callback_result;
        }
        if (callback_result != result) {
            result = callback_result;
        }
    }

    switch (msg) {
    case WINOBJ_MSG_DRAW:
        if (menu->type == GUI_TYPE_MENU_SELECT) {
            clip = p5;
            bitmap = window->draw_bitmap;
            x = window->draw.x;
            y = window->draw.y;
            width = window->draw.width - menu->button_width;
            height = window->draw.height;
            bitmap_draw_bevel_rect(bitmap, clip, x, y, width, height, menu->style[GUI_STYLE_HILITE],
                                   menu->style[GUI_STYLE_FACE], menu->style[GUI_STYLE_SHADOW]);
            bitmap_draw_bevel_rect(bitmap, clip, x + 2, y + 2, width - 4, height - 4,
                                   menu->style[GUI_STYLE_SHADOW], menu->style[GUI_STYLE_HILITE],
                                   menu->style[GUI_STYLE_HILITE]);
            if (menu->selected >= 0) {
                gui_text->draw(gui_font, bitmap, clip, x + 5, y + height / 2,
                               menu->style[GUI_STYLE_TEXT], menu->style[GUI_STYLE_HILITE],
                               TEXT_ALIGN_MIDDLE, NULL, menu->items[menu->selected]);
            }
            return 1;
        }
        if ((menu->flags & GUI_AFTER_DRAW) && menu->callback != NULL) {
            menu->callback(win, GUI_MSG_AFTER_DRAW, code, menu->user, p5, p6, p7, p8);
        }
        break;
    case GUI_MSG_SET:
        switch (code) {
        case GUI_SET_MENU_LABEL:
            button = menu->button;
            (void)(button->proc != NULL
                       ? button->proc(button, GUI_MSG_SET, GUI_SET_LABEL, NULL, p5, p6, p7, p8)
                       : 0);
            break;
        case GUI_SET_MENU_ITEM:
            menu->selected = (int)p5;
            if (menu->selected >= menu->count) {
                menu->selected = -1;
            }
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            break;
        }
        return 1;
    }
    return result;
}

/* Callback of the button of a menu widget, whose window is menu_win. A press of the mouse on the
   button (value is the pointer's x), or the button's own action where value is 0, which the
   button's key causes, pops the menu up; an item chosen there becomes the selected one and goes to
   the menu's callback with GUI_MSG_ACTION and GUI_ACTION_SELECT. An action of the mouse, value not
   0, does nothing more, since the press has popped the menu up already. A key (value) of the menu's
   key table shows the button held while keyboard_input's Query reports the key down, then tells the
   callback of its item, which does not become the selected one. Returns 2 for a press, 1 for an
   action or a key it took, else 0. */
int __cdecl gui_menu_button_proc(void *win, int msg, int code, void *menu_win, void *value, int p6, int p7,
                                 int p8)
{
    winobj *menu_window = menu_win;
    gui_menu *menu = menu_window->widget;
    int choice;
    int item;
    int result = 0;

    switch (msg) {
    case GUI_MSG_BUTTON_DOWN:
        winobj_draw(win, NULL, GUI_STATE_HELD);
        winobj_refresh(win, NULL, 0);
        /* note: the pointer's x stands for "by the mouse", so a press in the screen's column 0 pops
           the menu up for the keyboard */
        choice = gui_menu_popup(menu_win, menu, &menu_window->screen, 0, 0, (int)value,
                                MENU_CLOSE_ON_LEAVE);
        if (choice >= 0) {
            /* note: the same test twice */
            if (choice >= 0 && choice < menu->count) {
                menu->selected = choice;
                if (menu->callback != NULL) {
                    menu->callback(menu_win, GUI_MSG_ACTION, GUI_ACTION_SELECT, menu->user,
                                   (void *)menu->selected, 0, 0, 0);
                }
            }
        }
        winobj_draw(menu_win, NULL, 0);
        winobj_refresh(menu_win, NULL, 0);
        return 2;
    case GUI_MSG_ACTION:
        if (value == NULL) {
            choice = gui_menu_popup(menu_win, menu, &menu_window->screen, 0, 0, 0,
                                    MENU_CLOSE_ON_LEAVE);
            if (choice >= 0) {
                if (choice >= 0 && choice < menu->count) {
                    menu->selected = choice;
                    if (menu->callback != NULL) {
                        menu->callback(menu_win, GUI_MSG_ACTION, GUI_ACTION_SELECT, menu->user,
                                       (void *)menu->selected, 0, 0, 0);
                    }
                }
            }
            winobj_draw(menu_win, NULL, 0);
            winobj_refresh(menu_win, NULL, 0);
        }
        return 1;
    case GUI_MSG_KEY:
        if (value != NULL && menu->keys != NULL) {
            for (item = 0; item < menu->count; item++) {
                if ((int)value == menu->keys[item]) {
                    winobj_draw(win, NULL, GUI_STATE_HELD);
                    winobj_refresh(win, NULL, 0);
                    while (keyboard_input->Query(menu->keys[item]) != 0) {
                        gui_timer->wait(POLL_TICKS);
                    }
                    winobj_draw(win, NULL, 0);
                    winobj_refresh(win, NULL, 0);
                    if (menu->callback != NULL) {
                        menu->callback(menu_win, GUI_MSG_ACTION, GUI_ACTION_SELECT, menu->user,
                                       (void *)item, 0, 0, 0);
                    }
                    return 1;
                }
            }
        }
        break;
    }
    return result;
}

/* Runs one level of a menu in a window of its own until it closes, and returns the index of the item
   chosen, or -1 for none, for a level without items and where the window cannot be made. rect, in
   screen coordinates, is what the level opens from: the menu's window for the top level (depth 0),
   below or above which it opens (where neither side has the room, at the bottom of the screen
   and over it, and without the mouse first_item starts selected), or the row of the parent item,
   beside which it opens. The level's items start at first_item. A selected item with a submenu opens
   it at once, by a call of this function for the next depth.

   With by_mouse the item under the pointer is the selected one; close_mode, which the caller of the
   top level gives as MENU_CLOSE_ON_LEAVE, says which change of the buttons closes the level. Without
   it a mouse button closes the level with the item selected, and the arrow keys work it: the key
   that points the way the level opened selects its first item where none is selected, and
   any other key then closes the level. With an item selected up and down move; past the first or the
   last item, and with left and right at once, an arrow back towards what the level opened from
   clears the selection, and another closes the level without a choice. Any other key, escape too,
   takes the item selected. */
int __cdecl gui_menu_popup(void *win, gui_menu *menu, bitmap_clip_rect *rect, int first_item,
                           int depth, int by_mouse, int close_mode)
{
    void *window;
    winobj *popup;
    bitmap *bitmap;
    bitmap_clip_rect item_rect;
    int x;
    int y;
    int width;
    int height;
    int text_width;
    int count;
    int item;
    int last_item; /* set with each item counted; a level without any returns before it is read */
    int row;
    int row_y;
    int selected_y = -1;
    int selected = -1;
    int choice;
    int open_key;
    int pointer_x;
    int pointer_y;
    uint buttons = 1;

    if (depth == 0) {
        gui_menu_key = 0;
    }

    count = 0;
    width = depth != 0 ? 20 : rect->width;
    for (item = first_item; item < menu->count; item++) {
        if (depth != 0 && menu->items[item][depth - 1] != MENU_LEVEL_MARK) {
            break;
        }
        if (menu->items[item][depth] == MENU_LEVEL_MARK) {
            continue;
        }
        text_width = gui_text->get_width(gui_font, menu->items[item]) + 12;
        if (text_width > width) {
            width = text_width;
        }
        count++;
        last_item = item;
    }
    if (count == 0) {
        return -1;
    }

    height = count * menu->row_height + 6;
    if (depth == 0) {
        x = rect->x;
        y = rect->y + rect->height;
        if (y + height > gui_root->draw.height) {
            if (rect->y - height >= 0) {
                y = rect->y - height;
                open_key = KEY_up;
            } else {
                y = gui_root->draw.height - height;
                open_key = -1;
                selected = first_item;
            }
        } else {
            open_key = KEY_down;
        }
        if (x + width > gui_root->draw.width) {
            x = gui_root->draw.width - width;
        }
    } else {
        x = rect->x + rect->width * 2 / 3;
        y = rect->y;
        if (x + width > gui_root->draw.width && rect->x - width >= 0) {
            x = rect->x - width;
            open_key = KEY_left;
        } else {
            open_key = KEY_right;
        }
        if (y + height > gui_root->draw.height) {
            y = gui_root->draw.height - height;
        }
    }

    if (winobj_alloc(&window, NULL, x, y, width, height, NULL, NULL, 0, NULL, 0) != 0) {
        return -1;
    }
    popup = window;
    bitmap = popup->draw_bitmap;
    do {
        mouse_input->Read(&pointer_x, &pointer_y, &buttons, 0);
        if (by_mouse != 0) {
            if ((pointer_x < x || pointer_x >= x + width || pointer_y < y || pointer_y >= y + height) &&
                (pointer_x < rect->x || pointer_x >= rect->x + rect->width || pointer_y < rect->y ||
                 pointer_y >= rect->y + rect->height) &&
                (depth != 0 || close_mode == MENU_CLOSE_ON_LEAVE)) {
                break;
            }
            if (buttons == 0 && close_mode == MENU_CLOSE_ON_RELEASE) {
                break;
            }
            if (buttons != 0 && close_mode == MENU_CLOSE_ON_PRESS) {
                break;
            }
            popup = window;
            pointer_x -= popup->screen.x - popup->draw.x;
            pointer_y -= popup->screen.y - popup->draw.y;
            selected = -1;
        } else {
            if (buttons != 0) {
                break;
            }
            if (gui_menu_key != 0) {
                if (selected >= 0) {
                    if (gui_menu_key == KEY_up) {
                        if (selected == first_item && open_key == KEY_down) {
                            selected = -1;
                        } else {
                            /* note: reads the text before the level's first item, which for item 0
                               lies outside the array, before it tests the index */
                            do {
                                selected--;
                            } while (menu->items[selected][depth] == MENU_LEVEL_MARK &&
                                     selected >= first_item);
                            if (selected < first_item) {
                                selected = -1;
                                break;
                            }
                        }
                    } else if (gui_menu_key == KEY_down) {
                        if (selected == last_item && open_key == KEY_up) {
                            selected = -1;
                        } else {
                            /* note: the same past the last item */
                            do {
                                selected++;
                            } while (menu->items[selected][depth] == MENU_LEVEL_MARK &&
                                     selected <= last_item);
                            if (selected > last_item) {
                                selected = -1;
                                break;
                            }
                        }
                    } else if (gui_menu_key == KEY_left) {
                        selected = -1;
                        if (open_key != KEY_right) {
                            break;
                        }
                    } else if (gui_menu_key == KEY_right) {
                        selected = -1;
                        if (open_key != KEY_left) {
                            break;
                        }
                    } else {
                        break;
                    }
                } else if (gui_menu_key == open_key) {
                    selected = first_item;
                } else {
                    selected = -1;
                    break;
                }
            }
        }

        bitmap_draw_bevel_rect(bitmap, NULL, 0, 0, width, height, menu->style[GUI_STYLE_HILITE],
                               menu->style[GUI_STYLE_FACE], menu->style[GUI_STYLE_SHADOW]);
        row = 0;
        for (item = first_item; item < menu->count && row < count; item++) {
            row_y = row * menu->row_height + 1;
            if (menu->items[item][depth] == MENU_LEVEL_MARK) {
                continue;
            }
            if (by_mouse != 0 && pointer_y >= row_y && pointer_y < row_y + menu->row_height &&
                pointer_x >= 0 && pointer_x <= width) {
                selected = item;
            }
            if (selected == item) {
                selected_y = row_y;
                if (by_mouse != 0) {
                    close_mode = buttons != 0 ? MENU_CLOSE_ON_RELEASE : MENU_CLOSE_ON_PRESS;
                }
                bitmap_fill_rect(bitmap, NULL, 1, row_y, width - 2, menu->row_height,
                                 menu->style[GUI_STYLE_TEXT]);
                gui_text->draw(gui_font, bitmap, NULL, 6, row_y + 4, menu->style[GUI_STYLE_TEXT_ON],
                               menu->style[GUI_STYLE_TEXT], 0, NULL, menu->items[item] + depth);
            } else {
                gui_text->draw(gui_font, bitmap, NULL, 6, row_y + 4, menu->style[GUI_STYLE_TEXT],
                               menu->style[GUI_STYLE_FACE], 0, NULL, menu->items[item] + depth);
            }
            row++;
        }
        winobj_refresh(window, NULL, 0);

        if (selected >= 0 && selected + 1 < menu->count &&
            menu->items[selected + 1][depth] == MENU_LEVEL_MARK) {
            gui_menu_key = 0;
            item_rect.x = x;
            item_rect.y = y + selected_y;
            item_rect.width = width;
            item_rect.height = menu->row_height;
            choice = gui_menu_popup(win, menu, &item_rect, selected + 1, depth + 1, by_mouse,
                                    close_mode);
            if (choice >= 0) {
                selected = choice;
            }
        } else {
            gui_menu_key = keyboard_input->Read(1);
        }
        gui_timer->wait(POLL_TICKS);
    } while (1);

    winobj_free(&window);
    winobj_purge();
    return selected;
}
