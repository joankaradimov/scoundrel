#include "rs3d_decls.h"

/* level_script: calls the script of the level being played. Each level has four hooks in level_scripts,
   indexed by game_level, and the game loop calls them through here: Init when the level has been set up,
   CheckComplexObjectives in each frame while the mission is being played, Restart when the game goes on
   after a lost life, and CalculateFriendliesSaved when the level ends. What a hook returns is dropped. */

/* Calls the current level's script Init hook, dropping its result: how GameLoop_InitLevel starts the level's script. */
void __cdecl level_script_Init(void)
{
    level_scripts[game_level].Init();
}

/* Calls the current level's script Restart hook, dropping its result: GameLoop_UpdateRestart's call after a lost life. */
void __cdecl level_script_Restart(void)
{
    level_scripts[game_level].Restart();
}

/* Calls the current level's script CalculateFriendliesSaved hook, dropping its result: GameLoop_ExitLevel's tally. */
void __cdecl level_script_CalculateFriendliesSaved(void)
{
    level_scripts[game_level].CalculateFriendliesSaved();
}

/* Calls the current level's CheckComplexObjectives hook with the frame time, dropping its result: the per-frame check. */
void __cdecl level_script_CheckComplexObjectives(float dt)
{
    level_scripts[game_level].CheckComplexObjectives(dt);
}
