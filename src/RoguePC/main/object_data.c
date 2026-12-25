/* object.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float lod_dists[4] = {19.5f, 32.0f, 1e+02f, 2e+02f};
ushort object_odir_hash[25];
ushort even_frame_inst_count;
object_simple_inst *simple_blocks;
ushort object_odir_free;
ushort odd_frame_inst_count;
struct object_odir object_odir[96];
byte simple_free_count;
uchar simple_free[96];
int simple_used_count;
