#include "rs3d_decls.h"

/* app: the start and the end of the front end. main and fett_main have LecShare register the modules of
   fett_lecshare_modules, set their options, subscribe the application to its services and start them all;
   main does so the first time and then runs the game from inside it, through ApplicationRun, while fett_main
   starts the front end again after fett_lecshare_cleanup has ended it. Here too are the tables of the native
   functions and the constants that Sweet's scripts know, and rogue_add_script_constants, which adds further
   constants, those of the game among them. */

#ifndef ZFILIO_CONFIG_END
#define ZFILIO_CONFIG_END 0
#endif
#ifndef ZFILIO_CONFIG_EXTENSION
#define ZFILIO_CONFIG_EXTENSION 1
#endif

#ifndef REGISTRY_CONFIG_END
#define REGISTRY_CONFIG_END 0
#endif
#ifndef REGISTRY_CONFIG_PRODUCT
#define REGISTRY_CONFIG_PRODUCT 1
#endif
#ifndef REGISTRY_CONFIG_SOFTWARE
#define REGISTRY_CONFIG_SOFTWARE 2
#endif
#ifndef REGISTRY_CONFIG_COMPANY
#define REGISTRY_CONFIG_COMPANY 3
#endif
#ifndef REGISTRY_CONFIG_VERSION
#define REGISTRY_CONFIG_VERSION 4
#endif

#ifndef VIDEO_CONFIG_END
#define VIDEO_CONFIG_END 0
#endif
#ifndef VIDEO_CONFIG_MODE
#define VIDEO_CONFIG_MODE 1
#endif

#ifndef BUNDLE_CONFIG_END
#define BUNDLE_CONFIG_END 0
#endif
#ifndef BUNDLE_CONFIG_ROOT_DIR
#define BUNDLE_CONFIG_ROOT_DIR 2
#endif
#ifndef BUNDLE_CONFIG_LOG_PATH
#define BUNDLE_CONFIG_LOG_PATH 3 /* the file that lists the names looked up in the bundles */
#endif
#ifndef BUNDLE_CONFIG_DISK_PROMPT
#define BUNDLE_CONFIG_DISK_PROMPT 4
#endif

#ifndef SCRIPT_CONFIG_END
#define SCRIPT_CONFIG_END 0
#endif
#ifndef SCRIPT_MAX_CODE
#define SCRIPT_MAX_CODE 1
#endif
#ifndef SCRIPT_MAX_THREADS
#define SCRIPT_MAX_THREADS 2
#endif
#ifndef SCRIPT_NATIVES
#define SCRIPT_NATIVES 3
#endif
#ifndef SCRIPT_CONSTANTS
#define SCRIPT_CONSTANTS 4
#endif

#ifndef DEFAULT_VIDEO_MODE
#define DEFAULT_VIDEO_MODE 0x111 /* the VESA number of 640x480 in 16 bits */
#endif

/* Adds table, which an entry without a name ends, behind the constants of rogue_script_constants. The joined list
   is a new block, and the old one is freed; the names stay where they are. A table added twice is in the list
   twice. */
void __cdecl rogue_add_script_constants(clami_constant *table)
{
    int new_count;
    int old_count;
    int i;
    clami_constant *merged;

    for (new_count = 0; table[new_count].name != NULL; new_count++) {
    }
    if (rogue_script_constants != NULL) {
        for (old_count = 0; rogue_script_constants[old_count].name != NULL; old_count++) {
        }
    } else {
        old_count = 0;
    }

    /* note: the result of malloc is not tested */
    merged = malloc((new_count + old_count + 1) * sizeof(clami_constant));
    for (i = 0; i < old_count; i++) {
        merged[i].name = rogue_script_constants[i].name;
        merged[i].value = rogue_script_constants[i].value;
    }
    for (i = old_count; i < old_count + new_count; i++) {
        merged[i].name = table[i - old_count].name;
        merged[i].value = table[i - old_count].value;
    }
    merged[old_count + new_count].name = NULL;

    if (rogue_script_constants != NULL) {
        free(rogue_script_constants);
    }
    rogue_script_constants = merged;
}

/* Starts the front end for the first time: registers its modules, configures them, starts them and calls the game's
   ApplicationRun. The use_rogue_ switches choose who provides video, mouse, keyboard, joystick and memory, the rogue
   module or the insane one. When ApplicationRun returns, the modules are shut down again. The arguments from argv[1]
   on: /l<path> names the file that lists the names looked up in the bundles, /v<hex> the video mode. Where the
   services cannot be subscribed or a module does not start, the application is not run. The messages that
   native_printf has queued by the end are printed. */
int __cdecl main(int argc, char **argv)
{
    int mode_number;
    int i;
    char *message;

    rogue_memory_LogUsage("main");
    strcat(main_override_config, use_rogue_video ? "VIDEO=rogue " : "VIDEO=insane ");
    strcat(main_override_config, use_rogue_mouse ? "MOUSE=rogue " : "MOUSE=insane ");
    strcat(main_override_config, use_rogue_keyboard ? "KEYBOARD=rogue " : "KEYBOARD=insane ");
    strcat(main_override_config, use_rogue_joystick ? "JOYSTICK=rogue " : "JOYSTICK=insane ");
    strcat(main_override_config, use_rogue_memory ? "MEMORY=rogue" : "MEMORY=insane");

    rogue_memory_LogUsage("main, before LecShare_Initialize");
    /* note: native_printf returns nothing, where the hook's type has an int; no caller of the hook reads it */
    fett_lecshare = LecShare_Initialize((LecShare_PrintfFnPtr)native_printf, fett_lecshare_modules,
                                        "READANIM=insane_auto", main_override_config);
    if (fett_lecshare != NULL) {
        mode_number = DEFAULT_VIDEO_MODE;
        for (i = 1; i < argc; i++) {
            if (*argv[i] == '/') {
                switch (argv[i][1]) {
                case 'v':
                    sscanf(argv[i] + 2, "%x", &mode_number);
                    break;
                case 'l':
                    bundle_config(BUNDLE_CONFIG_LOG_PATH, argv[i] + 2, BUNDLE_CONFIG_END);
                    break;
                }
            }
        }

        zfilio_config(ZFILIO_CONFIG_EXTENSION, ".znm", ZFILIO_CONFIG_END);
        registry_config(REGISTRY_CONFIG_SOFTWARE, "software",
                        REGISTRY_CONFIG_COMPANY, "LucasArts Entertainment Company LLC",
                        REGISTRY_CONFIG_PRODUCT, "Rogue Squadron",
                        REGISTRY_CONFIG_VERSION, "v1.0",
                        REGISTRY_CONFIG_END);
        video_config(VIDEO_CONFIG_MODE, mode_number, VIDEO_CONFIG_END);
        bundle_config(BUNDLE_CONFIG_ROOT_DIR, "\\scoundrel\\data\\fett\\",
                      BUNDLE_CONFIG_DISK_PROMPT, wor_InsertDisk,
                      BUNDLE_CONFIG_END);
        rogue_add_script_constants(rogue_script_constant_table);
        script_config(SCRIPT_MAX_CODE, 200,
                      SCRIPT_MAX_THREADS, 35,
                      SCRIPT_NATIVES, rogue_script_natives,
                      SCRIPT_CONSTANTS, rogue_script_constants,
                      SCRIPT_CONFIG_END);

        rogue_memory_LogUsage("main, before LECSHARE_BatchSubscribe");
        if (fett_lecshare->BatchSubscribe(fett_lecshare_subscriptions, NULL) == 0) {
            rogue_memory_LogUsage("main, after LECSHARE_BatchSubscribe");
            if (LecShare_Startup() == 0) {
                app_game->ApplicationRun(argc, argv);
                LecShare_Shutdown();
            }
            fett_lecshare->BatchUnsubscribe(fett_lecshare_subscriptions);
        } else {
            native_printf("Application Subscription failed");
        }
        LecShare_Terminate();
    }

    while ((message = native_printf_next(0)) != NULL) {
        printf("%s\n", message);
    }
    return 0;
}

/* Ends the front end that fett_main has left running, or the one that main started, while the game goes on inside
   main's ApplicationRun: shuts the modules down, gives the application's services back and takes the modules out of
   the registry. */
void __cdecl fett_lecshare_cleanup(void)
{
    LecShare_Shutdown();
    fett_lecshare->BatchUnsubscribe(fett_lecshare_subscriptions);
    LecShare_Terminate();
}

/* Starts the front end again; argc and argv are read as main reads its own. With run_game it does what main does;
   without it, once the modules have started, it sets the front end up and returns with them running, for
   fett_lecshare_cleanup to end, and prints no messages. */
void __cdecl fett_main(int argc, char **argv, int run_game)
{
    int mode_number;
    int i;
    char *message;

    /* note: nothing empties fett_main_override_config, so each call adds its 66 characters (with the rogue providers)
       to those of the calls before, and the fourth runs past the 256 bytes */
    strcat(fett_main_override_config, use_rogue_video ? "VIDEO=rogue " : "VIDEO=insane ");
    strcat(fett_main_override_config, use_rogue_mouse ? "MOUSE=rogue " : "MOUSE=insane ");
    strcat(fett_main_override_config, use_rogue_keyboard ? "KEYBOARD=rogue " : "KEYBOARD=insane ");
    strcat(fett_main_override_config, use_rogue_joystick ? "JOYSTICK=rogue " : "JOYSTICK=insane ");
    strcat(fett_main_override_config, use_rogue_memory ? "MEMORY=rogue" : "MEMORY=insane");

    /* note: native_printf returns nothing, where the hook's type has an int; no caller of the hook reads it */
    fett_lecshare = LecShare_Initialize((LecShare_PrintfFnPtr)native_printf, fett_lecshare_modules,
                                        "READANIM=insane_auto", fett_main_override_config);
    if (fett_lecshare != NULL) {
        mode_number = DEFAULT_VIDEO_MODE;
        for (i = 1; i < argc; i++) {
            if (*argv[i] == '/') {
                switch (argv[i][1]) {
                case 'v':
                    sscanf(argv[i] + 2, "%x", &mode_number);
                    break;
                case 'l':
                    bundle_config(BUNDLE_CONFIG_LOG_PATH, argv[i] + 2, BUNDLE_CONFIG_END);
                    break;
                }
            }
        }

        zfilio_config(ZFILIO_CONFIG_EXTENSION, ".znm", ZFILIO_CONFIG_END);
        registry_config(REGISTRY_CONFIG_SOFTWARE, "software",
                        REGISTRY_CONFIG_COMPANY, "LucasArts Entertainment Company LLC",
                        REGISTRY_CONFIG_PRODUCT, "Rogue Squadron",
                        REGISTRY_CONFIG_VERSION, "v1.0",
                        REGISTRY_CONFIG_END);
        video_config(VIDEO_CONFIG_MODE, mode_number, VIDEO_CONFIG_END);
        bundle_config(BUNDLE_CONFIG_ROOT_DIR, "\\scoundrel\\data\\fett\\",
                      BUNDLE_CONFIG_DISK_PROMPT, wor_InsertDisk,
                      BUNDLE_CONFIG_END);
        rogue_add_script_constants(rogue_script_constant_table);
        script_config(SCRIPT_MAX_CODE, 200,
                      SCRIPT_MAX_THREADS, 35,
                      SCRIPT_NATIVES, rogue_script_natives,
                      SCRIPT_CONSTANTS, rogue_script_constants,
                      SCRIPT_CONFIG_END);

        if (fett_lecshare->BatchSubscribe(fett_lecshare_subscriptions, NULL) == 0) {
            if (LecShare_Startup() == 0) {
                if (!run_game) {
                    InitFettDefaults();
                    fett_module_initialize(argc, argv);
                    return;
                }
                app_game->ApplicationRun(argc, argv);
                LecShare_Shutdown();
            }
            fett_lecshare->BatchUnsubscribe(fett_lecshare_subscriptions);
        } else {
            native_printf("Application Subscription failed");
        }
        LecShare_Terminate();
    }

    while ((message = native_printf_next(0)) != NULL) {
        printf("%s\n", message);
    }
}
