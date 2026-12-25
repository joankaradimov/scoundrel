#include "rs3d_decls.h"

/* FettMain: the Fett front end as the game runs it: its start and shutdown, the loading of its sounds and
   speech, and its main loop, which runs the scripted views (title, login, options) a frame at a time with
   the theme song until something has the front end leave. main_frontend_Run calls the loop for its Fett
   screen and goes on with the screen it returns. The first start runs main, and with it the whole game: it
   returns only when that ends or when a part of Fett does not start. */

/* the masks of FettMain_LoadResources and FettMain_FreeResources */
#ifndef FETT_RES_TILE_LAYER
#define FETT_RES_TILE_LAYER 0x02
#endif
#ifndef FETT_RES_SOUND
#define FETT_RES_SOUND 0x04
#endif
#ifndef FETT_RES_SPEECH
#define FETT_RES_SPEECH 0x08
#endif
#ifndef FETT_RES_ALL
#define FETT_RES_ALL 0x10
#endif
/* FettStartScreen: the view FettMain_FruteLoop starts with; any other value is the login */
#ifndef FETT_SCREEN_TITLE
#define FETT_SCREEN_TITLE 1
#endif
#ifndef FETT_SCREEN_OPTIONS
#define FETT_SCREEN_OPTIONS 3
#endif
/* Next_N64: main_frontend_Run's screen that selects the level */
#ifndef FRONTEND_SCREEN_SELECT_LEVEL
#define FRONTEND_SCREEN_SELECT_LEVEL 1
#endif
/* game_progress.outcome: 0 is also a mission given up in the pause menu */
#ifndef OUTCOME_NONE
#define OUTCOME_NONE 0
#endif
#ifndef OUTCOME_COMPLETE
#define OUTCOME_COMPLETE 1
#endif
#ifndef OUTCOME_FAILED
#define OUTCOME_FAILED 2
#endif
#ifndef OUTCOME_GAME_OVER
#define OUTCOME_GAME_OVER 3
#endif
#ifndef OUTCOME_DEMO_ENDED
#define OUTCOME_DEMO_ENDED 4
#endif
#ifndef OUTCOME_DEMO_INTERRUPTED
#define OUTCOME_DEMO_INTERRUPTED 5
#endif
#ifndef OUTCOME_QUIT
#define OUTCOME_QUIT 6
#endif
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
/* the song "roguetheme" and the sound group it is played from */
#ifndef SOUND_GROUP_ROGUE_THEME
#define SOUND_GROUP_ROGUE_THEME 31
#endif
#ifndef SONG_ROGUETHEME
#define SONG_ROGUETHEME 92 /* a name of song_names */
#endif
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
/* game_state.Volumes */
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif

/* Starts the Fett front end. The first call sets the video tile layer up from game_boot_config.display,
   selects the rogue_ modules for video, memory, mouse, keyboard and joystick, logs the program's
   version, reads which input devices there are, registers the script constants and runs main, which
   runs the game: it comes back only when that ends, or when a service or a module of Fett does not
   start. A later call starts Fett again when
   FettMain_ShutdownFett has shut it down, and does nothing else. */
void __cdecl FettMain_StartupFett(void)
{
    int argc = 1;
    char *argv[10] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};

    if (FirstFettStartup) {
        FirstFettStartup = false;
        video_screen_width = game_boot_config.display.width;
        video_screen_height = game_boot_config.display.height;
        video_tile_columns = 20;
        video_tile_rows = 20;
        /* note: ceil has nothing to do, the division is one of integers */
        video_bytes_per_pixel = (int)ceil(game_boot_config.display.depth / 8);
        /* note: the five are int in the module that reads them, but this one stores a single byte into each:
           most likely it declared them as bool */
        *(bool *)&use_rogue_video = true;
        *(bool *)&use_rogue_memory = true;
        *(bool *)&use_rogue_mouse = true;
        *(bool *)&use_rogue_keyboard = true;
        *(bool *)&use_rogue_joystick = true;
        log_printf("===================================================\n"
                   "SCOUNDREL PC ---> Version %.3f, (US_Build %d) <---\n\n", 1.0, 59);
        gsys_GetInputInfo(&input_info);
        controller_AddPovAxis();
        controller_ReadJoystickGUID();
        AddScriptConstants();
        main(argc, argv);
    } else if (FettShutDown) {
        fett_main(argc, argv, 0);
    }
    FettShutDown = false;
}

/* Shuts the Fett front end down, unless it is shut down already. FettMain_StartupFett starts it again. */
void __cdecl FettMain_ShutdownFett(void)
{
    if (!FettShutDown) {
        rogue_memory_LogUsage("FettMain_ShutdownFett, before fett_module_terminate");
        fett_module_terminate();
        rogue_memory_LogUsage("FettMain_ShutdownFett, after fett_module_terminate");
        fett_lecshare_cleanup();
        rogue_memory_LogUsage("FettMain_ShutdownFett, after fett_lecshare_cleanup");
        FettShutDown = true;
    }
}

/* Runs the Fett front end until LeaveFett is set while GamePaused is not, and returns Next_N64, the screen
   main_frontend_Run goes to next: FRONTEND_SCREEN_SELECT_LEVEL unless something has set another one
   meanwhile. load_flags and free_flags (FETT_RES_ masks) say what it loads first and frees at the
   end. The view it starts with follows from how the last level ended and from FettStartScreen. With a
   game started, a failed level leaves at once, without a view, and so does an outcome above
   OUTCOME_QUIT. Once FettQuitRequested is set it shuts Fett down and ends the program instead of returning. */
ushort __cdecl FettMain_FruteLoop(uint load_flags, uint free_flags)
{
    uint song = SND_ID_ERROR;
    float dt = 1.0f / 30.0f;
    bool first_frame = true;
    uchar input = 0;
    int idle_time = 120000; /* note: nothing reads it; most likely the wait for a demo, in ms. Nothing uses what
                              the loop gathers in input either */
    char script_name[64];

    FettMain_LoadResources(load_flags);
    LeaveFett = false;
    GamePaused = false;
    Next_N64 = FRONTEND_SCREEN_SELECT_LEVEL;

    switch (current_progress.outcome) {
    case OUTCOME_GAME_OVER:
        strcpy(script_name, "rogueLogin_P.slb");
        break;
    case OUTCOME_QUIT:
        current_progress.outcome = OUTCOME_NONE;
        FettMain_StartupFett();
        strcpy(script_name, "rogueLogin_P.slb");
        break;
    case OUTCOME_DEMO_ENDED:
        idle_time = 15000;
        current_progress.outcome = OUTCOME_NONE;
        FettMain_StartupFett();
        strcpy(script_name, "rogueTitle2_P.slb");
        break;
    case OUTCOME_DEMO_INTERRUPTED:
        current_progress.outcome = OUTCOME_NONE;
        FettMain_StartupFett();
        strcpy(script_name, "rogueLogin_P.slb");
        break;
    case OUTCOME_FAILED:
        if (current_progress.game_started != 0) {
            goto leave;
        }
        /* fall through */
    case OUTCOME_NONE:
    case OUTCOME_COMPLETE:
        if (game_loop_state == GAME_LOOP_PAUSED) {
            app_game->PauseGame();
        } else if (current_progress.game_started != 0 && game_loop_state == GAME_LOOP_EXIT) {
            FettStartScreen = FETT_SCREEN_OPTIONS;
        } else if (current_progress.game_started == 0) {
            LeaveFett = false;
        }
        switch (FettStartScreen) {
        case FETT_SCREEN_TITLE:
            strcpy(script_name, "rogueTitle2_P.slb");
            break;
        case FETT_SCREEN_OPTIONS:
            strcpy(script_name, "config\\general_P.slb");
            break;
        default:
            strcpy(script_name, "rogueLogin_P.slb");
            break;
        }
        FettStartScreen = 0;
        break;
    default:
        goto leave;
    }

    if (current_progress.first_start == 0 || !legal_screen_enabled) {
        audio_PushGroup(SOUND_GROUP_ROGUE_THEME);
        audio_LoadSong(game_thread_id, SONG_ROGUETHEME);
        sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    }
    song = sndSeqPlay(SOUND_GROUP_ROGUE_THEME, SONG_ROGUETHEME, audio_GetSongData(SONG_ROGUETHEME), NULL);
    sndVolume(120, 200, SND_MUSIC_VOLGROUPS);
    app_timer->resume();
    ViewSet("rogue\\", script_name, 0);
    rogue_memory_LogUsage("FettMain_FruteLoop, before the main loop");

    while (FettQuitRequested == 0) {
        gsys_ReadInput();
        input = (uchar)rogue_mouse_Update();
        input = rogue_keyboard_Update() != 0 || input != 0;
        input = rogue_joystick_Update() != 0 || input != 0;

        if (LeaveFett && !GamePaused) {
        leave:
            rogue_memory_LogUsage("FettMain_FruteLoop, turning off fett temporarily");
            app_timer->suspend();
            sndSeqVolume(0, 800, song, SND_SEQVOL_STOP);
            while (sndSeqGetValid(song)) {
            }
            /* note: audio_UnloadSong takes a song's id, SONG_ROGUETHEME, and gets the sequence's; SND_ID_ERROR,
               when no song was started, is its ALL_SONGS */
            audio_UnloadSong((int)song);
            FettMain_FreeResources(free_flags);
            rogue_memory_LogUsage("FettMain_FruteLoop, before returning Next_N64 thing");
            if ((current_game.Flags & GAME_FLAG_DEMO) == 0) {
                vid_sprite_ClearAll();
            }
            return Next_N64;
        }

        /* while the first frame runs, the video module's blits and the sprites leave the screen alone */
        if (first_frame) {
            video_useBuffer(true);
        }
        FettQuitRequested = (uchar)RunEditorFrame();
        if (video_sprites_poll) {
            vid_sprite_handler();
        }
        if (first_frame) {
            video_useBuffer(false);
            first_frame = false;
        }
        SpeechUpdate(dt);
        if (hal_CheckRestored()) {
            gra_BlitRawScreen();
        }
        CheckSnapKey();
    }

    sndSeqVolume(0, 900, song, SND_SEQVOL_STOP);
    while (sndSeqGetValid(song)) {
    }
    rogue_memory_LogUsage("FettMain_FruteLoop, before final close stuff");
    FettMain_FreeResources(FETT_RES_ALL);
    FettMain_ShutdownFett();
    pc_cifr_LoadCraftEffects(-1);
    hal_Quit();
}

/* Frees what mask (FETT_RES_ flags, FETT_RES_ALL for the three) names: the speech package, the sound
   files and the video tile layer. With the sound files it closes every registered resource file. */
void __cdecl FettMain_FreeResources(uint mask)
{
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_SPEECH) != 0) {
        SpeechFreePackage();
    }
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_SOUND) != 0) {
        audio_FreeSndFiles();
        gsys_UnregisterResource(game_resource_file);
        gsys_UnregisterResource(-1);
    }
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_TILE_LAYER) != 0) {
        video_FreeTileLayer();
    }
}

/* Loads what mask (FETT_RES_ flags, FETT_RES_ALL for the three) names: the video tile layer, the sound
   files, for which it opens the resource files data and data2, and the speech package, which plays at the
   game's voice volume. It tests none of their results. */
void __cdecl FettMain_LoadResources(uint mask)
{
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_TILE_LAYER) != 0) {
        video_CreateTileLayer();
    }
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_SOUND) != 0) {
        game_resource_file = gsys_RegisterResource("data");
        gsys_RegisterResource("data2");
        audio_LoadSndFiles();
    }
    if ((mask & FETT_RES_ALL) != 0 || (mask & FETT_RES_SPEECH) != 0) {
        SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    }
}

/* Script native: returns 1 while FettStartScreen is FETT_SCREEN_OPTIONS, else 0.
   note: FettMain_FruteLoop sets it back to 0 when it has picked a view by it, before the view's scripts run. */
int __cdecl IsGameInProgress(void)
{
    return FettStartScreen == FETT_SCREEN_OPTIONS;
}
