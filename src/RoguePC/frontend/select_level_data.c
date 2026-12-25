/* select_level.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

BYTE select_level_prompt_color[4] = {225, 175, 0, 255};
BYTE select_level_text_color[4] = {215, 216, 215, 255};
BYTE select_level_green_color[4] = {145, 255, 145};
BYTE select_level_craft_locked_color[4] = {255, 110, 110};
uint select_level_glow_voice = 0xffffffffu;
float select_level_ship_scale_x[9] = {1.0f, 1.0f, 0.9f, 1.1f, 0.9f, 1.1f, 0.9f, 1.0f, 1.0f};
float select_level_ship_scale_y[9] = {1.0f, 1.0f, 0.9f, 0.9f, 0.9f, 1.1f, 0.7f, 0.9f, 1.0f};
layer_pos select_level_icon_layouts[8][8] = {
    {{.y = -16}},
    {{.y = -64}, {.y = 64}},
    {{.y = -64}, {.x = -64, .y = 64}, {.x = 64, .y = 64}},
    {{.x = -64, .y = -64}, {.x = 64, .y = -64}, {.x = -64, .y = 64}, {.x = 64, .y = 64}},
    {{.x = -64, .y = -64}, {.x = 64, .y = -64}, {.x = -128, .y = 64}, {.y = 64}, {.x = 128, .y = 64}},
    {{.x = -128, .y = -64}, {.y = -64}, {.x = 128, .y = -64}, {.x = -128, .y = 64}, {.y = 64}, {.x = 128, .y = 64}},
    {
        {.x = -128, .y = -64},
        {.y = -64},
        {.x = 128, .y = -64},
        {.x = -192, .y = 64},
        {.x = -64, .y = 64},
        {.x = 64, .y = 64},
        {.x = 192, .y = 64}
    },
    {
        {.x = -192, .y = -64},
        {.x = -64, .y = -64},
        {.x = 64, .y = -64},
        {.x = 192, .y = -64},
        {.x = -192, .y = 64},
        {.x = -64, .y = 64},
        {.x = 64, .y = 64},
        {.x = 192, .y = 64}
    }
};
layer_pool *select_level_layer_pool;
float select_level_view_angle;
float select_level_name_fade_dir;
layer *select_level_glitch_layer;
hal_light select_level_lights[4];
float select_level_hologram_open;
int select_level_result;
byte select_level_briefing_shown;
fonts_fade *select_level_prompt_fade;
select_level_beam select_level_beams[7];
int select_level_unread_int;
layer *select_level_picture_layer;
layer ship_layers[9];
byte select_level_shown_level;
byte select_level_in_briefing;
float select_level_view_bob;
backdrop *select_level_picture;
uint select_level_bridge_voice;
byte select_level_intro;
uchar select_level_player;
float select_level_dt;
float select_level_speech_timer;
ushort ShipImages[9];
char select_level_picture_name[40];
byte select_level_unread_byte;
byte curr_level;
l3d_dat *bridge_level;
layer select_level_glitch_layer_data;
float select_level_view_y;
float select_level_light_y;
layer_pos select_level_icon_pos[9];
uint select_level_seq_id;
fonts_glow *select_level_glow;
hal_view level_view;
float select_level_view_z;
byte select_level_force_cancel;
float select_level_name_alpha;
float select_level_glitch_timer;
fonts_fade *select_level_name_fade;
byte select_level_speech_queued;
uint select_level_selectable_levels;
byte select_level_prev_level;
byte select_level_skip_reload;
float select_level_hologram_time;
byte select_level_state;
float select_level_view_pitch;
byte select_level_transition;
speech_queue *select_level_speech;
float select_level_transition_time;
byte select_level_fade_in_pending;
float select_level_time;
float select_level_picture_alpha;
byte select_level_restart_glow;
byte select_level_confirmed;
float select_level_state_time;
sbyte select_level_hologram_fade_dir;
level_obj level_objs[4];
float select_level_text_opacity;
float select_level_hologram_fade;
