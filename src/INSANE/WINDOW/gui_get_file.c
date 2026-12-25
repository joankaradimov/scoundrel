#include "rs3d_decls.h"

/* gui_get_file: the window system's file requester: the list of a directory's files (gui_file_list), a field
   for the name, and a menu to delete a file, to rename a file or a directory, or to make a new folder; that
   last item crashes, since the program's directory service has no make_dir. It only hands back the directory
   and the name the user accepts, and opens nothing itself. The front end's editor asks with it for the files
   it loads and saves: views, objects, images, scripts, fonts, databases and settings. */

/* widget types */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_STRING
#define GUI_TYPE_STRING 0x32
#endif
#ifndef GUI_TYPE_FILE_LIST
#define GUI_TYPE_FILE_LIST 0x46
#endif

/* creation flags every widget takes: how its rectangle follows from its parent's */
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

/* creation flags of one kind of widget */
#ifndef GUI_ACTIVATE
#define GUI_ACTIVATE 0x1
#endif
#ifndef GUI_BUTTON_INNER_FRAME
#define GUI_BUTTON_INNER_FRAME 0x2
#endif
#ifndef GUI_BUTTON_DOUBLE_FRAME
#define GUI_BUTTON_DOUBLE_FRAME 0x4
#endif
#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
#endif
#ifndef GUI_WINDOW_MODAL
#define GUI_WINDOW_MODAL 0x8
#endif
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000
#endif
#ifndef GUI_WINDOW_RESIZE
#define GUI_WINDOW_RESIZE 0x20000
#endif
#ifndef GUI_WINDOW_CLOSE_BUTTON
#define GUI_WINDOW_CLOSE_BUTTON 0x80000
#endif

/* messages, and the codes that go with them */
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_CHANGED
#define GUI_MSG_CHANGED 7
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_MSG_GET
#define GUI_MSG_GET 12
#endif
#ifndef GUI_MSG_FOCUS
#define GUI_MSG_FOCUS 14
#endif
#ifndef GUI_ACTION_FILE_CLICK
#define GUI_ACTION_FILE_CLICK 3
#endif
#ifndef GUI_ACTION_FILE_DOUBLE_CLICK
#define GUI_ACTION_FILE_DOUBLE_CLICK 28
#endif
#ifndef GUI_SET_PATH
#define GUI_SET_PATH 0x16
#endif
#ifndef GUI_SET_STRING
#define GUI_SET_STRING 23
#endif
#ifndef GUI_GET_STRING
#define GUI_GET_STRING 24
#endif
#ifndef GUI_GET_PATH
#define GUI_GET_PATH 0x1a
#endif
#ifndef GUI_GET_FILE
#define GUI_GET_FILE 0x1b
#endif

#ifndef KEY_TAB
#define KEY_TAB 0x9
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif

/* the items of gui_file_menu */
#ifndef GUI_FILE_MENU_DELETE
#define GUI_FILE_MENU_DELETE 0
#define GUI_FILE_MENU_RENAME 1
#define GUI_FILE_MENU_NEW_FOLDER 2
#define GUI_FILE_MENU_COUNT 3
#endif

#ifndef GUI_FILE_PATH_SIZE
#define GUI_FILE_PATH_SIZE 200
#endif
#ifndef GUI_FILE_NAME_SIZE
#define GUI_FILE_NAME_SIZE 64
#endif

/* the widgets' unit of size: 8 pixels of a screen 320 wide, scaled to the root window's width, and at least 16 */
#ifndef GUI_UNIT
#define GUI_UNIT (gui_root->screen.width * 8 / 320 < 16 ? 16 : gui_root->screen.width * 8 / 320)
#endif

/* Sends a window a message with up to two words of data; 0 where the window has no procedure. */
#ifndef WINOBJ_SEND
#define WINOBJ_SEND(win, msg, code, data1, data2) \
    ((win)->proc != NULL ? (win)->proc((win), (msg), (code), NULL, (data1), (data2), 0, 0) : 0)
#endif

/* Runs the file requester: a modal window with the files of one directory, a field for the name and
   a "File" menu. It returns 0 when the user accepts (Okay, a double click on a file, Return on the
   file chosen last, or Return while the list is not the active window), 1 when the user cancels
   (Cancel, the close box, Escape), and gui_create_window's error when there is no window.
   filter holds the file patterns the list offers and which of them is current. Only on acceptance
   does it write the list's directory to dir_out (up to 200 bytes) and the name field's text to
   name_out (up to 64 characters and the terminator); either can be NULL. dir and name are what the
   dialog starts with, each NULL for none, and can be the same buffers as dir_out and name_out.
   style NULL is the default style. */
uint __cdecl gui_get_file(void *style, char *title, char *dir_out, char *name_out, gui_file_filter *filter, char *dir,
                          char *name)
{
    void *window = NULL;
    winobj *list;
    winobj *field;
    char *okay_text;
    char *cancel_text;
    int okay_key;
    int cancel_key;
    int button_width;
    int button_height;
    int win_width;
    int win_height;
    int x;
    int y;
    uint buttons;
    int key;
    int cancel = 0;
    int okay = 0;
    uint result;
    char name_text[GUI_FILE_NAME_SIZE + 1];

    button_height = GUI_UNIT;
    button_width = GUI_UNIT * 2;
    okay_text = "Okay";
    cancel_text = "Cancel";
    okay_key = 'o';
    cancel_key = 'c';
    if (style == NULL) {
        style = gui_default_style;
    }
    button_height = gui_fit_label_height(button_height, okay_text);
    button_height = gui_fit_label_height(button_height, cancel_text) + 8;
    button_width = gui_fit_label_width(button_width, okay_text);
    button_width = gui_fit_label_width(button_width, cancel_text) + 8;

    mouse_input->Show();
    win_width = gui_root->draw.width / 2 + 104;
    win_height = gui_root->draw.height * 5 / 6;
    x = gui_root->draw.width / 2 - win_width / 2;
    y = gui_root->draw.height / 2 - win_height / 2;
    result = gui_create_window(&window, GUI_TYPE_WINDOW, NULL, x, y, win_width, win_height, gui_close_flag_proc,
                               &cancel,
                               GUI_WINDOW_ACTIVATE | GUI_WINDOW_INNER_FRAME | GUI_WINDOW_MODAL | GUI_WINDOW_DRAG |
                                   GUI_WINDOW_RESIZE | GUI_WINDOW_CLOSE_BUTTON,
                               style, NULL, title);
    if (result != 0) {
        return result;
    }

    name_text[0] = '\0';
    mouse_input->Hide();
    gui_create_string(&gui_get_file_field, GUI_TYPE_STRING, window, button_width + 4, -2,
                      -button_width - button_width - 8, button_height, gui_get_file_name_proc, &okay,
                      GUI_ADD_WIDTH | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS, style, name_text, GUI_FILE_NAME_SIZE);
    /* note: the file list's own code never tests flag 0x4 */
    gui_create_file_list(&gui_get_file_list, GUI_TYPE_FILE_LIST, window, 2, GUI_UNIT + 4, -4,
                         -button_height - 4 - GUI_UNIT - 2, gui_get_file_list_proc, &okay,
                         GUI_ACTIVATE | 0x4 | GUI_ADD_WIDTH | GUI_ADD_HEIGHT | GUI_INSIDE_MARGINS, style, filter);
    gui_create_menu(NULL, GUI_TYPE_BUTTON, window, 2, 2, button_width, GUI_UNIT, gui_get_file_menu_proc,
                    gui_get_file_list, GUI_INSIDE_MARGINS, style, "File", KEY_MOD_ALT | 'f', gui_file_menu,
                    GUI_FILE_MENU_COUNT, NULL);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, -2, -2, button_width, button_height, gui_flag_proc, &okay,
                      GUI_BUTTON_DOUBLE_FRAME | GUI_FROM_RIGHT | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS, style,
                      okay_text, okay_key);
    gui_create_button(NULL, GUI_TYPE_BUTTON, window, 2, -2, button_width, button_height, gui_flag_proc, &cancel,
                      GUI_BUTTON_INNER_FRAME | GUI_FROM_BOTTOM | GUI_INSIDE_MARGINS, style, cancel_text, cancel_key);
    mouse_input->Restore();

    if (name != NULL || dir != NULL) {
        list = gui_get_file_list;
        WINOBJ_SEND(list, GUI_MSG_SET, GUI_SET_PATH, dir, (int)name);
        if (name != NULL) {
            /* note: nothing reads name_text any more, the field has its own copy */
            strcpy(name_text, name);
            field = gui_get_file_field;
            WINOBJ_SEND(field, GUI_MSG_SET, GUI_SET_STRING, name, 0);
        }
    }
    winobj_draw(window, NULL, 0);
    winobj_refresh(window, NULL, 0);

    do {
        key = keyboard_input->Read(1);
        mouse_input->Read(&x, &y, &buttons, 0);
        if (gui_process_input(x, y, buttons, key) == KEY_RETURN) {
            okay = 1;
        }
    } while (key != KEY_ESCAPE && okay == 0 && cancel == 0);

    if (okay != 0) {
        if (dir_out != NULL) {
            list = gui_get_file_list;
            WINOBJ_SEND(list, GUI_MSG_GET, GUI_GET_PATH, dir_out, 0);
        }
        if (name_out != NULL) {
            field = gui_get_file_field;
            WINOBJ_SEND(field, GUI_MSG_GET, GUI_GET_STRING, name_out, 0);
        }
    }
    winobj_free(&window);
    mouse_input->Restore();
    return okay == 0;
}

/* Callback of the file list in the gui_get_file dialog. Tab gives the name field the focus; a click
   on a file, or Return on it, copies its name into the field; a double click, or Return on the file
   chosen last in one of these ways, sets *okay, which accepts the dialog. It returns 1 for the Tab
   key, 2 for every action of the list and 0 for the rest. */
int __cdecl gui_get_file_list_proc(void *win, int msg, int code, void *user, void *key, int p6, int p7, int p8)
{
    int *okay = user;
    winobj *list;
    winobj *field;
    char name[GUI_FILE_NAME_SIZE];

    if (msg == GUI_MSG_KEY && (int)key == KEY_TAB) {
        field = gui_get_file_field;
        WINOBJ_SEND(field, GUI_MSG_FOCUS, 0, NULL, 0);
        return 1;
    }
    if (msg == GUI_MSG_ACTION) {
        if (code == GUI_ACTION_FILE_CLICK) {
            list = gui_get_file_list;
            WINOBJ_SEND(list, GUI_MSG_GET, GUI_GET_FILE, name, 0);
            field = gui_get_file_field;
            WINOBJ_SEND(field, GUI_MSG_SET, GUI_SET_STRING, name, 0);
        } else if (code == GUI_ACTION_FILE_DOUBLE_CLICK) {
            *okay = 1;
        }
        return 2;
    }
    return 0;
}

/* Callback of the "File" menu in the gui_get_file dialog; list_win is the file list's window. Item 0
   deletes the selected file once the user confirms (a directory stays, the service's remove deletes
   files only), item 1 asks for a new name and renames the selected entry, and item 2 asks for a name
   and is to make a folder in the list's directory, but see the note at its call. The first two do
   nothing without a selection, none does anything when its question is cancelled, and after the
   change the list reads its directory again. Whether the change worked is not known here: the
   directory service returns nothing. It returns 2 for every action of the menu and 0 for the rest. */
int __cdecl gui_get_file_menu_proc(void *win, int msg, int code, void *user, void *item, int p6, int p7, int p8)
{
    winobj *list_win = user;
    char name[GUI_FILE_NAME_SIZE];
    char path[GUI_FILE_PATH_SIZE];
    char full_path[GUI_FILE_PATH_SIZE + GUI_FILE_NAME_SIZE];
    char new_path[GUI_FILE_PATH_SIZE + GUI_FILE_NAME_SIZE];

    if (msg == GUI_MSG_ACTION) {
        switch ((int)item) {
        case GUI_FILE_MENU_DELETE:
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_FILE, name, 0);
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_PATH, path, 0);
            /* note: name is an array, so its address is never NULL */
            if (name != NULL && name[0] != '\0' &&
                gui_request(NULL, "Confirmation", "Yes", "No", NULL, 'y', 'n', 0, "Delete Selected File?") == 0) {
                sprintf(full_path, "%s%s", path, name);
                gui_directory->remove(full_path);
                WINOBJ_SEND(list_win, GUI_MSG_SET, GUI_SET_PATH, path, 0);
            }
            break;
        case GUI_FILE_MENU_RENAME:
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_FILE, name, 0);
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_PATH, path, 0);
            sprintf(full_path, "%s%s", path, name);
            if (name != NULL && name[0] != '\0' &&
                gui_get_string(NULL, "Rename", GUI_FILE_NAME_SIZE, name, name) == 0) {
                sprintf(new_path, "%s%s", path, name);
                gui_directory->rename(full_path, new_path);
                WINOBJ_SEND(list_win, GUI_MSG_SET, GUI_SET_PATH, path, 0);
            }
            break;
        case GUI_FILE_MENU_NEW_FOLDER:
            /* note: the selected name read here is not used */
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_FILE, name, 0);
            WINOBJ_SEND(list_win, GUI_MSG_GET, GUI_GET_PATH, path, 0);
            if (gui_get_string(NULL, "New Folder", GUI_FILE_NAME_SIZE, name, "Empty") == 0) {
                sprintf(full_path, "%s%s", path, name);
                /* note: the program's directory service leaves make_dir NULL, so this call jumps to address 0 */
                gui_directory->make_dir(full_path);
                WINOBJ_SEND(list_win, GUI_MSG_SET, GUI_SET_PATH, path, 0);
            }
            break;
        }
        return 2;
    }
    return 0;
}

/* Callback of the name field in the gui_get_file dialog. At each key the field takes, a cursor key
   too, the list selects the entry of the field's name, or none where it has no such entry; Return sets
   *okay, which accepts the dialog; Tab gives the list the focus. It returns 2 for a key the field
   took, 1 for Return and Tab and 0 for the rest. */
int __cdecl gui_get_file_name_proc(void *win, int msg, int code, void *user, void *key, int p6, int p7, int p8)
{
    int *okay = user;
    winobj *list;
    winobj *field;
    /* note: the field holds up to 64 characters, whose terminator would land one past the end */
    char name[GUI_FILE_NAME_SIZE];

    if (msg == GUI_MSG_CHANGED) {
        field = gui_get_file_field;
        WINOBJ_SEND(field, GUI_MSG_GET, GUI_GET_STRING, name, 0);
        list = gui_get_file_list;
        WINOBJ_SEND(list, GUI_MSG_SET, GUI_SET_PATH, NULL, (int)name);
        return 2;
    }
    if (msg == GUI_MSG_KEY) {
        if ((int)key == KEY_RETURN) {
            *okay = 1;
            return 1;
        }
        if ((int)key == KEY_TAB) {
            list = gui_get_file_list;
            WINOBJ_SEND(list, GUI_MSG_FOCUS, 0, NULL, 0);
            return 1;
        }
    }
    return 0;
}
