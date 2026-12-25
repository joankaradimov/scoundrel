#include "rs3d_decls.h"

/* obj@0x469b70: ResetPlayers, with which GameLoop_InitLevel puts the player's record back to its start
   before the level's craft is created: an identity matrix, and player 0 as the one active player. It also
   clears the game loop's switches for the pause and the camera. */

#ifndef MAX_PLAYERS
#define MAX_PLAYERS 1
#endif

/* Resets the player slots before a level starts, marks player 0 active, and clears three switches of the
   game loop and four bytes that nothing reads: they are only ever stored zero, here and in
   GameLoop_InitLevel, which has cleared all seven right before the call. */
void __cdecl ResetPlayers(void)
{
    int i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        hal_mtx_SetIdentity(&players[i].craft.matrix);
        players[i].active = 0;
        players[i].craft.field_0x294 = 0;
        players[i].craft.field_0x298 = 0;
    }
    players[0].active = 1;
    game_loop_paused = false;
    UCHAR_00h_007051f4 = 0;
    game_loop_camera_hold = false;
    game_loop_free_camera = false;
    UCHAR_00h_00704ff6 = 0;
    UCHAR_00h_00705500 = 0;
    UCHAR_00h_00705130 = 0;
}
