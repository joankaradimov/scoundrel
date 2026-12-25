#include "rs3d_decls.h"

/* gui_button: INSANE's button widget: push buttons, which tell their owner of a press once the mouse button
   or the key is up again, and check buttons, which keep a state that each press turns over; nothing in the
   program creates one of these. A button can have a shortcut key, whose character is underlined in its
   label. The gui's dialogs, menus and a window's close button are made with it, and so is the quit button of
   Sweet's editor. */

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
#ifndef WINOBJ_IN_PARENT_BITMAP
#define WINOBJ_IN_PARENT_BITMAP 0x2     /* no bitmap of its own: draws into its parent's */
#endif
#ifndef WINOBJ_SCALE_X
#define WINOBJ_SCALE_X 0x100            /* x is in thousandths of the parent's width */
#endif
#ifndef WINOBJ_SCALE_Y
#define WINOBJ_SCALE_Y 0x200            /* y is in thousandths of the parent's height */
#endif
#ifndef WINOBJ_SCALE_WIDTH
#define WINOBJ_SCALE_WIDTH 0x400        /* so is the width */
#endif
#ifndef WINOBJ_SCALE_HEIGHT
#define WINOBJ_SCALE_HEIGHT 0x800       /* so is the height */
#endif
#ifndef WINOBJ_ADD_WIDTH
#define WINOBJ_ADD_WIDTH 0x1000         /* the width is added to the parent's */
#endif
#ifndef WINOBJ_ADD_HEIGHT
#define WINOBJ_ADD_HEIGHT 0x2000        /* the height is added to the parent's */
#endif
#ifndef WINOBJ_FROM_RIGHT
#define WINOBJ_FROM_RIGHT 0x4000        /* x counts from where the window touches the parent's right edge */
#endif
#ifndef WINOBJ_FROM_BOTTOM
#define WINOBJ_FROM_BOTTOM 0x8000       /* y counts from where the window touches the parent's bottom edge */
#endif
#ifndef WINOBJ_INSIDE_MARGINS
#define WINOBJ_INSIDE_MARGINS 0x10000   /* placed in, and clipped to, the parent's rectangle inside its margins */
#endif

/* the widget's types */
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_CHECK
#define GUI_TYPE_CHECK 0x15             /* keeps a state, checked or not */
#endif

/* the widget's own flags */
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2      /* a push button gets a second raised frame */
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4     /* a push button gets a dark band and a sunken frame in it */
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10             /* the owner's callback gets GUI_MSG_AFTER_DRAW */
#endif
#ifndef GUI_BUTTON_CHECKED
#define GUI_BUTTON_CHECKED 0x10000      /* a check button's state */
#endif

/* messages to a widget's procedure and to its owner's callback */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0               /* p5: the clip rectangle, p6: the state */
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1           /* a mouse button went down; p5, p6: the pointer, p7: the buttons */
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3                   /* p5: the key */
#endif
#ifndef WINOBJ_MSG_LAYOUT
#define WINOBJ_MSG_LAYOUT 4             /* p5: the window's rectangle, p6: the one it is to get, p7: its parent */
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5                /* to the owner's callback: the user worked the widget */
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10           /* to the owner's callback: the widget is drawn */
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11                  /* changes the widget; the code says what */
#endif

#ifndef GUI_SET_LABEL
#define GUI_SET_LABEL 0x12              /* GUI_MSG_SET's code: p5 is the label, p6 the shortcut key */
#endif
#ifndef GUI_SET_CHECKED
#define GUI_SET_CHECKED 0x1d            /* GUI_MSG_SET's code: p5 is the state */
#endif
#ifndef GUI_ACTION_PRESS
#define GUI_ACTION_PRESS 0              /* GUI_MSG_ACTION's code */
#endif

/* the draw message's state */
#ifndef GUI_STATE_HELD
#define GUI_STATE_HELD 0x1              /* gui_button_press draws the button held down */
#endif
#ifndef WINOBJ_STATE_FLAT
#define WINOBJ_STATE_FLAT 0x2
#endif

/* indexes of a style's colors */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0              /* a raised frame's top and left */
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3              /* a raised frame's bottom and right */
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif
#ifndef GUI_STYLE_TEXT_ON
#define GUI_STYLE_TEXT_ON 5             /* the label of a button held down or checked */
#endif

/* the text service's flags */
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_MIDDLE
#define TEXT_ALIGN_MIDDLE 0x40
#endif

/* a key's modifiers, as the keyboard service's Query tests them */
#ifndef KEY_MOD_CTRL
#define KEY_MOD_CTRL 0x2000
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif

/* the rate the timer service's clock is taken to have; it runs about 4 percent faster (timer_tick) */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif
/* the wait between two looks at the mouse */
#ifndef POLL_TICKS
#define POLL_TICKS (TIMER_TICKS_PER_SECOND / 30)
#endif

/* Creates a button widget (gui_services.create_button), a push button or a check button as type says. key is its
   shortcut, 0 for none. The widget keeps the pointers label and style (NULL for the default style), not copies.
   callback, unless NULL, sees every message first and is told of a press. Stores the window through win unless win is
   NULL. Returns winobj_alloc's status, 0 for success. */
int __cdecl gui_create_button(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                              void *user, uint flags, void *style, char *label, int key)
{
    int err;
    uint win_flags;
    void *handle;
    winobj *window;
    gui_button *button;

    err = 0;
    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0)
                | (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                | (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0)
                | (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0)
                | (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0)
                | (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0)
                | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_button_proc, NULL, win_flags, NULL,
                       sizeof(gui_button));
    if (err == 0) {
        window = handle;
        button = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        button->callback = callback;
        button->flags = flags;
        button->user = user;
        button->type = (byte)type;
        button->style = style != NULL ? style : gui_default_style;
        gui_button_set_label(window, button, label, key);
    }
    return err;
}

/* The button widget's window procedure. The owner's callback sees each message first, and 1 from it ends the matter.
   Draws the button, works it on a mouse button or on its shortcut key, places the underline again on a layout, and
   takes a new label (GUI_SET_LABEL) or state (GUI_SET_CHECKED), then redraws. Returns 2 for a draw, a layout and a
   click, 1 for its shortcut and any GUI_MSG_SET, and otherwise what the callback returned, or 0. */
int __cdecl gui_button_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_button *button;
    int result;
    int callback_result;

    button = window->widget;
    result = 0;
    if (button->callback != NULL) {
        callback_result = button->callback(win, msg, code, button->user, p5, p6, p7, p8);
        if (callback_result == 1) {
            return callback_result;
        }
        if (callback_result != result) {
            result = callback_result;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        switch (button->type) {
        case GUI_TYPE_CHECK:
            gui_check_draw(window, button, p5, p6);
            break;
        case GUI_TYPE_BUTTON:
            gui_button_draw(window, button, p5, p6);
            break;
        }
        if ((button->flags & GUI_AFTER_DRAW) && button->callback != NULL) {
            button->callback(win, GUI_MSG_AFTER_DRAW, code, button->user, p5, p6, p7, p8);
        }
        return 2;
    case WINOBJ_MSG_LAYOUT:
        /* note: the underline is measured from the window's screen size, which the layout has not changed yet */
        gui_button_set_label(window, button, button->label, button->key);
        return 2;
    case GUI_MSG_BUTTON_DOWN:
        switch (button->type) {
        case GUI_TYPE_CHECK:
            gui_check_toggle(win, button, (int)p5, p6, p7, p8);
            break;
        case GUI_TYPE_BUTTON:
            gui_button_press(win, button, (int)p5, p6, p7, p8);
            break;
        }
        return 2;
    case GUI_MSG_KEY:
        if (button->key == 0 || (int)p5 != button->key) {
            break;
        }
        switch (button->type) {
        case GUI_TYPE_CHECK:
            gui_check_toggle(win, button, 0, 0, 0, 0);
            break;
        case GUI_TYPE_BUTTON:
            gui_button_press(win, button, 0, 0, 0, 0);
            break;
        }
        return 1;
    case GUI_MSG_SET:
        switch (code) {
        case GUI_SET_LABEL:
            gui_button_set_label(window, button, p5, p6);
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            break;
        case GUI_SET_CHECKED:
            if (p5 != NULL) {
                button->flags |= GUI_BUTTON_CHECKED;
            } else {
                button->flags &= ~GUI_BUTTON_CHECKED;
            }
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            break;
        }
        return 1;
    }
    return result;
}

/* Draws a check button into its window's bitmap, inside clip: a raised frame with a sunken one in it, whose inside is
   filled in the text color while the button is checked, and the label in the middle with its shortcut underlined.
   WINOBJ_STATE_FLAT in state takes the shadow out of the frames. */
void __cdecl gui_check_draw(winobj *win, gui_button *button, bitmap_clip_rect *clip, uint state)
{
    bitmap *dst;
    int x;
    int y;
    int width;
    int height;
    bool checked;
    bool flat;
    int text_x;
    int text_y;

    dst = win->draw_bitmap;
    x = win->draw.x;
    y = win->draw.y;
    width = win->draw.width;
    height = win->draw.height;
    checked = (button->flags & GUI_BUTTON_CHECKED) != 0;
    flat = (state & WINOBJ_STATE_FLAT) != 0;
    bitmap_draw_bevel_rect(dst, clip, x, y, width, height, button->style[GUI_STYLE_HILITE],
                           button->style[GUI_STYLE_FACE], button->style[flat ? GUI_STYLE_HILITE : GUI_STYLE_SHADOW]);
    bitmap_draw_bevel_rect(dst, clip, x + 2, y + 2, width - 4, height - 4,
                           button->style[flat ? GUI_STYLE_HILITE : GUI_STYLE_SHADOW], button->style[GUI_STYLE_FACE],
                           button->style[GUI_STYLE_HILITE]);
    if (checked) {
        bitmap_fill_rect(dst, clip, x + 4, y + 4, width - 8, height - 8, button->style[GUI_STYLE_TEXT]);
    }
    if (*button->label != '\0') {
        text_x = x + (width >> 1);
        text_y = y + (height >> 1);
        if (*button->label == 0x1b || *button->label == 0x1c) {
            text_x -= 1;
        }
        gui_text->draw(gui_font, dst, clip, text_x, text_y,
                       button->style[checked ? GUI_STYLE_TEXT_ON : GUI_STYLE_TEXT],
                       button->style[checked ? GUI_STYLE_TEXT : GUI_STYLE_FACE], TEXT_ALIGN_CENTER | TEXT_ALIGN_MIDDLE,
                       clip, button->label);
        if (button->underline_x >= 0) {
            bitmap_fill_row(dst, clip, x + button->underline_x, y + button->underline_y, button->underline_width,
                            button->style[checked ? GUI_STYLE_TEXT_ON : GUI_STYLE_TEXT]);
        }
    }
}

/* Draws a push button into its window's bitmap, inside clip: a raised frame, sunken with GUI_STATE_HELD in state and
   without a shadow with WINOBJ_STATE_FLAT, the inner frames its flags ask for, and the label in the middle with its
   shortcut underlined, dotted where the shortcut takes Ctrl or Alt. */
void __cdecl gui_button_draw(winobj *win, gui_button *button, bitmap_clip_rect *clip, uint state)
{
    bitmap *dst;
    int x;
    int y;
    int width;
    int height;
    bool held;
    bool flat;
    int text_x;
    int text_y;
    byte dots[2];

    dst = win->draw_bitmap;
    x = win->draw.x;
    y = win->draw.y;
    width = win->draw.width;
    height = win->draw.height;
    held = (state & GUI_STATE_HELD) != 0;
    flat = (state & WINOBJ_STATE_FLAT) != 0;
    if (flat) {
        bitmap_draw_bevel_rect(dst, clip, x, y, width, height, button->style[GUI_STYLE_HILITE],
                               button->style[GUI_STYLE_FACE], button->style[GUI_STYLE_HILITE]);
    } else if (held) {
        bitmap_draw_bevel_rect(dst, clip, x, y, width, height, button->style[GUI_STYLE_SHADOW],
                               button->style[GUI_STYLE_FACE], button->style[GUI_STYLE_HILITE]);
    } else {
        bitmap_draw_bevel_rect(dst, clip, x, y, width, height, button->style[GUI_STYLE_HILITE],
                               button->style[GUI_STYLE_FACE], button->style[GUI_STYLE_SHADOW]);
    }
    if (button->flags & GUI_BUTTON_INNER_FRAME) {
        bitmap_draw_bevel_rect(dst, clip, x + 2, y + 2, width - 4, height - 4, button->style[GUI_STYLE_HILITE],
                               button->style[GUI_STYLE_FACE], button->style[GUI_STYLE_SHADOW]);
    }
    if (button->flags & GUI_BUTTON_DOUBLE_FRAME) {
        bitmap_draw_bevel_rect(dst, clip, x + 2, y + 2, width - 4, height - 4, button->style[GUI_STYLE_HILITE],
                               button->style[GUI_STYLE_SHADOW], button->style[GUI_STYLE_SHADOW]);
        bitmap_draw_bevel_rect(dst, clip, x + 4, y + 4, width - 8, height - 8, button->style[GUI_STYLE_SHADOW],
                               button->style[GUI_STYLE_FACE], button->style[GUI_STYLE_HILITE]);
    }
    if (*button->label != '\0') {
        text_x = x + (width >> 1);
        text_y = y + (height >> 1);
        if (*button->label == 0x1b || *button->label == 0x1c) {
            text_x -= 1;
        }
        gui_text->draw(gui_font, dst, clip, text_x, text_y,
                       button->style[flat ? GUI_STYLE_HILITE : held ? GUI_STYLE_TEXT_ON : GUI_STYLE_TEXT],
                       button->style[GUI_STYLE_FACE], TEXT_ALIGN_CENTER | TEXT_ALIGN_MIDDLE, clip,
                       button->label);
        if (button->underline_x >= 0) {
            if (button->key & (KEY_MOD_CTRL | KEY_MOD_ALT)) {
                dots[1] = 0xff;
                dots[0] = button->style[flat ? GUI_STYLE_HILITE : held ? GUI_STYLE_TEXT_ON : GUI_STYLE_TEXT];
                bitmap_draw_line_pixels8_transparent(dst, clip, x + button->underline_x, y + button->underline_y,
                                                     x + button->underline_x + button->underline_width,
                                                     y + button->underline_y, 2, dots, 0xff);
            } else {
                bitmap_fill_row(dst, clip, x + button->underline_x, y + button->underline_y, button->underline_width,
                                button->style[flat ? GUI_STYLE_HILITE : held ? GUI_STYLE_TEXT_ON : GUI_STYLE_TEXT]);
            }
        }
    }
}

/* Works a push button: draws it held down, waits until the mouse button is up, or the shortcut key where from_mouse is
   0, draws it raised again and tells the owner's callback (GUI_ACTION_PRESS), with from_mouse, the mouse buttons. It
   does not look where the pointer is when the mouse button comes up. */
void __cdecl gui_button_press(void *win, gui_button *button, int x, int y, int from_mouse, int unused)
{
    winobj_draw(win, NULL, GUI_STATE_HELD);
    winobj_refresh(win, NULL, 0);
    if (from_mouse != 0) {
        mouse_input->WaitButton(0);
    } else {
        /* note: rogue_keyboard's Query, the only one in the program, takes a character for a scan code, so with one as
           the shortcut this waits for another key, and not at all unless that one is down */
        while (keyboard_input->Query(button->key) != 0) {
            gui_timer->wait(POLL_TICKS);
        }
    }
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
    if (button->callback != NULL) {
        button->callback(win, GUI_MSG_ACTION, GUI_ACTION_PRESS, button->user, (void *)from_mouse, 0, 0, 0);
    }
}

/* Works a check button: turns its state over, redraws it and tells the owner's callback (GUI_ACTION_PRESS) the new
   state, 1 for checked. */
void __cdecl gui_check_toggle(void *win, gui_button *button, int x, int y, int from_mouse, int unused)
{
    button->flags ^= GUI_BUTTON_CHECKED;
    winobj_draw(win, NULL, 0);
    winobj_refresh(win, NULL, 0);
    if (button->callback != NULL) {
        button->callback(win, GUI_MSG_ACTION, GUI_ACTION_PRESS, button->user,
                         (void *)((button->flags & GUI_BUTTON_CHECKED) != 0), 0, 0, 0);
    }
}

/* Gives a button its label and its shortcut key and works out where the label's shortcut character is underlined, in
   the window: the first character that is the key without its modifiers, or its capital, outside the text service's
   codes ^f, ^c, ^l and ^^. underline_x is -1 for no underline: the label is NULL or has no such character, or the key
   is 0 or none of the characters below 256. Does not redraw.
   note: the text service's ^r and its eight digits are not passed over, so the shortcut can be found in them */
void __cdecl gui_button_set_label(winobj *win, gui_button *button, char *label, int key)
{
    int width;
    int height;
    char *c;

    width = win->screen.width;
    height = win->screen.height;
    button->label = label;
    button->key = key;
    key &= ~KEY_MOD_ALT;
    key &= ~KEY_MOD_CTRL;
    button->underline_x = -1;
    if (key != 0 && key < 256 && button->label != NULL) {
        for (c = button->label; *c != '\0'; c++) {
            if (*c == '^') {
                if (c[1] == 'f' && c[2] != '\0' && c[3] != '\0') {
                    c += 3;
                } else if (c[1] == 'c' && c[2] != '\0' && c[3] != '\0' && c[4] != '\0') {
                    c += 4;
                } else if (c[1] == 'l') {
                    c += 1;
                } else if (c[1] == '^') {
                    c += 1;
                }
            } else if (*c == key || *c == (key >= 'a' && key <= 'z' ? key - ('a' - 'A') : key)) {
                break;
            }
        }
        if (*c != '\0') {
            button->underline_x = gui_text->get_width_n(gui_font, button->label, c - button->label);
            button->underline_width = gui_text->get_width_n(gui_font, button->label, c - button->label + 1);
            button->underline_width -= button->underline_x;
            button->underline_x += -gui_text->get_width(gui_font, button->label) / 2 + width / 2;
            button->underline_y = height / 2 + gui_text->get_height(gui_font, button->label) / 2;
            if (button->underline_width < 4) {
                button->underline_x -= (4 - button->underline_width) / 2;
                button->underline_width = 4;
            }
        }
    }
}
