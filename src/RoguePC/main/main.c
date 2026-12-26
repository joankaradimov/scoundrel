#include "rs3d_decls.h"

/* main.c: the game's course from the start of the program on. game_start_part1 is the main function that the
   system layer starts: it gets input, fonts and saved data ready and starts the Fett front end, from whose
   start game_start_part2 is called. That one loops for good over the front end, the cutscene before a level,
   the level, the cutscene after a completed one and the tally; current_progress.outcome, which says how the
   level ended, decides what comes next. */

/* the device types of gsys_SetInputBuffer */
#ifndef INPUT_BUFFER_JOYSTICKS
#define INPUT_BUFFER_JOYSTICKS 2
#endif
#ifndef INPUT_BUFFER_KEYBOARD
#define INPUT_BUFFER_KEYBOARD 3
#endif
#ifndef INPUT_BUFFER_MOUSE
#define INPUT_BUFFER_MOUSE 4
#endif

/* what SetGamePhase is told, which does nothing with it */
#ifndef GAME_PHASE_LEVEL
#define GAME_PHASE_LEVEL 0
#endif
#ifndef GAME_PHASE_FRONTEND
#define GAME_PHASE_FRONTEND 1
#endif
#ifndef GAME_PHASE_CUTSCENE
#define GAME_PHASE_CUTSCENE 2
#endif

/* current_game.Flags */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_NO_INTRO
#define GAME_FLAG_NO_INTRO 0x100 /* nothing sets it */
#endif
#ifndef GAME_FLAG_SHOWROOM
#define GAME_FLAG_SHOWROOM 0x200
#endif
#ifndef GAME_FLAG_PLAY_MOVIES
#define GAME_FLAG_PLAY_MOVIES 0x400
#endif
#ifndef GAME_FLAG_CUTSCENE_SKIPPED
#define GAME_FLAG_CUTSCENE_SKIPPED 0x800
#endif

#ifndef CHEAT_SHOWROOM
#define CHEAT_SHOWROOM 0x20 /* current_game.Cheats[0] */
#endif

/* current_progress.outcome: how the last level ended */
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

#ifndef FRONTEND_SCREEN_SELECT_LEVEL
#define FRONTEND_SCREEN_SELECT_LEVEL 1
#endif
#ifndef FRONTEND_SCREEN_FETT
#define FRONTEND_SCREEN_FETT 2 /* the Fett front end */
#endif
#ifndef FRONTEND_SCREEN_TITLE
#define FRONTEND_SCREEN_TITLE 3 /* the game's own menus */
#endif
#ifndef FRONTEND_SCREEN_TALLY
#define FRONTEND_SCREEN_TALLY 4
#endif
#ifndef FRONTEND_SCREEN_CREDITS
#define FRONTEND_SCREEN_CREDITS 9
#endif
#ifndef FRONTEND_SCREEN_LEGAL
#define FRONTEND_SCREEN_LEGAL 10
#endif

/* the mode of FRONTEND_SCREEN_TITLE */
#ifndef TITLE_FLAG_TIMEOUT
#define TITLE_FLAG_TIMEOUT 0x1
#endif
#ifndef TITLE_FLAG_LEAVE
#define TITLE_FLAG_LEAVE 0x2
#endif
#ifndef TITLE_FLAG_HISCORES
#define TITLE_FLAG_HISCORES 0x4
#endif
#ifndef TITLE_FLAG_CHOOSE_LANGUAGE
#define TITLE_FLAG_CHOOSE_LANGUAGE 0x8
#endif

/* the mode of FRONTEND_SCREEN_TALLY */
#ifndef TALLY_MODE_COMPLETE
#define TALLY_MODE_COMPLETE 0
#endif
#ifndef TALLY_MODE_FAILED
#define TALLY_MODE_FAILED 1
#endif
#ifndef TALLY_MODE_LEFT_LEVEL
#define TALLY_MODE_LEFT_LEVEL 2 /* looks and sounds like TALLY_MODE_FAILED */
#endif
#ifndef TALLY_MODE_GAME_OVER
#define TALLY_MODE_GAME_OVER 3
#endif

#ifndef CUTSCENE_INTRO
#define CUTSCENE_INTRO 0
#endif
#ifndef CUTSCENE_EXTRO
#define CUTSCENE_EXTRO 1
#endif
#ifndef CUTSCENE_SPECIAL
#define CUTSCENE_SPECIAL 2
#endif
#ifndef CUTSCENE_LOGOS
#define CUTSCENE_LOGOS 19 /* the special cutscene with the logos, as an id and in game_level */
#endif

#ifndef SEEN_LANGUAGE_MENU
#define SEEN_LANGUAGE_MENU 5 /* load_save_SetCutsceneSeen: the choice of a language at the first start */
#endif

#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15 /* the last level of the story */
#endif
#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16 /* the first of the bonus levels, which follow the story's */
#endif

/* First half of the game's start-up, the main function that game_boot_config names. thread is the gsys
   thread it runs on, whose id goes into game_thread_id. Sets up the input buffers, the fonts, the
   saved data and the detail settings, and starts Fett, which runs the rest of the game
   (game_start_part2): FettMain_StartupFett comes back only when that has ended or Fett did not start. */
void __stdcall game_start_part1(gsys_thread *thread)
{
    game_thread_id = thread->id;
    gsys_SetInputBuffer(INPUT_BUFFER_JOYSTICKS, joystick_state);
    gsys_SetInputBuffer(INPUT_BUFFER_KEYBOARD, &keyboard_state);
    gsys_SetInputBuffer(INPUT_BUFFER_MOUSE, &mouse_state);
    fonts_Init();
    srand(1);
    SetGamePhase(GAME_PHASE_FRONTEND);
    load_save_Init();
    PickDetailSettings();
    hud_variant = 0;
    opkg_variant = (short)opkg_type;
    FettMain_StartupFett();
}

/* Second half of the game's start-up and its outermost loop, which never ends: the logos, the front end,
   then the level chosen there with its two cutscenes and its tally, and the front end again. What comes
   after a level follows from current_progress.outcome. A level that failed is started again after its tally as
   long as there are lives, without a choice of level or craft in between. */
void __cdecl game_start_part2(void)
{
    uchar screen;
    uchar mode;
    uchar level;
    uchar old_max_level;

    /* not in the original, where everything before the menu has 640x480 pixels too. The timer draws the mouse pointer from a
       thread of its own, which must not happen while the size changes; FettMain_FruteLoop resumes it, as it does whenever
       the menu comes back */
    app_timer->suspend();
    ApplyStartResolution();
    while (true) {
        current_game.Flags &= ~GAME_FLAG_DEMO;
        current_game.Flags &= ~GAME_FLAG_SHOWROOM;
        current_game.Flags &= ~GAME_FLAG_PLAY_MOVIES;
        current_game.Cheats[0] &= ~CHEAT_SHOWROOM;
        SetGamePhase(GAME_PHASE_FRONTEND);

        if (current_progress.first_start != 0) {
            if (legal_screen_enabled) {
                main_frontend_Run(&current_game, FRONTEND_SCREEN_LEGAL, 0);
            }
            /* note: load_save_IsPAL is always false on the PC, so the languages are not offered */
            if (load_save_IsPAL() && !load_save_GetCutsceneSeen(SEEN_LANGUAGE_MENU)) {
                SetGamePhase(GAME_PHASE_FRONTEND);
                main_frontend_Run(&current_game, FRONTEND_SCREEN_TITLE,
                                  TITLE_FLAG_TIMEOUT | TITLE_FLAG_LEAVE | TITLE_FLAG_CHOOSE_LANGUAGE);
                load_save_SetCutsceneSeen(SEEN_LANGUAGE_MENU);
            }
        }

        if (current_progress.game_started == 0 && current_progress.outcome != OUTCOME_QUIT
            && current_progress.outcome != OUTCOME_DEMO_INTERRUPTED
            && current_progress.outcome != OUTCOME_GAME_OVER) {
            SetGamePhase(GAME_PHASE_CUTSCENE);
            cutscene_Play(CUTSCENE_LOGOS, CUTSCENE_SPECIAL, 0);
        }

    front_end:
        /* note: the first of the two screens has no effect; and the screens this starts with do not read
           mode, only a FRONTEND_SCREEN_TITLE or FRONTEND_SCREEN_TALLY that came after them would */
        screen = FRONTEND_SCREEN_TITLE;
        mode = current_progress.show_hiscores != 0 ? TITLE_FLAG_HISCORES : 0;
        screen = FRONTEND_SCREEN_FETT;
        SetGamePhase(GAME_PHASE_FRONTEND);
        main_frontend_Run(&current_game,
                          current_progress.game_started == 1 ? FRONTEND_SCREEN_SELECT_LEVEL : screen, mode);

        if ((current_game.Flags & GAME_FLAG_PLAY_MOVIES) != 0) {
            /* the intro and the extro of every level of the story, until one is skipped */
            current_game.Flags &= ~GAME_FLAG_CUTSCENE_SKIPPED;
            SetGamePhase(GAME_PHASE_CUTSCENE);
            for (level = 0; level <= LEVEL_CALAMARI; level++) {
                current_game.Craft = (uchar)main_frontend_level_crafts[level];
                cutscene_Play(level, CUTSCENE_INTRO, 0);
                if ((current_game.Flags & GAME_FLAG_CUTSCENE_SKIPPED) != 0) {
                    break;
                }
                current_game.Craft = (uchar)main_frontend_level_crafts[level];
                cutscene_Play(level, CUTSCENE_EXTRO, 0);
                if ((current_game.Flags & GAME_FLAG_CUTSCENE_SKIPPED) != 0) {
                    break;
                }
            }
            current_game.Flags &= ~GAME_FLAG_CUTSCENE_SKIPPED;
            current_game.Flags &= ~GAME_FLAG_PLAY_MOVIES;
            current_game.Level = 0;
            current_progress.game_started = 0;
            FettMain_StartupFett();
            goto front_end;
        }

        /* the level, again and again while it fails and lives are left */
        game_loop_first_attempt = true;
        while (true) {
            if ((current_game.Flags & GAME_FLAG_NO_INTRO) == 0) {
                SetGamePhase(GAME_PHASE_CUTSCENE);
                cutscene_Play(current_game.Level, CUTSCENE_INTRO, 0);
                if ((current_game.Flags & GAME_FLAG_DEMO) != 0
                    && (current_game.Flags & GAME_FLAG_CUTSCENE_SKIPPED) != 0) {
                    current_game.Flags &= ~GAME_FLAG_CUTSCENE_SKIPPED;
                    current_game.Flags &= ~GAME_FLAG_DEMO;
                    current_progress.outcome = OUTCOME_DEMO_INTERRUPTED;
                    current_progress.game_started = 0;
                    load_save_AdvanceDemo();
                    goto front_end;
                }
            }

            SetGamePhase(GAME_PHASE_LEVEL);
            controller_SetupDemoMode();
            params_InitLevel();
            boot_ResetHALAndSound(&game_boot_config.display, &game_boot_config.hal, &game_boot_config.sound);
            game_resource_file = gsys_RegisterResource("data");
            gsys_RegisterResource("data2");
            GameLoop_InitLevel();
            GameLoop_Run();
            GameLoop_ExitLevel();
            gsys_UnregisterResource(game_resource_file);
            gsys_UnregisterResource(-1);

            if (current_progress.outcome != OUTCOME_DEMO_ENDED
                && current_progress.outcome != OUTCOME_DEMO_INTERRUPTED
                && current_progress.outcome != OUTCOME_COMPLETE) {
                load_save_RestoreUpgrades();
            }

            switch (current_progress.outcome) {
            case OUTCOME_COMPLETE:
                SetGamePhase(GAME_PHASE_CUTSCENE);
                cutscene_Play(current_game.Level, CUTSCENE_EXTRO, 0);
                old_max_level = current_progress.max_level;
                load_save_ResetLives();
                current_progress.max_level = (uchar)(current_game.Level + 1 > current_progress.max_level
                                                         ? current_game.Level + 1
                                                         : current_progress.max_level);
                SetGamePhase(GAME_PHASE_FRONTEND);
                main_frontend_Run(&current_game, FRONTEND_SCREEN_TALLY, TALLY_MODE_COMPLETE);
                if (current_game.Level >= LEVEL_BRONZE_BONUS) {
                    goto level_over;
                }
                /* the ending comes when the story's last level is completed for the first time, and whenever
                   the tally has given a new award for the medals of all the story's levels */
                if ((current_game.Level == LEVEL_CALAMARI && old_max_level <= LEVEL_CALAMARI)
                    || current_progress.show_ending != 0) {
                    SetGamePhase(GAME_PHASE_CUTSCENE);
                    cutscene_PlayEnding(current_progress.level_medals, 0);
                    SetGamePhase(GAME_PHASE_FRONTEND);
                    main_frontend_Run(&current_game, FRONTEND_SCREEN_CREDITS, 0);
                    current_progress.game_started = 0;
                    current_progress.show_hiscores = 1;
                    current_progress.outcome = OUTCOME_GAME_OVER;
                } else {
                    current_game.Level++;
                }
                goto level_over;

            case OUTCOME_FAILED:
                game_loop_first_attempt = false;
                current_progress.lives[0]--;
                if (current_progress.lives[0] <= 0) {
                    goto game_over;
                }
                SetGamePhase(GAME_PHASE_FRONTEND);
                main_frontend_Run(&current_game, FRONTEND_SCREEN_TALLY, TALLY_MODE_FAILED);
                break;

            case OUTCOME_NONE:
                /* the player left the level from the pause menu, which costs a life too */
                current_progress.lives[0]--;
                if (current_progress.lives[0] <= 0) {
                    goto game_over;
                }
                SetGamePhase(GAME_PHASE_FRONTEND);
                main_frontend_Run(&current_game, FRONTEND_SCREEN_TALLY, TALLY_MODE_LEFT_LEVEL);
                goto level_over;

            case OUTCOME_GAME_OVER:
            game_over:
                current_progress.game_started = 0;
                current_progress.outcome = OUTCOME_GAME_OVER;
                SetGamePhase(GAME_PHASE_FRONTEND);
                main_frontend_Run(&current_game, FRONTEND_SCREEN_TALLY, TALLY_MODE_GAME_OVER);
                current_progress.show_hiscores = 1;
                goto level_over;

            case OUTCOME_DEMO_ENDED:
            case OUTCOME_DEMO_INTERRUPTED:
                controller_RestoreDemoSettings();
                current_progress.game_started = 0;
                load_save_AdvanceDemo();
                goto level_over;

            case OUTCOME_QUIT:
                current_progress.game_started = 0;
                current_progress.show_hiscores = 0;
                goto level_over;

            default:
                _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\main.c", 623);
                break;
            }
        }
    level_over:;
    }
}
