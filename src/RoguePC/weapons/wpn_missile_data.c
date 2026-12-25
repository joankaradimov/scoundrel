/* wpn_missile.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float wpn_missile_lod_dist = 2.0f;
hal_vec3 wpn_missile_split_scale = {.x = 0.5f, .y = 0.5f, .z = 0.5f};
byte wpn_missile_num_free_slots;
SND_EMITTER wpn_missile_snd_slots[4];
byte wpn_missile_free_slots[4];
