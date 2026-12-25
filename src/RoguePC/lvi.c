#include "rs3d_decls.h"

/* lvi: the script of level 18, the gold medals' bonus level. Counter 3 at 6, counter 2 at 3 and counter 4 at
   8 complete objectives 1, 2 and 3, each with a cut scene, and the third completes the mission. It fails
   when the health of "reb_generator" falls below 65 or flag 7 is set; the script then deals the generator
   damage itself, five seconds later. The script asks for another song when counter 3 has come to 6 and for
   a third one with the cut scene on the AT-AT, in either order. */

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

/* ids of speech clips */
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_LU00R26
#define SPEECH_LU00R26 283
#endif
#ifndef SPEECH_LU00R37
#define SPEECH_LU00R37 294
#endif
#ifndef SPEECH_LU00R38
#define SPEECH_LU00R38 295
#endif
#ifndef SPEECH_LU12C04
#define SPEECH_LU12C04 311
#endif
#ifndef SPEECH_LU13I15
#define SPEECH_LU13I15 314
#endif
#ifndef SPEECH_LU14I20
#define SPEECH_LU14I20 318
#endif
#ifndef SPEECH_WE00R68
#define SPEECH_WE00R68 540
#endif
#ifndef SPEECH_WE11I05
#define SPEECH_WE11I05 550
#endif
#ifndef SPEECH_WE13I14
#define SPEECH_WE13I14 560
#endif
#ifndef SPEECH_GP53I01
#define SPEECH_GP53I01 700
#endif
#ifndef SPEECH_GP53I02
#define SPEECH_GP53I02 701
#endif
#ifndef SPEECH_CM14I25
#define SPEECH_CM14I25 6
#endif
#ifndef SPEECH_CM21I20
#define SPEECH_CM21I20 17
#endif
#ifndef SPEECH_GP53I03
#define SPEECH_GP53I03 702
#endif
#ifndef SPEECH_GP53I04
#define SPEECH_GP53I04 703
#endif

/* Starts level 18's script, as its Init hook: clears the script's variables, registers its five events and queues
   the first speech clip. Always returns 0. */
int __cdecl lvi_Init(void)
{
    lvi_fail_done = 0;
    lvi_cutscene_done = 0;
    lvi_win_done = 0;
    lvi_music_song = MUSIC_SWITCH_ENTER;

    mission_AddCondition(lvi_StartFlag120Timer, 0, 0, 2, 3);
    mission_AddCondition(lvi_PlayWE00R68, 0, 0, 3, 4);
    mission_AddCondition(lvi_StartCameraOnRogueTimer, 0, 0, 3, 6);
    mission_AddCondition(lvi_PlayWE11I05, 6, 1, 0, 0);
    mission_AddCondition(lvi_PlayWE13I14, 0, 0, 4, 4);

    mission_PlaySpeechDelayed(SPEECH_GP53I01, 0.0f);
    return 0;
}

/* Level 18's Restart hook, called after a lost life: does nothing and returns 0. */
int __cdecl lvi_Restart(void)
{
    return 0;
}

/* Level 18's CalculateFriendliesSaved hook, called as the level is left: does nothing and returns 0. */
int __cdecl lvi_CalculateFriendliesSaved(void)
{
    return 0;
}

/* Level 18's CheckComplexObjectives hook, called by the game loop with the frame time, which it does not use.
   Fails the mission, once, when reb_generator has less than 65 health left or flag 7 is set, and has the
   generator damaged 5 seconds later; completes it, with objective 3, once, when counter 4 is at 8. Always
   returns 0. */
int __cdecl lvi_CheckComplexObjectives(float dt)
{
    if (mission_GetHealth("reb_generator") < 65 && lvi_fail_done == 0) {
        mission_Fail();
        lvi_fail_done = 1;
        mission_SetCutSceneCamera("camera_fail");
        mission_PlaySpeechDelayed(SPEECH_CM21I20, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_CM14I25, 0.0f);
        mission_AddTimer(lvi_DamageRebGeneratorOnLowHealth, 5.0f);
    }
    if (mission_GetFlag(7) == 1 && lvi_fail_done == 0) {
        mission_Fail();
        lvi_fail_done = 1;
        mission_SetCutSceneCamera("camera_fail");
        mission_PlaySpeechDelayed(SPEECH_CM21I20, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_CM14I25, 0.0f);
        mission_AddTimer(lvi_DamageRebGeneratorOnFlag7, 5.0f);
    }
    /* note: lvi_fail_done is not looked at here, nor lvi_win_done above */
    if (mission_GetCounter(4) == 8 && lvi_win_done == 0) {
        mission_Complete();
        mission_SetCutSceneCamera("camera_win_cut_1");
        mission_PlaySpeechDelayed(SPEECH_GP53I03, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_GP53I04, 1.0f);
        mission_CompleteObjective(3);
        mission_PlayJingle(7);
        lvi_win_done = 1;
    }
    return 0;
}

/* Event of level 18, registered by lvi_Init for counter 2 at 3 or more: has lvi_SetFlag120 called 3 seconds later. */
void __cdecl lvi_StartFlag120Timer(void)
{
    mission_AddTimer(lvi_SetFlag120, 3.0f);
}

/* Event of level 18, 3 seconds after counter 2 has come to 3: asks for the cut-scene camera on the AT-AT, queues
   three speech clips, completes objective 2, sends the two wingmen's speeders along the path to the big battle,
   sets flag 120 and asks for the music switch's Fallback song, which mission_SetMusic ignores while a cut scene
   still runs, and for jingle 4. */
void __cdecl lvi_SetFlag120(void)
{
    mission_SetCutSceneCamera("Camera_on_ATAT");
    mission_PlaySpeechDelayed(SPEECH_LU00R37, 1.5f);
    mission_PlaySpeechDelayed(SPEECH_LU00R38, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU12C04, 2.0f);
    mission_CompleteObjective(2);
    mission_SwitchPath("wingman_speeder1", "wingman_to_big_battle");
    mission_SwitchPath("wingman_speeder2", "wingman_to_big_battle");
    lvi_cutscene_done = 1;
    mission_SetFlag(120, 1);
    lvi_music_song = MUSIC_SWITCH_FALLBACK;
    mission_SetMusic("MUSICRNG_LevelSettings", lvi_music_song);
    mission_PlayJingle(4);
}

/* Event of level 18, registered by lvi_Init for counter 3 at 6 or more: has lvi_SetCameraOnRogue called 5 seconds
   later and asks for the music switch's Choice1 song, which mission_SetMusic ignores while a cut scene runs. */
void __cdecl lvi_StartCameraOnRogueTimer(void)
{
    mission_AddTimer(lvi_SetCameraOnRogue, 5.0f);
    lvi_music_song = MUSIC_SWITCH_CHOICE1;
    mission_SetMusic("MUSICRNG_LevelSettings", lvi_music_song);
}

/* Event of level 18, 5 seconds after counter 3 has come to 6: asks for the cut-scene camera Camera_on_Rogue,
   queues three speech clips, completes objective 1 and plays jingle 3. */
void __cdecl lvi_SetCameraOnRogue(void)
{
    mission_SetCutSceneCamera("Camera_on_Rogue");
    mission_PlaySpeechDelayed(SPEECH_GP53I02, 1.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R26, 0.0f);
    mission_CompleteObjective(1);
    mission_PlayJingle(3);
}

/* Event of level 18, registered by lvi_Init for counter 3 at 4 or more: queues two speech clips. */
void __cdecl lvi_PlayWE00R68(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R68, 0.5f);
    mission_PlaySpeechDelayed(SPEECH_LU14I20, 0.0f);
}

/* Event of level 18, registered by lvi_Init for counter 4 at 4 or more: queues two speech clips. */
void __cdecl lvi_PlayWE13I14(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE13I14, 0.5f);
    mission_PlaySpeechDelayed(SPEECH_LU13I15, 0.0f);
}

/* Event of level 18, registered by lvi_Init for flag 6 being set: queues a speech clip if counter 3 is at 6 just
   then and lvi_SetFlag120 has not run yet. It is not tried again later. */
void __cdecl lvi_PlayWE11I05(void)
{
    if (lvi_cutscene_done == 0 && mission_GetCounter(3) == 6) {
        lvi_cutscene_done = 1;
        mission_PlaySpeechDelayed(SPEECH_WE11I05, 0.0f);
    }
}

/* Event of level 18, 5 seconds after the mission has failed over reb_generator's health, which was below 65 then:
   deals the generator 66 damage. */
void __cdecl lvi_DamageRebGeneratorOnLowHealth(void)
{
    mission_DamageObject("reb_generator", 66);
}

/* Event of level 18, 5 seconds after the mission has failed over flag 7: deals reb_generator 801 damage. */
void __cdecl lvi_DamageRebGeneratorOnFlag7(void)
{
    mission_DamageObject("reb_generator", 801);
}
