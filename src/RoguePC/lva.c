#include "rs3d_decls.h"

/* lva: the script of level 10, Taloraan. The level has six goals, a count for each of counters 49, 50 and 53
   to 56; each one reached adds 1 to COUNTER_GOALS_DONE, and with all six the mission is completed. Counter
   51 at 10 fails it, after voice lines at 1, 4 and 7, of which the first says that the blue craft are
   civilians. The other events are voice lines, and the script keeps no state of its own. */

#ifndef COUNTER_GOALS_DONE
#define COUNTER_GOALS_DONE 99 /* the six lva_AddCounter99... events add 1 each */
#endif
#ifndef NUM_GOALS
#define NUM_GOALS 6
#endif
#ifndef COUNTER_FRIENDLIES_LOST
#define COUNTER_FRIENDLIES_LOST 115
#endif
#ifndef NUM_FRIENDLIES
#define NUM_FRIENDLIES 1
#endif

/* speech clips, by the names of their recordings */
#ifndef SPEECH_KM00R03
#define SPEECH_KM00R03 170 /* a warning about hitting friends */
#endif
#ifndef SPEECH_KM00R10
#define SPEECH_KM00R10 177 /* praise */
#endif
#ifndef SPEECH_KM00R15
#define SPEECH_KM00R15 182 /* a rebuke of the player's flying */
#endif
#ifndef SPEECH_KM00R29
#define SPEECH_KM00R29 196 /* an angry rebuke of Skywalker */
#endif
#ifndef SPEECH_KM25I20
#define SPEECH_KM25I20 229 /* praise for Skywalker */
#endif
#ifndef SPEECH_KM31I06
#define SPEECH_KM31I06 234 /* compares the place with Bespin */
#endif
#ifndef SPEECH_KM31I08
#define SPEECH_KM31I08 235 /* the answer to WE31I07: the Tibanna gas */
#endif
#ifndef SPEECH_KM31I10
#define SPEECH_KM31I10 236 /* the player is firing on civilians */
#endif
#ifndef SPEECH_KM31I12
#define SPEECH_KM31I12 237 /* a swarm attack from below */
#endif
#ifndef SPEECH_KM33I09
#define SPEECH_KM33I09 238 /* heavy Imperial activity */
#endif
#ifndef SPEECH_LU00R30
#define SPEECH_LU00R30 287 /* an order to stick to the objectives */
#endif
#ifndef SPEECH_LU25I11
#define SPEECH_LU25I11 345 /* the advanced lasers are found */
#endif
#ifndef SPEECH_LU31I05
#define SPEECH_LU31I05 359 /* the blue craft are civilians */
#endif
#ifndef SPEECH_WE00R63
#define SPEECH_WE00R63 535 /* a warning about hitting friends */
#endif
#ifndef SPEECH_WE00R68
#define SPEECH_WE00R68 540 /* praise for the shooting */
#endif
#ifndef SPEECH_WE00R69
#define SPEECH_WE00R69 541 /* praise */
#endif
#ifndef SPEECH_WE00R70
#define SPEECH_WE00R70 542 /* praise */
#endif
#ifndef SPEECH_WE31I07
#define SPEECH_WE31I07 580 /* trouble with the scanners */
#endif
#ifndef SPEECH_WE31I11
#define SPEECH_WE31I11 582 /* TIEs are coming in */
#endif
#ifndef SPEECH_ZE00R06
#define SPEECH_ZE00R06 601 /* praise */
#endif
#ifndef SPEECH_GR13I09
#define SPEECH_GR13I09 85 /* queued behind mission_Fail */
#endif

/* The level's Init hook: sets laser_homing_rate, for the lasers of the TIE fighters, and registers the level's 22 game
   events, each on a counter alone. Returns 0. */
int __cdecl lva_Init(void)
{
    mission_SetLaserHomingRate(7.5f);
    mission_AddCondition(lva_AddCounter99OnCounter50, 0, 0, 50, 9);
    mission_AddCondition(lva_AddCounter99OnCounter49, 0, 0, 49, 7);
    mission_AddCondition(lva_AddCounter99OnCounter53, 0, 0, 53, 10);
    mission_AddCondition(lva_AddCounter99OnCounter54, 0, 0, 54, 12);
    mission_AddCondition(lva_AddCounter99OnCounter55, 0, 0, 55, 9);
    mission_AddCondition(lva_AddCounter99OnCounter56, 0, 0, 56, 6);
    mission_AddCondition(lva_PlayWE00R68, 0, 0, 50, 3);
    mission_AddCondition(lva_PlayZE00R06, 0, 0, 55, 24);
    mission_AddCondition(lva_PlayKM31I10, 0, 0, 51, 4);
    mission_AddCondition(lva_PlayKM00R29OnCounter51, 0, 0, 51, 7);
    mission_AddCondition(lva_PlayLU31I05, 0, 0, 51, 1);
    mission_AddCondition(lva_PlayWE31I07, 0, 0, 40, 1);
    mission_AddCondition(lva_PlayKM31I06, 0, 0, 41, 1);
    mission_AddCondition(lva_PlayWE31I11, 0, 0, 45, 1);
    mission_AddCondition(lva_PlayKM33I09, 0, 0, 54, 12);
    mission_AddCondition(lva_PlayLU00R30, 0, 0, 100, 1);
    mission_AddCondition(lva_PlayWE00R63, 0, 0, 101, 1);
    mission_AddCondition(lva_PlayKM00R03OnCounter102, 0, 0, 102, 1);
    mission_AddCondition(lva_PlayKM00R15, 0, 0, 103, 1);
    mission_AddCondition(lva_PlayKM00R29OnCounter104, 0, 0, 104, 1);
    mission_AddCondition(lva_PlayKM00R03OnCounter105, 0, 0, 105, 1);
    mission_AddCondition(lva_PlayLU25I11, 0, 0, 116, 1);
    return 0;
}

/* The level's Restart hook, called after a lost life: nothing to do. Returns 0. */
int __cdecl lva_Restart(void)
{
    return 0;
}

/* The level's CalculateFriendliesSaved hook, called as the level is left: its one friendly counts as saved unless
   counter 115 has counted it as lost. Returns 0. */
int __cdecl lva_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(COUNTER_FRIENDLIES_LOST);
    mission_SetFriendliesSaved(NUM_FRIENDLIES - lost);
    return 0;
}

/* The level's CheckComplexObjectives hook, called in each frame the level is played: completes the mission once
   COUNTER_GOALS_DONE is at least 6, and fails it once counter 51 is at least 10, each with a speech clip. The
   two tests are independent. dt is not used. Returns 0. */
int __cdecl lva_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(COUNTER_GOALS_DONE) >= NUM_GOALS) {
        mission_Complete();
        mission_PlaySpeechDelayed(SPEECH_WE00R69, 0.0f);
    }
    if (mission_GetCounter(51) >= 10) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR13I09, 0.0f);
    }
    return 0;
}

/* Game event, once counter 100 is at least 1: queues clip LU00R30. */
void __cdecl lva_PlayLU00R30(void)
{
    mission_PlaySpeech(SPEECH_LU00R30);
}

/* Game event, once counter 101 is at least 1: queues clip WE00R63. */
void __cdecl lva_PlayWE00R63(void)
{
    mission_PlaySpeech(SPEECH_WE00R63);
}

/* Game event, once counter 102 is at least 1: queues clip KM00R03. */
void __cdecl lva_PlayKM00R03OnCounter102(void)
{
    mission_PlaySpeech(SPEECH_KM00R03);
}

/* Game event, once counter 103 is at least 1: queues clip KM00R15. */
void __cdecl lva_PlayKM00R15(void)
{
    mission_PlaySpeech(SPEECH_KM00R15);
}

/* Game event, once counter 104 is at least 1: queues clip KM00R29. */
void __cdecl lva_PlayKM00R29OnCounter104(void)
{
    mission_PlaySpeech(SPEECH_KM00R29);
}

/* Game event, once counter 105 is at least 1: queues clip KM00R03. */
void __cdecl lva_PlayKM00R03OnCounter105(void)
{
    mission_PlaySpeech(SPEECH_KM00R03);
}

/* Game event, once counter 50 is at least 9: queues clip WE00R70 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter50(void)
{
    mission_PlaySpeech(SPEECH_WE00R70);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 49 is at least 7: queues clip WE00R69 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter49(void)
{
    mission_PlaySpeech(SPEECH_WE00R69);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 53 is at least 10: queues clip KM25I20 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter53(void)
{
    mission_PlaySpeech(SPEECH_KM25I20);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 54 is at least 12: queues clip WE00R70 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter54(void)
{
    mission_PlaySpeech(SPEECH_WE00R70);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 55 is at least 9: queues clip KM00R10 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter55(void)
{
    mission_PlaySpeech(SPEECH_KM00R10);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 56 is at least 6: queues clip WE00R69 and counts one of the
   level's six goals as done. */
void __cdecl lva_AddCounter99OnCounter56(void)
{
    mission_PlaySpeech(SPEECH_WE00R69);
    mission_AddCounter(COUNTER_GOALS_DONE, 1);
}

/* Game event, once counter 50 is at least 3: queues clip WE00R68. */
void __cdecl lva_PlayWE00R68(void)
{
    mission_PlaySpeech(SPEECH_WE00R68);
}

/* Game event, once counter 55 is at least 24: queues clip ZE00R06. */
void __cdecl lva_PlayZE00R06(void)
{
    mission_PlaySpeech(SPEECH_ZE00R06);
}

/* Game event, once counter 51 is at least 4: queues clip KM31I10. The mission fails when the
   counter reaches 10. */
void __cdecl lva_PlayKM31I10(void)
{
    mission_PlaySpeech(SPEECH_KM31I10);
}

/* Game event, once counter 54 is at least 12: queues clip KM33I09, to start 1.5 s after the
   clip before it. lva_AddCounter99OnCounter54 has the same condition. */
void __cdecl lva_PlayKM33I09(void)
{
    mission_PlaySpeechDelayed(SPEECH_KM33I09, 1.5f);
}

/* Game event, once counter 51 is at least 1: queues clip LU31I05. The mission fails when the
   counter reaches 10. */
void __cdecl lva_PlayLU31I05(void)
{
    mission_PlaySpeech(SPEECH_LU31I05);
}

/* Game event, once counter 51 is at least 7: queues clip KM00R29. The mission fails when the
   counter reaches 10. */
void __cdecl lva_PlayKM00R29OnCounter51(void)
{
    mission_PlaySpeech(SPEECH_KM00R29);
}

/* Game event, once counter 41 is at least 1: queues clip KM31I06. */
void __cdecl lva_PlayKM31I06(void)
{
    mission_PlaySpeech(SPEECH_KM31I06);
}

/* Game event, once counter 40 is at least 1: queues clip WE31I07 and, to start 0.5 s after it,
   the answer KM31I08. */
void __cdecl lva_PlayWE31I07(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE31I07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_KM31I08, 0.5f);
}

/* Game event, once counter 45 is at least 1: queues clip WE31I11 and, to start 0.5 s after it,
   KM31I12. */
void __cdecl lva_PlayWE31I11(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE31I11, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_KM31I12, 0.5f);
}

/* Game event, once counter 116 is at least 1: queues clip LU25I11. */
void __cdecl lva_PlayLU25I11(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU25I11, 0.0f);
}
