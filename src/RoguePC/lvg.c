#include "rs3d_decls.h"

/* lvg: the script of level 16, the bronze medals' bonus level. Flag 3 ends it: with flag 7, 8 or 9 set the
   mission is completed with 3, 2 or 1 friendlies saved, with none of them it fails. It also fails for
   certain pairs of flags 4 to 9, for flag 20, 21 or 22, and when counter 2 has come to 2: it counts the
   player as too high once in 1.5 seconds, so one climb that lasts is enough. Flags 7 to 9 choose the level's
   song too. The six opening voice lines are left out when the level is tried again. */

/* the songs of a level's music switch, as mission_SetMusic takes them */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif
#ifndef MUSIC_SWITCH_CHOICE1
#define MUSIC_SWITCH_CHOICE1 1
#endif
#ifndef MUSIC_SWITCH_FALLBACK
#define MUSIC_SWITCH_FALLBACK 2
#endif
#ifndef MUSIC_SWITCH_LEAVE
#define MUSIC_SWITCH_LEAVE 3
#endif

/* voice lines, by the names of their clips */
#ifndef SPEECH_LU21I16
#define SPEECH_LU21I16 328
#endif
#ifndef SPEECH_WE00R29
#define SPEECH_WE00R29 496
#endif
#ifndef SPEECH_WEBLC06
#define SPEECH_WEBLC06 594
#endif
#ifndef SPEECH_DABLC04
#define SPEECH_DABLC04 57
#endif
#ifndef SPEECH_DABLI08
#define SPEECH_DABLI08 58
#endif
#ifndef SPEECH_LU15I08
#define SPEECH_LU15I08 323
#endif
#ifndef SPEECH_LUBLC01
#define SPEECH_LUBLC01 382
#endif
#ifndef SPEECH_LUBLC02
#define SPEECH_LUBLC02 383
#endif
#ifndef SPEECH_LUBLC05
#define SPEECH_LUBLC05 384
#endif
#ifndef SPEECH_LUBLI09
#define SPEECH_LUBLI09 385
#endif
#ifndef SPEECH_LUBLI10
#define SPEECH_LUBLI10 386
#endif
#ifndef SPEECH_WEBLI11
#define SPEECH_WEBLI11 595
#endif
#ifndef SPEECH_ZEBLC03
#define SPEECH_ZEBLC03 618
#endif
#ifndef SPEECH_ZEBLI07
#define SPEECH_ZEBLI07 619
#endif

/* the game flags the script sets when it ends the mission; the ends by flags 20 to 22 set neither */
#ifndef LVG_FLAG_LOST
#define LVG_FLAG_LOST 10
#endif
#ifndef LVG_FLAG_WON
#define LVG_FLAG_WON 11
#endif

/* Level 16's start: clears what the script keeps. Returns 0. */
int __cdecl lvg_Init(void)
{
    lvg_intro_said = 0;
    lvg_end_done = 0;
    lvg_above_ceiling_done = 0;
    lvg_fail_flag20_done = 0;
    lvg_fail_flag21_done = 0;
    lvg_fail_flag22_done = 0;
    lvg_music_song = MUSIC_SWITCH_ENTER;
    lvg_end_jingle_done = 0;
    return 0;
}

/* Level 16's hook for the restart after a lost craft: does nothing. Returns 0. */
int __cdecl lvg_Restart(void)
{
    return 0;
}

/* Level 16's hook for the tally at the level's end: does nothing; lvg_CheckComplexObjectives stores the
   friendlies saved itself, but for the ends by flags 20 to 22. Returns 0. */
int __cdecl lvg_CalculateFriendliesSaved(void)
{
    return 0;
}

/* Level 16's check of every frame in which the mission is being played. On the first attempt it queues the
   opening clips, once. Flag 3 with flag 7, 8 or 9 completes the mission with 3, 2 or 1 friendlies saved; flag 3
   with none of them fails it, and so do flags 5 and 7, 4 and 9, and 6 and 8 together. A player above y -24, as
   mission_GetPlayerY gives it, hears a clip and adds 1 to counter 2, at most once in 1.5 seconds; at 2 the
   mission fails. Flags 20, 21 and 22 fail it too, without the camera of the other ends. Then it updates the
   music. Returns 0. */
int __cdecl lvg_CheckComplexObjectives(float dt)
{
    if (mission_IsRetry() == 0 && lvg_intro_said == 0) {
        lvg_intro_said = 1;
        mission_PlaySpeechDelayed(SPEECH_LUBLC01, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LUBLC02, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_ZEBLC03, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_DABLC04, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LUBLC05, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_WEBLC06, 0.0f);
    }

    if (mission_GetFlag(3) == 1 && mission_GetFlag(7) == 1 && lvg_end_done == 0) {
        mission_Complete();
        mission_SetCutSceneCamera("Camera_Win");
        mission_PlaySpeechDelayed(SPEECH_LUBLI10, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_WEBLI11, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU21I16, 0.0f);
        mission_SetFlag(LVG_FLAG_WON, 1);
        mission_SetFriendliesSaved(3);
        lvg_end_done = 1;
    }
    if (mission_GetFlag(3) == 1 && mission_GetFlag(8) == 1 && lvg_end_done == 0) {
        mission_Complete();
        mission_SetCutSceneCamera("Camera_Win");
        mission_PlaySpeechDelayed(SPEECH_LUBLI09, 0.0f);
        mission_SetFlag(LVG_FLAG_WON, 1);
        mission_SetFriendliesSaved(2);
        lvg_end_done = 1;
    }
    if (mission_GetFlag(3) == 1 && mission_GetFlag(9) == 1 && lvg_end_done == 0) {
        mission_Complete();
        mission_SetCutSceneCamera("Camera_Win");
        mission_PlaySpeechDelayed(SPEECH_LUBLI09, 0.0f);
        mission_SetFlag(LVG_FLAG_WON, 1);
        mission_SetFriendliesSaved(1);
        lvg_end_done = 1;
    }

    if (mission_GetFlag(5) == 1 && mission_GetFlag(7) == 1 && lvg_end_done == 0) {
        mission_Fail();
        mission_SetCutSceneCamera("Camera_Lose");
        mission_PlaySpeechDelayed(SPEECH_DABLI08, 0.0f);
        mission_SetFlag(LVG_FLAG_LOST, 1);
        mission_SetFriendliesSaved(0);
        lvg_end_done = 1;
    }
    if (mission_GetFlag(4) == 1 && mission_GetFlag(9) == 1 && lvg_end_done == 0) {
        mission_Fail();
        mission_SetCutSceneCamera("Camera_Lose");
        mission_PlaySpeechDelayed(SPEECH_DABLI08, 0.0f);
        mission_SetFlag(LVG_FLAG_LOST, 1);
        mission_SetFriendliesSaved(0);
        lvg_end_done = 1;
    }
    if (mission_GetFlag(6) == 1 && mission_GetFlag(8) == 1 && lvg_end_done == 0) {
        mission_Fail();
        mission_SetCutSceneCamera("Camera_Lose");
        mission_PlaySpeechDelayed(SPEECH_DABLI08, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU15I08, 0.0f);
        mission_SetFlag(LVG_FLAG_LOST, 1);
        mission_SetFriendliesSaved(0);
        lvg_end_done = 1;
    }
    if (mission_GetFlag(3) == 1 && mission_GetFlag(8) == 0 && mission_GetFlag(9) == 0 && mission_GetFlag(7) == 0
        && lvg_end_done == 0) {
        mission_Fail();
        mission_SetCutSceneCamera("Camera_Lose");
        mission_PlaySpeechDelayed(SPEECH_ZEBLI07, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_DABLI08, 0.0f);
        lvg_end_done = 1;
        mission_SetFlag(LVG_FLAG_LOST, 1);
        mission_SetFriendliesSaved(0);
    }

    /* y points down */
    if (mission_GetPlayerY() < -24.0f && lvg_above_ceiling_done == 0) {
        lvg_above_ceiling_done = 1;
        mission_PlaySpeech(SPEECH_ZEBLI07);
        mission_AddCounter(2, 1);
        mission_AddTimer(lvg_ClearAboveCeiling, 1.5f);
    }
    /* note: this end does not test lvg_end_done, so it can follow another one in the same frame */
    if (mission_GetCounter(2) >= 2) {
        mission_Fail();
        mission_SetCutSceneCamera("Camera_Lose");
        mission_PlaySpeechDelayed(SPEECH_ZEBLI07, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_DABLI08, 0.0f);
        lvg_end_done = 1;
        mission_SetFlag(LVG_FLAG_LOST, 1);
        mission_SetFriendliesSaved(0);
    }

    /* note: these three neither test nor set lvg_end_done */
    if (mission_GetFlag(20) == 1 && lvg_fail_flag20_done == 0) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE00R29, 0.0f);
        lvg_fail_flag20_done = 1;
    }
    if (mission_GetFlag(21) == 1 && lvg_fail_flag21_done == 0) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE00R29, 0.0f);
        lvg_fail_flag21_done = 1;
    }
    if (mission_GetFlag(22) == 1 && lvg_fail_flag22_done == 0) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_WE00R29, 0.0f);
        lvg_fail_flag22_done = 1;
    }
    lvg_UpdateMusic(dt);
    return 0;
}

/* Timer event of level 16, 1.5 seconds after lvg_CheckComplexObjectives found the player too high: lets it do
   so again. */
void __cdecl lvg_ClearAboveCeiling(void)
{
    lvg_above_ceiling_done = 0;
}

/* Picks level 16's song: Choice1, Fallback or LeaveMusic, once flag 9, 8 or 7 is set (9 before 8 before 7), and
   until then EnterMusic, asked for again in every call. Once one of the three is picked, it plays one jingle at
   the end: 0 when flag 3 is set, else 1 when lvg_end_done is. It does not use dt. */
void __cdecl lvg_UpdateMusic(float dt)
{
    if (lvg_music_song == MUSIC_SWITCH_ENTER) {
        if (mission_GetFlag(9) != 0) {
            lvg_music_song = MUSIC_SWITCH_CHOICE1;
        } else if (mission_GetFlag(8) != 0) {
            lvg_music_song = MUSIC_SWITCH_FALLBACK;
        } else if (mission_GetFlag(7) != 0) {
            lvg_music_song = MUSIC_SWITCH_LEAVE;
        }
        mission_SetMusic("MUSICRNG_LevelSettings", lvg_music_song);
    } else if (lvg_end_jingle_done == 0) {
        if (mission_GetFlag(3) != 0) {
            lvg_end_jingle_done = 1;
            mission_PlayJingle(0);
        } else if (lvg_end_done != 0) {
            lvg_end_jingle_done = 1;
            mission_PlayJingle(1);
        }
    }
}
