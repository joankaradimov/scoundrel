#include "rs3d_decls.h"

/* gui.c: the frame of Sweet's view editor, on INSANE's gui: the full-screen window that the front end runs
   in, with HandleInputProc as its callback, and the menu bar above it with the File, Object, Tools and
   Config menus. This program never makes the menus: fett_module_initialize passes EditorEnabled, which it
   has just set to 0. Also here are the dialogs other modules open to edit a script or a text file and to
   choose a database, a record and a field. */

#ifndef GUI_WINDOW_ACTIVATE
#define GUI_WINDOW_ACTIVATE 0x1
#endif
#ifndef GUI_WINDOW_NO_FRAME
#define GUI_WINDOW_NO_FRAME 0x20
#endif
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000
#endif
#ifndef GUI_WINDOW_AT_BACK
#define GUI_WINDOW_AT_BACK 0x40000
#endif
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 0x1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif
#ifndef GUI_TYPE_MENU
#define GUI_TYPE_MENU 0x1e
#endif
#ifndef KEY_MOD_ALT
#define KEY_MOD_ALT 0x4000
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Opens the editor's own GUI: its fonts, the full-screen window over the given bitmap and the menu bar above it,
   with the Quit button and the four menus when with_menus is set. Returns the status of the window that failed, or 0. */
int __cdecl swe_GuiInitialize(bitmap *bitmap, int with_menus)
{
    int width;
    int height;
    int status = 0;

    app_video->GetSize(&width, &height);
    app_text->open(&EditorFont, 4, swe_font_pres_0, swe_font_pres_1, swe_font_pres_2, swe_font_pres_3);
    app_gui->set_font(EditorFont);

    status = app_gui->create_window(&EditorWindow, GUI_TYPE_WINDOW, NULL, 0, 0, width, height, HandleInputProc, NULL,
                                    GUI_WINDOW_AT_BACK | GUI_WINDOW_NO_FRAME | GUI_WINDOW_ACTIVATE, NULL, bitmap, "");
    if (status == 0) {
        /* note: the menu bar opens at x = width, off the screen; swe_MenuBarShow moves it into view */
        status = app_gui->create_window(&MenuBarWindow, GUI_TYPE_WINDOW, EditorWindow, width, 0, width, 18,
                                        HandleInputProc, NULL, GUI_WINDOW_DRAG, NULL, NULL, "");
        if (status == 0 && with_menus != 0) {
            app_gui->create_button(NULL, GUI_TYPE_BUTTON, MenuBarWindow, 0, 0, 16, 15, QuitProc, NULL, 0, NULL, "^f03X",
                                   'Q');
            app_gui->create_menu(NULL, GUI_TYPE_MENU, MenuBarWindow, 20, 0, 80, 17, FileMenuProc, NULL, 0, NULL,
                                 "^f02File", KEY_MOD_ALT | 'f', FileMenu, 17, FileMenuKeys);
            app_gui->create_menu(NULL, GUI_TYPE_MENU, MenuBarWindow, 100, 0, 80, 17, ObjectMenuProc, NULL, 0, NULL,
                                 "^f02Object", KEY_MOD_ALT | 'o', ObjectMenu, 38, ObjectMenuKeys);
            app_gui->create_menu(NULL, GUI_TYPE_MENU, MenuBarWindow, 180, 0, 80, 17, ToolsMenuProc, NULL, 0, NULL,
                                 "^f02Tools", KEY_MOD_ALT | 't', ToolsMenu, 15, ToolsMenuKeys);
            app_gui->create_menu(NULL, GUI_TYPE_MENU, MenuBarWindow, 260, 0, 80, 17, ConfigMenuProc, NULL, 0, NULL,
                                 "^f02Config", KEY_MOD_ALT | 'c', ConfigMenu, 19, ConfigMenuKeys);
        }
    }

    app_gui->winobj_draw(NULL, NULL, 0);
    app_gui->winobj_refresh(NULL, NULL, 0);
    return status;
}

/* Closes what swe_GuiInitialize opened: the two windows and the fonts. */
void __cdecl swe_GuiTerminate(void)
{
    app_gui->winobj_free(&MenuBarWindow);
    app_gui->winobj_free(&EditorWindow);
    app_gui->set_font(NULL);
    app_text->close(&EditorFont);
}

/* Shows the menu bar at the top of the screen, or hides it just above it. */
void __cdecl swe_MenuBarShow(int show)
{
    if (show != 0) {
        app_gui->winobj_move(MenuBarWindow, 0, 0, 0);
    } else {
        app_gui->winobj_move(MenuBarWindow, 0, -18, 0);
    }
}

/* Edits the source of the script code block *code_ref in a dialog and, when it is confirmed and not empty, makes a new
   block of the text, called name in symtab, which replaces the old one; it is not compiled here. Where no new block can
   be made, the old one stays. */
void __cdecl swe_CodeEdit(int *code_ref, int symtab, char *name, char *title)
{
    char *text = NULL;
    char *source = NULL;
    int new_code;

    source = app_script->code_get_source(*code_ref);
    if (app_gui->dialog.get_edit(NULL, title, 4000, &text, source) == 0) {
        if (text != NULL && *text != '\0') {
            new_code = app_script->code_create(text, symtab, name, strlen(text) + 1, 0);
            if (new_code != 0) {
                app_script->code_free(*code_ref);
                *code_ref = new_code;
            }
        }
        if (text != NULL) {
            if (text != NULL) {
                app_memory->free(text, "D:\\Scoundrel\\Code\\Fett\\source\\Gui.c", 155);
            }
            text = NULL;
        }
    }
    if (source != NULL) {
        app_memory->free(source, "D:\\Scoundrel\\Code\\Fett\\source\\Gui.c", 158);
    }
    source = NULL;
}

/* Lets the user choose a database file, then a record and a field of it where the caller asks for them. dir and file
   are updated by the file dialog. Returns -1 when that dialog does not end with
   Okay, else 0, also when the database cannot be opened or a later dialog is cancelled. */
int __cdecl swe_DatabaseChoose(char *dir, char *file, int *record, int *field)
{
    dbs_database *db;
    int choice;
    int count;

    if (app_gui->dialog.get_file(NULL, "^f02Use Database...", dir, file, &DatabaseFileFilter, dir, file) != 0) {
        return -1;
    }

    db = dbs_DatabaseOpen(dir, file);
    if (db != NULL) {
        count = dbs_RecordCount(db);
        ChooseDatabase = db;
        if (record != NULL) {
            choice = *record;
        } else {
            choice = 0;
        }
        if (record == NULL || count == 0
            || app_gui->dialog.get_list(NULL, "^f02Choose Database Record...", count, 1, &choice,
                                        swe_DatabaseChooseRecordProc) == 0) {
            /* note: without a field to choose, the chosen record is not stored either */
            if (field != NULL) {
                if (record != NULL) {
                    *record = choice;
                }
                dbs_RecordSeek(db, choice, SEEK_SET);
                count = dbs_FieldCount(db);
                choice = *field;
                if (count == 0
                    || app_gui->dialog.get_list(NULL, "^f02Choose Database Field...", count, 1, &choice,
                                                swe_DatabaseChooseFieldProc) == 0) {
                    *field = choice;
                }
            }
        }
        dbs_DatabaseClose(db);
    }
    return 0;
}

/* List callback of swe_DatabaseChoose: the first line of record index of ChooseDatabase. */
char *__cdecl swe_DatabaseChooseRecordProc(int index)
{
    int i;

    dbs_RecordSeek(ChooseDatabase, index, SEEK_SET);
    dbs_RecordGet(ChooseDatabase, ChooseRecordText, 100);
    for (i = 0; i <= 100; i++) {
        if (ChooseRecordText[i] < ' ') {
            ChooseRecordText[i] = '\0';
            break;
        }
    }
    return ChooseRecordText;
}

/* List callback of swe_DatabaseChoose: the first line of field index of ChooseDatabase's current record. */
char *__cdecl swe_DatabaseChooseFieldProc(int index)
{
    int i;

    dbs_FieldGet(ChooseDatabase, ChooseFieldText, 100, index);
    for (i = 0; i <= 100; i++) {
        if (ChooseFieldText[i] < ' ') {
            ChooseFieldText[i] = '\0';
            break;
        }
    }
    return ChooseFieldText;
}

/* Edits a text file in a dialog and writes it back; a missing file starts empty. Returns 0, the dialog's result, -1
   when out of memory or -104 when the file cannot be written. */
int __cdecl swe_FileEdit(char *dir, char *file)
{
    char path[268];
    int size;
    char *work_buffer;
    int result = 0;
    void *fh;

    sprintf(path, "%s%s", dir, file);
    fh = app_file->open(path, "rb");
    if (fh != NULL) {
        app_file->seek(fh, 0, SEEK_END);
        size = app_file->tell(fh);
        app_file->seek(fh, 0, SEEK_SET);
    } else {
        size = 0;
    }

    work_buffer = app_memory->alloc(size + 1, "D:\\Scoundrel\\Code\\Fett\\source\\Gui.c", 275);
    result = (work_buffer != NULL) - 1;
    if (result == 0) {
        if (fh != NULL) {
            app_file->read(fh, work_buffer, size);
            app_file->close(fh);
        }
        work_buffer[size] = '\0';
        result = app_gui->dialog.get_edit(NULL, path, 2000, &work_buffer, NULL);
        if (result == 0) {
            fh = app_file->open(path, "wt");
            if (fh != NULL) {
                /* note: work_buffer is NULL here when the dialog's text had no lines, or no memory was left for it */
                app_file->write(fh, work_buffer, strlen(work_buffer));
                app_file->close(fh);
            } else {
                native_printf("Can't open file %s for write", path);
                result = -104;
            }
        }
        if (work_buffer != NULL) {
            app_memory->free(work_buffer, "D:\\Scoundrel\\Code\\Fett\\source\\Gui.c", 299);
        }
        work_buffer = NULL;
    } else {
        native_printf("Can't alloc work buffer");
        /* note: fh is NULL here when the file did not exist */
        app_file->close(fh);
    }
    return result;
}
