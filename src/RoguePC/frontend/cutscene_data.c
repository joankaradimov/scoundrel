/* cutscene.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *cut_kind_names[3] = {"intro", "extro", "special"};
int cut_song_fade = 1000;
hal_vec3 cut_rank_colors[3] = {
    {.x = 1.17f, .y = 0.7f, .z = 0.49f},
    {.x = 1.4f, .y = 1.4f, .z = 1.4f},
    {.x = 1.7f, .y = 1.19f}
};
ushort cut_sfx_ids[104] = {
    45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18,
    17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 102, 101, 100, 99, 98, 97, 96, 95, 94, 93, 92, 91, 90,
    89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 78, 77, 76, 75, 74, 73, 72, 71, 70, 69, 68, 67, 66, 65, 64, 63, 62,
    61, 60, 59, 58, 57, 56, 55, 54, 53, 52, 51, 50, 49, 48, 47, 46
};
cutscene_song cut_songs[94] = {
    {.Song = 92, .Group = 31},
    {.Song = 97, .Group = 35},
    {.Song = 53, .Group = 29},
    {.Song = 48, .Group = 24},
    {.Song = 46, .Group = 23},
    {.Song = 45, .Group = 22},
    {.Song = 44, .Group = 21},
    {.Song = 33, .Group = 15},
    {.Song = 32, .Group = 15},
    {.Song = 25, .Group = 10},
    {.Song = 24, .Group = 10},
    {.Song = 22, .Group = 9},
    {.Song = 21, .Group = 9},
    {.Song = 14, .Group = 6},
    {.Song = 13, .Group = 6},
    {.Song = 12, .Group = 5},
    {.Song = 11, .Group = 5},
    {.Song = 7, .Group = 4},
    {.Song = 6, .Group = 4},
    {.Song = 5, .Group = 3},
    {.Song = 4, .Group = 3},
    {.Song = 3, .Group = 3},
    {.Song = 2, .Group = 2},
    {0},
    {.Song = 35, .Group = 16},
    {.Song = 34, .Group = 16},
    {.Song = 18, .Group = 8},
    {.Song = 17, .Group = 8},
    {.Song = 16, .Group = 7},
    {.Song = 15, .Group = 7},
    {.Song = 55, .Group = 29},
    {.Song = 54, .Group = 29},
    {.Song = 47, .Group = 23},
    {.Song = 36, .Group = 17},
    {.Song = 29, .Group = 12},
    {.Song = 28, .Group = 12},
    {.Song = 20, .Group = 8},
    {.Song = 19, .Group = 8},
    {.Song = 10, .Group = 4},
    {.Song = 9, .Group = 4},
    {.Song = 8, .Group = 4},
    {.Song = 76, .Group = 30},
    {.Song = 67, .Group = 30},
    {.Song = 66, .Group = 30},
    {.Song = 64, .Group = 30},
    {.Song = 63, .Group = 30},
    {.Song = 62, .Group = 30},
    {.Song = 90, .Group = 30},
    {.Song = 89, .Group = 30},
    {.Song = 88, .Group = 30},
    {.Song = 87, .Group = 30},
    {.Song = 86, .Group = 30},
    {.Song = 85, .Group = 30},
    {.Song = 84, .Group = 30},
    {.Song = 83, .Group = 30},
    {.Song = 82, .Group = 30},
    {.Song = 81, .Group = 30},
    {.Song = 80, .Group = 30},
    {.Song = 79, .Group = 30},
    {.Song = 78, .Group = 30},
    {.Song = 77, .Group = 30},
    {.Song = 75, .Group = 30},
    {.Song = 74, .Group = 30},
    {.Song = 73, .Group = 30},
    {.Song = 72, .Group = 30},
    {.Song = 71, .Group = 30},
    {.Song = 70, .Group = 30},
    {.Song = 69, .Group = 30},
    {.Song = 68, .Group = 30},
    {.Song = 65, .Group = 30},
    {.Song = 61, .Group = 30},
    {.Song = 91, .Group = 30},
    {.Song = 93, .Group = 32},
    {.Song = 96, .Group = 34},
    {.Song = 95, .Group = 33},
    {.Song = 94, .Group = 32},
    {.Song = 30, .Group = 13},
    {.Song = 37, .Group = 18},
    {.Song = 39, .Group = 18},
    {.Song = 1, .Group = 1},
    {.Song = 51, .Group = 27},
    {.Song = 50, .Group = 26},
    {.Song = 52, .Group = 28},
    {.Song = 49, .Group = 25},
    {.Song = 26, .Group = 11},
    {.Song = 27, .Group = 11},
    {.Song = 31, .Group = 14},
    {.Song = 41, .Group = 19},
    {.Song = 43, .Group = 20},
    {.Song = 56, .Group = 29},
    {.Song = 57, .Group = 29},
    {.Song = 58, .Group = 29},
    {.Song = 59, .Group = 29},
    {.Song = 60, .Group = 29}
};
cutscene_type CUT_TypeData[32] = {
    {.Name = "awing", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "vwing", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "xwing", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "ywing", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "snowspeeder", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "falcon", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 103},
    {.Name = "koelsch", .LodDist = {1e+03f, 1e+03f, 1e+03f}, .Flags = 103},
    {.Path = "imp_stuff/tiefighter", .Name = "tie_fighter", .LodDist = {8.0f, 22.0f, 1e+03f}, .Flags = 70},
    {.Path = "imp_stuff/tiebomber", .Name = "tie_bomber", .LodDist = {8.0f, 22.0f, 1e+03f}, .Flags = 70},
    {.Path = "imp_stuff/tieinter", .Name = "tie_inter", .LodDist = {8.0f, 22.0f, 1e+03f}, .Flags = 70},
    {.Path = "imp_stuff/tie_d", .Name = "tie_d", .LodDist = {8.0f, 22.0f, 1e+03f}, .Flags = 70},
    {
        .Path = "imp_stuff/atat",
        .Name = "atat",
        .LodDist = {8.0f, 22.0f, 1e+03f},
        .AnimName = "imp_stuff/atat_walk",
        .Flags = 68
    },
    {
        .Path = "imp_stuff/atst",
        .Name = "atst",
        .LodDist = {8.0f, 22.0f, 1e+03f},
        .AnimName = "imp_stuff/atst_walk",
        .Scale = 432.0f,
        .Flags = 68
    },
    {
        .Path = "reb_stuff/atpt_i_hi",
        .Name = "atpt_imp",
        .LodDist = {8.0f, 22.0f, 1e+03f},
        .AnimName = "reb_stuff/atpt_walk",
        .Flags = 68
    },
    {
        .Path = "imp_stuff/wrld_dvstr",
        .Name = "wrld_dvstr",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1e+01f,
        .Flags = 68
    },
    {
        .Path = "imp_stuff/shuttle",
        .Name = "imp_shuttle",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 0.8f,
        .Flags = 70
    },
    {.Path = "imp_stuff/hvyshut", .Name = "v_hls_hi", .LodDist = {1e+03f, 1e+03f, 1e+03f}, .Flags = 70},
    {.Path = "imp_stuff/raptor", .Name = "raptor", .LodDist = {1e+03f, 1e+03f, 1e+03f}, .Scale = 0.7f, .Flags = 70},
    {
        .Path = "imp_stuff/train",
        .Name = "tr_engine",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "imp_stuff/train",
        .Name = "tr_defense",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "imp_stuff/train",
        .Name = "tr_container",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "reb_stuff/r_train",
        .Name = "r_tr_engine",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "reb_stuff/r_train",
        .Name = "r_tr_dst",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "reb_stuff/r_train",
        .Name = "r_tr_cargo",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 68
    },
    {
        .Path = "reb_stuff/r_transp",
        .Name = "reb_transport",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.0f,
        .Flags = 68
    },
    {.Name = "v_spd_hi", .LodDist = {3.0f, 8.0f, 1e+03f}, .Scale = 0.2f, .Flags = 68},
    {
        .Path = "gnrc_stuff/cloudcar",
        .Name = "v_tcc_hi",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.0f,
        .Flags = 64
    },
    {
        .Path = "frontend/end_medal/end_medal",
        .Name = "end_medal",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.2f,
        .Flags = 24
    },
    {.Name = "t16", .LodDist = {3.0f, 8.0f, 1e+03f}, .Flags = 97},
    {
        .Path = "frontend/factor/factor",
        .Name = "factor",
        .LodDist = {1e+03f, 1e+03f, 1e+03f},
        .Scale = 1.0f,
        .Flags = 8
    },
    {.Path = "imp_stuff/gun_turret", .Name = "i_gtu_hi", .LodDist = {1e+03f, 1e+03f, 1e+03f}, .Flags = 64},
    {.Name = "***", .LodDist = {3.0f, 8.0f, 1e+03f}}
};
cutscene_shadow_desc CUT_ShadowData[32] = {
    {.SizeX = 0.3f, .SizeZ = 0.35f},
    {.Type = 1, .SizeX = 0.3f, .SizeZ = 0.35f},
    {.Type = 2, .SizeX = 0.3f, .SizeZ = 0.35f},
    {.Type = 3, .SizeX = 0.3f, .SizeZ = 0.35f},
    {.Type = 4, .SizeX = 0.185f, .SizeZ = 0.185f},
    {.Type = 5, .SizeX = 0.225f, .SizeZ = 0.225f},
    {.Type = 8, .SizeX = 0.225f, .SizeZ = 0.225f},
    {.Type = 9, .SizeX = 0.35f, .SizeZ = 0.35f},
    {.Type = 9, .SizeX = 0.35f, .SizeZ = 0.35f},
    {.Type = 7, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 9, .SizeX = 0.35f, .SizeZ = 0.35f},
    {.Type = 11, .SizeX = 0.45f, .SizeZ = 0.8f},
    {.Type = 11, .SizeX = 0.5f, .SizeZ = 0.85f, .OffsetZ = 0.1f},
    {.Type = 11, .SizeX = 0.2f, .SizeZ = 0.35f},
    {.Type = 11, .SizeX = 0.125f, .SizeZ = 0.125f},
    {.Type = 10, .SizeX = 1.0f, .SizeZ = 0.9f},
    {.Type = 10, .SizeX = 0.5f, .SizeZ = 0.5f},
    {.Type = 11, .SizeX = 0.3f, .SizeZ = 0.8f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.8f, .SizeZ = 2.2f},
    {.Type = 11, .SizeX = 0.35f, .SizeZ = 1.2f},
    {.Type = 10, .SizeX = 0.1f, .SizeZ = 0.3f},
    {.Type = 11, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 10, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 10, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 10, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 10, .SizeX = 0.25f, .SizeZ = 0.25f},
    {.Type = 10, .SizeX = 0.4f, .SizeZ = 0.4f}
};
ushort cut_level_tiles[20] = {
    650, 600, 600, 600, 600, 600, 560, 700, 500, 500, 600, 550, 540, 575, 600, 600, 600, 600, 600, 400
};
char cut_box_tex_name[6] = "P____";
hal_vec3 cut_listener_pos;
layer_pool *cut_overlay_pool;
hal_vec3 cut_obj_pos;
int cut_frame;
ushort cut_view_height;
uint cut_loaded_songs[16];
ushort cut_letterbox;
hal_vec3 cut_envmap_normals[64];
int cut_num_loaded_songs;
hal_rect_list cut_clear_rect_list;
cutscene_wing_rot cut_wing_rots[16];
hal_rect cut_clear_rects[2];
backdrop *cut_factor;
backdrop *cut_nin_pc;
ushort cut_envmap_tags[64];
hal_node *cut_node_lists[4];
float cut_fade_speed;
DRAW_MSG cut_draw_msg;
hal_rgba *fire_colors[3];
int cut_song_handles[4];
uchar cut_skip_list1_head;
object_inst *cut_ywng;
uchar cut_destroy_count;
backdrop *cut_f5;
uchar cut_song_volume;
hal_animset *CUT_AnimData[32];
cutscene_effect cut_effects[64];
uchar cut_blank_frames;
particle_force cut_fire_force;
boot_config cut_saved_config;
SND_LISTENER cut_listener;
cutscene_data *cut_data;
ushort cut_screen_height;
ushort cut_destroy_models;
backdrop *cut_big_cor;
hal_node cut_camera_node;
float cut_medal_scale;
uchar cut_medal_rank;
hal_vec3 *cut_camera_pos_ptr;
ushort cut_linear_tracks;
uchar cut_finished;
cutscene_obj *cut_objs;
float cut_time;
hal_vec3 cut_camera_pos;
layer_pool *cut_layer_pool;
int cut_sfx_handles[4];
camera cut_camera;
ushort cut_screen_width;
uchar cut_show_ywing;
hal_rgba cut_medal_color;
ushort cut_event_index;
hal_mesh cut_camera_mesh;
int cut_num_song_groups;
char cut_next_letter;
backdrop *cut_fade_box;
uchar cut_fade_hold;
