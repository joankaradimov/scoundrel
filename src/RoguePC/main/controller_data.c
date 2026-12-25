/* controller.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

bool keyboard_enabled = 1;
bool joystick_flip[3] = {0, 1};
bool mouse_flip[3] = {0, 1};
int mouse_sensitivity[3] = {200, 200, 200};
ushort *control_sets[4] = {control_set_0, control_set_1, control_set_2, control_set_3};
char *demo_names[6] = {"c1_l1", "c2_l1", "c2_l3", "c3_l1", "c3_l2", "c5_l2"};
ushort exclusive_keyfns[16][2] = {
    {7, 8},
    {12, 9},
    {9, 10},
    {9, 11},
    {18, 19},
    {20, 21},
    {4, 5},
    {5, 6},
    {6, 4},
    {1, 2},
    {26, 27},
    {26, 28},
    {26, 29},
    {27, 28},
    {27, 29},
    {28, 29}
};
uint demo_saved_options;
uchar demo_saved_volumes[3];
uint demo_saved_mode;
demo_frame *current_demo_data;
uchar demo_saved_control_set;
uchar current_joystick;
int demo_frame_index;
float keyboard_turn;
float keyboard_pitch;
float mouse_axes[3];
float mouse_axis_timers[3];
gsys_mousestate prev_mouse_state;
float axis_effect_time[3][6];
float axis_values[3][5];
uchar prev_keys[256];
ushort locked_buttons[3];
ushort axis_map[2][5];
ushort key_bindings[5][34];
ushort locked_keys[34];
float hold_times[5][34];
gsys_joystate prev_joystick_state[4];
