#include "rs3d_decls.h"

/* gui_label: INSANE's label widget, a text that only shows, on one line or wrapped to a width. It takes its
   size from the text unless it is wrapped, and it is placed by its left edge, its middle or its right edge.
   The gui's dialogs use it (gui_form, gui_get_values, gui_request). */

/* a widget's flags that say how its rectangle is meant: each becomes the window's flag of the same meaning */
#ifndef GUI_SCALE_X
#define GUI_SCALE_X 0x40
#endif
#ifndef GUI_SCALE_Y
#define GUI_SCALE_Y 0x80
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
#ifndef WINOBJ_FROM_RIGHT
#define WINOBJ_FROM_RIGHT 0x4000        /* x counts from where the window touches the parent's right edge */
#endif
#ifndef WINOBJ_FROM_BOTTOM
#define WINOBJ_FROM_BOTTOM 0x8000       /* y counts from where the window touches the parent's bottom edge */
#endif
#ifndef WINOBJ_INSIDE_MARGINS
#define WINOBJ_INSIDE_MARGINS 0x10000   /* placed in, and clipped to, the parent's rectangle inside its margins */
#endif

/* the label's alignment, which the text service gets as its flags */
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif
#ifndef TEXT_WORD_WRAP
#define TEXT_WORD_WRAP 0x4              /* the caller gives the size, and the text is wrapped in it */
#endif

/* the messages the widget handles */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0               /* p5: the clip rectangle, p6: the state */
#endif
#ifndef WINOBJ_MSG_LAYOUT
#define WINOBJ_MSG_LAYOUT 4             /* p5: the window's rectangle, p6: the one it is to get, p7: its parent */
#endif

/* Creates a label widget (gui_services.create_label). Unless align has TEXT_WORD_WRAP, width and height are ignored and
   the text is measured. x is the text's left edge, or its middle or right edge as align says. color and back_color are
   indexes of style's colors. The widget keeps the pointers label and style (NULL for the default style), not copies.
   type is stored and not read in this module; callback and user are not used. Stores the window through win unless win
   is NULL. Returns winobj_alloc's status, 0 for success. */
int __cdecl gui_create_label(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                             void *user, uint flags, void *style, char *label, int color, int back_color, uint align)
{
    int err;
    uint win_flags;
    int requested_x;
    int requested_y;
    void *handle;
    winobj *window;
    gui_label *widget;

    err = 0;
    win_flags = parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0;
    requested_x = x;
    requested_y = y;
    if (!(align & TEXT_WORD_WRAP)) {
        width = gui_text->get_width(gui_font, label);
        height = gui_text->get_height(gui_font, label);
    }
    winobj_resolve_rect(&x, &y, &width, &height, parent,
                        (flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                            | (flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                            | (flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                            | (flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                            | (flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0));
    if (align & TEXT_ALIGN_CENTER) {
        x -= width / 2;
    } else if (align & TEXT_ALIGN_RIGHT) {
        x -= width;
    }
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_label_proc, NULL, win_flags, NULL, sizeof(gui_label));
    if (err == 0) {
        window = handle;
        widget = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        widget->flags = flags;
        widget->type = (byte)type;
        widget->style = style != NULL ? style : gui_default_style;
        widget->label = label;
        widget->color = color;
        widget->back_color = back_color;
        widget->align = align;
        widget->x = requested_x;
        widget->y = requested_y;
    }
    return err;
}

/* The label widget's window procedure. Draws the text; on a layout it works the window's place out again from the x and
   y the label was created with, at the size the window has, and writes it into the window's rectangle itself. Returns 1
   for both, which keeps winobj_layout_children from storing its own rectangle, and 0 for any other message. */
int __cdecl gui_label_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_label *label;
    int result;
    bitmap_clip_rect *clip;
    bitmap *dst;
    int x;
    int y;
    int width;
    bitmap_clip_rect *rect;
    winobj *parent;

    label = window->widget;
    result = 0;
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        clip = p5;
        dst = window->draw_bitmap;
        x = window->draw.x;
        y = window->draw.y;
        width = window->draw.width;
        if (label->align & TEXT_ALIGN_CENTER) {
            x += width / 2;
        } else if (label->align & TEXT_ALIGN_RIGHT) {
            x += width;
        }
        gui_text->draw(gui_font, dst, clip, x, y, label->style[label->color], label->style[label->back_color],
                       label->align, clip, label->label);
        return 1;
    case WINOBJ_MSG_LAYOUT:
        rect = p5;
        parent = (winobj *)p7;
        rect->x = label->x;
        rect->y = label->y;
        winobj_resolve_rect(&rect->x, &rect->y, &rect->width, &rect->height, parent,
                            (label->flags & GUI_INSIDE_MARGINS ? WINOBJ_INSIDE_MARGINS : 0)
                                | (label->flags & GUI_SCALE_X ? WINOBJ_SCALE_X : 0)
                                | (label->flags & GUI_SCALE_Y ? WINOBJ_SCALE_Y : 0)
                                | (label->flags & GUI_FROM_RIGHT ? WINOBJ_FROM_RIGHT : 0)
                                | (label->flags & GUI_FROM_BOTTOM ? WINOBJ_FROM_BOTTOM : 0));
        if (label->align & TEXT_ALIGN_CENTER) {
            rect->x -= rect->width / 2;
        } else if (label->align & TEXT_ALIGN_RIGHT) {
            rect->x -= rect->width;
        }
        return 1;
    }
    return result;
}
