/* craft.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int craft_damage_speech_ids[6] = {271, 272, 273, 275, 276, 277};
int craft_damage_speech_ids_level15[6] = {484, 503, 488, 545, 494, 546};
int craft_last_speech = -1;
bool craft_warn_health = 1;
float craft_slope_pitch_blend;
float craft_max_x;
float craft_max_z;
float craft_slope_roll_blend;
float craft_max_y;
float craft_min_x;
float craft_min_z;
float craft_min_y;
int craft_speech_once_ids[14];
craft_ff_effect craft_ff_effects[13];
uchar craft_speech_once_played[14];
float craft_speech_timer;
byte craft_selfdestruct_speech;
bool craft_auto_level;
int craft_extvel_ff_level;
player_craft *craft_shock_target;
