/* world.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float world_lod_dists_default[6] = {256.0f, 49.0f, 30.25f, 16.0f, 6.25f};
float world_view_dist = 14.5f;
float world_view_corner_dist = 16.0f;
world_sorted_tile *world_scan_tiles[256][256];
int world_scan_x0;
int world_scan_z0;
ushort sorted_pool_num;
float world_view_dist_cam_y_hi;
float world_view_dist_cam_y_lo;
float world_view_cam_y_lo;
short world_scan_min_x[272];
float world_view_cam_y_hi;
float world_view_scale;
short world_scan_max_x[272];
hal_vec3 world_view_volume[5];
int world_scan_width;
int world_scan_height;
float *world_lod_dists;
char world_scan_max_height[256][256];
char world_scan_min_height[256][256];
float world_split_dist2;
ushort map_nodes_unread;
hal_light world_lights[4];
hmp_file *world_map;
float world_fog_start_frac;
char world_level_name[40];
hal_rgb world_clear_color;
world_map_node *map_nodes_pool;
world_sorted_tile *sorted_pool;
