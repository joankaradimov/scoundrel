/* game.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

ushort ControlDefaultsJoystick[34] = {
    0, 128, 0, 0, 0, 0, 0, 0, 0, 8, 512, 256, 4, 1, 2, 32, 64, 16, 0, 0, 0, 0, 32768, 8192, 4096, 16384
};
ushort ControlDefaultsMouse[34] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1, 2};
ushort ControlDefaultsKeyboard1[34] = {
    1, 41, 44, 15, 60, 59, 61, 0, 0, 31, 30, 32, 17, 57, 56, 45, 18, 33, 75, 77, 80, 72, 0, 0, 0, 0, 211, 209, 199,
    207, 62, 63, 64, 66
};
ushort ControlDefaultsKeyboard2[34] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 184, 0, 0, 0, 203, 205, 208, 200};
ushort ControlDefaultsKeyboard3[34] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 29, 156, 0, 0, 0, 36, 38, 37, 23};
ushort ControlAxisDefaultsJoystick[5] = {2, 1, 3};
ushort ControlAxisDefaultsMouse[5] = {2, 1};
ushort ControlMiscDefaultsJoystick[6] = {1, 0, 1, 1, 0, 1};
ushort ControlMiscDefaultsMouse[6] = {1, 0, 1, 0, 150};
ushort *ControlDefaults[5] = {
    ControlDefaultsJoystick, ControlDefaultsMouse, ControlDefaultsKeyboard1, ControlDefaultsKeyboard2,
    ControlDefaultsKeyboard3
};
ushort *ControlAxisDefaults[5] = {ControlAxisDefaultsJoystick, ControlAxisDefaultsMouse};
ushort *ControlMiscDefaults[5] = {ControlMiscDefaultsJoystick, ControlMiscDefaultsMouse};
ExplanationLine ExplanationLines[154] = {
    {
        .object_name = "create_button",
        .text = "/TXT_EXP_CREATE_BUTTON/Create a new player using the default settings."
    },
    {.object_name = "rename_button", .text = "/TXT_EXP_RENAME_BUTTON/Rename the selected player."},
    {.object_name = "remove_button", .text = "/TXT_EXP_REMOVE_BUTTON/Delete the selected player."},
    {
        .object_name = "clone_button",
        .text = 
    "/TXT_EXP_CLONE_BUTTON/Create a copy of the selected player (including all settings) under a new na"
    "me."
    },
    {.object_name = "start_button", .text = "/TXT_EXP_START_BUTTON/Start the game using the selected player."},
    {.object_name = "settings_button", .text = "/TXT_EXP_SETTINGS_BUTTON/Go to the game/hardware options menus."},
    {
        .object_name = "roster_button",
        .text = "/TXT_EXP_ROSTER_BUTTON/Return to Player Roster screen and accept all settings changes."
    },
    {
        .object_name = "cancel_button",
        .text = 
    "/TXT_EXP_CANCEL_BUTTON/Cancel most recent changes made on this screen and restore its previous set"
    "tings."
    },
    {
        .object_name = "defaults_button",
        .text = "/TXT_EXP_DEFAULTS_BUTTON/Restore these settings to their original, default configuration."
    },
    {.object_name = "highscores_button", .text = "/TXT_EXP_HISCORE_BUTTON/View the top Rogue Squadron players."},
    {
        .object_name = "credits_button",
        .text = "/TXT_EXP_CREDITS_BUTTON/View the game development team from a galaxy far, far away..."
    },
    {.object_name = "bios_button", .text = "/TXT_EXP_BIOS_BUTTON/View biographies of Rogue Squadron pilots."},
    {.object_name = "quit_button", .text = "/TXT_EXP_QUIT_BUTTON/Exit the game to the desktop."},
    {.object_name = "general_button", .text = "/TXT_EXP_GENERAL_BUTTON/Go here to adjust general game settings."},
    {.object_name = "video_button", .text = "/TXT_EXP_VIDEO_BUTTON/Go here to adjust video settings."},
    {.object_name = "audio_button", .text = "/TXT_EXP_AUDIO_BUTTON/Go here to adjust audio settings."},
    {.object_name = "keyboard_button", .text = "/TXT_EXP_KEYBOARD_BUTTON/Go here to adjust keyboard settings."},
    {.object_name = "mouse_button", .text = "/TXT_EXP_MOUSE_BUTTON/Go here to adjust mouse settings."},
    {.object_name = "joystick_button", .text = "/TXT_EXP_JOYSTICK_BUTTON/Go here to adjust joystick settings."},
    {
        .object_name = "generalbox_3",
        .text = 
    "/TXT_EXP_GENERALBOX_3/When auto-roll is on, craft will automatically roll back to a neutral positi"
    "on."
    },
    {
        .object_name = "generalbox_4",
        .text = 
    "/TXT_EXP_GENERALBOX_4/When auto-level is on, craft will automatically pitch back to a neutral posi"
    "tion."
    },
    {.object_name = "generalbox_5", .text = "/TXT_EXP_GENERALBOX_5/Turn the targeting crosshairs on or off."},
    {.object_name = "generalbox_6", .text = "/TXT_EXP_GENERALBOX_6/Turn in-game subtitles on or off."},
    {
        .object_name = "generalbox_7",
        .text = "/TXT_EXP_GENERALBOX_7/Turn craft radar, weapon and damage displays on or off."
    },
    {.object_name = "passcode_entry_box", .text = "/TXT_EXP_PASSCODE_ENTRY/Click here to enter passcode."},
    {
        .object_name = "passcode_1",
        .text = "/TXT_EXP_PASSCODE_LIST/To remove a passcode: select it from the list, then press SHIFT-DELETE."
    },
    {
        .object_name = "passcode_2",
        .text = "/TXT_EXP_PASSCODE_LIST/To remove a passcode: select it from the list, then press SHIFT-DELETE."
    },
    {
        .object_name = "passcode_3",
        .text = "/TXT_EXP_PASSCODE_LIST/To remove a passcode: select it from the list, then press SHIFT-DELETE."
    },
    {
        .object_name = "passcode_4",
        .text = "/TXT_EXP_PASSCODE_LIST/To remove a passcode: select it from the list, then press SHIFT-DELETE."
    },
    {
        .object_name = "passcode_select_box",
        .text = "/TXT_EXP_PASSCODE_SELECT/Press SHIFT-DELETE to remove this passcode."
    },
    {
        .object_name = "videobox_4",
        .text = "/TXT_EXP_VIDEOBOX_4/Disabling may improve game-performance, but may cause minor graphics glitches."
    },
    {.object_name = "gamma_less", .text = "/TXT_EXP_ALL_SLIDERS_LESS/Move slider to the left."},
    {.object_name = "gamma_more", .text = "/TXT_EXP_ALL_SLIDERS_MORE/Move slider to the right."},
    {
        .object_name = "gamma_dark",
        .text = 
    "/TXT_EXP_ALL_SLIDERS_DARK/To move with keyboard or joystick, 1st activate with ENTER or joystick-t"
    "rigger."
    },
    {
        .object_name = "resolution_1",
        .text = "/TXT_EXP_RES_LIST/Changing your video-resolution may affect the game-performance."
    },
    {
        .object_name = "resolution_2",
        .text = "/TXT_EXP_RES_LIST/Changing your video-resolution may affect the game-performance."
    },
    {
        .object_name = "resolution_3",
        .text = "/TXT_EXP_RES_LIST/Changing your video-resolution may affect the game-performance."
    },
    {
        .object_name = "resolution_4",
        .text = "/TXT_EXP_RES_LIST/Changing your video-resolution may affect the game-performance."
    },
    {
        .object_name = "resolution_hilite",
        .text = "/TXT_EXP_RES_HILITE/This is the current video-resolution selected."
    },
    {
        .object_name = "showcurrentdrivers",
        .text = "/TXT_EXP_VIDEO_DEVICE/This is the video-card detected by the game."
    },
    {
        .object_name = "audiobox_1",
        .text = "/TXT_EXP_AUDIOBOX_1/Turning this on may decrease game-performance on some low-end configurations."
    },
    {
        .object_name = "audiobox_2",
        .text = "/TXT_EXP_AUDIOBOX_2/Turning this on will improve sound quality, but may decrease game-performance."
    },
    {.object_name = "music_volume_less", .text = "/TXT_EXP_ALL_SLIDERS_LESS/Move slider to the left."},
    {.object_name = "music_volume_more", .text = "/TXT_EXP_ALL_SLIDERS_MORE/Move slider to the right."},
    {.object_name = "music_volume_off", .text = "/TXT_EXP_MVOLUME_OFF/Turn off music."},
    {
        .object_name = "music_volume_dark",
        .text = 
    "/TXT_EXP_ALL_SLIDERS_DARK/To move with keyboard or joystick, 1st activate with ENTER or joystick-t"
    "rigger."
    },
    {.object_name = "fx_volume_less", .text = "/TXT_EXP_ALL_SLIDERS_LESS/Move slider to the left."},
    {.object_name = "fx_volume_more", .text = "/TXT_EXP_ALL_SLIDERS_MORE/Move slider to the right."},
    {.object_name = "fx_volume_off", .text = "/TXT_EXP_FXVOLUME_OFF/Turn off sound effects."},
    {
        .object_name = "fx_volume_dark",
        .text = 
    "/TXT_EXP_ALL_SLIDERS_DARK/To move with keyboard or joystick, 1st activate with ENTER or joystick-t"
    "rigger."
    },
    {.object_name = "voice_volume_less", .text = "/TXT_EXP_ALL_SLIDERS_LESS/Move slider to the left."},
    {.object_name = "voice_volume_more", .text = "/TXT_EXP_ALL_SLIDERS_MORE/Move slider to the right."},
    {.object_name = "voice_volume_off", .text = "/TXT_EXP_VVOLUME_OFF/Turn off voice."},
    {
        .object_name = "voice_volume_dark",
        .text = 
    "/TXT_EXP_ALL_SLIDERS_DARK/To move with keyboard or joystick, 1st activate with ENTER or joystick-t"
    "rigger."
    },
    {
        .object_name = "goto_keyboard_1",
        .text = "/TXT_EXP_GOTO_KEY_1/Show keyboard settings for general craft and camera controls."
    },
    {
        .object_name = "goto_keyboard_2",
        .text = "/TXT_EXP_GOTO_KEY_2/Show keyboard settings for craft's directional and firing controls."
    },
    {.object_name = "goto_keyboard_3", .text = "/TXT_EXP_GOTO_KEY_3/Show non-editable keyboard functions."},
    {.object_name = "keybox_1", .text = "/TXT_EXP_CRAFT_DOWN/Pitches the craft down."},
    {.object_name = "keybox_2", .text = "/TXT_EXP_CRAFT_DOWN/Pitches the craft down."},
    {.object_name = "keybox_3", .text = "/TXT_EXP_CRAFT_DOWN/Pitches the craft down."},
    {.object_name = "keybox_4", .text = "/TXT_EXP_CRAFT_LEFT/Turns the craft left."},
    {.object_name = "keybox_5", .text = "/TXT_EXP_CRAFT_LEFT/Turns the craft left."},
    {.object_name = "keybox_6", .text = "/TXT_EXP_CRAFT_LEFT/Turns the craft left."},
    {.object_name = "keybox_7", .text = "/TXT_EXP_CRAFT_UP/Pitches the craft up."},
    {.object_name = "keybox_8", .text = "/TXT_EXP_CRAFT_UP/Pitches the craft up."},
    {.object_name = "keybox_9", .text = "/TXT_EXP_CRAFT_UP/Pitches the craft up."},
    {.object_name = "keybox_10", .text = "/TXT_EXP_CRAFT_RIGHT/Turns the craft right."},
    {.object_name = "keybox_11", .text = "/TXT_EXP_CRAFT_RIGHT/Turns the craft right."},
    {.object_name = "keybox_12", .text = "/TXT_EXP_CRAFT_RIGHT/Turns the craft right."},
    {.object_name = "keybox_13", .text = "/TXT_EXP_WEAPON_PRIMARY/Fires your primary weapon."},
    {.object_name = "keybox_14", .text = "/TXT_EXP_WEAPON_PRIMARY/Fires your primary weapon."},
    {.object_name = "keybox_15", .text = "/TXT_EXP_WEAPON_PRIMARY/Fires your primary weapon."},
    {.object_name = "keybox_16", .text = "/TXT_EXP_WEAPON_SECONDARY/Fires your secondary weapon."},
    {.object_name = "keybox_17", .text = "/TXT_EXP_WEAPON_SECONDARY/Fires your secondary weapon."},
    {.object_name = "keybox_18", .text = "/TXT_EXP_WEAPON_SECONDARY/Fires your secondary weapon."},
    {
        .object_name = "keybox_101",
        .text = "/TXT_EXP_WEAPON_LINK/Switches primary weapon firing-rate and configuration (except on Speeder)."
    },
    {.object_name = "keybox_102", .text = "/TXT_EXP_THRUST/Increases craft speed."},
    {.object_name = "keybox_103", .text = "/TXT_EXP_BRAKE/Decreases craft speed."},
    {
        .object_name = "keybox_104",
        .text = "/TXT_EXP_BRAKE_LEFT/Decreases speed and left-turn radius (Speeder only)."
    },
    {
        .object_name = "keybox_105",
        .text = "/TXT_EXP_BRAKE_RIGHT/Decreases speed and right-turn radius (Speeder only)."
    },
    {
        .object_name = "keybox_106",
        .text = "/TXT_EXP_ROLL/While held down, allows left/right controls to roll craft instead of turning it."
    },
    {
        .object_name = "keybox_107",
        .text = "/TXT_EXP_SPECIAL_ACTION/Activates craft's special feature (X, V, and Y-wing only)."
    },
    {.object_name = "keybox_108", .text = "/TXT_EXP_CAMERA_CYCLE/Cycles to next camera view."},
    {
        .object_name = "keybox_109",
        .text = "/TXT_EXP_CAMERA_DROP/Drops a camera from your current location and switches to its viewpoint."
    },
    {
        .object_name = "keybox_110",
        .text = 
    "/TXT_EXP_CAMERA_ROTATE/While held down, allows directional controls to move camera instead of craf"
    "t."
    },
    {
        .object_name = "keybox_111",
        .text = "/TXT_EXP_CAMERA_FRONT/Switches camera to look toward the front of the craft."
    },
    {
        .object_name = "keybox_112",
        .text = "/TXT_EXP_CAMERA_BACK/Switches camera to look toward the back of the craft."
    },
    {
        .object_name = "keybox_113",
        .text = "/TXT_EXP_CAMERA_LEFT/Switches camera to look toward the left of the craft."
    },
    {
        .object_name = "keybox_114",
        .text = "/TXT_EXP_CAMERA_RIGHT/Switches camera to look toward the right of the craft."
    },
    {
        .object_name = "keybox_201",
        .text = "/TXT_EXP_PAUSEGAME/Pauses the mission and brings up the in-game pause-menu."
    },
    {.object_name = "keybox_202", .text = "/TXT_EXP_CAMERA_1/Switches to camera view 1."},
    {.object_name = "keybox_203", .text = "/TXT_EXP_CAMERA_2/Switches to camera view 2."},
    {.object_name = "keybox_204", .text = "/TXT_EXP_CAMERA_3/Switches to camera view 3."},
    {.object_name = "keybox_205", .text = "/TXT_EXP_CAMERA_4/Switches to camera view 4."},
    {.object_name = "keybox_206", .text = "/TXT_EXP_CAMERA_5/Switches to camera view 5."},
    {.object_name = "keybox_207", .text = "/TXT_EXP_CAMERA_6/Switches to camera view 6."},
    {
        .object_name = "keybox_208",
        .text = "/TXT_EXP_SNAPSHOT/Saves screen snapshot to the folder in which you installed Rogue Squadron."
    },
    {.object_name = "keybox_209", .text = "/TXT_EXP_TOGGLE_JOYSTICK/Toggles in-game joystick control on or off."},
    {.object_name = "keybox_210", .text = "/TXT_EXP_TOGGLE_MOUSE/Toggles in-game mouse control on or off."},
    {.object_name = "keybox_211", .text = "/TXT_EXP_TOGGLE_PIT_CAM/Switches between cockpit and exterior views."},
    {.object_name = "keybox_212", .text = "/TXT_EXP_PLACEHOLDER/Who loves ya baby?"},
    {.object_name = "keybox_213", .text = "/TXT_EXP_PLACEHOLDER/Who loves ya baby?"},
    {.object_name = "keybox_214", .text = "/TXT_EXP_PLACEHOLDER/Who loves ya baby?"},
    {.object_name = "mousebox_1", .text = "/TXT_EXP_WEAPON_PRIMARY/Fires your primary weapon."},
    {.object_name = "mousebox_2", .text = "/TXT_EXP_WEAPON_SECONDARY/Fires your secondary weapon."},
    {
        .object_name = "mousebox_3",
        .text = "/TXT_EXP_WEAPON_LINK/Switches primary weapon firing-rate and configuration (except on Speeder)."
    },
    {.object_name = "mousebox_4", .text = "/TXT_EXP_THRUST/Increases craft speed."},
    {.object_name = "mousebox_5", .text = "/TXT_EXP_BRAKE/Decreases craft speed."},
    {
        .object_name = "mousebox_6",
        .text = "/TXT_EXP_BRAKE_LEFT/Decreases speed and left-turn radius (Speeder only)."
    },
    {
        .object_name = "mousebox_7",
        .text = "/TXT_EXP_BRAKE_RIGHT/Decreases speed and right-turn radius (Speeder only)."
    },
    {
        .object_name = "mousebox_8",
        .text = "/TXT_EXP_ROLL/While held down, allows left/right controls to roll craft instead of turning it."
    },
    {.object_name = "mousebox_9", .text = "/TXT_EXP_CAMERA_CYCLE/Cycles to next camera view."},
    {
        .object_name = "mousebox_10",
        .text = "/TXT_EXP_CAMERA_DROP/Drops a camera from your current location and switches to its viewpoint."
    },
    {
        .object_name = "mousebox_11",
        .text = 
    "/TXT_EXP_CAMERA_ROTATE/While held down, allows directional controls to move camera instead of craf"
    "t."
    },
    {
        .object_name = "mousebox_12",
        .text = "/TXT_EXP_CAMERA_FRONT/Switches camera to look toward the front of the craft."
    },
    {
        .object_name = "mousebox_13",
        .text = "/TXT_EXP_CAMERA_BACK/Switches camera to look toward the back of the craft."
    },
    {
        .object_name = "mousebox_14",
        .text = "/TXT_EXP_CAMERA_LEFT/Switches camera to look toward the left of the craft."
    },
    {
        .object_name = "mousebox_15",
        .text = "/TXT_EXP_CAMERA_RIGHT/Switches camera to look toward the right of the craft."
    },
    {
        .object_name = "mousebox_16",
        .text = "/TXT_EXP_SPECIAL_ACTION/Activates craft's special feature (X, V, and Y-wing only)."
    },
    {
        .object_name = "mousebox_17",
        .text = "/TXT_EXP_MOUSE_AXIS_PITCH/The mouse axis used to control the craft's up/down movement."
    },
    {
        .object_name = "mousebox_18",
        .text = "/TXT_EXP_MOUSE_AXIS_TURN/The mouse axis used to control the craft's left/right movement."
    },
    {
        .object_name = "mousebox_19",
        .text = "/TXT_EXP_MOUSE_AXIS_THROTTLE/The mouse axis used to increase/decrease the craft's speed."
    },
    {
        .object_name = "mousebox_20",
        .text = "/TXT_EXP_MOUSEAXIS_CAMERA_PAN/The mouse axes used to control camera movement."
    },
    {.object_name = "mousebox_24", .text = "/TXT_EXP_MOUSE_FLIP_X/Reverses the direction of the mouse's X-axis."},
    {.object_name = "mousebox_26", .text = "/TXT_EXP_MOUSE_FLIP_Y/Reverses the direction of the mouse's Y-axis."},
    {.object_name = "mousebox_27", .text = "/TXT_EXP_MOUSE_FLIP_Z/Reverses the direction of the mouse's Z-axis."},
    {.object_name = "sensitivity_less", .text = "/TXT_EXP_ALL_SLIDERS_LESS/Move slider to the left."},
    {.object_name = "sensitivity_more", .text = "/TXT_EXP_ALL_SLIDERS_MORE/Move slider to the right."},
    {
        .object_name = "sensitivity_dark",
        .text = "/TXT_EXP_MOUSE_SENSITIVITY/Slider adjusts mouse sensitivity on all axes."
    },
    {.object_name = "joybox_1", .text = "/TXT_EXP_WEAPON_PRIMARY/Fires your primary weapon."},
    {.object_name = "joybox_2", .text = "/TXT_EXP_WEAPON_SECONDARY/Fires your secondary weapon."},
    {
        .object_name = "joybox_3",
        .text = "/TXT_EXP_WEAPON_LINK/Switches primary weapon firing-rate and configuration (except on Speeder)."
    },
    {.object_name = "joybox_4", .text = "/TXT_EXP_THRUST/Increases craft speed."},
    {.object_name = "joybox_5", .text = "/TXT_EXP_BRAKE/Decreases craft speed."},
    {.object_name = "joybox_6", .text = "/TXT_EXP_BRAKE_LEFT/Decreases speed and left-turn radius (Speeder only)."},
    {
        .object_name = "joybox_7",
        .text = "/TXT_EXP_BRAKE_RIGHT/Decreases speed and right-turn radius (Speeder only)."
    },
    {
        .object_name = "joybox_8",
        .text = "/TXT_EXP_ROLL/While held down, allows left/right controls to roll craft instead of turning it."
    },
    {.object_name = "joybox_9", .text = "/TXT_EXP_CAMERA_CYCLE/Cycles to next camera view."},
    {
        .object_name = "joybox_10",
        .text = "/TXT_EXP_CAMERA_DROP/Drops a camera from your current location and switches to its viewpoint."
    },
    {
        .object_name = "joybox_11",
        .text = 
    "/TXT_EXP_CAMERA_ROTATE/While held down, allows directional controls to move camera instead of craf"
    "t."
    },
    {
        .object_name = "joybox_12",
        .text = "/TXT_EXP_CAMERA_FRONT/Switches camera to look toward the front of the craft."
    },
    {
        .object_name = "joybox_13",
        .text = "/TXT_EXP_CAMERA_BACK/Switches camera to look toward the back of the craft."
    },
    {
        .object_name = "joybox_14",
        .text = "/TXT_EXP_CAMERA_LEFT/Switches camera to look toward the left of the craft."
    },
    {
        .object_name = "joybox_15",
        .text = "/TXT_EXP_CAMERA_RIGHT/Switches camera to look toward the right of the craft."
    },
    {
        .object_name = "joybox_16",
        .text = "/TXT_EXP_SPECIAL_ACTION/Activates craft's special feature (X, V, and Y-wing only)."
    },
    {
        .object_name = "joybox_17",
        .text = "/TXT_EXP_JOY_AXIS_PITCH/The joystick axis used to control the craft's up/down movement."
    },
    {
        .object_name = "joybox_18",
        .text = "/TXT_EXP_JOY_AXIS_TURN/The joystick axis used to control the craft's left/right movement."
    },
    {
        .object_name = "joybox_19",
        .text = "/TXT_EXP_JOY_AXIS_THROTTLE/The joystick axis used to increase/decrease the craft's speed."
    },
    {
        .object_name = "joybox_20",
        .text = "/TXT_EXP_JOY_AXIS_CAMERA_PAN/The joystick axes used to control camera movement."
    },
    {.object_name = "joybox_21", .text = "/TXT_EXP_JOY_FLIP_X/Reverses the direction of the joystick's X-axis."},
    {.object_name = "joybox_22", .text = "/TXT_EXP_JOY_FORCE_FEEDBACK/Turns joystick force-feedback on or off."},
    {.object_name = "joybox_23", .text = "/TXT_EXP_JOY_FLIP_Y/Reverses the direction of the joystick's Y-axis."},
    {.object_name = "joybox_24", .text = "/TXT_EXP_JOY_FLIP_Z/Reverses the direction of the joystick's Z-axis."}
};
int ExplanationLineEnabled = 1;
LecShare_ModuleInterface game_lecmodule_interface = {
    .Register = game_module_initialize,
    .Unregister = game_module_terminate,
    .Startup = game_module_startup,
    .Shutdown = game_module_shutdown
};
game_services game_interface = {
    .StartGame = game_start_game,
    .PauseGame = game_pause_game,
    .GetSavedGames = game_get_saved_games,
    .SetSavedGame = game_set_saved_game,
    .GetHighScores = game_get_high_scores,
    .SetHighScore = game_set_high_score,
    .GetGameData = game_get_game_data,
    .SetGameData = game_set_game_data,
    .ApplicationRun = ApplicationRun,
    .QuitGame = game_quit_game,
    .UpdateExplanationLine = UpdateExplanationLine
};
LecShare_ServiceTable *game_lecshare;
char *game_module_config;
char LastExplanationObject[100];
char ExplanationOffName[1];
char ExplanationNullName[1];
char ExplanationEmptyText[1];
