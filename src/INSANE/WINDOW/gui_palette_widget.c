#include "rs3d_decls.h"

/* gui_palette_widget: INSANE's palette widget, which shows the 256 colours as a grid of 16 by 16 cells,
   colour 0 to 15 down the first column, and lets the user select some of them, up to a number its creator
   sets. A range of the colours can be selected, the others are hatched. It is offered in the GUI=insane
   interface (gui_interface), but nothing in the program creates one. */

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
#define WINOBJ_MSG_LAYOUT 4             /* p6: the rectangle the window is to get */
#endif
#ifndef GUI_MSG_CHOSEN
#define GUI_MSG_CHOSEN 6                /* to the owner's callback: a click, whether or not it changed the selection */
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10           /* to the owner's callback: the widget is drawn */
#endif

/* the draw message's state */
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
#ifndef GUI_STYLE_INSET_FACE
#define GUI_STYLE_INSET_FACE 2          /* the face inside the sunken frame */
#endif
#ifndef GUI_STYLE_SHADOW
#define GUI_STYLE_SHADOW 3              /* a raised frame's bottom and right */
#endif
#ifndef GUI_STYLE_TEXT
#define GUI_STYLE_TEXT 4                /* here the mark of a selected color */
#endif

/* Creates a palette widget, a grid of 16 by 16 colour cells of which count, from the colour first on,
   can be selected, at most max_selected at a time. selected holds one byte for each of the count
   colours, not 0 for a selected one; without it the widget uses bytes of its own. style may be NULL
   for the default one, and win NULL when the window is not wanted. Returns winobj_alloc's result, 0
   on success. */
int __cdecl gui_create_palette(void **win, int type, void *parent, int x, int y, int width, int height,
                               gui_proc callback, void *user, uint flags, byte *style, int first, int count,
                               int max_selected, byte *selected)
{
    int err;
    uint win_flags;
    winobj *window;
    gui_palette_grid *palette;

    win_flags = (parent != NULL ? WINOBJ_IN_PARENT_BITMAP : 0) |
                ((flags & GUI_INSIDE_MARGINS) != 0 ? WINOBJ_INSIDE_MARGINS : 0) |
                ((flags & GUI_SCALE_X) != 0 ? WINOBJ_SCALE_X : 0) |
                ((flags & GUI_SCALE_Y) != 0 ? WINOBJ_SCALE_Y : 0) |
                ((flags & GUI_SCALE_WIDTH) != 0 ? WINOBJ_SCALE_WIDTH : 0) |
                ((flags & GUI_SCALE_HEIGHT) != 0 ? WINOBJ_SCALE_HEIGHT : 0) |
                ((flags & GUI_ADD_WIDTH) != 0 ? WINOBJ_ADD_WIDTH : 0) |
                ((flags & GUI_ADD_HEIGHT) != 0 ? WINOBJ_ADD_HEIGHT : 0) |
                ((flags & GUI_FROM_RIGHT) != 0 ? WINOBJ_FROM_RIGHT : 0) |
                ((flags & GUI_FROM_BOTTOM) != 0 ? WINOBJ_FROM_BOTTOM : 0);
    err = winobj_alloc((void **)&window, parent, x, y, width, height, gui_palette_proc, NULL, win_flags, NULL,
                       sizeof(gui_palette_grid));
    if (err == 0) {
        palette = window->widget;
        if (win != NULL) {
            *win = window;
        }
        palette->callback = callback;
        palette->flags = flags;
        palette->user = user;
        palette->type = (byte)type;
        palette->style = style != NULL ? style : gui_default_style;
        /* note: the widget's own bytes are used from first on, though they are indexed from 0 for the
           colour first */
        palette->selected = selected != NULL ? selected : &palette->own_selected[first];
        palette->first = first;
        palette->count = count;
        palette->max_selected = max_selected;
        x = window->draw.x;
        y = window->draw.y;
        width = window->draw.width;
        height = window->draw.height;
        palette->cell_width = (width - 8) / 16;
        palette->cell_height = (height - 8) / 16;
        palette->grid_x = x + (width - palette->cell_width * 16) / 2;
        palette->grid_y = y + (height - palette->cell_height * 16) / 2;
    }
    return err;
}

/* Window procedure of the palette widget. The widget's callback sees every message first, and one it
   answers with 1 goes no further. WINOBJ_MSG_DRAW draws, and then sends the callback
   GUI_MSG_AFTER_DRAW when the widget has GUI_AFTER_DRAW; GUI_MSG_BUTTON_DOWN is a click;
   WINOBJ_MSG_LAYOUT lays the grid out in the rectangle p6 points to. Returns 2 for these three, else
   the callback's answer, 0 without a callback. */
int __cdecl gui_palette_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_palette_grid *palette = window->widget;
    int result = 0;
    int cb_result;
    bitmap_clip_rect *rect;
    int x;
    int y;
    int width;
    int height;

    if (palette->callback != NULL) {
        cb_result = palette->callback(win, msg, code, palette->user, p5, p6, p7, p8);
        if (cb_result == 1) {
            return cb_result;
        }
        if (cb_result != result) {
            result = cb_result;
        }
    }
    switch (msg) {
    case WINOBJ_MSG_DRAW:
        gui_palette_draw(win, palette, p5, p6);
        if ((palette->flags & GUI_AFTER_DRAW) != 0 && palette->callback != NULL) {
            palette->callback(win, GUI_MSG_AFTER_DRAW, code, palette->user, p5, p6, p7, p8);
        }
        return 2;
    case WINOBJ_MSG_LAYOUT:
        rect = (bitmap_clip_rect *)p6;
        x = rect->x;
        y = rect->y;
        width = rect->width;
        height = rect->height;
        palette->cell_width = (width - 8) / 16 < 1 ? 1 : (width - 8) / 16;
        palette->cell_height = (height - 8) / 16 < 1 ? 1 : (height - 8) / 16;
        palette->grid_x = x + (width - palette->cell_width * 16) / 2;
        palette->grid_y = y + (height - palette->cell_height * 16) / 2;
        return 2;
    case GUI_MSG_BUTTON_DOWN:
        gui_palette_click(win, palette, (int)p5, p6, p7, p8);
        return 2;
    }
    return result;
}

/* Draws the palette widget: its frame, flat with WINOBJ_STATE_FLAT in state, else with a raised edge
   round a sunken field, and the 16 by 16 cells, colour 0 to 15 down the first column and so on. A colour
   that can be selected fills its cell, with two lines at the cell's right edge when it is selected; the
   others' cells are hatched. */
void __cdecl gui_palette_draw(winobj *win, gui_palette_grid *palette, bitmap_clip_rect *clip, uint state)
{
    bitmap *target = win->draw_bitmap;
    int x = win->draw.x;
    int y = win->draw.y;
    int width = win->draw.width;
    int height = win->draw.height;
    uint flat = state & WINOBJ_STATE_FLAT;
    int col;
    int row;
    int index;
    byte pattern[4];

    if (flat != 0) {
        bitmap_draw_bevel_rect(target, clip, x, y, width, height, palette->style[GUI_STYLE_HILITE],
                               palette->style[GUI_STYLE_FACE], palette->style[GUI_STYLE_HILITE]);
        bitmap_draw_bevel_rect(target, clip, x + 2, y + 2, width - 4, height - 4, palette->style[GUI_STYLE_HILITE],
                               palette->style[GUI_STYLE_FACE], palette->style[GUI_STYLE_HILITE]);
    } else {
        bitmap_draw_bevel_rect(target, clip, x, y, width, height, palette->style[GUI_STYLE_HILITE],
                               palette->style[GUI_STYLE_FACE], palette->style[GUI_STYLE_SHADOW]);
        bitmap_draw_bevel_rect(target, clip, x + 2, y + 2, width - 4, height - 4, palette->style[GUI_STYLE_SHADOW],
                               palette->style[GUI_STYLE_INSET_FACE], palette->style[GUI_STYLE_HILITE]);
    }
    index = 0;
    for (col = 0; col < 16; col++) {
        for (row = 0; row < 16; row++) {
            if (index < palette->first || index >= palette->first + palette->count) {
                pattern[0] = pattern[3] = palette->style[GUI_STYLE_FACE];
                /* note: the style's byte at the colour's number, far past the 8 bytes of
                   gui_default_style; the colour itself may have been meant */
                pattern[1] = pattern[2] = palette->style[index];
                bitmap_tile_rect_rows(target, clip, palette->grid_x + col * palette->cell_width + 1,
                                      palette->grid_y + row * palette->cell_height, palette->cell_width - 4,
                                      palette->cell_height - 1, pattern, 2, 2);
            } else {
                bitmap_fill_rect(target, clip, palette->grid_x + col * palette->cell_width + 1,
                                 palette->grid_y + row * palette->cell_height, palette->cell_width - 4,
                                 palette->cell_height - 1, index);
                if (palette->selected[index - palette->first] != 0) {
                    bitmap_fill_column(target, clip, palette->grid_x + (col + 1) * palette->cell_width - 2,
                                       palette->grid_y + row * palette->cell_height, palette->cell_height - 1,
                                       palette->style[GUI_STYLE_TEXT]);
                    bitmap_fill_column(target, clip, palette->grid_x + (col + 1) * palette->cell_width - 1,
                                       palette->grid_y + row * palette->cell_height + 1, palette->cell_height - 3,
                                       palette->style[GUI_STYLE_TEXT]);
                }
            }
            index++;
        }
    }
}

/* Handles a mouse button going down at x, y, in screen coordinates; buttons is the mask of the buttons
   that are down. On a colour that can be selected it toggles that colour or, with button 0x2, selects
   the rest of its column of 16, or clears the column when it could add nothing; no more than
   max_selected colours get selected. Then, for a cell from the colour first on, the widget is drawn
   again and its callback gets GUI_MSG_CHOSEN with the selection bytes and the colour's index in them. A
   widget that allows one colour first loses its selection on every click, wherever it falls, so a second
   click on the selected colour does not turn it off. prev_buttons is not read. */
void __cdecl gui_palette_click(winobj *win, gui_palette_grid *palette, int x, int y, uint buttons, int prev_buttons)
{
    int index = -1;
    int num_selected;
    int i;
    int group_start;
    int any_added;

    x -= win->screen.x - win->draw.x;
    y -= win->screen.y - win->draw.y;
    x = (x - palette->grid_x) / palette->cell_width;
    y = (y - palette->grid_y) / palette->cell_height;
    if (palette->max_selected == 1) {
        memory_fill(palette->selected, 0, palette->count);
    }
    num_selected = 0;
    for (i = 0; i < palette->count; i++) {
        if (palette->selected[i] != 0) {
            num_selected++;
        }
    }
    if (x >= 0 && y >= 0 && x < 16 && y < 16) {
        index = x * 16 + y - palette->first;
        if (index >= 0 && index < palette->count) {
            if ((buttons & 0x2) != 0) {
                group_start = ((index + palette->first) & ~0xf) - palette->first;
                any_added = 0;
                for (i = 0; i < 16; i++) {
                    if (group_start + i >= 0 && group_start + i < palette->count &&
                        palette->selected[group_start + i] == 0 && num_selected < palette->max_selected) {
                        palette->selected[group_start + i] = 1;
                        num_selected++;
                        any_added = 1;
                    }
                }
                if (any_added == 0) {
                    for (i = 0; i < 16; i++) {
                        if (group_start + i >= 0 && group_start + i < palette->count) {
                            palette->selected[group_start + i] = 0;
                        }
                    }
                }
            } else if (palette->selected[index] != 0 || num_selected < palette->max_selected) {
                palette->selected[index] = !palette->selected[index];
            }
        }
    }
    /* note: a cell past the last colour that can be selected gets here too, with an index of count or
       more */
    if (index >= 0) {
        winobj_draw(win, NULL, 0);
        winobj_refresh(win, NULL, 0);
        if (palette->callback != NULL) {
            palette->callback(win, GUI_MSG_CHOSEN, 11, palette->user, palette->selected, index, 0, 0);
        }
    }
}
