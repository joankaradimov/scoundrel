#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* controller.c: the player's controls in a level. Once a frame controller_Update turns the state of
   joystick, mouse and keyboard into the axes in axis_values and into how long each control has been held;
   the game asks for a control by its function (KEYFN_, AXISFN_) and not by its button, which key_bindings
   and axis_map give for each device. A locked control counts as down only in the frame in which it is
   pressed. The attract mode's demos are played here too: a demo is a recording of joystick frames that
   stands in for the joystick, and the player's options, volumes and control set are kept aside meanwhile. */

#ifndef MAX_PLAYERS
#define MAX_PLAYERS 1
#endif
#ifndef MAX_CONTROL_SETS
#define MAX_CONTROL_SETS 4
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* game_state.Volumes */
#ifndef MUSIC_VOLUME
#define MUSIC_VOLUME 0
#endif
#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif

/* game_state.Flags */
#ifndef GAME_FLAG_NO_SUBTITLES
#define GAME_FLAG_NO_SUBTITLES 0x10
#endif
#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_RECORD_DEMO
#define GAME_FLAG_RECORD_DEMO 0x40 /* a level starts as for a demo, but the player steers: most likely to record one; nothing sets it */
#endif

/* game_state.Options */
#ifndef DEFAULT_OPTIONS
#define DEFAULT_OPTIONS 0x337
#endif
#ifndef OPTION_IMMORTAL_CROSSHAIR
#define OPTION_IMMORTAL_CROSSHAIR 0x100
#endif

/* game_loop_pending: the bit of request 0, which GameLoop_BeginExit handles */
#ifndef GAME_LOOP_REQUEST_EXIT
#define GAME_LOOP_REQUEST_EXIT 0x1
#endif

/* game_progress.outcome */
#ifndef OUTCOME_DEMO_ENDED
#define OUTCOME_DEMO_ENDED 4
#endif
#ifndef OUTCOME_DEMO_INTERRUPTED
#define OUTCOME_DEMO_INTERRUPTED 5
#endif

/* A demo holds DEMO_FRAMES frames; the exit is asked for at DEMO_EXIT_FRAME. */
#ifndef DEMO_FRAMES
#define DEMO_FRAMES 900
#endif
#ifndef DEMO_EXIT_FRAME
#define DEMO_EXIT_FRAME 840
#endif

/* The entries of a device's miscellaneous settings */
#ifndef MISC_ENABLED
#define MISC_ENABLED 0
#endif
#ifndef MISC_X_FLIP
#define MISC_X_FLIP 1
#endif
#ifndef MISC_Y_FLIP
#define MISC_Y_FLIP 2
#endif
#ifndef MISC_Z_FLIP
#define MISC_Z_FLIP 3
#endif
#ifndef MISC_SENSITIVITY
#define MISC_SENSITIVITY 4
#endif

#ifndef CONTROLLER_FILE
#define CONTROLLER_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c"
#endif

/* current_game.Cheats[0]: pitch is made half as strong again and not limited, turning weaker */
#ifndef CHEAT_STRONG_PITCH
#define CHEAT_STRONG_PITCH 0x80000000
#endif

/* what axis_map holds: 0 for no axis, else one of these (the mouse has the first three) */
#ifndef CONTROLLER_AXIS_X
#define CONTROLLER_AXIS_X 1
#endif
#ifndef CONTROLLER_AXIS_Y
#define CONTROLLER_AXIS_Y 2
#endif
#ifndef CONTROLLER_AXIS_Z
#define CONTROLLER_AXIS_Z 3
#endif
#ifndef CONTROLLER_AXIS_XROT
#define CONTROLLER_AXIS_XROT 4
#endif
#ifndef CONTROLLER_AXIS_YROT
#define CONTROLLER_AXIS_YROT 5
#endif
#ifndef CONTROLLER_AXIS_ZROT
#define CONTROLLER_AXIS_ZROT 6
#endif
#ifndef CONTROLLER_AXIS_POV
#define CONTROLLER_AXIS_POV 7
#endif

/* an axis's bit in gsys_joyinfo.axes */
#ifndef AXIS_BIT
#define AXIS_BIT(axis) (1 << ((axis) - 1))
#endif

/* the button bits the directions of a POV hat are given */
#ifndef CONTROLLER_POV_UP
#define CONTROLLER_POV_UP 0x1000
#endif
#ifndef CONTROLLER_POV_RIGHT
#define CONTROLLER_POV_RIGHT 0x2000
#endif
#ifndef CONTROLLER_POV_DOWN
#define CONTROLLER_POV_DOWN 0x4000
#endif
#ifndef CONTROLLER_POV_LEFT
#define CONTROLLER_POV_LEFT 0x8000
#endif

/* gsys_joystate.pov of a hat that is not pushed; any other value is an angle in tenths of a degree */
#ifndef POV_CENTERED
#define POV_CENTERED 0xffff
#endif

/* pairs of controls in exclusive_keyfns */
#ifndef NUM_EXCLUSIVE_PAIRS
#define NUM_EXCLUSIVE_PAIRS 16
#endif

/* pairs bound to one button from which on a press of one is punished */
#ifndef BINDING_CONFLICT_LIMIT
#define BINDING_CONFLICT_LIMIT 10
#endif

/* keyboard rows of key_bindings, from KEYBOARD_1 on */
#ifndef NUM_KEYBOARD_ROWS
#define NUM_KEYBOARD_ROWS 3
#endif

/* seconds an accumulated mouse axis takes to fall back to the center */
#ifndef MOUSE_DECAY_TIME
#define MOUSE_DECAY_TIME 1.5
#endif

#ifndef AXIS_DEAD_ZONE
#define AXIS_DEAD_ZONE 0.015f
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef CLAMP
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))
#endif
#ifndef IN_RANGE
#define IN_RANGE(v, lo, hi) ((v) >= (lo) ? (v) <= (hi) : false)
#endif
#ifndef OPTION_CRAFT_ROLLS
#define OPTION_CRAFT_ROLLS 0x2000000 /* current_game.Options: craft_InitVars sets it for all but the V-wing and the speeder */
#endif

/* Before a level: where a demo is to play (or GAME_FLAG_RECORD_DEMO is set), keeps the game flags for
   controller_RestoreDemoSettings, sets GAME_FLAG_HIGH_RES and has the HUD and the object packages take their
   variant 1. Does nothing otherwise. */
void __cdecl controller_SetupDemoMode(void)
{
    if ((current_game.Flags & GAME_FLAG_DEMO) != 0 || (current_game.Flags & GAME_FLAG_RECORD_DEMO) != 0) {
        demo_saved_mode = current_game.Flags;
        current_game.Flags |= GAME_FLAG_HIGH_RES;
        hud_variant = (current_game.Flags & GAME_FLAG_HIGH_RES) != 0;
        opkg_variant = (current_game.Flags & GAME_FLAG_HIGH_RES) != 0;
    }
}

/* After a demo: puts back the options and volumes controller_InitDemo kept, the flags
   controller_SetupDemoMode kept and the control set controller_InitLevel kept, and applies the volumes. */
void __cdecl controller_RestoreDemoSettings(void)
{
    current_game.Options[0] = demo_saved_options;
    current_game.Flags = demo_saved_mode;
    current_game.ControlSet = demo_saved_control_set;
    current_game.Volumes[MUSIC_VOLUME] = demo_saved_volumes[MUSIC_VOLUME];
    current_game.Volumes[EFFECTS_VOLUME] = demo_saved_volumes[EFFECTS_VOLUME];
    current_game.Volumes[VOICE_VOLUME] = demo_saved_volumes[VOICE_VOLUME];
    load_save_ApplyAudioSettings();
}

/* Loads the recorded input of demo, an index into demo_names, and starts it: controller_InitDemo, then the
   demo flag, which has controller_Update play it. */
void __cdecl controller_LoadDemo(int demo)
{
    char file_name[32];

    sprintf(file_name, "demo/%s_DEM", demo_names[demo]);
    current_demo_data = data_LoadResource(file_name);
    if (current_demo_data == NULL) {
        _assert("current_demo_data != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 493);
    }
    controller_InitDemo();
    current_game.Flags |= GAME_FLAG_DEMO;
}

/* Prepares for current_demo_data: keeps the options and volumes for controller_RestoreDemoSettings, sets
   the options (option 0x2000000 stays as it was), flags and full volumes a demo plays with, seeds rand
   with 1, goes to the first frame and makes that one a frame of 1/30 second without input. The flags are
   not kept here: controller_SetupDemoMode has done it. */
void __cdecl controller_InitDemo(void)
{
    demo_saved_options = current_game.Options[0];
    demo_saved_volumes[MUSIC_VOLUME] = current_game.Volumes[MUSIC_VOLUME];
    demo_saved_volumes[EFFECTS_VOLUME] = current_game.Volumes[EFFECTS_VOLUME];
    demo_saved_volumes[VOICE_VOLUME] = current_game.Volumes[VOICE_VOLUME];

    current_game.Options[0] = DEFAULT_OPTIONS;
    current_game.Options[0] &= ~OPTION_IMMORTAL_CROSSHAIR;
    if ((demo_saved_options & 0x2000000) != 0) {
        current_game.Options[0] |= OPTION_CRAFT_ROLLS;
    }
    current_game.Flags = GAME_FLAG_NO_SUBTITLES;
    current_game.Flags |= GAME_FLAG_HIGH_RES;
    current_game.Volumes[MUSIC_VOLUME] = MAX_VOLUME;
    current_game.Volumes[EFFECTS_VOLUME] = MAX_VOLUME;
    current_game.Volumes[VOICE_VOLUME] = MAX_VOLUME;
    load_save_ApplyAudioSettings();

    srand(1);
    demo_frame_index = 0;
    joystick_state[0].x = 0;
    joystick_state[0].y = 0;
    joystick_state[0].buttons = 0;
    current_demo_data->x = 0;
    current_demo_data->y = 0;
    current_demo_data->buttons = 0;
    current_demo_data->dt = 1.0f / 30.0f;
}

/* Puts the next of a demo's frames into joystick_state[joystick], as a valid joystick with only the x and
   y axes and buttons in use; no input past the last frame. First it asks the game loop to exit when the
   demo reaches frame 840 or the state it finds there is a valid joystick's with a button down. The outcome
   is then "interrupted" where a joystick button, a mouse button or a key is down, else "ended". */
void __cdecl controller_PlayDemoFrame(int joystick, demo_frame *frames)
{
    if (demo_frame_index == DEMO_EXIT_FRAME ||
        (joystick_state[joystick].buttons != 0 && joystick_state[joystick].valid == true)) {
        game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
        if (joystick_state[joystick].buttons != 0 || mouse_state.buttons != 0 || keyboard_state.count != 0) {
            current_progress.outcome = OUTCOME_DEMO_INTERRUPTED;
        } else {
            current_progress.outcome = OUTCOME_DEMO_ENDED;
        }
    }

    if (demo_frame_index < DEMO_FRAMES) {
        joystick_state[joystick].x = frames[demo_frame_index].x;
        joystick_state[joystick].y = frames[demo_frame_index].y;
        joystick_state[joystick].buttons = frames[demo_frame_index].buttons;
        demo_frame_index++;
    } else {
        joystick_state[joystick].x = 0;
        joystick_state[joystick].y = 0;
        joystick_state[joystick].buttons = 0;
    }
    joystick_state[joystick].valid = true;
    joystick_state[joystick].z = 0;
    joystick_state[joystick].rx = 0;
    joystick_state[joystick].ry = 0;
    joystick_state[joystick].rz = 0;
    joystick_state[joystick].pov[0] = POV_CENTERED;
    joystick_state[joystick].axes = 0x3;
}

/* Returns the recorded time of the demo frame to be played next, in seconds, or dt when none is left. */
float __cdecl controller_GetDemoFrameTime(float dt)
{
    if (demo_frame_index < DEMO_FRAMES) {
        return current_demo_data[demo_frame_index].dt;
    }
    return dt;
}

/* Clears a device's input: its state and previous state, where a locked button counts as held before (for
   KEYBOARD_1 the keys bound in that row), then its effect times, axis values and hold times. A device
   from KEYBOARD_2 on would write past axis_effect_time and axis_values. */
void __cdecl controller_ResetDevice(control_device device)
{
    int i;

    switch (device) {
    case JOYSTICK:
        joystick_state[current_joystick].x = 0;
        joystick_state[current_joystick].y = 0;
        joystick_state[current_joystick].z = 0;
        joystick_state[current_joystick].rx = 0;
        joystick_state[current_joystick].ry = 0;
        joystick_state[current_joystick].rz = 0;
        joystick_state[current_joystick].buttons = 0;
        prev_joystick_state[device].buttons = locked_buttons[device];
        prev_joystick_state[device].x = 0;
        prev_joystick_state[device].y = 0;
        prev_joystick_state[device].z = 0;
        prev_joystick_state[device].rx = 0;
        prev_joystick_state[device].ry = 0;
        prev_joystick_state[device].rz = 0;
        break;
    case MOUSE:
        mouse_state.dx = 0;
        mouse_state.dy = 0;
        mouse_state.dz = 0;
        mouse_state.buttons = 0;
        prev_mouse_state.buttons = (uchar)locked_buttons[device];
        prev_mouse_state.dx = 0;
        prev_mouse_state.dy = 0;
        prev_mouse_state.dz = 0;
        break;
    case KEYBOARD_1:
        for (i = 0; i < KEYFN_MAX; i++) {
            keyboard_state.keys[key_bindings[KEYBOARD_1][i]] = 0;
            prev_keys[key_bindings[KEYBOARD_1][i]] = 0;
        }
        break;
    }

    axis_effect_time[device][2] = 0.0f;
    axis_effect_time[device][3] = 0.0f;
    axis_effect_time[device][4] = 0.0f;
    axis_effect_time[device][5] = 0.0f;
    for (i = 0; i < AXISFN_MAX; i++) {
        axis_values[device][i] = 0.0f;
    }
    for (i = 0; i < KEYFN_MAX; i++) {
        hold_times[device][i] = 0.0f;
    }
    axis_effect_time[device][0] = 0.0f;
    axis_effect_time[device][1] = 0.0f;
}

/* Binds the functions to the buttons of one of the built-in control sets, 0 to 3. Nothing calls it.
   note: player also serves as the device whose row of key_bindings is written and whose input is reset;
   player 0 is the joystick's. */
void __cdecl controller_SetControlSet(int player, int set)
{
    ushort *bindings;
    int fn;

    if (player < 0) {
        _assert("0 <= player", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 744);
    }
    if (set < 0) {
        _assert("0 <= set", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 746);
    }
    if (set >= MAX_CONTROL_SETS) {
        _assert("set < MAX_CONTROL_SETS", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 747);
    }
    locked_buttons[player] = 0;
    controller_ResetDevice(player);
    bindings = control_sets[set];
    for (fn = 0; fn < KEYFN_MAX; fn++) {
        key_bindings[player][fn] = bindings[fn];
    }
}

/* Installs the control settings: resets the joystick, the mouse and the first keyboard row, unlocks the
   buttons of joystick and mouse (the keys' locks, locked_keys, stay as they are) and copies the bindings
   of the five devices (KEYFN_MAX each), the axes of joystick and mouse
   (AXISFN_MAX each) and their miscellaneous settings: enabled, the flip of x, y and z, and for the mouse
   the sensitivity, which all three axes share. player has to be 0 and is not used otherwise. */
void __cdecl controller_SetControls(int player, ushort *joystick_keys, ushort *mouse_keys, ushort *keyboard1_keys,
                                    ushort *keyboard2_keys, ushort *keyboard3_keys, ushort *joystick_axis_map,
                                    ushort *mouse_axis_map, ushort *joystick_misc, ushort *mouse_misc)
{
    int i;

    if (player < 0) {
        _assert("0 <= player", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 785);
    }
    if (player >= MAX_PLAYERS) {
        _assert("player < MAX_PLAYERS", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\controller.c", 786);
    }
    for (i = JOYSTICK; i <= KEYBOARD_1; i++) {
        locked_buttons[i] = 0;
        controller_ResetDevice(i);
    }
    for (i = 0; i < KEYFN_MAX; i++) {
        key_bindings[JOYSTICK][i] = joystick_keys[i];
        key_bindings[MOUSE][i] = mouse_keys[i];
        key_bindings[KEYBOARD_1][i] = keyboard1_keys[i];
        key_bindings[KEYBOARD_2][i] = keyboard2_keys[i];
        key_bindings[KEYBOARD_3][i] = keyboard3_keys[i];
    }
    for (i = 0; i < AXISFN_MAX; i++) {
        axis_map[JOYSTICK][i] = joystick_axis_map[i];
        axis_map[MOUSE][i] = mouse_axis_map[i];
    }
    joystick_enabled = (bool)joystick_misc[MISC_ENABLED];
    joystick_flip[0] = (bool)joystick_misc[MISC_X_FLIP];
    joystick_flip[1] = (bool)joystick_misc[MISC_Y_FLIP];
    joystick_flip[2] = (bool)joystick_misc[MISC_Z_FLIP];
    mouse_enabled = (bool)mouse_misc[MISC_ENABLED];
    mouse_flip[0] = (bool)mouse_misc[MISC_X_FLIP];
    mouse_flip[1] = (bool)mouse_misc[MISC_Y_FLIP];
    mouse_flip[2] = (bool)mouse_misc[MISC_Z_FLIP];
    mouse_sensitivity[2] = mouse_misc[MISC_SENSITIVITY];
    mouse_sensitivity[0] = mouse_sensitivity[2];
    mouse_sensitivity[1] = mouse_sensitivity[0];
}

/* At a level's start: where a demo is to play (or GAME_FLAG_RECORD_DEMO is set), keeps the control set for
   controller_RestoreDemoSettings and takes set 0; then sets each player's field_0x294 to 0 and field_0x298
   to 30. */
void __cdecl controller_InitLevel(void)
{
    int player;

    if ((current_game.Flags & GAME_FLAG_DEMO) != 0 || (current_game.Flags & GAME_FLAG_RECORD_DEMO) != 0) {
        demo_saved_control_set = current_game.ControlSet;
        current_game.ControlSet = 0;
    }
    for (player = 0; player < MAX_PLAYERS; player++) {
        players[player].craft.field_0x294 = 0;
        players[player].craft.field_0x298 = 30;
    }
}

/* Turns the input gsys read this frame into the values the game asks for: axis_values[JOYSTICK],
   which ends as the sum of joystick, mouse and keyboard, limited to -1..1 (turn and pitch not with
   CHEAT_STRONG_PITCH) and 0 near the center, and hold_times. In demo mode the next demo
   frame stands in for the joystick, and mouse and keyboard are off for the call. A device that is
   disabled or gave no valid state is reset. Buttons and keys that are locked are taken out of the
   device's state while they were already down in the previous frame. dt is the frame's length in
   seconds. */
void __cdecl controller_Update(float dt)
{
    bool saved_joystick_enabled;
    bool saved_mouse_enabled;
    bool saved_keyboard_enabled;
    control_device device;
    ushort buttons;
    ushort held;
    ushort unlocked;
    int i;

    if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
        saved_joystick_enabled = joystick_enabled;
        saved_mouse_enabled = mouse_enabled;
        saved_keyboard_enabled = keyboard_enabled;
        joystick_enabled = true;
        mouse_enabled = false;
        keyboard_enabled = false;
        controller_PlayDemoFrame(current_joystick, current_demo_data);
    }

    device = JOYSTICK;
    if (joystick_enabled && joystick_state[current_joystick].valid == 1) {
        pc_cifr_ClampAxes(0, -1);

        buttons = (ushort)(joystick_state[current_joystick].buttons | controller_GetPovButtons());
        held = prev_joystick_state[device].buttons & locked_buttons[device];
        unlocked = ~held & buttons;
        joystick_state[current_joystick].buttons = unlocked;
        prev_joystick_state[device].buttons = buttons;

        joystick_state[current_joystick].x =
            (short)(joystick_state[current_joystick].x * (joystick_flip[0] ? -1.0 : 1.0));
        joystick_state[current_joystick].y =
            (short)(joystick_state[current_joystick].y * (joystick_flip[1] ? -1.0 : 1.0));
        joystick_state[current_joystick].z =
            (short)(joystick_state[current_joystick].z * (joystick_flip[2] ? -1.0 : 1.0));

        /* note: joystick 0's axes, whichever joystick is the current one */
        prev_joystick_state[device].x = joystick_state[device].x;
        prev_joystick_state[device].y = joystick_state[device].y;
        prev_joystick_state[device].z = joystick_state[device].z;
        prev_joystick_state[device].rx = joystick_state[device].rx;
        prev_joystick_state[device].ry = joystick_state[device].ry;
        prev_joystick_state[device].rz = joystick_state[device].rz;

        if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
            axis_values[device][AXISFN_TURN] = joystick_state[current_joystick].x / 75.0f;
            axis_values[device][AXISFN_PITCH] = joystick_state[current_joystick].y / 80.0f;
            axis_values[device][AXISFN_ACCEL] = 0.0f;
            axis_values[device][AXISFN_PAN_CAM_VERT] = 0.0f;
            axis_values[device][AXISFN_PAN_CAM_HORIZ] = 0.0f;
        } else {
            axis_values[device][AXISFN_TURN] = controller_GetRawAxis(JOYSTICK, AXISFN_TURN) / 1024.0f;
            axis_values[device][AXISFN_PITCH] = controller_GetRawAxis(JOYSTICK, AXISFN_PITCH) / 1024.0f;
            axis_values[device][AXISFN_ACCEL] = controller_GetRawAxis(device, AXISFN_ACCEL) / 1024.0f;
            axis_values[device][AXISFN_PAN_CAM_VERT] =
                controller_GetRawAxis(device, AXISFN_PAN_CAM_VERT) / 1024.0f;
            axis_values[device][AXISFN_PAN_CAM_HORIZ] =
                controller_GetRawAxis(device, AXISFN_PAN_CAM_HORIZ) / 1024.0f;
        }

        if (axis_effect_time[device][0] > 0.0f)
            axis_effect_time[device][0] -= dt;
        if (axis_effect_time[device][1] > 0.0f)
            axis_effect_time[device][1] -= dt;
        if ((input_info.joy[current_joystick].axes & AXIS_BIT(CONTROLLER_AXIS_Z)) != 0 &&
            axis_effect_time[device][2] > 0.0f)
            axis_effect_time[device][2] -= dt;
        if ((input_info.joy[current_joystick].axes & AXIS_BIT(CONTROLLER_AXIS_XROT)) != 0 &&
            axis_effect_time[device][3] > 0.0f)
            axis_effect_time[device][3] -= dt;
        if ((input_info.joy[current_joystick].axes & AXIS_BIT(CONTROLLER_AXIS_YROT)) != 0 &&
            axis_effect_time[device][4] > 0.0f)
            axis_effect_time[device][4] -= dt;
        if ((input_info.joy[current_joystick].axes & AXIS_BIT(CONTROLLER_AXIS_ZROT)) != 0 &&
            axis_effect_time[device][5] > 0.0f)
            axis_effect_time[device][5] -= dt;

        /* note: indexed by the button's bit, of which there are 16, not by KEYFN; the shift goes past
           bit 31 for the last two */
        for (i = 0; i < KEYFN_MAX; i++) {
            if ((buttons & (1 << i)) != 0)
                hold_times[device][i] += dt;
            else
                hold_times[device][i] = 0.0f;
        }
    } else {
        controller_ResetDevice(device);
    }

    device = MOUSE;
    if (mouse_enabled && mouse_state.valid == 1) {
        float mouse_values[3];
        short axis;

        buttons = mouse_state.buttons;
        held = prev_mouse_state.buttons & locked_buttons[device];
        unlocked = ~held & buttons;
        mouse_state.buttons = (uchar)unlocked;
        prev_mouse_state.buttons = (uchar)buttons;

        if (mouse_state.dx != 0)
            mouse_axes[0] += mouse_state.dx;
        if (mouse_state.dy != 0)
            mouse_axes[1] += mouse_state.dy;
        if (mouse_state.dz != 0)
            mouse_axes[2] += mouse_state.dz;

        for (i = 0; i < 3; i++) {
            float offset = 0.0f;

            mouse_axes[i] = CLAMP(mouse_axes[i] + offset, -mouse_sensitivity[i], mouse_sensitivity[i]);
            mouse_values[i] = (float)(mouse_axes[i] * (mouse_flip[i] ? -1.0 : 1.0) / mouse_sensitivity[i]);
        }

        axis = axis_map[MOUSE][AXISFN_TURN] - 1;
        if (axis >= 0)
            axis_values[device][AXISFN_TURN] = mouse_values[axis];
        axis = axis_map[MOUSE][AXISFN_PITCH] - 1;
        if (axis >= 0)
            axis_values[device][AXISFN_PITCH] = mouse_values[axis];
        axis = axis_map[MOUSE][AXISFN_ACCEL] - 1;
        if (axis >= 0)
            axis_values[device][AXISFN_ACCEL] = mouse_values[axis];
        axis = axis_map[MOUSE][AXISFN_PAN_CAM_VERT] - 1;
        if (axis >= 0)
            axis_values[device][AXISFN_PAN_CAM_VERT] = mouse_values[axis];
        axis = axis_map[MOUSE][AXISFN_PAN_CAM_HORIZ] - 1;
        if (axis >= 0)
            axis_values[device][AXISFN_PAN_CAM_HORIZ] = mouse_values[axis];

        controller_DecayMouseAxis(dt, (short)mouse_state.dx, &mouse_axes[0], &mouse_axis_timers[0]);
        controller_DecayMouseAxis(dt, (short)mouse_state.dy, &mouse_axes[1], &mouse_axis_timers[1]);
        controller_DecayMouseAxis(dt, (short)mouse_state.dz, &mouse_axes[2], &mouse_axis_timers[2]);

        if (axis_effect_time[device][0] > 0.0f)
            axis_effect_time[device][0] -= dt;
        if (axis_effect_time[device][1] > 0.0f)
            axis_effect_time[device][1] -= dt;
        if (axis_effect_time[device][2] > 0.0f)
            axis_effect_time[device][2] -= dt;

        for (i = 0; i < KEYFN_MAX; i++) {
            if ((buttons & (1 << i)) != 0)
                hold_times[device][i] += dt;
            else
                hold_times[device][i] = 0.0f;
        }
    } else {
        controller_ResetDevice(device);
        mouse_axes[0] = mouse_axes[1] = mouse_axes[2] = 0.0f;
    }

    device = KEYBOARD_1;
    if (keyboard_enabled && keyboard_state.valid == 1) {
        int yaw_right = 0;
        int yaw_left = 0;
        int pitch_up = 0;
        int pitch_down = 0;
        float previous;
        float target;
        int new_sign;
        int previous_sign;
        int target_sign;
        int row;

        /* note: only the first keyboard row is freed of locked keys */
        for (i = 0; i < KEYFN_MAX; i++) {
            uchar key = keyboard_state.keys[key_bindings[device][i]];
            uchar locked = prev_keys[key_bindings[device][i]] & locked_keys[i];
            uchar down = !locked && key;

            keyboard_state.keys[key_bindings[device][i]] = down;
            prev_keys[key_bindings[device][i]] = key;
        }

        /* turn: runs towards -1, 0 or 1, and through 0 at once when the direction changes */
        previous = keyboard_turn;
        target = 0.0f;
        for (i = 0; i < NUM_KEYBOARD_ROWS; i++) {
            yaw_right = yaw_right || keyboard_state.keys[key_bindings[i + KEYBOARD_1][KEYFN_YAW_RIGHT]];
            yaw_left = yaw_left || keyboard_state.keys[key_bindings[i + KEYBOARD_1][KEYFN_YAW_LEFT]];
        }
        target += yaw_right - yaw_left;
        keyboard_turn += dt * 12.0 * (target != keyboard_turn) * (target > keyboard_turn ? 1.0 : -1.0);
        new_sign = keyboard_turn < 0.0f ? -1 : 1;
        previous_sign = previous < 0.0f ? -1 : 1;
        target_sign = target < 0.0f ? -1 : target > 0.0f ? 1 : 0;
        if ((target_sign == 0 && new_sign != previous_sign) ||
            (target_sign != 0 && new_sign != target_sign))
            keyboard_turn = 0.0f;
        else
            keyboard_turn = CLAMP(keyboard_turn, -1.0f, 1.0f);

        /* pitch: the same, a little slower */
        previous = keyboard_pitch;
        target = 0.0f;
        for (i = 0; i < NUM_KEYBOARD_ROWS; i++) {
            pitch_up = pitch_up || keyboard_state.keys[key_bindings[i + KEYBOARD_1][KEYFN_PITCH_UP]];
            pitch_down = pitch_down || keyboard_state.keys[key_bindings[i + KEYBOARD_1][KEYFN_PITCH_DOWN]];
        }
        target += pitch_down - pitch_up;
        keyboard_pitch += dt * 10.0 * (target != keyboard_pitch) * (target > keyboard_pitch ? 1.0 : -1.0);
        new_sign = keyboard_pitch < 0.0f ? -1 : 1;
        previous_sign = previous < 0.0f ? -1 : 1;
        target_sign = target < 0.0f ? -1 : target > 0.0f ? 1 : 0;
        if ((target_sign == 0 && new_sign != previous_sign) ||
            (target_sign != 0 && new_sign != target_sign))
            keyboard_pitch = 0.0f;
        else
            keyboard_pitch = CLAMP(keyboard_pitch, -1.0f, 1.0f);

        axis_values[device][AXISFN_TURN] = keyboard_turn;
        axis_values[device][AXISFN_PITCH] = keyboard_pitch;

        for (row = device; row < CONTROL_MAX; row++) {
            for (i = 0; i < KEYFN_MAX; i++) {
                if (keyboard_state.keys[key_bindings[row][i]] != 0)
                    hold_times[row][i] += dt;
                else
                    hold_times[row][i] = 0.0f;
            }
        }
    } else {
        controller_ResetDevice(device);
        keyboard_turn = keyboard_pitch = 0.0f;
    }

    axis_values[JOYSTICK][AXISFN_TURN] = axis_values[JOYSTICK][AXISFN_TURN] +
                                         axis_values[MOUSE][AXISFN_TURN] +
                                         axis_values[KEYBOARD_1][AXISFN_TURN];
    axis_values[JOYSTICK][AXISFN_PITCH] = axis_values[JOYSTICK][AXISFN_PITCH] +
                                          axis_values[MOUSE][AXISFN_PITCH] +
                                          axis_values[KEYBOARD_1][AXISFN_PITCH];
    axis_values[JOYSTICK][AXISFN_ACCEL] += axis_values[MOUSE][AXISFN_ACCEL];
    axis_values[JOYSTICK][AXISFN_PAN_CAM_HORIZ] += axis_values[MOUSE][AXISFN_PAN_CAM_HORIZ];
    axis_values[JOYSTICK][AXISFN_PAN_CAM_VERT] += axis_values[MOUSE][AXISFN_PAN_CAM_VERT];

    if ((current_game.Cheats[0] & CHEAT_STRONG_PITCH) == 0)
        axis_values[JOYSTICK][AXISFN_TURN] = CLAMP(axis_values[JOYSTICK][AXISFN_TURN], -1.0f, 1.0f);
    else
        /* note: both limits are the same, so this is the value times 0.7, not limited to -1..1 */
        axis_values[JOYSTICK][AXISFN_TURN] = CLAMP(axis_values[JOYSTICK][AXISFN_TURN],
                                                   0.7f * axis_values[JOYSTICK][AXISFN_TURN],
                                                   0.7f * axis_values[JOYSTICK][AXISFN_TURN]);
    if (fabs(axis_values[JOYSTICK][AXISFN_TURN]) < AXIS_DEAD_ZONE)
        axis_values[JOYSTICK][AXISFN_TURN] = 0.0f;

    if ((current_game.Cheats[0] & CHEAT_STRONG_PITCH) == 0)
        axis_values[JOYSTICK][AXISFN_PITCH] = CLAMP(axis_values[JOYSTICK][AXISFN_PITCH], -1.0f, 1.0f);
    else
        axis_values[JOYSTICK][AXISFN_PITCH] *= 1.5f;
    if (fabs(axis_values[JOYSTICK][AXISFN_PITCH]) < AXIS_DEAD_ZONE)
        axis_values[JOYSTICK][AXISFN_PITCH] = 0.0f;

    axis_values[JOYSTICK][AXISFN_ACCEL] = CLAMP(axis_values[JOYSTICK][AXISFN_ACCEL], -1.0f, 1.0f);
    if (fabs(axis_values[JOYSTICK][AXISFN_ACCEL]) < AXIS_DEAD_ZONE)
        axis_values[JOYSTICK][AXISFN_ACCEL] = 0.0f;

    axis_values[JOYSTICK][AXISFN_PAN_CAM_HORIZ] =
        CLAMP(axis_values[JOYSTICK][AXISFN_PAN_CAM_HORIZ], -1.0f, 1.0f);
    if (fabs(axis_values[JOYSTICK][AXISFN_PAN_CAM_HORIZ]) < AXIS_DEAD_ZONE)
        axis_values[JOYSTICK][AXISFN_PAN_CAM_HORIZ] = 0.0f;

    axis_values[JOYSTICK][AXISFN_PAN_CAM_VERT] =
        CLAMP(axis_values[JOYSTICK][AXISFN_PAN_CAM_VERT], -1.0f, 1.0f);
    if (fabs(axis_values[JOYSTICK][AXISFN_PAN_CAM_VERT]) < AXIS_DEAD_ZONE)
        axis_values[JOYSTICK][AXISFN_PAN_CAM_VERT] = 0.0f;

    controller_CheckBindings();

    /* the flag is still what it was at the start, where the three were saved */
    if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
        joystick_enabled = saved_joystick_enabled;
        mouse_enabled = saved_mouse_enabled;
        keyboard_enabled = saved_keyboard_enabled;
    }
}

/* Lets one accumulated mouse axis fall back to the center once the mouse rests. A delta other than 0
   sets *timer to 1.5 seconds; without one the timer runs down by dt, or is cleared while the game is
   paused. *axis is then scaled by what the timer was on entry (0 where the pause has just cleared
   it): by 0.75 from 0.9 down to 0.6, by 0.5 down to 0.3, by 0.25 down to 0, and it is cleared below 0.
   Above 0.9 it stays. */
void __cdecl controller_DecayMouseAxis(float dt, short delta, float *axis, float *timer)
{
    float time_left = *timer;

    if (delta != 0) {
        *timer = MOUSE_DECAY_TIME;
    } else if (game_loop_state == GAME_LOOP_PAUSED) {
        time_left = 0.0f;
        *timer = time_left;
    } else if (time_left > 0.0) {
        *timer -= dt;
    }

    if (IN_RANGE(time_left, 0.4 * MOUSE_DECAY_TIME, 0.6 * MOUSE_DECAY_TIME))
        *axis *= 0.75;
    else if (IN_RANGE(time_left, 0.2 * MOUSE_DECAY_TIME, 0.4 * MOUSE_DECAY_TIME))
        *axis *= 0.5;
    else if (IN_RANGE(time_left, 0.0, 0.2 * MOUSE_DECAY_TIME))
        *axis *= 0.25;
    else if (time_left <= 0.0f)
        *axis = 0.0f;
}

/* Returns the index of a button's bit, by which hold_times has the joystick's and the mouse's
   buttons: the lowest one set where the low byte has one, else the highest one set. button must not
   be 0. */
int __cdecl controller_GetButtonIndex(ushort button)
{
    int index;

    if ((button & 0xffff) == 0)
        _assert("(button & 0xffff) != 0", CONTROLLER_FILE, 1420);

    if ((button & 0xff) != 0) {
        index = 0;
        while ((button & 1) == 0) {
            button >>= 1;
            index++;
        }
    } else {
        index = 15;
        while ((button & 0x8000) == 0) {
            button <<= 1;
            index--;
        }
    }
    return index;
}

/* Returns 1 when control fn is down on an enabled device, else 0. A player of 0 or more asks the
   joystick, the mouse and the three keyboard rows, -1 the mouse alone and -2 the keyboard alone. */
int __cdecl controller_IsPressed(int player, keyfn fn)
{
    int row;

    if ((player >= 0 || player == 0) && joystick_enabled &&
        controller_IsJoystickButtonPressed(player, key_bindings[JOYSTICK][fn]))
        return 1;

    if ((player >= 0 || player == -1) && mouse_enabled &&
        (mouse_state.buttons & key_bindings[MOUSE][fn]) != 0)
        return 1;

    if ((player >= 0 || player == -2) && keyboard_enabled) {
        for (row = 0; row < NUM_KEYBOARD_ROWS; row++) {
            if (keyboard_state.keys[key_bindings[row + KEYBOARD_1][fn]] != 0)
                return 1;
        }
    }
    return 0;
}

/* Returns for how many seconds control fn has been held: the longest of its joystick button, its
   mouse button and its keys, on the devices that are enabled; 0 when none is down. A locked key of
   the first keyboard row counts as let go after its first frame, a locked button does not. The
   keyboard is left out for KEYFN_PAUSE. player is not used. */
float __cdecl controller_GetHoldTime(int player, keyfn fn)
{
    float joystick_time = 0.0f;
    float mouse_time = 0.0f;
    float keyboard_time = 0.0f;
    int row;

    if (joystick_enabled && key_bindings[JOYSTICK][fn] != 0)
        joystick_time = hold_times[JOYSTICK][controller_GetButtonIndex(key_bindings[JOYSTICK][fn])];
    if (mouse_enabled && key_bindings[MOUSE][fn] != 0)
        mouse_time = hold_times[MOUSE][controller_GetButtonIndex(key_bindings[MOUSE][fn])];
    if (keyboard_enabled && fn != KEYFN_PAUSE) {
        for (row = 0; row < NUM_KEYBOARD_ROWS; row++) {
            float key_time = hold_times[row + KEYBOARD_1][fn];

            if (key_time > keyboard_time)
                keyboard_time = key_time;
        }
    }
    return MAX(MAX(joystick_time, mouse_time), keyboard_time);
}

/* Sets the hold time of control fn to time seconds on the enabled devices: on the joystick and the
   mouse where fn is bound there, on all three keyboard rows whether it is bound or not, but on none
   of them for KEYFN_PAUSE. player is not used. */
void __cdecl controller_SetHoldTime(int player, keyfn fn, int time)
{
    int row;

    if (joystick_enabled && key_bindings[JOYSTICK][fn] != 0)
        hold_times[JOYSTICK][controller_GetButtonIndex(key_bindings[JOYSTICK][fn])] = (float)time;
    if (mouse_enabled && key_bindings[MOUSE][fn] != 0)
        hold_times[MOUSE][controller_GetButtonIndex(key_bindings[MOUSE][fn])] = (float)time;
    if (keyboard_enabled && fn != KEYFN_PAUSE) {
        for (row = 0; row < NUM_KEYBOARD_ROWS; row++)
            hold_times[row + KEYBOARD_1][fn] = (float)time;
    }
}

/* Locks control fn on the devices that are enabled: while the lock is on, its buttons and its key of
   the first keyboard row count as down only in the frame they go down, not while they are held.
   controller_UnlockButton takes the lock off; controller_SetControls takes it off the joystick's and
   the mouse's buttons too. Always returns 1. player is not used. */
int __cdecl controller_LockButton(int player, keyfn fn)
{
    if (joystick_enabled)
        locked_buttons[JOYSTICK] |= key_bindings[JOYSTICK][fn];
    if (mouse_enabled)
        locked_buttons[MOUSE] |= key_bindings[MOUSE][fn];
    if (keyboard_enabled)
        locked_keys[fn] = 1;
    return 1;
}

/* Takes the lock of controller_LockButton off control fn, on the devices that are enabled. Always
   returns 1. player is not used. */
int __cdecl controller_UnlockButton(int player, keyfn fn)
{
    if (joystick_enabled)
        locked_buttons[JOYSTICK] &= ~key_bindings[JOYSTICK][fn];
    if (mouse_enabled)
        locked_buttons[MOUSE] &= ~key_bindings[MOUSE][fn];
    if (keyboard_enabled)
        locked_keys[fn] = 0;
    return 1;
}

/* Returns where the value of the axis lies that fn is mapped to on the device: a 16-bit member of the
   current joystick's state for JOYSTICK, an int of mouse_state for MOUSE. NULL when the device is
   another one or disabled, or fn has no axis there. */
void *__cdecl controller_GetAxisPointer(control_device device, axisfn fn)
{
    if (joystick_enabled && device == JOYSTICK) {
        switch (axis_map[JOYSTICK][fn]) {
        case CONTROLLER_AXIS_X:
            return &joystick_state[current_joystick].x;
        case CONTROLLER_AXIS_Y:
            return &joystick_state[current_joystick].y;
        case CONTROLLER_AXIS_Z:
            return &joystick_state[current_joystick].z;
        case CONTROLLER_AXIS_XROT:
            return &joystick_state[current_joystick].rx;
        case CONTROLLER_AXIS_YROT:
            return &joystick_state[current_joystick].ry;
        case CONTROLLER_AXIS_ZROT:
            return &joystick_state[current_joystick].rz;
        case CONTROLLER_AXIS_POV:
            return &joystick_state[current_joystick].pov[0];
        }
    }
    if (mouse_enabled && device == MOUSE) {
        switch (axis_map[MOUSE][fn]) {
        case CONTROLLER_AXIS_X:
            return &mouse_state.dx;
        case CONTROLLER_AXIS_Y:
            return &mouse_state.dy;
        case CONTROLLER_AXIS_Z:
            return &mouse_state.dz;
        }
    }
    return NULL;
}

/* Returns the value of the axis fn is mapped to on the device, not scaled: a joystick axis from -1024
   to 1024 (after controller_Update with its limits and flips of x, y and z), the POV hat's angle in
   tenths of a degree (-1 when centered), the mouse's movement in this frame; 0 where
   controller_GetAxisPointer finds none. */
short __cdecl controller_GetRawAxis(control_device device, axisfn fn)
{
    void *axis = controller_GetAxisPointer(device, fn);

    if (axis != NULL) {
        if (device == JOYSTICK) {
            short *joystick_axis = axis;
            return *joystick_axis;
        }
        if (device == MOUSE) {
            int *mouse_axis = axis;
            return (short)*mouse_axis;
        }
    }
    return 0;
}

/* Returns whether the axis fn is mapped to is more than 20 away from its center on the joystick, or
   has moved by more than 5 in this frame on the mouse. */
bool __cdecl controller_IsAxisActive(control_device device, axisfn fn)
{
    short magnitude = (short)fabs((double)controller_GetRawAxis(device, fn));

    if (device == JOYSTICK && magnitude > 20)
        return true;
    if (device == MOUSE && magnitude > 5)
        return true;
    return false;
}

/* Returns 1 when one of the bits of button is down on the current joystick, or is the direction its
   POV hat is pushed in now and was not down at the last controller_Update; else 0. */
int __cdecl controller_IsJoystickButtonPressed(int player, uint button)
{
    /* note: player indexes an array of one; controller_CheckBindings passes 2 */
    return (joystick_state[current_joystick].buttons & button) != 0 ||
           (controller_GetPovButtons() & button & ~prev_joystick_state[player].buttons) != 0;
}

/* Returns the direction the current joystick's POV hat is pushed in, as one of the CONTROLLER_POV_
   button bits, each for a quarter of the circle; 0 when the hat is centered. */
ushort __cdecl controller_GetPovButtons(void)
{
    ushort pov = 0; /* 0 is not in the original */

    /* note: tests joystick 0, not the current one; without it, or with the joystick disabled, the
       original's result is never set. An angle above 360 degrees comes back as it is. */
    if (joystick_enabled && joystick_state[0].valid == 1) {
        pov = joystick_state[current_joystick].pov[0];
        if (pov == POV_CENTERED)
            pov = 0;
        else if (IN_RANGE(pov, 0, 449) || IN_RANGE(pov, 3150, 3600))
            pov = CONTROLLER_POV_UP;
        else if (IN_RANGE(pov, 450, 1349))
            pov = CONTROLLER_POV_RIGHT;
        else if (IN_RANGE(pov, 1350, 2249))
            pov = CONTROLLER_POV_DOWN;
        else if (IN_RANGE(pov, 2250, 3149))
            pov = CONTROLLER_POV_LEFT;
    }
    return pov;
}

/* whether two keyboard rows have the pair's two controls on one key, one control in each row; asked
   only where both rows bind the pair's first control */
#define ROWS_CONFLICT(row1, row2)                                                                      \
    (key_bindings[row1][fn1] != 0 && key_bindings[row2][fn1] != 0 &&                                   \
     (key_bindings[row1][fn1] == key_bindings[row2][fn2] ||                                            \
      key_bindings[row1][fn2] == key_bindings[row2][fn1]))

/* Punishes a player who has put many controls that exclude each other on one button. Counts the pairs
   of exclusive_keyfns that share a button, for the joystick and the mouse each on its own and for the
   keyboard over its three rows and between them. From the tenth on, when the first control of the
   pair just counted is down, it destroys the player's craft and returns false; else it returns
   true. */
bool __cdecl controller_CheckBindings(void)
{
    bool punish = false; /* note: set, and never read */
    player_craft *cv = &players[0].craft;
    int conflicts; /* starts from 0 for the joystick, the first row, for the mouse and for the first keyboard row */
    int row;
    int pair;

    for (row = 0; row < CONTROL_MAX; row++) {
        if (row <= KEYBOARD_1)
            conflicts = 0;
        for (pair = 0; pair < NUM_EXCLUSIVE_PAIRS; pair++) {
            if (key_bindings[row][exclusive_keyfns[pair][0]] != 0 &&
                key_bindings[row][exclusive_keyfns[pair][0]] ==
                    key_bindings[row][exclusive_keyfns[pair][1]]) {
                conflicts++;
                /* note: -0 is player 0, so for the joystick every device is asked */
                if (conflicts >= BINDING_CONFLICT_LIMIT &&
                    controller_IsPressed(-(row > KEYBOARD_1 ? KEYBOARD_1 : row),
                                         exclusive_keyfns[pair][0])) {
                    punish = true;
                    goto destroy;
                }
            }
        }
    }

    row = KEYBOARD_1;
    for (pair = 0; pair < NUM_EXCLUSIVE_PAIRS; pair++) {
        ushort fn1 = exclusive_keyfns[pair][0];
        ushort fn2 = exclusive_keyfns[pair][1];

        if (ROWS_CONFLICT(row, row + 1) || ROWS_CONFLICT(row, row + 2) ||
            ROWS_CONFLICT(row + 1, row + 2)) {
            conflicts++;
            /* note: the first argument is a player, not a device: this asks every device, and with
               the joystick enabled it can read prev_joystick_state past its end */
            if (conflicts >= BINDING_CONFLICT_LIMIT && controller_IsPressed(KEYBOARD_1, fn1)) {
                punish = true;
                goto destroy;
            }
        }
    }
    return true;

destroy:
    craft_SelfDestruct(cv);
    return false;
}

/* Adds the POV hat to the axes of every joystick that has one, so that it can be mapped as an axis. */
void __cdecl controller_AddPovAxis(void)
{
    byte joy;

    for (joy = 0; joy < gsys_joy_count; joy++) {
        if (input_info.joy[joy].povs != 0)
            input_info.joy[joy].axes |= AXIS_BIT(CONTROLLER_AXIS_POV);
    }
}

/* Makes the joystick the current one whose instance GUID the registry has as JoystickGUID; the first
   one when none of those connected has it. */
void __cdecl controller_ReadJoystickGUID(void)
{
    char saved_guid[256];
    char guid_text[256];
    char guid_wide[256];
    byte result;
    byte joy;
    int guidStrLen;
    int pos;
    int len;

    /* note: the result is not looked at; saved_guid is not set when nothing was read */
    result = ReadRegistryValue(saved_guid, "JoystickGUID", sizeof(saved_guid));

    for (joy = 0; joy < gsys_joy_count; joy++) {
        /* note: the size is to be in characters, of which only half as many fit */
        guidStrLen = StringFromGUID2(&gsys_joysticks[joy].info.guidInstance, (LPOLESTR)guid_wide,
                                     sizeof(guid_wide));
        if (guidStrLen == 0)
            _assert("guidStrLen", CONTROLLER_FILE, 1770);

        /* the 16-bit text without its zero bytes, up to and with the closing brace */
        len = 0;
        pos = len;
        do {
            if (guid_wide[pos] != 0) {
                guid_text[len] = guid_wide[pos];
                len++;
            }
            pos++;
        } while (guid_wide[pos - 1] != '}');

        if (strncmp(saved_guid, guid_text, len) == 0) {
            current_joystick = joy;
            return;
        }
    }
    current_joystick = 0;
}
