#include "rs3d_decls.h"

/* lv3: the script of level 3, Corellia. It leads through four objectives, hidden at first, mostly by timers:
   a counter that reaches its value starts one, and when it runs out a cut scene, voice lines and the next
   flags and counters follow. Counter 22 completes objectives 2 to 4 and the mission; flag 4, 18 or 21 fails
   it, each with its own voice lines. */

/* ids of speech clips, by the names of the clips */
#ifndef SPEECH_CH14I17
#define SPEECH_CH14I17 1
#endif
#ifndef SPEECH_CH14I21
#define SPEECH_CH14I21 2
#endif
#ifndef SPEECH_CH14I31
#define SPEECH_CH14I31 3
#endif
#ifndef SPEECH_CM14I13
#define SPEECH_CM14I13 4
#endif
#ifndef SPEECH_CM14I15
#define SPEECH_CM14I15 5
#endif
#ifndef SPEECH_CM14I27
#define SPEECH_CM14I27 7
#endif
#ifndef SPEECH_GR14I08
#define SPEECH_GR14I08 90
#endif
#ifndef SPEECH_GR14I11
#define SPEECH_GR14I11 91
#endif
#ifndef SPEECH_GR14I14
#define SPEECH_GR14I14 92
#endif
#ifndef SPEECH_GR14I26
#define SPEECH_GR14I26 93
#endif
#ifndef SPEECH_HS14I16
#define SPEECH_HS14I16 141
#endif
#ifndef SPEECH_HS14I19
#define SPEECH_HS14I19 142
#endif
#ifndef SPEECH_HS14I22
#define SPEECH_HS14I22 143
#endif
#ifndef SPEECH_LU00R05
#define SPEECH_LU00R05 257
#endif
#ifndef SPEECH_LU00R07
#define SPEECH_LU00R07 259
#endif
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_LU00R37
#define SPEECH_LU00R37 294
#endif
#ifndef SPEECH_LU00R38
#define SPEECH_LU00R38 295
#endif
#ifndef SPEECH_LU14I10
#define SPEECH_LU14I10 316
#endif
#ifndef SPEECH_LU14I18
#define SPEECH_LU14I18 317
#endif
#ifndef SPEECH_LU21I22
#define SPEECH_LU21I22 331
#endif
#ifndef SPEECH_LU23I07
#define SPEECH_LU23I07 342
#endif
#ifndef SPEECH_WE00R19
#define SPEECH_WE00R19 486
#endif
#ifndef SPEECH_WE00R21
#define SPEECH_WE00R21 488
#endif
#ifndef SPEECH_WE00R28
#define SPEECH_WE00R28 495
#endif
#ifndef SPEECH_WE14I06
#define SPEECH_WE14I06 563
#endif
#ifndef SPEECH_WE14I07
#define SPEECH_WE14I07 564
#endif
#ifndef SPEECH_WE14I09
#define SPEECH_WE14I09 565
#endif
#ifndef SPEECH_WE14I12
#define SPEECH_WE14I12 566
#endif
#ifndef SPEECH_WE11C02b
#define SPEECH_WE11C02b 629
#endif
#ifndef SPEECH_WE14I04B
#define SPEECH_WE14I04B 653
#endif
#ifndef SPEECH_GP14I01
#define SPEECH_GP14I01 670
#endif
#ifndef SPEECH_GP14I02
#define SPEECH_GP14I02 671
#endif
#ifndef SPEECH_GP00R15
#define SPEECH_GP00R15 755
#endif
#ifndef SPEECH_CM14I25
#define SPEECH_CM14I25 6
#endif
#ifndef SPEECH_GR13I12
#define SPEECH_GR13I12 86
#endif
#ifndef SPEECH_LU14I28
#define SPEECH_LU14I28 320
#endif
#ifndef SPEECH_WE14I24
#define SPEECH_WE14I24 567
#endif

/* Starts the script of level 3: clears its two globals, sets the homing rate of the lasers, registers the level's
   17 conditions and hides its four objectives. Returns 0. */
int __cdecl lv3_Init(void)
{
    lv3_failed = 0;
    lv3_friendlies_lost = 0;
    mission_SetLaserHomingRate(7.5f);

    /* function, flag, its state, counter, its least value; flag 0 and counter 0 stand for no test */
    mission_AddCondition(lv3_StartCameraHLShuttleTimer, 0, 0, 25, 2);
    mission_AddCondition(lv3_PlayGP00R15, 26, 1, 0, 0);
    mission_AddCondition(lv3_PlayLU00R37, 28, 1, 0, 0);
    mission_AddCondition(lv3_SetFlag17, 0, 0, 18, 2);
    mission_AddCondition(lv3_PlayLU14I10, 0, 0, 5, 1);
    mission_AddCondition(lv3_StartCameraGvtBldgTimer, 0, 0, 29, 6);
    mission_AddCondition(lv3_SetFlag33, 0, 0, 3, 1);
    mission_AddCondition(lv3_PlayWE11C02b, 0, 0, 4, 1);
    mission_AddCondition(lv3_PlayWE14I06, 0, 0, 10, 1);
    mission_AddCondition(lv3_AddCounter17, 0, 0, 14, 4);
    mission_AddCondition(lv3_AddCounter20, 17, 1, 0, 0);
    mission_AddCondition(lv3_StartFlag40Timer, 0, 0, 19, 8);
    mission_AddCondition(lv3_AddCounter24, 0, 0, 21, 2);
    mission_AddCondition(lv3_DamageGvtBldgMainOnFlag36, 36, 1, 0, 0);
    mission_AddCondition(lv3_DamageTechCenterMain, 37, 1, 0, 0);
    mission_AddCondition(lv3_DamageGvtBldgMainOnFlag38, 38, 1, 0, 0);

    mission_SetObjectiveHidden(1, 1);
    mission_SetObjectiveHidden(1, 2);
    mission_SetObjectiveHidden(1, 3);
    mission_SetObjectiveHidden(1, 4);

    mission_AddCondition(lv3_ClearFlag111, 0, 0, 111, 3);
    return 0;
}

/* The level's hook for a restart after a lost craft: does nothing. Returns 0. */
int __cdecl lv3_Restart(void)
{
    return 0;
}

/* Puts 100 less the sum of counters 27 and 28 into the level's statistics as the friendlies saved, and keeps the
   sum in lv3_friendlies_lost. Returns 0. */
int __cdecl lv3_CalculateFriendliesSaved(void)
{
    int counter_27;
    int counter_28;

    counter_27 = mission_GetCounter(27);
    counter_28 = mission_GetCounter(28);
    lv3_friendlies_lost = counter_27 + counter_28;
    mission_SetFriendliesSaved(100 - lv3_friendlies_lost);
    return 0;
}

/* The level's check of each frame in which it is played; dt is not used. Flag 4, 18 or 21 fails the mission, each
   with its own speech, and the first of them to do so sets lv3_failed, which keeps the others from it. Counter 22 at
   1 or more completes objectives 2 to 4 and the mission. Returns 0. */
int __cdecl lv3_CheckComplexObjectives(float dt)
{
    if (mission_GetFlag(4) >= 1 && lv3_failed == 0) {
        lv3_failed = 1;
        mission_Fail();
        mission_DamageObject("Han_Solo_Stationary", 99999);
        mission_DamageObject("Rieekan_Shuttle_Stationary", 99999);
        mission_PlaySpeechDelayed(SPEECH_LU14I28, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I22, 0.5f);
    }
    if (mission_GetFlag(18) >= 1 && lv3_failed == 0) {
        lv3_failed = 1;
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE14I24, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_CM14I25, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 0.5f);
    }
    /* note: lv3_failed is not tested here, so a call that fails the mission can ask for its completion too */
    if (mission_GetCounter(22) >= 1) {
        mission_CompleteObjective(2);
        mission_CompleteObjective(3);
        mission_CompleteObjective(4);
        mission_Complete();
        mission_PlaySpeechDelayed(SPEECH_CM14I27, 0.0f);
    }
    if (mission_GetFlag(21) >= 1 && lv3_failed == 0) {
        lv3_failed = 1;
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR13I12, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 0.5f);
    }
    return 0;
}

/* Counter 29 has reached 6: lv3_SetCameraGvtBldg follows in 3 seconds. */
void __cdecl lv3_StartCameraGvtBldgTimer(void)
{
    mission_AddTimer(lv3_SetCameraGvtBldg, 3.0f);
}

/* Completes objective 1 and shows objective 2, with the cut-scene camera Camera_Gvt_Bldg and two speech clips. Adds 6
   to counter 1 and 1 to counter 13, and sets flags 6, 39 and 110; flag 6 is cleared again in 2 seconds. */
void __cdecl lv3_SetCameraGvtBldg(void)
{
    mission_AddCounter(1, 6);
    mission_SetFlag(6, 1);
    mission_SetFlag(39, 1);
    mission_SetCutSceneCamera("Camera_Gvt_Bldg");
    mission_PlaySpeechDelayed(SPEECH_GR14I08, 0.5f);
    mission_PlaySpeechDelayed(SPEECH_WE14I09, 0.0f);
    mission_AddCounter(13, 1);
    mission_AddTimer(lv3_ClearFlag6, 2.0f);
    mission_CompleteObjective(1);
    mission_SetObjectiveHidden(0, 2);
    mission_SetFlag(110, 1);
}

/* Clears flag 6, 2 seconds after lv3_SetCameraGvtBldg set it. */
void __cdecl lv3_ClearFlag6(void)
{
    mission_SetFlag(6, 0);
}

/* Counter 3 has reached 1: queues a speech clip and sets flag 33; lv3_AddCounter12 follows in 6 seconds. */
void __cdecl lv3_SetFlag33(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R05, 0.0f);
    mission_AddTimer(lv3_AddCounter12, 6.0f);
    mission_SetFlag(33, 1);
}

/* Shows objective 1, queues four speech clips and adds 1 to counter 12. */
void __cdecl lv3_AddCounter12(void)
{
    mission_SetObjectiveHidden(0, 1);
    mission_PlaySpeechDelayed(SPEECH_WE14I04B, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.2f);
    mission_PlaySpeechDelayed(SPEECH_LU00R07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R28, 0.0f);
    mission_AddCounter(12, 1);
}

/* Counter 4 has reached 1: queues two speech clips. */
void __cdecl lv3_PlayWE11C02b(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE11C02b, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE14I07, 0.0f);
}

/* Counter 10 has reached 1: queues a speech clip. */
void __cdecl lv3_PlayWE14I06(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE14I06, 0.0f);
}

/* Counter 5 has reached 1: queues two speech clips, the second to start 2.5 seconds after the first has
   ended. */
void __cdecl lv3_PlayLU14I10(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU14I10, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GR14I11, 2.5f);
}

/* Counter 19 has reached 8: lv3_SetFlag40 follows in 3 seconds. */
void __cdecl lv3_StartFlag40Timer(void)
{
    mission_AddTimer(lv3_SetFlag40, 3.0f);
}

/* Shows objective 3, queues two speech clips and sets flag 40; lv3_SetCameraCM1 follows in 5 seconds. */
void __cdecl lv3_SetFlag40(void)
{
    mission_AddTimer(lv3_SetCameraCM1, 5.0f);
    mission_PlaySpeechDelayed(SPEECH_CM14I13, 0.5f);
    mission_PlaySpeechDelayed(SPEECH_WE14I12, 0.5f);
    mission_SetObjectiveHidden(0, 3);
    mission_SetFlag(40, 1);
}

/* Asks for the cut-scene camera Camera_CM_1 and jingle 3, adds 1 to counter 15, sets flags 8 and 111 and clears flag
   110; lv3_SetFlag9 follows in 8 seconds. */
void __cdecl lv3_SetCameraCM1(void)
{
    mission_SetCutSceneCamera("Camera_CM_1");
    mission_AddCounter(15, 1);
    mission_SetFlag(8, 1);
    mission_AddTimer(lv3_SetFlag9, 8.0f);
    mission_SetFlag(110, 0);
    mission_SetFlag(111, 1);
    mission_PlayJingle(3);
}

/* Sets flag 9 and clears flag 8, 8 seconds after lv3_SetCameraCM1 set flag 8. */
void __cdecl lv3_SetFlag9(void)
{
    mission_SetFlag(9, 1);
    mission_SetFlag(8, 0);
}

/* Counter 14 has reached 4: queues a speech clip and adds 1 to counter 17; lv3_SetCameraSoloNew follows in 5
   seconds. */
void __cdecl lv3_AddCounter17(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR14I14, 0.0f);
    mission_AddCounter(17, 1);
    mission_AddTimer(lv3_SetCameraSoloNew, 5.0f);
}

/* Asks for the cut-scene camera Camera_Solo_New, queues seven speech clips, sets flags 11 and 12 and clears flag 111.
   Four timers follow it: jingle 5 in 6 seconds, flag 16 in 15, flag 31 in 16 and one more clip in 20. */
void __cdecl lv3_SetCameraSoloNew(void)
{
    mission_SetFlag(11, 1);
    mission_SetFlag(12, 1);
    mission_SetCutSceneCamera("Camera_Solo_New");
    mission_PlaySpeechDelayed(SPEECH_WE00R21, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE00R19, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU23I07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_HS14I16, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_CH14I17, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU14I18, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_HS14I19, 0.0f);
    mission_AddTimer(lv3_SetFlag16, 15.0f);
    mission_AddTimer(lv3_SetFlag31, 16.0f);
    mission_AddTimer(lv3_PlayGP14I02, 20.0f);
    mission_SetFlag(111, 0);
    mission_AddTimer(lv3_PlayJingle5, 6.0f);
}

/* Requests jingle 5, 6 seconds after lv3_SetCameraSoloNew. */
void __cdecl lv3_PlayJingle5(void)
{
    mission_PlayJingle(5);
}

/* Sets flag 31, 16 seconds after lv3_SetCameraSoloNew. */
void __cdecl lv3_SetFlag31(void)
{
    mission_SetFlag(31, 1);
}

/* Sets flag 16, 15 seconds after lv3_SetCameraSoloNew. */
void __cdecl lv3_SetFlag16(void)
{
    mission_SetFlag(16, 1);
}

/* Flag 17 is set: queues three speech clips and adds 1 to counter 20. */
void __cdecl lv3_AddCounter20(void)
{
    mission_PlaySpeechDelayed(SPEECH_CH14I31, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_CH14I21, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_HS14I22, 0.0f);
    mission_AddCounter(20, 1);
}

/* Counter 18 has reached 2: sets flag 17, for which lv3_AddCounter20 waits. */
void __cdecl lv3_SetFlag17(void)
{
    mission_SetFlag(17, 1);
}

/* Counter 25 has reached 2: lv3_SetCameraHLShuttle follows in 3 seconds. */
void __cdecl lv3_StartCameraHLShuttleTimer(void)
{
    mission_AddTimer(lv3_SetCameraHLShuttle, 3.0f);
}

/* Asks for the cut-scene camera Camera_HL_Shuttle, queues a speech clip, sets flags 19, 20 and 111 and adds 1 to
   counters 23 and 6. */
void __cdecl lv3_SetCameraHLShuttle(void)
{
    mission_SetFlag(19, 1);
    mission_SetFlag(20, 1);
    mission_AddCounter(23, 1);
    mission_SetCutSceneCamera("Camera_HL_Shuttle");
    mission_PlaySpeechDelayed(SPEECH_CM14I15, 0.0f);
    mission_AddCounter(6, 1);
    mission_SetFlag(111, 1);
}

/* Counter 21 has reached 2: shows objective 4, queues a speech clip and adds 1 to counter 24. */
void __cdecl lv3_AddCounter24(void)
{
    mission_AddCounter(24, 1);
    mission_PlaySpeechDelayed(SPEECH_GP14I01, 0.0f);
    mission_SetObjectiveHidden(0, 4);
}

/* Flag 26 is set: queues a speech clip with a delay of 2 seconds. */
void __cdecl lv3_PlayGP00R15(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP00R15, 2.0f);
}

/* Queues a speech clip, 20 seconds after lv3_SetCameraSoloNew. */
void __cdecl lv3_PlayGP14I02(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP14I02, 0.0f);
}

/* Flag 28 is set: queues two speech clips. */
void __cdecl lv3_PlayLU00R37(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R37, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R38, 0.0f);
}

/* Flag 36 is set: does 15000 damage to the level's object GVT_BLDG_main, as lv3_DamageGvtBldgMainOnFlag38 does. */
void __cdecl lv3_DamageGvtBldgMainOnFlag36(void)
{
    mission_DamageObject("GVT_BLDG_main", 15000);
}

/* Flag 37 is set: does 13000 damage to the level's object Tech_Center_Main. */
void __cdecl lv3_DamageTechCenterMain(void)
{
    mission_DamageObject("Tech_Center_Main", 13000);
}

/* Flag 38 is set: does 15000 damage to the level's object GVT_BLDG_main, as lv3_DamageGvtBldgMainOnFlag36 does. */
void __cdecl lv3_DamageGvtBldgMainOnFlag38(void)
{
    mission_DamageObject("GVT_BLDG_main", 15000);
}

/* Counter 111 has reached 3: clears flag 111. */
void __cdecl lv3_ClearFlag111(void)
{
    mission_SetFlag(111, 0);
}
