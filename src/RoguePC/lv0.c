#include "rs3d_decls.h"

/* lv0: the script of level 0, Mos Eisley. A short briefing with one voice line shows objectives 1 and 2;
   counter 1 at 21 then completes them, with a cut scene, and shows objectives 3 and 4; counter 10 at 6
   completes those and the mission. Too many losses in counter 2 (3) or counter 3 (9) fail it. From 29
   seconds on it also damages the object ROGUE_10 while that is far from the player, and sets flags that
   stand for several others being set. */

/* what the level starts with, less the losses that counters 2 and 3 hold: the friendlies saved */
#ifndef LV0_NUM_FRIENDLIES
#define LV0_NUM_FRIENDLIES 51
#endif
/* the mission timer that runs from the cut scene of step 6 */
#ifndef LV0_CUT_SCENE_TIMER
#define LV0_CUT_SCENE_TIMER 6
#endif
/* the mission timer the steps wait on: a step sets it, and the next one may come once it is at LV0_STEP_TIME */
#ifndef LV0_STEP_TIMER
#define LV0_STEP_TIMER 7
#endif
#ifndef LV0_STEP_TIME
#define LV0_STEP_TIME 6.0f
#endif

/* voice lines, by the names of their clips */
#ifndef SPEECH_LU21I16
#define SPEECH_LU21I16 328
#endif
#ifndef SPEECH_R2_03
#define SPEECH_R2_03 622
#endif
#ifndef SPEECH_R2_05
#define SPEECH_R2_05 624
#endif
#ifndef SPEECH_WE00R29
#define SPEECH_WE00R29 496
#endif
#ifndef SPEECH_WE11C02
#define SPEECH_WE11C02 548
#endif
#ifndef SPEECH_WE11I03
#define SPEECH_WE11I03 549
#endif
#ifndef SPEECH_WE11I08a
#define SPEECH_WE11I08a 552
#endif
#ifndef SPEECH_WE11I09a
#define SPEECH_WE11I09a 553
#endif
#ifndef SPEECH_WE11I10
#define SPEECH_WE11I10 554
#endif

/* Starts level 0's script: no step done, flags 97, 98, 5 and 60 set, mission timer 2 at 0, the four objectives
   hidden, and two events registered: lv0_SetCounter115 for counter 1 at 21, lv0_PlayR2_03 for counter 20 at 1.
   Returns 0. */
int __cdecl lv0_Init(void)
{
    lv0_step1_done = 0;
    lv0_step2_done = 0;
    lv0_step3_done = 0;
    lv0_step4_done = 0;
    lv0_step5_done = 0;
    lv0_step6_done = 0;
    lv0_step_waiting = 0;
    mission_SetFlag(97, 1);
    mission_SetFlag(98, 1);
    mission_SetFlag(5, 1);
    mission_AddCondition(lv0_SetCounter115, 0, 0, 1, 21);
    mission_AddCondition(lv0_PlayR2_03, 0, 0, 20, 1);
    mission_SetLaserHomingRate(7.5f);
    mission_SetFlag(60, 1);
    mission_SetTimer(2, 0.0f);
    mission_SetObjectiveHidden(1, 1);
    mission_SetObjectiveHidden(1, 2);
    mission_SetObjectiveHidden(1, 3);
    mission_SetObjectiveHidden(1, 4);
    return 0;
}

/* Level 0's hook for the restart after a lost life: does nothing and returns 0. */
int __cdecl lv0_Restart(void)
{
    return 0;
}

/* Level 0's check, called by the game loop with the frame's time. Fails the mission once
   counter 2 is at 3 or counter 3 at 9, and completes it, with objectives 3 and 4, once counter 10 is at 6; no
   more is done in such a call. Otherwise it damages ROGUE_10 where that is due, sets the flags that stand for
   several others, and takes at most one of the script's six steps. Returns 0. */
int __cdecl lv0_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(2) >= 3) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE11I09a, 0.3f);
        return 0;
    }
    if (mission_GetCounter(3) >= 9) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE11I10, 0.3f);
        return 0;
    }
    if (mission_GetCounter(10) >= 6) {
        mission_CompleteObjective(3);
        mission_CompleteObjective(4);
        mission_Complete();
        return 0;
    }

    /* from 29 seconds on, ROGUE_10 gets 30 points of damage in each 1/30 second, in the original at each call, while
       it has health left and is 32 or more away from player 0; without an object it counts as that far away */
    if (mission_GetTimer(2) >= 29.0f && mission_GetDistanceToPlayer("ROGUE_10") >= 32.0f
        && mission_GetHealth("ROGUE_10") >= 1 && frame_time_Count(dt) > 0) {
        mission_DamageObject("ROGUE_10", (ushort)(30 * frame_time_Count(dt)));
    }

    /* 6 seconds after step 6 has asked for its cut scene, flag 61 takes the place of flag 60 */
    if (mission_GetTimer(LV0_CUT_SCENE_TIMER) >= 6.0f && mission_GetFlag(60) == 1 && lv0_step6_done == 1) {
        mission_SetFlag(60, 0);
        mission_SetFlag(61, 1);
    }

    /* flags 51 to 55, and 26, 30, 44 and 48 below, are each set once all the flags tested with it are */
    if (mission_GetFlag(31) == 1 && mission_GetFlag(24) == 1 && mission_GetFlag(25) == 1
        && mission_GetFlag(51) == 0) {
        mission_SetFlag(51, 1);
    }
    if (mission_GetFlag(38) == 1 && mission_GetFlag(39) == 1 && mission_GetFlag(27) == 1
        && mission_GetFlag(28) == 1 && mission_GetFlag(29) == 1 && mission_GetFlag(52) == 0) {
        mission_SetFlag(52, 1);
    }
    if (mission_GetFlag(32) == 1 && mission_GetFlag(33) == 1 && mission_GetFlag(40) == 1
        && mission_GetFlag(41) == 1 && mission_GetFlag(42) == 1 && mission_GetFlag(43) == 1
        && mission_GetFlag(53) == 0) {
        mission_SetFlag(53, 1);
    }
    if (mission_GetFlag(34) == 1 && mission_GetFlag(35) == 1 && mission_GetFlag(45) == 1
        && mission_GetFlag(46) == 1 && mission_GetFlag(47) == 1 && mission_GetFlag(54) == 0) {
        mission_SetFlag(54, 1);
    }
    if (mission_GetFlag(36) == 1 && mission_GetFlag(37) == 1 && mission_GetFlag(55) == 0) {
        mission_SetFlag(55, 1);
    }

    if (mission_GetFlag(24) == 1 && mission_GetFlag(25) == 1 && mission_GetFlag(26) == 0) {
        mission_SetFlag(26, 1);
    }
    if (mission_GetFlag(27) == 1 && mission_GetFlag(28) == 1 && mission_GetFlag(29) == 1
        && mission_GetFlag(30) == 0) {
        mission_SetFlag(30, 1);
    }
    if (mission_GetFlag(40) == 1 && mission_GetFlag(41) == 1 && mission_GetFlag(42) == 1
        && mission_GetFlag(43) == 1 && mission_GetFlag(44) == 0) {
        mission_SetFlag(44, 1);
    }
    if (mission_GetFlag(45) == 1 && mission_GetFlag(46) == 1 && mission_GetFlag(47) == 1
        && mission_GetFlag(48) == 0) {
        mission_SetFlag(48, 1);
    }

    if (lv0_step_waiting == 1 && mission_GetTimer(LV0_STEP_TIMER) >= LV0_STEP_TIME) {
        lv0_step_waiting = 0;
    }

    /* Steps 1 to 3 follow one another; 4 to 6 come after them, in any order, each on its own condition. What a
       step sets the timer to leaves 1 second (5.0), 5 seconds (1.0) or 6 seconds (0.0) to the next. */
    if (lv0_step_waiting == 0) {
        if (lv0_step1_done == 0) {
            lv0_step1_done = 1;
            lv0_step_waiting = 1;
            mission_SetTimer(LV0_STEP_TIMER, 5.0f);
            return 0;
        }
        if (lv0_step1_done == 1 && lv0_step2_done == 0) {
            lv0_step2_done = 1;
            lv0_step_waiting = 1;
            mission_SetTimer(LV0_STEP_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_WE11C02, 0.3f);
            return 0;
        }
        if (lv0_step2_done == 1 && lv0_step3_done == 0) {
            lv0_step3_done = 1;
            lv0_step_waiting = 1;
            mission_SetTimer(LV0_STEP_TIMER, 5.0f);
            mission_SetObjectiveHidden(0, 1);
            mission_SetObjectiveHidden(0, 2);
            return 0;
        }
        if (mission_GetFlag(31) == 0 && mission_GetFlag(5) == 0 && mission_GetFlag(26) == 0
            && lv0_step4_done == 0) {
            lv0_step4_done = 1;
            lv0_step_waiting = 1;
            mission_SetTimer(LV0_STEP_TIMER, 1.0f);
            mission_PlaySpeechDelayed(SPEECH_WE11I03, 0.3f);
            return 0;
        }
        if (mission_GetFlag(22) == 1 && lv0_step5_done == 0) {
            lv0_step5_done = 1;
            lv0_step_waiting = 1;
            mission_SetTimer(LV0_STEP_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_WE00R29, 0.3f);
            return 0;
        }
        /* the first two objectives are done: a cut scene, and the last two are shown */
        if (mission_GetCounter(1) >= 21 && lv0_step6_done == 0) {
            lv0_step6_done = 1;
            lv0_step_waiting = 1;
            mission_CompleteObjective(1);
            mission_CompleteObjective(2);
            mission_SetCutSceneCamera("CameraPosition_01");
            mission_SetTimer(LV0_CUT_SCENE_TIMER, 0.0f);
            mission_SetTimer(LV0_STEP_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_WE11I08a, 2.0f);
            mission_SetObjectiveHidden(0, 3);
            mission_SetObjectiveHidden(0, 4);
            mission_PlayJingle(4);
            return 0;
        }
    }
    return 0;
}

/* Reports level 0's friendlies saved as the level is left: LV0_NUM_FRIENDLIES less what counters 2 and 3 hold.
   Returns 0. */
int __cdecl lv0_CalculateFriendliesSaved(void)
{
    int lost = mission_GetCounter(2) + mission_GetCounter(3);

    mission_SetFriendliesSaved(LV0_NUM_FRIENDLIES - lost);
    return 0;
}

/* The event of counter 20 at 1: queues the voice lines R2_03, LU21I16 and R2_05, 0.3 seconds before each. */
void __cdecl lv0_PlayR2_03(void)
{
    mission_PlaySpeechDelayed(SPEECH_R2_03, 0.3f);
    mission_PlaySpeechDelayed(SPEECH_LU21I16, 0.3f);
    mission_PlaySpeechDelayed(SPEECH_R2_05, 0.3f);
}

/* The event of counter 1 at 21: sets counter 115 to 6. */
void __cdecl lv0_SetCounter115(void)
{
    mission_SetCounter(115, 6);
}
