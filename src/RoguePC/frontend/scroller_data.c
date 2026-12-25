/* scroller.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

BYTE crawl_text_ids[4] = {62, 63, 64, 65};
BYTE fly_obj_counts[4] = {3, 4, 4, 4};
char *fly_obj_names[4][4] = {
    {"xwing", "xwing", "xwing"},
    {"xwing", "xwing", "xwing", "xwing"},
    {"awing", "awing", "awing", "awing"},
    {"vwing", "vwing", "vwing", "vwing"}
};
char *fly_obj_files[4][4] = {{"pl_crafts/xwing"}, {"pl_crafts/xwing"}, {"pl_crafts/awing"}, {"pl_crafts/vwing"}};
hal_rgba scroller_crawl_color = {.r = 235, .g = 205, .b = 105, .a = 255};
float fly_obj_lod_dists[3] = {3.2e+04f, 3.2e+04f, 3.2e+04f};
layer_pool *scroller_front_pool;
layer_pool *scroller_back_pool;
hal_matrix scroller_camera;
scroller_obj scroller_objs[2];
hal_vec3 listener_prev_pos;
fly_obj fly_objs[4];
SND_REVERB scroller_reverb;
uint scroller_seq_id;
l3d_dat *scroller_level;
scroller_letter *Letters;
SND_LISTENER scroller_listener;
hal_view scroller_view;
float fly_fade;
