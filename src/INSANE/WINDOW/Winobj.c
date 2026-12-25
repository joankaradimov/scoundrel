#include "rs3d_decls.h"

/* winobj.c: the window objects under INSANE's gui, on which every widget is built. The windows form a tree
   under gui_root, each window's children in order from the back to the front. Each one draws into a bitmap:
   its own, one its creator gave it, or the one its parent draws into; gui_root itself has none. winobj_draw
   draws a window into its bitmap and winobj_refresh puts the bitmaps on screen. The module also keeps which
   window is active, with a history of the last 50 to go back to, and which is modal. winobj_free only marks
   a window, unless it is gui_root; winobj_purge destroys it later, once the input has been handed out or a
   menu has closed. */

/* winobj.flags. Bits 0x100 to 0x10000 say how the requested rectangle is meant (winobj_resolve_rect). */
#ifndef WINOBJ_NO_OWN_BITMAP
#define WINOBJ_NO_OWN_BITMAP 0x1        /* the bitmap, if any, is the caller's: winobj_alloc makes none, and
                                           winobj_destroy frees none. note: a resize does not look at this flag,
                                           and frees the caller's bitmap to put a new one in its place */
#endif
#ifndef WINOBJ_IN_PARENT_BITMAP
#define WINOBJ_IN_PARENT_BITMAP 0x2     /* no bitmap of its own: draws into its parent's */
#endif
#ifndef WINOBJ_MODAL
#define WINOBJ_MODAL 0x4                /* once activated, only its tree gets the mouse */
#endif
#ifndef WINOBJ_FLAT
#define WINOBJ_FLAT 0x8                 /* its procedure is told to draw it flat */
#endif
#ifndef WINOBJ_DELETED
#define WINOBJ_DELETED 0x10             /* freed; winobj_purge destroys it */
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
#define WINOBJ_AT_BACK 0x20000          /* linked in behind its siblings, and not brought to the front when activated */
#endif

/* winobj_move's flags */
#ifndef WINOBJ_MOVE_BY
#define WINOBJ_MOVE_BY 0x2              /* x and y are added to the window's place */
#endif

/* the messages this module sends to a window's procedure */
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef WINOBJ_MSG_LAYOUT
#define WINOBJ_MSG_LAYOUT 4
#endif

/* the state bits sent with WINOBJ_MSG_DRAW */
#ifndef WINOBJ_STATE_FLAT
#define WINOBJ_STATE_FLAT 0x2
#endif
#ifndef WINOBJ_STATE_ACTIVE
#define WINOBJ_STATE_ACTIVE 0x4
#endif

/* how many pending rectangles winobj_refresh has room for */
#ifndef WINOBJ_MAX_RECTS
#define WINOBJ_MAX_RECTS 625
#endif
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif

/* Creates a window under parent (under gui_root when parent is NULL) and stores it through win. x, y, width and
   height are resolved against the parent as flags says. Unless flags has WINOBJ_NO_OWN_BITMAP or
   WINOBJ_IN_PARENT_BITMAP, the window gets a cleared bitmap of its own with gui_palette; otherwise it keeps the
   caller's bitmap, which may be NULL. extra_bytes bytes for the widget's record follow the window. Creating
   gui_root itself first shows gui_palette. Returns 0, -1 when there is no memory for the window, or the bitmap
   service's error; *win is set only on 0. */
int __cdecl winobj_alloc(void **win, winobj *parent, int x, int y, int width, int height, winobj_proc callback,
                         void *user, int flags, bitmap *bitmap, int extra_bytes)
{
    winobj *window;
    int err;

    if (win == (void **)&gui_root) {
        video_display->PaletteShow(gui_palette);
    }
    if (parent == NULL) {
        parent = gui_root;
    }
    window = gui_memory->alloc(extra_bytes + sizeof(winobj), "F:\\btm\\INSANE\\source\\WINDOW\\Winobj.c", 60);
    err = window != NULL ? 0 : -1;
    if (err == 0) {
        memory_fill(window, 0, extra_bytes + sizeof(winobj));
        window->requested.x = x;
        window->requested.y = y;
        window->requested.width = width;
        window->requested.height = height;
        if (parent != NULL) {
            winobj_resolve_rect(&x, &y, &width, &height, parent, flags);
        }
        /* note: err says here whether the window needs a bitmap of its own */
        err = (flags & (WINOBJ_NO_OWN_BITMAP | WINOBJ_IN_PARENT_BITMAP)) == 0;
        if (err != 0) {
            err = bitmap_buffers->alloc(&bitmap, width, height, BITMAP_TYPE_INDEXED);
            if (err == 0) {
                bitmap_clear(bitmap, 0);
                bitmap->desc.palette.colors = gui_palette;
            }
        }
        if (err == 0) {
            if (parent != NULL) {
                if (flags & WINOBJ_AT_BACK) {
                    list_insert(window, &parent->children.head, 1);
                } else {
                    list_insert(window, &parent->children.tail, 0);
                }
            }
            list_init(&window->children);
            window->widget = window + 1;
            window->parent = parent;
            window->rect.x = x;
            window->rect.y = y;
            window->rect.width = width;
            window->rect.height = height;
            window->proc = callback;
            window->user = user;
            window->flags = flags;
            window->bitmap = bitmap;
            *win = window;
            winobj_layout(window, 0);
            return 0;
        }
        gui_lecshare->Printf("Cannot allocate Window Object");
        if (window != NULL) {
            gui_memory->free(window, "F:\\btm\\INSANE\\source\\WINDOW\\Winobj.c", 119);
        }
        window = NULL; /* note: nothing reads it */
    }
    return err;
}

/* Marks the window *win for deletion, which winobj_purge carries out, and sets *win to NULL; gui_root is destroyed
   at once. Nothing happens when win or *win is NULL. */
void __cdecl winobj_free(void **win)
{
    winobj **window = (winobj **)win;

    if (window == NULL || *window == NULL) {
        return;
    }
    gui_purge_pending++;
    (*window)->flags |= WINOBJ_DELETED;
    if (*win == gui_root) {
        winobj_destroy(win);
    }
    *win = NULL;
}

/* Destroys the windows marked for deletion, when winobj_free has marked any since the last time. */
void __cdecl winobj_purge(void)
{
    if (gui_purge_pending != 0 && gui_root != NULL) {
        gui_purge_pending = 0;
        while (winobj_purge_one(gui_root) != 0) {
        }
    }
}

/* Destroys the first window marked for deletion that it finds in the tree of win, win itself first, and returns 1;
   returns 0 when there is none. */
int __cdecl winobj_purge_one(void *win)
{
    winobj *window = win;
    winobj *child;

    if (win == NULL) {
        return 0;
    }
    if (window->flags & WINOBJ_DELETED) {
        winobj_destroy(&win);
        return 1;
    }
    for (child = window->children.tail.prev; &child->link != &window->children.head; child = child->link.prev) {
        if (winobj_purge_one(child) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Destroys the window *win and its children and sets *win to NULL: takes it out of the activation history, clears
   gui_modal where it is that window, activates the latest other window of the history where it is the active one
   (with no other there, gui_active keeps pointing at it), unlinks it, and frees its memory. Where the bitmap is its
   own, that is freed too and the screen is refreshed at the window's x, y, which are relative to its parent. *win
   must not be NULL. */
void __cdecl winobj_destroy(void **win)
{
    winobj **window = (winobj **)win;
    void *child;
    int at;

    for (at = 0; at < 50; at++) {
        if (gui_active_history[at] == *win) {
            gui_active_history[at] = NULL;
        }
    }
    if (gui_modal == *win) {
        gui_modal = NULL;
    }
    if (gui_active == *win) {
        winobj_activate(NULL);
    }
    while ((*window)->children.tail.prev != &(*window)->children.head) {
        child = (*window)->children.tail.prev;
        winobj_destroy(&child);
    }
    if ((*window)->parent != NULL) {
        list_remove(*window);
    }
    if (((*window)->flags & (WINOBJ_NO_OWN_BITMAP | WINOBJ_IN_PARENT_BITMAP)) == 0) {
        bitmap_buffers->free(&(*window)->bitmap);
        winobj_refresh(NULL, &(*window)->rect, 0);
    }
    if (*window != NULL) {
        gui_memory->free(*window, "F:\\btm\\INSANE\\source\\WINDOW\\Winobj.c", 244);
    }
    *window = NULL;
}

/* Turns a rectangle requested relative to win (gui_root when NULL) into pixels, in place, as the WINOBJ_SCALE_*,
   WINOBJ_ADD_*, WINOBJ_FROM_* and WINOBJ_INSIDE_MARGINS bits of flags say. The result is still relative to win.
   Nothing happens when there is no window. */
void __cdecl winobj_resolve_rect(int *x, int *y, int *width, int *height, winobj *win, uint flags)
{
    int win_width;
    int win_height;

    if (win == NULL) {
        win = gui_root;
    }
    if (win == NULL) {
        return;
    }
    win_width = win->rect.width;
    win_height = win->rect.height;
    if (flags & WINOBJ_INSIDE_MARGINS) {
        win_width -= win->margin_left + win->margin_right;
        win_height -= win->margin_top + win->margin_bottom;
    }
    if (flags & WINOBJ_SCALE_WIDTH) {
        *width = win_width * *width / 1000;
    }
    if (flags & WINOBJ_SCALE_HEIGHT) {
        *height = win_height * *height / 1000;
    }
    if (flags & WINOBJ_SCALE_X) {
        *x = win_width * *x / 1000;
    }
    if (flags & WINOBJ_SCALE_Y) {
        *y = win_height * *y / 1000;
    }
    if (flags & WINOBJ_ADD_WIDTH) {
        *width += win_width;
    }
    if (flags & WINOBJ_ADD_HEIGHT) {
        *height += win_height;
    }
    if (flags & WINOBJ_FROM_RIGHT) {
        *x += win_width - *width;
    }
    if (flags & WINOBJ_FROM_BOTTOM) {
        *y += win_height - *height;
    }
    if (flags & WINOBJ_INSIDE_MARGINS) {
        *x += win->margin_left;
        *y += win->margin_top;
    }
}

/* Sets the window's four margins and lays it out again. */
void __cdecl winobj_set_margins(void *win, int top, int bottom, int left, int right)
{
    winobj *window = win;

    window->margin_top = top;
    window->margin_bottom = bottom;
    window->margin_left = left;
    window->margin_right = right;
    winobj_layout(window, 0);
}

/* Draws the window win (gui_root when NULL) and its children into their bitmaps; winobj_refresh puts them on
   screen. rect, in the coordinates of the bitmap win draws into, limits the drawing; NULL draws everything. flags
   is added to the state bits each window's procedure gets. */
void __cdecl winobj_draw(void *win, bitmap_clip_rect *rect, int flags)
{
    winobj *window = win;
    bitmap_clip_rect draw_rect;

    if (window == NULL) {
        window = gui_root;
    }
    if (window == NULL) {
        return;
    }
    if (rect != NULL) {
        draw_rect = *rect;
        /* from the bitmap to the screen; winobj_draw_tree turns it into each window's own bitmap */
        draw_rect.x += window->screen.x - window->draw.x;
        draw_rect.y += window->screen.y - window->draw.y;
        rect = &draw_rect;
    }
    winobj_draw_tree(window, rect, flags);
}

/* Draws the window win and then its children, from the back to the front. The clip rectangle is the bitmap's, cut
   to rect (in screen coordinates, moved into the bitmap; NULL for no limit), to the window's own rectangle and,
   with WINOBJ_INSIDE_MARGINS, to the parent's inside its margins. The window's procedure gets it with the draw
   message, unless nothing is left of it. A window marked for deletion is skipped with its children. */
void __cdecl winobj_draw_tree(winobj *win, bitmap_clip_rect *rect, int flags)
{
    winobj *child;
    bitmap_clip_rect clip;
    bitmap_clip_rect draw_rect;

    if (win->flags & WINOBJ_DELETED) {
        return;
    }
    if (win->draw_bitmap != NULL) {
        clip.x = 0;
        clip.y = 0;
        clip.width = win->draw_bitmap->width;
        clip.height = win->draw_bitmap->height;
        if (rect != NULL) {
            draw_rect = *rect;
            draw_rect.x += win->draw.x - win->screen.x;
            draw_rect.y += win->draw.y - win->screen.y;
            if (rect_intersect(&clip, &clip, &draw_rect) != 0) {
                goto draw_children;
            }
        }
        if (rect_intersect(&clip, &clip, &win->draw) != 0) {
            goto draw_children;
        }
        if (win->parent != NULL && (win->flags & WINOBJ_INSIDE_MARGINS)
            && rect_intersect(&clip, &clip, &win->parent->inner_draw) != 0) {
            goto draw_children;
        }
        if (win->proc != NULL) {
            win->proc(win, WINOBJ_MSG_DRAW, 0, win->user, &clip,
                      (win->flags & WINOBJ_FLAT ? WINOBJ_STATE_FLAT : 0)
                          | (gui_active == win ? WINOBJ_STATE_ACTIVE : 0) | flags,
                      0, 0);
        }
    }
draw_children:
    for (child = win->children.head.next; &child->link != &win->children.tail; child = child->link.next) {
        winobj_draw_tree(child, rect, flags);
    }
}

/* Puts the window win (gui_root when NULL) and its children on screen from their bitmaps, as far as they lie in
   rect (screen coordinates; NULL for the whole window). A window that draws into its parent's bitmap is refreshed
   through the nearest ancestor that does not. flags is only passed down. Nothing happens when there is no gui_root
   or rect misses the window. */
void __cdecl winobj_refresh(void *win, bitmap_clip_rect *rect, int flags)
{
    winobj *window = win;
    bitmap_clip_rect rects[WINOBJ_MAX_RECTS];
    uint count = 1;

    if (gui_root == NULL) {
        return;
    }
    if (window == NULL) {
        window = gui_root;
    }
    if (rect == NULL) {
        rects[0] = window->screen;
    } else if (rect_intersect(&rects[0], rect, &window->screen) != 0) {
        return;
    }
    while (window->parent != NULL && (window->flags & WINOBJ_IN_PARENT_BITMAP)) {
        window = window->parent;
    }
    winobj_refresh_tree(window, window, rects, &count, flags);
}

/* Puts win's tree on screen from the front to the back: the children first, then win, unless it has no bitmap or
   draws into its parent's. The parts of the *count pending rectangles inside win are blitted, only when win is top,
   and each rectangle is replaced by the up to four strips of it around win, so that what lies behind is not drawn
   over it. winobj_refresh starts with win as top and each child is passed as its own top, so top is always win.
   rects has room for WINOBJ_MAX_RECTS; while four places or fewer are left a rectangle is dropped without its
   strips. A window marked for deletion is skipped with its children. */
void __cdecl winobj_refresh_tree(void *win, void *top, bitmap_clip_rect *rects, uint *count, int flags)
{
    winobj *window = win;
    winobj *child;
    uint rects_left;
    int at;
    bitmap_clip_rect blit_rect;
    int size;

    if (*count == 0) {
        return;
    }
    if (window->flags & WINOBJ_DELETED) {
        return;
    }
    for (child = window->children.tail.prev; &child->link != &window->children.head; child = child->link.prev) {
        winobj_refresh_tree(child, top == window ? child : top, rects, count, flags);
    }
    if (window->bitmap == NULL || (window->flags & WINOBJ_IN_PARENT_BITMAP)) {
        return;
    }
    if (window == top) {
        for (at = 0; at < (int)*count; at++) {
            if (rect_intersect(&blit_rect, &rects[at], &window->screen) == 0) {
                video_display->Blit(window->bitmap, window->screen.x - window->draw.x,
                                    window->screen.y - window->draw.y, &blit_rect);
            }
        }
    }
    for (rects_left = *count; rects_left != 0; rects_left--, (*count)--) {
        if (*count < WINOBJ_MAX_RECTS - 4) {
            /* the strip above the window */
            size = window->screen.y - rects[0].y;
            if (size > 0) {
                rects[*count] = rects[0];
                rects[*count].height = size;
                if (rect_intersect(&rects[*count], &rects[*count], &rects[0]) == 0) {
                    (*count)++;
                }
            }
            /* the strip below it */
            size = rects[0].y + rects[0].height - window->screen.y - window->screen.height;
            if (size > 0) {
                rects[*count] = rects[0];
                rects[*count].y = window->screen.y + window->screen.height;
                rects[*count].height = size;
                if (rect_intersect(&rects[*count], &rects[*count], &rects[0]) == 0) {
                    (*count)++;
                }
            }
            /* the part to its left, as high as the window */
            size = window->screen.x - rects[0].x;
            if (size > 0) {
                rects[*count] = window->screen;
                rects[*count].x = rects[0].x;
                rects[*count].width = size;
                if (rect_intersect(&rects[*count], &rects[*count], &rects[0]) == 0) {
                    (*count)++;
                }
            }
            /* and the part to its right */
            size = rects[0].x + rects[0].width - window->screen.x - window->screen.width;
            if (size > 0) {
                rects[*count] = window->screen;
                rects[*count].x = window->screen.x + window->screen.width;
                rects[*count].width = size;
                if (rect_intersect(&rects[*count], &rects[*count], &rects[0]) == 0) {
                    (*count)++;
                }
            }
        }
        memmove(rects, rects + 1, (*count - 1) * sizeof(bitmap_clip_rect));
    }
}

/* Returns the active window, or NULL. */
void *__cdecl winobj_get_active(void)
{
    return gui_active;
}

/* Makes win the active window: enters it in the activation history, makes it the modal window where it has
   WINOBJ_MODAL, brings it to the front of its siblings (not with WINOBJ_AT_BACK), and draws and refreshes it and the
   window that was active. For a window that is active already only the first two are done: it is neither brought to
   the front nor drawn. NULL activates the latest other window of the history. Returns 0, or -1 when the
   history has no other window; the active window then stays as it is. */
int __cdecl winobj_activate(void *win)
{
    winobj *window;
    winobj *previous;
    bitmap_clip_rect refresh_rect;
    int tried;
    int history_at;

    if (win == NULL) {
        history_at = gui_active_history_pos;
        for (tried = 1; tried < 50; tried++) {
            history_at--;
            if (history_at < 0) {
                history_at = 49;
            }
            if (gui_active_history[history_at] != NULL && gui_active_history[history_at] != gui_active) {
                win = gui_active_history[history_at];
                gui_active_history[gui_active_history_pos] = win;
                gui_active_history_pos++;
                if (gui_active_history_pos >= 50) {
                    gui_active_history_pos = 0;
                }
                break;
            }
        }
    } else {
        gui_active_history[gui_active_history_pos] = win;
        gui_active_history_pos++;
        if (gui_active_history_pos >= 50) {
            gui_active_history_pos = 0;
        }
    }
    if (win == NULL) {
        return -1;
    }
    window = win;
    if (window->flags & WINOBJ_MODAL) {
        gui_modal = window;
    }
    if (window == gui_active) {
        return 0;
    }
    if (window != NULL && window->parent != NULL && (window->flags & WINOBJ_AT_BACK) == 0) {
        list_remove(window);
        list_insert(window, &window->parent->children.tail, 0);
    }
    previous = gui_active;
    gui_active = window;
    if (previous != NULL) {
        winobj_draw(previous, NULL, 0);
    }
    if (gui_active != NULL) {
        winobj_draw(gui_active, NULL, 0);
    }
    if (previous != NULL && gui_active != NULL) {
        rect_union(&refresh_rect, &gui_active->screen, &previous->screen);
        winobj_refresh(NULL, &refresh_rect, 0);
    } else if (gui_active != NULL) {
        winobj_refresh(NULL, &gui_active->screen, 0);
    } else if (previous != NULL) {
        winobj_refresh(NULL, &previous->screen, 0);
    }
    return 0;
}

/* Moves the window to x, y in its parent, or by x, y with WINOBJ_MOVE_BY, and refreshes the smallest rectangle
   around its old and its new place. With flag 1 alone the window's place on screen less its place in its bitmap is
   added to x and y. */
void __cdecl winobj_move(void *win, int x, int y, uint flags)
{
    winobj *window = win;
    bitmap_clip_rect area;

    area = window->screen;
    if (flags & WINOBJ_MOVE_BY) {
        window->rect.x += x;
        window->rect.y += y;
    } else if (flags & 0x1) {
        window->rect.x = x + window->screen.x - window->draw.x;
        window->rect.y = y + window->screen.y - window->draw.y;
    } else {
        window->rect.x = x;
        window->rect.y = y;
    }
    winobj_layout(window, 0);
    rect_union(&area, &area, &window->screen);
    winobj_refresh(NULL, &area, 0);
}

/* Gives the window a new size, lays it and its children out, draws it, and refreshes the smallest rectangle around
   its old and its new place. The last parameter is not used. */
void __cdecl winobj_resize(void *win, int width, int height, int unused)
{
    winobj *window = win;
    bitmap_clip_rect area;

    area = window->screen;
    window->rect.width = width;
    window->rect.height = height;
    winobj_layout(window, 1);
    winobj_draw(window, NULL, 0);
    rect_union(&area, &area, &window->screen);
    winobj_refresh(NULL, &area, 0);
}

/* Works out the window's bitmap to draw into, its rectangles in that bitmap and on screen, and both inside its
   margins, from its place and size and its ancestors', then lays out its children. With resize a window that has a
   bitmap gets a new one of its present size first, and the old one is freed, the caller's too (it stays when there
   is no new one). Nothing happens when win is NULL. */
void __cdecl winobj_layout(winobj *win, int resize)
{
    winobj *parent;
    bitmap *new_bitmap;

    if (win == NULL) {
        return;
    }
    if (resize != 0 && win->bitmap != NULL
        && bitmap_buffers->alloc(&new_bitmap, win->rect.width, win->rect.height, BITMAP_TYPE_INDEXED) == 0) {
        new_bitmap->desc.palette.colors = gui_palette;
        bitmap_buffers->free(&win->bitmap);
        win->bitmap = new_bitmap;
    }
    win->draw.x = 0;
    win->draw.y = 0;
    win->draw.width = win->rect.width;
    win->draw.height = win->rect.height;
    win->screen.x = 0;
    win->screen.y = 0;
    win->screen.width = win->rect.width;
    win->screen.height = win->rect.height;
    /* up to the window whose bitmap it draws into, itself or an ancestor */
    parent = win;
    while (parent != NULL && (parent->flags & WINOBJ_IN_PARENT_BITMAP)) {
        win->draw.x += parent->rect.x;
        win->draw.y += parent->rect.y;
        win->screen.x += parent->rect.x;
        win->screen.y += parent->rect.y;
        parent = parent->parent;
    }
    win->draw_bitmap = parent != NULL ? parent->bitmap : NULL;
    while (parent != NULL) {
        win->screen.x += parent->rect.x;
        win->screen.y += parent->rect.y;
        parent = parent->parent;
    }
    win->inner_screen.x = win->screen.x + win->margin_left;
    win->inner_screen.y = win->screen.y + win->margin_top;
    win->inner_screen.width = win->screen.width - win->margin_left - win->margin_right;
    win->inner_screen.height = win->screen.height - win->margin_top - win->margin_bottom;
    win->inner_draw.x = win->draw.x + win->margin_left;
    win->inner_draw.y = win->draw.y + win->margin_top;
    win->inner_draw.width = win->draw.width - win->margin_left - win->margin_right;
    win->inner_draw.height = win->draw.height - win->margin_top - win->margin_bottom;
    winobj_layout_children(win, resize);
}

/* Lays out the children of win, and theirs, from win's own rectangles. With resize each child's requested
   rectangle is resolved anew, at least 2 by 2 pixels, and offered to its procedure with the layout message: unless
   that returns 1 it becomes the child's place and size. A child with a bitmap whose size changed gets a new one.
   Nothing happens when win is NULL or marked for deletion. */
void __cdecl winobj_layout_children(winobj *win, int resize)
{
    winobj *node;
    winobj *child;
    bitmap_clip_rect rect;
    int old_width;
    int old_height;
    bitmap *new_bitmap;
    int proc_result;

    if (win == NULL) {
        return;
    }
    if (win->flags & WINOBJ_DELETED) {
        return;
    }
    for (node = win->children.tail.prev; &node->link != &win->children.head; node = node->link.prev) {
        child = node;
        if (resize != 0 && child->parent != NULL) {
            old_width = child->rect.width;
            old_height = child->rect.height;
            rect = child->requested;
            winobj_resolve_rect(&rect.x, &rect.y, &rect.width, &rect.height, child->parent, child->flags);
            if (rect.width < 2) {
                rect.width = 2;
            }
            if (rect.height < 2) {
                rect.height = 2;
            }
            if (child->proc != NULL) {
                proc_result = child->proc(child, WINOBJ_MSG_LAYOUT, 0, child->user, &child->rect, (int)&rect,
                                          (int)child->parent, (int)&child->parent->rect);
            } else {
                proc_result = 0;
            }
            if (proc_result != 1) {
                child->rect = rect;
            }
            if (child->bitmap != NULL && (child->rect.width != old_width || child->rect.height != old_height)
                && bitmap_buffers->alloc(&new_bitmap, child->rect.width, child->rect.height, BITMAP_TYPE_INDEXED) == 0) {
                new_bitmap->desc.palette.colors = gui_palette;
                bitmap_buffers->free(&child->bitmap);
                child->bitmap = new_bitmap;
            }
        }
        child->screen = child->rect;
        child->draw = child->screen;
        child->screen.x += win->screen.x;
        child->screen.y += win->screen.y;
        if (child->flags & WINOBJ_IN_PARENT_BITMAP) {
            child->draw_bitmap = win->draw_bitmap;
            child->draw.x += win->draw.x;
            child->draw.y += win->draw.y;
        } else {
            child->draw_bitmap = child->bitmap;
            child->draw.x = 0;
            child->draw.y = 0;
        }
        child->inner_screen.x = child->screen.x + child->margin_left;
        child->inner_screen.y = child->screen.y + child->margin_top;
        child->inner_screen.width = child->screen.width - child->margin_left - child->margin_right;
        child->inner_screen.height = child->screen.height - child->margin_top - child->margin_bottom;
        child->inner_draw.x = child->draw.x + child->margin_left;
        child->inner_draw.y = child->draw.y + child->margin_top;
        child->inner_draw.width = child->draw.width - child->margin_left - child->margin_right;
        child->inner_draw.height = child->draw.height - child->margin_top - child->margin_bottom;
        winobj_layout_children(child, resize);
    }
}
