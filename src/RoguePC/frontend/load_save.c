#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* load_save.c: the state of a game and what is kept of it: new, loaded and saved games, the settings, the
   high scores, the marks of cutscenes seen, and the craft upgrades that levels award. What is kept lies in
   saved_data, which is only memory: the function that would write it out is empty in this build, and a saved
   game and the high scores reach the disk through the player profiles. It also gives each player the
   secondary weapon and its ammo as a level starts, hands the volumes to the sound system, and picks the next
   demo. */

#ifndef MAX_PLAYERS
#define MAX_PLAYERS 1
#endif
#ifndef MAX_PLAYERNAME
#define MAX_PLAYERNAME 20
#endif
#ifndef MAX_SAVE_SLOT
#define MAX_SAVE_SLOT 11
#endif
#ifndef MAX_LEVELS
#define MAX_LEVELS 19
#endif
#ifndef NUM_HIGH_SCORES
#define NUM_HIGH_SCORES 10
#endif
#ifndef MAX_NUM_CHEATS
#define MAX_NUM_CHEATS 35
#endif

/* indexes into game_state.Volumes */
#ifndef MUSIC_VOLUME
#define MUSIC_VOLUME 0
#endif
#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif

/* bits of game_state.Options */
#ifndef OPTIONS_SAVED
#define OPTIONS_SAVED 0x116         /* the options kept with the settings */
#endif
#ifndef OPTIONS_CRAFT_UPGRADES
#define OPTIONS_CRAFT_UPGRADES 0x3fc00 /* the eight upgrades load_save_GetUpgradeText has a text for */
#endif
#ifndef OPTIONS_UPGRADES
#define OPTIONS_UPGRADES 0xfffc00   /* those and the six medal awards, kept with a saved game */
#endif

/* a bit of game_state.Cheats[0] */
#ifndef CHEAT_ALL_UPGRADES
#define CHEAT_ALL_UPGRADES 0x1000000
#endif

/* what gsys_GetTVType reports for PAL */
#ifndef TV_TYPE_PAL
#define TV_TYPE_PAL 1
#endif

/* what game_get_game_data and game_set_game_data take as kind, and as p2 for a player */
#ifndef GAME_DATA_PLAYER
#define GAME_DATA_PLAYER 6
#endif
#ifndef GAME_DATA_SAVE_PLAYER
#define GAME_DATA_SAVE_PLAYER 7
#endif
#ifndef PLAYER_DATA_SAVED_GAME
#define PLAYER_DATA_SAVED_GAME 6
#endif

#ifndef LOCALE_USER_DEFAULT
#define LOCALE_USER_DEFAULT 0x400
#endif
#ifndef LOCALE_NOUSEROVERRIDE
#define LOCALE_NOUSEROVERRIDE 0x80000000
#endif
#ifndef DATE_SHORTDATE
#define DATE_SHORTDATE 0x1
#endif

/* current_game.Volumes */
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef UNLIMITED_AMMO
#define UNLIMITED_AMMO 255
#endif

/* game_state.Flags */
#ifndef GAME_FLAG_MUSIC_SILENT
#define GAME_FLAG_MUSIC_SILENT 0x2
#endif
#ifndef GAME_FLAG_EFFECTS_SILENT
#define GAME_FLAG_EFFECTS_SILENT 0x4
#endif
#ifndef GAME_FLAG_SPEECH_SILENT
#define GAME_FLAG_SPEECH_SILENT 0x8
#endif
#ifndef GAME_FLAG_NO_SUBTITLES
#define GAME_FLAG_NO_SUBTITLES 0x10
#endif
#ifndef GAME_FLAG_MONO
#define GAME_FLAG_MONO 0x80
#endif

/* game_state.Options */
#ifndef DEFAULT_OPTIONS
#define DEFAULT_OPTIONS 0x337
#endif
#ifndef OPTION_LASER_UPGRADE
#define OPTION_LASER_UPGRADE 0x400 /* doubles the lasers' shot power */
#endif
#ifndef OPTION_MISSILE_UPGRADE
#define OPTION_MISSILE_UPGRADE 0x800
#endif
#ifndef OPTION_HOMING_MISSILE
#define OPTION_HOMING_MISSILE 0x1000
#endif
#ifndef OPTION_TORPEDO_UPGRADE
#define OPTION_TORPEDO_UPGRADE 0x2000
#endif
#ifndef OPTION_HOMING_TORPEDO
#define OPTION_HOMING_TORPEDO 0x4000
#endif
#ifndef OPTION_HOMING_CLUSTER_MISSILE
#define OPTION_HOMING_CLUSTER_MISSILE 0x8000
#endif
#ifndef OPTION_BOMB_UPGRADE
#define OPTION_BOMB_UPGRADE 0x10000
#endif
#ifndef OPTION_SHIELD_UPGRADE
#define OPTION_SHIELD_UPGRADE 0x20000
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

/* a secondary weapon */
#ifndef SCND_ION_CANNON
#define SCND_ION_CANNON 1
#endif

/* the word put before the name of what was upgraded */
#ifndef TEXT_UPGRADE_WORD
#define TEXT_UPGRADE_WORD 75
#endif

/* the attract mode's demos: the last one is left out in all rounds but one of five */
#ifndef NUM_DEMOS
#define NUM_DEMOS 6
#endif
#ifndef LAST_DEMO
#define LAST_DEMO 5
#endif
#ifndef DEMO_ROUNDS_WITHOUT_LAST
#define DEMO_ROUNDS_WITHOUT_LAST 4
#endif

/* The medal counts as high_score.Medals holds them, five bits each: bronze, silver, gold. */
#define PACK_MEDAL_COUNTS(counts) ((counts)[0] | ((counts)[1] << 5) | ((counts)[2] << 10))

/* Renders 32 frames of an empty view, clears the saved data and the game state, renders 8 more and
   stores in current_game.NoController whether controller 0 is missing, which is never so in this
   build (buttons_IsControllerPresent always says true). The settings it loads last come from the saved data it has just
   cleared, so the flags, the volumes, the control set and the language end as 0. */
void __cdecl load_save_Init(void)
{
    hal_view view;
    uint frame;

    memset(&view, 0, sizeof(view));
    view.width = 320;
    view.height = 224;
    view.center_x = 160;
    view.center_y = 112;
    view.fov = 45.0f;
    view.near_clip = 0.5f;
    view.far_clip = 10.0f;
    hal_mtx_SetIdentity(&view.matrix);
    hal_SetClearColor(0, 0, 0);
    for (frame = 0; frame < 32; frame++) {
        gsys_ReadInput();
        FUN_00573d40();
        hal_BeginFrame();
        hal_DrawView(&view);
        hal_EndFrame();
        hal_RenderFrame();
    }

    memset(&saved_data, 0, sizeof(saved_data));
    load_save_ResetGameState();
    main_frontend_running = false;
    cutscene_playing = false;
    cutscene_after_level = false;
    cutscene_is_ending = false;
    current_progress.first_start = 1;
    current_progress.game_started = 0;

    for (frame = 0; frame < 8; frame++) {
        gsys_ReadInput();
        FUN_00573d40();
        hal_BeginFrame();
        hal_DrawView(&view);
        hal_EndFrame();
        hal_RenderFrame();
    }
    current_game.NoController = !buttons_IsControllerPresent(0);
    load_save_LoadSettings();
}

/* Starts a new game for player_name (at most MAX_PLAYERNAME characters) at level 0 without rank,
   medals or upgrades, but with the eight craft upgrades where the cheat for them is on. The game
   gets an id no high score has, and is saved in slot slot_id. */
void __cdecl load_save_NewGame(char *player_name, uchar slot_id)
{
    uint player;

    load_save_ResetLives();
    for (player = 0; player < MAX_PLAYERS; player++) {
        current_progress.rank[player] = 0;
        strcpy(current_game.Name, player_name);
        /* note: the length is tested only after the copy */
        if (strlen(player_name) > MAX_PLAYERNAME) {
            _assert("strlen(player_name) <= MAX_PLAYERNAME",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\load_save.c", 241);
        }
        current_game.Options[player] &= ~OPTIONS_UPGRADES;
    }
    current_progress.max_level = 0;
    memset(current_progress.level_medals, 0, MAX_LEVELS);
    current_game.Level = 0;
    current_game.SlotId = slot_id;
    current_progress.game_started = 1;
    if ((current_game.Cheats[0] & CHEAT_ALL_UPGRADES) != 0) {
        current_game.Options[0] |= OPTIONS_CRAFT_UPGRADES;
    }
    current_progress.slot_id = load_save_FindFreeSlotId();
    load_save_SaveGame(slot_id);
}

/* Gives each player three lives. */
void __cdecl load_save_ResetLives(void)
{
    uchar player;

    for (player = 0; player < MAX_PLAYERS; player++) {
        current_progress.lives[player] = 3;
    }
}

/* Makes the saved game in slot slot_id the current game: name, rank, upgrades, highest level (which
   is also the level to play), high-score id and medals, with three lives, and with the eight craft
   upgrades where the cheat for them is on. The slot becomes the current one. Whether the slot is
   in use is not tested. */
void __cdecl load_save_LoadGame(uchar slot_id)
{
    saved_game *game;
    uchar medals[20];
    uint player;

    load_save_ResetLives();
    game = &saved_data.Slots[slot_id];
    for (player = 0; player < MAX_PLAYERS; player++) {
        current_progress.rank[player] = game->Rank;
        strcpy(current_game.Name, game->Name);
        current_game.Options[player] =
            (current_game.Options[player] & ~OPTIONS_UPGRADES) | (game->Upgrades & OPTIONS_UPGRADES);
    }
    current_progress.max_level = game->Level;
    current_game.Level = game->Level;
    current_progress.slot_id = game->SlotId;
    current_game.SlotId = slot_id;
    load_save_UnpackMedals(game, medals);
    gsys_memcpy(current_progress.level_medals, medals, MAX_LEVELS);
    current_progress.game_started = 1;
    if ((current_game.Cheats[0] & CHEAT_ALL_UPGRADES) != 0) {
        current_game.Options[0] |= OPTIONS_CRAFT_UPGRADES;
    }
    if (saved_data.CurrentSlot != slot_id) {
        saved_data.CurrentSlot = slot_id;
        load_save_FlushSavedData();
    }
}

/* At level start: gives each player the selected secondary weapon with the shots the craft starts
   with, and clears the bits of the completed and of the hidden objectives, the number of objectives
   and the level statistics. */
void __cdecl load_save_ResetLevelState(void)
{
    uint player;

    for (player = 0; player < MAX_PLAYERS; player++) {
        current_progress.scnd_type[player] = current_game.Weapon;
        current_progress.scnd_ammo[player] =
            load_save_GetWeaponAmmo(current_game.Craft, current_game.Weapon);
    }
    current_progress.objectives_complete = 0;
    current_progress.objectives_hidden = 0;
    current_progress.num_objectives = 0;
    memset(&current_level_stats, 0, sizeof(current_level_stats));
}

/* Builds current_saved_game from the current game (name, rank, highest level, upgrades, high-score
   id, medals, and the local date and time as text), stores it in slot slot_id, which becomes the
   current slot, and returns it: the record built, not the slot. */
saved_game *__cdecl load_save_SaveGame(uchar slot_id)
{
    SYSTEMTIME now;
    char time_text[20];
    char date_text[20];

    strcpy(current_saved_game.Name, current_game.Name);
    current_saved_game.Rank = current_progress.rank[0];
    current_saved_game.Level = current_progress.max_level;
    current_saved_game.Upgrades = current_game.Options[0] & OPTIONS_UPGRADES;
    current_saved_game.SlotId = current_progress.slot_id;
    load_save_PackMedals(&current_saved_game, current_progress.level_medals);
    GetLocalTime(&now);
    /* the tests and the lengths are not in the original: a date or a time that is too long for its buffer fails and leaves
       no end mark, and Date has 32 bytes */
    if (GetTimeFormatA(LOCALE_USER_DEFAULT, LOCALE_NOUSEROVERRIDE, &now, NULL, time_text,
                       sizeof(time_text)) == 0)
        time_text[0] = '\0';
    if (GetDateFormatA(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &now, NULL, date_text, sizeof(date_text)) == 0)
        date_text[0] = '\0';
    if (strlen(date_text) + strlen(time_text) + 2 >= sizeof(current_saved_game.Date))
        time_text[0] = '\0';
    sprintf(current_saved_game.Date, "%s  %s", date_text, time_text);
    load_save_SetSavedGame(&current_saved_game, slot_id);
    return &current_saved_game;
}

/* Returns the mask of used save slots, bit n for slot n. */
uchar __cdecl load_save_GetUsedSlots(void)
{
    return saved_data.UsedSlots;
}

/* Returns the current save slot: the one last loaded or saved, 0 before that. */
uchar __cdecl load_save_GetCurrentSlot(void)
{
    return saved_data.CurrentSlot;
}

/* Has the game interface write the current player's saved game into slot slot_id, lowers its level
   to 16 where it is higher, and returns the slot. */
saved_game *__cdecl load_save_GetSavedGame(uchar slot_id)
{
    saved_game *game;

    /* note: the slot is written before slot_id is tested */
    app_game->GetGameData(GAME_DATA_PLAYER, PLAYER_DATA_SAVED_GAME, 0, 0,
                          &saved_data.Slots[slot_id]);
    if (slot_id >= MAX_SAVE_SLOT) {
        _assert("slot_id < MAX_SAVE_SLOT",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\load_save.c", 461);
    }
    game = &saved_data.Slots[slot_id];
    if (game->Level > 16) {
        game->Level = 16;
    }
    return game;
}

/* Lowers game's level to 16 where it is higher, copies game into slot slot_id (unless it is that
   slot), marks the slot used and current, and has the game interface take game as the current
   player's saved game and save the player. */
void __cdecl load_save_SetSavedGame(saved_game *game, uchar slot_id)
{
    if (slot_id >= MAX_SAVE_SLOT) {
        _assert("slot_id < MAX_SAVE_SLOT",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\load_save.c", 495);
    }
    if (game->Level > 16) {
        game->Level = 16;
    }
    if (game != &saved_data.Slots[slot_id]) {
        gsys_memcpy(&saved_data.Slots[slot_id], game, sizeof(saved_game));
    }
    /* note: UsedSlots has eight bits, so slots 8 to 10 are never marked */
    saved_data.UsedSlots |= 1 << slot_id;
    saved_data.CurrentSlot = slot_id;
    load_save_FlushSavedData();
    game_set_game_data(GAME_DATA_PLAYER, PLAYER_DATA_SAVED_GAME, 0, 0, (int)game);
    game_set_game_data(GAME_DATA_SAVE_PLAYER, 0, 0, 0, 0);
}

/* Clears save slot slot_id and its used bit. The current slot stays what it was. */
void __cdecl load_save_EraseGame(uchar slot_id)
{
    if (slot_id >= MAX_SAVE_SLOT) {
        _assert("slot_id < MAX_SAVE_SLOT",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\load_save.c", 540);
    }
    memset(&saved_data.Slots[slot_id], 0, sizeof(saved_game));
    saved_data.UsedSlots &= ~(1 << slot_id);
    load_save_FlushSavedData();
}

/* Unpacks the two-bit medal of each of the MAX_LEVELS levels from game into medals, a byte each. */
void __cdecl load_save_UnpackMedals(saved_game *game, uchar *medals)
{
    uchar level;

    for (level = 0; level < MAX_LEVELS; level++) {
        medals[level] = (game->Medals[level / 4] >> ((level & 3) * 2)) & 3;
    }
}

/* Packs the medals of the MAX_LEVELS levels, a byte each in medals, into game, two bits each. */
void __cdecl load_save_PackMedals(saved_game *game, uchar *medals)
{
    uchar i;

    for (i = 0; i < 5; i++) {
        game->Medals[i] = 0;
    }
    for (i = 0; i < MAX_LEVELS; i++) {
        game->Medals[i / 4] |= (medals[i] & 3) << ((i & 3) * 2);
    }
}

/* Gives the high-score entries the ten default names, with 9 down to 0 both as the level and as the
   medals, which makes them that many bronze ones. The entries' slot ids stay what they were. */
void __cdecl load_save_ResetHighScores(void)
{
    signed char entry;

    for (entry = 0; entry < NUM_HIGH_SCORES; entry++) {
        strcpy(saved_data.HighScores[entry].Name, default_highscore_names[entry]);
        saved_data.HighScores[entry].Medals = NUM_HIGH_SCORES - entry - 1;
        saved_data.HighScores[entry].Level = NUM_HIGH_SCORES - entry - 1;
    }
}

/* Called after the saved data changed; does nothing in this build. */
void __cdecl load_save_FlushSavedData(void)
{
}

/* Clears a byte that nothing reads; the argument is not used. */
void __cdecl FUN_0043b482(int unused)
{
    load_save_unread_byte = 0;
}

/* Sets to -1 a variable that nothing reads and that starts as -1. */
void __cdecl FUN_0043b48e(void)
{
    load_save_unread_int = -1;
}

/* Returns the high-score table, NUM_HIGH_SCORES entries. */
high_score *__cdecl load_save_GetHighScores(void)
{
    return saved_data.HighScores;
}

/* Returns the lowest id from 1 that no high-score entry has. */
uchar __cdecl load_save_FindFreeSlotId(void)
{
    uchar slot_id;
    uchar entry;
    bool used;

    for (slot_id = 1; slot_id < 255; slot_id++) {
        used = false;
        for (entry = 0; entry < NUM_HIGH_SCORES; entry++) {
            if (saved_data.HighScores[entry].SlotId == slot_id) {
                used = true;
                break;
            }
        }
        if (!used) {
            break;
        }
    }
    if (slot_id == 0 || slot_id == 255) {
        _assert("slot_id != 0 && slot_id != 255",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\load_save.c", 896);
    }
    return slot_id;
}

/* Enters the current game's medal counts in the high-score table, with level as the entry's level:
   over the game's own entry where it has one, else before the first entry whose score the packed
   counts reach, the last entry dropping out; where they reach none, the game is not entered. Then
   sorts the table by score, highest first, sets current_game.HighScorePlace to the game's place
   from 1 (0 where it is not in the table), and saves the table to its file. */
void __cdecl load_save_UpdateHighScores(uchar level)
{
    high_score swap_entry;
    uchar medal_counts[3];
    int other;
    int i;
    int own_entry;
    int entry_score;
    int other_score;
    int packed_counts;

    current_game.HighScorePlace = 0;
    medal_counts[0] = medal_counts[1] = medal_counts[2] = 0;
    for (i = 0; i < MAX_LEVELS; i++) {
        if (current_progress.level_medals[i] > 0) {
            medal_counts[current_progress.level_medals[i] - 1]++;
        }
    }
    packed_counts = PACK_MEDAL_COUNTS(medal_counts);

    own_entry = -1;
    for (i = 0; i < NUM_HIGH_SCORES; i++) {
        if (saved_data.HighScores[i].SlotId == current_progress.slot_id) {
            own_entry = i;
            break;
        }
    }

    if (own_entry != -1) {
        load_save_SetHighScore((uchar)own_entry, PACK_MEDAL_COUNTS(medal_counts), level);
    } else {
        for (i = 0; i < NUM_HIGH_SCORES; i++) {
            entry_score = load_save_GetMedalScore((uchar)i);
            /* note: this compares the packed counts with a weighted score, two different scales.
               The sort below puts an entry that came in at the wrong place right, but a game with
               bronze medals alone can be left out although its score is above another entry's */
            if (packed_counts >= entry_score) {
                for (other = NUM_HIGH_SCORES - 2; other >= i; other--) {
                    saved_data.HighScores[other + 1] = saved_data.HighScores[other];
                }
                load_save_SetHighScore((uchar)i, PACK_MEDAL_COUNTS(medal_counts), level);
                break;
            }
        }
    }

    for (i = 0; i < NUM_HIGH_SCORES; i++) {
        for (other = i + 1; other < NUM_HIGH_SCORES; other++) {
            entry_score = load_save_GetMedalScore((uchar)i);
            other_score = load_save_GetMedalScore((uchar)other);
            if (entry_score < other_score) {
                swap_entry = saved_data.HighScores[i];
                saved_data.HighScores[i] = saved_data.HighScores[other];
                saved_data.HighScores[other] = swap_entry;
            }
        }
    }

    current_game.HighScorePlace = 0;
    for (i = 0; i < NUM_HIGH_SCORES; i++) {
        if (saved_data.HighScores[i].SlotId == current_progress.slot_id) {
            current_game.HighScorePlace = (uchar)(i + 1);
            break;
        }
    }
    SaveHighScores();
}

/* Returns the score high-score entry index is sorted by: a bronze medal counts 2, a silver one 4
   and a gold one 8, and the current game's own entry gets 1 more, which puts it first among equals. */
int __cdecl load_save_GetMedalScore(uchar index)
{
    int score;

    score = saved_data.HighScores[index].Medals;
    score = ((score & 0x1f) + ((score >> 5) & 0x1f) * 2 + ((score >> 10) & 0x1f) * 4) * 2;
    if (saved_data.HighScores[index].SlotId == current_progress.slot_id) {
        score++;
    }
    return score;
}

/* Writes high-score entry index: the current game's name and high-score id, level, and medals, the
   packed medal counts. It turns the name in current_game itself into upper case. */
void __cdecl load_save_SetHighScore(uchar index, ushort medals, uchar level)
{
    strcpy(saved_data.HighScores[index].Name, _strupr(current_game.Name));
    saved_data.HighScores[index].Level = level;
    saved_data.HighScores[index].Medals = medals;
    saved_data.HighScores[index].SlotId = current_progress.slot_id;
}

#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif

/* Copies the settings in the saved data into the current game: the flags, the options in
   OPTIONS_SAVED, the volumes, the control set, the language, and of the cheats those that
   cheats_IsSaved names; the other cheats go off. GAME_FLAG_HIGH_RES is cleared where
   current_game.expansion_pak is 0, and set where that is not 0 and saved_data.ExpansionPak is 0; where
   the two bytes disagree so, the settings are written back into the saved data. */
void __cdecl load_save_LoadSettings(void)
{
    uchar i;

    current_game.Flags = saved_data.Flags;
    for (i = 0; i < MAX_PLAYERS; i++) {
        current_game.Options[i] =
            (current_game.Options[i] & ~OPTIONS_SAVED) | (saved_data.Options & OPTIONS_SAVED);
    }
    current_game.Volumes[MUSIC_VOLUME] = saved_data.MusicVolume;
    current_game.Volumes[EFFECTS_VOLUME] = saved_data.EffectsVolume;
    current_game.Volumes[VOICE_VOLUME] = saved_data.VoiceVolume;
    current_game.ControlSet = saved_data.ControlSet;
    current_game.Language = saved_data.Language;
    current_game.Cheats[0] = 0;
    current_game.Cheats[1] = 0;
    for (i = 0; i < MAX_NUM_CHEATS; i++) {
        if ((saved_data.Cheats[i >> 5] & (1 << (i & 31))) != 0 && cheats_IsSaved(i)) {
            current_game.Cheats[i >> 5] |= 1 << (i & 31);
        }
    }
    if (current_game.expansion_pak == 0) {
        current_game.Flags &= ~GAME_FLAG_HIGH_RES;
        if (saved_data.ExpansionPak == 1) {
            load_save_SaveSettings();
        }
    } else if (saved_data.ExpansionPak == 0) {
        current_game.Flags |= GAME_FLAG_HIGH_RES;
        load_save_SaveSettings();
    }
}

/* Copies the current game's settings into the saved data: the flags, the options in OPTIONS_SAVED,
   the volumes, the control set, the language, and of the cheats those that cheats_IsSaved names. */
void __cdecl load_save_SaveSettings(void)
{
    uchar cheat;

    saved_data.Flags = current_game.Flags;
    saved_data.Options = current_game.Options[0] & OPTIONS_SAVED;
    saved_data.MusicVolume = current_game.Volumes[MUSIC_VOLUME];
    saved_data.EffectsVolume = current_game.Volumes[EFFECTS_VOLUME];
    saved_data.VoiceVolume = current_game.Volumes[VOICE_VOLUME];
    saved_data.ControlSet = current_game.ControlSet;
    saved_data.Language = current_game.Language;
    saved_data.Cheats[0] = 0;
    saved_data.Cheats[1] = 0;
    for (cheat = 0; cheat < MAX_NUM_CHEATS; cheat++) {
        if ((current_game.Cheats[cheat >> 5] & (1 << (cheat & 31))) != 0 && cheats_IsSaved(cheat)) {
            saved_data.Cheats[cheat >> 5] |= 1 << (cheat & 31);
        }
    }
    load_save_FlushSavedData();
}

/* Gives every player the default options, which drops the upgrades, and sets GAME_FLAG_HIGH_RES where
   current_game.expansion_pak is set, else clears it. */
void __cdecl load_save_ResetOptions(void)
{
    uchar i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        current_game.Options[i] = DEFAULT_OPTIONS;
    }
    current_game.Flags &= ~GAME_FLAG_HIGH_RES;
    if (current_game.expansion_pak != 0) {
        current_game.Flags |= GAME_FLAG_HIGH_RES;
    }
}

/* Sets the three volumes to the maximum, stereo, and subtitles off. Nothing is applied to the sound
   system: load_save_ApplyAudioSettings does that. */
void __cdecl load_save_ResetAudioOptions(void)
{
    current_game.Volumes[MUSIC_VOLUME] = MAX_VOLUME;
    current_game.Volumes[EFFECTS_VOLUME] = MAX_VOLUME;
    current_game.Volumes[VOICE_VOLUME] = MAX_VOLUME;
    /* note: GAME_FLAG_MUSIC_SILENT is not cleared here */
    current_game.Flags &= ~GAME_FLAG_MONO;
    current_game.Flags &= ~GAME_FLAG_EFFECTS_SILENT;
    current_game.Flags &= ~GAME_FLAG_SPEECH_SILENT;
    current_game.Flags |= GAME_FLAG_NO_SUBTITLES;
}

/* Whether the saved data has cutscene id marked as seen. */
bool __cdecl load_save_GetCutsceneSeen(uchar id)
{
    return (saved_data.CutscenesSeen[id >> 3] & (1 << (id & 7))) != 0;
}

/* Marks cutscene id as seen in the saved data and calls the saved-data hook; does nothing where it
   is marked already. */
void __cdecl load_save_SetCutsceneSeen(uchar id)
{
    if (!load_save_GetCutsceneSeen(id)) {
        saved_data.CutscenesSeen[id >> 3] |= 1 << (id & 7);
        FUN_0043b48e();
        load_save_FlushSavedData();
    }
}

/* Hands the current game's three volumes and its mono flag to the sound system, and sets the silent
   flag of each volume that is 0, clearing the others'. */
void __cdecl load_save_ApplyAudioSettings(void)
{
    uchar music_volume;
    uchar effects_volume;
    uchar voice_volume;

    music_volume = current_game.Volumes[MUSIC_VOLUME];
    effects_volume = current_game.Volumes[EFFECTS_VOLUME];
    voice_volume = current_game.Volumes[VOICE_VOLUME];
    current_game.Flags &= ~GAME_FLAG_MUSIC_SILENT;
    current_game.Flags &= ~GAME_FLAG_EFFECTS_SILENT;
    current_game.Flags &= ~GAME_FLAG_SPEECH_SILENT;
    if (music_volume == 0) {
        current_game.Flags |= GAME_FLAG_MUSIC_SILENT;
    }
    if (effects_volume == 0) {
        current_game.Flags |= GAME_FLAG_EFFECTS_SILENT;
    }
    if (voice_volume == 0) {
        current_game.Flags |= GAME_FLAG_SPEECH_SILENT;
    }
    sndMasterVolume(music_volume, 0, true, false);
    sndMasterVolume(effects_volume, 0, false, true);
    SpeechSetBaseVolume(voice_volume);
    sndMono(current_game.Flags & GAME_FLAG_MONO);
}

/* Clears the current game, its progress and the level's statistics, and gives the game its default
   options and volumes. */
void __cdecl load_save_ResetGameState(void)
{
    memset(&current_game, 0, sizeof(current_game));
    memset(&current_progress, 0, sizeof(current_progress));
    memset(&current_level_stats, 0, sizeof(current_level_stats));
    current_game.Flags = GAME_FLAG_NO_SUBTITLES;
    current_game.field_0x3c = 0;
    load_save_ResetOptions();
    load_save_ResetAudioOptions();
}

/* Resets the current game and the saved data, and stores the default settings in the latter. */
void __cdecl load_save_ResetAll(void)
{
    load_save_ResetGameState();
    load_save_ResetSavedData();
    load_save_SaveSettings();
}

/* Clears the saved data, saved games and settings included, fills in the default high scores and
   calls the saved-data hook. */
void __cdecl load_save_ResetSavedData(void)
{
    memset(&saved_data, 0, sizeof(saved_data));
    load_save_ResetHighScores();
    load_save_FlushSavedData();
}

/* The number of shots of its secondary weapon a craft starts a level with, UNLIMITED_AMMO where they
   never run out, 0 for an unknown craft. weapon matters only for the X-wing, whose ion cannon is
   unlimited. */
uchar __cdecl load_save_GetWeaponAmmo(uchar craft, uchar weapon)
{
    uchar ammo;

    ammo = 0;
    switch (craft) {
    case CRAFT_XWING:
        ammo = 6;
        if (weapon == SCND_ION_CANNON) {
            ammo = UNLIMITED_AMMO;
        }
        break;
    case CRAFT_YWING:
        ammo = 20;
        break;
    case CRAFT_AWING:
        ammo = 8;
        break;
    case CRAFT_VWING:
        ammo = 6;
        break;
    case CRAFT_SPEEDER:
        ammo = 6;
        break;
    case CRAFT_FALCON:
        ammo = 15;
        break;
    case CRAFT_TIE_INTER:
        ammo = 8;
        break;
    case CRAFT_T16:
        ammo = UNLIMITED_AMMO;
        break;
    case CRAFT_NABOO:
        ammo = 10;
        break;
    }
    return ammo;
}

/* Records the upgrades the current game has, as a level starts, in its progress. */
void __cdecl load_save_SetLevelUpgrades(void)
{
    current_progress.upgrades = current_game.Options[0] & OPTIONS_UPGRADES;
}

/* Takes from the current game the upgrades it did not have when load_save_SetLevelUpgrades recorded
   them; its other options stay. */
void __cdecl load_save_RestoreUpgrades(void)
{
    uint options;

    options = current_game.Options[0] & OPTIONS_UPGRADES;
    options &= current_progress.upgrades;
    options |= current_game.Options[0] & ~OPTIONS_UPGRADES;
    current_game.Options[0] = options;
}

/* Gives the current game the upgrade that completing a level awards: levels 4 and 9 have one. */
void __cdecl load_save_AwardLevelUpgrade(uchar level)
{
    if (level == 4) {
        current_game.Options[0] |= OPTION_TORPEDO_UPGRADE;
    }
    if (level == 9) {
        current_game.Options[0] |= OPTION_MISSILE_UPGRADE;
    }
}

/* The text that announces the upgrades the current game got since load_save_SetLevelUpgrades recorded
   them, NULL when it got none. It begins with another text for levels 4 and 9, which award one
   themselves. The text is in a buffer that the next call writes again. */
char * __cdecl load_save_GetUpgradeText(uchar level)
{
    uint gained;
    uchar award_level;
    char *lead_text;
    char *name_text;
    char *word_text;

    award_level = false;
    gained = current_game.Options[0] & OPTIONS_UPGRADES;
    gained &= ~current_progress.upgrades;
    award_level = level == 4 || level == 9;
    lead_text = TextResource_GetText(award_level == true ? 214 : 213);

    /* note: each text replaces the one before it, so of several upgrades only the last is named */
    if (gained & OPTION_LASER_UPGRADE) {
        name_text = TextResource_GetText(77);
        word_text = TextResource_GetText(TEXT_UPGRADE_WORD);
        sprintf(upgrade_text, "%s %s%s", lead_text, word_text, name_text);
    }
    if (gained & OPTION_MISSILE_UPGRADE) {
        name_text = TextResource_GetText(80);
        word_text = TextResource_GetText(TEXT_UPGRADE_WORD);
        sprintf(upgrade_text, "%s %s%s", lead_text, word_text, name_text);
    }
    if (gained & OPTION_HOMING_MISSILE) {
        name_text = TextResource_GetText(81);
        sprintf(upgrade_text, "%s %s", lead_text, name_text);
    }
    if (gained & OPTION_TORPEDO_UPGRADE) {
        name_text = TextResource_GetText(83);
        word_text = TextResource_GetText(TEXT_UPGRADE_WORD);
        sprintf(upgrade_text, "%s %s%s", lead_text, word_text, name_text);
    }
    if (gained & OPTION_HOMING_TORPEDO) {
        name_text = TextResource_GetText(85);
        sprintf(upgrade_text, "%s %s", lead_text, name_text);
    }
    if (gained & OPTION_HOMING_CLUSTER_MISSILE) {
        name_text = TextResource_GetText(86);
        sprintf(upgrade_text, "%s %s", lead_text, name_text);
    }
    if (gained & OPTION_BOMB_UPGRADE) {
        name_text = TextResource_GetText(82);
        word_text = TextResource_GetText(TEXT_UPGRADE_WORD);
        sprintf(upgrade_text, "%s %s%s", lead_text, word_text, name_text);
    }
    if (gained & OPTION_SHIELD_UPGRADE) {
        name_text = TextResource_GetText(76);
        word_text = TextResource_GetText(TEXT_UPGRADE_WORD);
        sprintf(upgrade_text, "%s %s%s", lead_text, word_text, name_text);
    }
    /* note: a gained medal award has no text: the buffer is returned as it is */
    return gained != 0 ? upgrade_text : NULL;
}

/* Whether the TV system is PAL. On the PC gsys_GetTVType reports no TV system, so this is always false. */
bool __cdecl load_save_IsPAL(void)
{
    return gsys_GetTVType() == TV_TYPE_PAL;
}

/* Chooses the attract mode's next demo in current_game.DemoId. The demos before the last follow each
   other in a circle; the last one comes after every fifth round of them. */
void __cdecl load_save_AdvanceDemo(void)
{
    current_game.DemoId = (current_game.DemoId + 1) % NUM_DEMOS;
    if (current_game.DemoId == LAST_DEMO) {
        if (current_game.DemoRound < DEMO_ROUNDS_WITHOUT_LAST) {
            current_game.DemoRound++;
            current_game.DemoId = 0;
        } else {
            current_game.DemoRound = 0;
        }
    }
}
