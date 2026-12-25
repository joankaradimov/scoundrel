#include "rs3d_decls.h"

/* wor: the view the front end shows, and the files that go with it. A view file holds screen objects, an
   enter, a loop and an exit script, and the names of two templates, view files themselves, whose objects and
   scripts are added to its own; wor_ViewLoadFile takes the front end from one view to the next and runs the
   exit and enter scripts on the way. The state is in wor: scripts, templates, symbol table, mouse cursor and
   fonts. wor_SettingsLoad reads the settings file, which names the cursor, the fonts and the link index, at
   the front end's start. The module also does the file work of the view editor's menus, each kind's last
   directory and file name kept for the next time, and opens the message window that the disk prompt uses. */

/* readanim_services.Info: the file extension of image reader n is asked for as 100 + n */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* the owners a view's scripts run under */
#ifndef VIEW_ENTER_OWNER
#define VIEW_ENTER_OWNER 0x65
#endif
#ifndef VIEW_LOOP_OWNER
#define VIEW_LOOP_OWNER 0x66
#endif
#ifndef VIEW_EXIT_OWNER
#define VIEW_EXIT_OWNER 0x67
#endif

/* code_stop_owner: every owner */
#ifndef CODE_ANY
#define CODE_ANY (-1)
#endif

/* RunFrame's flag: MouseDisabled is set while the GUI gets the input */
#ifndef RUN_FRAME_MOUSE_DISABLED
#define RUN_FRAME_MOUSE_DISABLED 0x1
#endif

/* frames of the cursor file */
#ifndef CURSOR_NORMAL
#define CURSOR_NORMAL 0
#endif
#ifndef CURSOR_BUSY
#define CURSOR_BUSY 2
#endif

/* wor_ScriptsDisable's argument that toggles */
#ifndef SCRIPTS_TOGGLE
#define SCRIPTS_TOGGLE 2
#endif

/* a window callback's action event, and the code the window's close box sends with it */
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_ACTION_CLOSE
#define GUI_ACTION_CLOSE 0x1e
#endif

/* create_window's type */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif

/* create_window's flags */
#ifndef GUI_WINDOW_DRAG
#define GUI_WINDOW_DRAG 0x10000
#endif
#ifndef GUI_WINDOW_CLOSE_BUTTON
#define GUI_WINDOW_CLOSE_BUTTON 0x80000
#endif

/* the rate the timer service's clock is taken to have; it runs about 4 percent faster (timer_tick) */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif
#ifndef POLL_TICKS
#define POLL_TICKS (TIMER_TICKS_PER_SECOND / 30)
#endif

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* the palette index a sprite, such as the mouse pointer, leaves out */
#ifndef SPRITE_TRANSPARENT_INDEX
#define SPRITE_TRANSPARENT_INDEX 0xff
#endif
#ifndef ANIMRES_DRAW_OPAQUE
#define ANIMRES_DRAW_OPAQUE 0x1
#endif

#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif
#ifndef WINOBJ_MSG_DRAW
#define WINOBJ_MSG_DRAW 0
#endif
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
#endif
#ifndef GUI_WINDOW_NO_FRAME
#define GUI_WINDOW_NO_FRAME 0x20
#endif
#ifndef GUI_WINDOW_RESIZE
#define GUI_WINDOW_RESIZE 0x20000
#endif

#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif

/* pixel types of the bitmap service's alloc */
#ifndef BITMAP_TYPE_RGB565
#define BITMAP_TYPE_RGB565 3
#endif
#ifndef BITMAP_TYPE_RGBA8888
#define BITMAP_TYPE_RGBA8888 12
#endif

/* Sets up the editor's view, cursor and font state at start-up: the cursor and font requesters'
   filters, one pattern for each extension the image readers name (at most 19) and "*.*" as the
   last and current one; no cursor, font, script or template; a new view symbol table. Returns 0. */
int __cdecl wor_Initialize(void)
{
    int i;
    char *ext;

    for (i = 0; i < 19; i++) {
        ext = app_readanim->Info(i + READANIM_INFO_EXTENSION);
        if (ext == NULL || *ext == '\0') {
            break;
        }
        sprintf(FilterPatterns[i], "*%s", ext);
        FontFileFilter.patterns[i] = FilterPatterns[i];
        CursorFileFilter.patterns[i] = FilterPatterns[i];
    }
    CursorFileFilter.patterns[i] = FilterPatterns[i];
    FontFileFilter.patterns[i] = FilterPatterns[i];
    strcpy(FilterPatterns[i++], "*.*");
    FontFileFilter.current = i - 1;
    FontFileFilter.count = i;
    CursorFileFilter.current = i - 1;
    CursorFileFilter.count = i;

    memory_fill(&wor, 0, sizeof(wor));
    wor.view_symtab = app_symtable->symtable_create(0);
    wor.view_enter = 0;
    wor.view_loop = 0;
    wor.view_exit = 0;
    wor.fonts_window = NULL;
    wor.scripts_disabled_window = NULL;
    wor.fonts_window_rect.x = 0;
    wor.fonts_window_rect.y = 0;
    wor.fonts_window_rect.width = 100;
    wor.fonts_window_rect.height = 100;
    wor.template_count = 0;
    wor.message_count = 0;
    return 0;
}

/* Frees the cursor, the fonts, the view's symbol table and the Fonts and Scripts Disabled windows.
   The view's script handles are only zeroed, and the templates' are left as they are. */
void __cdecl wor_Terminate(void)
{
    wor_CursorFree();
    wor_FontFree(1);
    app_symtable->symtable_free(wor.view_symtab);
    wor.view_enter = 0;
    wor.view_loop = 0;
    wor.view_exit = 0;
    if (wor.fonts_window != NULL) {
        app_gui->winobj_free(&wor.fonts_window);
    }
    if (wor.scripts_disabled_window != NULL) {
        app_gui->winobj_free(&wor.scripts_disabled_window);
    }
}

/* Loads the script file dir+file, compiles it as "Global Init Script", starts it, runs the script
   threads once with an environment of zeros and frees the code again. Returns 0, also where the
   file does not load or compile. */
int __cdecl wor_GlobalInitScriptRun(char *dir, char *file)
{
    wor_script_env env;
    char path[264];
    int code;
    void *data;
    int size;

    sprintf(path, "%s%s", dir, file);
    if (app_resource->load(&data, &size, path) == 0) {
        code = app_script->code_create(data, 0, "Global Init Script", size, 0);
        if (code != 0) {
            memset(&env, 0, sizeof(env));
            app_script->code_run(code, 0);
            app_script->code_run_threads(&env, 0);
            app_script->code_free(code);
        }
        app_resource->free(&data);
    }
    return 0;
}

/* Reads the settings file dir+file, or, where either is NULL, the one the user picks in the "Load
   Settings..." requester, which stays in SettingsDir and SettingsFile. Returns wor_SettingsRead's
   result, or -1 where the requester returns non-zero. */
int __cdecl wor_SettingsLoad(char *dir, char *file)
{
    if (dir != NULL && file != NULL) {
        return wor_SettingsRead(dir, file);
    }
    if (app_gui->dialog.get_file(NULL, "^f02Load Settings...", SettingsDir, SettingsFile,
                                 &SettingsFileFilter, SettingsDir, SettingsFile) == 0) {
        return wor_SettingsRead(SettingsDir, SettingsFile);
    }
    return -1;
}

/* Writes the settings to the file the user picks in the "Save Settings..." requester, which stays
   in SettingsDir and SettingsFile. Returns wor_SettingsWrite's result, or -1 where the requester
   returns non-zero. */
int __cdecl wor_SettingsSave(void)
{
    if (app_gui->dialog.get_file(NULL, "^f02Save Settings...", SettingsDir, SettingsFile,
                                 &SettingsFileFilter, SettingsDir, SettingsFile) == 0) {
        return wor_SettingsWrite(SettingsDir, SettingsFile);
    }
    return -1;
}

/* Adds the objects of dir+file to the view, or, where either is NULL, those of the file the user
   picks in the "Load Object..." requester, which stays in ObjectDir and ObjectFile. Returns
   wor_ObjectRead's result, or -1 where the requester returns non-zero. */
int __cdecl wor_ObjectLoad(char *dir, char *file)
{
    if ((dir != NULL && file != NULL) ||
        app_gui->dialog.get_file(NULL, "^f02Load Object...", ObjectDir, ObjectFile,
                                 &ObjectFileFilter, ObjectDir, ObjectFile) == 0) {
        if (dir != NULL && file != NULL) {
            return wor_ObjectRead(dir, file);
        }
        return wor_ObjectRead(ObjectDir, ObjectFile);
    }
    return -1;
}

/* Writes the selected objects to dir+file, or, where either is NULL, to the file the user picks in
   the "Save Selected Objects..." requester, which stays in ObjectDir and ObjectFile. Returns
   wor_SelectedObjectsWrite's result, or -1 where the requester returns non-zero. */
int __cdecl wor_SelectedObjectsSave(char *dir, char *file)
{
    if ((dir != NULL && file != NULL) ||
        app_gui->dialog.get_file(NULL, "^f02Save Selected Objects...", ObjectDir, ObjectFile,
                                 &ObjectFileFilter, ObjectDir, ObjectFile) == 0) {
        if (dir != NULL && file != NULL) {
            return wor_SelectedObjectsWrite(dir, file);
        }
        return wor_SelectedObjectsWrite(ObjectDir, ObjectFile);
    }
    return -1;
}

/* Empties the current view: stops every running script, starts a new view symbol table, forgets the
   underlay and the overlay, and frees all objects and the view's and the templates' scripts. ViewDir
   and ViewFile stay. Returns 0. */
int __cdecl wor_ViewClear(void)
{
    int i;

    app_script->code_stop_owner(CODE_ANY);
    if (wor.view_symtab != 0) {
        app_symtable->symtable_free(wor.view_symtab);
    }
    wor.view_symtab = app_symtable->symtable_create(0);
    wor.underlay_dir[0] = '\0';
    wor.underlay_file[0] = '\0';
    wor.overlay_dir[0] = '\0';
    wor.overlay_file[0] = '\0';
    obj_ObjectFreeAll();
    if (wor.view_enter != 0) {
        app_script->code_free(wor.view_enter);
    }
    if (wor.view_loop != 0) {
        app_script->code_free(wor.view_loop);
    }
    if (wor.view_exit != 0) {
        app_script->code_free(wor.view_exit);
    }
    wor.view_enter = 0;
    wor.view_loop = 0;
    wor.view_exit = 0;
    for (i = 0; i < wor.template_count; i++) {
        if (wor.template_enter[i] != 0) {
            app_script->code_free(wor.template_enter[i]);
        }
        if (wor.template_loop[i] != 0) {
            app_script->code_free(wor.template_loop[i]);
        }
        if (wor.template_exit[i] != 0) {
            app_script->code_free(wor.template_exit[i]);
        }
        wor.template_enter[i] = 0;
        wor.template_loop[i] = 0;
        wor.template_exit[i] = 0;
    }
    wor.template_count = 0;
    return 0;
}

/* Has the user pick a view in the "Load View..." requester and makes it the one the editor loads
   next (ViewSet); it reads nothing itself. Returns -1 whether a view was picked or not. */
int __cdecl wor_ViewLoad(void)
{
    if (app_gui->dialog.get_file(NULL, "^f02Load View...", ViewDir, ViewFile, &ViewFileFilter,
                                 ViewDir, ViewFile) == 0) {
        ViewSet(ViewDir, ViewFile, 0);
    }
    return -1;
}

/* Adds the view file dir+file to the current view as a template: its objects, and its scripts while
   fewer than 10 templates are loaded. Returns wor_ViewRead's result. */
int __cdecl wor_ViewAppend(char *dir, char *file)
{
    return wor_ViewRead(dir, file, 1, 0);
}

/* Replaces the current view with the view file dir+file. The old view's exit script and then each
   template's run first, each until it has finished, with RunFrame called meanwhile; where that
   returns non-zero (a quit was requested) the function returns -1 and loads nothing. Once the file
   is read, it logs the time, shows the mouse, starts the templates' enter scripts and the view's,
   and runs one frame. While the Scripts Disabled window is open no exit or enter script runs.
   Returns wor_ViewRead's result. */
int __cdecl wor_ViewLoadFile(char *dir, char *file)
{
    int status = 0;
    int i;
    clock_t start_time;
    clock_t end_time;

    if (wor.scripts_disabled_window == NULL) {
        if (wor.view_exit != 0) {
            app_script->code_run(wor.view_exit, VIEW_EXIT_OWNER);
            do {
                if (RunFrame(RUN_FRAME_MOUSE_DISABLED) != 0) {
                    return -1;
                }
            } while (app_script->code_is_owner_running(VIEW_EXIT_OWNER) != 0);
        }
        for (i = 0; i < wor.template_count; i++) {
            if (wor.template_exit[i] != 0) {
                app_script->code_run(wor.template_exit[i], VIEW_EXIT_OWNER);
                do {
                    if (RunFrame(RUN_FRAME_MOUSE_DISABLED) != 0) {
                        return -1;
                    }
                } while (app_script->code_is_owner_running(VIEW_EXIT_OWNER) != 0);
            }
        }
    }

    start_time = clock();
    status = wor_ViewRead(dir, file, 0, 0);
    if (status == 0) {
        end_time = clock();
        log_printf("Time to load %s: %1.3f\n", file, (end_time - start_time) / 1000.0f);
        app_mouse->Show();
        if (wor.scripts_disabled_window == NULL) {
            for (i = 0; i < wor.template_count; i++) {
                if (wor.template_enter[i] != 0) {
                    app_script->code_run(wor.template_enter[i], VIEW_ENTER_OWNER);
                }
            }
            if (wor.view_enter != 0) {
                app_script->code_run(wor.view_enter, VIEW_ENTER_OWNER);
            }
        }
        RunFrame(RUN_FRAME_MOUSE_DISABLED);
    }
    return status;
}

/* Writes the view to the file the user picks in the "Save View..." requester, which stays in ViewDir
   and ViewFile. Where that is another file than the current view's it first asks "Overwrite existing
   file?", whether or not the file exists. Returns wor_ViewWrite's result, or -1 where the requester
   or the question returns non-zero. */
int __cdecl wor_ViewSave(void)
{
    char old_dir[200];
    char old_file[64];

    strcpy(old_dir, ViewDir);
    strcpy(old_file, ViewFile);
    if (app_gui->dialog.get_file(NULL, "^f02Save View...", ViewDir, ViewFile, &ViewFileFilter,
                                 ViewDir, ViewFile) == 0) {
        /* note: an answer of No leaves ViewDir and ViewFile on the file that was not written */
        if ((_strcmpi(old_dir, ViewDir) == 0 && _strcmpi(old_file, ViewFile) == 0) ||
            app_gui->dialog.request(NULL, "^f02System Request", "^f01Yes", "^f01No", NULL, 'y',
                                    'n', 0, "^f01Overwrite existing file?") == 0) {
            return wor_ViewWrite(ViewDir, ViewFile);
        }
    }
    return -1;
}

/* Starts the view's loop script and every template's, unless one started earlier still runs or the
   Scripts Disabled window is open. First waits until no message window is counted as open
   (wor.message_count). */
void __cdecl wor_LoopScriptsRun(void)
{
    int i;

    while (wor.message_count != 0) {
        app_timer->wait(POLL_TICKS);
    }
    if (app_script->code_is_owner_running(VIEW_LOOP_OWNER) == 0 &&
        wor.scripts_disabled_window == NULL) {
        if (wor.view_loop != 0) {
            app_script->code_run(wor.view_loop, VIEW_LOOP_OWNER);
        }
        for (i = 0; i < wor.template_count; i++) {
            if (wor.template_loop[i] != 0) {
                app_script->code_run(wor.template_loop[i], VIEW_LOOP_OWNER);
            }
        }
    }
}

/* Opens the small "Scripts Disabled" window, or redraws it where it is open (disable non-zero), or
   closes it (0); SCRIPTS_TOGGLE closes it where it is open and opens it where it is not. While it
   is open, the view's and the templates' enter, loop and exit scripts are not started. */
void __cdecl wor_ScriptsDisable(int disable)
{
    if (disable == SCRIPTS_TOGGLE) {
        disable = wor.scripts_disabled_window == NULL;
    }
    if (disable) {
        if (wor.scripts_disabled_window == NULL) {
            app_gui->create_window(&wor.scripts_disabled_window, GUI_TYPE_WINDOW, NULL, 20, 20, 150,
                                   20, wor_ScriptsDisableProc, NULL,
                                   GUI_WINDOW_DRAG | GUI_WINDOW_CLOSE_BUTTON, NULL, NULL,
                                   "^f02Scripts Disabled");
        }
        app_gui->winobj_draw(wor.scripts_disabled_window, NULL, 0);
        app_gui->winobj_refresh(wor.scripts_disabled_window, NULL, 0);
    } else if (wor.scripts_disabled_window != NULL) {
        app_gui->winobj_free(&wor.scripts_disabled_window);
    }
}

/* Callback of the Scripts Disabled window: its close box frees the window, which enables the
   scripts again. Returns 0. */
int __cdecl wor_ScriptsDisableProc(void *win, int event, int code, void *user, void *p5, int p6, int p7, int p8)
{
    switch (event) {
    case GUI_MSG_ACTION:
        if (code == GUI_ACTION_CLOSE) {
            app_gui->winobj_free(&wor.scripts_disabled_window);
        }
        break;
    }
    return 0;
}

/* Lets the user edit the view's enter (which 0), exit (1) or loop script (2), or a script file (3)
   picked in the "Edit Script File..." requester, which stays in ScriptDir and ScriptFile. Any other
   value does nothing. */
void __cdecl wor_CodeEdit(int which)
{
    switch (which) {
    case 0:
        swe_CodeEdit(&wor.view_enter, wor.view_symtab, "View Enter", "^f02Edit Enter Code");
        break;
    case 1:
        swe_CodeEdit(&wor.view_exit, wor.view_symtab, "View Exit", "^f02Edit Exit Code");
        break;
    case 2:
        swe_CodeEdit(&wor.view_loop, wor.view_symtab, "View Loop", "^f02Edit Loop Code");
        break;
    case 3:
        if (app_gui->dialog.get_file(NULL, "^f02Edit Script File...", ScriptDir, ScriptFile,
                                     &ScriptFileFilter, ScriptDir, ScriptFile) == 0) {
            swe_FileEdit(ScriptDir, ScriptFile);
        }
        break;
    }
}

/* Has the user pick the view's overlay template (overlay non-zero) or its underlay template (0).
   The choice is only kept for wor_ViewWrite to save with the view: nothing is loaded. */
void __cdecl wor_TemplateSet(int overlay)
{
    if (overlay) {
        app_gui->dialog.get_file(NULL, "^f02Set Overlay Template...", wor.overlay_dir,
                                 wor.overlay_file, &ViewFileFilter, wor.overlay_dir, wor.overlay_file);
    } else {
        app_gui->dialog.get_file(NULL, "^f02Set Underlay Template...", wor.underlay_dir,
                                 wor.underlay_file, &ViewFileFilter, wor.underlay_dir, wor.underlay_file);
    }
}

/* Reads the view file dir+file: the underlay template, the objects, the enter, loop and exit
   scripts and the overlay template. A template is a view file too, read by this function with append
   and quiet set.
   append 0: the file becomes the current view. ViewDir and ViewFile name it even where it does not
   open; the old view is emptied only once it is open.
   append non-zero: the objects are added to the view, and the scripts are kept as one more
   template's, or freed where 10 templates are loaded.
   quiet non-zero leaves out the busy cursor and the update of the objects' links.
   Returns 0, or -1 with a message (quiet or not) where the file does not open; a template that does
   not open changes nothing in the result. */
int __cdecl wor_ViewRead(char *dir, char *file, int append, int quiet)
{
    void *fp;
    int code;
    char template_file[64];
    char path[264];
    char template_dir[200];

    if (!quiet) {
        wor_CursorSet(CURSOR_BUSY);
    }
    if (!append) {
        strcpy(ViewDir, dir);
        strcpy(ViewFile, file);
    }
    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "rb");
    if (fp != NULL) {
        if (!append) {
            wor_ViewClear();
        }

        /* the SWEETVIEW line, then the underlay's */
        app_file->gets(fp, ViewLine, 199);
        app_file->gets(fp, ViewLine, 199);
        template_dir[0] = '\0';
        template_file[0] = '\0';
        sscanf(ViewLine, "%s %s", template_dir, template_file);
        if (template_file[0] != '\0') {
            wor_ViewRead(template_dir, template_file, 1, 1);
        }
        if (!append) {
            strcpy(wor.underlay_dir, template_dir);
            strcpy(wor.underlay_file, template_file);
        }

        obj_ObjectLoadList(fp, wor.view_symtab, append);
        ShowAutoHideObjects(0);

        if (!append) {
            wor.view_enter = app_script->code_load(fp, wor.view_symtab);
            wor.view_loop = app_script->code_load(fp, wor.view_symtab);
            wor.view_exit = app_script->code_load(fp, wor.view_symtab);
        } else if (wor.template_count < 10) {
            wor.template_enter[wor.template_count] = app_script->code_load(fp, wor.view_symtab);
            wor.template_loop[wor.template_count] = app_script->code_load(fp, wor.view_symtab);
            wor.template_exit[wor.template_count] = app_script->code_load(fp, wor.view_symtab);
            wor.template_count++;
        } else {
            code = app_script->code_load(fp, wor.view_symtab);
            if (code != 0) {
                app_script->code_free(code);
            }
            code = app_script->code_load(fp, wor.view_symtab);
            if (code != 0) {
                app_script->code_free(code);
            }
            code = app_script->code_load(fp, wor.view_symtab);
            if (code != 0) {
                app_script->code_free(code);
            }
        }

        ViewLine[0] = '\0';
        app_file->gets(fp, ViewLine, 199);
        template_dir[0] = '\0';
        template_file[0] = '\0';
        sscanf(ViewLine, "%s %s", template_dir, template_file);
        if (template_file[0] != '\0') {
            wor_ViewRead(template_dir, template_file, 1, 1);
        }
        if (!append) {
            strcpy(wor.overlay_dir, template_dir);
            strcpy(wor.overlay_file, template_file);
        }
        app_file->close(fp);

        if (!quiet) {
            obj_ObjectUpdateLinks();
        }
        if (!quiet) {
            wor_CursorSet(CURSOR_NORMAL);
        }
        return 0;
    }

    native_printf("Can't load view %s", path);
    if (!quiet) {
        wor_CursorSet(CURSOR_NORMAL);
    }
    return -1;
}

/* Writes the current view to dir+file, in the form wor_ViewRead reads; ViewDir and ViewFile name
   that file from then on, even where it does not open. Returns 0, or -1 where it does not open. */
int __cdecl wor_ViewWrite(char *dir, char *file)
{
    void *fp;
    char path[264];

    /* note: wor_ViewSave passes ViewDir and ViewFile themselves: each is copied onto itself */
    strcpy(ViewDir, dir);
    strcpy(ViewFile, file);
    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "wb");
    if (fp == NULL) {
        return -1;
    }
    app_file->printf(fp, "SWEETVIEW\t1\t0\n");
    app_file->printf(fp, "%s %s \n", wor.underlay_dir, wor.underlay_file);
    wor_CursorSet(CURSOR_BUSY);
    obj_ObjectSaveList(fp, 1, 1);
    wor_CursorSet(CURSOR_NORMAL);
    app_script->code_save(fp, wor.view_enter, 3);
    app_script->code_save(fp, wor.view_loop, 3);
    app_script->code_save(fp, wor.view_exit, 3);
    app_file->printf(fp, "%s %s \n", wor.overlay_dir, wor.overlay_file);
    app_file->close(fp);
    return 0;
}

/* Script native: loads the cursor file dir+file, or, where either is NULL, the one the user picks in
   the "Load Cursor..." requester, which stays in CursorDir and CursorFile. Returns wor_CursorRead's
   result, or -1 where the requester returns non-zero. */
int __cdecl wor_CursorLoad(char *dir, char *file)
{
    if (file != NULL && dir != NULL) {
        return wor_CursorRead(dir, file);
    }
    if (app_gui->dialog.get_file(NULL, "^f02Load Cursor...", CursorDir, CursorFile,
                                 &CursorFileFilter, CursorDir, CursorFile) == 0) {
        return wor_CursorRead(CursorDir, CursorFile);
    }
    return -1;
}

/* Script native: frees the cursor file and its bitmap, where there are any, and sets
   wor.cursor_count to 0. wor.cursor_frame keeps its value. */
void __cdecl wor_CursorFree(void)
{
    wor.cursor_count = 0;
    if (wor.cursor_anim != NULL) {
        app_animres->close(&wor.cursor_anim);
    }
    if (wor.cursor_bitmap != NULL) {
        app_bitmap->free(&wor.cursor_bitmap);
    }
}

/* Makes a frame of the cursor file the mouse pointer, its hot spot in the middle. A negative frame
   draws the current one again; the current one's own number does nothing. Returns the frame that was
   current before, or 0 where no cursor file or no cursor bitmap is loaded. */
int __cdecl wor_CursorSet(int frame)
{
    int old_frame = wor.cursor_frame;
    bitmap_clip_rect rect;

    if (wor.cursor_anim == NULL) {
        return 0;
    }
    if (wor.cursor_bitmap == NULL) {
        return 0;
    }
    if (frame != wor.cursor_frame) {
        if (frame >= 0) {
            wor.cursor_frame = frame;
        }
        bitmap_clear(wor.cursor_bitmap, wor.cursor_bitmap->format == BITMAP_FORMAT_PALETTE
                                       ? SPRITE_TRANSPARENT_INDEX
                                       : 0);
        rect.x = rect.y = 0;
        rect.width = app_animres->get_width(wor.cursor_anim, wor.cursor_frame);
        rect.height = app_animres->get_height(wor.cursor_anim, wor.cursor_frame);
        if ((uint)rect.width > wor.cursor_bitmap->width) {
            rect.width = wor.cursor_bitmap->width;
        }
        if ((uint)rect.height > wor.cursor_bitmap->height) {
            rect.height = wor.cursor_bitmap->height;
        }
        app_animres->draw(wor.cursor_anim, wor.cursor_bitmap, NULL, 0, 0, 0xffffffff, 0,
                          wor.cursor_frame, ANIMRES_DRAW_OPAQUE, NULL);
        app_mouse->SetPointerImage(wor.cursor_bitmap, &rect, rect.width / 2, rect.height / 2);
    }
    return old_frame;
}

/* Script native: adds the font file dir+file to the loaded ones, or, where either is NULL, the one
   the user picks in the "Load Font..." requester. Returns wor_FontRead's result, or -1 where the
   requester returns non-zero. */
int __cdecl wor_FontLoad(char *dir, char *file)
{
    if (file != NULL && dir != NULL) {
        return wor_FontRead(dir, file);
    }
    /* note: with 10 fonts loaded the requester is handed the entries past the end of FontDir and
       FontFile; only wor_FontRead tests the count */
    if (app_gui->dialog.get_file(NULL, "^f02Load Font...", FontDir[wor.font_count],
                                 FontFile[wor.font_count], &FontFileFilter, FontDir[wor.font_count],
                                 FontFile[wor.font_count]) == 0) {
        return wor_FontRead(FontDir[wor.font_count], FontFile[wor.font_count]);
    }
    return -1;
}

/* Script native: unloads the last font (all 0) or every font (all non-zero): closes the text
   service's fonts and, where any are left, opens those again and redraws the Fonts window if it is
   open. Returns -1 where no font was loaded, 0 where none is left, else the result of the text
   service's open. */
int __cdecl wor_FontFree(int all)
{
    int i;
    int status;

    if (wor.font_count == 0) {
        return -1;
    }
    if (all) {
        wor.font_count = 0;
    } else {
        wor.font_count--;
    }
    app_text->close(NULL);
    if (wor.font_count == 0) {
        return 0;
    }
    for (i = 0; i < wor.font_count; i++) {
        sprintf(FontPath[i], "%s%s", FontDir[i], FontFile[i]);
    }
    status = app_text->open(NULL, wor.font_count, FontPath[0], FontPath[1], FontPath[2], FontPath[3],
                            FontPath[4], FontPath[5], FontPath[6], FontPath[7], FontPath[8]);
    if (wor.fonts_window != NULL) {
        app_gui->winobj_draw(wor.fonts_window, NULL, 0);
        app_gui->winobj_refresh(wor.fonts_window, NULL, 0);
    }
    return status;
}

/* Toggles the Fonts window: frees it where it is open, else opens it at the place in
   wor.fonts_window_rect, sized to hold one sample line per loaded font, and draws it. */
void __cdecl wor_FontView(void)
{
    char line[80];
    int font;
    int width;
    int height;
    int line_width;

    if (wor.fonts_window != NULL) {
        app_gui->winobj_free(&wor.fonts_window);
    } else {
        height = 40;
        width = 20;
        for (font = 0; font < wor.font_count; font++) {
            sprintf(line, "^f%02dFont %02d ABCDEFabcdef", font, font);
            height += app_text->get_height(TEXT_DEFAULT_FONT, line);
            line_width = app_text->get_width(TEXT_DEFAULT_FONT, line) + 20;
            width = line_width > width ? line_width : width;
        }
        if (app_gui->create_window(&wor.fonts_window, GUI_TYPE_WINDOW, NULL,
                                   wor.fonts_window_rect.x, wor.fonts_window_rect.y, width, height,
                                   wor_FontViewProc, NULL,
                                   GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG |
                                       GUI_AFTER_DRAW | GUI_WINDOW_INNER_FRAME,
                                   NULL, NULL, "^f02Fonts") == 0) {
            app_gui->winobj_draw(wor.fonts_window, NULL, 0);
            app_gui->winobj_refresh(wor.fonts_window, NULL, 0);
        }
    }
}

/* Window callback of the Fonts window: its close box frees it; after each drawing of its frame it
   draws a sample line of every loaded font down the window and keeps the window's place and size on
   screen in wor.fonts_window_rect. Always returns 0. */
int __cdecl wor_FontViewProc(void *win, int event, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    char line[80];
    bitmap_clip_rect *clip;
    bitmap *bitmap;
    int font;
    int y;

    switch (event) {
    case GUI_MSG_ACTION:
        if (code == GUI_ACTION_CLOSE) {
            app_gui->winobj_free(&wor.fonts_window);
        }
        break;
    case GUI_MSG_AFTER_DRAW:
        bitmap = window->draw_bitmap;
        clip = &window->inner_draw;
        y = 4;
        for (font = 0; font < wor.font_count; font++) {
            sprintf(line, "^f%02dFont %02d ABCDEFabcdef", font, font);
            app_text->draw(TEXT_DEFAULT_FONT, bitmap, clip, clip->x + 4, clip->y + y, 0, 0, 0, clip,
                           line);
            y += app_text->get_height(TEXT_DEFAULT_FONT, line);
        }
        wor.fonts_window_rect = window->screen;
        break;
    }
    return 0;
}

/* Loads the link index from the file the "Load Index..." requester picks into IndexDir and
   IndexFile. Returns wor_IndexRead's result, or -1 where the requester returns non-zero. */
int __cdecl wor_IndexLoad(void)
{
    if (app_gui->dialog.get_file(NULL, "^f02Load Index...", IndexDir, IndexFile, &IndexFileFilter,
                                 IndexDir, IndexFile) != 0) {
        return -1;
    }
    return wor_IndexRead(IndexDir, IndexFile);
}

/* Clears IndexDir and IndexFile and frees the link index. */
void __cdecl wor_IndexFree(void)
{
    strcpy(IndexDir, "");
    strcpy(IndexFile, "");
    swe_LinkFreeIndex();
}

/* Opens the link index file in the text editor and, where that returns 0, loads the index again.
   Returns wor_IndexRead's result, or -1 where the editor returns anything else. */
int __cdecl wor_IndexEdit(void)
{
    if (swe_FileEdit(IndexDir, IndexFile) != 0) {
        return -1;
    }
    return wor_IndexRead(IndexDir, IndexFile);
}

/* Window callback of the message window: on the draw message it fills the window black with a gray
   outline and draws text, the window's user value, centred in the window's bitmap. Always returns
   0. */
int __cdecl wor_MessageProc(void *win, int event, int code, void *text, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    bitmap *bitmap;
    int width;
    int height;

    switch (event) {
    case WINOBJ_MSG_DRAW:
        bitmap = window->draw_bitmap;
        bitmap_fill_rect(bitmap, &window->draw, window->draw.x, window->draw.y, window->draw.width,
                         window->draw.height, 0xff000000);
        bitmap_draw_rect(bitmap, &window->draw, window->draw.x, window->draw.y, window->draw.width,
                         window->draw.height, 0xff808080);
        height = app_text->get_height(TEXT_DEFAULT_FONT, text);
        width = app_text->get_width(TEXT_DEFAULT_FONT, text);
        app_text->draw(TEXT_DEFAULT_FONT, bitmap, NULL, bitmap->width / 2 - width / 2,
                       bitmap->height / 2 - height / 2, -1, 0, 0, NULL, text);
        break;
    }
    return 0;
}

/* Opens a window centred on the screen, with a bitmap of its own and no frame, that shows the
   message formatted as printf does, and returns it, or NULL where the bitmap or the window cannot
   be made. MessageText holds the one text of all message windows. wor_MessageClose closes the
   window. */
void *__cdecl wor_MessageOpen(char *format, ...)
{
    bitmap *screen;
    bitmap *bitmap;
    void *win;
    va_list ap;
    int width;
    int height;

    /* note: a call that fails counts too, and nothing takes it off again */
    wor.message_count++;
    screen = app_video->GetBitmap();
    va_start(ap, format);
    vsprintf(MessageText, format, ap);
    va_end(ap);
    height = app_text->get_height(TEXT_DEFAULT_FONT, MessageText);
    width = app_text->get_width(TEXT_DEFAULT_FONT, MessageText);
    width = width + 50 < 200 ? 200 : width + 50;
    height = height + 50 < 75 ? 75 : height + 50;
    if (app_bitmap->alloc(&bitmap, width, height, BITMAP_TYPE_RGB565) == 0) {
        if (app_gui->create_window(&win, GUI_TYPE_WINDOW, NULL, screen->width / 2 - width / 2,
                                   screen->height / 2 - height / 2, width, height, wor_MessageProc,
                                   MessageText, GUI_WINDOW_NO_FRAME, NULL, bitmap, "") == 0) {
            app_gui->winobj_draw(win, NULL, 0);
            app_gui->winobj_refresh(win, NULL, 0);
            return win;
        }
        app_bitmap->free(&bitmap);
    }
    return NULL;
}

/* Closes a window that wor_MessageOpen returned, frees its bitmap and refreshes the whole
   screen; NULL does nothing. Always returns 0. */
int __cdecl wor_MessageClose(void *win)
{
    winobj *window = win;
    bitmap *bitmap;

    if (win != NULL) {
        bitmap = window->draw_bitmap;
        app_gui->winobj_free(&win);
        app_bitmap->free(&bitmap);
        app_gui->winobj_refresh(NULL, NULL, 0);
        wor.message_count--;
    }
    return 0;
}

/* Reads the settings file dir+file, as wor_SettingsWrite writes it: loads the cursor it names, drops
   every loaded font and loads the ones it lists, and loads the link index it names. Returns 0
   whatever of these fails, or -103 where the file does not open. */
int __cdecl wor_SettingsRead(char *dir, char *file)
{
    char path[268];
    char line[200];
    void *fp;
    int font_count;
    int i;

    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "rb");
    if (fp == NULL) {
        return -103;
    }

    app_file->gets(fp, line, 199);
    CursorDir[0] = '\0';
    app_file->gets(fp, line, 199);
    sscanf(line, "%s %s", CursorDir, CursorFile);
    if (CursorDir[0] != '\0') {
        wor_CursorRead(CursorDir, CursorFile);
    }

    app_file->gets(fp, line, 199);
    sscanf(str_SkipTokens(line, 1), "%d", &font_count);
    wor_FontFree(1);
    /* note: nothing holds the count to the 10 entries of FontDir and FontFile */
    for (i = 0; i < font_count; i++) {
        app_file->gets(fp, line, 199);
        sscanf(line, "%s %s", FontDir[i], FontFile[i]);
        wor_FontRead(FontDir[i], FontFile[i]);
    }

    app_file->gets(fp, line, 199);
    IndexDir[0] = '\0';
    app_file->gets(fp, line, 199);
    sscanf(line, "%s %s", IndexDir, IndexFile);
    if (IndexDir[0] != '\0') {
        wor_IndexRead(IndexDir, IndexFile);
    }
    app_file->close(fp);
    return 0;
}

/* Writes the settings file dir+file that wor_SettingsRead reads: a CURSOR line and under it
   CursorDir and CursorFile (an empty line without a cursor), a FONT line with the font count and
   under it a line per font, and an INDEX line with IndexDir and IndexFile under it. Returns 0, or
   -104 with a message printed where the file does not open. */
int __cdecl wor_SettingsWrite(char *dir, char *file)
{
    char path[268];
    char indent_text[80];
    void *fp;
    int i;
    int indent = 1;

    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "wb");
    if (fp == NULL) {
        native_printf("Can't open file %s for output", path);
        return -104;
    }

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, "\t");
    }
    app_file->printf(fp, "%sCURSOR\n", indent_text);
    if (wor.cursor_count != 0) {
        app_file->printf(fp, "%s\t%s %s\n", indent_text, CursorDir, CursorFile);
    } else {
        app_file->printf(fp, "\n");
    }
    app_file->printf(fp, "%sFONT %d\n", indent_text, wor.font_count);
    for (i = 0; i < wor.font_count; i++) {
        app_file->printf(fp, "%s\t%s %s\n", indent_text, FontDir[i], FontFile[i]);
    }
    app_file->printf(fp, "%sINDEX\n", indent_text);
    app_file->printf(fp, "%s\t%s %s\n", indent_text, IndexDir, IndexFile);
    app_file->close(fp);
    return 0;
}

/* Loads the objects of the file dir+file with wor.view_symtab as their symbol table and updates every
   object's links, the busy cursor up meanwhile. Returns 0, or -1 where the file does not open. */
int __cdecl wor_ObjectRead(char *dir, char *file)
{
    char path[264];
    void *fp;

    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "rb");
    if (fp == NULL) {
        return -1;
    }
    wor_CursorSet(CURSOR_BUSY);
    obj_ObjectLoadList(fp, wor.view_symtab, 0);
    app_file->close(fp);
    obj_ObjectUpdateLinks();
    wor_CursorSet(CURSOR_NORMAL);
    return 0;
}

/* Writes the selected objects to the file dir+file, the busy cursor up meanwhile. Returns 0, or -1
   where the file does not open. */
int __cdecl wor_SelectedObjectsWrite(char *dir, char *file)
{
    char path[264];
    void *fp;

    sprintf(path, "%s%s", dir, file);
    fp = app_file->open(path, "wb");
    if (fp == NULL) {
        return -1;
    }
    wor_CursorSet(CURSOR_BUSY);
    obj_ObjectSaveList(fp, 1, 0);
    wor_CursorSet(CURSOR_NORMAL);
    app_file->close(fp);
    return 0;
}

/* Replaces the cursor animation by the file dir+file, copies the two into CursorDir and CursorFile,
   gives the cursor a bitmap of 100 by 130 pixels, shows the current frame and stores the file's
   frame count in wor.cursor_count. Returns the result of opening the file; the rest is done whatever it
   is. */
int __cdecl wor_CursorRead(char *dir, char *file)
{
    char path[268];
    int status;

    wor_CursorFree();
    sprintf(path, "%s%s", dir, file);
    strcpy(CursorDir, dir);
    strcpy(CursorFile, file);
    if (wor.cursor_anim != NULL) {
        app_animres->close(&wor.cursor_anim);
    }
    status = app_animres->open(&wor.cursor_anim, path);
    app_bitmap->alloc(&wor.cursor_bitmap, 100, 130, BITMAP_TYPE_RGBA8888);
    wor_CursorSet(-1);
    wor.cursor_count = app_animres->get_count(wor.cursor_anim);
    return status;
}

/* Adds the font file dir+file to the loaded fonts, reopens the text service with all of them and
   redraws the Fonts window where it is open. It leaves FontDir and FontFile, from which wor_FontFree
   builds the paths again, to its caller. Returns the text service's open result (the font stays
   counted where that is an error), or -1 with 10 fonts loaded. */
int __cdecl wor_FontRead(char *dir, char *file)
{
    int status;

    if (wor.font_count >= 10) {
        return -1;
    }
    sprintf(FontPath[wor.font_count], "%s%s", dir, file);
    wor.font_count++;
    app_text->close(NULL);
    /* note: nine paths are passed, so with ten fonts the text service reads an argument too many */
    status = app_text->open(NULL, wor.font_count, FontPath[0], FontPath[1], FontPath[2], FontPath[3],
                            FontPath[4], FontPath[5], FontPath[6], FontPath[7], FontPath[8]);
    if (wor.fonts_window != NULL) {
        app_gui->winobj_draw(wor.fonts_window, NULL, 0);
        app_gui->winobj_refresh(wor.fonts_window, NULL, 0);
    }
    return status;
}

/* Copies dir and file into IndexDir and IndexFile and loads the link index from that file. Returns
   swe_LinkLoadIndex's result. */
int __cdecl wor_IndexRead(char *dir, char *file)
{
    strcpy(IndexDir, dir);
    strcpy(IndexFile, file);
    return swe_LinkLoadIndex(dir, file);
}

/* Returns ViewFile, the file name of the current view. */
char *__cdecl wor_ViewGetFile(void)
{
    return ViewFile;
}
