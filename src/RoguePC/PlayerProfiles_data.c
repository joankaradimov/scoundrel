/* PlayerProfiles.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

bool PlayerSaved = 1;
char *PlayerFileFormat = ".\\PlayerProfiles\\Player_%.2d.sav";
char *BackupFileFormat = ".\\PlayerProfiles\\Backup\\Player_%.2d.bak";
char *PlayerDirectory = ".\\PlayerProfiles";
char *BackupDirectory = ".\\PlayerProfiles\\Backup";
char *HighScoresFile = ".\\PlayerProfiles\\highscores.dat";
clami_constant ScriptTextConstants[69] = {
    {
        .name = "TXT_LOGIN_LOADERROR",
        .value = (int)"/TXT_LOGIN_LOADERROR/Error loading player files -- using backups for player slots: "
    },
    {.name = "TXT_LOGIN_TOOMANY", .value = (int)"/TXT_LOGIN_TOOMANY/Too many players, remove one first"},
    {
        .name = "TXT_LOGIN_REMOVE_PROMPT",
        .value = (int)"/TXT_LOGIN_REMOVE_PROMPT/are you sure you want\nto REMOVE this player"
    },
    {.name = "TXT_LOGIN_INTRO_PROMPT_1", .value = (int)"/TXT_LOGIN_INTRO_PROMPT_1/Create a new player"},
    {.name = "TXT_LOGIN_INTRO_PROMPT_2", .value = (int)"/TXT_LOGIN_INTRO_PROMPT_2/Create or select a player"},
    {
        .name = "TXT_LOGIN_NEWNAME_PROMPT",
        .value = (int)"/TXT_LOGIN_NEWNAME_PROMPT/Type new name, then press ENTER to accept or ESC to cancel."
    },
    {
        .name = "TXT_LOGIN_USEDNAME",
        .value = (int)"/TXT_LOGIN_USEDNAME/That name is already used; please choose another name"
    },
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_1", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_1/1 : Mos Eisley"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_2", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_2/2 : Barkhesh"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_3", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_3/3 : Nonnah"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_4", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_4/4 : Corellia"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_5", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_5/5 : Gerrard V"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_6", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_6/6 : Jade Moon"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_7", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_7/7 : Constr. Yards"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_8", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_8/8 : Kile II"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_9", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_9/9 : Kessel"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_10", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_10/10: Kessel"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_11", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_11/11: Taloraan"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_12", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_12/12: Fest"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_13", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_13/13: Chandrila"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_14", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_14/14: Sullust"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_15", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_15/15: Moff Seerdon"},
    {.name = "TXT_LOGIN_SHORT_LEVELNAME_16", .value = (int)"/TXT_LOGIN_SHORT_LVLNAME_16/16: Calamari"},
    {.name = "TXT_LOGIN_SHORT_RANK_0", .value = (int)"/TXT_LOGIN_SHORT_RANK_0/Trainee"},
    {.name = "TXT_LOGIN_SHORT_RANK_1", .value = (int)"/TXT_LOGIN_SHORT_RANK_1/Cadet"},
    {.name = "TXT_LOGIN_SHORT_RANK_2", .value = (int)"/TXT_LOGIN_SHORT_RANK_2/Ensign"},
    {.name = "TXT_LOGIN_SHORT_RANK_3", .value = (int)"/TXT_LOGIN_SHORT_RANK_3/Officer"},
    {.name = "TXT_LOGIN_SHORT_RANK_4", .value = (int)"/TXT_LOGIN_SHORT_RANK_4/Lieutenant"},
    {.name = "TXT_LOGIN_SHORT_RANK_5", .value = (int)"/TXT_LOGIN_SHORT_RANK_5/Flight Leader"},
    {.name = "TXT_LOGIN_SHORT_RANK_6", .value = (int)"/TXT_LOGIN_SHORT_RANK_6/Captain"},
    {.name = "TXT_LOGIN_SHORT_RANK_7", .value = (int)"/TXT_LOGIN_SHORT_RANK_7/Squad Leader"},
    {.name = "TXT_LOGIN_SHORT_RANK_8", .value = (int)"/TXT_LOGIN_SHORT_RANK_8/Gold Leader"},
    {.name = "TXT_LOGIN_SHORT_RANK_9", .value = (int)"/TXT_LOGIN_SHORT_RANK_9/Major"},
    {.name = "TXT_LOGIN_SHORT_RANK_10", .value = (int)"/TXT_LOGIN_SHORT_RANK_10/Commander"},
    {.name = "TXT_LOGIN_SHORT_RANK_11", .value = (int)"/TXT_LOGIN_SHORT_RANK_11/Colonel"},
    {.name = "TXT_LOGIN_SHORT_RANK_12", .value = (int)"/TXT_LOGIN_SHORT_RANK_12/General"},
    {.name = "TXT_LOGIN_SHORT_RANK_13", .value = (int)"/TXT_LOGIN_SHORT_RANK_13/Line Admiral"},
    {.name = "TXT_LOGIN_SHORT_RANK_14", .value = (int)"/TXT_LOGIN_SHORT_RANK_14/Fleet Admiral"},
    {.name = "TXT_LOGIN_SHORT_RANK_15", .value = (int)"/TXT_LOGIN_SHORT_RANK_15/Supreme Cmdr"},
    {
        .name = "TXT_GENERAL_PASSCODE_PROMPT",
        .value = (int)"/TXT_GENERAL_PASSCODE_PROMPT/Type passcode, then press ENTER to accept or ESC to cancel."
    },
    {.name = "TXT_GENERAL_NO_PASSCODE", .value = (int)"/TXT_GENERAL_NO_PASSCODE/---"},
    {.name = "TXT_GENERAL_PASSLIST_HEAD_1", .value = (int)"/TXT_GENERAL_PASSLIST_HEAD_1/Recorded Passcodes:"},
    {.name = "TXT_GENERAL_PASSLIST_HEAD_2", .value = (int)"/TXT_GENERAL_PASSLIST_HEAD_2/{No Passcodes Recorded}"},
    {
        .name = "TXT_GENERAL_PASSCODE_INSTRUCTION",
        .value = (int)"/TXT_GENERAL_PASSCODE_INSTRUCTION/{enter passcode here}"
    },
    {
        .name = "TXT_GENERAL_PASSCODE_ACCEPTED",
        .value = (int)"/TXT_GENERAL_PASSCODE_ACCEPTED/That passcode was accepted"
    },
    {
        .name = "TXT_GENERAL_PASSCODE_REJECTED",
        .value = (int)"/TXT_GENERAL_PASSCODE_REJECTED/That passcode was rejected"
    },
    {.name = "TXT_VIDEO_NO_RESOLUTION", .value = (int)"/TXT_VIDEO_NO_RESOLUTION/---"},
    {
        .name = "TXT_SLIDER_ADJUST_PROMPT",
        .value = (int)"/TXT_SLIDER_ADJUST_PROMPT/Press LEFT or RIGHT to adjust slider; ENTER accepts, ESC cancels"
    },
    {
        .name = "TXT_KEYBOARD_GETKEY_PROMPT",
        .value = (int)
    "/TXT_KEYBOARD_GETKEY_PROMPT/Press new key, or SHIFT-DELETE to remove current mapping, or ESC to ca"
    "ncel."
    },
    {
        .name = "TXT_MOJOY_AXIS_PROMPT",
        .value = (int)
    "/TXT_MOJOY_AXIS_PROMPT/Move axis and press ENTER to accept; or SHIFT-DELETE to remove, or ESC to c"
    "ancel."
    },
    {.name = "TXT_MOJOY_BUTTON_TEXT", .value = (int)"/TXT_MOJOY_BUTTON_TEXT/BUTTON"},
    {.name = "TXT_MOJOY_X_AXIS_TEXT", .value = (int)"/TXT_MOJOY_X_AXIS_TEXT/X AXIS"},
    {.name = "TXT_MOJOY_Y_AXIS_TEXT", .value = (int)"/TXT_MOJOY_Y_AXIS_TEXT/Y AXIS"},
    {.name = "TXT_MOJOY_Z_AXIS_TEXT", .value = (int)"/TXT_MOJOY_Z_AXIS_TEXT/Z AXIS"},
    {.name = "TXT_MOJOY_X_Y_AXIS_TEXT", .value = (int)"/TXT_MOJOY_X_Y_AXIS_TEXT/X/Y AXIS"},
    {
        .name = "TXT_MOUSE_BUTTON_PROMPT",
        .value = (int)
    "/TXT_MOUSE_BUTTON_PROMPT/Press new button; pressing ENTER accepts, SHIFT-DELETE removes, ESC cance"
    "ls."
    },
    {
        .name = "TXT_JOYSTICK_BUTTON_PROMPT",
        .value = (int)
    "/TXT_JOYSTICK_BUTTON_PROMPT/Press new button, or SHIFT-DELETE to remove current mapping, or ESC to"
    " cancel."
    },
    {
        .name = "TXT_JOYSTICK_AXIS_HAT_PROMPT",
        .value = (int)
    "/TXT_JOYSTICK_AXIS_HAT_PROMPT/Move axis or hat-switch; pressing ENTER accepts, SHIFT-DELETE remove"
    "s, ESC cancels."
    },
    {.name = "TXT_JOYSTICK_HAT_UP_TEXT", .value = (int)"/TXT_JOYSTICK_HAT_UP_TEXT/HAT UP"},
    {.name = "TXT_JOYSTICK_HAT_DOWN_TEXT", .value = (int)"/TXT_JOYSTICK_HAT_DOWN_TEXT/HAT DOWN"},
    {.name = "TXT_JOYSTICK_HAT_LEFT_TEXT", .value = (int)"/TXT_JOYSTICK_HAT_LEFT_TEXT/HAT LEFT"},
    {.name = "TXT_JOYSTICK_HAT_RIGHT_TEXT", .value = (int)"/TXT_JOYSTICK_HAT_RIGHT_TEXT/HAT RIGHT"},
    {.name = "TXT_JOYSTICK_X_ROTATION_TEXT", .value = (int)"/TXT_JOYSTICK_X_ROTATION_TEXT/X ROTATION"},
    {.name = "TXT_JOYSTICK_Y_ROTATION_TEXT", .value = (int)"/TXT_JOYSTICK_Y_ROTATION_TEXT/Y ROTATION"},
    {.name = "TXT_JOYSTICK_Z_ROTATION_TEXT", .value = (int)"/TXT_JOYSTICK_Z_ROTATION_TEXT/Z ROTATION"},
    {.name = "TXT_JOYSTICK_HAT_SWITCH_TEXT", .value = (int)"/TXT_JOYSTICK_HAT_SWITCH_TEXT/HAT SWITCH"},
    {.name = "TXT_CONTROL_NO_CONTROL", .value = (int)"/TXT_CONTROL_NO_CONTROL/---"},
    {.name = "TXT_CONTROL_NOT_ASSIGNED", .value = (int)"/TXT_CONTROL_NOT_ASSIGNED/{not assigned}"}
};
clami_constant ScriptConstants[122] = {
    {.name = "MAX_PLAYERNAME", .value = 20},
    {.name = "CONTROL"},
    {.name = "CONTROL_AXIS", .value = 1},
    {.name = "CONTROL_MISC", .value = 2},
    {.name = "VIDEO", .value = 3},
    {.name = "AUDIO", .value = 4},
    {.name = "GENERAL", .value = 5},
    {.name = "PLAYER", .value = 6},
    {.name = "SAVE_DATA", .value = 7},
    {.name = "LOAD_DATA", .value = 8},
    {.name = "GET_DEFAULT", .value = 9},
    {.name = "JOYSTICK"},
    {.name = "MOUSE", .value = 1},
    {.name = "KEYBOARD_1", .value = 2},
    {.name = "KEYBOARD_2", .value = 3},
    {.name = "KEYBOARD_3", .value = 4},
    {.name = "TRACKBALL", .value = 255},
    {.name = "CONTROL_MAX", .value = 5},
    {.name = "MUSIC_VOLUME"},
    {.name = "EFFECTS_VOLUME", .value = 1},
    {.name = "VOICE_VOLUME", .value = 2},
    {.name = "D3D_SOUND_ENABLED", .value = 3},
    {.name = "HIRES_SOUND_ENABLED", .value = 4},
    {.name = "AUDIO_MAX", .value = 5},
    {.name = "RESOLUTION"},
    {.name = "GAMMA_CORRECTION", .value = 1},
    {.name = "BRIGHTNESS", .value = 2},
    {.name = "VSYNC_ENABLED", .value = 4},
    {.name = "VIDEO_MAX", .value = 5},
    {.name = "AUTO_LEVEL_ENABLED"},
    {.name = "AUTO_ROLL_ENABLED", .value = 1},
    {.name = "IMMORTAL_CROSSHAIR", .value = 2},
    {.name = "OVERLAYS_ENABLED", .value = 3},
    {.name = "SUBTITLES_ENABLED", .value = 4},
    {.name = "GENERAL_MAX", .value = 5},
    {.name = "PASSCODE", .value = 6},
    {.name = "NUM_PLAYERS"},
    {.name = "CUR_PLAYER", .value = 1},
    {.name = "PLAYER_DATA", .value = 2},
    {.name = "PLAYER_DELETE", .value = 3},
    {.name = "PLAYER_CREATE", .value = 4},
    {.name = "PLAYER_CLONE", .value = 5},
    {.name = "PLAYER_MAX", .value = 11},
    {.name = "ENABLED"},
    {.name = "X_FLIP", .value = 1},
    {.name = "Y_FLIP", .value = 2},
    {.name = "Z_FLIP", .value = 3},
    {.name = "SENSITIVITY", .value = 4},
    {.name = "FORCE_FEEDBACK_ENABLED", .value = 5},
    {.name = "CONTROLLER_MISC_MAX", .value = 6},
    {.name = "RES_320X200"},
    {.name = "RES_320X240", .value = 1},
    {.name = "RES_320X400", .value = 2},
    {.name = "RES_512X384", .value = 3},
    {.name = "RES_640X400", .value = 4},
    {.name = "RES_640X480", .value = 5},
    {.name = "RES_800X600", .value = 6},
    {.name = "RES_1024X768", .value = 7},
    {.name = "RES_1280X1024", .value = 8},
    {.name = "VIDEO_RES_MAX", .value = 9},
    {.name = "PLAYER_DATA_NAME"},
    {.name = "PLAYER_DATA_LEVEL", .value = 1},
    {.name = "PLAYER_DATA_RANK", .value = 2},
    {.name = "PLAYER_DATA_GOLD", .value = 3},
    {.name = "PLAYER_DATA_SILVER", .value = 4},
    {.name = "PLAYER_DATA_BRONZE", .value = 5},
    {.name = "PLAYER_DATA_LOADED_BACKUP", .value = 6},
    {.name = "KEYFN_PAUSE"},
    {.name = "KEYFN_CAMERA_CYCLE", .value = 1},
    {.name = "KEYFN_CAMERA_DROP", .value = 2},
    {.name = "KEYFN_CAMERA_ROTATE", .value = 3},
    {.name = "KEYFN_CAMERA_0", .value = 4},
    {.name = "KEYFN_CAMERA_1", .value = 5},
    {.name = "KEYFN_CAMERA_2", .value = 6},
    {.name = "KEYFN_UP", .value = 7},
    {.name = "KEYFN_DOWN", .value = 8},
    {.name = "KEYFN_BRAKES", .value = 9},
    {.name = "KEYFN_LEFT_BRAKE", .value = 10},
    {.name = "KEYFN_RIGHT_BRAKE", .value = 11},
    {.name = "KEYFN_THRUST", .value = 12},
    {.name = "KEYFN_FIRE_MAIN", .value = 13},
    {.name = "KEYFN_FIRE_SECONDARY", .value = 14},
    {.name = "KEYFN_FIRE_MODE", .value = 15},
    {.name = "KEYFN_ROLL", .value = 16},
    {.name = "KEYFN_SPECIAL", .value = 17},
    {.name = "KEYFN_YAW_LEFT", .value = 18},
    {.name = "KEYFN_YAW_RIGHT", .value = 19},
    {.name = "KEYFN_PITCH_UP", .value = 20},
    {.name = "KEYFN_PITCH_DOWN", .value = 21},
    {.name = "KEYFN_PAN_CAM_LEFT", .value = 22},
    {.name = "KEYFN_PAN_CAM_RIGHT", .value = 23},
    {.name = "KEYFN_PAN_CAM_UP", .value = 24},
    {.name = "KEYFN_PAN_CAM_DOWN", .value = 25},
    {.name = "KEYFN_PRESET_PITCAM_LEFT", .value = 26},
    {.name = "KEYFN_PRESET_PITCAM_RIGHT", .value = 27},
    {.name = "KEYFN_PRESET_PITCAM_FRONT", .value = 28},
    {.name = "KEYFN_PRESET_PITCAM_BACK", .value = 29},
    {.name = "KEYFN_MAX", .value = 34},
    {.name = "AXISFN_PITCH"},
    {.name = "AXISFN_TURN", .value = 1},
    {.name = "AXISFN_ACCEL", .value = 2},
    {.name = "AXISFN_PAN_CAM_VERT", .value = 3},
    {.name = "AXISFN_PAN_CAM_HORIZ", .value = 4},
    {.name = "AXISFN_MAX", .value = 5},
    {.name = "CONTROLLER_AXIS_X", .value = 1},
    {.name = "CONTROLLER_AXIS_Y", .value = 2},
    {.name = "CONTROLLER_AXIS_Z", .value = 3},
    {.name = "CONTROLLER_AXIS_XROT", .value = 4},
    {.name = "CONTROLLER_AXIS_YROT", .value = 5},
    {.name = "CONTROLLER_AXIS_ZROT", .value = 6},
    {.name = "CONTROLLER_AXIS_POV", .value = 7},
    {.name = "CONTROLLER_POV_UP", .value = 4096},
    {.name = "CONTROLLER_POV_DOWN", .value = 16384},
    {.name = "CONTROLLER_POV_LEFT", .value = 32768},
    {.name = "CONTROLLER_POV_RIGHT", .value = 8192},
    {.name = "MAX_NUM_CHEATS", .value = 35},
    {.name = "MAX_CHEAT_STRLEN", .value = 10},
    {.name = "DIK_UP", .value = 200},
    {.name = "DIK_DOWN", .value = 208},
    {.name = "DIK_LEFT", .value = 203},
    {.name = "DIK_RIGHT", .value = 205}
};
ResModeInfo ResModes[10] = {
    {.Width = 320, .Height = 200},
    {.Width = 320, .Height = 240, .Mode = 1},
    {.Width = 320, .Height = 400, .Mode = 2},
    {.Width = 512, .Height = 384, .Mode = 3},
    {.Width = 640, .Height = 400, .Mode = 4},
    {.Width = 640, .Height = 480, .Mode = 5},
    {.Width = 800, .Height = 600, .Mode = 6},
    {.Width = 1024, .Height = 768, .Mode = 7},
    {.Width = 1280, .Height = 1024, .Mode = 8}
};
bool PlayerFilesNeedRead = 1;
bool VDeviceNeedsRead = 1;
byte FileCopyBuffer[50];
char PlayerFilePath[50];
char DeleteFilePath[50];
char BackupFilePath[50];
bool PlayerLoaded;
char VDEVICE[64];
PlayerSettings CurrentSettings;
int NumPlayers;
char CurrentPlayer;
PlayerProfile PlayerProfiles[11];
int NumResModes;
ResModeInfo UsableResModes[64];
int FirstResMode;
