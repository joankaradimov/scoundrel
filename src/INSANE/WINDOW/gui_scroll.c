#include "rs3d_decls.h"

/* gui_scroll: the window system's scroll bar and slider, one widget: a trough with a thumb, and two arrow
   buttons that lie one after the other at its end. The value runs from 0 to max, the thumb's length shows
   page out of total, and the caller's callback gets each new value. While a button is held on the thumb or
   an arrow, the widget stays in its own loop until the button is let go. Lists, forms and the edit widget
   use it, and so do the text and scroll objects of the front end. */

/* gui_scroll.type */
#ifndef GUI_SCROLL_HORIZONTAL
#define GUI_SCROLL_HORIZONTAL 0x28
#endif
#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif

/* The messages a window's procedure and a widget's callback get. */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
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

/* The codes of GUI_MSG_SET. */
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
#endif
#ifndef GUI_SET_PAGE_TOTAL
#define GUI_SET_PAGE_TOTAL 16
#endif
#ifndef GUI_SET_STEP
#define GUI_SET_STEP 17
#endif

/* The codes of GUI_MSG_ACTION a scroll bar sends; GUI_ACTION_NONE is never sent. */
#ifndef GUI_ACTION_NONE
#define GUI_ACTION_NONE 5
#endif
#ifndef GUI_ACTION_DRAG_END
#define GUI_ACTION_DRAG_END 6
#endif
#ifndef GUI_ACTION_DRAG
#define GUI_ACTION_DRAG 7
#endif
#ifndef GUI_ACTION_PAGE
#define GUI_ACTION_PAGE 8
#endif
#ifndef GUI_ACTION_INC_END
#define GUI_ACTION_INC_END 9
#endif
#ifndef GUI_ACTION_DEC_END
#define GUI_ACTION_DEC_END 10
#endif
#ifndef GUI_ACTION_INC
#define GUI_ACTION_INC 31
#endif
#ifndef GUI_ACTION_DEC
#define GUI_ACTION_DEC 32
#endif

/* The time gui_timer waits between two steps of a held arrow: a quarter of a second of its 1193180 ticks. */
#ifndef SCROLL_REPEAT_WAIT
#define SCROLL_REPEAT_WAIT 298295
#endif

/* gui_scroll.flags: the callback gets GUI_MSG_AFTER_DRAW after the bar is drawn. */
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
#endif
/* The placement flags of a widget, each with the winobj flag it becomes, which winobj_resolve_rect reads. */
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

/* The window draws into its parent's bitmap. */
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

/* The entries of a widget's style, each a color. */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3
#endif
/* The text's color; the entry after it is the text's on a pressed button. */
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

/* Creates a scroll bar or a slider, horizontal or vertical by type, at value (brought into 0..max) of max, with page
   of total visible and arrows that move it by step; style NULL is the default style. Stores the window through win
   where win is not NULL; returns winobj_alloc's result, 0 or an error, and stores nothing on an error. */
int __cdecl gui_create_scroll(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                              void *user, uint flags, void *style, int value, int max, int page, int total, int step)
{
    void *handle;
    winobj *window;
    gui_scroll *scroll;
    uint win_flags;
    int err = 0;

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
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_scroll_proc, NULL, win_flags, NULL,
                       sizeof(gui_scroll));
    if (err == 0) {
        window = handle;
        scroll = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        scroll->callback = callback;
        scroll->flags = flags;
        scroll->user = user;
        scroll->type = (byte)type;
        scroll->style = style != NULL ? style : gui_default_style;
        scroll->value = value > max ? max : value < 0 ? 0 : value;
        scroll->max = max;
        scroll->page = page;
        scroll->total = total;
        scroll->step = step;
        scroll->thumb_pressed = 0;
        scroll->dec_pressed = 0;
        scroll->inc_pressed = 0;
    }
    return err;
}

/* Window procedure of the scroll bar. The owner's callback gets every message first, and one it returns 1 for goes
   no further. Then the bar draws itself, handles a click, or takes new settings (value and max, page and total, or
   step, by the code) and puts itself on screen again. Returns 2 for a draw or a click, 1 for GUI_MSG_SET, and for any
   other message the callback's result, 0 without a callback. */
int __cdecl gui_scroll_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_scroll *scroll = window->widget;
    int result = 0;
    int owner_result;

    if (scroll->callback != NULL) {
        owner_result = scroll->callback(win, msg, code, scroll->user, p5, p6, p7, p8);
        if (owner_result == 1) {
            return owner_result;
        }
        if (owner_result != result) {
            result = owner_result;
        }
    }

    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_scroll_draw(win, scroll, p5, p6);
        if ((scroll->flags & GUI_AFTER_DRAW) && scroll->callback != NULL) {
            scroll->callback(win, GUI_MSG_AFTER_DRAW, code, scroll->user, p5, p6, p7, p8);
        }
        return 2;

    case GUI_MSG_BUTTON_DOWN:
        gui_scroll_click(win, scroll, (int)p5, p6, p7, p8);
        return 2;

    case GUI_MSG_SET:
        switch (code) {
        case GUI_SET_VALUE_MAX:
            scroll->value = (int)p5;
            scroll->max = p6;
            break;
        case GUI_SET_PAGE_TOTAL:
            scroll->page = (int)p5;
            scroll->total = p6;
            break;
        case GUI_SET_STEP:
            scroll->step = (int)p5;
            break;
        default:
            return 1;
        }
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
        return 1;
    }
    return result;
}

/* Draws the scroll bar into its window's bitmap, inside clip: the sunken trough, the thumb (page / total of the
   trough long, but never shorter than the bar is thick, and placed by value / max) and the two arrow buttons one after
   the other behind the trough's end. Leaves the four rectangles in the record, where gui_scroll_click tests them. */
void __cdecl gui_scroll_draw(winobj *win, gui_scroll *scroll, bitmap_clip_rect *clip, uint state)
{
    bitmap *bitmap = win->draw_bitmap;
    int x = win->draw.x;
    int y = win->draw.y;
    int width = win->draw.width;
    int height = win->draw.height;
    int thumb_pressed = scroll->thumb_pressed;
    int thumb_x;
    int thumb_y;
    int thumb_width;
    int thumb_height;
    char dec_char;
    char inc_char;

    bitmap_draw_bevel_rect(bitmap, clip, x, y, width, height, scroll->style[GUI_STYLE_HILITE],
                           scroll->style[GUI_STYLE_FACE], scroll->style[GUI_STYLE_SHADOW]);
    x += 1;
    y += 1;
    width -= 2;
    height -= 2;
    bitmap_draw_bevel_rect(bitmap, clip, x, y, width, height, scroll->style[GUI_STYLE_SHADOW],
                           scroll->style[GUI_STYLE_FACE], scroll->style[GUI_STYLE_HILITE]);
    x += 1;
    y += 1;
    width -= 2;
    height -= 2;

    if (scroll->type == GUI_SCROLL_HORIZONTAL) {
        width -= height * 2;
        thumb_width = scroll->total != 0 ? width * scroll->page / scroll->total : width;
        if (thumb_width < height) {
            thumb_width = height;
        }
        thumb_x = scroll->max != 0 ? x + scroll->value * (width - thumb_width) / scroll->max : x;

        scroll->trough.x = x;
        scroll->trough.y = y;
        scroll->trough.width = width;
        scroll->trough.height = height;
        scroll->dec_arrow = scroll->trough;
        scroll->inc_arrow = scroll->dec_arrow;
        scroll->thumb = scroll->inc_arrow;
        scroll->thumb.x = thumb_x;
        scroll->thumb.width = thumb_width;
        scroll->dec_arrow.x = x + width;
        scroll->dec_arrow.width = height;
        scroll->inc_arrow.x = x + width + height;
        scroll->inc_arrow.width = height;
        dec_char = '\x1d';
        inc_char = '\x1e';
    } else {
        height -= width * 2;
        thumb_height = scroll->total != 0 ? height * scroll->page / scroll->total : height;
        if (thumb_height < width) {
            thumb_height = width;
        }
        thumb_y = scroll->max != 0 ? y + scroll->value * (height - thumb_height) / scroll->max : y;

        scroll->trough.x = x;
        scroll->trough.y = y;
        scroll->trough.width = width;
        scroll->trough.height = height;
        scroll->dec_arrow = scroll->trough;
        scroll->inc_arrow = scroll->dec_arrow;
        scroll->thumb = scroll->inc_arrow;
        scroll->thumb.y = thumb_y;
        scroll->thumb.height = thumb_height;
        scroll->dec_arrow.y = y + height;
        scroll->dec_arrow.height = width;
        scroll->inc_arrow.y = y + height + width;
        scroll->inc_arrow.height = width;
        dec_char = '\x1b';
        inc_char = '\x1c';
    }

    bitmap_draw_bevel_rect(bitmap, clip, scroll->thumb.x, scroll->thumb.y, scroll->thumb.width, scroll->thumb.height,
                           thumb_pressed ? scroll->style[GUI_STYLE_SHADOW] : scroll->style[GUI_STYLE_HILITE],
                           scroll->style[GUI_STYLE_FACE],
                           thumb_pressed ? scroll->style[GUI_STYLE_HILITE] : scroll->style[GUI_STYLE_SHADOW]);

    bitmap_draw_bevel_rect(bitmap, clip, scroll->dec_arrow.x, scroll->dec_arrow.y, scroll->dec_arrow.width,
                           scroll->dec_arrow.height,
                           scroll->dec_pressed ? scroll->style[GUI_STYLE_SHADOW] : scroll->style[GUI_STYLE_HILITE],
                           scroll->style[GUI_STYLE_FACE],
                           scroll->dec_pressed ? scroll->style[GUI_STYLE_HILITE] : scroll->style[GUI_STYLE_SHADOW]);
    gui_text->draw_char(gui_font, bitmap, clip,
                        scroll->dec_arrow.x + (scroll->dec_arrow.width - gui_char_width) / 2,
                        scroll->dec_arrow.y + (scroll->dec_arrow.height - gui_char_height) / 2,
                        scroll->style[GUI_STYLE_TEXT + (scroll->dec_pressed != 0)], scroll->style[GUI_STYLE_FACE], 0,
                        dec_char);

    bitmap_draw_bevel_rect(bitmap, clip, scroll->inc_arrow.x, scroll->inc_arrow.y, scroll->inc_arrow.width,
                           scroll->inc_arrow.height,
                           scroll->inc_pressed ? scroll->style[GUI_STYLE_SHADOW] : scroll->style[GUI_STYLE_HILITE],
                           scroll->style[GUI_STYLE_FACE],
                           scroll->inc_pressed ? scroll->style[GUI_STYLE_HILITE] : scroll->style[GUI_STYLE_SHADOW]);
    gui_text->draw_char(gui_font, bitmap, clip,
                        scroll->inc_arrow.x + (scroll->inc_arrow.width - gui_char_width) / 2,
                        scroll->inc_arrow.y + (scroll->inc_arrow.height - gui_char_height) / 2,
                        scroll->style[GUI_STYLE_TEXT + (scroll->inc_pressed != 0)], scroll->style[GUI_STYLE_FACE], 0,
                        inc_char);
}

/* Handles a click at the screen position x, y, and stays in here while a button is held on the thumb or an arrow. On
   the thumb the value follows the mouse, but a thumb as long as the trough, or one of a bar whose max is 0, does not
   move, and the button is not waited for; on the trough beside it the value moves once, by page / total of max,
   toward the click; on an arrow it moves by step again and again, never out of 0..max. The owner's callback
   gets a GUI_MSG_ACTION, with the new value, the one before the click and max, at the start and each change of a drag
   and at each step of an arrow, and one more at the end where the value is no longer the one before the click. Nothing
   happens without a button pressed, away from all four parts, or on the trough of a bar whose total is 0. */
void __cdecl gui_scroll_click(winobj *win, gui_scroll *scroll, int x, int y, uint buttons, int prev_buttons)
{
    int start_value = scroll->value;
    int action = GUI_ACTION_NONE;
    int click_x;
    int click_y;
    int pointer_x;
    int pointer_y;
    int old_value;
    int last_value;
    int forward;

    if (buttons != 0) {
        /* from the screen to the bitmap the rectangles are in */
        click_x = x + win->draw.x - win->screen.x;
        click_y = y + win->draw.y - win->screen.y;

        if (click_x >= scroll->thumb.x && click_x < scroll->thumb.x + scroll->thumb.width &&
            click_y >= scroll->thumb.y && click_y < scroll->thumb.y + scroll->thumb.height) {
            last_value = -1;
            old_value = scroll->value;
            if (((scroll->type == GUI_SCROLL_HORIZONTAL && scroll->trough.width != scroll->thumb.width) ||
                 (scroll->type == GUI_SCROLL_VERTICAL && scroll->trough.height != scroll->thumb.height)) &&
                scroll->max != 0) {
                while (buttons != 0) {
                    mouse_input->Read(&pointer_x, &pointer_y, &buttons, 0);
                    if (scroll->type == GUI_SCROLL_HORIZONTAL) {
                        scroll->value = old_value +
                            (pointer_x - x) * scroll->max / (scroll->trough.width - scroll->thumb.width);
                    } else {
                        scroll->value = old_value +
                            (pointer_y - y) * scroll->max / (scroll->trough.height - scroll->thumb.height);
                    }
                    scroll->value = scroll->value > scroll->max ? scroll->max : scroll->value < 0 ? 0 : scroll->value;
                    if (scroll->value != last_value) {
                        last_value = scroll->value;
                        if (scroll->callback != NULL) {
                            scroll->callback(win, GUI_MSG_ACTION, GUI_ACTION_DRAG, scroll->user,
                                             (void *)scroll->value, old_value, scroll->max, 0);
                        }
                        scroll->thumb_pressed = 1;
                        winobj_draw(win, NULL, 0);
                        winobj_refresh(win, NULL, 0);
                        scroll->thumb_pressed = 0;
                    }
                }
            }
            action = GUI_ACTION_DRAG_END;
        } else if (click_x >= scroll->trough.x && click_x < scroll->trough.x + scroll->trough.width &&
                   click_y >= scroll->trough.y && click_y < scroll->trough.y + scroll->trough.height &&
                   scroll->total != 0) {
            if (scroll->type == GUI_SCROLL_HORIZONTAL) {
                forward = click_x > scroll->thumb.x + scroll->thumb.width / 2;
            } else {
                forward = click_y > scroll->thumb.y + scroll->thumb.height / 2;
            }
            if (forward) {
                scroll->value += scroll->page * scroll->max / scroll->total;
            } else {
                scroll->value -= scroll->page * scroll->max / scroll->total;
            }
            scroll->value = scroll->value > scroll->max ? scroll->max : scroll->value < 0 ? 0 : scroll->value;
            action = GUI_ACTION_PAGE;
        } else if (click_x >= scroll->dec_arrow.x && click_x < scroll->dec_arrow.x + scroll->dec_arrow.width &&
                   click_y >= scroll->dec_arrow.y && click_y < scroll->dec_arrow.y + scroll->dec_arrow.height) {
            scroll->dec_pressed = 1;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            old_value = scroll->value;
            do {
                scroll->value -= scroll->step;
                if (scroll->value < 0) {
                    scroll->value = 0;
                }
                if (scroll->callback != NULL) {
                    scroll->callback(win, GUI_MSG_ACTION, GUI_ACTION_DEC, scroll->user, (void *)scroll->value,
                                     old_value, scroll->max, 0);
                }
                winobj_draw(win, NULL, 0);
                winobj_refresh(win, NULL, 0);
                mouse_input->Read(NULL, NULL, &buttons, 0);
                if (buttons != 0) {
                    gui_timer->wait(SCROLL_REPEAT_WAIT);
                    mouse_input->Read(NULL, NULL, &buttons, 0);
                }
            } while (buttons != 0);
            scroll->dec_pressed = 0;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            action = GUI_ACTION_DEC_END;
        } else if (click_x >= scroll->inc_arrow.x && click_x < scroll->inc_arrow.x + scroll->inc_arrow.width &&
                   click_y >= scroll->inc_arrow.y && click_y < scroll->inc_arrow.y + scroll->inc_arrow.height) {
            scroll->inc_pressed = 1;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            old_value = scroll->value;
            do {
                scroll->value += scroll->step;
                if (scroll->value > scroll->max) {
                    scroll->value = scroll->max;
                }
                if (scroll->callback != NULL) {
                    scroll->callback(win, GUI_MSG_ACTION, GUI_ACTION_INC, scroll->user, (void *)scroll->value,
                                     old_value, scroll->max, 0);
                }
                winobj_draw(win, NULL, 0);
                winobj_refresh(win, NULL, 0);
                mouse_input->Read(NULL, NULL, &buttons, 0);
                if (buttons != 0) {
                    gui_timer->wait(SCROLL_REPEAT_WAIT);
                    mouse_input->Read(NULL, NULL, &buttons, 0);
                }
            } while (buttons != 0);
            scroll->inc_pressed = 0;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            action = GUI_ACTION_INC_END;
        }
    }

    if (scroll->callback != NULL && action != GUI_ACTION_NONE && scroll->value != start_value) {
        scroll->callback(win, GUI_MSG_ACTION, action, scroll->user, (void *)scroll->value, start_value, scroll->max,
                         0);
    }
    if (action != GUI_ACTION_NONE) {
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
    }
}
