#include "rs3d_decls.h"

/* window.c: the root of INSANE's window system, a LecShare module that offers the windows of winobj.c, the
   widgets and the ready-made dialogs as one service. It keeps the root window, the font with its character
   size and the last state of the mouse, and hands input to the windows: the mouse to the modal window or,
   where there is none, to the root and the windows under the pointer, the key to the active one. The front
   end passes it the input of each frame, and a dialog does so in its own loop while it is open. */

/* The messages a window's procedure gets here. */
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_MOUSE_MOVE
#define GUI_MSG_MOUSE_MOVE 2
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_BUTTON_UP
#define GUI_MSG_BUTTON_UP 15
#endif

/* winobj.flags: the window has no bitmap that winobj_alloc made for it (gui_root, and a window created with a
   bitmap of its caller's). */
#ifndef WINOBJ_NO_OWN_BITMAP
#define WINOBJ_NO_OWN_BITMAP 0x1
#endif
/* winobj.flags: winobj_free marked the window, and winobj_purge destroys it. */
#ifndef WINOBJ_DELETED
#define WINOBJ_DELETED 0x10
#endif

/* LECMODULE Register slot of the insane_gui module: clears the window system's globals, keeps the service manager
   and the configuration, and registers the module's three interfaces. Always returns 0. */
int __cdecl gui_register(LecShare_ServiceTable *lecshare, char *config)
{
    /* note: 68 bytes from gui_font on are the 17 globals up to and with gui_lecshare, cleared as one block. */
    memory_fill(&gui_font, 0, 68);
    gui_lecshare = lecshare;
    gui_module_config = config;
    gui_lecshare->Register("LECMODULE=insane_gui", &gui_lecmodule_interface);
    gui_lecshare->Register("GUI=insane", &gui_interface);
    gui_lecshare->Register("DIALOG=insane", &gui_dialog_interface);
    return 0;
}

/* LECMODULE Unregister slot of the insane_gui module: takes the three interfaces back, the last one registered
   first. */
void __cdecl gui_unregister(void)
{
    gui_lecshare->Unregister("DIALOG=insane");
    gui_lecshare->Unregister("GUI=insane");
    gui_lecshare->Unregister("LECMODULE=insane_gui");
}

/* LECMODULE Startup slot of the insane_gui module: subscribes to the eight services the window system uses and
   opens it at the display's size with the text service's built-in font. Returns gui_open's result, or -1 with
   a message for the first service the manager did not give. */
int __cdecl gui_startup(void)
{
    int width;
    int height;

    bitmap_buffers = gui_lecshare->Subscribe("BITMAP.buffers", gui_module_config);
    gui_directory = gui_lecshare->Subscribe("DIRECTORY.find", gui_module_config);
    keyboard_input = gui_lecshare->Subscribe("KEYBOARD.input", gui_module_config);
    gui_memory = gui_lecshare->Subscribe("MEMORY.workspace", gui_module_config);
    mouse_input = gui_lecshare->Subscribe("MOUSE.input", gui_module_config);
    gui_text = gui_lecshare->Subscribe("TEXT.labels", gui_module_config);
    gui_timer = gui_lecshare->Subscribe("TIMER.delays", gui_module_config);
    video_display = gui_lecshare->Subscribe("VIDEO.display", gui_module_config);

    if (bitmap_buffers == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (gui_directory == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate directory services.");
        return -1;
    }
    if (keyboard_input == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate keyboard services.");
        return -1;
    }
    if (gui_memory == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate memory services.");
        return -1;
    }
    if (mouse_input == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate mouse services.");
        return -1;
    }
    if (gui_text == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate text services.");
        return -1;
    }
    if (gui_timer == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate timer services.");
        return -1;
    }
    if (video_display == NULL) {
        gui_lecshare->Printf("Gui Module: Cannot allocate video services.");
        return -1;
    }

    video_display->GetSize(&width, &height);
    return gui_open(NULL, width, height, 0);
}

/* LECMODULE Shutdown slot of the insane_gui module: hands the eight services back and closes the window system. */
void __cdecl gui_shutdown(void)
{
    gui_lecshare->Unsubscribe(bitmap_buffers);
    gui_lecshare->Unsubscribe(gui_directory);
    gui_lecshare->Unsubscribe(keyboard_input);
    gui_lecshare->Unsubscribe(gui_memory);
    gui_lecshare->Unsubscribe(mouse_input);
    gui_lecshare->Unsubscribe(gui_text);
    gui_lecshare->Unsubscribe(gui_timer);
    gui_lecshare->Unsubscribe(video_display);
    /* note: gui_close still calls the memory and mouse services handed back above. */
    gui_close();
}

/* Opens the window system. The first open allocates gui_root at the given size, shows the mouse pointer in its
   first shape and takes the font with its character size; a later one only counts. Returns 0, or winobj_alloc's
   error, with the open counted all the same. */
int __cdecl gui_open(void *font, int width, int height, int unused)
{
    int err;

    if (gui_open_count++ != 0) {
        return 0;
    }

    gui_char_width = 4;
    gui_char_height = 5;
    err = winobj_alloc((void **)&gui_root, NULL, 0, 0, width, height, NULL, NULL, WINOBJ_NO_OWN_BITMAP, NULL, 0);
    if (err != 0) {
        return err;
    }

    gui_active = NULL;
    gui_modal = NULL;
    mouse_input->SetPointer(0);
    mouse_input->Show();
    gui_font = font;
    gui_char_width = gui_text->get_width(font, "H");
    gui_char_height = gui_text->get_height(font, "H");
    return 0;
}

/* Closes the window system: the close that answers the first open frees gui_root and the clipboard and shows or
   hides the mouse pointer as it was before that open; any other only counts. */
void __cdecl gui_close(void)
{
    gui_open_count--;
    if (gui_open_count != 0) {
        return;
    }

    winobj_free((void **)&gui_root);
    if (gui_clipboard != NULL) {
        if (gui_clipboard != NULL) {
            gui_memory->free(gui_clipboard, "F:\\btm\\INSANE\\source\\WINDOW\\Window.c", 317);
        }
        gui_clipboard = NULL;
        gui_clipboard_lines = 0;
    }
    mouse_input->Restore();
}

/* Sets the font of the window system and measures its character size by the letter H. */
void __cdecl gui_set_font(void *font)
{
    gui_font = font;
    gui_font = font; /* note: stored twice, as the program does */
    gui_char_width = gui_text->get_width(font, "H");
    gui_char_height = gui_text->get_height(font, "H");
}

/* Returns the font of the window system. */
void *__cdecl gui_get_font(void)
{
    return gui_font;
}

/* Slot +0x10 of the GUI=insane interface: does nothing. */
void __cdecl FUN_00556c01(void)
{
}

/* Slot +0x14 of the GUI=insane interface: returns 0. */
int __cdecl FUN_00556c06(void)
{
    return 0;
}

/* Reads the mouse and the next key, taking it from the keyboard's buffer, and dispatches both to the windows. */
void __cdecl gui_poll(void)
{
    int x;
    int y;
    uint buttons;
    int key;

    mouse_input->Read(&x, &y, &buttons, 0);
    key = keyboard_input->Read(1);
    gui_dispatch_input(x, y, buttons, key);
}

/* Dispatches input the caller has read to the windows; returns gui_dispatch_input's result. */
int __cdecl gui_process_input(int x, int y, uint buttons, int key)
{
    return gui_dispatch_input(x, y, buttons, key);
}

/* Hands one round of input to the windows: the mouse to gui_modal, or to gui_root where there is none, and the key,
   where there is one, to the active window; then destroys the windows marked for deletion. Returns the key when no
   window took it; otherwise 0 when a window took the mouse or the key, and -1 when none did. */
int __cdecl gui_dispatch_input(int x, int y, uint buttons, int key)
{
    int key_taken = 0;
    int mouse_taken = 0;

    if (gui_dispatch_mouse(gui_modal, x, y, buttons, gui_last_x, gui_last_y, gui_last_buttons) != 0) {
        mouse_taken = 1;
    }
    gui_last_buttons = buttons;
    gui_last_x = x;
    gui_last_y = y;

    if (key != 0 && gui_active != NULL) {
        if (gui_dispatch_key(gui_active, key) != 0) {
            key_taken = 1;
        }
    }

    winobj_purge();

    if (key != 0 && !key_taken) {
        return key;
    }
    return (!mouse_taken && !key_taken) ? -1 : 0;
}

/* Sends the mouse's state to a window (gui_root for NULL), after the children whose screen rectangle holds the
   pointer: a message where the first button has gone down, where the last has gone up and where the pointer has
   moved. The window itself gets them wherever the pointer is. Returns 1 at once when a child returns 1, and
   otherwise the last result other than 0 of the children and the window's procedure, or 0. A window marked for
   deletion gets nothing, nor do its children; without any window the result is 1. */
int __cdecl gui_dispatch_mouse(winobj *win, int x, int y, uint buttons, int prev_x, int prev_y, uint prev_buttons)
{
    winobj *child;
    int handled;
    int result = 0;

    if (win == NULL) {
        win = gui_root;
    }
    if (win == NULL) {
        return 1;
    }
    if (win->flags & WINOBJ_DELETED) {
        return 0;
    }

    for (child = win->children.tail.prev; &child->link != &win->children.head; child = child->link.prev) {
        if (x >= child->screen.x && x < child->screen.x + child->screen.width &&
            y >= child->screen.y && y < child->screen.y + child->screen.height) {
            handled = gui_dispatch_mouse(child, x, y, buttons, prev_x, prev_y, prev_buttons);
            if (handled == 1) {
                return handled;
            }
            if (handled != 0) {
                result = handled;
            }
        }
    }

    if (buttons != 0 && prev_buttons == 0) {
        handled = win->proc != NULL
            ? win->proc(win, GUI_MSG_BUTTON_DOWN, 0, win->user, (void *)x, y, buttons, prev_buttons) : 0;
        if (handled != 0) {
            result = handled;
        }
    }
    if (buttons == 0 && prev_buttons != 0) {
        handled = win->proc != NULL
            ? win->proc(win, GUI_MSG_BUTTON_UP, 0, win->user, (void *)x, y, buttons, prev_buttons) : 0;
        if (handled != 0) {
            result = handled;
        }
    }
    if (x != prev_x || y != prev_y) {
        handled = win->proc != NULL
            ? win->proc(win, GUI_MSG_MOUSE_MOVE, 0, win->user, (void *)x, y, prev_x, prev_y) : 0;
        if (handled != 0) {
            result = handled;
        }
    }
    return result;
}

/* Sends a key to a window, after all of its children. Returns 1 at once when a child returns 1, and otherwise the
   last result other than 0 of the children and the window's procedure, or 0. A window marked for deletion gets
   nothing, nor do its children. */
int __cdecl gui_dispatch_key(winobj *win, int key)
{
    winobj *child;
    int handled;
    int result = 0;

    if (win->flags & WINOBJ_DELETED) {
        return 0;
    }

    for (child = win->children.tail.prev; &child->link != &win->children.head; child = child->link.prev) {
        handled = gui_dispatch_key(child, key);
        if (handled == 1) {
            return handled;
        }
        if (handled != 0) {
            result = handled;
        }
    }

    handled = win->proc != NULL ? win->proc(win, GUI_MSG_KEY, 0, win->user, (void *)key, 0, 0, 0) : 0;
    if (handled != 0) {
        result = handled;
    }
    return result;
}
