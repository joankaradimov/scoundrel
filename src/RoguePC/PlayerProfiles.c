#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* PlayerProfiles: the player profiles, with the settings and the saved game each of them holds. A profile is
   kept, with the player's name, in a file of its own under .\PlayerProfiles, with a backup of the file
   before it; there are eleven at the most, held in PlayerProfiles, and the settings of the current one are
   in CurrentSettings. It puts these settings into effect in the running game, reads and writes the game's
   registry values and the high scores, and answers the game interface and the front end's scripts about
   players, resolutions, volumes and cheats. */

#ifndef HKEY_LOCAL_MACHINE
#define HKEY_LOCAL_MACHINE ((HKEY)0x80000002)
#endif
#ifndef KEY_READ
#define KEY_READ 0x20019
#endif
#ifndef KEY_ALL_ACCESS
#define KEY_ALL_ACCESS 0xf003f
#endif
#ifndef REG_OPTION_NON_VOLATILE
#define REG_OPTION_NON_VOLATILE 0
#endif
#ifndef REG_DWORD
#define REG_DWORD 4
#endif
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0
#endif
/* The kinds of the game interface's GetGameData and SetGameData. */
#ifndef GAME_DATA_CONTROL
#define GAME_DATA_CONTROL 0
#endif
#ifndef GAME_DATA_CONTROL_AXIS
#define GAME_DATA_CONTROL_AXIS 1
#endif
#ifndef GAME_DATA_CONTROL_MISC
#define GAME_DATA_CONTROL_MISC 2
#endif
#ifndef GAME_DATA_VIDEO
#define GAME_DATA_VIDEO 3
#endif
#ifndef GAME_DATA_AUDIO
#define GAME_DATA_AUDIO 4
#endif
#ifndef GAME_DATA_GENERAL
#define GAME_DATA_GENERAL 5
#endif
#ifndef GAME_DATA_PLAYER
#define GAME_DATA_PLAYER 6
#endif
#ifndef GAME_DATA_GET_DEFAULT
#define GAME_DATA_GET_DEFAULT 9
#endif
/* The items of GAME_DATA_PLAYER. */
#ifndef NUM_PLAYERS
#define NUM_PLAYERS 0
#endif
#ifndef CUR_PLAYER
#define CUR_PLAYER 1
#endif
#ifndef PLAYER_DATA
#define PLAYER_DATA 2
#endif
#ifndef PLAYER_DELETE
#define PLAYER_DELETE 3
#endif
#ifndef PLAYER_CREATE
#define PLAYER_CREATE 4
#endif
#ifndef PLAYER_CLONE
#define PLAYER_CLONE 5
#endif
#ifndef PLAYER_DATA_SAVED_GAME
#define PLAYER_DATA_SAVED_GAME 6
#endif
/* The fields of PLAYER_DATA. */
#ifndef PLAYER_DATA_NAME
#define PLAYER_DATA_NAME 0
#endif
#ifndef PLAYER_DATA_LEVEL
#define PLAYER_DATA_LEVEL 1
#endif
#ifndef PLAYER_DATA_RANK
#define PLAYER_DATA_RANK 2
#endif
#ifndef PLAYER_DATA_GOLD
#define PLAYER_DATA_GOLD 3
#endif
#ifndef PLAYER_DATA_SILVER
#define PLAYER_DATA_SILVER 4
#endif
#ifndef PLAYER_DATA_BRONZE
#define PLAYER_DATA_BRONZE 5
#endif
#ifndef PLAYER_DATA_LOADED_BACKUP
#define PLAYER_DATA_LOADED_BACKUP 6
#endif
#ifndef PLAYER_MAX
#define PLAYER_MAX 11
#endif
/* The rows of the control settings. */
#ifndef JOYSTICK
#define JOYSTICK 0
#endif
#ifndef MOUSE
#define MOUSE 1
#endif
#ifndef KEYBOARD_1
#define KEYBOARD_1 2
#endif
#ifndef KEYBOARD_2
#define KEYBOARD_2 3
#endif
#ifndef KEYBOARD_3
#define KEYBOARD_3 4
#endif
#ifndef CONTROL_MAX
#define CONTROL_MAX 5
#endif
#ifndef KEYFN_MAX
#define KEYFN_MAX 34
#endif
#ifndef AXISFN_MAX
#define AXISFN_MAX 5
#endif
#ifndef FORCE_FEEDBACK_ENABLED
#define FORCE_FEEDBACK_ENABLED 5
#endif
#ifndef CONTROLLER_MISC_MAX
#define CONTROLLER_MISC_MAX 6
#endif
/* The audio settings. */
#ifndef MUSIC_VOLUME
#define MUSIC_VOLUME 0
#endif
#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif
#ifndef D3D_SOUND_ENABLED
#define D3D_SOUND_ENABLED 3
#endif
#ifndef HIRES_SOUND_ENABLED
#define HIRES_SOUND_ENABLED 4
#endif
#ifndef AUDIO_MAX
#define AUDIO_MAX 5
#endif
/* The video settings. */
#ifndef RESOLUTION
#define RESOLUTION 0
#endif
#ifndef GAMMA_CORRECTION
#define GAMMA_CORRECTION 1
#endif
#ifndef LOW_RESOLUTIONS_ENABLED
#define LOW_RESOLUTIONS_ENABLED 3   /* no script constant names this one */
#endif
#ifndef VSYNC_ENABLED
#define VSYNC_ENABLED 4
#endif
#ifndef VIDEO_MAX
#define VIDEO_MAX 5
#endif
#ifndef RES_640X400
#define RES_640X400 4
#endif
#ifndef GAMMA_UNAVAILABLE
#define GAMMA_UNAVAILABLE (-1)
#endif
#ifndef DEFAULT_GAMMA_CORRECTION
#define DEFAULT_GAMMA_CORRECTION 13
#endif
/* The general settings. */
#ifndef AUTO_LEVEL_ENABLED
#define AUTO_LEVEL_ENABLED 0
#endif
#ifndef AUTO_ROLL_ENABLED
#define AUTO_ROLL_ENABLED 1
#endif
#ifndef IMMORTAL_CROSSHAIR
#define IMMORTAL_CROSSHAIR 2
#endif
#ifndef OVERLAYS_ENABLED
#define OVERLAYS_ENABLED 3
#endif
#ifndef SUBTITLES_ENABLED
#define SUBTITLES_ENABLED 4
#endif
#ifndef GENERAL_MAX
#define GENERAL_MAX 5
#endif
#ifndef PASSCODE
#define PASSCODE 6
#endif
/* The bits of the game's options and flags behind them. */
#ifndef OPTION_AUTO_LEVEL
#define OPTION_AUTO_LEVEL 0x2
#endif
#ifndef OPTION_AUTO_ROLL
#define OPTION_AUTO_ROLL 0x4
#endif
#ifndef OPTION_OVERLAYS
#define OPTION_OVERLAYS 0x10
#endif
#ifndef OPTION_IMMORTAL_CROSSHAIR
#define OPTION_IMMORTAL_CROSSHAIR 0x100
#endif
#ifndef GAME_FLAG_NO_SUBTITLES
#define GAME_FLAG_NO_SUBTITLES 0x10
#endif
#ifndef CHEAT_LOW_RESOLUTIONS
#define CHEAT_LOW_RESOLUTIONS 0x40000000
#endif
#ifndef HAL_CONFIG_VSYNC
#define HAL_CONFIG_VSYNC 0x1
#endif
#ifndef SOUND_CONFIG_2_CHANNELS
#define SOUND_CONFIG_2_CHANNELS 0x1
#endif
#ifndef MAX_NUM_CHEATS
#define MAX_NUM_CHEATS 35
#endif
#ifndef MAX_CHEAT_STRLEN
#define MAX_CHEAT_STRLEN 10
#endif
#ifndef MAX_LEVELS
#define MAX_LEVELS 19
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
#ifndef NUM_HIGH_SCORES
#define NUM_HIGH_SCORES 10
#endif
#ifndef PROFILE_VERSION_MAJOR
#define PROFILE_VERSION_MAJOR 1
#endif
#ifndef PROFILE_VERSION_MINOR
#define PROFILE_VERSION_MINOR 15
#endif
#ifndef PROFILE_VERSION
#define PROFILE_VERSION 0x1000f   /* the major number in the upper word */
#endif
#ifndef DEVICE_DRIVER_GLIDE
#define DEVICE_DRIVER_GLIDE 1
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef SPEECH_INTERRUPT
#define SPEECH_INTERRUPT 0x10
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_GR35C31
#define SPEECH_GR35C31 116
#endif

/* Reads up to cbData bytes of a value of the game's registry key, HKLM\Software\LucasArts
   Entertainment Company LLC\Rogue Squadron\v1.0, into lpData. Returns 0xff when lpData or lpValueName
   is NULL, 1 when the query failed or gave nothing, and 0 otherwise.
   note: also 0 when one of the keys could not be opened, with lpData left alone. */
byte __cdecl ReadRegistryValue(void *lpData, char *lpValueName, DWORD cbData)
{
    HKEY hSoftware;
    HKEY hCompany;
    HKEY hGame;
    HKEY hVersion;
    DWORD cbSize = cbData;
    byte result = 0;
    LSTATUS lResult;

    if (lpData == NULL || lpValueName == NULL)
        return 0xff;

    hSoftware = hCompany = hGame = hVersion = NULL;
    lResult = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software", 0, KEY_READ, &hSoftware);
    if (lResult == ERROR_SUCCESS) {
        lResult = RegOpenKeyExA(hSoftware, "LucasArts Entertainment Company LLC", 0, KEY_READ, &hCompany);
        if (lResult == ERROR_SUCCESS) {
            lResult = RegOpenKeyExA(hCompany, "Rogue Squadron", 0, KEY_READ, &hGame);
            if (lResult == ERROR_SUCCESS) {
                lResult = RegOpenKeyExA(hGame, "v1.0", 0, KEY_READ, &hVersion);
                if (lResult == ERROR_SUCCESS) {
                    lResult = RegQueryValueExA(hVersion, lpValueName, NULL, NULL, lpData, &cbSize);
                    if (lResult != ERROR_SUCCESS || cbSize == 0)
                        result = 1;
                }
                if (hVersion != NULL)
                    RegCloseKey(hVersion);
            }
            if (hGame != NULL)
                RegCloseKey(hGame);
        }
        if (hCompany != NULL)
            RegCloseKey(hCompany);
    }
    if (hSoftware != NULL)
        RegCloseKey(hSoftware);
    return result;
}

/* Writes the cbData bytes at lpData as a REG_DWORD value of the game's registry key, creating the
   keys on the way to it that do not exist. Returns 0 on success, and -1 on failure or when
   lpValueName is NULL. */
int __cdecl WriteRegistryValue(void *lpData, LPCSTR lpValueName, DWORD cbData)
{
    HKEY hSoftware;
    HKEY hCompany;
    HKEY hGame;
    HKEY hVersion;
    DWORD dwDisposition;
    LSTATUS lResult;

    if (lpValueName == NULL)
        return -1;

    hSoftware = hCompany = hGame = hVersion = NULL;
    lResult = RegCreateKeyExA(HKEY_LOCAL_MACHINE, "Software", 0, "", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS,
                              NULL, &hSoftware, &dwDisposition);
    if (lResult == ERROR_SUCCESS)
        lResult = RegCreateKeyExA(hSoftware, "LucasArts Entertainment Company LLC", 0, "", REG_OPTION_NON_VOLATILE,
                                  KEY_ALL_ACCESS, NULL, &hCompany, &dwDisposition);
    if (lResult == ERROR_SUCCESS)
        lResult = RegCreateKeyExA(hCompany, "Rogue Squadron", 0, "", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS,
                                  NULL, &hGame, &dwDisposition);
    if (lResult == ERROR_SUCCESS)
        lResult = RegCreateKeyExA(hGame, "v1.0", 0, "", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS,
                                  NULL, &hVersion, &dwDisposition);
    if (lResult == ERROR_SUCCESS)
        lResult = RegSetValueExA(hVersion, lpValueName, 0, REG_DWORD, lpData, cbData);

    if (hVersion != NULL)
        RegCloseKey(hVersion);
    if (hGame != NULL)
        RegCloseKey(hGame);
    if (hCompany != NULL)
        RegCloseKey(hCompany);
    if (hSoftware != NULL)
        RegCloseKey(hSoftware);
    return lResult != ERROR_SUCCESS ? -1 : 0;
}

/* Copies what the front end and the game share of a boot configuration, the display settings and
   the HAL's two flag words, from src into the one dst points at. */
void __cdecl CopySettings(boot_config *dst, boot_config src)
{
    dst->hal.flags2 = src.hal.flags2;
    dst->hal.flags = src.hal.flags;
    dst->display = src.display;
}

/* Not in the original as a function of its own. Stores the size that belongs to mode, a player's RESOLUTION, in display;
   640x480 where the display device does not offer it. The original looks in ResModes, and so takes a size that the display
   may not have. */
static void SetChosenResolution(boot_display_config *display, int mode)
{
    int i;

    display->width = 640;
    display->height = 480;
    for (i = 0; i < NumResModes; i++) {
        if (UsableResModes[i].Mode == mode) {
            display->width = (ushort)UsableResModes[i].Width;
            display->height = (ushort)UsableResModes[i].Height;
        }
    }
}

/* Not in the original, which shows everything before the menu with 640x480 pixels. Puts the size that the current player
   chose for the missions into game_boot_config, so that the logos have it too; the first player's when the registry names
   none, and the default when there are no players. The player's settings are read for it, since LoadPlayers leaves those of
   the last file that it read. */
void __cdecl ApplyStartResolution(void)
{
    char path[50];
    int player = CurrentPlayer >= 0 ? CurrentPlayer : 0;
    int mode = VideoDefaults[RESOLUTION];

    if (player < NumPlayers) {
        sprintf(path, PlayerFileFormat, PlayerProfiles[player].SlotId);
        if (!LoadPlayer(player, path)) {
            mode = CurrentSettings.Video[RESOLUTION];
        }
    }
    SetChosenResolution(&game_boot_config.display, mode);
}

/* Puts the current settings into effect: the volumes, the options, the subtitles and the force
   feedback in the running game, the resolution, the vertical sync and the sound's quality in the front
   end's boot configuration, and the control bindings in the controller module. The cheats go the
   other way, from the game into the settings. Does nothing without a current player. */
void __cdecl ApplySettingsToGame(void)
{
    PlayerSettings *settings;

    if (CurrentPlayer < 0)
        return;

    settings = &CurrentSettings;
    if (input_info.joy[0].ff != 0)
        gsys_DisableForceFeedback(settings->ControlMisc[JOYSTICK][FORCE_FEEDBACK_ENABLED] == 0);
    else
        gsys_DisableForceFeedback(true);

    current_game.Volumes[MUSIC_VOLUME] = (uchar)settings->Audio[MUSIC_VOLUME];
    current_game.Volumes[EFFECTS_VOLUME] = (uchar)settings->Audio[EFFECTS_VOLUME];
    current_game.Volumes[VOICE_VOLUME] = (uchar)settings->Audio[VOICE_VOLUME];
    load_save_ApplyAudioSettings();

    if (settings->Video[VSYNC_ENABLED] != 0)
        FrontendBootConfig.hal.flags |= HAL_CONFIG_VSYNC;
    else
        FrontendBootConfig.hal.flags &= ~HAL_CONFIG_VSYNC;

    SetChosenResolution(&FrontendBootConfig.display, settings->Video[RESOLUTION]);

    if (settings->General[AUTO_LEVEL_ENABLED] != 0)
        current_game.Options[0] |= OPTION_AUTO_LEVEL;
    else
        current_game.Options[0] &= ~OPTION_AUTO_LEVEL;
    if (settings->General[AUTO_ROLL_ENABLED] != 0)
        current_game.Options[0] |= OPTION_AUTO_ROLL;
    else
        current_game.Options[0] &= ~OPTION_AUTO_ROLL;
    if (settings->General[IMMORTAL_CROSSHAIR] != 0)
        current_game.Options[0] |= OPTION_IMMORTAL_CROSSHAIR;
    else
        current_game.Options[0] &= ~OPTION_IMMORTAL_CROSSHAIR;
    if (settings->General[OVERLAYS_ENABLED] != 0)
        current_game.Options[0] |= OPTION_OVERLAYS;
    else
        current_game.Options[0] &= ~OPTION_OVERLAYS;
    if (settings->General[SUBTITLES_ENABLED] != 0)
        current_game.Flags &= ~GAME_FLAG_NO_SUBTITLES;
    else
        current_game.Flags |= GAME_FLAG_NO_SUBTITLES;

    settings->Cheats[0] = current_game.Cheats[0];
    settings->Cheats[1] = current_game.Cheats[1];
    if (current_game.Cheats[0] & CHEAT_LOW_RESOLUTIONS)
        CurrentSettings.Video[LOW_RESOLUTIONS_ENABLED] = 1;
    else
        CurrentSettings.Video[LOW_RESOLUTIONS_ENABLED] = 0;

    /* The settings count only while the two levels are below 0; ParseCommandLine sets them from the
       command line, and sound_level to 0 without a sound card. */
    if (sound_level < 0) {
        if (settings->Audio[D3D_SOUND_ENABLED] != 0)
            FrontendBootConfig.sound.flags |= 0;   /* note: nothing clears SOUND_CONFIG_2_CHANNELS again */
        else
            FrontendBootConfig.sound.flags |= SOUND_CONFIG_2_CHANNELS;
    }
    if (sound_frequency_level < 0) {
        if (settings->Audio[HIRES_SOUND_ENABLED] != 0)
            FrontendBootConfig.sound.frequency = 22050;
        else
            FrontendBootConfig.sound.frequency = 11025;
    }

    controller_SetControls(0, settings->Control[JOYSTICK], settings->Control[MOUSE], settings->Control[KEYBOARD_1],
                           settings->Control[KEYBOARD_2], settings->Control[KEYBOARD_3],
                           settings->ControlAxis[JOYSTICK], settings->ControlAxis[MOUSE],
                           settings->ControlMisc[JOYSTICK], settings->ControlMisc[MOUSE]);
}

/* Copies the running game's volumes, options and subtitle flag back into the current settings, after
   the pause menu may have changed them. */
void __cdecl CopySettingsFromGame(void)
{
    PlayerSettings *settings = &CurrentSettings;

    settings->Audio[MUSIC_VOLUME] = current_game.Volumes[MUSIC_VOLUME];
    settings->Audio[EFFECTS_VOLUME] = current_game.Volumes[EFFECTS_VOLUME];
    settings->Audio[VOICE_VOLUME] = current_game.Volumes[VOICE_VOLUME];
    settings->General[AUTO_LEVEL_ENABLED] = (current_game.Options[0] & OPTION_AUTO_LEVEL) != 0;
    settings->General[AUTO_ROLL_ENABLED] = (current_game.Options[0] & OPTION_AUTO_ROLL) != 0;
    settings->General[IMMORTAL_CROSSHAIR] = (current_game.Options[0] & OPTION_IMMORTAL_CROSSHAIR) != 0;
    settings->General[OVERLAYS_ENABLED] = (current_game.Options[0] & OPTION_OVERLAYS) != 0;
    settings->General[SUBTITLES_ENABLED] = (current_game.Flags & GAME_FLAG_NO_SUBTITLES) == 0;
}

/* Sets every control, general, video and audio setting to its default through the game interface,
   turns all cheats off and gives the current player's profile a free slot number. The subtitles are
   enabled, whatever their default, when lngm_loaded is above 0. The parameter is not read. */
void __cdecl ResetSettingsToDefaults(int unused)
{
    int i;
    int j;
    int value;

    (void)unused;
    for (i = 0; i < CONTROL_MAX; i++) {
        for (j = 0; j < KEYFN_MAX; j++) {
            app_game->GetGameData(GAME_DATA_GET_DEFAULT, GAME_DATA_CONTROL, i, j, &value);
            app_game->SetGameData(GAME_DATA_CONTROL, i, j, 0, value);
        }
    }
    for (i = 0; i < CONTROL_MAX; i++) {
        for (j = 0; j < AXISFN_MAX; j++) {
            app_game->GetGameData(GAME_DATA_GET_DEFAULT, GAME_DATA_CONTROL_AXIS, i, j, &value);
            app_game->SetGameData(GAME_DATA_CONTROL_AXIS, i, j, 0, value);
        }
    }
    for (i = 0; i < CONTROL_MAX; i++) {
        for (j = 0; j < CONTROLLER_MISC_MAX; j++) {
            app_game->GetGameData(GAME_DATA_GET_DEFAULT, GAME_DATA_CONTROL_MISC, i, j, &value);
            app_game->SetGameData(GAME_DATA_CONTROL_MISC, i, j, 0, value);
        }
    }
    for (i = 0; i < GENERAL_MAX; i++)
        app_game->SetGameData(GAME_DATA_GENERAL, i, 0, 0, GeneralDefaults[i]);
    if (lngm_loaded > 0)
        app_game->SetGameData(GAME_DATA_GENERAL, SUBTITLES_ENABLED, 0, 0, 1);
    app_game->GetGameData(GAME_DATA_GET_DEFAULT, GAME_DATA_GENERAL, PASSCODE, 0, NULL);   /* clears the game's cheats */
    for (i = 0; i < VIDEO_MAX; i++)
        app_game->SetGameData(GAME_DATA_VIDEO, i, 0, 0, VideoDefaults[i]);
    for (i = 0; i < AUDIO_MAX; i++)
        app_game->SetGameData(GAME_DATA_AUDIO, i, 0, 0, AudioDefaults[i]);
    AssignPlayerSlotId(CurrentPlayer);
}

/* Gives a profile the lowest slot number that no other profile holds; leaves it alone when all
   eleven are taken. */
void __cdecl AssignPlayerSlotId(int player)
{
    int slot;
    int i;

    for (slot = 0; slot < PLAYER_MAX; slot++) {
        for (i = 0; i < NumPlayers; i++) {
            if (i != player && PlayerProfiles[i].SlotId == slot)
                break;
        }
        if (i == NumPlayers) {
            PlayerProfiles[player].SlotId = slot;
            break;
        }
    }
}

/* Not in the original. Puts a size into UsableResModes, which is sorted by width and then height, unless it is there. One
   of the original's sizes keeps the number it has in ResModes, which is what a player's file holds; any other gets its
   width and height as its number. */
void __cdecl AddResMode(int width, int height)
{
    int mode = width << 16 | height;
    int i;
    int j;

    for (i = 0; ResModes[i].Width != 0; i++) {
        if (width == ResModes[i].Width && height == ResModes[i].Height)
            mode = ResModes[i].Mode;
    }
    for (i = 0; i < NumResModes; i++) {
        if (width == UsableResModes[i].Width && height == UsableResModes[i].Height)
            return;
        if (width < UsableResModes[i].Width || (width == UsableResModes[i].Width && height < UsableResModes[i].Height))
            break;
    }
    if (NumResModes == 64)
        return;
    for (j = NumResModes; j > i; j--)
        UsableResModes[j] = UsableResModes[j - 1];
    UsableResModes[i].Width = width;
    UsableResModes[i].Height = height;
    UsableResModes[i].Mode = mode;
    NumResModes++;
}

/* Not in the original, which takes only the nine sizes of ResModes. Fills UsableResModes with the sizes the display device
   offers in the screen's depth: the original's, and every other from 640x480 up. The size that the screen has in Windows
   becomes the default, if it is one of them; in the original the default is always 640x480. */
void __cdecl FindResModes(void)
{
    boot_display_mode *mode;
    int i;
    int j;

    NumResModes = 0;
    for (i = 0; i < d3d_devices->mode_count[game_boot_config.hal.device]; i++) {
        mode = &d3d_devices->modes[game_boot_config.hal.device][i];
        if (mode->depth != app_video->GetBitmap()->bits_per_pixel)
            continue;
        for (j = 0; ResModes[j].Width != 0; j++) {
            if (mode->width == ResModes[j].Width && mode->height == ResModes[j].Height)
                break;
        }
        if (ResModes[j].Width != 0 || (mode->width >= 640 && mode->height >= 480))
            AddResMode(mode->width, mode->height);
    }
    for (i = 0; i < NumResModes; i++) {
        if (UsableResModes[i].Width == hal_d3d_desktop_width && UsableResModes[i].Height == hal_d3d_desktop_height
            && UsableResModes[i].Mode > RES_640X400)
            VideoDefaults[RESOLUTION] = UsableResModes[i].Mode;
    }
}

/* Sets the front end up: finds the resolutions the display device offers, loads the player profiles, leaves out the
   resolutions up to 640x400, which come first, without LOW_RESOLUTIONS_ENABLED (FirstResMode), tries the gamma, takes
   the volumes of the current player, or the default ones without one, and loads the high scores, writing a file of
   default ones when that fails. */
void __cdecl InitFettDefaults(void)
{
    FindResModes();   /* before the profiles, since ApplySettingsToGame looks for the player's resolution there */
    LoadPlayers();
    FirstResMode = 0;
    if (CurrentSettings.Video[LOW_RESOLUTIONS_ENABLED] == 0) {
        while (FirstResMode < NumResModes && UsableResModes[FirstResMode].Mode <= RES_640X400)
            FirstResMode++;
    }

    if (!hal_SetGamma(1.3f))
        CurrentSettings.Video[GAMMA_CORRECTION] = GAMMA_UNAVAILABLE;
    else if (CurrentSettings.Video[GAMMA_CORRECTION] == GAMMA_UNAVAILABLE)
        CurrentSettings.Video[GAMMA_CORRECTION] = DEFAULT_GAMMA_CORRECTION;

    if (CurrentPlayer > -1) {
        current_game.Volumes[MUSIC_VOLUME] = (uchar)CurrentSettings.Audio[MUSIC_VOLUME];
        current_game.Volumes[EFFECTS_VOLUME] = (uchar)CurrentSettings.Audio[EFFECTS_VOLUME];
        current_game.Volumes[VOICE_VOLUME] = (uchar)CurrentSettings.Audio[VOICE_VOLUME];
    } else {
        current_game.Volumes[MUSIC_VOLUME] = (uchar)AudioDefaults[MUSIC_VOLUME];
        current_game.Volumes[EFFECTS_VOLUME] = (uchar)AudioDefaults[EFFECTS_VOLUME];
        current_game.Volumes[VOICE_VOLUME] = (uchar)AudioDefaults[VOICE_VOLUME];
    }
    load_save_ApplyAudioSettings();
    if (!LoadHighScores()) {
        load_save_ResetHighScores();
        SaveHighScores();
    }
}

/* Adds the game's two tables of constants to those of the front end's scripts. */
void __cdecl AddScriptConstants(void)
{
    rogue_add_script_constants(ScriptTextConstants);
    rogue_add_script_constants(ScriptConstants);
}

/* Answers the game interface's GetGameData for the players. item chooses what dst receives: the
   number of players, the current player's index (-1 for none), one field of a player's profile (an
   int, or for PLAYER_DATA_NAME a pointer to the name in the profile), or with PLAYER_DATA_SAVED_GAME
   the current player's whole saved game. player and field count for PLAYER_DATA alone. Any other
   item or field leaves dst alone. */
void __cdecl GetPlayerData(int item, int player, int field, void *dst)
{
    switch (item) {
    case NUM_PLAYERS:
        *(int *)dst = NumPlayers;
        break;
    case CUR_PLAYER:
        *(int *)dst = CurrentPlayer;
        break;
    case PLAYER_DATA:
        switch (field) {
        case PLAYER_DATA_NAME:
            *(char **)dst = PlayerProfiles[player].Name;
            break;
        case PLAYER_DATA_LEVEL:
            *(int *)dst = PlayerProfiles[player].Save.Level;
            break;
        case PLAYER_DATA_RANK:
            *(int *)dst = PlayerProfiles[player].Save.Rank;
            break;
        case PLAYER_DATA_GOLD:
            *(int *)dst = CountMedals(PlayerProfiles[player].Save, MEDAL_GOLD);
            break;
        case PLAYER_DATA_SILVER:
            *(int *)dst = CountMedals(PlayerProfiles[player].Save, MEDAL_SILVER);
            break;
        case PLAYER_DATA_BRONZE:
            *(int *)dst = CountMedals(PlayerProfiles[player].Save, MEDAL_BRONZE);
            break;
        case PLAYER_DATA_LOADED_BACKUP:
            *(int *)dst = PlayerProfiles[player].LoadedBackup;
            break;
        }
        break;
    case PLAYER_DATA_SAVED_GAME: {
        uchar current = (uchar)CurrentPlayer;

        memcpy(dst, &PlayerProfiles[current].Save, sizeof(saved_game));
        break;
    }
    }
}

/* Counts the levels of a saved game that have a medal of the given type (MEDAL_BRONZE to
   MEDAL_GOLD). */
int __cdecl CountMedals(saved_game save, uchar medal_type)
{
    uchar medals[20];
    int i;
    int count;

    load_save_UnpackMedals(&save, medals);
    count = 0;
    for (i = 0; i < MAX_LEVELS; i++) {
        if (medals[i] == medal_type)
            count++;
    }
    return count;
}

/* Answers the game interface's SetGameData for the players, by item:
   CUR_PLAYER: saves the current player and makes value the index of the new one;
   PLAYER_DATA: with the field PLAYER_DATA_NAME gives player the name value; other fields give
   nothing; either way the current player counts as not saved;
   PLAYER_DELETE: deletes the current player;
   PLAYER_CREATE: adds a player named value, with the default settings and a new game; the current
   player stays the one it was;
   PLAYER_CLONE: adds a copy of player under the name value;
   PLAYER_DATA_SAVED_GAME: replaces the current player's saved game with the one at value.
   With eleven players PLAYER_CREATE and PLAYER_CLONE add none. Every call, whatever its item, writes
   the current player's index to the registry. */
void __cdecl SetPlayerData(int item, int player, int field, char *value)
{
    int other;   /* the profile to fill from the next one, the player to go back to, or the clone */
    int new_player;
    char *new_name;

    switch (item) {
    case CUR_PLAYER:
        SaveCurrentPlayer();
        if (CurrentPlayer != (int)value) {
            CurrentPlayer = (char)(int)value;
            PlayerLoaded = false;
            PlayerSaved = true;
        }
        break;
    case PLAYER_DATA:
        switch (field) {
        case PLAYER_DATA_NAME:
            strcpy(PlayerProfiles[player].Name, value);
            break;
        }
        PlayerSaved = false;
        break;
    case PLAYER_DELETE:
        if (NumPlayers > 0) {
            DeletePlayer(CurrentPlayer);
            PlayerSaved = true;
            for (other = CurrentPlayer; other < NumPlayers - 1; other++)
                ClonePlayer(other, other + 1, false, NULL);
            NumPlayers--;
            if (CurrentPlayer == NumPlayers)
                CurrentPlayer--;
        }
        break;
    case PLAYER_CREATE:
        SaveCurrentPlayer();
        if (NumPlayers < PLAYER_MAX) {
            new_player = NumPlayers;
            NumPlayers++;
            app_game->GetGameData(GAME_DATA_PLAYER, CUR_PLAYER, 0, 0, &other);
            app_game->SetGameData(GAME_DATA_PLAYER, CUR_PLAYER, 0, 0, new_player);
            app_game->SetGameData(GAME_DATA_PLAYER, PLAYER_DATA, new_player, PLAYER_DATA_NAME, (int)value);
            ResetSettingsToDefaults(other);
            app_game->GetGameData(GAME_DATA_PLAYER, PLAYER_DATA, new_player, PLAYER_DATA_NAME, &new_name);
            load_save_NewGame(new_name, (uchar)new_player);
            app_game->SetGameData(GAME_DATA_PLAYER, CUR_PLAYER, 0, 0, other);
        }
        break;
    case PLAYER_CLONE:
        if (NumPlayers < PLAYER_MAX) {
            other = NumPlayers;
            NumPlayers++;
            ClonePlayer(other, player, true, value);
        }
        break;
    case PLAYER_DATA_SAVED_GAME: {
        uchar current = (uchar)CurrentPlayer;

        memcpy(&PlayerProfiles[current].Save, value, sizeof(saved_game));
        PlayerSaved = false;
        break;
    }
    }
    /* note: four bytes from the address of a one-byte variable */
    {
        int saved = (uchar)CurrentPlayer; /* not in the original, which writes the three bytes behind it too */

        WriteRegistryValue(&saved, "CurrentPlayer", 4);
    }
}

/* Copies the profile src, with the settings in its file, over the profile dst and saves the copy.
   With assign_slot the copy gets a slot number, and so a file, of its own; without it, it keeps
   src's. It gets the name name unless that is NULL. The current player stays the same: it is saved
   before, and its settings are loaded again after. */
void __cdecl ClonePlayer(int dst, int src, bool assign_slot, char *name)
{
    int saved_player;

    SaveCurrentPlayer();
    saved_player = CurrentPlayer;

    CurrentPlayer = (char)src;
    PlayerLoaded = false;
    LoadPlayers();
    memcpy(&PlayerProfiles[dst], &PlayerProfiles[src], sizeof(PlayerProfile));

    CurrentPlayer = (char)dst;
    if (assign_slot)
        AssignPlayerSlotId(dst);
    if (name != NULL) {
        strcpy(PlayerProfiles[dst].Name, name);
        strcpy(PlayerProfiles[dst].Save.Name, name);
    }
    PlayerSaved = false;
    SaveCurrentPlayer();

    CurrentPlayer = (char)saved_player;
    PlayerLoaded = false;
    LoadPlayers();
}

/* Removes a player's profile file and its backup from the disk; the profile in PlayerProfiles
   stays. */
void __cdecl DeletePlayer(int player)
{
    sprintf(DeleteFilePath, PlayerFileFormat, PlayerProfiles[player].SlotId);
    remove(DeleteFilePath);
    sprintf(DeleteFilePath, BackupFileFormat, PlayerProfiles[player].SlotId);
    remove(DeleteFilePath);
}

/* Writes the current player's profile and the current settings to the profile's file, unless
   PlayerSaved says that nothing changed, and keeps the previous file as the backup. The file gets
   only the cheats that cheats_IsSaved keeps; afterwards the settings hold all of the game's again.
   With nothing to save, the game's cheats are set to those of the settings instead. Does nothing
   without players or without a current one. */
void __cdecl SaveCurrentPlayer(void)
{
    int player;
    int slot;
    uint saved_cheats0;
    uint saved_cheats1;
    int i;

    if (NumPlayers == 0 || CurrentPlayer < 0)
        return;

    if (!PlayerSaved) {
        player = CurrentPlayer;
        slot = PlayerProfiles[player].SlotId;
        saved_cheats0 = current_game.Cheats[0];
        saved_cheats1 = current_game.Cheats[1];
        CurrentSettings.Cheats[0] = 0;
        CurrentSettings.Cheats[1] = 0;
        for (i = 0; i < MAX_NUM_CHEATS; i++) {
            if ((current_game.Cheats[i >> 5] & (1u << (i & 31))) != 0 && cheats_IsSaved((byte)i))
                CurrentSettings.Cheats[i >> 5] |= 1u << (i & 31);
        }
        _mkdir(PlayerDirectory);
        _mkdir(BackupDirectory);
        sprintf(PlayerFilePath, PlayerFileFormat, slot);
        sprintf(BackupFilePath, BackupFileFormat, slot);
        BackupFile(PlayerFilePath, BackupFilePath);
        if (!SavePlayer(player, PlayerFilePath))
            PlayerSaved = true;
        current_game.Cheats[0] = saved_cheats0;
        current_game.Cheats[1] = saved_cheats1;
        CurrentSettings.Cheats[0] = saved_cheats0;
        CurrentSettings.Cheats[1] = saved_cheats1;
    } else {
        current_game.Cheats[0] = CurrentSettings.Cheats[0];
        current_game.Cheats[1] = CurrentSettings.Cheats[1];
    }
}

/* Moves the file src to dst: copies it in pieces of FileCopyBuffer's size, then removes src. Does
   nothing when src cannot be read or dst not be created. */
void __cdecl BackupFile(char *src, char *dst)
{
    FILE *in;
    FILE *out;

    in = fopen(src, "rb");
    if (in == NULL)
        return;
    out = fopen(dst, "wb");
    if (out == NULL) {
        fclose(in);
    } else {
        uint remaining = sizeof(FileCopyBuffer);

        /* _fileno: the original reads in->_file, which today's runtime does not have */
        for (remaining = (uint)_filelength(_fileno(in)); remaining > sizeof(FileCopyBuffer);
             remaining -= sizeof(FileCopyBuffer)) {
            fread(FileCopyBuffer, 1, sizeof(FileCopyBuffer), in);
            fwrite(FileCopyBuffer, 1, sizeof(FileCopyBuffer), out);
        }
        if (remaining != 0) {
            fread(FileCopyBuffer, 1, remaining, in);
            fwrite(FileCopyBuffer, 1, remaining, out);
        }
        fclose(in);
        fclose(out);
        remove(src);
    }
}

/* On the first call reads every profile there is a file for, or else a backup, into PlayerProfiles,
   in the order the files recorded, writes the file of each one that came from its backup again, and
   takes the current player's index from the registry. On a later call loads the current player's
   profile and settings, if they are not loaded, from the file, or else the backup, or else takes the
   default settings; once they are loaded, it sets the game's cheats to those of the settings. */
void __cdecl LoadPlayers(void)
{
    int slot;
    int i;
    int slots[PLAYER_MAX];
    int count;
    char path[50];

    if (PlayerFilesNeedRead) {
        PlayerFilesNeedRead = false;

        /* Read them in the order of their slots, for the places they recorded. */
        count = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            sprintf(path, PlayerFileFormat, i);
            if (!LoadPlayer(count, path)) {
                PlayerProfiles[count].SlotId = i;
                count++;
            } else {
                sprintf(path, BackupFileFormat, i);
                if (!LoadPlayer(count, path)) {
                    PlayerProfiles[count].SlotId = i;
                    count++;
                }
            }
        }
        NumPlayers = count;
        GetPlayerLoadOrder(slots);

        /* Read them again in that order. */
        count = 0;
        for (i = 0; i < NumPlayers; i++) {
            slot = slots[i];
            sprintf(path, PlayerFileFormat, slot);
            if (!LoadPlayer(count, path)) {
                PlayerProfiles[count].SlotId = slot;
                PlayerProfiles[count].LoadedBackup = false;
                count++;
            } else {
                sprintf(path, BackupFileFormat, slot);
                if (!LoadPlayer(count, path)) {
                    sprintf(path, PlayerFileFormat, slot);
                    PlayerProfiles[count].SlotId = slot;
                    PlayerProfiles[count].LoadedBackup = true;
                    SavePlayer(count, path);
                    count++;
                }
            }
        }
        NumPlayers = count;
        PlayerLoaded = false;

        /* note: four bytes to the address of a one-byte variable */
        {
            int saved = CurrentPlayer; /* not in the original, which reads four bytes into the one */

            ReadRegistryValue(&saved, "CurrentPlayer", 4);
            CurrentPlayer = (char)saved;
        }
        if (CurrentPlayer < 0)
            CurrentPlayer = -1;
        else if (CurrentPlayer >= NumPlayers)
            CurrentPlayer = (char)(NumPlayers - 1);
    } else if (NumPlayers != 0) {
        if (!PlayerLoaded && CurrentPlayer >= 0) {
            i = CurrentPlayer;
            sprintf(path, PlayerFileFormat, PlayerProfiles[i].SlotId);
            if (LoadPlayer(i, path)) {
                sprintf(path, BackupFileFormat, PlayerProfiles[i].SlotId);
                if (LoadPlayer(i, path))
                    ResetSettingsToDefaults(-1);
                else
                    PlayerLoaded = true;
            } else {
                PlayerLoaded = true;
            }
        }
        if (PlayerLoaded) {
            current_game.Cheats[0] = CurrentSettings.Cheats[0];
            current_game.Cheats[1] = CurrentSettings.Cheats[1];
        }
    }
}

/* Fills slots, an array of PLAYER_MAX, with the slot numbers of the loaded profiles in the order of
   their ListOrder. A profile whose place is taken gets the next free one after it, or, with
   PLAYER_MAX profiles and none free after it, the next one before it. LoadPlayers reads the first
   NumPlayers entries.
   note: the search ends at the number of profiles, so with fewer than PLAYER_MAX a profile can
   overwrite the one an earlier search left at that place; and a ListOrder from the file is used as an
   index unchecked. */
void __cdecl GetPlayerLoadOrder(int *slots)
{
    int place;
    int count;
    int i;

    count = NumPlayers;
    for (i = 0; i < PLAYER_MAX; i++)
        slots[i] = -1;

    for (i = 0; i < count; i++) {
        for (place = PlayerProfiles[i].ListOrder; place < count; place++) {
            if (slots[place] == -1)
                break;
        }
        if (place == PLAYER_MAX) {
            for (place = PlayerProfiles[i].ListOrder - 1; place >= 0; place--) {
                if (slots[place] == -1)
                    break;
            }
        }
        slots[place] = PlayerProfiles[i].SlotId;
    }

    /* Close the gaps. */
    place = 0;
    for (i = 0; i < PLAYER_MAX; i++) {
        if (slots[i] != -1) {
            slots[place] = slots[i];
            place++;
            if (i > place)   /* note: an entry moved down by one place stays in its old place too */
                slots[i] = -1;
        }
    }
}

/* Reads a profile file into the profile player and into the current settings. Returns true on
   failure: the file is missing, of another version, or gives nothing of one of the parts, and what
   was read before stays. */
bool __cdecl LoadPlayer(int player, char *file)
{
    FILE *stream;
    uint version = 0;
    bool failed = false;

    stream = fopen(file, "rb");
    if (stream != NULL) {
        if (fread(&version, 1, sizeof(version), stream) == 0) {
            failed = true;
        } else if (version == PROFILE_VERSION) {
            if (fread(PlayerProfiles[player].Name, 1, sizeof(PlayerProfiles[player].Name), stream) == 0)
                failed = true;
            if (fread(&PlayerProfiles[player].ListOrder, 1, sizeof(PlayerProfiles[player].ListOrder), stream) == 0)
                failed = true;
            if (fread(&PlayerProfiles[player].Save, 1, sizeof(saved_game), stream) == 0)
                failed = true;
            if (fread(&CurrentSettings, 1, sizeof(PlayerSettings), stream) == 0)
                failed = true;
        } else {
            failed = true;
        }
        fclose(stream);
    } else {
        failed = true;
    }

    if (failed) {
        if (version != 0) {
            log_printf("LoadPlayer: Nonexistant or Invalid RoguePC settings file \"%s\", using defaults.\n", file);
            log_printf("    Found version %d.%d, expecting version %d.%d.\n", version >> 16, version & 0xffff,
                       PROFILE_VERSION_MAJOR, PROFILE_VERSION_MINOR);
        }
    } else {
        log_printf("LoadPlayer: Found valid data in settings file \"%s\".  Version %d.%d\n", file, version >> 16,
                   version & 0xffff);
    }
    return failed;
}

/* Writes the profile player, with its index as its ListOrder, and the current settings to a profile
   file. Returns true on failure: the file could not be opened, or nothing of one of the parts
   written. */
bool __cdecl SavePlayer(int player, char *file)
{
    FILE *stream;
    uint version = PROFILE_VERSION;
    bool failed = false;

    stream = fopen(file, "wb");
    if (stream != NULL) {
        if (fwrite(&version, 1, sizeof(version), stream) == 0)
            failed = true;
        if (fwrite(PlayerProfiles[player].Name, 1, sizeof(PlayerProfiles[player].Name), stream) == 0)
            failed = true;
        PlayerProfiles[player].ListOrder = player;
        if (fwrite(&PlayerProfiles[player].ListOrder, 1, sizeof(PlayerProfiles[player].ListOrder), stream) == 0)
            failed = true;
        if (fwrite(&PlayerProfiles[player].Save, 1, sizeof(saved_game), stream) == 0)
            failed = true;
        if (fwrite(&CurrentSettings, 1, sizeof(PlayerSettings), stream) == 0)
            failed = true;
        fclose(stream);
    } else {
        failed = true;
    }

    if (failed)
        log_printf("SavePlayer: Couldn't write file \"%s\".  Disk full or file is READ-ONLY.\n", file);
    else
        log_printf("SavePlayer: Saved player %d, file \"%s\", version %d.%d.\n", player, file, version >> 16,
                   version & 0xffff);
    return failed;
}

/* Writes the high-score table to its file. Returns true on success, unlike SavePlayer. */
bool __cdecl SaveHighScores(void)
{
    bool failed = false;
    high_score *scores;
    FILE *stream;
    int i;

    scores = load_save_GetHighScores();
    stream = fopen(HighScoresFile, "wb");
    if (stream != NULL) {
        for (i = 0; i < NUM_HIGH_SCORES; i++) {
            if (fwrite(&scores[i], 1, sizeof(high_score), stream) == 0)
                failed = true;
        }
        fclose(stream);
    } else {
        failed = true;
    }

    if (failed)
        log_printf("HighScores: Couldn't WRITE file %s.  Disk full or file is READ-ONLY.\n", HighScoresFile);
    else
        log_printf("HighScores: SAVED file  %s\n", HighScoresFile);
    return !failed;
}

/* Reads the high-score table from its file. Returns true on success, unlike LoadPlayer. */
bool __cdecl LoadHighScores(void)
{
    bool failed = false;
    high_score *scores;
    FILE *stream;
    int i;

    scores = load_save_GetHighScores();
    stream = fopen(HighScoresFile, "rb");
    if (stream != NULL) {
        for (i = 0; i < NUM_HIGH_SCORES; i++) {
            if (fread(&scores[i], 1, sizeof(high_score), stream) == 0)
                failed = true;
        }
        fclose(stream);
    } else {
        failed = true;
    }

    if (failed)
        log_printf("HighScores: Couldn't READ file %s\n", HighScoresFile);
    else
        log_printf("HighScores: LOADED file  %s\n", HighScoresFile);
    return !failed;
}

/* Returns the registry's VDEVICE value, the name of the display device, which the first call
   reads. */
char *__cdecl GetVDEVICE(void)
{
    if (VDeviceNeedsRead) {
        VDeviceNeedsRead = false;
        ReadRegistryValue(VDEVICE, "VDEVICE", sizeof(VDEVICE));
    }
    return VDEVICE;
}

/* Sets the volume of the music, the sound effects or the speech (group is MUSIC_VOLUME,
   EFFECTS_VOLUME or VOICE_VOLUME; any other does nothing) without changing the settings. Unless
   play_sample is 0, two effects or a line of speech let the player hear it, the line only while the
   game's own speech volume is not 0; the music has no sample. */
void __cdecl TestVolume(int group, int volume, int play_sample)
{
    if (group == MUSIC_VOLUME) {
        sndMasterVolume((uchar)volume, 0, true, false);
    } else if (group == EFFECTS_VOLUME) {
        sndMasterVolume((uchar)volume, 0, false, true);
        if (play_sample != 0) {
            sndFXStart(35, 100, SND_PAN_CENTER);
            sndFXStart(12, 100, SND_PAN_CENTER);
        }
    } else if (group == VOICE_VOLUME) {
        SpeechSetBaseVolume((uchar)volume);
        if (play_sample != 0)
            SpeechQueueLine(SPEECH_GR35C31, (uchar)volume, 0.0f, SPEECH_INTERRUPT);
    }
}

/* Returns the number of resolutions the player can choose from. */
int __cdecl GetNumResModes(void)
{
    return NumResModes - FirstResMode;
}

/* Gives the index'th of the resolutions the player can choose from, counted from 0 in the order of UsableResModes: its size
   as text and its mode number, each unless its pointer is NULL. An index past the last leaves both alone. Always returns
   0. */
int __cdecl GetResModeInfo(int index, char *text, int *mode)
{
    index += FirstResMode;
    if (index >= 0 && index < NumResModes) {
        if (text != NULL)
            sprintf(text, "%d x %d", UsableResModes[index].Width, UsableResModes[index].Height);
        if (mode != NULL)
            *mode = UsableResModes[index].Mode;
    }
    return 0;
}

/* Copies the code of the index'th cheat that is on, counted from 0, into dst; when fewer are on, the
   last cheat's entry of CheatNames, on or not. Always returns 0. */
int __cdecl GetCheatName(int index, char *dst)
{
    int count = 0;
    int i;

    for (i = 0; i < MAX_NUM_CHEATS && count <= index; i++) {
        if (current_game.Cheats[i >> 5] & (1u << (i & 31)))
            count++;
    }
    strcpy(dst, CurrentSettings.CheatNames[i - 1]);
    return 0;
}

/* Turns the cheat of a code on and records the code, up to its first '-', as the cheat's name.
   Returns whether cheats_ApplyCode took the code. */
bool __cdecl AddCheat(char *code)
{
    byte cheat;
    byte applied;
    int len = MAX_CHEAT_STRLEN;
    char *dash;
    bool saved = false;

    applied = cheats_ApplyCode(code, 0, &saved);
    cheat = cheats_FindCode(code);
    if (cheat < MAX_NUM_CHEATS) {
        dash = strchr(code, '-');
        if (dash != NULL)
            len = dash - code;
        strncpy(CurrentSettings.CheatNames[cheat], code, len);
    }
    return applied != 0;
}

/* Turns the cheat of a code off and clears its name; a code shorter than ten characters is first
   filled up with '-'. Returns whether cheats_ApplyCode took the code. */
bool __cdecl RemoveCheat(char *code)
{
    byte cheat;
    byte applied;
    int len;
    char padded[12];
    bool saved = false;

    len = strlen(code);
    strcpy(padded, code);
    while (len < MAX_CHEAT_STRLEN) {
        padded[len] = '-';   /* note: over the terminator, and no new one; the two calls read ten characters */
        len++;
    }
    applied = cheats_ApplyCode(padded, 1, &saved);
    cheat = cheats_FindCode(padded);
    if (cheat < MAX_NUM_CHEATS)
        CurrentSettings.CheatNames[cheat][0] = '\0';
    return applied != 0;
}

/* Returns whether the processor runs at 200 MHz or more and the display device in use is a Glide
   one. Nothing in the program calls it. */
bool __cdecl IsFastGlideMachine(void)
{
    gsys_cpuinfo cpu;

    gsys_GetCPUInfo(&cpu);
    return cpu.mhz >= 200 && d3d_devices->driver[game_boot_config.hal.device] == DEVICE_DRIVER_GLIDE;
}
