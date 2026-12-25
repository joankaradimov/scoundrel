/* GameLoop.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

game_loop_request game_loop_requests[10] = {
    {.id = 4, .handler = GameLoop_BeginPause},
    {.id = 5, .handler = GameLoop_EndPause},
    {.id = 6, .handler = GameLoop_BeginCutScene},
    {.id = 1, .handler = GameLoop_BeginMissionEnd},
    {.id = 2, .handler = GameLoop_BeginMissionEnd},
    {.id = 3, .handler = GameLoop_BeginMissionEnd},
    {.id = 7, .handler = GameLoop_EndCutScene},
    {.handler = GameLoop_BeginExit},
    {.id = 8, .handler = GameLoop_EndJingle},
    {.id = 255}
};
char *player_craft_names[10] = {
    "xwing", "ywing", "awing", "vwing", "snowspeeder", "falcon", "tieinter", "t16", "koelsch"
};
message_handler_fn player_craft_handlers[9] = {
    xwing_Handler, ywing_Handler, awing_Handler, vwing_Handler, speeder_Handler, falcon_Handler, interceptor_Handler,
    t16_Handler, naboo_Handler
};
hal_vec3 game_loop_zero_vec;
int game_loop_black_frames;
float mission_timers[8];
byte game_loop_phase;
uint game_loop_flags;
game_loop_state_id game_loop_state;
byte game_loop_pause_set_bit8;
float game_loop_timer;
char game_loop_debug_text[92];
int game_counters[129];
hal_vec3 game_world_center;
byte game_flags[129];
uchar UCHAR_00h_00705500;
int game_loop_frames;
