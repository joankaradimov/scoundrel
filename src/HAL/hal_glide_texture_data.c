/* hal_glide_texture.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

GrLOD_t hal_glide_lod_table[9] = {8, 7, 6, 5, 4, 3, 2, 1};
GrAspectRatio_t hal_glide_aspect_table[7] = {0, 1, 2, 3, 4, 5, 6};
uchar hal_glide_dual_tmu_palette[768];
uint hal_tmu_frame;
byte hal_tmu_count;
bool hal_glide_texreset_enabled;
FxU32 hal_tmu_min_addr[2];
FxU32 hal_tmu_max_addr[2];
hal_glide_tmublock *hal_tmu_used_lists[2];
hal_glide_tmublock *hal_tmu_free_lists[2];
