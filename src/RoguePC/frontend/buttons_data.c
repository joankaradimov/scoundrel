/* buttons.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

uint joy_button_map[16] = {32768, 1, 16384, 2, 8192, 4, 4096, 512, 8, 16, 4, 32, 2, 64, 1, 8};
uint buttons_pressed[4];
uint buttons_held[4];
uint mouse_dx_latch_time;
uint mouse_dy_latch_time;
