/* world_water.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

ushort water_grid[16];
water_tex_anim water_tex_anims[16];
float water_wave_amplitude;
float water_wave_phase_z;
tile_cache_tile water_tiles[4];
float water_wave_phase_x;
byte water_enabled;
int water_tile_count;
byte water_bank;
float water_wave_speed_x;
float water_wave_speed_z;
hmp_tile water_wave_tiles[2][4];
float water_wave_sin[8];
sbyte *hmap_buffer_t[2];
byte water_tex_anim_order[16];
struct world_hmap water_hmap;
int water_tex_anim_count;
int water_tile_peak;
