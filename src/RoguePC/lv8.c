#include "rs3d_decls.h"

/* lv8: the script of level 8, the first of the two on Kessel, about a train. The player's first approach to
   train_1_engine shows objective 1; counter 5 at 7 completes the mission, and flag 5 or counter 3 at 1 fails
   it. From that approach on, the music follows the player's distance to train_4_cargo: the alert song near
   it, and the usual one again after five seconds away from it. */

/* the distances to player 0's craft at which lv8_CheckComplexObjectives and lv8_UpdateMusic act */
#ifndef TRAIN_WARN_DIST
#define TRAIN_WARN_DIST 15.0f
#endif
#ifndef TRANSPORT_WARN_DIST
#define TRANSPORT_WARN_DIST 10.0f
#endif
#ifndef MUSIC_ALERT_DIST
#define MUSIC_ALERT_DIST 17.0f
#endif
/* seconds the alert music goes on once train_4_cargo is no longer that near */
#ifndef MUSIC_HOLD_TIME
#define MUSIC_HOLD_TIME 5.0f
#endif
/* the friendlies saved when counter 6 is 0 */
#ifndef NUM_FRIENDLIES
#define NUM_FRIENDLIES 6
#endif

/* voice lines, by the names of their clips */
#ifndef SPEECH_KM00R37
#define SPEECH_KM00R37 204
#endif
#ifndef SPEECH_KM25I17
#define SPEECH_KM25I17 228
#endif
#ifndef SPEECH_LU00R11
#define SPEECH_LU00R11 263
#endif
#ifndef SPEECH_LU25I15
#define SPEECH_LU25I15 348
#endif
#ifndef SPEECH_KM25C03
#define SPEECH_KM25C03 226
#endif
#ifndef SPEECH_LU00R01
#define SPEECH_LU00R01 253
#endif
#ifndef SPEECH_LU00R29
#define SPEECH_LU00R29 286
#endif
#ifndef SPEECH_LU25I08
#define SPEECH_LU25I08 344
#endif
#ifndef SPEECH_LU25I12
#define SPEECH_LU25I12 346
#endif
#ifndef SPEECH_LU25I22
#define SPEECH_LU25I22 351
#endif
#ifndef SPEECH_ZE25I09
#define SPEECH_ZE25I09 613
#endif
#ifndef SPEECH_ZE25I13
#define SPEECH_ZE25I13 614
#endif
#ifndef SPEECH_ZE25I18
#define SPEECH_ZE25I18 615
#endif
#ifndef SPEECH_GR23I10b
#define SPEECH_GR23I10b 631
#endif
#ifndef SPEECH_R2_01
#define SPEECH_R2_01 620
#endif

/* Starts level 8, the first of the two on Kessel: clears what the script keeps between its calls, registers
   the level's four game events and hides objective 1. Always returns 0. */
int __cdecl lv8_Init(void)
{
    lv8_train_warn_done = 0;
    lv8_transport_warn_done = 0;
    lv8_fail_done = 0;
    lv8_win_done = 0;
    lv8_music_alert = 0;
    lv8_music_update_on = 0;
    lv8_music_hold_timer = 0.0f;
    mission_AddCondition(lv8_PlayLU00R11, 10, 1, 0, 0);
    mission_AddCondition(lv8_PlayKM00R37, 12, 1, 0, 0);
    mission_AddCondition(lv8_PlayKM25I17, 14, 1, 0, 0);
    mission_AddCondition(lv8_PlayR2_01, 0, 0, 5, 2);
    mission_SetObjectiveHidden(1, 1);
    lv8_ResetMusic();
    return 0;
}

/* Level 8's restart hook, for the restart after a lost craft: ends the music's alert and makes song 0 of the
   level's music switch the level song at once. What else the script keeps stays as it is, also whether
   lv8_UpdateMusic is on. Always returns 0. */
int __cdecl lv8_Restart(void)
{
    lv8_music_hold_timer = 0.0f;
    lv8_music_alert = 0;
    mission_SetMusicNow("MUSICRNG_LevelSettings", lv8_music_alert);
    return 0;
}

/* Reports NUM_FRIENDLIES less counter 6 as the number of friendlies saved. Always returns 0. */
int __cdecl lv8_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(6);
    mission_SetFriendliesSaved(NUM_FRIENDLIES - lost);
    return 0;
}

/* Level 8's check, once a frame while the level is played. Once each: the player near train_1_engine shows
   objective 1, sets flag 8 and turns lv8_UpdateMusic on; the player near imp_trans2 sets flag 6; flag 5 at 1
   or counter 3 at 1, whichever comes first, fails the mission; counter 5 at 7 completes it with objectives 1
   and 2. Each queues its speech. dt, the time step in seconds, goes to lv8_UpdateMusic. Always returns 0. */
int __cdecl lv8_CheckComplexObjectives(float dt)
{
    if (mission_GetDistanceToPlayer("train_1_engine") <= TRAIN_WARN_DIST && lv8_train_warn_done == 0) {
        lv8_train_warn_done = 1;
        mission_SetFlag(8, 1);
        mission_SetObjectiveHidden(0, 1);
        mission_PlaySpeechDelayed(SPEECH_LU25I12, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_ZE25I13, 2.0f);
        lv8_music_update_on = 1;
    }
    if (mission_GetDistanceToPlayer("imp_trans2") <= TRANSPORT_WARN_DIST && lv8_transport_warn_done == 0) {
        lv8_transport_warn_done = 1;
        mission_SetFlag(6, 1);
        mission_PlaySpeechDelayed(SPEECH_LU25I08, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_ZE25I09, 2.0f);
        mission_PlaySpeechDelayed(SPEECH_KM25C03, 0.0f);
    }
    if (mission_GetFlag(5) == 1 && lv8_fail_done == 0) {
        lv8_fail_done = 1;
        mission_Fail();
        mission_SetCutSceneCamera("camera1");
        mission_PlaySpeechDelayed(SPEECH_ZE25I18, 0.0f);
        mission_SetSpeed("train_1_engine", 0.05f, false, 5.0f);
        mission_PlayJingle(6);
    }
    if (mission_GetCounter(3) == 1 && lv8_fail_done == 0) {
        lv8_fail_done = 1;
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_LU25I22, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R01, 2.0f);
    }
    if (mission_GetCounter(5) == 7 && lv8_win_done == 0) {
        lv8_win_done = 1;
        mission_Complete();
        mission_CompleteObjective(1);
        mission_CompleteObjective(2);
        mission_SetSpeed("train_1_engine", 0.025f, false, 5.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R29, 1.0f);
        mission_PlaySpeechDelayed(SPEECH_GR23I10b, 0.0f);
    }
    lv8_UpdateMusic(dt);
    return 0;
}

/* Game event that lv8_Init registers for flag 10 at 1: queues the voice line LU00R11. */
void __cdecl lv8_PlayLU00R11(void)
{
    mission_PlaySpeech(SPEECH_LU00R11);
}

/* Game event that lv8_Init registers for flag 12 at 1: queues the voice line KM00R37. */
void __cdecl lv8_PlayKM00R37(void)
{
    mission_PlaySpeech(SPEECH_KM00R37);
}

/* Game event that lv8_Init registers for flag 14 at 1: queues the voice line KM25I17. */
void __cdecl lv8_PlayKM25I17(void)
{
    mission_PlaySpeech(SPEECH_KM25I17);
}

/* Game event that lv8_Init registers for counter 5 at 2 or more: queues the voice lines R2_01 and LU25I15 and
   has train_1_engine's speed go to 0.5 within 5 seconds. */
void __cdecl lv8_PlayR2_01(void)
{
    mission_PlaySpeechDelayed(SPEECH_R2_01, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU25I15, 0.0f);
    mission_SetSpeed("train_1_engine", 0.5f, false, 5.0f);
}

/* Ends the music's alert and turns lv8_UpdateMusic off, without a change of song. */
void __cdecl lv8_ResetMusic(void)
{
    lv8_music_alert = 0;
    lv8_music_update_on = 0;
}

/* Picks the level's song by the player's distance to train_4_cargo, once lv8_CheckComplexObjectives has turned
   this on: song 1 of the level's music switch from the moment the distance is below MUSIC_ALERT_DIST, song 0
   again when it has not been so for MUSIC_HOLD_TIME. dt is the time step in seconds. lv8_music_alert is the
   number of the song as well. */
void __cdecl lv8_UpdateMusic(float dt)
{
    if (lv8_music_update_on != 0) {
        if (mission_GetDistanceToPlayer("train_4_cargo") < MUSIC_ALERT_DIST) {
            if (lv8_music_alert == 0) {
                lv8_music_alert = 1;
                mission_SetMusic("MUSICRNG_LevelSettings", lv8_music_alert);
            }
            lv8_music_hold_timer = MUSIC_HOLD_TIME;
        } else if (lv8_music_alert != 0) {
            lv8_music_hold_timer -= dt;
            if (lv8_music_hold_timer <= 0.0f) {
                lv8_music_alert = 0;
                mission_SetMusic("MUSICRNG_LevelSettings", lv8_music_alert);
            }
        }
    }
}
