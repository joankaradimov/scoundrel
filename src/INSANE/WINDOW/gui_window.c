#include "rs3d_decls.h"

/* gui_window: INSANE's window widget, a framed window with a title bar, which the mouse can drag and resize
   as its flags allow, and a close button that only tells the window's owner. The gui's dialogs and the
   windows of Sweet's editor are made with it. While the user drags or resizes a window, a loop here follows
   the mouse until its button is up. */

/* a window widget's own flags */
#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1         /* becomes the active window when it is created */
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2      /* a second sunken frame inside the first */
#endif
#ifndef GUI_WINDOW_MODAL
#define GUI_WINDOW_MODAL 0x8            /* becomes WINOBJ_MODAL */
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10             /* the owner's callback gets GUI_MSG_AFTER_DRAW */
#endif
#ifndef GUI_WINDOW_NO_FRAME
#define GUI_WINDOW_NO_FRAME 0x20        /* gui_window_proc does not draw the frame */
#endif
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000         /* the title bar moves the window, and is drawn sunken */
#endif
#ifndef GUI_WINDOW_RESIZE
#define GUI_WINDOW_RESIZE 0x20000       /* the lower right corner resizes the window */
#endif
#ifndef GUI_WINDOW_AT_BACK
#define GUI_WINDOW_AT_BACK 0x40000      /* becomes WINOBJ_AT_BACK */
#endif
#ifndef GUI_WINDOW_CLOSE_BUTTON
#define GUI_WINDOW_CLOSE_BUTTON 0x80000 /* a close button at the right of the title bar */
#endif

/* a widget's flags that say how its rectangle is meant: each becomes the window's flag of the same meaning */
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

/* the window's flags (winobj.flags) */
#ifndef WINOBJ_NO_OWN_BITMAP
#define WINOBJ_NO_OWN_BITMAP 0x1        /* draws into the caller's bitmap */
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
#ifndef WINOBJ_AT_BACK
#define WINOBJ_AT_BACK 0x20000
#endif

/* the close button's widget type */
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif

/* messages to a widget's procedure and to its owner's callback */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0               /* p5: the clip rectangle, p6: the state */
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1           /* a mouse button went down; p5, p6: the pointer */
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5                /* to the owner's callback: the user worked the widget */
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10           /* to the owner's callback: the widget is drawn */
#endif
#ifndef GUI_MSG_FOCUS
#define GUI_MSG_FOCUS 14
#endif

/* GUI_MSG_ACTION's codes */
#ifndef GUI_ACTION_WINDOW_CLICK
#define GUI_ACTION_WINDOW_CLICK 2       /* a mouse button went down in the window, or anywhere while it is
                                           the modal one */
#endif
#ifndef GUI_ACTION_CLOSE
#define GUI_ACTION_CLOSE 0x1e           /* the close button was pressed */
#endif

/* the draw message's state */
#ifndef WINOBJ_STATE_ACTIVE
#define WINOBJ_STATE_ACTIVE 0x4
#endif

/* indexes of a style's colors */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0              /* a raised frame's top and left */
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2          /* the face in the inner frame, and of the active window's title bar */
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3              /* a raised frame's bottom and right */
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif
#ifndef GUI_STYLE_ACTIVE
#define GUI_STYLE_ACTIVE 6        /* the active window's title */
#endif

/* winobj_move's flag */
#ifndef WINOBJ_MOVE_BY
#define WINOBJ_MOVE_BY 0x2              /* x and y are distances */
#endif

/* the length of the two resize grips along the window's edges, in pixels */
#ifndef GUI_WINDOW_GRIP
#define GUI_WINDOW_GRIP 20
#endif

/* Creates a framed window widget (gui_services.create_window). The widget keeps the pointers title and style (NULL for
   the default style), not copies; title can be NULL for none. The window draws into bitmap, or into one of its own where
   that is NULL. callback, unless NULL, sees every message first and is told of clicks and of the close button, with user.
   Stores the window through win unless win is NULL. Returns winobj_alloc's status, 0 for success; whether the close
   button could be created is not reported. */
int __cdecl gui_create_window(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                              void *user, uint flags, void *style, bitmap *bitmap, char *title)
{
    int err;
    uint win_flags;
    void *handle;
    winobj *obj;
    gui_window *window;
    int min_height;
    int bar_height;

    err = 0;
    win_flags = (bitmap != NULL ? WINOBJ_NO_OWN_BITMAP : 0)
                | (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                | (flags & GUI_WINDOW_MODAL ? WINOBJ_MODAL : 0)
                | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                | (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0)
                | (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0)
                | (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0)
                | (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0)
                | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0)
                | (flags & GUI_WINDOW_AT_BACK ? WINOBJ_AT_BACK : 0);
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_window_proc, NULL, win_flags, bitmap,
                       sizeof(gui_window));
    if (err == 0) {
        obj = handle;
        window = obj->widget;
        if (win != NULL) {
            *win = handle;
        }
        window->callback = callback;
        window->flags = flags;
        window->user = user;
        window->type = (byte)type;
        window->style = style != NULL ? style : gui_default_style;
        window->title = title;
        window->frame_top = gui_char_height + 8;
        if (title != NULL) {
            /* the title's height, but at least a line's and 8, and 5 more */
            min_height = gui_char_height + 8;
            window->title_height = gui_text->get_height(gui_font, window->title);
            if (min_height > window->title_height) {
                bar_height = gui_char_height + 8;
            } else {
                window->title_height = gui_text->get_height(gui_font, window->title);
                bar_height = window->title_height;
            }
            window->frame_top = bar_height + 5;
        }
        window->frame_bottom = 4;
        window->frame_left = 4;
        window->frame_right = 4;
        winobj_set_margins(handle, window->frame_top + 2, window->frame_bottom + 2, window->frame_left + 2,
                           window->frame_right + 2);
        if (flags & GUI_WINDOW_ACTIVATE) {
            winobj_activate(handle);
        }
        if (flags & GUI_WINDOW_CLOSE_BUTTON) {
            gui_create_button(&window->close_button, GUI_TYPE_BUTTON, handle, -6, 5, window->frame_top - 9,
                              window->frame_top - 9, gui_window_close_proc, handle, GUI_FROM_RIGHT | GUI_AFTER_DRAW,
                              style, "", 0);
        }
    }
    return err;
}

/* The window widget's window procedure. The owner's callback sees each message first, and 1 from it ends the matter.
   Draws the frame, unless GUI_WINDOW_NO_FRAME is set, and lets the owner draw after it (GUI_AFTER_DRAW). A mouse button
   resizes or drags the window where its flags allow it and the pointer is in the right place, makes it the active one
   and tells the owner (GUI_ACTION_WINDOW_CLICK). GUI_MSG_FOCUS only makes it the active one. Returns 2 for a draw, 1 for
   a click, and otherwise what the callback returned, or 0. */
int __cdecl gui_window_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *obj = win;
    gui_window *window;
    int result;
    int callback_result;

    window = obj->widget;
    result = 0;
    if (window->callback != NULL) {
        callback_result = window->callback(win, msg, code, window->user, p5, p6, p7, p8);
        if (callback_result == 1) {
            return callback_result;
        }
        if (callback_result != result) {
            result = callback_result;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        if (!(window->flags & GUI_WINDOW_NO_FRAME)) {
            gui_window_draw(obj->draw_bitmap, p5, obj->draw.x, obj->draw.y, obj->draw.width, obj->draw.height, p6,
                            window);
        }
        if ((window->flags & GUI_AFTER_DRAW) && window->callback != NULL) {
            window->callback(win, GUI_MSG_AFTER_DRAW, code, window->user, p5, p6, p7, p8);
        }
        return 2;
    case GUI_MSG_FOCUS:
        winobj_activate(win);
        break;
    case GUI_MSG_BUTTON_DOWN:
        if (window->flags & GUI_WINDOW_RESIZE) {
            gui_window_resize(win, window, (int)p5, p6);
        }
        if (window->flags & GUI_WINDOW_DRAG) {
            gui_window_drag(win, window, (int)p5, p6);
        }
        /* always 0 for a window that is not NULL */
        if (winobj_activate(win) == 0) {
            if (window->callback != NULL) {
                window->callback(win, GUI_MSG_ACTION, GUI_ACTION_WINDOW_CLICK, window->user, NULL, 0, 0, 0);
            }
            return 1;
        }
        break;
    }
    return result;
}

/* The callback of a window's close button; win, its user pointer, is the window. A press is passed on to the window's
   owner as GUI_ACTION_CLOSE: nothing here closes the window. After the button is drawn it draws a cross two pixels wide
   on it, in the text color of the window's style. Returns 0. */
int __cdecl gui_window_close_proc(void *button, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *box = button;
    winobj *win = user;
    gui_window *window = win->widget;

    if (msg == GUI_MSG_ACTION) {
        if (window->callback != NULL) {
            window->callback(win, GUI_MSG_ACTION, GUI_ACTION_CLOSE, window->user, NULL, 0, 0, 0);
        }
    } else if (msg == GUI_MSG_AFTER_DRAW) {
        bitmap_draw_line(box->draw_bitmap, &box->draw, box->draw.x + 3, box->draw.y + 4,
                         box->draw.x + box->draw.width - 5, box->draw.y + box->draw.height - 5,
                         window->style[GUI_STYLE_TEXT]);
        bitmap_draw_line(box->draw_bitmap, &box->draw, box->draw.x + 4, box->draw.y + 4,
                         box->draw.x + box->draw.width - 4, box->draw.y + box->draw.height - 5,
                         window->style[GUI_STYLE_TEXT]);
        bitmap_draw_line(box->draw_bitmap, &box->draw, box->draw.x + box->draw.width - 5, box->draw.y + 4,
                         box->draw.x + 3, box->draw.y + box->draw.height - 5, window->style[GUI_STYLE_TEXT]);
        bitmap_draw_line(box->draw_bitmap, &box->draw, box->draw.x + box->draw.width - 4, box->draw.y + 4,
                         box->draw.x + 4, box->draw.y + box->draw.height - 5, window->style[GUI_STYLE_TEXT]);
    }
    return 0;
}

/* Draws a window's frame into a bitmap, inside clip: the raised outer frame, the title bar, sunken where the window can
   be dragged and flat otherwise, in the active window's colors with WINOBJ_STATE_ACTIVE in state, the sunken frame
   around the inside, a second one with GUI_WINDOW_INNER_FRAME, the title at the left of its bar, and with
   GUI_WINDOW_RESIZE the two sunken grips that meet in the lower right corner. */
void __cdecl gui_window_draw(bitmap *dst, bitmap_clip_rect *clip, int x, int y, int width, int height, uint state,
                             gui_window *window)
{
    byte title_color;
    byte title_back;

    bitmap_draw_bevel_rect(dst, clip, x, y, width, height, window->style[GUI_STYLE_HILITE],
                           window->style[GUI_STYLE_FACE], window->style[GUI_STYLE_SHADOW]);
    if (state & WINOBJ_STATE_ACTIVE) {
        title_color = window->style[GUI_STYLE_ACTIVE];
        title_back = window->style[GUI_STYLE_INSET_FACE];
    } else {
        title_color = window->style[GUI_STYLE_TEXT];
        title_back = window->style[GUI_STYLE_FACE];
    }
    if (window->flags & GUI_WINDOW_DRAG) {
        bitmap_draw_bevel_rect(dst, clip, x + window->frame_left, y + 3,
                               width - window->frame_left - window->frame_right, window->frame_top - 5,
                               window->style[GUI_STYLE_SHADOW], title_back, window->style[GUI_STYLE_HILITE]);
    } else {
        bitmap_fill_rect(dst, clip, x + window->frame_left, y + 3, width - window->frame_left - window->frame_right,
                         window->frame_top - 5, title_back);
    }
    bitmap_draw_bevel_rect(dst, clip, x + window->frame_left, y + window->frame_top,
                           width - window->frame_left - window->frame_right,
                           height - window->frame_top - window->frame_bottom, window->style[GUI_STYLE_SHADOW],
                           window->style[GUI_STYLE_FACE], window->style[GUI_STYLE_HILITE]);
    if (window->flags & GUI_WINDOW_INNER_FRAME) {
        bitmap_draw_bevel_rect(dst, clip, x + window->frame_left + 2, y + window->frame_top + 2,
                               width - window->frame_left - window->frame_right - 4,
                               height - window->frame_top - window->frame_bottom - 4, window->style[GUI_STYLE_SHADOW],
                               window->style[GUI_STYLE_INSET_FACE], window->style[GUI_STYLE_HILITE]);
    }
    if (window->title != NULL) {
        gui_text->draw(gui_font, dst, clip, x + window->frame_top / 2,
                       y + (window->frame_top - window->title_height) / 2 + 1, title_color, title_back, 0x0, clip,
                       window->title);
    }
    if (window->flags & GUI_WINDOW_RESIZE) {
        bitmap_draw_bevel_rect(dst, clip, x + width - window->frame_right - 1, y + height - GUI_WINDOW_GRIP - 1,
                               window->frame_right, GUI_WINDOW_GRIP, window->style[GUI_STYLE_SHADOW],
                               window->style[GUI_STYLE_FACE], window->style[GUI_STYLE_HILITE]);
        bitmap_draw_bevel_rect(dst, clip, x + width - GUI_WINDOW_GRIP - 1, y + height - window->frame_bottom - 1,
                               GUI_WINDOW_GRIP, window->frame_bottom, window->style[GUI_STYLE_SHADOW],
                               window->style[GUI_STYLE_FACE], window->style[GUI_STYLE_HILITE]);
        /* takes out the edge between the two where they meet */
        bitmap_fill_row(dst, clip, x + width - window->frame_right, y + height - window->frame_bottom - 1,
                        window->frame_right - 2, window->style[GUI_STYLE_FACE]);
    }
}

/* Moves the window with the mouse until no mouse button is down. x and y are where the button went down, on the screen;
   nothing happens unless that is in the window above its inside, in the frame's top with the title bar. */
void __cdecl gui_window_drag(winobj *win, gui_window *window, int x, int y)
{
    int pointer_x;
    int pointer_y;
    uint buttons;

    x -= win->screen.x;
    y -= win->screen.y;
    if (x >= 0 && y >= 0 && x < win->screen.width && y < window->frame_top) {
        mouse_input->Read(&x, &y, NULL, 0x0);
        do {
            mouse_input->Read(&pointer_x, &pointer_y, &buttons, 0x0);
            if (pointer_x != x || pointer_y != y) {
                winobj_move(win, pointer_x - x, pointer_y - y, WINOBJ_MOVE_BY);
                x = pointer_x;
                y = pointer_y;
            }
        } while (buttons != 0);
    }
}

/* Resizes the window with the mouse until no mouse button is down, but not below the height of the frame's top and four
   times that in width. x and y are where the button went down, on the screen; nothing happens unless that is on one of
   the two grips in the lower right corner: the last GUI_WINDOW_GRIP pixels of the frame's bottom or of its right side. */
void __cdecl gui_window_resize(winobj *win, gui_window *window, int x, int y)
{
    int pointer_x;
    int pointer_y;
    uint buttons;
    int width;
    int height;

    x -= win->screen.x;
    y -= win->screen.y;
    if ((x >= win->screen.width - GUI_WINDOW_GRIP && x < win->screen.width
         && y >= win->screen.height - window->frame_bottom && y < win->screen.height)
        || (x >= win->screen.width - window->frame_right && x < win->screen.width
            && y >= win->screen.height - GUI_WINDOW_GRIP && y < win->screen.height)) {
        mouse_input->Read(&x, &y, NULL, 0x0);
        do {
            mouse_input->Read(&pointer_x, &pointer_y, &buttons, 0x0);
            if (pointer_x != x || pointer_y != y) {
                width = pointer_x - x + win->screen.width;
                height = pointer_y - y + win->screen.height;
                if (width < window->frame_top * 4) {
                    width = window->frame_top * 4;
                }
                if (height < window->frame_top) {
                    height = window->frame_top;
                }
                winobj_resize(win, width, height, 0);
                x = pointer_x;
                y = pointer_y;
            }
        } while (buttons != 0);
    }
}
