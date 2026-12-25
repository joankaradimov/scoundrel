/* hal_light.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

void *hal_light_normals;
void *hal_light_positions;
hal_material_desc *hal_light_params;
uint hal_light_norm_num;
byte hal_light_norm_float;
hal_light *hal_light_free;
hal_matrix hal_light_matrix;
hal_light *hal_view_lights;
hal_light hal_lights[32];
hal_light_cache_entry hal_light_cache[1024];
