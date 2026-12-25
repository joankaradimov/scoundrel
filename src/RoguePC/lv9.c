#include "rs3d_decls.h"

/* lv9: the script of level 9, the second of the two on Kessel. Flag 13 completes the mission, counter 5
   above 0 fails it, and voice lines warn as the health of "Evac_Shuttle" goes down. Four long chains of
   timed events, each started by a counter, raise further counters at fixed intervals and end by setting flag
   20, 21, 22 or 23. */

/* the number lv9_CalculateFriendliesSaved takes the friendlies lost from */
#ifndef LV9_NUM_FRIENDLIES
#define LV9_NUM_FRIENDLIES 38
#endif

/* voice lines, by the names of their clips */
#ifndef SPEECH_CM14I27
#define SPEECH_CM14I27 7
#endif
#ifndef SPEECH_CM15I10
#define SPEECH_CM15I10 11
#endif
#ifndef SPEECH_CM26I05
#define SPEECH_CM26I05 18
#endif
#ifndef SPEECH_CM26I06
#define SPEECH_CM26I06 19
#endif
#ifndef SPEECH_CM26I07
#define SPEECH_CM26I07 20
#endif
#ifndef SPEECH_CM26I09
#define SPEECH_CM26I09 22
#endif
#ifndef SPEECH_CM26I10
#define SPEECH_CM26I10 23
#endif
#ifndef SPEECH_CM26I11
#define SPEECH_CM26I11 24
#endif
#ifndef SPEECH_CM26I17
#define SPEECH_CM26I17 27
#endif
#ifndef SPEECH_LU00R18
#define SPEECH_LU00R18 270
#endif
#ifndef SPEECH_WEBLC06
#define SPEECH_WEBLC06 594
#endif
#ifndef SPEECH_R2_02
#define SPEECH_R2_02 621
#endif
#ifndef SPEECH_GP26I01
#define SPEECH_GP26I01 747
#endif
#ifndef SPEECH_CM26I16
#define SPEECH_CM26I16 26
#endif
#ifndef SPEECH_CM26I18
#define SPEECH_CM26I18 28
#endif
#ifndef SPEECH_LU26I19
#define SPEECH_LU26I19 356
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_CM26I05b
#define SPEECH_CM26I05b 628
#endif
#ifndef SPEECH_GP00R11
#define SPEECH_GP00R11 665
#endif

/* Starts level 9's script: clears its state, sets the homing rate of the lasers, registers the level's events
   and hides objective 2. Always returns 0. */
int __cdecl lv9_Init(void)
{
    lv9_fail_done = 0;
    lv9_shuttle_warn1_done = 0;
    lv9_shuttle_warn2_done = 0;
    lv9_shuttle_warn3_done = 0;
    lv9_friendlies_lost = 0;
    mission_SetLaserHomingRate(7.5f);

    mission_AddCondition(lv9_SetFlag33, 0, 0, 1, 1);
    mission_AddCondition(lv9_PlayR2_02, 0, 0, 2, 1);
    mission_AddCondition(lv9_DelayCameraGenTimer, 0, 0, 3, 1);
    mission_AddCondition(lv9_StartCounter6Timer, 0, 0, 4, 1);
    mission_AddCondition(lv9_SetFlag121, 7, 1, 0, 0);
    mission_AddCondition(lv9_SetFlag122, 8, 1, 0, 0);
    mission_AddCondition(lv9_SetFlag123, 9, 1, 0, 0);
    mission_AddCondition(lv9_PlayCM26I10, 10, 1, 0, 0);
    mission_AddCondition(lv9_SetFlag124, 11, 1, 0, 0);
    mission_AddCondition(lv9_PlayCM15I10, 0, 0, 8, 1);
    mission_AddCondition(lv9_PlayCM14I27, 0, 0, 7, 3);
    mission_AddCondition(lv9_StartCounter16Timer, 0, 0, 7, 3);
    mission_AddCondition(lv9_StartCounter20Timer, 0, 0, 32, 1);
    mission_AddCondition(lv9_StartCounter24Timer, 0, 0, 11, 3);
    mission_AddCondition(lv9_StartCounter28Timer, 0, 0, 14, 3);
    mission_AddCondition(lv9_PlayGP00R11, 35, 1, 0, 0);
    mission_SetObjectiveHidden(1, 2);
    mission_AddCondition(lv9_SetFlag120, 2, 1, 0, 0);
    return 0;
}

/* The level's hook for a restart after a lost life: does nothing and returns 0. */
int __cdecl lv9_Restart(void)
{
    return 0;
}

/* Puts the friendlies saved into the level's statistics: LV9_NUM_FRIENDLIES less game counters 37 and 38, whose sum
   it leaves in lv9_friendlies_lost. Always returns 0. */
int __cdecl lv9_CalculateFriendliesSaved(void)
{
    lv9_friendlies_lost = mission_GetCounter(37) + mission_GetCounter(38);
    mission_SetFriendliesSaved(LV9_NUM_FRIENDLIES - lv9_friendlies_lost);
    return 0;
}

/* The level's check in each frame. Asks for the mission's end as failed, the first time it finds game counter 5
   above 0; asks for its end as completed, and marks objective 1 as completed, in each frame in which game flag 13 is
   set; and queues one speech clip each the first time it finds the health of "Evac_Shuttle" below 35, 15 and
   2 percent. dt is not used. Always returns 0. */
int __cdecl lv9_CheckComplexObjectives(float dt)
{
    if (lv9_fail_done == 0 && mission_GetCounter(5) >= 1) {
        lv9_fail_done = 1;
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_LU26I19, 0.0f);
    }

    if (mission_GetFlag(13) >= 1) {
        mission_Complete();
        mission_CompleteObjective(1);
    }

    if (mission_GetHealthPercent("Evac_Shuttle") < 35.0f && lv9_shuttle_warn1_done == 0) {
        lv9_shuttle_warn1_done = 1;
        mission_PlaySpeechDelayed(SPEECH_CM15I10, 0.0f);
    }
    if (mission_GetHealthPercent("Evac_Shuttle") < 15.0f && lv9_shuttle_warn2_done == 0) {
        lv9_shuttle_warn2_done = 1;
        mission_PlaySpeechDelayed(SPEECH_CM26I16, 0.0f);
    }
    if (mission_GetHealthPercent("Evac_Shuttle") < 2.0f && lv9_shuttle_warn3_done == 0) {
        lv9_shuttle_warn3_done = 1;
        mission_PlaySpeechDelayed(SPEECH_CM26I18, 0.0f);
    }
    return 0;
}

/* Event of game counter 1 reaching 1: queues a speech clip and sets game flags 15, 24 to 31 and 33. */
void __cdecl lv9_SetFlag33(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R18, 0.0f);
    mission_SetFlag(15, 1);
    mission_SetFlag(24, 1);
    mission_SetFlag(25, 1);
    mission_SetFlag(26, 1);
    mission_SetFlag(27, 1);
    mission_SetFlag(28, 1);
    mission_SetFlag(29, 1);
    mission_SetFlag(30, 1);
    mission_SetFlag(31, 1);
    mission_SetFlag(33, 1);
}

/* Event of game counter 2 reaching 1: queues two speech clips. */
void __cdecl lv9_PlayR2_02(void)
{
    mission_PlaySpeechDelayed(SPEECH_R2_02, 1.5f);
    mission_PlaySpeechDelayed(SPEECH_CM26I05, 0.0f);
}

/* Event of game counter 3 reaching 1: has lv9_StartCameraGenTimer called 1 second later. */
void __cdecl lv9_DelayCameraGenTimer(void)
{
    mission_AddTimer(lv9_StartCameraGenTimer, 1.0f);
}

/* Timed event, 1 second after lv9_DelayCameraGenTimer. If game flag 2 is clear and flag 6 set at that moment, queues
   two speech clips, has lv9_SetCameraGen called 5 seconds later, clears flag 33 and shows objective 2; else does
   nothing, and it is not tried again. */
void __cdecl lv9_StartCameraGenTimer(void)
{
    if (mission_GetFlag(2) == 0 && mission_GetFlag(6) == 1) {
        mission_PlaySpeechDelayed(SPEECH_CM26I06, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_WEBLC06, 0.0f);
        mission_AddTimer(lv9_SetCameraGen, 5.0f);
        mission_SetFlag(33, 0);
        mission_SetObjectiveHidden(0, 2);
    }
}

/* Timed event, 5 seconds after lv9_StartCameraGenTimer found its flags right: asks for the cut-scene camera
   "Camera_Gen" and sets game flags 32 and 14. */
void __cdecl lv9_SetCameraGen(void)
{
    mission_SetFlag(32, 1);
    mission_SetCutSceneCamera("Camera_Gen");
    mission_SetFlag(14, 1);
}

/* Event of game counter 4 reaching 1: has lv9_AddCounter6 called 4 seconds later. */
void __cdecl lv9_StartCounter6Timer(void)
{
    mission_AddTimer(lv9_AddCounter6, 4.0f);
}

/* Timed event, 4 seconds after lv9_StartCounter6Timer. If game flags 2 and 6 are both set at that moment, queues a
   speech clip, adds 1 to game counter 6, completes objective 2 and clears flag 33; else does nothing, and it is
   not tried again. */
void __cdecl lv9_AddCounter6(void)
{
    if (mission_GetFlag(2) == 1 && mission_GetFlag(6) == 1) {
        mission_PlaySpeechDelayed(SPEECH_CM26I07, 0.0f);
        mission_AddCounter(6, 1);
        mission_CompleteObjective(2);
        mission_SetFlag(33, 0);
    }
}

/* Event of game flag 7 being set: queues two speech clips, sets flag 121 and requests jingle 5. */
void __cdecl lv9_SetFlag121(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM26I09, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GP26I01, 2.0f);
    mission_SetFlag(121, 1);
    mission_PlayJingle(5);
}

/* Event of game flag 8 being set: lv9_SetFlag121 with flag 122. */
void __cdecl lv9_SetFlag122(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM26I09, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GP26I01, 2.0f);
    mission_SetFlag(122, 1);
    mission_PlayJingle(5);
}

/* Event of game flag 9 being set: queues the first of lv9_SetFlag121's two speech clips, sets flag 123 and requests
   jingle 5. */
void __cdecl lv9_SetFlag123(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM26I09, 0.0f);
    mission_SetFlag(123, 1);
    mission_PlayJingle(5);
}

/* Event of game flag 10 being set: queues a speech clip. */
void __cdecl lv9_PlayCM26I10(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM26I10, 0.0f);
}

/* Event of game flag 11 being set: queues a speech clip, sets flag 124 and requests jingle 7. */
void __cdecl lv9_SetFlag124(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM26I11, 0.0f);
    mission_SetFlag(124, 1);
    mission_PlayJingle(7);
}

/* Event of game counter 7 reaching 3: queues a speech clip, unless lv9_CheckComplexObjectives has already found the
   mission failed. */
void __cdecl lv9_PlayCM14I27(void)
{
    if (lv9_fail_done == 0) {
        mission_PlaySpeechDelayed(SPEECH_CM14I27, 0.0f);
    }
}

/* Event of game counter 8 reaching 1: queues two speech clips, the first of them the one that
   lv9_CheckComplexObjectives has for the shuttle's health below 35 percent. */
void __cdecl lv9_PlayCM15I10(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM15I10, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_CM26I17, 1.0f);
}

/* Event of game counter 7 reaching 3: starts a chain of timed events, lv9_AddCounter16 1 second later the first. */
void __cdecl lv9_StartCounter16Timer(void)
{
    mission_AddTimer(lv9_AddCounter16, 1.0f);
}

/* Timed event: adds 1 to game counter 16 and has lv9_AddCounter19 called 1 second later. */
void __cdecl lv9_AddCounter16(void)
{
    mission_AddCounter(16, 1);
    mission_AddTimer(lv9_AddCounter19, 1.0f);
}

/* Timed event: adds 1 to game counter 19 and has lv9_AddCounter17 called 13 seconds later. */
void __cdecl lv9_AddCounter19(void)
{
    mission_AddCounter(19, 1);
    mission_AddTimer(lv9_AddCounter17, 13.0f);
}

/* Timed event: adds 1 to game counter 17 and has lv9_AddCounter18 called 1 second later. */
void __cdecl lv9_AddCounter17(void)
{
    mission_AddCounter(17, 1);
    mission_AddTimer(lv9_AddCounter18, 1.0f);
}

/* Timed event: adds 1 to game counter 18 and has lv9_SetFlag20 called 15 seconds later. */
void __cdecl lv9_AddCounter18(void)
{
    mission_AddCounter(18, 1);
    mission_AddTimer(lv9_SetFlag20, 15.0f);
}

/* Timed event, the last of the chain that lv9_StartCounter16Timer starts: sets game flag 20. */
void __cdecl lv9_SetFlag20(void)
{
    mission_SetFlag(20, 1);
}

/* Game event that lv9_Init registers for counter 32 at 1 or more: queues speech clip 628
   and has lv9_AddCounter20 called a second later. */
void __cdecl lv9_StartCounter20Timer(void)
{
    mission_AddTimer(lv9_AddCounter20, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_CM26I05b, 0.0f);
}

/* Timed event: adds 1 to counter 20 and has lv9_AddCounter23 called a second later. */
void __cdecl lv9_AddCounter20(void)
{
    mission_AddCounter(20, 1);
    mission_AddTimer(lv9_AddCounter23, 1.0f);
}

/* Timed event: adds 1 to counter 23 and has lv9_AddCounter21 called 15 seconds later. */
void __cdecl lv9_AddCounter23(void)
{
    mission_AddCounter(23, 1);
    mission_AddTimer(lv9_AddCounter21, 15.0f);
}

/* Timed event: adds 1 to counter 21 and has lv9_AddCounter22 called a second later. */
void __cdecl lv9_AddCounter21(void)
{
    mission_AddCounter(21, 1);
    mission_AddTimer(lv9_AddCounter22, 1.0f);
}

/* Timed event: adds 1 to counter 22 and has lv9_SetFlag21 called 22 seconds later. */
void __cdecl lv9_AddCounter22(void)
{
    mission_AddCounter(22, 1);
    mission_AddTimer(lv9_SetFlag21, 22.0f);
}

/* Timed event: sets flag 21, the last step of the chain that lv9_StartCounter20Timer starts. */
void __cdecl lv9_SetFlag21(void)
{
    mission_SetFlag(21, 1);
}

/* Game event that lv9_Init registers for counter 11 at 3 or more: queues speech clip 7
   and has lv9_AddCounter24 called a second later. */
void __cdecl lv9_StartCounter24Timer(void)
{
    mission_AddTimer(lv9_AddCounter24, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_CM14I27, 0.0f);
}

/* Timed event: adds 1 to counter 24 and has lv9_AddCounter27 called a second later. */
void __cdecl lv9_AddCounter24(void)
{
    mission_AddCounter(24, 1);
    mission_AddTimer(lv9_AddCounter27, 1.0f);
}

/* Timed event: adds 1 to counter 27 and has lv9_AddCounter25 called 15 seconds later. */
void __cdecl lv9_AddCounter27(void)
{
    mission_AddCounter(27, 1);
    mission_AddTimer(lv9_AddCounter25, 15.0f);
}

/* Timed event: adds 1 to counter 25 and has lv9_AddCounter26 called a second later. */
void __cdecl lv9_AddCounter25(void)
{
    mission_AddCounter(25, 1);
    mission_AddTimer(lv9_AddCounter26, 1.0f);
}

/* Timed event: adds 1 to counter 26 and has lv9_SetFlag22 called 19 seconds later. */
void __cdecl lv9_AddCounter26(void)
{
    mission_AddCounter(26, 1);
    mission_AddTimer(lv9_SetFlag22, 19.0f);
}

/* Timed event: sets flag 22, the last step of the chain that lv9_StartCounter24Timer starts. */
void __cdecl lv9_SetFlag22(void)
{
    mission_SetFlag(22, 1);
}

/* Game event that lv9_Init registers for counter 14 at 3 or more: queues speech clip 7
   and has lv9_AddCounter28 called a second later. */
void __cdecl lv9_StartCounter28Timer(void)
{
    mission_AddTimer(lv9_AddCounter28, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_CM14I27, 0.0f);
}

/* Timed event: adds 1 to counter 28 and has lv9_AddCounter31 called a second later. */
void __cdecl lv9_AddCounter28(void)
{
    mission_AddCounter(28, 1);
    mission_AddTimer(lv9_AddCounter31, 1.0f);
}

/* Timed event: adds 1 to counter 31 and has lv9_AddCounter29 called 30 seconds later. */
void __cdecl lv9_AddCounter31(void)
{
    mission_AddCounter(31, 1);
    mission_AddTimer(lv9_AddCounter29, 30.0f);
}

/* Timed event: adds 1 to counter 29 and has lv9_AddCounter30 called a second later. */
void __cdecl lv9_AddCounter29(void)
{
    mission_AddCounter(29, 1);
    mission_AddTimer(lv9_AddCounter30, 1.0f);
}

/* Timed event: adds 1 to counter 30 and has lv9_SetFlag23 called 38 seconds later. */
void __cdecl lv9_AddCounter30(void)
{
    mission_AddCounter(30, 1);
    mission_AddTimer(lv9_SetFlag23, 38.0f);
}

/* Timed event: sets flag 23, the last step of the chain that lv9_StartCounter28Timer starts. */
void __cdecl lv9_SetFlag23(void)
{
    mission_SetFlag(23, 1);
}

/* Game event that lv9_Init registers for flag 35 at 1: queues the voice line GP00R11. */
void __cdecl lv9_PlayGP00R11(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP00R11, 0.0f);
}

/* Game event that lv9_Init registers for flag 2 at 1: sets flag 120. */
void __cdecl lv9_SetFlag120(void)
{
    mission_SetFlag(120, 1);
}
