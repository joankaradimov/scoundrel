/* craft_fx.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float craft_fx_lod_dists[4] = {1e+03f, 2.0f, 3.0f, 2e+02f};
hal_vec3 craft_fx_normal_cache[16];
ushort craft_fx_normal_keys[16];
ushort craft_fx_vertex_keys[16];
hal_vec3 craft_fx_dir_cache[16];
ushort craft_fx_ref_material;
