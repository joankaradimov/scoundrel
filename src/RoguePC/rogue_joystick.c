#include "rs3d_decls.h"

/* rogue_joystick: the front end's joystick, a LecShare module that takes the current joystick's state from
   gsys. FettMain_FruteLoop has it updated once a frame, and RunFrame then reads all axes, the hat and the
   buttons with rogue_joystick_ReadAll. An axis is an eighth of gsys's value, or 0 where the joystick does
   not have it. */

#ifndef JOYSTICK_HAS_X
#define JOYSTICK_HAS_X 0x1
#endif
#ifndef JOYSTICK_HAS_Y
#define JOYSTICK_HAS_Y 0x2
#endif
#ifndef JOYSTICK_HAS_Z
#define JOYSTICK_HAS_Z 0x4
#endif
#ifndef JOYSTICK_HAS_RX
#define JOYSTICK_HAS_RX 0x8
#endif
#ifndef JOYSTICK_HAS_RY
#define JOYSTICK_HAS_RY 0x10
#endif
#ifndef JOYSTICK_HAS_RZ
#define JOYSTICK_HAS_RZ 0x20
#endif
#ifndef POV_CENTERED
#define POV_CENTERED 0xffff
#endif
#ifndef MOVE_THRESHOLD
#define MOVE_THRESHOLD 20
#endif
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif

/* The module's Register slot: keeps the LecShare service table and the config string, and registers
   the module and its joystick services. Always returns 0. */
int __cdecl rogue_joystick_Register(LecShare_ServiceTable *lecshare, char *config)
{
    rogue_joystick_lecshare = lecshare;
    rogue_joystick_module_config = config;
    lecshare->Register("LECMODULE=rogue_joystick", &rogue_joystick_lecmodule_interface);
    rogue_joystick_lecshare->Register("JOYSTICK=rogue", &rogue_joystick_interface);
    return 0;
}

/* Does nothing and returns 0. */
int __cdecl rogue_joystick_config(void)
{
    return 0;
}

/* The module's Unregister slot. */
void __cdecl rogue_joystick_Unregister(void)
{
    /* note: these are not the names rogue_joystick_Register registered, whose two entries stay */
    rogue_joystick_lecshare->Unregister("JOYSTICK=insane");
    rogue_joystick_lecshare->Unregister("LECMODULE=insane_joystick");
}

/* The module's Startup slot: opens the joystick and returns 0. */
int __cdecl rogue_joystick_Startup(void)
{
    return rogue_joystick_Open();
}

/* The module's Shutdown slot: closes the joystick. */
void __cdecl rogue_joystick_Shutdown(void)
{
    rogue_joystick_Close();
}

/* Takes the current joystick's axes, hat and buttons over from gsys, each axis divided by 8, or 0
   where the joystick does not have it. Returns 1 when an axis moved by more than 20 since the last
   call, a button is down or the hat is not centred, else 0. While the joystick's state is not valid
   the values stay as they are and it returns 0. rogue_joystick_Open has to have run before. */
int __cdecl rogue_joystick_Update(void)
{
    int used = 0;

    rogue_joystick_prev_x = rogue_joystick_x;
    rogue_joystick_prev_y = rogue_joystick_y;
    rogue_joystick_prev_z = rogue_joystick_z;
    rogue_joystick_prev_rx = rogue_joystick_rx;
    rogue_joystick_prev_ry = rogue_joystick_ry;
    rogue_joystick_prev_rz = rogue_joystick_rz;

    if (rogue_joystick_state[current_joystick].valid == 1) {
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_X) != 0) {
            rogue_joystick_x = rogue_joystick_state[current_joystick].x / 8;
        } else {
            rogue_joystick_x = 0;
        }
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_Y) != 0) {
            rogue_joystick_y = rogue_joystick_state[current_joystick].y / 8;
        } else {
            rogue_joystick_y = 0;
        }
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_Z) != 0) {
            rogue_joystick_z = rogue_joystick_state[current_joystick].z / 8;
        } else {
            rogue_joystick_z = 0;
        }
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_RX) != 0) {
            rogue_joystick_rx = rogue_joystick_state[current_joystick].rx / 8;
        } else {
            rogue_joystick_rx = 0;
        }
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_RY) != 0) {
            rogue_joystick_ry = rogue_joystick_state[current_joystick].ry / 8;
        } else {
            rogue_joystick_ry = 0;
        }
        if ((rogue_joystick_state[current_joystick].axes & JOYSTICK_HAS_RZ) != 0) {
            rogue_joystick_rz = rogue_joystick_state[current_joystick].rz / 8;
        } else {
            rogue_joystick_rz = 0;
        }
        rogue_joystick_pov = rogue_joystick_state[current_joystick].pov[0];
        rogue_joystick_buttons = rogue_joystick_state[current_joystick].buttons;

        if (ABS(rogue_joystick_x - rogue_joystick_prev_x) > MOVE_THRESHOLD ||
            ABS(rogue_joystick_y - rogue_joystick_prev_y) > MOVE_THRESHOLD ||
            ABS(rogue_joystick_z - rogue_joystick_prev_z) > MOVE_THRESHOLD ||
            ABS(rogue_joystick_rx - rogue_joystick_prev_rx) > MOVE_THRESHOLD ||
            ABS(rogue_joystick_ry - rogue_joystick_prev_ry) > MOVE_THRESHOLD ||
            ABS(rogue_joystick_rz - rogue_joystick_prev_rz) > MOVE_THRESHOLD ||
            rogue_joystick_buttons != 0 || rogue_joystick_pov != POV_CENTERED) {
            used = 1;
        }
    }
    return used;
}

/* Counts one more user of the joystick; the first makes the module read gsys's joystick states.
   Returns 0. */
int __cdecl rogue_joystick_Open(void)
{
    if (rogue_joystick_use_count == 0) {
        rogue_joystick_state = joystick_state;
    }
    rogue_joystick_use_count++;
    return 0;
}

/* Counts one user of the joystick less. */
void __cdecl rogue_joystick_Close(void)
{
    rogue_joystick_use_count--;
}

/* An empty function, at 0x4 in the table of the joystick services. */
void __cdecl FUN_004e8800(void)
{
}

/* Returns 1; at 0x8 in the table of the joystick services. */
int __cdecl FUN_004e8805(void)
{
    return 1;
}

/* An empty function, at 0xc in the table of the joystick services. */
void __cdecl FUN_004e880f(void)
{
}

/* Waits until a button is down where pressed is not 0, or until none is where it is 0. */
void __cdecl rogue_joystick_WaitButton(int pressed)
{
    int buttons;
    int x;
    int y;

    /* note: the buttons it waits for change only in rogue_joystick_Update, which it does not call */
    do {
        rogue_joystick_Read(&x, &y, &buttons, 0);
    } while ((buttons != 0 && pressed == 0) || (buttons == 0 && pressed != 0));
}

/* Hands out the x and y axes and the buttons as the last rogue_joystick_Update left them, each
   through its pointer unless that is NULL. mask is not used. Returns 0. */
int __cdecl rogue_joystick_Read(int *x, int *y, int *buttons, int mask)
{
    if (x != NULL) {
        *x = rogue_joystick_x;
    }
    if (y != NULL) {
        *y = rogue_joystick_y;
    }
    if (buttons != NULL) {
        *buttons = rogue_joystick_buttons;
    }
    return 0;
}

/* Hands out all six axes, the hat and the buttons. x, y, z, pov and buttons can each be NULL; xrot,
   yrot and zrot are written where x, y and z are not NULL, and only there. The hat comes as
   controller_GetPovButtons' button bits, not as an angle. mask is not used. Returns 0. */
int __cdecl rogue_joystick_ReadAll(int *x, int *y, int *z, int *xrot, int *yrot, int *zrot, int *pov,
                                   int *buttons, int mask)
{
    if (x != NULL) {
        *x = rogue_joystick_x;
    }
    if (y != NULL) {
        *y = rogue_joystick_y;
    }
    if (z != NULL) {
        *z = rogue_joystick_z;
    }
    /* note: the next three test x, y and z, not the pointers they write through */
    if (x != NULL) {
        *xrot = rogue_joystick_rx;
    }
    if (y != NULL) {
        *yrot = rogue_joystick_ry;
    }
    if (z != NULL) {
        *zrot = rogue_joystick_rz;
    }
    if (pov != NULL) {
        *pov = controller_GetPovButtons();
    }
    if (buttons != NULL) {
        *buttons = rogue_joystick_buttons;
    }
    return 0;
}
