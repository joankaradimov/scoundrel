/* weapons.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float wpn_laser_lod_dists[2] = {0.7f, 1.2f};
float wpn_player_laser_lod_dists[2] = {2.0f, 4.0f};
hal_vec3 wpn_light_axis = {.y = 1.0f};
byte wpn_free_snd_count;
hal_vec3 wpn_hit_ahead_ray;
byte wpn_free_snd_slots[4];
ushort *WeaponPowerTab;
ray_hit wpn_hit_ahead_hit;
SND_EMITTER wpn_laser_snds[4];
hob_object *wpn_models[15];
byte wpn_laser_phase;
ushort wpn_tie_bomb_mat;
