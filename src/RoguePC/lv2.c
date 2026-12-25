#include "rs3d_decls.h"

/* lv2: the script of level 2, the search for the Nonnah. The level has three variants, and once flag 128 is set the
   script picks one at random by setting flag 1, 2 or 3; each has its own flags and its own cut-scene camera. The
   mission fails when the variant's flag 7, 8 or 9 comes up before flag 99, or when counter 40 shows a loss,
   each time six seconds after a voice line is queued for it; it is completed once flags 31, 32, 33 and 99
   are all set. */

/* Game flags 1, 2 and 3 are this level's three variants: once flag 128 is set, the script sets one of
   them at random. Each variant has flags of its own; the ones named here are the script's, or are
   shared by the three. A flag that nothing here sets is set by code or data outside this file. */
#ifndef LV2_FLAG_VARIANT_FAILED
#define LV2_FLAG_VARIANT_FAILED 100 /* flag 7, 8 or 9 came before flag 99: a failure, after the pause */
#endif
#ifndef LV2_FLAG_FAILURE_PAUSE
#define LV2_FLAG_FAILURE_PAUSE 101 /* a failure's clip is queued: 6 seconds without a failure check */
#endif
#ifndef LV2_FLAG_OBJECTIVE_1_DONE
#define LV2_FLAG_OBJECTIVE_1_DONE 102
#endif
#ifndef LV2_FLAG_COUNTER_40_SPOKEN
#define LV2_FLAG_COUNTER_40_SPOKEN 109 /* counter 40 came above 0: a failure, after the pause */
#endif
#ifndef LV2_FLAG_VARIANT_CHOSEN
#define LV2_FLAG_VARIANT_CHOSEN 127
#endif
#ifndef LV2_TIMER_FAILURE_PAUSE
#define LV2_TIMER_FAILURE_PAUSE 7
#endif

/* the first song of a music switch, as mission_SetMusic counts them */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif

/* ids of speech clips, by the names of the clips */
#ifndef SPEECH_JA22I10
#define SPEECH_JA22I10 164
#endif
#ifndef SPEECH_LU00R17
#define SPEECH_LU00R17 269
#endif
#ifndef SPEECH_LU13I05
#define SPEECH_LU13I05 312
#endif
#ifndef SPEECH_LU13I10
#define SPEECH_LU13I10 313
#endif
#ifndef SPEECH_WE00R28
#define SPEECH_WE00R28 495
#endif
#ifndef SPEECH_WE00R34
#define SPEECH_WE00R34 501
#endif
#ifndef SPEECH_DA00R19
#define SPEECH_DA00R19 37
#endif
#ifndef SPEECH_GR13I07
#define SPEECH_GR13I07 83
#endif
#ifndef SPEECH_GR13I09
#define SPEECH_GR13I09 85
#endif
#ifndef SPEECH_GR13I12
#define SPEECH_GR13I12 86
#endif
#ifndef SPEECH_LU00R28
#define SPEECH_LU00R28 285
#endif
#ifndef SPEECH_WE00R16
#define SPEECH_WE00R16 483
#endif

/* Level 2's start: clears the three flags of the cut-scene cameras, sets the lasers' homing rate and game
   flag 32, registers the level's 16 game events and hides objective 3. Returns 0. */
int __cdecl lv2_Init(void)
{
    lv2_camera_01_started = 0;
    lv2_camera_02_started = 0;
    lv2_camera_03_started = 0;
    mission_SetLaserHomingRate(7.5f);
    mission_SetFlag(32, 1);
    mission_AddCondition(lv2_PlayJA22I10, 0, 0, 61, 1);
    mission_AddCondition(lv2_PlayLU13I10OnFlag4, 4, 1, 0, 0);
    mission_AddCondition(lv2_PlayLU13I10OnFlag5, 5, 1, 0, 0);
    mission_AddCondition(lv2_PlayLU13I10OnFlag6, 6, 1, 0, 0);
    mission_AddCondition(lv2_PlayWE00R34OnFlag64, 64, 1, 0, 0);
    mission_AddCondition(lv2_PlayWE00R34OnFlag65, 65, 1, 0, 0);
    mission_AddCondition(lv2_PlayWE00R34OnFlag66, 66, 1, 0, 0);
    mission_AddCondition(lv2_PlayLU13I05OnFlag1, 1, 1, 0, 0);
    mission_AddCondition(lv2_PlayLU13I05OnFlag2, 2, 1, 0, 0);
    mission_AddCondition(lv2_PlayLU13I05OnFlag3, 3, 1, 0, 0);
    mission_AddCondition(lv2_SetFlag110, 61, 1, 0, 0);
    mission_AddCondition(lv2_SetFlag111, 62, 1, 0, 0);
    mission_AddCondition(lv2_SetFlag112, 63, 1, 0, 0);
    mission_AddCondition(lv2_StartCamera04Timer, 0, 0, 11, 4);
    mission_AddCondition(lv2_StartCamera05Timer, 0, 0, 12, 4);
    mission_AddCondition(lv2_StartCamera06Timer, 0, 0, 13, 4);
    mission_SetObjectiveHidden(1, 3);
    return 0;
}

/* Level 2's restart hook, called after a lost life: does nothing and returns 0. */
int __cdecl lv2_Restart(void)
{
    return 0;
}

/* Level 2's hook at the level's exit: stores 1 less counter 40 as the number of friendlies saved. Returns 0. */
int __cdecl lv2_CalculateFriendliesSaved(void)
{
    mission_SetFriendliesSaved(1 - mission_GetCounter(40));
    return 0;
}

/* Level 2's check of each frame. It fails the mission, once a clip has been queued and 6 seconds have
   passed, where the chosen variant's flag 7, 8 or 9 comes up before flag 99, or counter 40 comes above
   0; it picks the variant, sets the variant's flags by mission timers 1 and 2, completes objectives 1 and
   2, shows objective 3, starts the cut scene of flag 99, and completes the mission once flags 31, 32, 33
   and 99 are all set. dt is not used. Returns 0. */
int __cdecl lv2_CheckComplexObjectives(float dt)
{
    if (mission_GetFlag(LV2_FLAG_FAILURE_PAUSE) == 1 && mission_GetTimer(LV2_TIMER_FAILURE_PAUSE) >= 6.0f) {
        mission_SetFlag(LV2_FLAG_FAILURE_PAUSE, 0);
    }

    if (mission_GetFlag(LV2_FLAG_FAILURE_PAUSE) == 0) {
        if (mission_GetFlag(1) == 1 && mission_GetFlag(99) == 0 && mission_GetFlag(7) == 1
            && mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 0) {
            mission_SetFlag(LV2_FLAG_VARIANT_FAILED, 1);
            mission_SetFlag(LV2_FLAG_FAILURE_PAUSE, 1);
            mission_SetTimer(LV2_TIMER_FAILURE_PAUSE, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GR13I09, 0.0f);
            return 0;
        }
        if (mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 1) {
            mission_Fail();
        }

        if (mission_GetFlag(2) == 1 && mission_GetFlag(99) == 0 && mission_GetFlag(8) == 1
            && mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 0) {
            mission_SetFlag(LV2_FLAG_VARIANT_FAILED, 1);
            mission_SetFlag(LV2_FLAG_FAILURE_PAUSE, 1);
            mission_SetTimer(LV2_TIMER_FAILURE_PAUSE, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GR13I09, 0.0f);
            return 0;
        }
        /* note: variant 3 alone is tested in an else of the failure; the result is the same */
        if (mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 1) {
            mission_Fail();
        } else {
            if (mission_GetFlag(3) == 1 && mission_GetFlag(99) == 0 && mission_GetFlag(9) == 1
                && mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 0) {
                mission_SetFlag(LV2_FLAG_VARIANT_FAILED, 1);
                mission_SetFlag(LV2_FLAG_FAILURE_PAUSE, 1);
                mission_SetTimer(LV2_TIMER_FAILURE_PAUSE, 0.0f);
                mission_PlaySpeechDelayed(SPEECH_GR13I09, 0.0f);
                return 0;
            }
        }
        if (mission_GetFlag(LV2_FLAG_VARIANT_FAILED) == 1) {
            mission_Fail();
        }

        if (mission_GetCounter(40) > 0 && mission_GetFlag(LV2_FLAG_COUNTER_40_SPOKEN) == 0) {
            mission_SetFlag(LV2_FLAG_COUNTER_40_SPOKEN, 1);
            mission_SetFlag(LV2_FLAG_FAILURE_PAUSE, 1);
            mission_SetTimer(LV2_TIMER_FAILURE_PAUSE, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GR13I12, 0.0f);
            return 0;
        }
        if (mission_GetFlag(LV2_FLAG_COUNTER_40_SPOKEN) == 1) {
            mission_Fail();
        }
    }

    if (mission_GetFlag(128) == 1 && mission_GetFlag(LV2_FLAG_VARIANT_CHOSEN) == 0) {
        mission_SetFlag(LV2_FLAG_VARIANT_CHOSEN, 1);
        mission_SetFlag(mission_GetRandom(3) + 1, 1);
    }

    /* The timers count from the level's start, or from where flag 31 is set below. */
    if (mission_GetFlag(59) == 0 && mission_GetTimer(1) >= 100.0f) {
        if (mission_GetFlag(1) == 1 && mission_GetFlag(7) == 0) {
            mission_SetFlag(21, 1);
            mission_SetFlag(59, 1);
            mission_SetObjectiveHidden(0, 3);
        }
        if (mission_GetFlag(2) == 1 && mission_GetFlag(8) == 0) {
            mission_SetFlag(22, 1);
            mission_SetFlag(59, 1);
            mission_SetObjectiveHidden(0, 3);
        }
        if (mission_GetFlag(3) == 1 && mission_GetFlag(9) == 0) {
            mission_SetFlag(23, 1);
            mission_SetFlag(59, 1);
            mission_SetObjectiveHidden(0, 3);
        }
    }

    if (mission_GetFlag(60) == 0 && mission_GetTimer(2) >= 60.0f) {
        if (mission_GetFlag(1) == 1) {
            mission_SetFlag(11, 1);
            mission_SetFlag(60, 1);
        }
        if (mission_GetFlag(2) == 1) {
            mission_SetFlag(12, 1);
            mission_SetFlag(60, 1);
        }
        if (mission_GetFlag(3) == 1) {
            mission_SetFlag(13, 1);
            mission_SetFlag(60, 1);
        }
    }

    if (mission_GetFlag(99) == 1 && mission_GetFlag(1) == 1 && lv2_camera_01_started == 0) {
        lv2_camera_01_started = 1;
        mission_SetCutSceneCamera("Camera_01");
        mission_CompleteObjective(2);
        lv2_ClearFlags110To112();
    }
    if (mission_GetFlag(99) == 1 && mission_GetFlag(2) == 1 && lv2_camera_02_started == 0) {
        lv2_camera_02_started = 1;
        mission_SetCutSceneCamera("Camera_02");
        mission_CompleteObjective(2);
        lv2_ClearFlags110To112();
    }
    if (mission_GetFlag(99) == 1 && mission_GetFlag(3) == 1 && lv2_camera_03_started == 0) {
        lv2_camera_03_started = 1;
        mission_SetCutSceneCamera("Camera_03");
        mission_CompleteObjective(2);
        lv2_ClearFlags110To112();
    }

    if (mission_GetFlag(31) == 0 && mission_GetFlag(1) == 1 && mission_GetFlag(4) == 1
        && mission_GetFlag(99) == 1) {
        mission_SetTimer(1, 0.0f);
        mission_SetTimer(2, 0.0f);
        mission_SetFlag(31, 1);
    }
    if (mission_GetFlag(4) == 1 && mission_GetFlag(LV2_FLAG_OBJECTIVE_1_DONE) == 0) {
        mission_SetFlag(LV2_FLAG_OBJECTIVE_1_DONE, 1);
        mission_CompleteObjective(1);
    }
    if (mission_GetFlag(31) == 0 && mission_GetFlag(2) == 1 && mission_GetFlag(5) == 1
        && mission_GetFlag(99) == 1) {
        mission_SetTimer(1, 0.0f);
        mission_SetTimer(2, 0.0f);
        mission_SetFlag(31, 1);
    }
    if (mission_GetFlag(5) == 1 && mission_GetFlag(LV2_FLAG_OBJECTIVE_1_DONE) == 0) {
        mission_SetFlag(LV2_FLAG_OBJECTIVE_1_DONE, 1);
        mission_CompleteObjective(1);
    }
    if (mission_GetFlag(31) == 0 && mission_GetFlag(3) == 1 && mission_GetFlag(6) == 1
        && mission_GetFlag(99) == 1) {
        mission_SetTimer(1, 0.0f);
        mission_SetTimer(2, 0.0f);
        mission_SetFlag(31, 1);
    }
    if (mission_GetFlag(6) == 1 && mission_GetFlag(LV2_FLAG_OBJECTIVE_1_DONE) == 0) {
        mission_SetFlag(LV2_FLAG_OBJECTIVE_1_DONE, 1);
        mission_CompleteObjective(1);
    }

    if (mission_GetFlag(31) == 1 && mission_GetFlag(32) == 1 && mission_GetFlag(33) == 1
        && mission_GetFlag(99) == 1) {
        mission_Complete();
    }
    return 0;
}

/* Clears game flags 110, 111 and 112, whose numbers lv2_cutscene_flags lists, and queues the EnterMusic
   song of the music switch MUSICRNG_LevelSettings. Called with each cut scene of flag 99. */
void __cdecl lv2_ClearFlags110To112(void)
{
    mission_SetFlags(lv2_cutscene_flags, 0);
    mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
}

/* Game event, once counter 61 is at least 1: queues the clip JA22I10. */
void __cdecl lv2_PlayJA22I10(void)
{
    mission_PlaySpeechDelayed(SPEECH_JA22I10, 0.0f);
}

/* Game event, once flag 4 is set: queues the clip LU13I10. */
void __cdecl lv2_PlayLU13I10OnFlag4(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I10, 0.0f);
}

/* Game event, once flag 5 is set: queues the clip LU13I10. */
void __cdecl lv2_PlayLU13I10OnFlag5(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I10, 0.0f);
}

/* Game event, once flag 6 is set: queues the clip LU13I10. */
void __cdecl lv2_PlayLU13I10OnFlag6(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I10, 0.0f);
}

/* Game event, once flag 64 is set: queues the clip WE00R34. */
void __cdecl lv2_PlayWE00R34OnFlag64(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R34, 0.0f);
}

/* Game event, once flag 65 is set: queues the clip WE00R34. */
void __cdecl lv2_PlayWE00R34OnFlag65(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R34, 0.0f);
}

/* Game event, once flag 66 is set: queues the clip WE00R34. */
void __cdecl lv2_PlayWE00R34OnFlag66(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R34, 0.0f);
}

/* Game event, once flag 1 is set, variant 1: queues the clips LU13I05 and WE00R28 and, a second after
   those, LU00R17. */
void __cdecl lv2_PlayLU13I05OnFlag1(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R17, 1.0f);
}

/* Game event, once flag 2 is set, variant 2: queues the clips LU13I05 and WE00R28 and, a second after
   those, LU00R17. */
void __cdecl lv2_PlayLU13I05OnFlag2(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R17, 1.0f);
}

/* Game event, once flag 3 is set, variant 3: queues the clips LU13I05 and WE00R28 and, a second after
   those, LU00R17. */
void __cdecl lv2_PlayLU13I05OnFlag3(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU13I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R17, 1.0f);
}

/* Game event, once flag 61 is set: queues the clips GR13I07, to start after 3 seconds, and DA00R19,
   half a second behind it, and sets flag 110. */
void __cdecl lv2_SetFlag110(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR13I07, 3.0f);
    mission_PlaySpeechDelayed(SPEECH_DA00R19, 0.5f);
    mission_SetFlag(110, 1);
}

/* Game event, once flag 62 is set: queues the clips GR13I07 and DA00R19 and sets flag 111. */
void __cdecl lv2_SetFlag111(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR13I07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_DA00R19, 0.0f);
    mission_SetFlag(111, 1);
}

/* Game event, once flag 63 is set: queues the clips GR13I07 and DA00R19 and sets flag 112. */
void __cdecl lv2_SetFlag112(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR13I07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_DA00R19, 0.0f);
    mission_SetFlag(112, 1);
}

/* Game event, once counter 11 is at least 4: has lv2_SetCamera04 called 1.5 seconds later. */
void __cdecl lv2_StartCamera04Timer(void)
{
    mission_AddTimer(lv2_SetCamera04, 1.5f);
}

/* Timed event of lv2_StartCamera04Timer: queues the clips LU00R28 and, half a second behind it, WE00R16, asks
   for the cut-scene camera Camera_04 and requests jingle 3. */
void __cdecl lv2_SetCamera04(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R16, 0.5f);
    mission_SetCutSceneCamera("Camera_04");
    mission_PlayJingle(3);
}

/* Game event, once counter 12 is at least 4: has lv2_SetCamera05 called 1.5 seconds later. */
void __cdecl lv2_StartCamera05Timer(void)
{
    mission_AddTimer(lv2_SetCamera05, 1.5f);
}

/* Timed event of lv2_StartCamera05Timer: queues the clips LU00R28 and, half a second behind it, WE00R16, asks
   for the cut-scene camera Camera_05 and requests jingle 3. */
void __cdecl lv2_SetCamera05(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R16, 0.5f);
    mission_SetCutSceneCamera("Camera_05");
    mission_PlayJingle(3);
}

/* Game event, once counter 13 is at least 4: has lv2_SetCamera06 called 1.5 seconds later. */
void __cdecl lv2_StartCamera06Timer(void)
{
    mission_AddTimer(lv2_SetCamera06, 1.5f);
}

/* Timed event of lv2_StartCamera06Timer: queues the clips LU00R28 and, half a second behind it, WE00R16, asks
   for the cut-scene camera Camera_06 and requests jingle 3. */
void __cdecl lv2_SetCamera06(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R28, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R16, 0.5f);
    mission_SetCutSceneCamera("Camera_06");
    mission_PlayJingle(3);
}
