#include "rs3d_decls.h"

/* obj@0x4e5c60: the script of level k (20), which the program does not use: level_scripts ends with level j
   (19), and nothing else calls these hooks. The N64 build has the same script as row 20 of its table, for its
   AT-ST level, and that row tells which of the two empty functions is which hook. With counter 1 at 37 the
   script would complete the mission if counter 2 is at 15, or fail it if flag 4 is set, each a few seconds
   after a jingle. */

/* the songs of a music switch, as mission_SetMusic counts them */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif

/* Level k's start function: registers its one event and clears lvk_ended. Always returns 0. */
int __cdecl lvk_Init(void)
{
    mission_AddCondition(lvk_SetFlags10To24, 1, 1, 0, 0);
    lvk_ended = 0;
    return 0;
}

/* Level k's event, which lvk_Init registers for flag 1 being set: sets flags 10 to 24. */
void __cdecl lvk_SetFlags10To24(void)
{
    int flag;

    for (flag = 10; flag < 25; flag++) {
        mission_SetFlag(flag, 1);
    }
}

/* Level k's restart hook: does nothing and returns 0. */
int __cdecl lvk_Restart(void)
{
    return 0;
}

/* Level k's CalculateFriendliesSaved hook: does nothing and returns 0. */
int __cdecl lvk_CalculateFriendliesSaved(void)
{
    return 0;
}

/* Level k's per-frame objective check; dt, the frame time, is not used. With counter 1 at 37 it has the mission
   completed 5.5 seconds later if counter 2 is at 15, or else failed 4.5 seconds later if flag 4 is set; the calls
   after the one that starts either timer do nothing. Up to then each call also sets flag 3, if it is still 0,
   counter 3 is above 0 and counters 2 and 3 add up to 15. Always returns 0. */
int __cdecl lvk_CheckComplexObjectives(float dt)
{
    int counter_3;
    int counter_2;

    if (lvk_ended == 0) {
        if (mission_GetCounter(1) == 37 && mission_GetCounter(2) == 15) {
            lvk_ended = 1;
            mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
            mission_PlayJingle(0);
            mission_AddTimer(lvk_Complete, 5.5f);
        } else if (mission_GetCounter(1) == 37 && mission_GetFlag(4) == 1) {
            lvk_ended = 1;
            mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
            mission_PlayJingle(1);
            mission_AddTimer(lvk_Fail, 4.5f);
        }
        if (mission_GetFlag(3) == 0 && mission_GetCounter(3) > 0) {
            counter_3 = mission_GetCounter(3);
            counter_2 = mission_GetCounter(2);
            if (counter_3 == 15 - counter_2) {
                mission_SetFlag(3, 1);
            }
        }
    }
    return 0;
}

/* Level k's event 5.5 seconds after lvk_CheckComplexObjectives has found the level won: completes the mission. */
void __cdecl lvk_Complete(void)
{
    mission_Complete();
}

/* Level k's event 4.5 seconds after lvk_CheckComplexObjectives has found the level lost: fails the mission. */
void __cdecl lvk_Fail(void)
{
    mission_Fail();
}
