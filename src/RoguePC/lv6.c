#include "rs3d_decls.h"

/* lv6: the script of level 6, the Imperial Construction Yards. The mission is completed once counter 98 has
   stood at 6, which is objective 1, and counter 50 at 4; objectives 2 and 3 are not needed for it. It fails
   when one of the counters 34 to 39 is 1. The level counts no friendlies saved. */

/* the counter that completes objective 1, and what it has to reach */
#ifndef LV6_COUNTER_OBJECTIVE_1
#define LV6_COUNTER_OBJECTIVE_1 98
#endif
#ifndef LV6_OBJECTIVE_1_COUNT
#define LV6_OBJECTIVE_1_COUNT 6
#endif
/* the flag set as objective 1 is completed */
#ifndef LV6_FLAG_OBJECTIVE_1
#define LV6_FLAG_OBJECTIVE_1 98
#endif
/* the counter of the goals reached, which are objective 1 and counter 50 at 4, and their number */
#ifndef LV6_COUNTER_GOALS_DONE
#define LV6_COUNTER_GOALS_DONE 99
#endif
#ifndef LV6_NUM_GOALS
#define LV6_NUM_GOALS 2
#endif
/* set when the mission is reported as completed */
#ifndef LV6_FLAG_WON
#define LV6_FLAG_WON 11
#endif
/* voice lines, by the names of their clips */
#ifndef SPEECH_GR22I06
#define SPEECH_GR22I06 99
#endif
#ifndef SPEECH_LU00R05
#define SPEECH_LU00R05 257
#endif
#ifndef SPEECH_LU22I08
#define SPEECH_LU22I08 336
#endif
#ifndef SPEECH_GP00R08
#define SPEECH_GP00R08 662
#endif
#ifndef SPEECH_GR22I07
#define SPEECH_GR22I07 100
#endif
#ifndef SPEECH_GR22I11
#define SPEECH_GR22I11 101
#endif
/* the first song of a music switch, as mission_SetMusic counts them */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif

/* Starts level 6's script: sets the laser homing rate and registers the level's four events, three with voice lines
   on counters 20, 21 and 13, and the music on flag 127. Returns 0. */
int __cdecl lv6_Init(void)
{
    mission_SetLaserHomingRate(15.0f);
    mission_AddCondition(lv6_PlayGR22I06, 0, 0, 20, 1);
    mission_AddCondition(lv6_PlayLU22I08, 0, 0, 21, 1);
    mission_AddCondition(lv6_PlayGP00R08, 0, 0, 13, 1);
    mission_AddCondition(lv6_SetMusicLevelSettings, 127, 1, 0, 0);
    return 0;
}

/* The level's part in a restart: nothing. Returns 0. */
int __cdecl lv6_Restart(void)
{
    return 0;
}

/* The level's count of the friendlies saved: it keeps none and returns 0. */
int __cdecl lv6_CalculateFriendliesSaved(void)
{
    return 0;
}

/* Level 6's objective check; dt is not used. While one of counters 34 to 39 is 1 it fails the mission with a voice
   line and looks at nothing else. Otherwise it completes objective 1 as counter 98 stands at 6, objective 2 while
   flag 40 is set and objective 3 while flag 125 is. The mission is completed once objective 1 is and counter 50
   has been found at 4; objectives 2 and 3 are not asked for. Always returns 0. */
int __cdecl lv6_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(34) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }
    if (mission_GetCounter(35) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }
    if (mission_GetCounter(36) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }
    if (mission_GetCounter(37) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }
    if (mission_GetCounter(38) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }
    if (mission_GetCounter(39) == 1) {
        mission_Fail();
        mission_PlaySpeech(SPEECH_GR22I11);
        return 0;
    }

    if (mission_GetCounter(LV6_COUNTER_OBJECTIVE_1) == LV6_OBJECTIVE_1_COUNT && mission_GetFlag(LV6_FLAG_OBJECTIVE_1) == 0) {
        mission_SetFlag(LV6_FLAG_OBJECTIVE_1, 1);
        mission_AddCounter(LV6_COUNTER_GOALS_DONE, 1);
        mission_PlaySpeechDelayed(SPEECH_GR22I07, 0.0f);
        mission_CompleteObjective(1);
    }
    /* flag 99 keeps this goal from being counted twice */
    if (mission_GetCounter(50) == 4 && mission_GetFlag(99) == 0) {
        mission_SetFlag(99, 1);
        mission_AddCounter(LV6_COUNTER_GOALS_DONE, 1);
    }
    if (mission_GetFlag(40) == 1) {
        mission_CompleteObjective(2);
    }
    if (mission_GetFlag(125) == 1) {
        mission_CompleteObjective(3);
    }
    if (mission_GetCounter(LV6_COUNTER_GOALS_DONE) == LV6_NUM_GOALS && mission_GetFlag(LV6_FLAG_WON) == 0) {
        mission_SetFlag(LV6_FLAG_WON, 1);
        mission_Complete();
    }
    return 0;
}

/* The event of counter 20: queues two voice lines. */
void __cdecl lv6_PlayGR22I06(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR22I06, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R05, 1.6f);
}

/* The event of counter 21: queues a voice line. */
void __cdecl lv6_PlayLU22I08(void)
{
    mission_PlaySpeech(SPEECH_LU22I08);
}

/* The event of counter 13: queues a voice line. */
void __cdecl lv6_PlayGP00R08(void)
{
    mission_PlaySpeech(SPEECH_GP00R08);
}

/* The event of flag 127: queues the first song of the music switch MUSICRNG_LevelSettings. */
void __cdecl lv6_SetMusicLevelSettings(void)
{
    mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
}
