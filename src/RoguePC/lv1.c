#include "rs3d_decls.h"

/* lv1: the script of level 1, Barkhesh. Flag 6 completes the mission with objective 1, and five losses in
   counter 13 fail it. The rest is voice lines, and the convoy's music, for the flags and counters that
   change on the way. */

/* what the level starts with, less the losses that counters 40, 13 and 41 hold: the friendlies saved */
#ifndef LV1_NUM_FRIENDLIES
#define LV1_NUM_FRIENDLIES 19
#endif

/* the first song of a music switch, as mission_SetMusic counts them */
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0
#endif

/* voice lines, by the names of their clips */
#ifndef SPEECH_CM15I10
#define SPEECH_CM15I10 11
#endif
#ifndef SPEECH_DA12C03
#define SPEECH_DA12C03 47
#endif
#ifndef SPEECH_GR12I05
#define SPEECH_GR12I05 76
#endif
#ifndef SPEECH_GR12I06
#define SPEECH_GR12I06 77
#endif
#ifndef SPEECH_LU00R04
#define SPEECH_LU00R04 256
#endif
#ifndef SPEECH_WE00R37
#define SPEECH_WE00R37 504
#endif
#ifndef SPEECH_WE00R68
#define SPEECH_WE00R68 540
#endif
#ifndef SPEECH_WE12I11a
#define SPEECH_WE12I11a 556
#endif
#ifndef SPEECH_GP12I01
#define SPEECH_GP12I01 668
#endif
#ifndef SPEECH_GR12I10
#define SPEECH_GR12I10 80
#endif

/* Starts level 1's script: queues the voice lines DA12C03 and LU00R04 and registers the level's seven events, each
   for a counter that reaches a value or a flag that is set. Returns 0. */
int __cdecl lv1_Init(void)
{
    lv1_ended = 0;
    lv1_unused = 0;
    lv1_said_DA12C03 = 0;
    /* note: always so, right behind the store */
    if (lv1_said_DA12C03 == 0) {
        lv1_said_DA12C03 = 1;
        mission_PlaySpeechDelayed(SPEECH_DA12C03, 2.0f);
        mission_PlaySpeechDelayed(SPEECH_LU00R04, 0.0f);
    }
    mission_AddCondition(lv1_PlayCM15I10, 0, 0, 13, 2);
    mission_AddCondition(lv1_PlayWE12I11a, 0, 0, 13, 3);
    mission_AddCondition(lv1_PlayGR12I05, 7, 1, 0, 0);
    mission_AddCondition(lv1_PlayWE00R68OnCounter10, 0, 0, 10, 1);
    mission_AddCondition(lv1_PlayGR12I06, 0, 0, 50, 1);
    mission_AddCondition(lv1_PlayWE00R37, 5, 1, 0, 0);
    mission_AddCondition(lv1_PlayWE00R68OnFlag14, 14, 1, 0, 0);
    lv1_ended = 0;
    lv1_unused = 0;
    return 0;
}

/* Level 1's hook for the restart after a lost life: does nothing and returns 0. */
int __cdecl lv1_Restart(void)
{
    return 0;
}

/* Reports level 1's friendlies saved as the level is left: LV1_NUM_FRIENDLIES less what counters 40, 13 and 41
   hold. Returns 0. */
int __cdecl lv1_CalculateFriendliesSaved(void)
{
    int lost = mission_GetCounter(40) + mission_GetCounter(13) + mission_GetCounter(41);

    mission_SetFriendliesSaved(LV1_NUM_FRIENDLIES - lost);
    return 0;
}

/* Level 1's check, called by the game loop with the frame's time, which it does not use: fails the mission, with
   a voice line, once counter 13 is at 5, and completes it, with objective 1, once flag 6 is set. After a call that
   found either, it does nothing more. Returns 0. */
int __cdecl lv1_CheckComplexObjectives(float dt)
{
    if (lv1_ended == 0) {
        if (mission_GetCounter(13) >= 5) {
            mission_Fail();
            mission_PlaySpeechDelayed(SPEECH_GR12I10, 1.0f);
            lv1_ended = 1;
        }
        if (mission_GetFlag(6) == 1) {
            lv1_ended = 1;
            mission_Complete();
            mission_CompleteObjective(1);
        }
    }
    return 0;
}

/* The event of counter 13 at 2: queues the voice line CM15I10. */
void __cdecl lv1_PlayCM15I10(void)
{
    mission_PlaySpeechDelayed(SPEECH_CM15I10, 0.0f);
}

/* The event of flag 7: queues the voice lines GR12I05 and GP12I01 and asks for the EnterMusic song of the music
   switch MUSICRNG_ConvoyStart. */
void __cdecl lv1_PlayGR12I05(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR12I05, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GP12I01, 3.0f);
    mission_SetMusic("MUSICRNG_ConvoyStart", MUSIC_SWITCH_ENTER);
}

/* The event of counter 10 at 1: queues the voice line WE00R68. */
void __cdecl lv1_PlayWE00R68OnCounter10(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R68, 1.0f);
}

/* The event of counter 50 at 1: queues the voice line GR12I06. */
void __cdecl lv1_PlayGR12I06(void)
{
    mission_PlaySpeechDelayed(SPEECH_GR12I06, 0.5f);
}

/* The event of flag 5: queues the voice line WE00R37. */
void __cdecl lv1_PlayWE00R37(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R37, 0.3f);
}

/* The event of counter 13 at 3: queues the voice line WE12I11a. */
void __cdecl lv1_PlayWE12I11a(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE12I11a, 0.5f);
}

/* The event of flag 14: queues the voice lines WE00R68 and GR12I06. */
void __cdecl lv1_PlayWE00R68OnFlag14(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R68, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GR12I06, 2.0f);
}
