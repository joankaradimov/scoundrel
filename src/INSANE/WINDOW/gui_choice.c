#include "rs3d_decls.h"

/* gui_choice: INSANE's choice widget, a label over a column of rows, each a small box and one of the
   choices; one row is selected, by a click on its box. The gui's form and value dialogs (gui_form,
   gui_get_values) use it. */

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

/* the widget's own flags */
#ifndef GUI_CHOICE_NO_FRAME
#define GUI_CHOICE_NO_FRAME 0x2         /* neither the widget's frame nor the one round the rows */
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10             /* the owner's callback gets GUI_MSG_AFTER_DRAW */
#endif

/* messages to a widget's procedure and to its owner's callback */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0               /* p5: the clip rectangle, p6: the state */
#endif
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1           /* a mouse button went down; p5, p6: the pointer, p7: the buttons */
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

#ifndef GUI_SET_CHOICE
#define GUI_SET_CHOICE 0x15             /* GUI_MSG_SET's code: p5 is the selected row, p6 the number of rows */
#endif
#ifndef GUI_ACTION_CHOICE
#define GUI_ACTION_CHOICE 4             /* GUI_MSG_ACTION's code: p5 is the row now selected */
#endif

/* indexes of a style's colors */
#ifndef GUI_STYLE_HILITE
#define GUI_STYLE_HILITE 0              /* a raised frame's top and left */
#endif
#ifndef GUI_STYLE_FACE
#define GUI_STYLE_FACE 1
#endif
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2          /* the face inside the choice widget's sunken frame */
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3              /* a raised frame's bottom and right */
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Creates a choice widget (gui_services.create_choice): a label over count rows, one for each string of choices, with
   value, clamped to the rows, selected. The rows share the height that the label leaves, so count must not be 0. The
   widget keeps the pointers label, choices and style (NULL for the default style), not copies. callback, unless NULL,
   sees every message first. key and keys, a key for each row, are stored and not read in this module. Stores the window
   through win unless win is NULL. Returns winobj_alloc's status, 0 for success. */
int __cdecl gui_create_choice(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                              void *user, uint flags, void *style, char *label, int key, char **choices, int count,
                              int *keys, int value)
{
    int err;
    uint win_flags;
    void *handle;
    winobj *window;
    gui_choice *choice;

    err = 0;
    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0)
                | (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                | (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0)
                | (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0)
                | (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0)
                | (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0)
                | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_choice_proc, NULL, win_flags, NULL,
                       sizeof(gui_choice));
    if (err == 0) {
        window = handle;
        choice = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        choice->callback = callback;
        choice->flags = flags;
        choice->user = user;
        choice->type = (byte)type;
        choice->style = style != NULL ? style : gui_default_style;
        choice->label = label;
        choice->keys = keys;
        choice->key = key;
        choice->choices = choices;
        choice->selected = value > count - 1 ? count - 1 : value < 0 ? 0 : value;
        choice->count = count;
        width = window->draw.width;
        height = window->draw.height;
        choice->label_height = 0;
        if (label != NULL) {
            choice->label_height = gui_text->get_height(gui_font, choice->label);
        }
        choice->top_height = choice->label_height > GUI_UNIT ? choice->label_height : GUI_UNIT;

        choice->row_height = (height - choice->top_height - 10) / choice->count;
        choice->box.x = 5;
        choice->box.y = choice->top_height + 5;
        choice->box.height = choice->row_height - 1;
        choice->box.width = choice->box.height;
        choice->frame.x = 2;
        choice->frame.y = choice->top_height + 3;
        choice->frame.height = choice->row_height * choice->count + 3;
        choice->frame.width = width - 4;
    }
    return err;
}

/* The choice widget's window procedure. The owner's callback sees each message first, and 1 from it ends the matter.
   Draws the widget, passes a mouse click on, fits the rows to a new size, and takes a new selection and number of rows
   (GUI_SET_CHOICE) as they are, without fitting the rows to the new number, then redraws. Returns 2 for a draw and a
   click, 1 for any GUI_MSG_SET, and otherwise what the callback returned, or 0. */
int __cdecl gui_choice_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_choice *choice;
    int result;
    int callback_result;
    bitmap_clip_rect *rect;
    int width;
    int height;

    choice = window->widget;
    result = 0;
    if (choice->callback != NULL) {
        callback_result = choice->callback(win, msg, code, choice->user, p5, p6, p7, p8);
        if (callback_result == 1) {
            return callback_result;
        }
        if (callback_result != result) {
            result = callback_result;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_choice_draw(window, choice, p5, p6);
        if ((choice->flags & GUI_AFTER_DRAW) && choice->callback != NULL) {
            choice->callback(win, GUI_MSG_AFTER_DRAW, code, choice->user, p5, p6, p7, p8);
        }
        return 2;
    case WINOBJ_MSG_LAYOUT:
        rect = (bitmap_clip_rect *)p6;
        width = rect->width;
        height = rect->height;
        choice->row_height = (height - choice->top_height - 10) / choice->count;
        choice->box.x = 5;
        choice->box.y = choice->top_height + 5;
        choice->box.height = choice->row_height - 1;
        choice->box.width = choice->box.height;
        choice->frame.x = 2;
        choice->frame.y = choice->top_height + 3;
        choice->frame.height = choice->row_height * choice->count + 3;
        choice->frame.width = width - 4;
        break;
    case GUI_MSG_BUTTON_DOWN:
        gui_choice_click(window, choice, (int)p5, p6, p7, p8);
        return 2;
    case GUI_MSG_SET:
        switch (code) {
        case GUI_SET_CHOICE:
            choice->selected = (int)p5;
            choice->count = p6;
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

/* Draws the choice widget into its window's bitmap, inside clip: the two frames unless GUI_CHOICE_NO_FRAME, for each
   row its box, the selected one's filled in the shadow color, and its text, and last the label. state is not read. */
void __cdecl gui_choice_draw(winobj *win, gui_choice *choice, bitmap_clip_rect *clip, uint state)
{
    bitmap *dst;
    int x;
    int y;
    int width;
    int height;
    int inset;
    int i;

    dst = win->draw_bitmap;
    x = win->draw.x;
    y = win->draw.y;
    width = win->draw.width;
    height = win->draw.height;
    inset = choice->box.width > 12 && choice->box.height > 12 ? 2
            : choice->box.width > 8 && choice->box.height > 8 ? 1
                                                              : 0;
    if (!(choice->flags & GUI_CHOICE_NO_FRAME)) {
        bitmap_draw_bevel_rect(dst, clip, x, y, width, height, choice->style[GUI_STYLE_HILITE],
                               choice->style[GUI_STYLE_FACE], choice->style[GUI_STYLE_SHADOW]);
        bitmap_draw_bevel_rect(dst, clip, x + choice->frame.x, y + choice->frame.y, choice->frame.width,
                               choice->frame.height, choice->style[GUI_STYLE_SHADOW],
                               choice->style[GUI_STYLE_INSET_FACE], choice->style[GUI_STYLE_HILITE]);
    }
    for (i = 0; i < choice->count; i++) {
        bitmap_draw_bevel_rect(dst, clip, x + choice->box.x + inset, y + choice->box.y + inset + choice->row_height * i,
                               choice->box.width - inset - inset, choice->box.height - inset - inset,
                               choice->style[GUI_STYLE_HILITE], choice->style[GUI_STYLE_FACE],
                               choice->style[GUI_STYLE_SHADOW]);
        bitmap_draw_bevel_rect(dst, clip, x + choice->box.x + inset + inset,
                               y + choice->box.y + inset + inset + choice->row_height * i,
                               choice->box.width - inset - inset - inset - inset,
                               choice->box.height - inset - inset - inset - inset, choice->style[GUI_STYLE_SHADOW],
                               choice->style[choice->selected == i ? GUI_STYLE_SHADOW : GUI_STYLE_FACE],
                               choice->style[GUI_STYLE_HILITE]);
        gui_text->draw(gui_font, dst, clip, x + choice->box.x + choice->box.width + 4,
                       y + choice->box.y + choice->box.height / 2 + choice->row_height * i - gui_char_height / 2,
                       choice->style[GUI_STYLE_TEXT],
                       choice->style[choice->flags & GUI_CHOICE_NO_FRAME ? GUI_STYLE_FACE : GUI_STYLE_INSET_FACE], 0,
                       NULL, choice->choices[i]);
    }
    gui_text->draw(gui_font, dst, clip, x + 5, y + (choice->top_height - choice->label_height) / 2 + 2,
                   choice->style[GUI_STYLE_TEXT], choice->style[GUI_STYLE_FACE], 0, NULL, choice->label);
}

/* Selects the row whose box holds the point (x, y), in screen coordinates, redraws the widget and tells the owner's
   callback (GUI_ACTION_CHOICE), also where the row was selected already. A click beside the boxes, on a row's text too,
   does nothing. */
void __cdecl gui_choice_click(winobj *win, gui_choice *choice, int x, int y, int buttons, int unused)
{
    int i;

    x -= win->screen.x;
    y -= win->screen.y;
    for (i = 0; i < choice->count; i++) {
        if (x >= choice->box.x && x < choice->box.x + choice->box.width && y - i * choice->row_height >= choice->box.y
            && y - i * choice->row_height < choice->box.y + choice->box.height) {
            choice->selected = i;
            winobj_draw(win, NULL, 0);
            winobj_refresh(win, NULL, 0);
            if (choice->callback != NULL) {
                choice->callback(win, GUI_MSG_ACTION, GUI_ACTION_CHOICE, choice->user, (void *)choice->selected, 0, 0,
                                 0);
            }
            break;
        }
    }
}
