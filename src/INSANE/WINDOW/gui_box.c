#include "rs3d_decls.h"

/* gui_box: INSANE's box widget, a frame or a bevelled panel that only decorates: it lies behind the other
   widgets of its window and answers no input. The gui's form dialog (gui_form) draws its boxes with it. */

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
#ifndef WINOBJ_AT_BACK
#define WINOBJ_AT_BACK 0x20000          /* linked in behind its siblings */
#endif

/* the widget's types */
#ifndef GUI_TYPE_BEVEL_BOX
#define GUI_TYPE_BEVEL_BOX 0x6f         /* a filled, bevelled rectangle; any other type is an outline */
#endif

/* the message the widget handles */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0               /* p5: the clip rectangle, p6: the state */
#endif

/* Creates a box widget (gui_services.create_box) behind its siblings; hilite, face and shadow are indexes of style's
   colors. The widget keeps the pointer style, NULL for the default style. callback and user are not used: the box tells
   nobody anything. Stores the window through win unless win is NULL. Returns winobj_alloc's status, 0 for success. */
int __cdecl gui_create_box(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                           void *user, uint flags, void *style, int hilite, int face, int shadow)
{
    int err;
    uint win_flags;
    void *handle;
    winobj *window;
    gui_box *box;

    err = 0;
    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0)
                | WINOBJ_AT_BACK
                | (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                | (flags & GUI_SCALE_WIDTH ? WINOBJ_SCALE_WIDTH : 0)
                | (flags & GUI_SCALE_HEIGHT ? WINOBJ_SCALE_HEIGHT : 0)
                | (flags & GUI_ADD_WIDTH ? WINOBJ_ADD_WIDTH : 0)
                | (flags & GUI_ADD_HEIGHT ? WINOBJ_ADD_HEIGHT : 0)
                | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_box_proc, NULL, win_flags, NULL, sizeof(gui_box));
    if (err == 0) {
        window = handle;
        box = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        box->flags = flags;
        box->type = (byte)type;
        box->style = style != NULL ? style : gui_default_style;
        box->hilite = hilite;
        box->face = face;
        box->shadow = shadow;
    }
    return err;
}

/* The box widget's window procedure: draws a filled, bevelled rectangle for GUI_TYPE_BEVEL_BOX and an outline one pixel
   wide for any other type, whose top and left are in the hilite color and whose bottom and right are in the shadow
   color. Returns 1 for a draw and 0 for any other message, which it ignores. */
int __cdecl gui_box_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_box *box;
    int result;
    bitmap_clip_rect *clip;
    bitmap *dst;
    int x;
    int y;
    int width;
    int height;

    box = window->widget;
    result = 0;
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        clip = p5;
        dst = window->draw_bitmap;
        x = window->draw.x;
        y = window->draw.y;
        width = window->draw.width;
        height = window->draw.height;
        if (box->type == GUI_TYPE_BEVEL_BOX) {
            bitmap_draw_bevel_rect(dst, clip, x, y, width, height, box->style[box->hilite], box->style[box->face],
                                   box->style[box->shadow]);
        } else {
            bitmap_fill_row(dst, clip, x, y, width, box->style[box->hilite]);
            bitmap_fill_row(dst, clip, x, y + height - 1, width, box->style[box->shadow]);
            bitmap_fill_column(dst, clip, x, y, height, box->style[box->hilite]);
            bitmap_fill_column(dst, clip, x + width - 1, y, height, box->style[box->shadow]);
        }
        return 1;
    }
    return result;
}
