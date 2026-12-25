#include "rs3d_decls.h"

/* debug.c: the debug window of Sweet's view editor. It shows the rows of the virtual Hercules screen, a text
   screen in memory that modules print to, and lets the user pick which one of the modules with a DEBUG
   interface has its debug flags on. RunFrame and RunScrollFrame call swe_DebugUpdate in each frame. Only an
   item of the editor's Config menu opens the window, and this program never makes that menu. */

/* The messages of a widget's callback */
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_AFTER_DRAW
#define GUI_MSG_AFTER_DRAW 10
#endif

/* The codes of GUI_MSG_ACTION */
#ifndef GUI_ACTION_PRESS
#define GUI_ACTION_PRESS 0
#endif
#ifndef GUI_ACTION_CLOSE
#define GUI_ACTION_CLOSE 0x1e
#endif

/* The types of a widget */
#ifndef GUI_TYPE_WINDOW
#define GUI_TYPE_WINDOW 1
#endif
#ifndef GUI_TYPE_BUTTON
#define GUI_TYPE_BUTTON 0x14
#endif

/* The flags of a widget as it is created */
#ifndef GUI_WINDOW_INNER_FRAME
#define GUI_WINDOW_INNER_FRAME 0x2
#endif
#ifndef GUI_AFTER_DRAW
#define GUI_AFTER_DRAW 0x10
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
#ifndef GUI_FROM_RIGHT
#define GUI_FROM_RIGHT 0x1000
#endif

/* The argument of swe_DebugShow that turns the display over */
#ifndef DEBUG_SHOW_TOGGLE
#define DEBUG_SHOW_TOGGLE 2
#endif

/* The most DEBUG entries the module keeps, the length of its two arrays */
#ifndef DEBUG_MAX_MODULES
#define DEBUG_MAX_MODULES 20
#endif

/* Register slot of the swe_debug LecShare module: keeps the service table and the config string and
   registers the module's interface. Returns 0. */
int __cdecl swe_DebugRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_debug_lecshare = lecshare;
    swe_debug_module_config = config;
    lecshare->Register("LECMODULE=swe_debug", &swe_debug_lecmodule_interface);
    return 0;
}

/* Unregister slot of the swe_debug LecShare module: takes its interface back from the manager. */
void __cdecl swe_DebugUnregister(void)
{
    swe_debug_lecshare->Unregister("LECMODULE=swe_debug");
}

/* Startup slot of the swe_debug LecShare module: subscribes to at most twenty DEBUG entries, keeps
   each one's services and the name they give, sets the debug window's place and size, and clears the
   debug flags of every subscribed module. Returns 0, -1 when an entry cannot be read and -2 when a
   subscription fails. */
int __cdecl swe_DebugStartup(void)
{
    int num_entries;
    int i;
    char *entry;

    swe_debug_show = 0;
    swe_debug_window = NULL;
    swe_debug_module = 0;
    swe_debug_window_x = 380;
    swe_debug_window_y = 20;
    swe_debug_window_width = 260;
    swe_debug_window_height = 460;
    swe_debug_num_modules = 0;

    num_entries = swe_debug_lecshare->GetNumEntries("DEBUG");
    for (i = 0; i < num_entries && i < DEBUG_MAX_MODULES; i++) {
        entry = swe_debug_lecshare->GetEntry("DEBUG", i);
        if (entry == NULL) {
            native_printf("%s line %d: GetEntry Error.", "D:\\Scoundrel\\Code\\Fett\\source\\Debug.c", 112);
            return -1;
        }
        swe_debug_modules[swe_debug_num_modules] = swe_debug_lecshare->Subscribe("DEBUG", entry);
        if (swe_debug_modules[swe_debug_num_modules] == NULL) {
            /* note: the message is the one of a failed GetEntry, though Subscribe failed */
            native_printf("%s line %d: GetEntry Error.", "D:\\Scoundrel\\Code\\Fett\\source\\Debug.c", 120);
            return -2;
        }
        swe_debug_module_names[swe_debug_num_modules] = swe_debug_modules[swe_debug_num_modules]->info(0);
        swe_debug_num_modules++;
    }

    for (i = 0; i < swe_debug_num_modules; i++) {
        swe_debug_modules[i]->setflags(0);
    }
    return 0;
}

/* Shutdown slot of the swe_debug LecShare module: frees the debug window if it is open, clears every
   subscribed module's debug flags and sets the module count to 0. */
void __cdecl swe_DebugShutdown(void)
{
    int module;

    if (swe_debug_window != NULL) {
        app_gui->winobj_free(&swe_debug_window);
    }
    for (module = 0; module < swe_debug_num_modules; module++) {
        swe_debug_modules[module]->setflags(0);
        /* note: indexed by the count, one past the last module, and not by the loop's module: no
           module is given back */
        swe_debug_lecshare->Unsubscribe(swe_debug_modules[swe_debug_num_modules]);
    }
    swe_debug_num_modules = 0;
}

/* Brings the debug window into line with swe_debug_show, once in each frame of RunFrame and
   RunScrollFrame, whether the view is being edited or not: opens it with its "Set..." button and
   turns on the chosen module's debug flags alone when it is to show and is not open, frees it and
   clears every module's flags when it is open and is not to show. Draws the window whenever it is
   open. */
void __cdecl swe_DebugUpdate(void)
{
    int module;

    if (swe_debug_show != 0 && swe_debug_window == NULL) {
        app_gui->create_window(&swe_debug_window, GUI_TYPE_WINDOW, NULL, swe_debug_window_x,
                               swe_debug_window_y, swe_debug_window_width, swe_debug_window_height,
                               swe_DebugWindowProc, NULL,
                               GUI_WINDOW_CLOSE_BUTTON | GUI_WINDOW_RESIZE | GUI_WINDOW_DRAG |
                                   GUI_AFTER_DRAW | GUI_WINDOW_INNER_FRAME,
                               NULL, NULL, "Debug Data");
        if (swe_debug_window != NULL) {
            app_gui->create_button(NULL, GUI_TYPE_BUTTON, swe_debug_window, -25, 5, 80, 18, swe_DebugWindowProc,
                                   NULL, GUI_FROM_RIGHT, NULL, "^f01Set...", 's');
        }
        for (module = 0; module < swe_debug_num_modules; module++) {
            swe_debug_modules[module]->setflags(module == swe_debug_module ? 0xffffffff : 0);
        }
    } else if (swe_debug_show == 0 && swe_debug_window != NULL) {
        app_gui->winobj_free(&swe_debug_window);
        for (module = 0; module < swe_debug_num_modules; module++) {
            swe_debug_modules[module]->setflags(0);
        }
    }

    if (swe_debug_window != NULL) {
        app_gui->winobj_draw(swe_debug_window, NULL, 0);
        app_gui->winobj_refresh(swe_debug_window, NULL, 0);
    }
}

/* Callback of the debug window and of its "Set..." button. The window's close button clears
   swe_debug_show, a press of "Set..." asks for the module whose debug flags are to be on, and after
   the window's frame is drawn the rows of the virtual Hercules screen are drawn inside it. Returns 0. */
int __cdecl swe_DebugWindowProc(void *win, int msg, int code, void *user, void *p5, int p6, int p7, int p8)
{
    winobj *window = win;
    int choice;
    int module;
    int num_rows;
    int row;
    int row_y;
    char *str;
    void *font;
    bitmap *image;
    bitmap_clip_rect *clip;

    switch (msg) {
    case GUI_MSG_ACTION:
        if (code == GUI_ACTION_CLOSE) {
            swe_debug_show = 0;
        } else if (code == GUI_ACTION_PRESS) {
            choice = app_gui->dialog.get_choice(NULL, "^f02Choose module to modify", swe_debug_num_modules,
                                                swe_debug_module_names, NULL);
            if (choice >= 0) {
                swe_debug_module = choice;
                for (module = 0; module < swe_debug_num_modules; module++) {
                    swe_debug_modules[module]->setflags(module == swe_debug_module ? 0xffffffff : 0);
                }
            }
        }
        break;
    case GUI_MSG_AFTER_DRAW:
        num_rows = app_virtherc->get_height();
        font = app_gui->get_font();
        image = window->draw_bitmap;
        clip = &window->inner_draw;
        bitmap_fill_rect(image, clip, clip->x, clip->y, clip->width, clip->height, 0);
        row_y = 5;
        for (row = 0; row < num_rows; row++) {
            str = app_virtherc->get_row(row);
            app_text->draw(font, image, clip, clip->x + 4, clip->y + row_y, 6, 0, 0, clip, str);
            row_y += app_text->get_height(font, str);
        }
        break;
    }
    return 0;
}

/* Sets swe_debug_show, which swe_DebugUpdate acts on: 0 hides the debug window, 1 shows it, 2 turns
   the flag over, and any other value does nothing. */
void __cdecl swe_DebugShow(int show)
{
    if (show == 1 || show == 0) {
        swe_debug_show = show;
    } else if (show == DEBUG_SHOW_TOGGLE) {
        swe_debug_show = swe_debug_show == 0;
    }
}
