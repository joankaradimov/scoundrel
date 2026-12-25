#include "rs3d_decls.h"

/* lvd: the script of level 13, Sullust. Counter 50 at 12 completes objective 1, with a cut scene and voice
   lines, and counter 60 at 1 completes the mission; the script itself never fails it. The level counts no
   friendlies saved. */

#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0 /* the songs of a music switch, as mission_SetMusic counts them */
#endif
#ifndef SPEECH_KM34I06
#define SPEECH_KM34I06 245
#endif
#ifndef SPEECH_LU34I05
#define SPEECH_LU34I05 369
#endif
#ifndef SPEECH_LU34I07
#define SPEECH_LU34I07 370
#endif
#ifndef SPEECH_GP00R14
#define SPEECH_GP00R14 754
#endif

/* The level's start hook: clears the latch of the "Camera_01" scene, sets the laser homing rate to 7.5 and
   registers the level's two game events. Returns 0, which the caller drops. */
int __cdecl lvd_Init(void)
{
    lvd_camera01_done = 0;
    mission_SetLaserHomingRate(7.5f);
    mission_AddCondition(lvd_PlayLU34I05, 0, 0, 50, 1);
    mission_AddCondition(lvd_PlayGP00R14, 0, 0, 100, 1);
    return 0;
}

/* The level's restart hook, called after a lost life: does nothing and returns 0. */
int __cdecl lvd_Restart(void)
{
    return 0;
}

/* The level's exit hook: does nothing and returns 0, so it sets no number of friendlies saved. */
int __cdecl lvd_CalculateFriendliesSaved(void)
{
    return 0;
}

/* The level's objective check, called each frame while the level is being played; dt is not used. Completes the
   level once counter 60 is at least 1. The first time it finds counter 50 at exactly 12 it asks for the cut-scene
   camera "Camera_01", marks objective 1 as completed, queues two speech clips, and asks for the EnterMusic song
   of the level's music switch and for jingle 3. Returns 0. */
int __cdecl lvd_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(60) >= 1) {
        mission_Complete();
    }
    if (mission_GetCounter(50) == 12 && lvd_camera01_done == 0) {
        lvd_camera01_done = 1;
        mission_SetCutSceneCamera("Camera_01");
        mission_CompleteObjective(1);
        mission_PlaySpeechDelayed(SPEECH_KM34I06, 0.0f);
        mission_PlaySpeechDelayed(SPEECH_LU34I07, 0.5f);
        mission_SetMusic("MUSICRNG_LevelSettings", MUSIC_SWITCH_ENTER);
        mission_PlayJingle(3);
    }
    return 0;
}

/* Game event of lvd_Init, for counter 50 at 1 or more: queues speech clip LU34I05. */
void __cdecl lvd_PlayLU34I05(void)
{
    mission_PlaySpeech(SPEECH_LU34I05);
}

/* Game event of lvd_Init, for counter 100 at 1 or more: queues speech clip GP00R14. */
void __cdecl lvd_PlayGP00R14(void)
{
    mission_PlaySpeech(SPEECH_GP00R14);
}
