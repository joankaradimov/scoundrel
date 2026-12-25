#include "rs3d_decls.h"

/* gui_custom: INSANE's owner-drawn widget, a window that does nothing itself and hands every message to its
   creator's callback, with the creator's own user pointer. The list dialog (gui_get_list) shows its rows in
   one. */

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

/* Creates a widget that its owner draws and handles: the callback gets every message of the window, with user in
   the place of the window's own user pointer. Stores the window through win where win is not NULL; returns
   winobj_alloc's result, 0 or an error, and stores nothing on an error. */
int __cdecl gui_create_custom(void **win, int type, void *parent, int x, int y, int width, int height, gui_proc callback,
                              void *user, uint flags)
{
    void *handle;
    winobj *window;
    gui_custom *custom;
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
    err = winobj_alloc(&handle, parent, x, y, width, height, gui_custom_proc, NULL, win_flags, NULL,
                       sizeof(gui_custom));
    if (err == 0) {
        window = handle;
        custom = window->widget;
        if (win != NULL) {
            *win = handle;
        }
        custom->callback = callback;
        custom->flags = flags;
        custom->type = (byte)type;
        custom->user = user;
    }
    return err;
}

/* Window procedure of the owner-drawn widget: hands the message to the owner's callback with the widget's user
   pointer and returns its result, or 0 where there is no callback. */
int __cdecl gui_custom_proc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    gui_custom *custom = window->widget;

    return custom->callback != NULL ? custom->callback(win, msg, code, custom->user, p5, p6, p7, p8) : 0;
}
