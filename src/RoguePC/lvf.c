#include "rs3d_decls.h"

/* lvf: the script of level 15, Calamari, with its three world devastators, "Dev_South", "Dev_North" and
   "Dev_East". The mission is completed once counter 2 is at 3 and counters 10 to 12 add up to 20; it fails
   when counter 1 reaches a limit that is lower the higher the difficulty. The music follows the player's
   distance to one devastator after another, going on to the next as counters 120, 121 and 122 come: the
   Choice1 song near it, EnterMusic away from it, and Fallback once all three counters have come. */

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

/* voice lines, by the names of their clips */
#ifndef SPEECH_GE41C02
#define SPEECH_GE41C02 72
#endif
#ifndef SPEECH_KM00R19
#define SPEECH_KM00R19 186
#endif
#ifndef SPEECH_WE00R24
#define SPEECH_WE00R24 491
#endif
#ifndef SPEECH_WE00R41
#define SPEECH_WE00R41 508
#endif
#ifndef SPEECH_WE13I14
#define SPEECH_WE13I14 560
#endif
#ifndef SPEECH_WE41I04
#define SPEECH_WE41I04 592
#endif
#ifndef SPEECH_R2_05
#define SPEECH_R2_05 624
#endif
#ifndef SPEECH_GP00R05
#define SPEECH_GP00R05 659
#endif
#ifndef SPEECH_GP41I04
#define SPEECH_GP41I04 687
#endif
#ifndef SPEECH_GP41I05
#define SPEECH_GP41I05 688
#endif
#ifndef SPEECH_WE41I03
#define SPEECH_WE41I03 591
#endif
#ifndef SPEECH_GP41I02
#define SPEECH_GP41I02 685
#endif
#ifndef SPEECH_GP41I03
#define SPEECH_GP41I03 686
#endif

/* Level 15's start: clears what the script keeps and registers its ten game events, each called once.
   Returns 0. */
int __cdecl lvf_Init(void)
{
    lvf_end_done = 0;
    lvf_dev_south_said = 0;
    lvf_counter2_said = 0;
    lvf_music_song = MUSIC_SWITCH_ENTER;
    lvf_music_hold = 0.0f;
    mission_AddCondition(lvf_SetFlag7, 0, 0, 2, 1);
    mission_AddCondition(lvf_SetFlag6, 0, 0, 2, 2);
    mission_AddCondition(lvf_PlayWE13I14, 0, 0, 3, 5);
    mission_AddCondition(lvf_PlayGP41I04, 18, 1, 0, 0);
    mission_AddCondition(lvf_PlayGE41C02, 0, 0, 1, 8);
    mission_AddCondition(lvf_PlayGP00R05, 0, 0, 1, 5);
    mission_AddCondition(lvf_PlayKM00R19, 0, 0, 1, 2);
    mission_AddCondition(lvf_ClearMusicHold, 0, 0, 120, 1);
    mission_AddCondition(lvf_ClearMusicHold, 0, 0, 121, 1);
    mission_AddCondition(lvf_ClearMusicHold, 0, 0, 122, 1);
    return 0;
}

/* Level 15's hook for the restart after a lost craft: does nothing. Returns 0. */
int __cdecl lvf_Restart(void)
{
    return 0;
}

/* Level 15's hook for the tally at the level's end: puts 92 less counters 1 and 5 into the statistics as
   the friendlies saved. Returns 0. */
int __cdecl lvf_CalculateFriendliesSaved(void)
{
    int counter_1;
    int counter_5;

    counter_1 = mission_GetCounter(1);
    counter_5 = mission_GetCounter(5);
    mission_SetFriendliesSaved(92 - (counter_1 + counter_5));
    return 0;
}

/* Level 15's check of every frame in which the mission is being played. Until it has ended the mission, it
   fails it once counter 1 is at least 25, 18, 11 or 9 (difficulty 0 to 3), and completes it with objective 2
   once counter 2 is at least 3 and counters 10 to 12 add up to 20. It also queues, each once, two clips when
   the player is within 15 of "Dev_South", and two when counter 2 is 3 while counters 10 to 12 add up to less
   than 20. Then it updates the music. Returns 0. */
int __cdecl lvf_CheckComplexObjectives(float dt)
{
    int counter_10;
    int counter_11;
    int counter_12;
    int counter_sum;

    counter_10 = mission_GetCounter(10);
    counter_11 = mission_GetCounter(11);
    counter_12 = mission_GetCounter(12);
    counter_sum = counter_10 + counter_11 + counter_12;

    if (lvf_end_done == 0) {
        if (mission_GetCounter(1) >= 25 && mission_GetDifficulty() == 0) {
            lvf_end_done = 1;
            mission_Fail();
            mission_PlaySpeech(SPEECH_WE41I04);
        }
        if (mission_GetCounter(1) >= 18 && mission_GetDifficulty() == 1) {
            lvf_end_done = 1;
            mission_Fail();
            mission_PlaySpeech(SPEECH_WE41I04);
        }
        if (mission_GetCounter(1) >= 11 && mission_GetDifficulty() == 2) {
            lvf_end_done = 1;
            mission_Fail();
            mission_PlaySpeech(SPEECH_WE41I04);
        }
        if (mission_GetCounter(1) >= 9 && mission_GetDifficulty() == 3) {
            lvf_end_done = 1;
            mission_Fail();
            mission_PlaySpeech(SPEECH_WE41I04);
        }
        /* note: lvf_end_done is not tested again, so a frame that fails the mission can complete it too */
        if (mission_GetCounter(2) >= 3 && counter_sum == 20) {
            lvf_end_done = 1;
            mission_Complete();
            mission_CompleteObjective(2);
        }

        if (lvf_dev_south_said == 0 && mission_GetDistanceToPlayer("Dev_South") <= 15.0f) {
            lvf_dev_south_said = 1;
            mission_PlaySpeechDelayed(SPEECH_R2_05, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_GP41I03, 1.0f);
        }
        if (lvf_counter2_said == 0 && counter_sum < 20 && mission_GetCounter(2) == 3) {
            lvf_counter2_said = 1;
            mission_PlaySpeechDelayed(SPEECH_WE41I03, 2.0f);
            mission_PlaySpeechDelayed(SPEECH_GP41I02, 2.0f);
        }
    }
    lvf_UpdateMusic(dt);
    return 0;
}

/* Event of level 15, once counter 2 is at least 1: queues a speech clip and sets flag 7. */
void __cdecl lvf_SetFlag7(void)
{
    mission_PlaySpeech(SPEECH_WE00R41);
    mission_SetFlag(7, 1);
}

/* Event of level 15, once counter 2 is at least 2: queues a speech clip and sets flag 6. */
void __cdecl lvf_SetFlag6(void)
{
    mission_PlaySpeech(SPEECH_WE00R24);
    mission_SetFlag(6, 1);
}

/* Event of level 15, once counter 3 is at least 5: queues a speech clip. */
void __cdecl lvf_PlayWE13I14(void)
{
    mission_PlaySpeech(SPEECH_WE13I14);
}

/* Event of level 15, once flag 18 is set: queues two speech clips. */
void __cdecl lvf_PlayGP41I04(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP41I04, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_GP41I05, 0.0f);
}

/* Event of level 15, once counter 1 is at least 8: queues a speech clip. */
void __cdecl lvf_PlayGE41C02(void)
{
    mission_PlaySpeech(SPEECH_GE41C02);
}

/* Event of level 15, once counter 1 is at least 5: queues a speech clip. */
void __cdecl lvf_PlayGP00R05(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP00R05, 0.0f);
}

/* Event of level 15, once counter 1 is at least 2: queues a speech clip. */
void __cdecl lvf_PlayKM00R19(void)
{
    mission_PlaySpeechDelayed(SPEECH_KM00R19, 0.0f);
}

/* Picks level 15's song, dt seconds after the last call. The object it goes by is "Dev_South" while counter
   120 is 0, then "Dev_North" while 121 is 0, then "Dev_East" while 122 is 0. Nearer than 30 to it the song is
   Choice1; farther away EnterMusic comes back once lvf_music_hold, set to 6 seconds in every call made nearer
   than 30, has run down. With all three counters set the song is Fallback. */
void __cdecl lvf_UpdateMusic(float dt)
{
    float dist;

    if (mission_GetCounter(120) == 0) {
        dist = mission_GetDistanceToPlayer("Dev_South");
    } else if (mission_GetCounter(121) == 0) {
        dist = mission_GetDistanceToPlayer("Dev_North");
    } else if (mission_GetCounter(122) == 0) {
        dist = mission_GetDistanceToPlayer("Dev_East");
    } else {
        if (lvf_music_song == MUSIC_SWITCH_FALLBACK) {
            return;
        }
        lvf_music_song = MUSIC_SWITCH_FALLBACK;
        mission_SetMusic("MUSICRNG_LevelSettings", lvf_music_song);
        return;
    }

    if (dist < 30.0f) {
        if (lvf_music_song != MUSIC_SWITCH_CHOICE1) {
            lvf_music_song = MUSIC_SWITCH_CHOICE1;
            mission_SetMusic("MUSICRNG_LevelSettings", lvf_music_song);
        }
        lvf_music_hold = 6.0f;
    } else if (lvf_music_song == MUSIC_SWITCH_CHOICE1) {
        lvf_music_hold -= dt;
        if (lvf_music_hold <= 0.0f) {
            lvf_music_song = MUSIC_SWITCH_ENTER;
            mission_SetMusic("MUSICRNG_LevelSettings", lvf_music_song);
        }
    }
}

/* Event of level 15, registered for each of counters 120 to 122 being at least 1: ends the wait before
   lvf_UpdateMusic may leave Choice1. While the player is near the next object, that function sets it again. */
void __cdecl lvf_ClearMusicHold(void)
{
    lvf_music_hold = 0.0f;
}
