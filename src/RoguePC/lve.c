#include "rs3d_decls.h"

/* lve: the script of level 14, Moff Seerdon's. Once counters 10, 20 and 29 have reached their counts,
   objectives 1 and 2 are completed, with a cut scene; flag 102 completes the mission. As his health goes
   down he has five voice lines, a step each. Counter 31 at 5 or counter 30 at 13, the friendlies lost, fails
   it. Many of the script's game flags only stand for other flags and counters that have come to their
   values. Mission timer 7 keeps the voice lines apart. */

/* the mission timer that spaces the level's speech */
#ifndef SPEECH_TIMER
#define SPEECH_TIMER 7
#endif
/* what SPEECH_TIMER has to show before the next line may start */
#ifndef SPEECH_GAP
#define SPEECH_GAP 6.0f
#endif
/* seconds between the clip before it and each clip of the level */
#ifndef SPEECH_DELAY
#define SPEECH_DELAY 0.3f
#endif
/* the friendlies saved when counters 30 and 31 are both 0 */
#ifndef NUM_FRIENDLIES
#define NUM_FRIENDLIES 59
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_LU00R04
#define SPEECH_LU00R04 256
#endif
#ifndef SPEECH_LU35I02
#define SPEECH_LU35I02 377
#endif
#ifndef SPEECH_LU35I04
#define SPEECH_LU35I04 378
#endif
#ifndef SPEECH_LU35I19
#define SPEECH_LU35I19 380
#endif
#ifndef SPEECH_LU35I20
#define SPEECH_LU35I20 381
#endif
#ifndef SPEECH_MS35I03
#define SPEECH_MS35I03 471
#endif
#ifndef SPEECH_MS35I05
#define SPEECH_MS35I05 472
#endif
#ifndef SPEECH_MS35I06
#define SPEECH_MS35I06 473
#endif
#ifndef SPEECH_MS35I08
#define SPEECH_MS35I08 474
#endif
#ifndef SPEECH_MS35I10
#define SPEECH_MS35I10 476
#endif
#ifndef SPEECH_MS35I11
#define SPEECH_MS35I11 477
#endif
#ifndef SPEECH_MS35I12
#define SPEECH_MS35I12 478
#endif
#ifndef SPEECH_MS35I15
#define SPEECH_MS35I15 481
#endif
#ifndef SPEECH_GP00R13
#define SPEECH_GP00R13 667
#endif
#ifndef SPEECH_GP35I01
#define SPEECH_GP35I01 680
#endif
#ifndef SPEECH_GP35I02
#define SPEECH_GP35I02 681
#endif
#ifndef SPEECH_GP35I03
#define SPEECH_GP35I03 682
#endif
#ifndef MUSIC_SWITCH_CHOICE1
#define MUSIC_SWITCH_CHOICE1 1 /* the second song of a music switch, as mission_SetMusic counts them */
#endif

/* Starts level 14, Moff Seerdon's: clears what lve_CheckComplexObjectives keeps between its calls, sets 29 of
   the game flags, the speech timer and the laser homing rate. Always returns 0. */
int __cdecl lve_Init(void)
{
    lve_speech_busy = 0;
    lve_said_LU00R04 = 0;
    lve_said_GP00R13 = 0;
    lve_said_GP35I03 = 0;
    lve_said_GP35I02 = 0;
    lve_said_GP35I01 = 0;
    lve_said_LU35I02 = 0;
    lve_seerdon_cam_done = 0;
    lve_said_LU35I04 = 0;
    lve_said_MS35I06 = 0;
    lve_said_MS35I08 = 0;
    lve_said_MS35I10 = 0;
    lve_said_MS35I12 = 0;
    lve_said_MS35I11 = 0;
    lve_objective3_done = 0;
    mission_SetFlag(21, 1);
    mission_SetFlag(22, 1);
    mission_SetFlag(23, 1);
    mission_SetFlag(24, 1);
    mission_SetFlag(28, 1);
    mission_SetFlag(29, 1);
    mission_SetFlag(32, 1);
    mission_SetFlag(33, 1);
    mission_SetFlag(35, 1);
    mission_SetFlag(36, 1);
    mission_SetFlag(37, 1);
    mission_SetFlag(40, 1);
    mission_SetFlag(41, 1);
    mission_SetFlag(42, 1);
    mission_SetFlag(44, 1);
    mission_SetFlag(45, 1);
    mission_SetFlag(46, 1);
    mission_SetFlag(47, 1);
    mission_SetFlag(48, 1);
    mission_SetFlag(49, 1);
    mission_SetFlag(50, 1);
    mission_SetFlag(86, 1);
    mission_SetFlag(87, 1);
    mission_SetFlag(88, 1);
    mission_SetFlag(89, 1);
    mission_SetFlag(90, 1);
    mission_SetFlag(91, 1);
    mission_SetFlag(92, 1);
    mission_SetFlag(93, 1);
    mission_SetTimer(SPEECH_TIMER, 4.0f);
    mission_SetLaserHomingRate(7.5f);
    return 0;
}

/* Level 14's restart hook: does nothing and returns 0. */
int __cdecl lve_Restart(void)
{
    return 0;
}

/* Level 14's check, once a frame while the level is played: fails the mission with counter 31 at 5 or more or
   counter 30 at 13 or more, completes it with flag 102 at 1, and otherwise completes the other objectives,
   sets the game flags that follow from other flags and counters, and starts at most one of the level's
   speech events, each of them once. dt is not used. Always returns 0. */
int __cdecl lve_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(31) >= 5) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_LU35I19, SPEECH_DELAY);
        return 0;
    }
    if (mission_GetCounter(30) >= 13) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_LU35I20, SPEECH_DELAY);
        return 0;
    }
    if (mission_GetFlag(102) == 1) {
        mission_CompleteObjective(4);
        mission_Complete();
        mission_PlaySpeechDelayed(SPEECH_MS35I15, SPEECH_DELAY);
        return 0;
    }

    if (mission_GetCounter(10) >= 26 && mission_GetCounter(29) >= 14 && lve_objective3_done == 0) {
        lve_objective3_done = 1;
        mission_CompleteObjective(3);
    }

    /* flags 51 to 54 wait for flag 26 as well */
    if (mission_GetCounter(10) >= 26 && mission_GetFlag(26) == 0)
        mission_SetFlag(26, 1);
    if (mission_GetFlag(26) == 1) {
        if (mission_GetFlag(108) == 1 && mission_GetFlag(51) == 0)
            mission_SetFlag(51, 1);
        if (mission_GetFlag(13) == 1 && mission_GetFlag(52) == 0)
            mission_SetFlag(52, 1);
        if (mission_GetFlag(16) == 1 && mission_GetFlag(53) == 0)
            mission_SetFlag(53, 1);
        if (mission_GetFlag(19) == 1 && mission_GetFlag(54) == 0)
            mission_SetFlag(54, 1);
    }
    if (mission_GetFlag(1) == 1 && mission_GetFlag(2) == 1 && mission_GetFlag(67) == 0)
        mission_SetFlag(67, 1);
    if (mission_GetFlag(3) == 1 && mission_GetFlag(85) == 1 && mission_GetFlag(68) == 0)
        mission_SetFlag(68, 1);
    if (mission_GetFlag(4) == 1 && mission_GetFlag(69) == 0)
        mission_SetFlag(69, 1);
    if (mission_GetCounter(4) == 2 && mission_GetFlag(70) == 0)
        mission_SetFlag(70, 1);
    if (mission_GetCounter(5) == 2 && mission_GetFlag(71) == 0)
        mission_SetFlag(71, 1);
    if (mission_GetCounter(6) == 1 && mission_GetFlag(72) == 0)
        mission_SetFlag(72, 1);
    if (mission_GetCounter(7) == 5 && mission_GetFlag(73) == 0)
        mission_SetFlag(73, 1);
    if (mission_GetCounter(8) == 1 && mission_GetFlag(74) == 0)
        mission_SetFlag(74, 1);
    if (mission_GetCounter(9) == 1 && mission_GetFlag(75) == 0)
        mission_SetFlag(75, 1);
    if (mission_GetCounter(11) == 6 && mission_GetFlag(76) == 0)
        mission_SetFlag(76, 1);
    if (mission_GetCounter(12) == 2 && mission_GetFlag(77) == 0)
        mission_SetFlag(77, 1);
    if (mission_GetCounter(13) == 1 && mission_GetFlag(78) == 0)
        mission_SetFlag(78, 1);
    if (mission_GetCounter(14) == 3 && mission_GetFlag(79) == 0)
        mission_SetFlag(79, 1);

    /* The speech: the time an event sets the timer to shortens the wait behind it. */
    if (lve_speech_busy == 1 && mission_GetTimer(SPEECH_TIMER) >= SPEECH_GAP)
        lve_speech_busy = 0;
    if (lve_speech_busy == 0) {
        if (lve_said_LU00R04 == 0) {
            lve_said_LU00R04 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 4.0f);
            mission_PlaySpeechDelayed(SPEECH_LU00R04, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetFlag(15) == 1 && lve_said_GP00R13 == 0) {
            lve_said_GP00R13 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 3.0f);
            mission_PlaySpeechDelayed(SPEECH_GP00R13, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetCounter(30) == 2 && lve_said_GP35I03 == 0) {
            lve_said_GP35I03 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GP35I03, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetCounter(30) == 7 && lve_said_GP35I02 == 0) {
            lve_said_GP35I02 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GP35I02, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetCounter(30) == 10 && lve_said_GP35I01 == 0) {
            lve_said_GP35I01 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GP35I01, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetCounter(31) >= 2 && lve_said_LU35I02 == 0) {
            lve_said_LU35I02 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_LU35I02, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetCounter(10) >= 26 && mission_GetCounter(29) >= 14 && mission_GetCounter(20) >= 4
            && mission_GetFlag(101) == 0 && lve_seerdon_cam_done == 0) {
            lve_seerdon_cam_done = 1;
            lve_speech_busy = 1;
            mission_CompleteObjective(1);
            mission_CompleteObjective(2);
            mission_SetFlag(101, 1);
            mission_SetCutSceneCamera("MOFF_SEERDON_CAMERA");
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I03, SPEECH_DELAY);
            mission_PlayJingle(4);
            mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_CHOICE1);
            return 0;
        }
        if (mission_GetFlag(101) == 1 && lve_said_LU35I04 == 0) {
            lve_said_LU35I04 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_LU35I04, SPEECH_DELAY);
            mission_PlaySpeechDelayed(SPEECH_MS35I05, SPEECH_DELAY);
            return 0;
        }
        /* Moff Seerdon's lines, as his health goes down */
        if (mission_GetHealth("MOFF_SEERDON") <= 1001 && lve_said_MS35I06 == 0) {
            lve_said_MS35I06 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I06, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetHealth("MOFF_SEERDON") <= 801 && lve_said_MS35I08 == 0) {
            lve_said_MS35I08 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I08, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetHealth("MOFF_SEERDON") <= 601 && lve_said_MS35I10 == 0) {
            lve_said_MS35I10 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I10, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetHealth("MOFF_SEERDON") <= 401 && lve_said_MS35I12 == 0) {
            lve_said_MS35I12 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I12, SPEECH_DELAY);
            return 0;
        }
        if (mission_GetHealth("MOFF_SEERDON") <= 201 && lve_said_MS35I11 == 0) {
            lve_said_MS35I11 = 1;
            lve_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_MS35I11, SPEECH_DELAY);
            return 0;
        }
    }
    return 0;
}

/* Reports NUM_FRIENDLIES less counters 30 and 31 as the number of friendlies saved. Always returns 0. */
int __cdecl lve_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(30);
    lost += mission_GetCounter(31);
    mission_SetFriendliesSaved(NUM_FRIENDLIES - lost);
    return 0;
}
