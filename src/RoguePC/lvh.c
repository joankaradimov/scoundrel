#include "rs3d_decls.h"

/* lvh: the script of level 17, the silver medals' bonus level. Flag 10 completes the mission, and a player
   who rises above LVH_CEILING_Y fails it at once. The rest is voice lines, and one cut scene, each for a
   game flag of its own; the script keeps no state besides flags and counters. */

/* game flags of this level */
#ifndef LVH_FLAG_COMPLETE
#define LVH_FLAG_COMPLETE 10 /* 1: the level is completed */
#endif
#ifndef LVH_FLAG_ABOVE_CEILING
#define LVH_FLAG_ABOVE_CEILING 100 /* set when the player climbed too high and the level was failed for it */
#endif

/* compared with mission_GetPlayerY, four times the craft's y; y points down */
#ifndef LVH_CEILING_Y
#define LVH_CEILING_Y (-0.3)
#endif

/* speech clip ids, by the clips' names */
#ifndef SPEECH_CH14I17
#define SPEECH_CH14I17 1
#endif
#ifndef SPEECH_CH14I21
#define SPEECH_CH14I21 2
#endif
#ifndef SPEECH_CH14I31
#define SPEECH_CH14I31 3
#endif
#ifndef SPEECH_HS14I16
#define SPEECH_HS14I16 141
#endif
#ifndef SPEECH_JA00R01
#define SPEECH_JA00R01 147
#endif
#ifndef SPEECH_JA00R04
#define SPEECH_JA00R04 150
#endif
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_LU14I18
#define SPEECH_LU14I18 317
#endif
#ifndef SPEECH_LU14I23
#define SPEECH_LU14I23 319
#endif
#ifndef SPEECH_LU15I05
#define SPEECH_LU15I05 322
#endif
#ifndef SPEECH_M100R01
#define SPEECH_M100R01 428
#endif
#ifndef SPEECH_WE00R19
#define SPEECH_WE00R19 486
#endif
#ifndef SPEECH_WE00R24
#define SPEECH_WE00R24 491
#endif
#ifndef SPEECH_WE00R29
#define SPEECH_WE00R29 496
#endif
#ifndef SPEECH_WE00R32
#define SPEECH_WE00R32 499
#endif
#ifndef SPEECH_WE00R36
#define SPEECH_WE00R36 503
#endif
#ifndef SPEECH_WE00R65
#define SPEECH_WE00R65 537
#endif
#ifndef SPEECH_WE13I04
#define SPEECH_WE13I04 558
#endif
#ifndef SPEECH_WE31I11
#define SPEECH_WE31I11 582
#endif
#ifndef SPEECH_GP52I01
#define SPEECH_GP52I01 692
#endif
#ifndef SPEECH_GP52I05
#define SPEECH_GP52I05 696
#endif
#ifndef MUSIC_SWITCH_CHOICE1
#define MUSIC_SWITCH_CHOICE1 1 /* the second song of a music switch, as mission_SetMusic counts them */
#endif

/* Level 17's Init hook: sets the laser homing rate and registers the level's eight events, each called once,
   when its game flag is 1. Always returns 0. */
int __cdecl lvh_Init(void)
{
    mission_SetLaserHomingRate(7.5f);
    mission_AddCondition(lvh_SetCamera01, 7, 1, 0, 0);
    mission_AddCondition(lvh_PlayGP52I01, 15, 1, 0, 0);
    mission_AddCondition(lvh_PlayJA00R01, 16, 1, 0, 0);
    mission_AddCondition(lvh_PlayWE00R24, 17, 1, 0, 0);
    mission_AddCondition(lvh_PlayWE13I04, 21, 1, 0, 0);
    mission_AddCondition(lvh_PlayWE00R36, 22, 1, 0, 0);
    mission_AddCondition(lvh_PlayWE31I11, 23, 1, 0, 0);
    mission_AddCondition(lvh_PlayWE00R65, 24, 1, 0, 0);
    return 0;
}

/* Level 17's Restart hook: does nothing and returns 0. */
int __cdecl lvh_Restart(void)
{
    return 0;
}

/* Level 17's CalculateFriendliesSaved hook: takes game counter 128 twice from 0 and reports the result as the
   friendlies saved. Always returns 0. */
int __cdecl lvh_CalculateFriendliesSaved(void)
{
    int lost;

    /* note: one counter read twice, and a total of 0: mission_SetFriendliesSaved raises a negative count to 0,
       so any counter from 0 up gives 0 friendlies saved */
    lost = mission_GetCounter(128) + mission_GetCounter(128);
    mission_SetFriendliesSaved(0 - lost);
    return 0;
}

/* Level 17's CheckComplexObjectives hook. The first time player 0 is above the ceiling it sets
   LVH_FLAG_ABOVE_CEILING, adds 1 to game counter 101, fails the level and queues the clips GP52I05 and WE00R29.
   Every other call completes the level if LVH_FLAG_COMPLETE is 1. dt is not used. Always returns 0. */
int __cdecl lvh_CheckComplexObjectives(float dt)
{
    if (mission_GetPlayerY() < LVH_CEILING_Y && mission_GetFlag(LVH_FLAG_ABOVE_CEILING) == 0) {
        mission_SetFlag(LVH_FLAG_ABOVE_CEILING, 1);
        mission_AddCounter(101, 1);
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GP52I05, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_WE00R29, 0.0f);
        return 0;
    }
    if (mission_GetFlag(LVH_FLAG_COMPLETE) == 1) {
        mission_Complete();
    }
    return 0;
}

/* Event of game flag 7: asks for the cut-scene camera "Cam_01", queues the clips HS14I16, LU14I18, CH14I17,
   CH14I21, CH14I31 and LU14I23, and asks for the song Choice1 of the level's music switch. */
void __cdecl lvh_SetCamera01(void)
{
    mission_SetCutSceneCamera("Cam_01");
    mission_PlaySpeechDelayed(SPEECH_HS14I16, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU14I18, 0.5f);
    mission_PlaySpeechDelayed(SPEECH_CH14I17, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_CH14I21, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_CH14I31, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU14I23, 0.0f);
    mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_CHOICE1);
}

/* Event of game flag 15: queues the clips GP52I01, LU15I05, WE00R19 and, 0.5 seconds behind them, LU00R25. */
void __cdecl lvh_PlayGP52I01(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP52I01, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU15I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R19, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.5f);
}

/* Event of game flag 16: queues the clips JA00R01 and, 3.5 seconds behind it, JA00R04. */
void __cdecl lvh_PlayJA00R01(void)
{
    mission_PlaySpeechDelayed(SPEECH_JA00R01, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_JA00R04, 3.5f);
}

/* Event of game flag 17: queues the clips WE00R24 and, 2.5 seconds behind it, M100R01. */
void __cdecl lvh_PlayWE00R24(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R24, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_M100R01, 2.5f);
}

/* Event of game flag 23: queues the clips WE31I11 and, 0.5 seconds behind it, LU00R25. */
void __cdecl lvh_PlayWE31I11(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE31I11, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.5f);
}

/* Event of game flag 21: queues the clip WE13I04, with a delay of 8 seconds. */
void __cdecl lvh_PlayWE13I04(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE13I04, 8.0f);
}

/* Event of game flag 22: queues the clips WE00R36 and WE00R32. */
void __cdecl lvh_PlayWE00R36(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R36, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R32, 0.0f);
}

/* Event of game flag 24: queues the clip WE00R65, with a delay of 8 seconds. */
void __cdecl lvh_PlayWE00R65(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R65, 8.0f);
}
