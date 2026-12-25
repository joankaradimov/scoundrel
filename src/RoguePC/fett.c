#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* fett: a frame of the front end's menus, which FettMain_FruteLoop has run again and again through
   RunEditorFrame. RunFrame gives the script threads their time, refreshes the screen from display_bitmap,
   reads mouse, joystick and keyboard, hands the input to the gui and draws the view's objects. The module
   keeps what goes with that: the input of the frame, the clock in milliseconds, and the history of the last
   ten views with the one to load next; scripts reach much of it through the natives here. It also has the
   check for the program's CD, and the callbacks of the menus of Sweet's view editor, which this program
   never makes, since EditorEnabled is always 0. */

/* the rate the users of the timer service's clock take it to have; the clock itself runs about 4 percent faster (timer_tick) */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif

/* swe_GuiInitialize's and the menus' callbacks: the events */
#ifndef GUI_MSG_BUTTON_DOWN
#define GUI_MSG_BUTTON_DOWN 1
#endif
#ifndef GUI_MSG_MOUSE_MOVE
#define GUI_MSG_MOUSE_MOVE 2
#endif
#ifndef GUI_MSG_KEY
#define GUI_MSG_KEY 3
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_BUTTON_UP
#define GUI_MSG_BUTTON_UP 15
#endif

/* RunFrame's flags: MouseDisabled is set while the GUI handles the frame's input */
#ifndef RUN_FRAME_MOUSE_DISABLED
#define RUN_FRAME_MOUSE_DISABLED 0x1
#endif

/* ViewFlags: the view's clock starts at 100000 ms, not at 0. ViewForward and ViewBackward set it, and a script
   can hand it to ViewGoto. */
#ifndef VIEWGOTO_FLAG_norestart
#define VIEWGOTO_FLAG_norestart 0x1
#endif

/* the owner that stands for every owner */
#ifndef CODE_ANY
#define CODE_ANY (-1)
#endif

#ifndef BITMAP_TYPE_SCREEN
#define BITMAP_TYPE_SCREEN (-1)   /* the screen's own pixel size and format */
#endif

#ifndef TEXT_SETVAL_source_text
#define TEXT_SETVAL_source_text 2
#endif

/* the values obj_ObjectSetVal sets, by the names the program gives its scripts */
#ifndef OBJECT_SETVAL_enable
#define OBJECT_SETVAL_enable 0x102
#endif
#ifndef OBJECT_SETVAL_back_color
#define OBJECT_SETVAL_back_color 0x105
#endif

#ifndef CURSOR_NORMAL
#define CURSOR_NORMAL 0
#endif
#ifndef CURSOR_BUSY
#define CURSOR_BUSY 2
#endif

#ifndef LAYER_FRONT
#define LAYER_FRONT 0
#endif
#ifndef LAYER_BACK
#define LAYER_BACK 1
#endif
#ifndef LAYER_UP
#define LAYER_UP 2
#endif
#ifndef LAYER_DOWN
#define LAYER_DOWN 3
#endif

#ifndef OBJECT_ACTION_NONE
#define OBJECT_ACTION_NONE 0
#endif
#ifndef OBJECT_ACTION_LINK
#define OBJECT_ACTION_LINK 1
#endif
#ifndef OBJECT_ACTION_CODE
#define OBJECT_ACTION_CODE 2
#endif

#ifndef DEBUG_SHOW_TOGGLE
#define DEBUG_SHOW_TOGGLE 2
#endif
#ifndef SCRIPTS_TOGGLE
#define SCRIPTS_TOGGLE 2
#endif

/* The view history is a ring: a position's entry is at its remainder by this. */
#ifndef VIEW_HISTORY_SIZE
#define VIEW_HISTORY_SIZE 10
#endif

/* ViewSet: the view takes the place of the history's current entry. */
#ifndef VIEWGOTO_FLAG_nohistory
#define VIEWGOTO_FLAG_nohistory 0x2
#endif

/* The mode of ViewForward and ViewBackward: only say whether there is such an entry. */
#ifndef VIEW_STEP_TEST
#define VIEW_STEP_TEST (-1)
#endif

/* The same: step, and close the way back to the entry that was left. */
#ifndef VIEW_STEP_NO_RETURN
#define VIEW_STEP_NO_RETURN 1
#endif

/* ViewGetNext: look past the forward limit, up to the newest entry. */
#ifndef VIEW_NEXT_PAST_LIMIT
#define VIEW_NEXT_PAST_LIMIT 0x1
#endif

/* The bits of ctl_JoystickRead, and how far an axis has to be from 0 to count. */
#ifndef JOY_up
#define JOY_up 0x1
#endif
#ifndef JOY_right
#define JOY_right 0x2
#endif
#ifndef JOY_down
#define JOY_down 0x4
#endif
#ifndef JOY_left
#define JOY_left 0x8
#endif
#ifndef JOY_but1
#define JOY_but1 0x10
#endif
#ifndef JOY_but2
#define JOY_but2 0x20
#endif
#ifndef JOYSTICK_THRESHOLD
#define JOYSTICK_THRESHOLD 50
#endif

/* The answers of WhichController. */
#ifndef DEVICE_UNKNOWN
#define DEVICE_UNKNOWN (-1)
#endif
#ifndef DEVICE_JOYSTICK
#define DEVICE_JOYSTICK 0
#endif
#ifndef DEVICE_MOUSE
#define DEVICE_MOUSE 1
#endif
#ifndef DEVICE_KEYBOARD
#define DEVICE_KEYBOARD 2
#endif

#ifndef KEY_TAB
#define KEY_TAB 0x9
#endif
#ifndef KEY_RETURN
#define KEY_RETURN 0xd
#endif
#ifndef KEY_up
#define KEY_up 0x148
#endif
#ifndef KEY_left
#define KEY_left 0x14b
#endif
#ifndef KEY_right
#define KEY_right 0x14d
#endif
#ifndef KEY_down
#define KEY_down 0x150
#endif

#ifndef SEEK_END
#define SEEK_END 2
#endif
#ifndef DRIVE_CDROM
#define DRIVE_CDROM 5
#endif

/* wor_GetCurrentDisk looks for BUNDLE.000 up to one less than this. */
#ifndef DISK_BUNDLE_COUNT
#define DISK_BUNDLE_COUNT 10
#endif

/* The big-endian 32-bit number in the four bytes at p, as a bundle file's header stores its fields. */
#ifndef BUNDLE_BE32
#define BUNDLE_BE32(p) (((uint)(uchar)(p)[0] << 24) | ((uint)(uchar)(p)[1] << 16) | ((uint)(uchar)(p)[2] << 8) \
                        | (uint)(uchar)(p)[3])
#endif

/* bundle_config's options: one more search path, and the end of the list. */
#ifndef BUNDLE_CONFIG_END
#define BUNDLE_CONFIG_END 0
#endif
#ifndef BUNDLE_CONFIG_SEARCH_PATH
#define BUNDLE_CONFIG_SEARCH_PATH 6
#endif

/* The file whose size CheckCD tests, and that size. */
#ifndef CD_CHECK_FILE
#define CD_CHECK_FILE "rogue\\images\\zScrnWipePageflip.TGA"
#endif
#ifndef CD_CHECK_FILE_SIZE
#define CD_CHECK_FILE_SIZE 11534336
#endif

/* Starts the front end up: resets the frame, clock, input and view state, allocates the display
   bitmap and, where that works, opens the GUI, the database, sound and view parts, loads swe.set,
   runs startup.s, hides the mouse pointer and checks the CD. A first program argument that does not
   start with '/' is the path of a view, which is made the current one; FettMain_StartupFett passes
   no such argument, and FettMain_FruteLoop sets a view of its own before its first frame. Where the
   bitmap cannot be allocated, only the message EC100 is queued. Either way the next RunEditorFrame
   that is not asked to quit chooses the edit mode. */
void __cdecl fett_module_initialize(int argc, char **argv)
{
    char drive[64];
    char ext[64];
    int width;
    int height;
    char *view_path = NULL;
    int status = 0;   /* note: never read; the program does not keep alloc's result in it either */

    (void)status;
    if (argc > 1 && argv[1][0] != '/') {
        view_path = argv[1];
    }
    app_polyglot->open(NULL, ".\\language.tab");
    app_video->GetSize(&width, &height);

    PendingRefresh.width = 0;
    ViewCurrentDir = NULL;
    ViewCurrentFile = NULL;
    ViewFlags = 0;
    EditorEnabled = 0;
    QuitRequested = 0;
    MouseDisabled = 0;
    FullRefreshCount = 0;
    mouse_deselect = 1;
    FrameCount = 0;
    TimeMs = 0;
    TimeFraction = 0;
    LastTicks = app_timer->get_time();
    EditMode = 0;

    startup_disk = 0;
    startup_disk = wor_GetCurrentDisk();
    if (startup_disk < 0) {
        startup_disk = 0;
    }

    if (app_bitmap->alloc(&display_bitmap, width, height, BITMAP_TYPE_SCREEN) == 0) {
        bitmap_clear(display_bitmap, 0);
        swe_GuiInitialize(display_bitmap, EditorEnabled);
        dbs_Initialize();
        sou_Initialize();
        wor_Initialize();
        wor_SettingsLoad("", "swe.set");
        wor_GlobalInitScriptRun("", "startup.s");
        if (FirstInitialize != 0) {
            FirstInitialize = 0;
        }
        app_mouse->Hide();
        CheckCD();
        if (view_path != NULL) {
            /* note: the drive is split off and dropped */
            _splitpath(view_path, drive, StartupViewDir, StartupViewFile, ext);
            strcat(StartupViewFile, ext);
            ViewSet(StartupViewDir, StartupViewFile, 0);
        }
        swe_DirtyRectClear();
    } else {
        native_printf("EC100: Not Enough memory for display bitmap.");
    }
    EditModePending = 1;
}

/* Runs one frame of the front end, for FettMain_FruteLoop: has the view's loop scripts started where
   they are due, runs the frame and loads the view that is waiting, if any. While EditModePending is
   set it then turns editing mode and the menu bar on where there is no object, or off where there is
   one. Returns 1, doing nothing, once a quit has been requested, else 0. */
int __cdecl RunEditorFrame(void)
{
    if (QuitRequested != 0) {
        return 1;
    }
    wor_LoopScriptsRun();
    RunFrameAndLoadView(0);
    if (EditModePending != 0) {
        EditMode = obj_ObjectCount() == 0;
        swe_MenuBarShow(EditMode);
        EditModePending = 0;
    }
    return 0;
}

/* Frees the cursor, the fonts and the view's symbol table, closes the database cache and the GUI, and
   frees the display bitmap. */
void __cdecl fett_module_terminate(void)
{
    wor_Terminate();
    dbs_Terminate();
    swe_GuiTerminate();
    app_bitmap->free(&display_bitmap);
}

/* Runs one frame: a time slice of the script threads (all stopped first where a quit has been
   requested), the refresh of the screen from the display bitmap, the reading of the mouse, the
   joystick and the keyboard, the GUI's handling of the input, the queued native_printf messages, the
   clock, and the drawing of the objects into the bitmap, which the next refresh shows. With
   RUN_FRAME_MOUSE_DISABLED, MouseDisabled is set while the GUI handles the input. Returns
   QuitRequested. */
int __cdecl RunFrame(uint flags)
{
    wor_script_env env;
    int rect_count;
    int index;
    bitmap_clip_rect *rect;
    int saved_mouse_disabled;
    int ticks;
    int scaled_ticks;

    if (QuitRequested != 0) {
        app_script->code_stop_owner(CODE_ANY);
    }
    env.bitmap = display_bitmap;
    env.clip = NULL;
    FrameCount++;
    env.frame = FrameCount;
    env.field_0xc = 1;
    env.mouse_x = mouse_x;
    env.mouse_y = mouse_y;
    env.mouse_buttons = mouse_b;
    app_script->code_run_threads(&env, 0);

    if (FullRefreshCount != 0) {
        app_gui->winobj_refresh(NULL, NULL, 0);
        FullRefreshCount--;
    } else {
        rect_count = swe_DirtyRectCount();
        for (index = 0; index < rect_count; index++) {
            rect = swe_DirtyRectGet(index);
            app_gui->winobj_refresh(NULL, rect, 0);
        }
    }
    swe_DirtyRectClear();
    if (PendingRefresh.width > 0 && PendingRefresh.height > 0) {
        swe_DirtyRectMerge(&PendingRefresh);
        PendingRefresh.width = 0;
    }

    prev_mouse_b = mouse_b;
    app_mouse->Read(&mouse_x, &mouse_y, &mouse_b, 0);
    rogue_mouse_ReadZ(&mouse_z, 0);
    rogue_joystick_ReadAll(&joystick_x, &joystick_y, &joystick_z, &joystick_xrot, &joystick_yrot,
                           &joystick_zrot, &joystick_pov, &joystick_b, 0);
    keyboard_key = app_keyboard->Read(0);
    keyboard_scancode = rogue_keyboard_ReadScanCode(1);
    if ((flags & RUN_FRAME_MOUSE_DISABLED) != 0) {
        saved_mouse_disabled = MouseDisabled;
        MouseDisabled = 1;
        keyboard_key = app_gui->process_input(mouse_x, mouse_y, mouse_b, keyboard_key);
        MouseDisabled = saved_mouse_disabled;
    } else {
        keyboard_key = app_gui->process_input(mouse_x, mouse_y, mouse_b, keyboard_key);
    }
    UpdateDebugBox(NULL);

    ticks = app_timer->get_time();
    if (FrameCount > 1) {
        scaled_ticks = (ticks - LastTicks) * 1000 + TimeFraction;
        TimeMs += scaled_ticks / TIMER_TICKS_PER_SECOND;
        TimeFraction = scaled_ticks % TIMER_TICKS_PER_SECOND;
    }
    LastTicks = ticks;
    obj_ObjectDrawAll(display_bitmap, NULL, TimeMs, EditMode);
    swe_DebugUpdate();
    return QuitRequested;
}

/* Runs one frame from within a scroll bar's callback: RunFrame without the reading and handling of
   input and without the queued messages, and with the clock and the drawing first, so that the
   refresh shows what was just drawn. PendingRefresh is left waiting. The argument is not read.
   Returns QuitRequested. */
int __cdecl RunScrollFrame(int unused)
{
    wor_script_env env;
    int rect_count;
    int index;
    bitmap_clip_rect *rect;
    int ticks;
    int scaled_ticks;

    ticks = app_timer->get_time();
    if (FrameCount > 1) {
        scaled_ticks = (ticks - LastTicks) * 1000 + TimeFraction;
        TimeMs += scaled_ticks / TIMER_TICKS_PER_SECOND;
        TimeFraction = scaled_ticks % TIMER_TICKS_PER_SECOND;
    }
    LastTicks = ticks;
    obj_ObjectDrawAll(display_bitmap, NULL, TimeMs, EditMode);
    swe_DebugUpdate();

    if (QuitRequested != 0) {
        app_script->code_stop_owner(CODE_ANY);
    }
    env.bitmap = display_bitmap;
    env.clip = NULL;
    FrameCount++;
    env.frame = FrameCount;
    env.field_0xc = 1;
    env.mouse_x = mouse_x;
    env.mouse_y = mouse_y;
    env.mouse_buttons = mouse_b;
    app_script->code_run_threads(&env, 0);

    if (FullRefreshCount != 0) {
        app_gui->winobj_refresh(NULL, NULL, 0);
        FullRefreshCount--;
    } else {
        rect_count = swe_DirtyRectCount();
        for (index = 0; index < rect_count; index++) {
            rect = swe_DirtyRectGet(index);
            app_gui->winobj_refresh(NULL, rect, 0);
        }
    }
    swe_DirtyRectClear();
    return QuitRequested;
}

/* Runs one frame with flags for RunFrame and then loads the view that ViewCurrentDir and
   ViewCurrentFile name, if both are set, after clearing them. The frame count starts again at 0, and
   the clock too, but with VIEWGOTO_FLAG_norestart in ViewFlags the clock is set to 100 seconds. */
void __cdecl RunFrameAndLoadView(uint flags)
{
    char *dir;
    char *file;

    RunFrame(flags);
    if (ViewCurrentDir != NULL && ViewCurrentFile != NULL) {
        dir = ViewCurrentDir;
        file = ViewCurrentFile;
        ViewCurrentFile = NULL;
        ViewCurrentDir = NULL;
        FrameCount = 0;
        if ((ViewFlags & VIEWGOTO_FLAG_norestart) != 0) {
            TimeMs = 100000;
        } else {
            TimeMs = 0;
            TimeFraction = 0;
            LastTicks = app_timer->get_time();
        }
        wor_ViewLoadFile(dir, file);
    }
}

/* Has the next frame refresh the whole screen instead of the dirty rectangles. */
void __cdecl RequestFullRefresh(void)
{
    FullRefreshCount = 1;
}

/* Copies the whole display bitmap to the screen, past the GUI's windows. Also a script native.
   Returns 0. */
int __cdecl gra_BlitRawScreen(void)
{
    app_video->Blit(display_bitmap, 0, 0, NULL);
    return 0;
}

/* Shows text in the view's object "debug_box": makes the object visible and has it take no input,
   its background opaque black and text its source text. Does nothing while DebugBoxEnabled is 0 or
   DebugBoxShown is set; it sets DebugBoxShown, which ViewSet clears, even where the view has no such
   object. */
void __cdecl ShowDebugBox(char *text)
{
    swe_object *object;

    if (DebugBoxShown != 0 || DebugBoxEnabled == 0) {
        return;
    }
    DebugBoxShown = 1;
    object = obj_ObjectFind("debug_box");
    if (object != NULL) {
        obj_ObjectSetVal(object, OBJECT_SETVAL_enable, 1, 1, 0, 0);
        obj_ObjectSetVal(object, OBJECT_SETVAL_back_color, 0xff000000, 0, 0, 0);
        obj_ObjectSetVal(object, TEXT_SETVAL_source_text, (int)text, 0, 0, 0);
    }
}

/* Hands text to ShowDebugBox, or for NULL up to nine of the messages native_printf has queued, a
   line each; it takes those off the queue and closes the Scripts Disabled window, whether or not the
   box is shown. With NULL and an empty queue it does nothing. */
void __cdecl UpdateDebugBox(char *text)
{
    char box_text[800];
    int i;

    if (text == NULL) {
        text = native_printf_next(0);
        if (text != NULL) {
            /* note: nothing checks that the messages fit in box_text */
            strcpy(box_text, text);
            for (i = 0; i < 8; i++) {
                text = native_printf_next(0);
                if (text != NULL) {
                    strcat(box_text, "\n");
                    strcat(box_text, text);
                }
            }
            ShowDebugBox(box_text);
            wor_ScriptsDisable(0);
        }
    } else {
        ShowDebugBox(text);
    }
}

/* Callback of the editor's full-screen window and of its menu bar: hands the mouse state RunFrame
   read to the objects, on a mouse or key event and at most once a frame. Outside editing mode it
   does nothing while MouseDisabled is set. Returns 0. */
int __cdecl HandleInputProc(void *win, int event, int part, void *user, void *param_5, int param_6, int param_7,
                            int param_8)
{
    switch (event) {
    case GUI_MSG_BUTTON_DOWN:
    case GUI_MSG_MOUSE_MOVE:
    case GUI_MSG_KEY:
    case GUI_MSG_BUTTON_UP:
        if ((EditMode != 0 || MouseDisabled == 0) && FrameCount != LastInputFrame) {
            obj_ObjectHandleInput(display_bitmap, NULL, mouse_x, mouse_y, mouse_b, prev_mouse_b, TimeMs,
                                  EditMode, &mouse_deselect);
            LastInputFrame = FrameCount;
        }
        break;
    }
    return 0;
}

/* Callback of the menu bar's Quit button: a press sets QuitRequested, with the editor enabled only
   where the user confirms it, and otherwise clears it. Returns 0. */
int __cdecl QuitProc(void *win, int event, int part, void *user, void *param_5, int param_6, int param_7, int param_8)
{
    switch (event) {
    case GUI_MSG_ACTION:
        QuitRequested = EditorEnabled == 0 ||
                        app_gui->dialog.request(NULL, "^f02System Request", "Yes", "No", NULL, 'y', 'n', 0,
                                                "^f01Quit the Editor?") == 0;
        break;
    }
    return 0;
}

/* Callback of the editor's File menu: runs the item chosen, whose number item holds; the texts
   beside the cases are the menu's. Does nothing while the editor is disabled. Returns 0. */
int __cdecl FileMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7,
                         int param_8)
{
    if (EditorEnabled != 0) {
        switch (event) {
        case GUI_MSG_ACTION:
            mouse_b = 0;
            switch ((int)item) {
            case 0:   /* New View... */
                if (app_gui->dialog.request(NULL, "^f02System Request", "^f01Yes", "^f01No", NULL, 'y', 'n', 0,
                                            "^f01Erase current view?") == 0) {
                    wor_ViewClear();
                    bitmap_clear(display_bitmap, 0);
                    swe_DirtyRectAdd(0, 0, display_bitmap->width, display_bitmap->height);
                }
                break;
            case 1:   /* Load View... */
                wor_ViewLoad();
                break;
            case 2:   /* Save View... */
                wor_ViewSave();
                break;
            case 5:   /* Enter Code */
                wor_CodeEdit(0);
                break;
            case 6:   /* Exit Code */
                wor_CodeEdit(1);
                break;
            case 7:   /* Loop Code */
                wor_CodeEdit(2);
                break;
            case 8:   /* External File... */
                wor_CodeEdit(3);
                break;
            case 10:   /* Set Underlay... */
                wor_TemplateSet(0);
                break;
            case 11:   /* Set Overlay... */
                wor_TemplateSet(1);
                break;
            case 13:   /* Reset All */
                if (app_gui->dialog.request(NULL, "^f02System Request", "^f01Yes", "^f01No", NULL, 'y', 'n', 0,
                                            "^f01Erase current view?") == 0) {
                    wor_ViewClear();
                    bitmap_clear(display_bitmap, 0);
                    swe_DirtyRectAdd(0, 0, display_bitmap->width, display_bitmap->height);
                    app_symtable->symtable_reset();
                    /* note: the handle is dropped; the file is never closed here */
                    app_file->open("$$FLUSH$$", "rb");
                }
                break;
            case 14:   /* Update Pal/Links */
                wor_CursorSet(CURSOR_BUSY);
                obj_ObjectUpdateLinks();
                wor_CursorSet(CURSOR_NORMAL);
                FrameCount = 0;
                TimeMs = 0;
                TimeFraction = 0;
                LastTicks = app_timer->get_time();
                break;
            case 15:   /* Dump Screen Image */
                app_writeanim->Save(display_bitmap, app_video->PaletteGet(), "screen.tga");
                /* note: said whether or not Save succeeded */
                app_gui->dialog.request(NULL, "^f02Request Completed", "^f01Ok", NULL, NULL, 'o', 0, 0,
                                        "^f01The screen has been saved to the file SCREEN.TGA");
                break;
            case 16:   /* Quit */
                QuitRequested = app_gui->dialog.request(NULL, "^f02System Request", "^f01Yes", "^f01No", NULL, 'y',
                                                        'n', 0, "^f01Quit the Editor?") == 0;
                break;
            }
            break;
        }
    }
    return 0;
}

/* Callback of the editor's Object menu: runs the item chosen, whose number item holds; the texts
   beside the cases are the menu's. Does nothing while the editor is disabled. Returns 0. */
int __cdecl ObjectMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7,
                           int param_8)
{
    if (EditorEnabled != 0) {
        switch (event) {
        case GUI_MSG_ACTION:
            mouse_b = 0;
            switch ((int)item) {
            case 0:   /* Create New.. */
                obj_ObjectCreate();
                break;
            case 1:   /* Load... */
                wor_ObjectLoad(NULL, NULL);
                break;
            case 2:   /* Save... */
                wor_SelectedObjectsSave(NULL, NULL);
                break;
            case 3:   /* Clone... */
                wor_SelectedObjectsSave("", "$$TEMP.SOB");
                wor_ObjectLoad("", "$$TEMP.SOB");
                app_directory->remove("$$TEMP.SOB");
                break;
            case 5:   /* Hide */
                obj_ObjectHideSelected();
                break;
            case 6:   /* Move... */
                obj_ObjectMoveSelected();
                break;
            case 8:   /* Show All */
                obj_ObjectShowAll();
                break;
            case 9:   /* Show Selected */
                obj_ObjectShowSelected();
                break;
            case 10:   /* Hold/Unhold */
                obj_ObjectHold(2);
                break;
            case 12:   /* Select All */
                obj_ObjectSelectAll(NULL, TimeMs, EditMode, 1);
                break;
            case 13:   /* Select By Name */
                obj_ObjectSelect(TimeMs, EditMode, 1);
                break;
            case 14:   /* Deselect All */
                obj_ObjectSelectAll(NULL, TimeMs, EditMode, 0);
                break;
            case 15:   /* Deselect By Name */
                obj_ObjectSelect(TimeMs, EditMode, 0);
                break;
            case 17:   /* Delete */
                obj_ObjectDelete();
                break;
            case 18:   /* Rename... */
                obj_ObjectRename();
                break;
            case 19:   /* Set Slave... */
                obj_ObjectSetSlave();
                break;
            case 21:   /* Bring to Front */
                obj_ObjectSetLayer(LAYER_FRONT);
                break;
            case 22:   /* Send to Back */
                obj_ObjectSetLayer(LAYER_BACK);
                break;
            case 23:   /* Up one Layer */
                obj_ObjectSetLayer(LAYER_UP);
                break;
            case 24:   /* Down one Layer */
                obj_ObjectSetLayer(LAYER_DOWN);
                break;
            case 26:   /* Import... */
                obj_ObjectImport();
                break;
            case 27:   /* Export.. */
                obj_ObjectExport();
                break;
            case 28:   /* Modify... */
                obj_ObjectModify();
                break;
            case 30:   /* Action: Clear */
                obj_ObjectSetAction(OBJECT_ACTION_NONE, NULL);
                break;
            case 31:   /* Action: Set Link... */
                obj_ObjectSetAction(OBJECT_ACTION_LINK, NULL);
                break;
            case 32:   /* Action: Set Code... */
                obj_ObjectSetAction(OBJECT_ACTION_CODE, NULL);
                break;
            case 33:   /* Properties... */
                obj_ObjectProperties();
                break;
            case 34:   /* Audio... */
                obj_ObjectSetSounds();
                break;
            case 36:   /* Autohide ON */
                obj_ObjectMarkAutoHide(1);
                break;
            case 37:   /* Autohide OFF */
                obj_ObjectMarkAutoHide(0);
                break;
            }
            break;
        }
    }
    return 0;
}

/* Callback of the editor's Tools menu: runs the item chosen, whose number item holds; the texts
   beside the cases are the menu's. Does nothing while the editor is disabled. Returns 0. */
int __cdecl ToolsMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7,
                          int param_8)
{
    if (EditorEnabled != 0) {
        switch (event) {
        case GUI_MSG_ACTION:
            mouse_b = 0;
            switch ((int)item) {
            case 1:   /* Sort by field value... */
                prc_SortDatabase(NULL, NULL, NULL, NULL, 0);
                break;
            case 3:   /* Filter equal... */
                prc_FilterDatabase(NULL, NULL, NULL, NULL, 0, NULL, 0);
                break;
            case 4:   /* Filter not equal... */
                prc_FilterDatabase(NULL, NULL, NULL, NULL, 0, NULL, 1);
                break;
            case 5:   /* Filter less than... */
                prc_FilterDatabase(NULL, NULL, NULL, NULL, 0, NULL, 2);
                break;
            case 6:   /* Filter greater than... */
                prc_FilterDatabase(NULL, NULL, NULL, NULL, 0, NULL, 3);
                break;
            case 7:   /* Filter starts with... */
                prc_FilterDatabase(NULL, NULL, NULL, NULL, 0, NULL, 4);
                break;
            case 9:   /* Create Speed Index... */
                dbs_IndexCreate(NULL, NULL);
                break;
            case 10:   /* Align Top */
                swe_AlignTop();
                break;
            case 11:   /* Align Left */
                swe_AlignLeft();
                break;
            case 12:   /* Align Right */
                swe_AlignRight();
                break;
            case 13:   /* Align Bottom */
                swe_AlignBottom();
                break;
            case 14:   /* Location */
                swe_SetLocation();
                break;
            }
            break;
        }
    }
    return 0;
}

/* Callback of the editor's Config menu: runs the item chosen, whose number item holds; the texts
   beside the cases are the menu's. Does nothing while the editor is disabled. Returns 0. */
int __cdecl ConfigMenuProc(void *win, int event, int part, void *user, void *item, int param_6, int param_7,
                           int param_8)
{
    if (EditorEnabled != 0) {
        switch (event) {
        case GUI_MSG_ACTION:
            mouse_b = 0;
            switch ((int)item) {
            case 0:   /* Load Configuration... */
                wor_SettingsLoad(NULL, NULL);
                break;
            case 1:   /* Save Configuration... */
                wor_SettingsSave();
                break;
            case 4:   /* Fonts: Load... */
                wor_FontLoad(NULL, NULL);
                break;
            case 5:   /* Fonts: Free */
                wor_FontFree(0);
                break;
            case 6:   /* Fonts: Free All */
                wor_FontFree(1);
                break;
            case 7:   /* Fonts: View... */
                wor_FontView();
                break;
            case 9:   /* Cursors: Load... */
                wor_CursorLoad(NULL, NULL);
                break;
            case 10:   /* Cursors: Free */
                wor_CursorFree();
                break;
            case 12:   /* Link Index: Load... */
                wor_IndexLoad();
                break;
            case 13:   /* Link Index: Free */
                wor_IndexFree();
                break;
            case 14:   /* Link Index: Edit... */
                wor_IndexEdit();
                break;
            case 16:   /* Toggle Editing Mode */
                EditMode = EditMode == 0;
                swe_MenuBarShow(EditMode);
                bitmap_clear(display_bitmap, 0);
                swe_DirtyRectAdd(0, 0, display_bitmap->width, display_bitmap->height);
                break;
            case 17:   /* Toggle Debug */
                swe_DebugShow(DEBUG_SHOW_TOGGLE);
                break;
            case 18:   /* Toggle Scripts */
                wor_ScriptsDisable(SCRIPTS_TOGGLE);
                break;
            }
            break;
        }
    }
    return 0;
}

/* Script native: leaves a rectangle for the next RunFrame to add to the dirty ones, in place of one
   still waiting; one without width or height is not added. Returns 0. */
int __cdecl gra_RefreshRect(int x, int y, int width, int height)
{
    PendingRefresh.x = x;
    PendingRefresh.y = y;
    PendingRefresh.width = width;
    PendingRefresh.height = height;
    return 0;
}

/* Script native: turns HandleInputProc's handling of the mouse outside editing mode on (enable not
   0) or off (0). Returns the new MouseDisabled: 1 for off, 0 for on. */
int __cdecl ctl_MouseSet(int enable)
{
    MouseDisabled = enable == 0;
    return MouseDisabled;
}

/* Script native: returns the pointer's column as the last RunFrame read it. */
int __cdecl ctl_MouseGetX(void)
{
    return mouse_x;
}

/* Script native: returns the pointer's row as the last RunFrame read it. */
int __cdecl ctl_MouseGetY(void)
{
    return mouse_y;
}

/* Script native: returns the mouse wheel's value as the last RunFrame read it. */
int __cdecl ctl_MouseGetZ(void)
{
    return mouse_z;
}

/* Script native: returns the mouse buttons as the last RunFrame read them, or 0 where an editor menu
   has cleared them since. */
int __cdecl ctl_MouseGetB(void)
{
    return mouse_b;
}

/* Script native: moves the mouse pointer and leaves the buttons as they are. Returns 0. */
int __cdecl ctl_MouseSetXY(int x, int y)
{
    app_mouse->SetXY(x, y, -1);
    return 0;
}

/* Script native: sets mouse_deselect, with which obj_ObjectHandleInput, outside editing mode, takes
   the selection from the objects in front that the pointer is not on. Returns 0. */
int __cdecl ctl_MouseDeselectOn(void)
{
    mouse_deselect = 1;
    return 0;
}

/* Script native: clears mouse_deselect, the flag that HandleInput hands to obj_ObjectHandleInput. Returns 0. */
int __cdecl ctl_MouseDeselectOff(void)
{
    mouse_deselect = 0;
    return 0;
}

/* Script native: shows the mouse pointer; ctl_MouseRestore undoes it. Returns 0. */
int __cdecl ctl_MouseShow(void)
{
    app_mouse->Show();
    return 0;
}

/* Script native: hides the mouse pointer; ctl_MouseRestore undoes it. Returns 0. */
int __cdecl ctl_MouseHide(void)
{
    app_mouse->Hide();
    return 0;
}

/* Script native: makes the mouse pointer shown or hidden as it was before the last show or hide that has not been
   undone yet. Returns 0. */
int __cdecl ctl_MouseRestore(void)
{
    app_mouse->Restore();
    return 0;
}

/* Script native: returns the joystick's x axis as last read. */
int __cdecl ctl_JoystickGetX(void)
{
    return joystick_x;
}

/* Script native: returns the joystick's y axis as last read. */
int __cdecl ctl_JoystickGetY(void)
{
    return joystick_y;
}

/* Script native: returns the joystick's z axis as last read. */
int __cdecl ctl_JoystickGetZ(void)
{
    return joystick_z;
}

/* Script native: returns the joystick's x rotation as last read. */
int __cdecl ctl_JoystickGetXRot(void)
{
    return joystick_xrot;
}

/* Script native: returns the joystick's y rotation as last read. */
int __cdecl ctl_JoystickGetYRot(void)
{
    return joystick_yrot;
}

/* Script native: returns the joystick's z rotation as last read. */
int __cdecl ctl_JoystickGetZRot(void)
{
    return joystick_zrot;
}

/* Script native: returns the direction the joystick's hat was pushed in when last read, as the button bit
   controller_GetPovButtons gives for it, not as an angle; 0 when it was centered. */
int __cdecl ctl_JoystickGetPOV(void)
{
    return joystick_pov;
}

/* Script native: returns the joystick's buttons as last read, a bit for each. */
int __cdecl ctl_JoystickGetB(void)
{
    return joystick_b;
}

/* Script native: returns the joystick as JOY_ bits: where x and y are more than
   JOYSTICK_THRESHOLD away from 0, and the first two buttons. */
int __cdecl ctl_JoystickRead(void)
{
    int bits = 0;

    if (joystick_x > JOYSTICK_THRESHOLD) {
        bits |= JOY_right;
    } else if (joystick_x < -JOYSTICK_THRESHOLD) {
        bits |= JOY_left;
    }
    if (joystick_y > JOYSTICK_THRESHOLD) {
        bits |= JOY_down;
    } else if (joystick_y < -JOYSTICK_THRESHOLD) {
        bits |= JOY_up;
    }
    if ((joystick_b & 0x1) != 0) {
        bits |= JOY_but1;
    }
    if ((joystick_b & 0x2) != 0) {
        bits |= JOY_but2;
    }
    return bits;
}

/* Script native: asks the editor's frame loop to end, by setting QuitRequested, and returns 1. The
   argument is not read. */
int __cdecl Exit(int unused1)
{
    QuitRequested = 1;
    return QuitRequested;
}

/* Makes the view file in dir the current one, which the editor loads at the end of a frame. The
   view becomes a new entry after the history's current one, and the newest, so that there is nothing
   to go forward to; with VIEWGOTO_FLAG_nohistory it takes the current entry's place instead. flags are kept
   in ViewFlags for the loading. The names are copied, with no test of their length (200 and 64
   characters with the end). Returns 0. */
int __cdecl ViewSet(char *dir, char *file, uint flags)
{
    DebugBoxShown = 0;
    if ((flags & VIEWGOTO_FLAG_nohistory) == 0) {
        ViewHistoryIndex++;
        ViewHistoryNewest = ViewHistoryIndex;
        ViewHistoryForwardLimit = ViewHistoryNewest;
    }
    strcpy(ViewHistoryDirs[ViewHistoryIndex % VIEW_HISTORY_SIZE], dir);
    strcpy(ViewHistoryFiles[ViewHistoryIndex % VIEW_HISTORY_SIZE], file);
    ViewCurrentDir = ViewHistoryDirs[ViewHistoryIndex % VIEW_HISTORY_SIZE];
    ViewCurrentFile = ViewHistoryFiles[ViewHistoryIndex % VIEW_HISTORY_SIZE];
    ViewFlags = flags;
    return 0;
}

/* Script native: ViewSet, after which the script's thread yields. Returns 0. */
int __cdecl ViewGoto(clami_native_context *ctx, char *dir, char *file, uint flags)
{
    ViewSet(dir, file, flags);
    ctx->yield = 1;
    return 0;
}

/* Script native: makes the history's next entry the current view, with the late clock, and the
   script's thread yields. VIEW_STEP_TEST does none of this and only answers; VIEW_STEP_NO_RETURN also
   makes the new entry the oldest one that can be gone back to. Returns 0, or -1 when the
   current entry is at the forward limit. */
int __cdecl ViewForward(clami_native_context *ctx, int mode)
{
    if (ViewHistoryForwardLimit > ViewHistoryIndex) {
        if (mode != VIEW_STEP_TEST) {
            ViewHistoryIndex++;
            if (mode == VIEW_STEP_NO_RETURN) {
                ViewHistoryOldest = ViewHistoryIndex;
            }
            ViewCurrentDir = ViewHistoryDirs[ViewHistoryIndex % VIEW_HISTORY_SIZE];
            ViewCurrentFile = ViewHistoryFiles[ViewHistoryIndex % VIEW_HISTORY_SIZE];
            ViewFlags = VIEWGOTO_FLAG_norestart;
            ctx->yield = 1;
        }
        return 0;
    }
    return -1;
}

/* Script native: makes the history's previous entry the current view, with the late clock, and the
   script's thread yields. VIEW_STEP_TEST does none of this and only answers; VIEW_STEP_NO_RETURN also
   makes the new entry the last one that can be gone forward to. Returns 0, or -1 when the previous
   entry is older than ViewHistoryOldest or VIEW_HISTORY_SIZE or more behind the forward limit. */
int __cdecl ViewBackward(clami_native_context *ctx, int mode)
{
    /* note: the ring's age is measured from the forward limit, not from the newest entry; once the
       limit was lowered, an entry that a newer one has overwritten can pass */
    if (ViewHistoryIndex - 1 >= ViewHistoryOldest &&
        ViewHistoryIndex - 1 > ViewHistoryForwardLimit - VIEW_HISTORY_SIZE) {
        if (mode != VIEW_STEP_TEST) {
            ViewHistoryIndex--;
            if (mode == VIEW_STEP_NO_RETURN) {
                ViewHistoryForwardLimit = ViewHistoryIndex;
            }
            ViewCurrentDir = ViewHistoryDirs[ViewHistoryIndex % VIEW_HISTORY_SIZE];
            ViewCurrentFile = ViewHistoryFiles[ViewHistoryIndex % VIEW_HISTORY_SIZE];
            ViewFlags = VIEWGOTO_FLAG_norestart;
            ctx->yield = 1;
        }
        return 0;
    }
    return -1;
}

/* Script native: copies the directory and the file name of the history's previous entry to dir and
   file, each unless it is NULL. Returns 0, or -1 with nothing copied when ViewBackward could not go
   there. The third argument is not read. */
int __cdecl ViewGetPrev(char *dir, char *file, int unused3)
{
    if (ViewHistoryIndex - 1 >= ViewHistoryOldest &&
        ViewHistoryIndex - 1 > ViewHistoryForwardLimit - VIEW_HISTORY_SIZE) {
        if (dir != NULL) {
            strcpy(dir, ViewHistoryDirs[(ViewHistoryIndex - 1) % VIEW_HISTORY_SIZE]);
        }
        if (file != NULL) {
            strcpy(file, ViewHistoryFiles[(ViewHistoryIndex - 1) % VIEW_HISTORY_SIZE]);
        }
        return 0;
    }
    return -1;
}

/* Script native: copies the directory and the file name of the history's next entry to dir and file,
   each unless it is NULL. Returns 0, or -1 with nothing copied when ViewForward could not go there;
   with VIEW_NEXT_PAST_LIMIT, an entry past the forward limit counts too, up to the newest. */
int __cdecl ViewGetNext(char *dir, char *file, uint flags)
{
    if (ViewHistoryForwardLimit > ViewHistoryIndex ||
        ((flags & VIEW_NEXT_PAST_LIMIT) != 0 && ViewHistoryNewest > ViewHistoryIndex)) {
        if (dir != NULL) {
            strcpy(dir, ViewHistoryDirs[(ViewHistoryIndex + 1) % VIEW_HISTORY_SIZE]);
        }
        if (file != NULL) {
            strcpy(file, ViewHistoryFiles[(ViewHistoryIndex + 1) % VIEW_HISTORY_SIZE]);
        }
        return 0;
    }
    return -1;
}

/* Script native: returns keyboard_key: the key RunFrame read, until the GUI has handled the frame's input,
   and from then on what the GUI returned for it. */
int __cdecl ctl_KeyboardRead(void)
{
    return keyboard_key;
}

/* Script native: returns keyboard_scancode, the scan code the frame loop last read. */
int __cdecl ctl_KeyboardReadScanCode(void)
{
    return keyboard_scancode;
}

/* Script native: returns whether a key is down, as the keyboard module's byte for it. */
int __cdecl ctl_KeyboardGetKeyState(int key)
{
    return rogue_keyboard_GetKeyState(key);
}

/* Script native: returns TimeMs, the editor's clock in milliseconds, which is set again when a view is loaded. */
int __cdecl GetTime(void)
{
    return TimeMs;
}

/* Script native: returns the number of the disk that was in the drive at the start, 0 where none was found. */
int __cdecl wor_GetStartupDisk(void)
{
    return startup_disk;
}

/* Script native, which fett_module_initialize calls too: finds which disk is in the drive. It has the
   bundle and the cache module and the database cache let go
   of their files, then looks at BUNDLE.000 to BUNDLE.009. A bundle counts when the length in the second
   field of its header is more than 100 above the one in the fourth, its directory's: it holds data
   and not only the directory. Returns the highest number that counts, or -1. Takes a second more in
   every case, under the busy cursor where a cursor file is loaded. */
int __cdecl wor_GetCurrentDisk(void)
{
    int disk = -1;
    int i;
    char buf[52]; /* the file's name, then the first 16 bytes of the file */
    void *file;
    int old_frame;

    /* no files: the names tell the two modules that the disk may change */
    app_file->open("$PRE_DISK_SWAP$", "rb");
    app_file->open("$CACHE_PRE_DISK_SWAP$", "rb");
    dbs_CacheFlush();

    for (i = 0; i < DISK_BUNDLE_COUNT; i++) {
        sprintf(buf, "BUNDLE.%03d", i);
        file = app_filio->open(buf, "rb");
        if (file != NULL) {
            app_filio->read(file, buf, 16);
            app_filio->seek(file, 0, SEEK_END);
            if (BUNDLE_BE32(buf + 4) > BUNDLE_BE32(buf + 12) + 100) {
                disk = i;
            }
            app_filio->close(file);
        }
    }

    old_frame = wor_CursorSet(CURSOR_BUSY);
    app_timer->wait(TIMER_TICKS_PER_SECOND);
    wor_CursorSet(old_frame);
    return disk;
}

/* Hands the mouse as the frame loop last read it, and its buttons of the frame before, to the
   objects on the display bitmap. */
void __cdecl HandleInput(void)
{
    obj_ObjectHandleInput(display_bitmap, NULL, mouse_x, mouse_y, mouse_b, prev_mouse_b, TimeMs,
                          EditMode, &mouse_deselect);
}

/* Script native: says which device the user works with. DEVICE_MOUSE when the mouse or its wheel was moved;
   DEVICE_JOYSTICK when x or y of the joystick is not what it was at the last call; DEVICE_KEYBOARD for
   a cursor key, tab or return; the first of these that holds. With none of them it is DEVICE_JOYSTICK
   as long as the last device so found was the joystick and its axes are near the middle, else
   DEVICE_UNKNOWN. */
int __cdecl WhichController(void)
{
    int which = DEVICE_UNKNOWN;
    int stick_bits;

    if (rogue_mouse_WasUsed()) {
        MouseOrKeyboardUsed = 1;
        which = DEVICE_MOUSE;
    } else if (joystick_x != prev_joystick_x || joystick_y != prev_joystick_y) {
        MouseOrKeyboardUsed = 0;
        which = DEVICE_JOYSTICK;
    } else if (keyboard_key == KEY_left || keyboard_key == KEY_right || keyboard_key == KEY_up ||
               keyboard_key == KEY_down || keyboard_key == KEY_TAB || keyboard_key == KEY_RETURN) {
        MouseOrKeyboardUsed = 1;
        which = DEVICE_KEYBOARD;
    } else if (MouseOrKeyboardUsed == 0) {
        stick_bits = ctl_JoystickRead();
        stick_bits &= ~JOY_but1;
        stick_bits &= ~JOY_but2;
        /* note: a joystick held still away from the middle gives DEVICE_UNKNOWN */
        if (stick_bits == 0) {
            which = DEVICE_JOYSTICK;
        }
    }

    prev_mouse_x = mouse_x;
    prev_mouse_y = mouse_y;
    prev_joystick_x = joystick_x;
    prev_joystick_y = joystick_y;
    return which;
}

/* Fills the display bitmap with color 0 and blits all of it to the screen. Nothing calls it. */
void __cdecl ClearScreen(void)
{
    bitmap_clip_rect rect;

    rect.x = 0;
    rect.y = 0;
    rect.width = display_bitmap->width;
    rect.height = display_bitmap->height;
    bitmap_clear(display_bitmap, 0);
    app_video->Blit(display_bitmap, 0, 0, &rect);
}

/* Finds the program's CD and adds its Rogue\Data directory to the bundles' search paths. The registry's
   "CD Path" has to name a CD-ROM drive on which bundle.000 cannot be opened for writing; where it does
   not, the program asks for a reinstallation and ends. Then the user is asked for the CD until the
   volume's name is the program's and CD_CHECK_FILE has its size; ESC there ends the program. With CDCheckEnabled clear, the
   directory under the registry's "Source Dir" is added instead, or nothing where there is no such
   value. Returns 0. */
int __cdecl CheckCD(void)
{
    char path[80];
    UINT drive_type;
    int size;
    char data_path[128];
    CHAR volume[128];
    CHAR label[128];
    void *write_test;
    char bundle_path[128];
    void *image_file;
    char message[128];
    DWORD err;

    wor_SetDiskMessage("/TXT_REINSERT_CD/Error:  Please reinsert CD-ROM into drive then press any key to continue.");
    if (!CDCheckEnabled) {
        if (app_registry->read_string("Source Dir", path, sizeof(path)) == 0) {
            strcat(path, "Rogue\\Data\\");
            bundle_config(BUNDLE_CONFIG_SEARCH_PATH, path, BUNDLE_CONFIG_END);
        }
        return 0;
    }

    if (app_registry->read_string("CD Path", path, sizeof(path)) == 0) {
        drive_type = GetDriveTypeA(path);
        if (drive_type == DRIVE_CDROM) {
            strcpy(bundle_path, path);
            strcat(bundle_path, "\\Rogue\\Data\\bundle.000");
            write_test = app_file->open(bundle_path, "w");
            if (write_test != NULL) {
                app_file->close(write_test);
                log_printf("CDERR: The 'CD' is writeable!\n");
            } else {
                sprintf(label, "ROGUE_%.3f", 1.0);
                label[7] = '_'; /* the decimal point: ROGUE_1_000 */
                for (;;) {
                    if (GetVolumeInformationA(path, volume, sizeof(volume), NULL, NULL, NULL, NULL, 0)) {
                        /* note: the label's last digit is not compared */
                        if (strncmp(volume, label, strlen(label) - 1) == 0) {
                            strcpy(data_path, path);
                            strcat(data_path, "\\Rogue\\Data\\");
                            /* note: each time round adds the path again */
                            bundle_config(BUNDLE_CONFIG_SEARCH_PATH, data_path, BUNDLE_CONFIG_END);
                            image_file = app_file->open(CD_CHECK_FILE, "rb");
                            if (image_file != NULL) {
                                size = app_file->length(image_file);
                                if (size == CD_CHECK_FILE_SIZE) {
                                    app_file->close(image_file);
                                    return 0;
                                }
                                log_printf("CDERR: %s wrong size (actual: %li  should be: %li)\n",
                                           CD_CHECK_FILE, size, CD_CHECK_FILE_SIZE);
                                app_file->close(image_file);
                            } else {
                                log_printf("CDERR: Can't find %s\n", CD_CHECK_FILE);
                            }
                        } else {
                            log_printf("CDERR: Wrong volume in CD-drive! (%s instead of %s)\n", volume, label);
                        }
                    } else {
                        err = GetLastError();
                        log_printf("CDERR: Can't get CD volume info! (%lu)\n", err);
                    }
                    sprintf(message,
                            "/TXT_INSERT_CD/Error:  Please insert CD-ROM '%s' into drive then press any key to continue.",
                            label);
                    wor_SetDiskMessage(message);
                    wor_InsertDisk(0, 0);
                }
            }
        } else {
            log_printf("CDERR: CD PATH in registry not actually CDROM.\n");
        }
    } else {
        log_printf("CDERR: No CD PATH key in registry.\n");
    }
    wor_SetDiskMessage("/TXT_REINSTALL_FROM_CD/Error:  Please reinstall program from CD-ROM.\n        Press a key to exit to desktop.");
    wor_InsertDisk(0, 0);
    exit(0);
}
