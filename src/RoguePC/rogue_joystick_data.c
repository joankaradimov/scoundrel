/* rogue_joystick.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface rogue_joystick_lecmodule_interface = {
    .Register = rogue_joystick_Register,
    .Unregister = rogue_joystick_Unregister,
    .Startup = rogue_joystick_Startup,
    .Shutdown = rogue_joystick_Shutdown
};
joystick_services rogue_joystick_interface = {
    .Read = rogue_joystick_Read,
    .field_0x4 = FUN_004e8800,
    .field_0x8 = FUN_004e8805,
    .field_0xc = FUN_004e880f,
    .WaitButton = rogue_joystick_WaitButton
};
int rogue_joystick_rx;
int rogue_joystick_prev_ry;
int rogue_joystick_pov;
int rogue_joystick_ry;
int rogue_joystick_prev_rx;
LecShare_ServiceTable *rogue_joystick_lecshare;
int rogue_joystick_x;
int rogue_joystick_y;
int rogue_joystick_z;
int rogue_joystick_rz;
int rogue_joystick_prev_z;
int rogue_joystick_prev_x;
int rogue_joystick_prev_y;
gsys_joystate *rogue_joystick_state;
uint rogue_joystick_buttons;
char *rogue_joystick_module_config;
int rogue_joystick_prev_rz;
int rogue_joystick_use_count;
