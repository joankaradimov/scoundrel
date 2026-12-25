#include "rs3d_decls.h"

/* lv4: the script of level 4, Gerrard V, around three Y-wings. Until flag 12 starts the cut scene, the steps
   of counter 31 damage one Y-wing after another; the cut scene then sends them on along the path
   "y_wing_intercity". The mission is completed once objective 3 is and counter 28 is above 0; counter 15 or
   16 at 3, or flag 26, fails it. */

/* ids of speech clips */
#ifndef SPEECH_CM14I27
#define SPEECH_CM14I27 7
#endif
#ifndef SPEECH_CM15I06
#define SPEECH_CM15I06 10
#endif
#ifndef SPEECH_CM15I10
#define SPEECH_CM15I10 11
#endif
#ifndef SPEECH_DA00R21
#define SPEECH_DA00R21 39
#endif
#ifndef SPEECH_DA00R22
#define SPEECH_DA00R22 40
#endif
#ifndef SPEECH_DA15I04
#define SPEECH_DA15I04 48
#endif
#ifndef SPEECH_DA15I07
#define SPEECH_DA15I07 49
#endif
#ifndef SPEECH_DA15I09
#define SPEECH_DA15I09 50
#endif
#ifndef SPEECH_DA15I11
#define SPEECH_DA15I11 51
#endif
#ifndef SPEECH_DA15I12
#define SPEECH_DA15I12 52
#endif
#ifndef SPEECH_LU00R02
#define SPEECH_LU00R02 254
#endif
#ifndef SPEECH_LU15I05
#define SPEECH_LU15I05 322
#endif
#ifndef SPEECH_WE15I03
#define SPEECH_WE15I03 568
#endif
#ifndef SPEECH_GP15I01
#define SPEECH_GP15I01 673
#endif
#ifndef SPEECH_GP15I02
#define SPEECH_GP15I02 674
#endif
#ifndef SPEECH_CM15I18
#define SPEECH_CM15I18 12
#endif
#ifndef SPEECH_LU15I08
#define SPEECH_LU15I08 323
#endif

/* Starts level 4's script, as its Init hook: clears the script's variables, registers its events and queues the
   first speech clip. Always returns 0. */
int __cdecl lv4_Init(void)
{
    lv4_objective3_done = 0;
    lv4_da15i07_done = 0;
    lv4_cm14i27_done = 0;
    lv4_cm15i10_ready = 0;
    lv4_ywing_uno_ready = 0;
    lv4_failed = 0;
    lv4_ywing_dos_done = 0;
    lv4_ywing_tres_done = 0;

    mission_AddCondition(lv4_PlayCM15I06, 10, 1, 0, 0);
    mission_AddCondition(lv4_PlayDA00R21, 30, 1, 0, 0);
    mission_AddCondition(lv4_PlayLU00R02, 2, 1, 0, 0);
    mission_AddCondition(lv4_SetCameraCut, 12, 1, 0, 0);
    mission_AddCondition(lv4_PlayCM15I10, 0, 0, 15, 1);
    mission_AddCondition(lv4_PlayDA15I11, 0, 0, 15, 2);
    mission_AddCondition(lv4_PlayDA15I12, 0, 0, 15, 3);
    mission_AddCondition(lv4_PlayDA00R22, 0, 0, 29, 2);
    mission_AddCondition(lv4_CompleteObjective3, 3, 1, 0, 0);
    mission_AddCondition(lv4_PlayDA15I09, 4, 1, 0, 0);
    mission_AddTimer(lv4_SetCM15I10Ready, 7.0f);

    mission_PlaySpeechDelayed(SPEECH_GP15I02, 2.0f);
    return 0;
}

/* Level 4's Restart hook, called after a lost life: does nothing and returns 0. The script's variables and
   events stay as they are. */
int __cdecl lv4_Restart(void)
{
    return 0;
}

/* Level 4's CalculateFriendliesSaved hook, called as the level is left: reports 6 less counters 40 and 15 as the
   number of friendlies saved. Always returns 0. */
int __cdecl lv4_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(40);
    lost += mission_GetCounter(15);
    mission_SetFriendliesSaved(6 - lost);
    return 0;
}

/* Level 4's CheckComplexObjectives hook, called by the game loop with the frame time, which it does not use:
   ends the mission as failed or completed, and takes the steps that wait for several flags, counters or variables
   at once. Always returns 0. */
int __cdecl lv4_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(16) >= 3) {
        mission_Fail();
    }
    if (mission_GetCounter(15) >= 3) {
        mission_Fail();
    }
    if (mission_GetCounter(28) >= 1 && lv4_objective3_done == 1) {
        mission_Complete();
        mission_CompleteObjective(1);
        mission_CompleteObjective(2);
    }

    if (mission_GetFlag(12) == 1 && mission_GetFlag(32) == 1 && lv4_da15i07_done == 0) {
        lv4_da15i07_done = 1;
        mission_PlaySpeechDelayed(SPEECH_DA15I07, 2.0f);
        mission_PlaySpeechDelayed(SPEECH_LU15I08, 0.5f);
    }
    if (mission_GetCounter(29) >= 3 && mission_GetCounter(30) >= 3 && lv4_cm14i27_done == 0) {
        lv4_cm14i27_done = 1;
        mission_PlaySpeech(SPEECH_CM14I27);
    }
    if (mission_GetFlag(26) == 1 && lv4_failed == 0) {
        lv4_failed = 1;
        mission_Fail();
        mission_PlaySpeech(SPEECH_CM15I18);
    }

    /* until flag 12 starts the cut scene, counter 31 at 1, 2, 3 and 5 takes one step each, once: a speech clip,
       then heavy damage to one Y-wing after another */
    if (mission_GetFlag(12) == 0 && mission_GetCounter(31) == 1 && lv4_cm15i10_ready == 1) {
        mission_PlaySpeechDelayed(SPEECH_CM15I10, 1.0f);
        mission_AddTimer(lv4_SetYWingUnoReady, 5.0f);
        lv4_cm15i10_ready = 0;
    }
    if (mission_GetFlag(12) == 0 && mission_GetCounter(31) == 2 && lv4_ywing_uno_ready == 1) {
        lv4_ywing_uno_ready = 0;
        mission_AddTimer(lv4_DamageYWingUno, 2.0f);
    }
    if (mission_GetFlag(12) == 0 && mission_GetCounter(31) == 3 && lv4_ywing_dos_done == 0) {
        lv4_ywing_dos_done = 1;
        mission_AddTimer(lv4_DamageYWingDos, 2.0f);
    }
    if (mission_GetFlag(12) == 0 && mission_GetCounter(31) == 5 && lv4_ywing_tres_done == 0) {
        lv4_ywing_tres_done = 1;
        mission_AddTimer(lv4_DamageYWingTres, 2.0f);
    }
    return 0;
}

/* Event of flag 10: queues clip CM15I06 with no delay of its own. */
void __cdecl lv4_PlayCM15I06(void)
{
    mission_PlaySpeech(SPEECH_CM15I06);
}

/* Event of counter 15 at 1: queues clip CM15I10, and GP15I01 behind it while counter 30 is below 3. */
void __cdecl lv4_PlayCM15I10(void)
{
    if (mission_GetCounter(30) >= 3) {
        mission_PlaySpeechDelayed(SPEECH_CM15I10, 1.0f);
    } else {
        mission_PlaySpeechDelayed(SPEECH_CM15I10, 1.0f);
        mission_PlaySpeechDelayed(SPEECH_GP15I01, 0.0f);
    }
}

/* Event of counter 15 at 2: queues clip DA15I11, and GP15I01 behind it while counter 30 is below 3. */
void __cdecl lv4_PlayDA15I11(void)
{
    if (mission_GetCounter(30) >= 3) {
        mission_PlaySpeechDelayed(SPEECH_DA15I11, 0.5f);
    } else {
        mission_PlaySpeechDelayed(SPEECH_DA15I11, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_GP15I01, 0.0f);
    }
}

/* Event of counter 15 at 3, the count at which lv4_CheckComplexObjectives fails the mission: queues clip
   DA15I12. */
void __cdecl lv4_PlayDA15I12(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA15I12, 1.0f);
}

/* Event of counter 29 at 2: queues clip DA00R22. */
void __cdecl lv4_PlayDA00R22(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA00R22, 0.75f);
}

/* Event of flag 30: queues clip DA00R21. */
void __cdecl lv4_PlayDA00R21(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA00R21, 1.0f);
}

/* Event of flag 12: asks for the cut scene of the camera "Cut_Camera", with three speech clips and jingle 3, and
   sets flag 111. Timers send the Y-wings onto their new path after 2 seconds and damage two TIE interceptors
   after 7. */
void __cdecl lv4_SetCameraCut(void)
{
    mission_SetCutSceneCamera("Cut_Camera");
    mission_PlaySpeechDelayed(SPEECH_WE15I03, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_DA15I04, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU15I05, 0.0f);
    mission_AddTimer(lv4_SwitchPathYWingIntercity, 2.0f);
    mission_AddTimer(lv4_DamageCutTieInt1, 7.0f);
    mission_PlayJingle(3);
    mission_SetFlag(111, 1);
}

/* Timer of lv4_SetCameraCut: moves the three Y-wings to the path "y_wing_intercity", each only if it is there and
   follows a path. */
void __cdecl lv4_SwitchPathYWingIntercity(void)
{
    mission_SwitchPath("Y_Wing_uno", "y_wing_intercity");
    mission_SwitchPath("Y_Wing_dos", "y_wing_intercity");
    mission_SwitchPath("Y_Wing_tres", "y_wing_intercity");
}

/* Timer of lv4_SetCameraCut: does 2 points of damage to each of "cut_tie_int1" and "cut_tie_int2". */
void __cdecl lv4_DamageCutTieInt1(void)
{
    mission_DamageObject("cut_tie_int1", 2);
    mission_DamageObject("cut_tie_int2", 2);
}

/* Event of flag 3: marks objective 3 as completed, which lv4_CheckComplexObjectives also waits for before it
   completes the mission, and queues clip DA00R21. */
void __cdecl lv4_CompleteObjective3(void)
{
    lv4_objective3_done = 1;
    mission_PlaySpeechDelayed(SPEECH_DA00R21, 2.0f);
    mission_CompleteObjective(3);
}

/* Event of flag 4: queues clip DA15I09. */
void __cdecl lv4_PlayDA15I09(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA15I09, 2.0f);
}

/* Event of flag 2: queues clip LU00R02. */
void __cdecl lv4_PlayLU00R02(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU00R02, 1.0f);
}

/* Timer of lv4_CheckComplexObjectives, 5 seconds after its step for counter 31 at 1: lets the step at 2, which
   damages "Y_Wing_uno", be taken. */
void __cdecl lv4_SetYWingUnoReady(void)
{
    lv4_ywing_uno_ready = 1;
}

/* Timer of lv4_Init, 7 seconds into the level: lets lv4_CheckComplexObjectives take its step for counter 31 at 1,
   which queues clip CM15I10. */
void __cdecl lv4_SetCM15I10Ready(void)
{
    lv4_cm15i10_ready = 1;
}

/* Timer of lv4_CheckComplexObjectives: does 211 points of damage to "Y_Wing_uno". */
void __cdecl lv4_DamageYWingUno(void)
{
    mission_DamageObject("Y_Wing_uno", 211);
}

/* Timer of lv4_CheckComplexObjectives: does 211 points of damage to "Y_Wing_dos". */
void __cdecl lv4_DamageYWingDos(void)
{
    mission_DamageObject("Y_Wing_dos", 211);
}

/* Timer of lv4_CheckComplexObjectives: does 211 points of damage to "Y_Wing_tres". */
void __cdecl lv4_DamageYWingTres(void)
{
    mission_DamageObject("Y_Wing_tres", 211);
}
