/* radar.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

byte radar_blip_groups[17] = {25, 12, 23, 12, 18, 13, 19, 12, 20, 13, 22, 13, 24, 13, 21, 14, 255};
byte radar_palette[16][3] = {
    {0},
    {22, 22, 22},
    {42, 42, 42},
    {63, 63, 63},
    {85, 85, 85},
    {106, 106, 106},
    {127, 127, 127},
    {148, 148, 148},
    {170, 170, 170},
    {191, 191, 191},
    {212, 212, 212},
    {233, 233, 233},
    {255},
    {0, 255},
    {0, 0, 255},
    {255, 255, 255}
};
byte radar_palette_reversed[16][3] = {
    {233, 233, 233},
    {212, 212, 212},
    {191, 191, 191},
    {170, 170, 170},
    {148, 148, 148},
    {127, 127, 127},
    {106, 106, 106},
    {85, 85, 85},
    {63, 63, 63},
    {42, 42, 42},
    {22, 22, 22},
    {0},
    {255},
    {0, 255},
    {0, 0, 255},
    {255, 255, 255}
};
short radar_num_markers;
ushort radar_group_counts[8];
radar_vars *radar_current;
l3d_radar_marker *radar_markers[32];
