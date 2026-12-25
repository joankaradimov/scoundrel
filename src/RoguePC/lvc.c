#include "rs3d_decls.h"

/* lvc: the script of level 12, Chandrila, about a train. The mission is completed once flag 97, which also
   stops the train's engine, is set, counter 30 is at 3 and counter 32 at 1; flag 81, or a limit reached by
   counter 10 (the friendlies lost), 20 or 31, fails it. Three cut scenes follow short timers that game
   events start. The music changes to the Choice1 song near the train and back ten seconds after the player
   has left it, until lvc_SetFlag120 ends that for the rest of the level. */

#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0 /* the songs of a music switch, as mission_SetMusic counts them */
#endif
#ifndef MUSIC_SWITCH_CHOICE1
#define MUSIC_SWITCH_CHOICE1 1
#endif
#ifndef LVC_NUM_FRIENDLIES
#define LVC_NUM_FRIENDLIES 4 /* game counter 10 counts those lost */
#endif
#ifndef MUSIC_ALERT_DIST
#define MUSIC_ALERT_DIST 20.0f /* nearer to the train the Choice1 song plays */
#endif
#ifndef MUSIC_HOLD_TIME
#define MUSIC_HOLD_TIME 10.0f /* seconds it is kept after that */
#endif
#ifndef SPEECH_DA33I07
#define SPEECH_DA33I07 55
#endif
#ifndef SPEECH_DA33I08
#define SPEECH_DA33I08 56
#endif
#ifndef SPEECH_GR14I26
#define SPEECH_GR14I26 93
#endif
#ifndef SPEECH_KM00R04
#define SPEECH_KM00R04 171
#endif
#ifndef SPEECH_KM00R24
#define SPEECH_KM00R24 191
#endif
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_LU00R26
#define SPEECH_LU00R26 283
#endif
#ifndef SPEECH_LU21I22
#define SPEECH_LU21I22 331
#endif
#ifndef SPEECH_MS33I10
#define SPEECH_MS33I10 464
#endif
#ifndef SPEECH_MS33I11
#define SPEECH_MS33I11 465
#endif
#ifndef SPEECH_WE00R19
#define SPEECH_WE00R19 486
#endif
#ifndef SPEECH_ZE00R03
#define SPEECH_ZE00R03 598
#endif
#ifndef SPEECH_GP00R08
#define SPEECH_GP00R08 662
#endif
#ifndef SPEECH_GP23I01
#define SPEECH_GP23I01 677
#endif
#ifndef SPEECH_GP14O11
#define SPEECH_GP14O11 714
#endif

/* The level's start hook: resets the state of lvc_UpdateMusic and turns it on, sets the laser homing rate to 7.5
   and registers the level's nine game events. Returns 0, which the caller drops. */
int __cdecl lvc_Init(void)
{
    lvc_music_hold_timer = 0.0f;
    lvc_music_alert = MUSIC_SWITCH_ENTER;
    lvc_music_update_on = 1;
    mission_SetLaserHomingRate(7.5f);
    mission_AddCondition(lvc_PlayDA33I07, 11, 1, 0, 0);
    mission_AddCondition(lvc_PlayDA33I08, 0, 0, 10, 2);
    mission_AddCondition(lvc_StartFlag120Timer, 61, 1, 0, 0);
    mission_AddCondition(lvc_StopTrainEngine, 97, 1, 0, 0);
    mission_AddCondition(lvc_PlayWE00R19, 12, 1, 0, 0);
    mission_AddCondition(lvc_StartCityCam02Timer, 0, 0, 32, 1);
    mission_AddCondition(lvc_StartCameraATSTTimer, 0, 0, 40, 3);
    mission_AddCondition(lvc_PlayKM00R04, 77, 1, 0, 0);
    mission_AddCondition(lvc_PlayGP00R08, 92, 1, 0, 0);
    return 0;
}

/* The level's restart hook, called after a lost life: does nothing and returns 0. */
int __cdecl lvc_Restart(void)
{
    return 0;
}

/* The level's exit hook: reports LVC_NUM_FRIENDLIES less game counter 10 as the number of friendlies saved.
   Returns 0. */
int __cdecl lvc_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(10);
    mission_SetFriendliesSaved(LVC_NUM_FRIENDLIES - lost);
    return 0;
}

/* The level's objective check, called each frame while the level is being played. Fails the level, with speech, for
   flag 81, for counter 20 at 7 or more, counter 31 at 3 or more, or counter 10 at LVC_NUM_FRIENDLIES or more;
   completes it when counter 32 is at least 1, counter 30 at least 3 and flag 97 set. The tests do not exclude each
   other: each that holds makes its calls. Last it runs lvc_UpdateMusic with the time step dt, unless
   lvc_SetFlag120 has turned that off. Returns 0. */
int __cdecl lvc_CheckComplexObjectives(float dt)
{
    if (mission_GetFlag(81) == 1) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I22, 0.0f);
    }
    if (mission_GetCounter(20) >= 7) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I22, 0.0f);
    }
    if (mission_GetCounter(31) >= 3) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I22, 0.0f);
    }
    if (mission_GetCounter(10) >= LVC_NUM_FRIENDLIES) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_MS33I10, 0.0f);
    }
    if (mission_GetCounter(32) >= 1 && mission_GetCounter(30) >= 3 && mission_GetFlag(97) == 1) {
        mission_Complete();
    }
    if (lvc_music_update_on != 0) {
        lvc_UpdateMusic(dt);
    }
    return 0;
}

/* Game event of lvc_Init, for flag 11: queues speech clips DA33I07, LU00R25 and, 1.5 seconds behind them,
   KM00R24. */
void __cdecl lvc_PlayDA33I07(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA33I07, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_KM00R24, 1.5f);
}

/* Game event of lvc_Init, for counter 10 at 2 or more: queues speech clips DA33I08 and, 0.2 seconds behind it,
   LU00R25. */
void __cdecl lvc_PlayDA33I08(void)
{
    mission_PlaySpeechDelayed(SPEECH_DA33I08, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.2f);
}

/* Game event of lvc_Init, for flag 61: has lvc_SetFlag120 called 1.5 seconds later. */
void __cdecl lvc_StartFlag120Timer(void)
{
    mission_AddTimer(lvc_SetFlag120, 1.5f);
}

/* Timer of lvc_StartFlag120Timer: asks for the cut-scene camera "City_Cam_01", queues speech clip MS33I11, asks
   for jingle 4 and sets flag 120. It also turns lvc_UpdateMusic off, until lvc_Init, and asks for the EnterMusic
   song of the level's music switch. */
void __cdecl lvc_SetFlag120(void)
{
    mission_SetCutSceneCamera("City_Cam_01");
    mission_PlaySpeechDelayed(SPEECH_MS33I11, 0.0f);
    mission_PlayJingle(4);
    mission_SetFlag(120, 1);
    lvc_music_update_on = 0;
    mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
}

/* Game event of lvc_Init, for counter 40 at 3 or more: has lvc_SetCameraATST called 1.5 seconds later. */
void __cdecl lvc_StartCameraATSTTimer(void)
{
    mission_AddTimer(lvc_SetCameraATST, 1.5f);
}

/* Timer of lvc_StartCameraATSTTimer: asks for the cut-scene camera "Camera_AT_ST", queues speech clip GP14O11
   with a delay of 5 seconds and asks for jingle 3. */
void __cdecl lvc_SetCameraATST(void)
{
    mission_SetCutSceneCamera("Camera_AT_ST");
    mission_PlaySpeechDelayed(SPEECH_GP14O11, 5.0f);
    mission_PlayJingle(3);
}

/* Game event of lvc_Init, for counter 32 at 1 or more: has lvc_SetCityCam02 called 0.2 seconds later. */
void __cdecl lvc_StartCityCam02Timer(void)
{
    mission_AddTimer(lvc_SetCityCam02, 0.2f);
}

/* Timer of lvc_StartCityCam02Timer: asks for the cut-scene camera "City_Cam_02", queues speech clip GP23I01 and
   asks for jingle 4. */
void __cdecl lvc_SetCityCam02(void)
{
    mission_SetCutSceneCamera("City_Cam_02");
    mission_PlaySpeechDelayed(SPEECH_GP23I01, 0.0f);
    mission_PlayJingle(4);
}

/* Game event of lvc_Init, for flag 12: queues speech clips WE00R19 and ZE00R03. */
void __cdecl lvc_PlayWE00R19(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R19, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_ZE00R03, 0.0f);
}

/* Game event of lvc_Init, for flag 97: brings the object "Train_Engine" to a stop within 2 seconds and marks
   objective 1 as completed. */
void __cdecl lvc_StopTrainEngine(void)
{
    mission_SetSpeed("Train_Engine", 0.0f, false, 2.0f);
    mission_CompleteObjective(1);
}

/* Game event of lvc_Init, for flag 77: queues speech clips KM00R04 and LU00R26. */
void __cdecl lvc_PlayKM00R04(void)
{
    mission_PlaySpeechDelayed(SPEECH_KM00R04, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R26, 0.0f);
}

/* Game event of lvc_Init, for flag 92: queues speech clip GP00R08. */
void __cdecl lvc_PlayGP00R08(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP00R08, 0.0f);
}

/* Picks the level's song by the player's distance to the train: to "Train_Cargo_02" while counter 120 is 0, then
   to "Train_Cargo_01" while counter 121 is 0, then to "Train_Engine". Nearer than MUSIC_ALERT_DIST it asks once
   for the Choice1 song of the level's music switch and sets the hold timer to MUSIC_HOLD_TIME. Farther away,
   while that song is the one asked for, the timer runs down by dt, and when it has run out the EnterMusic song is
   asked for again. An object that is gone counts as far away (1e7). lvc_music_alert holds the number of the song
   last asked for here. */
void __cdecl lvc_UpdateMusic(float dt)
{
    float dist;

    if (mission_GetCounter(120) == 0) {
        dist = mission_GetDistanceToPlayer("Train_Cargo_02");
    } else if (mission_GetCounter(121) == 0) {
        dist = mission_GetDistanceToPlayer("Train_Cargo_01");
    } else {
        dist = mission_GetDistanceToPlayer("Train_Engine");
    }

    if (dist < MUSIC_ALERT_DIST) {
        if (lvc_music_alert == MUSIC_SWITCH_ENTER) {
            lvc_music_alert = MUSIC_SWITCH_CHOICE1;
            mission_SetMusic("MUSICRNG_LevelSettings", lvc_music_alert);
        }
        lvc_music_hold_timer = MUSIC_HOLD_TIME;
    } else if (lvc_music_alert != MUSIC_SWITCH_ENTER) {
        if ((lvc_music_hold_timer -= dt) <= 0.0f) {
            lvc_music_alert = MUSIC_SWITCH_ENTER;
            mission_SetMusic("MUSICRNG_LevelSettings", lvc_music_alert);
        }
    }
}
