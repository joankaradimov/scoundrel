/* boot_config.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int selected_device = -2;
bool vdevice_registry_pending = 1;
boot_config game_boot_config = {
    .select_device = FindD3DDevice,
    .main = (LPTHREAD_START_ROUTINE)game_start_part1,
    .display = {.width = 640, .height = 480, .depth = 16, .field8_0x8 = 1},
    .sound = {.frequency = 22050, .voices = 20, .music = 16, .sfx = 7},
    .hal = {.flags = 1, .flags2 = 2, .device = 255},
    .data_dir = "data\\out",
    .resource_hdr = "data.hdr",
    .resource_dat = "data.dat",
    .cache_size = 0x500000
};
