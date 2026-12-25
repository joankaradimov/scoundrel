#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* buttons: the input of the menus and the cutscenes, as the buttons of a game pad for each of four
   controllers. buttons_Poll, called once a frame, keeps which buttons are down and which have just been
   pressed. In this build the number of the controller makes no difference: each reads the current joystick,
   the keyboard (arrows, Return, Escape, Space) and the mouse together. The craft are not flown with it: that
   is controller.c. */

/* the pad button that leaves a menu */
#ifndef BUTTON_CANCEL
#define BUTTON_CANCEL 0x4000
#endif

/* one of the two pad buttons a menu is accepted with */
#ifndef BUTTON_ACCEPT
#define BUTTON_ACCEPT 0x8000
#endif

/* the four directions of the stick, the arrow keys and the mouse */
#ifndef BUTTON_STICK_LEFT
#define BUTTON_STICK_LEFT 0x800000
#endif
#ifndef BUTTON_STICK_RIGHT
#define BUTTON_STICK_RIGHT 0x400000
#endif
#ifndef BUTTON_STICK_UP
#define BUTTON_STICK_UP 0x200000
#endif
#ifndef BUTTON_STICK_DOWN
#define BUTTON_STICK_DOWN 0x100000
#endif

/* scan codes: indexes of keyboard_state.keys */
#ifndef DIK_ESCAPE
#define DIK_ESCAPE 0x01
#endif
#ifndef DIK_RETURN
#define DIK_RETURN 0x1c
#endif
#ifndef DIK_SPACE
#define DIK_SPACE 0x39
#endif
#ifndef DIK_NUMPADENTER
#define DIK_NUMPADENTER 0x9c
#endif
#ifndef DIK_UP
#define DIK_UP 0xc8
#endif
#ifndef DIK_LEFT
#define DIK_LEFT 0xcb
#endif
#ifndef DIK_RIGHT
#define DIK_RIGHT 0xcd
#endif
#ifndef DIK_DOWN
#define DIK_DOWN 0xd0
#endif

/* Clears both button tables for all four controllers. */
void __cdecl buttons_Reset(void)
{
    uchar controller;

    for (controller = 0; controller < 4; controller++) {
        buttons_pressed[controller] = 0;
        buttons_held[controller] = 0;
    }
}

/* Stub: every controller counts as present. */
bool __cdecl buttons_IsControllerPresent(uchar controller)
{
    return true;
}

/* Reads all four controllers: the buttons down now go into buttons_held, those of them that were not
   down at the previous poll into buttons_pressed. */
void __cdecl buttons_Poll(void)
{
    uint controller;
    uint buttons;

    for (controller = 0; controller < 4; controller++) {
        buttons_pressed[controller] = buttons_GetCurrent((uchar)controller);
        buttons = buttons_pressed[controller];
        buttons_pressed[controller] &= ~buttons_held[controller];
        buttons_held[controller] |= buttons;
        buttons_held[controller] &= buttons;
    }
}

/* Returns the buttons newly pressed at the last poll, less those cleared since. */
uint __cdecl buttons_GetPressed(uchar controller)
{
    return buttons_pressed[controller];
}

/* Returns the buttons down now, or none when the game runs without a controller. */
uint __cdecl buttons_GetCurrent(uchar controller)
{
    return current_game.NoController ? 0 : buttons_ReadDevices(controller);
}

/* Takes the given buttons out of a controller's newly pressed ones. */
void __cdecl buttons_ClearPressed(uchar controller, uint buttons)
{
    buttons_pressed[controller] &= ~buttons;
}

/* Waits until none of the controller's low sixteen buttons is down. */
void __cdecl buttons_WaitRelease(uchar controller)
{
    while ((buttons_GetCurrent(controller) & 0xffff) != 0) {
        gsys_ReadInput();
    }
}

/* Returns the x axis, or 0 when the game runs without a controller. */
float __cdecl buttons_GetAxisX(uchar controller)
{
    return current_game.NoController ? 0.0f : buttons_ReadAxisX(controller);
}

/* Returns the y axis, or 0 when the game runs without a controller. */
float __cdecl buttons_GetAxisY(uchar controller)
{
    return current_game.NoController ? 0.0f : buttons_ReadAxisY(controller);
}

/* Builds one button mask out of the current joystick, the keyboard and the mouse. A mouse movement
   of more than 30 counts as a direction once, in the first call that sees it, then on that axis not
   again for half a second. */
uint __cdecl buttons_ReadDevices(uchar controller)
{
    uint buttons = 0;
    uint i;

    /* note: the controller asked for is ignored */
    controller = current_joystick;
    if (joystick_state[controller].valid == 1) {
        /* joy_button_map holds pairs: the mask's bit, then the joystick's */
        for (i = 0; i < 16; i += 2) {
            if ((joystick_state[controller].buttons & joy_button_map[i + 1]) != 0) {
                buttons |= joy_button_map[i];
            }
        }
        if (joystick_state[controller].x < -256.0) {
            buttons |= BUTTON_STICK_LEFT;
        }
        if (joystick_state[controller].x > 256.0) {
            buttons |= BUTTON_STICK_RIGHT;
        }
        if (joystick_state[controller].y < -256.0) {
            buttons |= BUTTON_STICK_DOWN;
        }
        if (joystick_state[controller].y > 256.0) {
            buttons |= BUTTON_STICK_UP;
        }
    }

    if (keyboard_state.valid == 1) {
        if (keyboard_state.keys[DIK_RETURN] || keyboard_state.keys[DIK_NUMPADENTER]) {
            buttons |= BUTTON_ACCEPT;
        }
        if (keyboard_state.keys[DIK_ESCAPE]) {
            buttons |= BUTTON_CANCEL;
        }
        if (keyboard_state.keys[DIK_SPACE]) {
            buttons |= 0x1;
        }
        if (keyboard_state.keys[DIK_LEFT]) {
            buttons |= BUTTON_STICK_LEFT;
        }
        if (keyboard_state.keys[DIK_RIGHT]) {
            buttons |= BUTTON_STICK_RIGHT;
        }
        if (keyboard_state.keys[DIK_DOWN]) {
            buttons |= BUTTON_STICK_DOWN;
        }
        if (keyboard_state.keys[DIK_UP]) {
            buttons |= BUTTON_STICK_UP;
        }
    }

    if (mouse_state.valid == 1) {
        if ((mouse_state.buttons & 1) != 0) {
            buttons |= BUTTON_ACCEPT;
        }
        if ((mouse_state.buttons & 2) != 0) {
            buttons |= BUTTON_CANCEL;
        }

        if (mouse_dx_latch_time > 0) {
            if (fabs((double)(timeGetTime() - mouse_dx_latch_time)) > 500.0) {
                mouse_dx_latch_time = 0;
            }
        }
        if (mouse_dy_latch_time > 0) {
            if (fabs((double)(timeGetTime() - mouse_dy_latch_time)) > 500.0) {
                mouse_dy_latch_time = 0;
            }
        }

        if (fabs((double)mouse_state.dx) > 30.0 && mouse_dx_latch_time == 0) {
            mouse_dx_latch_time = timeGetTime();
            if (mouse_state.dx < -30) {
                buttons |= BUTTON_STICK_LEFT;
            } else if (mouse_state.dx > 30) {
                buttons |= BUTTON_STICK_RIGHT;
            }
        }
        if (fabs((double)mouse_state.dy) > 30.0 && mouse_dy_latch_time == 0) {
            mouse_dy_latch_time = timeGetTime();
            if (mouse_state.dy < -30) {
                buttons |= BUTTON_STICK_DOWN;
            }
            if (mouse_state.dy > 30) {
                buttons |= BUTTON_STICK_UP;
            }
        }
    }
    return buttons;
}

/* Returns the current joystick's x axis divided by 1024. */
float __cdecl buttons_ReadAxisX(uchar controller)
{
    float axis;

    /* note: the controller asked for is ignored */
    controller = current_joystick;
    axis = joystick_state[controller].x;
    return (float)(axis / 1024.0);
}

/* Returns the current joystick's y axis divided by 1024. */
float __cdecl buttons_ReadAxisY(uchar controller)
{
    float axis;

    /* note: the controller asked for is ignored */
    controller = current_joystick;
    axis = joystick_state[controller].y;
    return (float)(axis / 1024.0);
}
