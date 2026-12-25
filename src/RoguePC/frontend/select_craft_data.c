/* select_craft.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

float hangar_lod_dist = 1e+02f;
float hangar_sway = 0.5f;
hal_vec3 hangar_cam_pos = {.x = 1.0f, .y = -27.0f, .z = 1.0f};
uchar hangar_slot_craft[9] = {0, 4, 0, 2, 1, 3, 5, 6, 8};
uchar hangar_pos_slot[8] = {2, 8, 5, 4, 6, 1, 3, 7};
uchar hangar_pos_craft[8] = {0, 8, 3, 1, 5, 4, 2, 6};
float hangar_pos_eye_t[8] = {0.828f, 0.8968f, 0.9953f, 0.1377f, 0.3001f, 0.5486f, 0.696f};
float hangar_pos_look_t[8] = {0.7968f, 0.8972f, 0.0006f, 0.1605f, 0.3716f, 0.5319f, 0.6651f};
float hangar_slot_turn_rate[8] = {0.5f, 0.3f, 0.3f, 0.5f, 0.5f, 0.25f, 0.5f, 0.15f};
SND_CROSSFADE hangar_crossfade = {.fadeOutTime = 5000, .fadeInTime = 1500, .sgid = 3, .sid = 4, .volume = 122};
hal_vec3 hangar_listener_up = {.y = 1.0f};
hal_vec3 hangar_listener_dir = {.x = 1.0f};
ushort hangar_speech_slot2[4] = {117, 118, 119, 65535};
ushort hangar_speech_slot4[5] = {125, 126, 127, 128, 65535};
ushort hangar_speech_slot1[3] = {129, 130, 65535};
ushort hangar_speech_slot3[4] = {134, 135, 136, 65535};
ushort hangar_speech_slot0[3] = {120, 121, 65535};
ushort hangar_speech_slot5[4] = {131, 132, 133, 65535};
ushort hangar_speech_slot6[4] = {122, 123, 124, 65535};
ushort hangar_speech_slot7[1] = {65535};
ushort *hangar_slot_speech[8] = {
    hangar_speech_slot0, hangar_speech_slot1, hangar_speech_slot2, hangar_speech_slot3, hangar_speech_slot4,
    hangar_speech_slot5, hangar_speech_slot6, hangar_speech_slot7
};
uchar hangar_shadow_slot[8] = {3, 5, 2, 4, 1, 6, 7, 8};
uchar hangar_slot_shadow_mat[9] = {0, 4, 2, 0, 3, 1, 5, 9, 8};
hal_vec3 hangar_shadow_size[8] = {
    {.x = 3.5f, .z = 3.5f},
    {.x = 6.0f, .z = 5.0f},
    {.x = 6.0f, .z = 6.5f},
    {.x = 4.5f, .z = 8.0f},
    {.x = 3.5f, .z = 3.5f},
    {.x = 16.5f, .z = 14.5f},
    {.x = 3.5f, .z = 3.5f},
    {.x = 4.8f, .z = 6.5f}
};
BYTE hangar_title_color[4] = {225, 175, 0, 255};
BYTE hangar_text_color[4] = {215, 216, 215, 255};
BYTE hangar_shadow_color[4] = {255, 128, 128, 110};
char *hangar_level_names[20] = {
    "+e_tatooine", "+e_barkesh", "+e_chorax", "+e_corellia", "+e_kasan", "+e_jade", "+e_con", "+e_kile", "+e_kessel",
    "+e_kessel", "+e_taloraan", "+e_research", "+e_chandrila", "+e_volcano", "+e_bacta", "+e_calamari", "",
    "+e_dread", ""
};
uchar hangar_level_side[20] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1};
float hangar_level_planet_scale[20] = {
    1e+01f, 5.8f, 7.0f, 5.0f, 6.0f, 12.0f, 7.0f, 5.0f, 4.0f, 4.0f, 1e+01f, 6.2f, 5.5f, 7.5f, 7.0f, 14.0f, 1.0f, 4.0f,
    1.0f
};
hal_quad hangar_shadow_quads[4] = {
    {.flags = 142, .mode = 0xa0c9005, .verts = {0, 3, 4, 1}, .uv = {0, 0, 0, 2048, 4096, 2048, 4096}},
    {.flags = 142, .mode = 0xa0c9005, .verts = {1, 4, 5, 2}, .uv = {4096, 0, 4096, 2048, 0, 2048}},
    {.flags = 142, .mode = 0xa0c9005, .verts = {3, 6, 7, 4}, .uv = {0, 2048, 0, 4096, 4096, 4096, 4096, 2048}},
    {.flags = 142, .mode = 0xa0c9005, .verts = {4, 7, 8, 5}, .uv = {4096, 2048, 4096, 4096, 0, 4096, 0, 2048}}
};
uint hangar_fx_voice;
char model_name_buf[32];
float hangar_tie_dir;
float hangar_eye_move_t;
layer_pool *hangar_layer_pool;
uchar hangar_eye_route;
uchar hangar_active_slot;
uchar aim;
hal_light hangar_lights[1];
float hangar_eye_t;
hal_vec3 hangar_blend_rot;
float hangar_eye_speed;
uchar hangar_pos;
hal_vec3 hangar_eye_from;
float hangar_look_speed;
ushort hangar_transport1_id;
ushort hangar_xwing_id;
float hangar_fx_speed;
hal_vec3 hangar_blend_pos;
float hangar_text_opacity;
ushort object_count;
char hangar_weapon_text[4][48];
hal_vec3 hangar_look_from;
bool hangar_launch_requested;
ushort hangar_stars_id;
float hangar_look_t;
uchar hangar_player;
int hangar_result;
bool hangar_tie_unlocked;
hangar_obj *hangar_objs;
uchar hangar_saved_pos;
bool hangar_listener_added;
bool hangar_falcon_unlocked;
float hangar_dt;
hal_vec3 hangar_saved_look;
hal_vec3 hangar_watch_pos;
hal_vec3 hangar_camwatch[9];
uchar hangar_weapon_craft;
hal_vec3 hangar_camstart[8];
bool hangar_speech_cut;
uchar hangar_cur_pos;
uint hangar_seq;
float hangar_launch_t;
float hangar_shadow_y[8];
hal_view hangar_view;
fonts_fade *hangar_weapon_fade;
uint hangar_launch_seq;
fonts_fade *hangar_name_fade;
ushort hangar_pilot_anim;
hal_vec3 hangar_tie_look;
uchar hangar_look_route;
ushort hangar_transport2_id;
float hangar_look_move_t;
hal_vec3 hangar_eye;
float hangar_cam_pitch;
float hangar_cam_yaw;
float hangar_cam_roll;
ushort hangar_dummy_id;
float hangar_tie_t;
ushort hangar_num_objs;
speech_queue *hangar_speech;
hal_vec3 hangar_saved_eye;
bool hangar_speech_said[8];
hangar_camroute hangar_camroutes[6];
float hangar_clock;
ushort hangar_tie_inter_id;
ushort hangar_koelsch_id;
ushort hangar_roof_id;
float hangar_prompt_alpha;
hal_vec3 hangar_tie_eye;
float hangar_craft_height;
uint hangar_craft_mask;
SND_LISTENER hangar_listener;
uchar hangar_speech_slot;
bool hangar_show_koelsch;
float hangar_speech_delay;
ushort hangar_planet_id;
hal_vec3 hangar_look;
ushort hangar_pc_id;
uchar hangar_state;
hal_vec3 hangar_listener_pos;
l3d_dat *hangar_level;
uchar hangar_weapon_text_idx;
