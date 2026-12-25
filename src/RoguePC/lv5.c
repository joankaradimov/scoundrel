#include "rs3d_decls.h"

/* lv5: the script of level 5, Jade Moon. Flag 35 completes objective 2 with a cut scene and switches the
   level's twin laser turrets off for ten seconds; counter 4 at 9 completes objectives 1 and 3 and the
   mission. Four losses in counter 2 fail it. The other events are voice lines. */

/* ids of speech clips */
#ifndef SPEECH_CM15I10
#define SPEECH_CM15I10 11
#endif
#ifndef SPEECH_CM21I08
#define SPEECH_CM21I08 13
#endif
#ifndef SPEECH_CM21I12
#define SPEECH_CM21I12 14
#endif
#ifndef SPEECH_CM21I13
#define SPEECH_CM21I13 15
#endif
#ifndef SPEECH_CM21I20
#define SPEECH_CM21I20 17
#endif
#ifndef SPEECH_KM00R08
#define SPEECH_KM00R08 175
#endif
#ifndef SPEECH_KM21I09
#define SPEECH_KM21I09 219
#endif
#ifndef SPEECH_KM21I17
#define SPEECH_KM21I17 220
#endif
#ifndef SPEECH_KM21I21
#define SPEECH_KM21I21 221
#endif
#ifndef SPEECH_LU21I04
#define SPEECH_LU21I04 324
#endif
#ifndef SPEECH_LU21I06
#define SPEECH_LU21I06 325
#endif
#ifndef SPEECH_LU21I11
#define SPEECH_LU21I11 326
#endif
#ifndef SPEECH_LU21I14
#define SPEECH_LU21I14 327
#endif
#ifndef SPEECH_LU21I16
#define SPEECH_LU21I16 328
#endif
#ifndef SPEECH_LU21I18
#define SPEECH_LU21I18 329
#endif
#ifndef SPEECH_LU21I22
#define SPEECH_LU21I22 331
#endif
#ifndef SPEECH_LU25I16
#define SPEECH_LU25I16 349
#endif
#ifndef SPEECH_LU26I15
#define SPEECH_LU26I15 355
#endif
#ifndef SPEECH_WE21I03
#define SPEECH_WE21I03 569
#endif
#ifndef SPEECH_WE21I05
#define SPEECH_WE21I05 570
#endif
#ifndef SPEECH_WE21I10
#define SPEECH_WE21I10 571
#endif
#ifndef SPEECH_WE25I21
#define SPEECH_WE25I21 574
#endif
#ifndef SPEECH_GP21I01
#define SPEECH_GP21I01 675
#endif
#ifndef SPEECH_GP21I02
#define SPEECH_GP21I02 676
#endif

/* mission_SetMusic's songs of a music switch */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif
/* mission_SetTurretActive's classes of turrets */
#ifndef GTURRET_TWIN_LASER
#define GTURRET_TWIN_LASER 0
#endif
#ifndef LV5_NUM_FRIENDLIES
#define LV5_NUM_FRIENDLIES 7 /* what lv5_CalculateFriendliesSaved takes counters 40 and 2 from */
#endif

/* Level 5's Init hook: clears the script's two variables and registers its ten events. Always returns 0. */
int __cdecl lv5_Init(void)
{
    lv5_failed = 0;
    lv5_completed = 0;

    mission_AddCondition(lv5_SetCamera1, 35, 1, 0, 0);
    mission_AddCondition(lv5_PlayCM15I10OnCounter2Value1, 0, 0, 2, 1);
    mission_AddCondition(lv5_PlayCM15I10OnCounter2Value2, 0, 0, 2, 2);
    mission_AddCondition(lv5_PlayLU25I16, 0, 0, 2, 3);
    mission_AddCondition(lv5_PlayKM00R08, 32, 1, 0, 0);
    mission_AddCondition(lv5_PlayKM21I09, 4, 1, 0, 0);
    mission_AddCondition(lv5_PlayWE21I03, 2, 1, 0, 0);
    mission_AddCondition(lv5_PlayCM21I08, 40, 1, 0, 0);
    mission_AddCondition(lv5_PlayLU26I15, 31, 1, 0, 0);
    mission_AddCondition(lv5_PlayGP21I02, 51, 1, 0, 0);
    return 0;
}

/* Level 5's Restart hook, called after a lost life: does nothing and returns 0. */
int __cdecl lv5_Restart(void)
{
    return 0;
}

/* Level 5's CalculateFriendliesSaved hook, called as the level is left: reports LV5_NUM_FRIENDLIES less counters
   40 and 2 as the number of friendlies saved. Always returns 0. */
int __cdecl lv5_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(40);
    lost += mission_GetCounter(2);
    mission_SetFriendliesSaved(LV5_NUM_FRIENDLIES - lost);
    return 0;
}

/* Level 5's CheckComplexObjectives hook, called by the game loop with the frame time, which it does not use: fails
   the mission, with three speech clips, once counter 2 is at least 4, and completes it, with objectives 1 and 3,
   once counter 4 is at least 9. Each of the two is done once.
   Always returns 0. */
int __cdecl lv5_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(2) >= 4 && lv5_failed == 0) {
        lv5_failed = 1;
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_CM21I20, 1.0f);
        mission_PlaySpeechDelayed(SPEECH_KM21I21, 1.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I22, 0.5f);
    }
    if (mission_GetCounter(4) >= 9 && lv5_completed == 0) {
        lv5_completed = 1;
        mission_Complete();
        mission_CompleteObjective(1);
        mission_CompleteObjective(3);
    }
    return 0;
}

/* Event of flag 35: sets flag 50, completes objective 2 and shows the level through the cut-scene camera "Camera1"
   with eight speech clips; sets flag 110, plays jingle 0, queues the EnterMusic song of the switch
   "MUSICRNG_LevelDefaults", and switches the level's twin laser turrets off for ten seconds. */
void __cdecl lv5_SetCamera1(void)
{
    mission_SetFlag(50, 1);
    mission_CompleteObjective(2);
    mission_SetCutSceneCamera("Camera1");
    mission_PlaySpeechDelayed(SPEECH_CM21I12, 1.5f);
    mission_PlaySpeechDelayed(SPEECH_CM21I13, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_LU21I14, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_WE25I21, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU21I16, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_KM21I17, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU21I18, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_GP21I01, 8.0f);
    mission_SetFlag(110, 1);
    mission_PlayJingle(0);
    mission_SetMusic("MUSICRNG_LevelDefaults", MUSIC_SWITCH_ENTER);
    mission_SetTurretActive(GTURRET_TWIN_LASER, 0);
    mission_AddTimer(lv5_SetTurretActive0, 10.0f);
}

/* Event of counter 2 at 1: queues clip CM15I10 with no delay of its own. */
void __cdecl lv5_PlayCM15I10OnCounter2Value1(void)
{
    mission_PlaySpeech(SPEECH_CM15I10);
}

/* Event of counter 2 at 2: queues clip CM15I10 again, after a second's pause. */
void __cdecl lv5_PlayCM15I10OnCounter2Value2(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM15I10, 1.0f);
}

/* Event of counter 2 at 3: queues clip LU25I16. */
void __cdecl lv5_PlayLU25I16(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU25I16, 1.0f);
}

/* Event of flag 32: queues clip KM00R08. */
void __cdecl lv5_PlayKM00R08(void)
{
    mission_PlaySpeechDelayed(SPEECH_KM00R08, 1.0f);
}

/* Event of flag 4: queues clips KM21I09, WE21I10 and LU21I11 when flag 40 is set and flag 35 is not, and nothing
   otherwise. */
void __cdecl lv5_PlayKM21I09(void)
{
    if (mission_GetFlag(40) == 1 && mission_GetFlag(35) == 0) {
        mission_PlaySpeechDelayed(SPEECH_KM21I09, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_WE21I10, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I11, 0.0f);
    }
}

/* Event of flag 2: queues clips WE21I03, LU21I04, WE21I05 and LU21I06. */
void __cdecl lv5_PlayWE21I03(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE21I03, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU21I04, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_WE21I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU21I06, 0.0f);
}

/* Event of flag 40: queues clip CM21I08 unless flag 35 is set. */
void __cdecl lv5_PlayCM21I08(void)
{
    if (mission_GetFlag(35) == 0) {
        mission_PlaySpeechDelayed(SPEECH_CM21I08, 1.0f);
    }
}

/* Event of flag 31: queues clip LU26I15. */
void __cdecl lv5_PlayLU26I15(void)
{
    mission_PlaySpeechDelayed(SPEECH_LU26I15, 1.0f);
}

/* Event of flag 51: queues clip GP21I02. */
void __cdecl lv5_PlayGP21I02(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP21I02, 1.0f);
}

/* Timer of lv5_SetCamera1: switches the level's twin laser turrets on again. */
void __cdecl lv5_SetTurretActive0(void)
{
    mission_SetTurretActive(GTURRET_TWIN_LASER, 1);
}
