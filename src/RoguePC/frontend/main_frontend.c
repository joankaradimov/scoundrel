#include "rs3d_decls.h"

/* main_frontend.c: runs the front end, the screens between the levels. main_frontend_Run goes from screen to
   screen (the Fett menus, the title's menus, level selection, hangar, crawl, tally, credits and others),
   restarts the display and the sound with each screen's own configuration, and returns when a level is to
   start or the front end is left; the main loop calls it before a level, and after one for the tally. The
   rules of what the player may choose are here too: the levels, the craft a level can be flown with, the
   secondary weapon a craft takes along, and what the medals unlock. */

/* The front end's screens: main_frontend_Run's screen, main_frontend_screen and Next_N64. */
#ifndef FRONTEND_SCREEN_SELECT_CRAFT
#define FRONTEND_SCREEN_SELECT_CRAFT 0 /* the hangar */
#endif
#ifndef FRONTEND_SCREEN_SELECT_LEVEL
#define FRONTEND_SCREEN_SELECT_LEVEL 1 /* the bridge */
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
#ifndef FRONTEND_SCREEN_DIFFICULTY
#define FRONTEND_SCREEN_DIFFICULTY 5
#endif
#ifndef FRONTEND_SCREEN_CONTROL_SET
#define FRONTEND_SCREEN_CONTROL_SET 6
#endif
#ifndef FRONTEND_SCREEN_CRAWL
#define FRONTEND_SCREEN_CRAWL 7
#endif
#ifndef FRONTEND_SCREEN_CUTSCENE_TYPE
#define FRONTEND_SCREEN_CUTSCENE_TYPE 8
#endif
#ifndef FRONTEND_SCREEN_CREDITS
#define FRONTEND_SCREEN_CREDITS 9
#endif
#ifndef FRONTEND_SCREEN_LEGAL
#define FRONTEND_SCREEN_LEGAL 10
#endif
#ifndef FRONTEND_SCREEN_SHOWROOM
#define FRONTEND_SCREEN_SHOWROOM 11
#endif
#ifndef FRONTEND_SCREEN_HISCORES
#define FRONTEND_SCREEN_HISCORES 12
#endif
#ifndef FRONTEND_SCREEN_BIOS
#define FRONTEND_SCREEN_BIOS 13
#endif
/* no screens: both of these end main_frontend_Run */
#ifndef FRONTEND_SCREEN_START_LEVEL
#define FRONTEND_SCREEN_START_LEVEL 14 /* level and craft are chosen */
#endif
#ifndef FRONTEND_SCREEN_LEAVE
#define FRONTEND_SCREEN_LEAVE 15
#endif

/* FettStartScreen */
#ifndef FETT_SCREEN_TITLE
#define FETT_SCREEN_TITLE 1
#endif
#ifndef FETT_SCREEN_LOGIN
#define FETT_SCREEN_LOGIN 2
#endif
#ifndef FETT_RES_TILE_LAYER
#define FETT_RES_TILE_LAYER 0x02
#endif
#ifndef FETT_RES_SPEECH
#define FETT_RES_SPEECH 0x08
#endif

/* title_RunMenu's flags */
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
#ifndef TITLE_FLAG_BIOS
#define TITLE_FLAG_BIOS 0x10
#endif

#ifndef OUTCOME_GAME_OVER
#define OUTCOME_GAME_OVER 3
#endif

/* current_game.Flags */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_SHOWROOM
#define GAME_FLAG_SHOWROOM 0x200
#endif
#ifndef GAME_FLAG_PLAY_MOVIES
#define GAME_FLAG_PLAY_MOVIES 0x400
#endif

/* current_game.Cheats[0] */
#ifndef CHEAT_ALL_LEVELS
#define CHEAT_ALL_LEVELS 0x1 /* the story levels */
#endif
#ifndef CHEAT_FALCON
#define CHEAT_FALCON 0x4
#endif
#ifndef CHEAT_TIE_INTER
#define CHEAT_TIE_INTER 0x8
#endif
#ifndef CHEAT_SHOWROOM
#define CHEAT_SHOWROOM 0x20
#endif
#ifndef CHEAT_CREDITS
#define CHEAT_CREDITS 0x200000
#endif
#ifndef CHEAT_SKIP_SELECTION
#define CHEAT_SKIP_SELECTION 0x2000000 /* the title's menus lead out of the front end, not to the bridge */
#endif
#ifndef CHEAT_BRONZE_BONUS_LEVEL
#define CHEAT_BRONZE_BONUS_LEVEL 0x4000000
#endif
#ifndef CHEAT_SILVER_BONUS_LEVEL
#define CHEAT_SILVER_BONUS_LEVEL 0x8000000
#endif
#ifndef CHEAT_GOLD_BONUS_LEVEL
#define CHEAT_GOLD_BONUS_LEVEL 0x10000000
#endif

/* current_game.Options: upgrades that replace a weapon by its homing kind */
#ifndef OPTION_HOMING_MISSILE
#define OPTION_HOMING_MISSILE 0x1000
#endif
#ifndef OPTION_HOMING_TORPEDO
#define OPTION_HOMING_TORPEDO 0x4000
#endif
#ifndef OPTION_HOMING_CLUSTER_MISSILE
#define OPTION_HOMING_CLUSTER_MISSILE 0x8000
#endif
/* current_game.Options: a medal of this rank or a better one on each bonus level */
#ifndef OPTION_BONUS_BRONZE
#define OPTION_BONUS_BRONZE 0x40000 /* gives the Falcon */
#endif
#ifndef OPTION_BONUS_SILVER
#define OPTION_BONUS_SILVER 0x80000 /* gives the TIE interceptor */
#endif
#ifndef OPTION_BONUS_GOLD
#define OPTION_BONUS_GOLD 0x100000 /* gives ALL_CRAFTS */
#endif
/* current_game.Options: the same on each story level; each gives a bonus level */
#ifndef OPTION_STORY_BRONZE
#define OPTION_STORY_BRONZE 0x200000
#endif
#ifndef OPTION_STORY_SILVER
#define OPTION_STORY_SILVER 0x400000
#endif
#ifndef OPTION_STORY_GOLD
#define OPTION_STORY_GOLD 0x800000
#endif

#ifndef MEDAL_BRONZE
#define MEDAL_BRONZE 1
#endif
#ifndef MEDAL_SILVER
#define MEDAL_SILVER 2
#endif
#ifndef MEDAL_GOLD
#define MEDAL_GOLD 3
#endif

/* Levels: the story's are 0 to 15, and three bonus levels follow. */
#ifndef LAST_STORY_LEVEL
#define LAST_STORY_LEVEL 15
#endif
#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16
#endif
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif
#ifndef LEVEL_GOLD_BONUS
#define LEVEL_GOLD_BONUS 18
#endif

#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif
/* Craft masks have the bit 1 << craft for each craft. */
#ifndef STORY_CRAFTS
#define STORY_CRAFTS (1 << CRAFT_XWING | 1 << CRAFT_AWING | 1 << CRAFT_VWING)
#endif
#ifndef ALL_CRAFTS
#define ALL_CRAFTS 0x7f /* CRAFT_XWING to CRAFT_TIE_INTER */
#endif

/* The secondary weapons. */
#ifndef SCND_ION_CANNON
#define SCND_ION_CANNON 1
#endif
#ifndef SCND_MISSILE
#define SCND_MISSILE 2
#endif
#ifndef SCND_HOMING_MISSILE
#define SCND_HOMING_MISSILE 3
#endif
#ifndef SCND_BOMB
#define SCND_BOMB 4
#endif
#ifndef SCND_TORPEDO
#define SCND_TORPEDO 5
#endif
#ifndef SCND_TOW_CABLE
#define SCND_TOW_CABLE 6
#endif
#ifndef SCND_CLUSTER_MISSILE
#define SCND_CLUSTER_MISSILE 7
#endif
#ifndef SCND_HOMING_TORPEDO
#define SCND_HOMING_TORPEDO 8
#endif
#ifndef SCND_HOMING_CLUSTER_MISSILE
#define SCND_HOMING_CLUSTER_MISSILE 9
#endif
#ifndef WEAPON_NONE
#define WEAPON_NONE 0xff
#endif

#ifndef BRIDGE_RUNNING
#define BRIDGE_RUNNING 0xffffff
#endif
#ifndef BRIDGE_CANCELLED
#define BRIDGE_CANCELLED 0xfffffe
#endif
#ifndef HANGAR_RUNNING
#define HANGAR_RUNNING 0xffffff
#endif
#ifndef HANGAR_CANCELLED
#define HANGAR_CANCELLED 0xfffffe
#endif
#ifndef NO_CRAWL
#define NO_CRAWL 0xff
#endif

/* main_frontend_Choose's lists */
#ifndef CHOOSE_LEVEL
#define CHOOSE_LEVEL 1
#endif
#ifndef CHOOSE_CRAFT
#define CHOOSE_CRAFT 2
#endif
#ifndef CHOOSE_DIFFICULTY
#define CHOOSE_DIFFICULTY 3
#endif
#ifndef CHOOSE_CONTROL_SET
#define CHOOSE_CONTROL_SET 4
#endif
#ifndef CHOOSE_CUTSCENE_TYPE
#define CHOOSE_CUTSCENE_TYPE 5
#endif

/* Text strings: the first of the difficulties' and of the craft's names; the levels' start at 0. */
#ifndef TEXT_DIFFICULTIES
#define TEXT_DIFFICULTIES 20
#endif
#ifndef TEXT_CRAFT_NAMES
#define TEXT_CRAFT_NAMES 24
#endif

#ifndef NUM_LEVELS
#define NUM_LEVELS 19
#endif
#ifndef NUM_CRAFT_TYPES
#define NUM_CRAFT_TYPES 9
#endif
#ifndef NUM_CONTROL_SETS
#define NUM_CONTROL_SETS 4
#endif

#ifndef BUTTONS_UP
#define BUTTONS_UP 0x200800
#endif
#ifndef BUTTONS_DOWN
#define BUTTONS_DOWN 0x100400
#endif
#ifndef BUTTONS_CHOOSE
#define BUTTONS_CHOOSE 0x5000 /* BUTTON_CANCEL is one of the two */
#endif

#ifndef VSYNC_ENABLED
#define VSYNC_ENABLED 4 /* CurrentSettings.Video */
#endif
#ifndef HAL_CONFIG_VSYNC
#define HAL_CONFIG_VSYNC 0x1
#endif
#ifndef DEVICE_DRIVER_GLIDE
#define DEVICE_DRIVER_GLIDE 1
#endif

/* Not in the original, where these screens too have 640x480 pixels. Says whether screen takes the size that the player
   chose for the missions: the briefing room, the hangar, the text that leads into a mission, the score screen after it and
   the copyright notice at the start, unless that size is below 640x480, where their letters could not be read. */
static bool main_frontend_TakesChosenSize(uchar screen)
{
    return (screen == FRONTEND_SCREEN_SELECT_LEVEL || screen == FRONTEND_SCREEN_SELECT_CRAFT
            || screen == FRONTEND_SCREEN_CRAWL || screen == FRONTEND_SCREEN_TALLY || screen == FRONTEND_SCREEN_LEGAL)
           && main_frontend_saved_config.display.width >= 640 && main_frontend_saved_config.display.height >= 480;
}

/* Not in the original. Puts the chosen size into game_boot_config for screen. The borders above and below are as large a
   part of the picture as in main_frontend_screen_configs; on a screen narrower than 4 to 3 they are larger, so that the
   picture still shows everything that it shows at 640x480. */
static void main_frontend_SetChosenSize(uchar screen)
{
    int width = main_frontend_saved_config.display.width;
    int height = main_frontend_saved_config.display.height;
    int fit = width * 3 / 4 < height ? width * 3 / 4 : height;
    int view_height = fit * main_frontend_screen_configs[screen].Height / 480;

    game_boot_config.display.width = (ushort)width;
    game_boot_config.display.height = (ushort)view_height;
    game_boot_config.hal.border_top = (ushort)((height - view_height) / 2);
    game_boot_config.hal.border_bottom = (ushort)(height - view_height - game_boot_config.hal.border_top);
}

/* Runs the front end from screen, a FRONTEND_SCREEN_ value, through the screens that follow from what
   the player does, until one leads to FRONTEND_SCREEN_START_LEVEL or FRONTEND_SCREEN_LEAVE. The display
   and the sound are restarted for each screen with its entry of main_frontend_screen_configs. The choices go
   into game, whose Weapon is set at the end; a demo's level and craft and the T-16 for LEVEL_BRONZE_BONUS
   go into current_game.
   mode is the first FRONTEND_SCREEN_TITLE's TITLE_FLAG_ bits or a FRONTEND_SCREEN_TALLY's tally mode; the
   other screens do not read it. game_boot_config has its old values again on return, but for the display
   settings and HAL flags that the Fett screen may have changed; the display and the sound are not restarted
   with them here. */
void __cdecl main_frontend_Run(game_state *game, uchar screen, int mode)
{
    bool legal_shown = false;
    uint fett_resources;
    uchar crawl;

    main_frontend_screen = screen;
    main_frontend_running = true;
    gsys_memcpy(&main_frontend_saved_config, &game_boot_config, sizeof(boot_config));
    buttons_Reset();

    do {
        sndSilence();
        while (!sndIsIdle()) {
        }

        game_boot_config.display.width = main_frontend_screen_configs[main_frontend_screen].Width;
        game_boot_config.display.height = main_frontend_screen_configs[main_frontend_screen].Height;
        game_boot_config.hal.border_top = main_frontend_screen_configs[main_frontend_screen].BorderTop;
        game_boot_config.hal.border_bottom = main_frontend_screen_configs[main_frontend_screen].BorderBottom;
        if (main_frontend_TakesChosenSize(main_frontend_screen)) { /* not in the original */
            main_frontend_SetChosenSize(main_frontend_screen);
        }
        game_boot_config.sound.voices = main_frontend_screen_configs[main_frontend_screen].Voices;
        game_boot_config.sound.music = main_frontend_screen_configs[main_frontend_screen].Music;
        game_boot_config.sound.sfx = main_frontend_screen_configs[main_frontend_screen].Sfx;

        /* under Glide only the hangar and the Fett front end wait for the vertical sync */
        if (CurrentSettings.Video[VSYNC_ENABLED] != 0
            && d3d_devices->driver[game_boot_config.hal.device] == DEVICE_DRIVER_GLIDE
            && (main_frontend_screen == FRONTEND_SCREEN_SELECT_LEVEL
                || (main_frontend_screen > FRONTEND_SCREEN_FETT
                    && main_frontend_screen < FRONTEND_SCREEN_START_LEVEL))) {
            game_boot_config.hal.flags &= ~HAL_CONFIG_VSYNC;
        } else if (CurrentSettings.Video[VSYNC_ENABLED] != 0) {
            game_boot_config.hal.flags |= HAL_CONFIG_VSYNC;
        } else {
            game_boot_config.hal.flags &= ~HAL_CONFIG_VSYNC;
        }
        boot_ResetHALAndSound(&game_boot_config.display, &game_boot_config.hal, &game_boot_config.sound);
        /* not in the original: the texts and pictures of these screens are laid out for 640x480 */
        hal_layer_scale_x = hal_layer_scale_y = 1.0f;
        if (main_frontend_TakesChosenSize(main_frontend_screen) && game_boot_config.display.width != 640) {
            params_GetOverlayScale(&hal_layer_scale_x, &hal_layer_scale_y);
        }

        FUN_00488860(1);
        game_resource_file = gsys_RegisterResource("data");
        gsys_RegisterResource("data2");
        audio_LoadSndFiles();
        TextResource_LoadText("front_TXT");
        FUN_0043b482(6);
        backdrop_CreateTheLayer();

        switch (main_frontend_screen) {
        case FRONTEND_SCREEN_FETT:
            fett_resources = FETT_RES_TILE_LAYER | FETT_RES_SPEECH;
            if (current_progress.first_start != 0) {
                FettStartScreen = FETT_SCREEN_TITLE;
                current_progress.first_start = 0;
            }
            if (current_progress.show_hiscores == 1) {
                main_frontend_screen = FRONTEND_SCREEN_HISCORES;
            } else {
                CopySettings(&FrontendBootConfig, main_frontend_saved_config);
                main_frontend_screen = FettMain_FruteLoop(fett_resources, fett_resources);
                CopySettings(&main_frontend_saved_config, FrontendBootConfig);
                if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
                    current_game.Level = main_frontend_demo_levels[current_game.DemoId];
                    current_game.Craft = (uchar)main_frontend_level_crafts[current_game.Level];
                    current_game.Difficulty = 0;
                    current_progress.first_start = 0;
                    main_frontend_screen = FRONTEND_SCREEN_LEAVE;
                }
            }
            break;

        case FRONTEND_SCREEN_SELECT_CRAFT:
            /* note: always 0, since the function returns either its argument or 0 */
            current_game.naboo_color_scale = add_craft_CheckKoelschHMT(0);
            if (!main_frontend_SelectCraft(game, 0, game->Level)) {
                main_frontend_screen = FRONTEND_SCREEN_SELECT_LEVEL;
                break;
            }
        craft_chosen:
            crawl = main_frontend_GetLevelCrawl(game->Level);
            if (crawl != NO_CRAWL) {
                main_frontend_screen = FRONTEND_SCREEN_CRAWL;
            } else {
                main_frontend_screen = FRONTEND_SCREEN_START_LEVEL;
            }
            break;

        case FRONTEND_SCREEN_SELECT_LEVEL:
            FettMain_StartupFett();
            if (!main_frontend_SelectLevel(game, 0)) {
                main_frontend_screen = FRONTEND_SCREEN_FETT;
                FettStartScreen = FETT_SCREEN_LOGIN;
                break;
            }
            if (game->Level == LEVEL_BRONZE_BONUS) {
                /* flown with the T-16 only: no hangar */
                current_game.Craft = CRAFT_T16;
                goto craft_chosen;
            }
            main_frontend_screen = FRONTEND_SCREEN_SELECT_CRAFT;
            break;

        case FRONTEND_SCREEN_DIFFICULTY:
            game->Difficulty = main_frontend_Choose(CHOOSE_DIFFICULTY, "CHOOSE DIFFICULTY:");
            main_frontend_screen = FRONTEND_SCREEN_CONTROL_SET;
            break;

        case FRONTEND_SCREEN_CONTROL_SET:
            game->ControlSet = main_frontend_Choose(CHOOSE_CONTROL_SET, "CHOOSE CONTROLLER STYLE:");
            main_frontend_screen = FRONTEND_SCREEN_SELECT_CRAFT;
            break;

        case FRONTEND_SCREEN_TITLE:
            title_RunMenu(0, (uchar)mode);
            current_game.HighScorePlace = 0;
            if (mode == (TITLE_FLAG_TIMEOUT | TITLE_FLAG_LEAVE | TITLE_FLAG_CHOOSE_LANGUAGE)) {
                main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            } else if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
                current_game.Level = main_frontend_demo_levels[current_game.DemoId];
                current_game.Craft = (uchar)main_frontend_level_crafts[current_game.Level];
                current_game.Difficulty = 0;
                current_progress.first_start = 0;
                main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            } else if ((current_game.Flags & GAME_FLAG_SHOWROOM) != 0) {
                current_game.Flags &= ~GAME_FLAG_SHOWROOM;
                current_progress.first_start = 0;
                main_frontend_screen = FRONTEND_SCREEN_SHOWROOM;
            } else if ((current_game.Cheats[0] & CHEAT_CREDITS) != 0) {
                current_progress.first_start = 0;
                main_frontend_screen = FRONTEND_SCREEN_CREDITS;
            } else if ((current_game.Cheats[0] & CHEAT_SKIP_SELECTION) != 0) {
                current_progress.first_start = 0;
                main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            } else {
                current_progress.first_start = 0;
                current_progress.show_hiscores = 0;
                current_progress.field_0x23 = 0;
                main_frontend_screen = FRONTEND_SCREEN_SELECT_LEVEL;
            }
            mode = 0;
            break;

        case FRONTEND_SCREEN_CRAWL:
            crawl = main_frontend_GetLevelCrawl(game->Level);
            scroller_Run(0, crawl);
            main_frontend_screen = FRONTEND_SCREEN_START_LEVEL;
            break;

        case FRONTEND_SCREEN_TALLY:
            title_RunTally(0, &current_level_stats, game->Level, (uchar)mode);
            main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            break;

        case FRONTEND_SCREEN_CREDITS:
            title_RunCredits(0);
            /* back to the Fett front end if that asked for the credits */
            if (Next_N64 == FRONTEND_SCREEN_CREDITS) {
                main_frontend_screen = FRONTEND_SCREEN_FETT;
                FettStartScreen = FETT_SCREEN_LOGIN;
            } else {
                main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            }
            break;

        case FRONTEND_SCREEN_LEGAL:
            title_RunLegal(0);
            main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            legal_shown = true;
            break;

        case FRONTEND_SCREEN_CUTSCENE_TYPE:
            game->CutsceneType = main_frontend_Choose(CHOOSE_CUTSCENE_TYPE, "CHOOSE CUTSCENE TYPE:");
            main_frontend_screen = FRONTEND_SCREEN_START_LEVEL;
            break;

        case FRONTEND_SCREEN_SHOWROOM:
            title_RunShowroom(0);
            current_game.Cheats[0] &= ~CHEAT_SHOWROOM;
            /* note: the first of these two stores has no effect */
            main_frontend_screen = FRONTEND_SCREEN_TITLE;
            main_frontend_screen = FRONTEND_SCREEN_HISCORES;
            if ((current_game.Flags & GAME_FLAG_PLAY_MOVIES) != 0) {
                main_frontend_screen = FRONTEND_SCREEN_LEAVE;
            }
            break;

        case FRONTEND_SCREEN_HISCORES:
            title_RunMenu(0, TITLE_FLAG_LEAVE | TITLE_FLAG_HISCORES);
            current_game.HighScorePlace = 0;
            if (current_progress.outcome == OUTCOME_GAME_OVER) {
                current_progress.show_hiscores = 0;
                FettMain_StartupFett();
            }
            main_frontend_screen = FRONTEND_SCREEN_FETT;
            FettStartScreen = FETT_SCREEN_LOGIN;
            break;

        case FRONTEND_SCREEN_BIOS:
            title_RunMenu(0, TITLE_FLAG_LEAVE | TITLE_FLAG_BIOS);
            main_frontend_screen = FRONTEND_SCREEN_FETT;
            FettStartScreen = FETT_SCREEN_LOGIN;
            break;

        default:
            _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\main_frontend.c", 606);
            break;
        }

        hal_WaitIdle();
        audio_FreeSndFiles();
        TextResource_Free();
        gsys_UnregisterResource(game_resource_file);
        gsys_UnregisterResource(-1);
        FUN_0043b48e();
        FUN_0048886a();
    } while (main_frontend_screen != FRONTEND_SCREEN_START_LEVEL && main_frontend_screen != FRONTEND_SCREEN_LEAVE);

    if (!legal_shown) {
        FettMain_ShutdownFett();
    }
    hal_layer_scale_x = hal_layer_scale_y = 1.0f; /* not in the original */
    game->Weapon = main_frontend_GetCraftWeapon(game->Level, game->Craft, 0);
    gsys_memcpy(&game_boot_config, &main_frontend_saved_config, sizeof(boot_config));
    main_frontend_running = false;
}

/* Runs the bridge until player chooses a level or cancels. The story levels up to the furthest one reached
   can be chosen, all of them with CHEAT_ALL_LEVELS, and a bonus level, with all before it, once its medals or
   its cheat are there; game->Level is shown first, or the last of these where it lies behind them. Stores the
   level, with difficulty 0, in game and returns true; returns false and leaves game alone when the player
   cancels. */
bool __cdecl main_frontend_SelectLevel(game_state *game, int player)
{
    uint max_level;
    uint level;
    int result;

    max_level = current_progress.max_level;
    if (max_level > LAST_STORY_LEVEL) {
        max_level = LAST_STORY_LEVEL;
    }
    if ((current_game.Cheats[0] & CHEAT_ALL_LEVELS) != 0) {
        max_level = LAST_STORY_LEVEL;
    }
    if ((current_game.Options[0] & OPTION_STORY_BRONZE) != 0
        || (current_game.Cheats[0] & CHEAT_BRONZE_BONUS_LEVEL) != 0) {
        max_level = LEVEL_BRONZE_BONUS;
    }
    if ((current_game.Options[0] & OPTION_STORY_SILVER) != 0
        || (current_game.Cheats[0] & CHEAT_SILVER_BONUS_LEVEL) != 0) {
        max_level = LEVEL_SILVER_BONUS;
    }
    if ((current_game.Options[0] & OPTION_STORY_GOLD) != 0
        || (current_game.Cheats[0] & CHEAT_GOLD_BONUS_LEVEL) != 0) {
        max_level = LEVEL_GOLD_BONUS;
    }

    level = game->Level > max_level ? max_level : game->Level;
    select_level_InitBridge(player, 1 << level, (1 << (max_level + 1)) - 1);
    do {
        result = select_level_RunBridgeFrame();
        CheckSnapKey();
    } while (result == BRIDGE_RUNNING);
    select_level_ExitBridge();

    if (result == BRIDGE_CANCELLED) {
        return false;
    }
    game->Level = (uchar)result;
    game->Difficulty = 0;
    return true;
}

/* Runs the hangar for level, with the level's own craft in view, until player chooses one of the
   unlocked craft or cancels. Stores the craft in game and returns true; returns false and leaves game alone
   when the player cancels. */
bool __cdecl main_frontend_SelectCraft(game_state *game, uchar player, int level)
{
    uint craft_mask;
    int result;

    craft_mask = main_frontend_GetUnlockedCraftMask(level);
    select_craft_InitHangar(player, (uchar)main_frontend_level_crafts[level], craft_mask, (uchar)level);
    do {
        result = select_craft_RunHangarFrame((uchar)level);
        CheckSnapKey();
    } while (result == HANGAR_RUNNING);
    select_craft_ExitHangar();

    if (result == HANGAR_CANCELLED) {
        return false;
    }
    game->Craft = (uchar)result;
    return true;
}

/* Shows title and a list in the debug font until controller 0 presses one of BUTTONS_CHOOSE, and returns
   the number of the row marked then, from 0. menu, a CHOOSE_ value, says which list; another value gives a
   list of one row without a text, which must not be asked for. Up and down move the mark, round the ends
   too. */
uchar __cdecl main_frontend_Choose(uchar menu, char *title)
{
    char *style_names[8] = {"ALPHA", "BETA", "GAMMA", "DELTA"};
    char *type_names[3] = {"INTRO", "EXTRO", "SPECIAL"};
    char *texts[32];
    char line[128];
    char note[128];
    char *difficulty_name;
    char *level_name;
    uint last;
    uint sel;
    uint i;

    last = 0;
    sel = last;
    hal_mtx_SetIdentity(&main_frontend_choose_view.matrix);

    switch (menu) {
    case CHOOSE_LEVEL:
        last = NUM_LEVELS - 1;
        for (i = 0; i <= last; i++) {
            texts[i] = TextResource_GetText(i);
        }
        break;
    case CHOOSE_CRAFT:
        last = NUM_CRAFT_TYPES - 1;
        for (i = 0; i <= last; i++) {
            texts[i] = TextResource_GetText(i + TEXT_CRAFT_NAMES);
        }
        break;
    case CHOOSE_DIFFICULTY:
        last = 3;
        for (i = 0; i <= last; i++) {
            texts[i] = TextResource_GetText(i + TEXT_DIFFICULTIES);
        }
        sel = main_frontend_GetLevelRow(current_game.Level);
        break;
    case CHOOSE_CONTROL_SET:
        last = NUM_CONTROL_SETS - 1;
        for (i = 0; i <= last; i++) {
            texts[i] = style_names[i];
        }
        break;
    case CHOOSE_CUTSCENE_TYPE:
        last = 2;
        for (i = 0; i <= last; i++) {
            texts[i] = type_names[i];
        }
        break;
    }

    for (;;) {
        rand();
        gsys_ReadInput();
        buttons_Poll();
        FUN_00573d40();
        hal_BeginFrame();
        hal_PrintDebugText("\nROGUE SQUADRON\n");
        hal_PrintDebugText("Copyright (C) 1998");
        hal_PrintDebugText("LucasArts Entertainment Co. LLC\n");
        hal_PrintDebugText(title);
        for (i = 0; i <= last; i++) {
            sprintf(line, " %s", texts[i]);
            if (i == sel) {
                line[0] = '>';
            }
            hal_PrintDebugText(line);
        }
        if (menu == CHOOSE_DIFFICULTY) {
            difficulty_name = TextResource_GetText(main_frontend_GetLevelRow(current_game.Level) + TEXT_DIFFICULTIES);
            level_name = TextResource_GetText(current_game.Level);
            sprintf(note, "\nNOTE: HARDWIRED DIFFICULTY FOR\n      %s\n      IS %s", level_name, difficulty_name);
            hal_PrintDebugText(note);
        }

        if ((buttons_GetPressed(0) & BUTTONS_UP) != 0) {
            sel = sel == 0 ? last : sel - 1;
        }
        if ((buttons_GetPressed(0) & BUTTONS_DOWN) != 0) {
            sel = sel == last ? 0 : sel + 1;
        }
        if ((buttons_GetPressed(0) & BUTTONS_CHOOSE) != 0) {
            break;
        }
        hal_DrawView(&main_frontend_choose_view);
        hal_EndFrame();
        hal_RenderFrame();
    }
    hal_WaitIdle();
    return (uchar)sel;
}

/* Returns the mask of the craft the player may fly on level now: the level's own; where that is one of
   STORY_CRAFTS and the player has got beyond the level, also the A-wing from max_level 5 on, the V-wing
   from 10 on and the X-wing from 15 on; those won with the bonus levels' medals or by cheats; and the
   Naboo starfighter on every level the player has got beyond. Some levels then allow only some of
   these. */
uint __cdecl main_frontend_GetUnlockedCraftMask(uint level)
{
    uint craft_mask;

    craft_mask = 1 << main_frontend_level_crafts[level];
    if (current_progress.max_level >= 5 && level < current_progress.max_level && (craft_mask & STORY_CRAFTS) != 0) {
        craft_mask |= 1 << CRAFT_AWING;
    }
    if (current_progress.max_level >= 10 && level < current_progress.max_level && (craft_mask & STORY_CRAFTS) != 0) {
        craft_mask |= 1 << CRAFT_VWING;
    }
    if (current_progress.max_level >= 15 && level < current_progress.max_level && (craft_mask & STORY_CRAFTS) != 0) {
        craft_mask |= 1 << CRAFT_XWING;
    }
    if ((current_game.Options[0] & OPTION_BONUS_GOLD) != 0) {
        craft_mask |= ALL_CRAFTS;
    }
    if ((current_game.Cheats[0] & CHEAT_FALCON) != 0 || (current_game.Options[0] & OPTION_BONUS_BRONZE) != 0) {
        craft_mask |= 1 << CRAFT_FALCON;
    }
    if ((current_game.Cheats[0] & CHEAT_TIE_INTER) != 0 || (current_game.Options[0] & OPTION_BONUS_SILVER) != 0) {
        craft_mask |= 1 << CRAFT_TIE_INTER;
    }
    if (current_progress.max_level > level) {
        craft_mask |= 1 << CRAFT_NABOO;
    }

    if (level == 10) {
        craft_mask &= ~(1 << CRAFT_VWING);
        craft_mask &= ~(1 << CRAFT_SPEEDER);
    }
    if (level == LEVEL_SILVER_BONUS) {
        craft_mask &= 1 << CRAFT_XWING | 1 << CRAFT_NABOO;
    }
    if (level == 8) {
        craft_mask &= 1 << CRAFT_XWING | 1 << CRAFT_YWING;
    }
    if (level == 3 || level == 6 || level == 11 || level == LEVEL_GOLD_BONUS) {
        craft_mask &= 1 << CRAFT_SPEEDER;
    }
    if (level == LEVEL_BRONZE_BONUS) {
        craft_mask &= 1 << CRAFT_T16;
    }
    return craft_mask;
}

/* Returns the mask of the craft level can be flown with however far the player has got: the level's own,
   all of STORY_CRAFTS where that is one of them, those won with the bonus levels' medals or by
   cheats, and the Naboo starfighter where the X-wing is in the mask. Some levels then allow only some of
   these. */
uint __cdecl main_frontend_GetLevelCraftMask(int level)
{
    uint craft_mask;

    craft_mask = 1 << main_frontend_level_crafts[level];
    if ((craft_mask & STORY_CRAFTS) != 0) {
        craft_mask |= STORY_CRAFTS;
    }
    if ((current_game.Options[0] & OPTION_BONUS_GOLD) != 0) {
        craft_mask |= ALL_CRAFTS;
    }
    if ((current_game.Cheats[0] & CHEAT_FALCON) != 0 || (current_game.Options[0] & OPTION_BONUS_BRONZE) != 0) {
        craft_mask |= 1 << CRAFT_FALCON;
    }
    if ((current_game.Cheats[0] & CHEAT_TIE_INTER) != 0 || (current_game.Options[0] & OPTION_BONUS_SILVER) != 0) {
        craft_mask |= 1 << CRAFT_TIE_INTER;
    }
    if ((craft_mask & 1 << CRAFT_XWING) != 0) {
        craft_mask |= 1 << CRAFT_NABOO;
    }

    if (level == 10) {
        craft_mask &= ~(1 << CRAFT_VWING);
        craft_mask &= ~(1 << CRAFT_SPEEDER);
    }
    if (level == LEVEL_SILVER_BONUS) {
        craft_mask &= 1 << CRAFT_XWING | 1 << CRAFT_NABOO;
    }
    if (level == 8) {
        craft_mask &= 1 << CRAFT_XWING | 1 << CRAFT_YWING;
    }
    if (level == 3 || level == 6 || level == 11 || level == LEVEL_GOLD_BONUS) {
        craft_mask &= 1 << CRAFT_SPEEDER;
    }
    if (level == LEVEL_BRONZE_BONUS) {
        craft_mask &= 1 << CRAFT_T16;
    }
    return craft_mask;
}

/* Returns the number of the text crawl shown before level, or NO_CRAWL. */
uchar __cdecl main_frontend_GetLevelCrawl(uchar level)
{
    uchar crawl;

    switch (level) {
    case 0:
        crawl = 0;
        break;
    case 5:
        crawl = 1;
        break;
    case 10:
        crawl = 2;
        break;
    case 15:
        crawl = 3;
        break;
    default:
        crawl = NO_CRAWL;
        break;
    }
    return crawl;
}

/* Returns the secondary weapon craft starts level with, a SCND_ value, or WEAPON_NONE for a craft
   without one. Where player has the upgrade, missiles, torpedoes and cluster missiles are the homing
   kind. */
uchar __cdecl main_frontend_GetCraftWeapon(uchar level, uchar craft, uchar player)
{
    uchar weapon = WEAPON_NONE;

    switch (craft) {
    case CRAFT_XWING:
        weapon = SCND_TORPEDO;
        break;
    case CRAFT_YWING:
        weapon = SCND_BOMB;
        break;
    case CRAFT_AWING:
        weapon = SCND_MISSILE;
        break;
    case CRAFT_VWING:
        weapon = SCND_CLUSTER_MISSILE;
        break;
    case CRAFT_SPEEDER:
        weapon = SCND_TOW_CABLE;
        break;
    case CRAFT_FALCON:
        weapon = SCND_HOMING_TORPEDO;
        break;
    case CRAFT_TIE_INTER:
        weapon = WEAPON_NONE;
        break;
    case CRAFT_T16:
        weapon = WEAPON_NONE;
        break;
    case CRAFT_NABOO:
        weapon = SCND_HOMING_TORPEDO;
        break;
    }
    if (level == 8 && craft == CRAFT_XWING) {
        weapon = SCND_ION_CANNON;
    }

    if (weapon == SCND_MISSILE && (current_game.Options[player] & OPTION_HOMING_MISSILE) != 0) {
        weapon = SCND_HOMING_MISSILE;
    }
    if (weapon == SCND_TORPEDO && (current_game.Options[player] & OPTION_HOMING_TORPEDO) != 0) {
        weapon = SCND_HOMING_TORPEDO;
    }
    if (weapon == SCND_CLUSTER_MISSILE && (current_game.Options[player] & OPTION_HOMING_CLUSTER_MISSILE) != 0) {
        weapon = SCND_HOMING_CLUSTER_MISSILE;
    }
    return weapon;
}

/* Returns the index in Bios of the last biography the player may read: the sixth and last opens when
   max_level, the furthest level reached, is 5 or more. */
byte __cdecl main_frontend_GetLastBio(uchar max_level)
{
    return max_level >= 5 ? 5 : 4;
}

/* Sets the OPTION_STORY_ and OPTION_BONUS_ bits that medals, the medal of each of the 19 levels, has
   earned; bits already set stay. current_progress.show_ending becomes true if this call set an
   OPTION_STORY_ bit that was not set before, else false. */
void __cdecl main_frontend_AwardMedalBonuses(uchar *medals)
{
    bool new_award = false;
    bool all_bronze;
    bool all_silver;
    bool all_gold;
    uchar level;

    all_gold = all_silver = all_bronze = true;
    for (level = 0; level <= LAST_STORY_LEVEL; level++) {
        if (medals[level] < MEDAL_GOLD) {
            all_gold = false;
        }
        if (medals[level] < MEDAL_SILVER) {
            all_silver = false;
        }
        if (medals[level] < MEDAL_BRONZE) {
            all_bronze = false;
        }
    }
    if (all_bronze == true) {
        if ((current_game.Options[0] & OPTION_STORY_BRONZE) == 0) {
            new_award = true;
        }
        current_game.Options[0] |= OPTION_STORY_BRONZE;
    }
    if (all_silver == true) {
        if ((current_game.Options[0] & OPTION_STORY_SILVER) == 0) {
            new_award = true;
        }
        current_game.Options[0] |= OPTION_STORY_SILVER;
    }
    if (all_gold == true) {
        if ((current_game.Options[0] & OPTION_STORY_GOLD) == 0) {
            new_award = true;
        }
        current_game.Options[0] |= OPTION_STORY_GOLD;
    }
    current_progress.show_ending = new_award;

    all_gold = all_silver = all_bronze = true;
    for (level = LEVEL_BRONZE_BONUS; level <= LEVEL_GOLD_BONUS; level++) {
        if (medals[level] < MEDAL_GOLD) {
            all_gold = false;
        }
        if (medals[level] < MEDAL_SILVER) {
            all_silver = false;
        }
        if (medals[level] < MEDAL_BRONZE) {
            all_bronze = false;
        }
    }
    if (all_bronze == true) {
        current_game.Options[0] |= OPTION_BONUS_BRONZE;
    }
    if (all_silver == true) {
        current_game.Options[0] |= OPTION_BONUS_SILVER;
    }
    if (all_gold == true) {
        current_game.Options[0] |= OPTION_BONUS_GOLD;
    }
}

/* Returns 0 for every level: the row main_frontend_Choose marks first in the list of difficulties, and
   the difficulty its note says the level has. */
int __cdecl main_frontend_GetLevelRow(uchar level)
{
    return 0;
}

/* Counts a frame in game_frame_count and returns the time in seconds by which the front end's screens
   advance: the last frame's, rounded to the nearest multiple of the display period where that is known,
   which hal_GetFrameStats never says; 1/60 where that gives 0, and at most 1/6. */
float __cdecl main_frontend_GetFrameTime(void)
{
    hal_frame_stats stats;
    float dt;
    float rem;

    hal_GetFrameStats(&stats);
    dt = stats.frame_time;
    game_frame_count++;
    rem = (float)fmod(dt, stats.display_period);
    if (rem > 0.0f) {
        dt = rem / stats.display_period < 0.5f ? dt - rem : dt + stats.display_period - rem;
    }
    if (dt <= 0.0f) {
        dt = 1.0f / 60.0f;
    }
    if (dt > 1.0f / 6.0f) {
        dt = 1.0f / 6.0f;
    }
    frame_time_Begin(dt); /* not in the original */
    return dt;
}
