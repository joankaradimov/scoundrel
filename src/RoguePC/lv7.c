#include "rs3d_decls.h"

/* lv7: the script of level 7, Kile II. Each of the three objectives has a counter, and the mission is
   completed once all three have reached their counts, in any order; the script itself never fails it. Which
   cut scenes the player sees depends on the order: one for the objective completed first, the shuttle's once
   objectives 1 and 3 are done, and Wedge's when only two are missing for the last objective. */

/* the counters that complete objectives 1 to 3, and what each has to reach */
#ifndef LV7_COUNTER_OBJECTIVE_1
#define LV7_COUNTER_OBJECTIVE_1 30
#endif
#ifndef LV7_COUNTER_OBJECTIVE_2
#define LV7_COUNTER_OBJECTIVE_2 20
#endif
#ifndef LV7_COUNTER_OBJECTIVE_3
#define LV7_COUNTER_OBJECTIVE_3 40
#endif
#ifndef LV7_OBJECTIVE_1_COUNT
#define LV7_OBJECTIVE_1_COUNT 10
#endif
#ifndef LV7_OBJECTIVE_2_COUNT
#define LV7_OBJECTIVE_2_COUNT 21
#endif
#ifndef LV7_OBJECTIVE_3_COUNT
#define LV7_OBJECTIVE_3_COUNT 6
#endif
/* the flags set as objectives 1 to 3 are completed */
#ifndef LV7_FLAG_OBJECTIVE_1
#define LV7_FLAG_OBJECTIVE_1 98
#endif
#ifndef LV7_FLAG_OBJECTIVE_2
#define LV7_FLAG_OBJECTIVE_2 97
#endif
#ifndef LV7_FLAG_OBJECTIVE_3
#define LV7_FLAG_OBJECTIVE_3 99
#endif
/* the counter of the objectives completed, of the three */
#ifndef LV7_COUNTER_COMPLETED
#define LV7_COUNTER_COMPLETED 99
#endif
/* voice lines, by the names of their clips */
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_HO23I05
#define SPEECH_HO23I05 137
#endif
#ifndef SPEECH_HO23I08
#define SPEECH_HO23I08 138
#endif
#ifndef SPEECH_HO23I09
#define SPEECH_HO23I09 139
#endif
#ifndef SPEECH_LU00R07
#define SPEECH_LU00R07 259
#endif
#ifndef SPEECH_LU21I18
#define SPEECH_LU21I18 329
#endif
#ifndef SPEECH_LU23I04
#define SPEECH_LU23I04 341
#endif
#ifndef SPEECH_LU23I07
#define SPEECH_LU23I07 342
#endif
#ifndef SPEECH_WE23I03
#define SPEECH_WE23I03 573
#endif
#ifndef SPEECH_GP23I02
#define SPEECH_GP23I02 678
#endif

/* Starts level 7's script: none of its five cut-scene cameras has been used. Returns 0. */
int __cdecl lv7_Init(void)
{
    lv7_cam1_done = 0;
    lv7_cam1c_done = 0;
    lv7_cam2_done = 0;
    lv7_shuttle_cam_done = 0;
    lv7_wedge_cam_done = 0;
    mission_SetLaserHomingRate(7.5f);
    return 0;
}

/* Level 7's hook for the restart after a lost life: does nothing and returns 0. */
int __cdecl lv7_Restart(void)
{
    return 0;
}

/* Reports level 7's friendlies saved as the level is left: 0 less twice what counter 128 holds. Returns 0. */
int __cdecl lv7_CalculateFriendliesSaved(void)
{
    /* note: the same counter twice, and taken from 0: mission_SetFriendliesSaved raises what is below 0 to 0, so
       the level reports none saved unless the counter is negative */
    int lost = mission_GetCounter(128) + mission_GetCounter(128);

    mission_SetFriendliesSaved(0 - lost);
    return 0;
}

/* Level 7's check, called by the game loop with the frame's time, which it does not use. Completes each of the
   three objectives as its counter reaches its count, and the mission once all three are. Asks for cut scenes, each
   at most once: cam_2, cam_1 or cam_1c while objective 2, 1 or 3 is the only one completed, Camera_Shuttle_01
   once the counts of objectives 1 and 3 are reached and flag 106 is not set, and Wedge_Cam_1 when one objective
   alone is left and its counter stands two short of the count. Returns 0. */
int __cdecl lv7_CheckComplexObjectives(float dt)
{
    /* objective 2 alone is completed */
    if (mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 1 && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 0
        && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 0 && lv7_cam2_done == 0) {
        lv7_cam2_done = 1;
        mission_SetCutSceneCamera("cam_2");
        mission_SetFlag(61, 1);
        mission_PlaySpeechDelayed(SPEECH_HO23I08, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.5f);
    }
    /* objective 1 alone */
    if (mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 0 && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 1
        && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 0 && lv7_cam1_done == 0) {
        lv7_cam1_done = 1;
        mission_SetCutSceneCamera("cam_1");
        mission_SetFlag(64, 1);
        mission_PlaySpeechDelayed(SPEECH_GP23I02, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_HO23I09, 3.0f);
    }
    /* objective 3 alone */
    if (mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 0 && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 0
        && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 1 && lv7_cam1c_done == 0) {
        lv7_cam1c_done = 1;
        mission_SetCutSceneCamera("cam_1c");
        mission_SetFlag(67, 1);
        mission_PlaySpeechDelayed(SPEECH_GP23I02, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_HO23I08, 3.0f);
    }

    if (mission_GetCounter(LV7_COUNTER_OBJECTIVE_2) >= LV7_OBJECTIVE_2_COUNT && mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 0) {
        mission_SetFlag(LV7_FLAG_OBJECTIVE_2, 1);
        mission_AddCounter(LV7_COUNTER_COMPLETED, 1);
        mission_CompleteObjective(2);
        mission_SetFlag(120, 1);
    }
    if (mission_GetCounter(LV7_COUNTER_OBJECTIVE_1) >= LV7_OBJECTIVE_1_COUNT && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 0) {
        mission_SetFlag(LV7_FLAG_OBJECTIVE_1, 1);
        mission_AddCounter(LV7_COUNTER_COMPLETED, 1);
        mission_CompleteObjective(1);
        mission_SetFlag(121, 1);
    }
    if (mission_GetCounter(LV7_COUNTER_OBJECTIVE_3) >= LV7_OBJECTIVE_3_COUNT && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 0) {
        mission_SetFlag(LV7_FLAG_OBJECTIVE_3, 1);
        mission_AddCounter(LV7_COUNTER_COMPLETED, 1);
        mission_CompleteObjective(3);
        mission_SetFlag(122, 1);
    }

    /* the counts of objectives 1 and 3 are reached, and flag 106 is not set */
    if (mission_GetCounter(LV7_COUNTER_OBJECTIVE_3) >= LV7_OBJECTIVE_3_COUNT
        && mission_GetCounter(LV7_COUNTER_OBJECTIVE_1) >= LV7_OBJECTIVE_1_COUNT && mission_GetFlag(106) == 0
        && lv7_shuttle_cam_done == 0) {
        lv7_shuttle_cam_done = 1;
        mission_SetFlag(41, 1);
        mission_SetCutSceneCamera("Camera_Shuttle_01");
        mission_PlayJingle(3);
    }

    /* two short of the last objective, whichever it is: Wedge's cut scene, once for the three cases */
    if (mission_GetCounter(LV7_COUNTER_OBJECTIVE_2) == LV7_OBJECTIVE_2_COUNT - 2 && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 1
        && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 1 && lv7_wedge_cam_done == 0) {
        lv7_wedge_cam_done = 1;
        mission_SetFlag(50, 1);
        mission_SetCutSceneCamera("Wedge_Cam_1");
        mission_PlaySpeechDelayed(SPEECH_WE23I03, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I04, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_HO23I05, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R07, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I07, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_LU21I18, 0.5f);
    }
    if (mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 1 && mission_GetCounter(LV7_COUNTER_OBJECTIVE_1) == LV7_OBJECTIVE_1_COUNT - 2
        && mission_GetFlag(LV7_FLAG_OBJECTIVE_3) == 1 && lv7_wedge_cam_done == 0) {
        lv7_wedge_cam_done = 1;
        mission_SetFlag(50, 1);
        mission_SetCutSceneCamera("Wedge_Cam_1");
        mission_PlaySpeechDelayed(SPEECH_WE23I03, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I04, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_HO23I05, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R07, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I07, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_LU21I18, 0.5f);
    }
    if (mission_GetFlag(LV7_FLAG_OBJECTIVE_2) == 1 && mission_GetFlag(LV7_FLAG_OBJECTIVE_1) == 1
        && mission_GetCounter(LV7_COUNTER_OBJECTIVE_3) == LV7_OBJECTIVE_3_COUNT - 2 && lv7_wedge_cam_done == 0) {
        lv7_wedge_cam_done = 1;
        mission_SetFlag(50, 1);
        mission_SetCutSceneCamera("Wedge_Cam_1");
        mission_PlaySpeechDelayed(SPEECH_WE23I03, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I04, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_HO23I05, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R07, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU23I07, 0.5f);
        mission_PlaySpeechDelayed(SPEECH_LU21I18, 0.5f);
    }

    if (mission_GetCounter(LV7_COUNTER_COMPLETED) >= 3) {
        mission_Complete();
    }
    return 0;
}
