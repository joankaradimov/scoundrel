#include "rs3d_decls.h"

/* lvb: the script of level 11, the escape from Fest. The mission is completed once flag 22, the heavy lifter
   shuttle's, and flag 124, which completes objective 2, have both come, in either order; counter 86 at 3 or
   counter 87 at 1 fails it. Flags 123 and 125 switch on the twin laser and the missile turrets, which are off at the
   start. Mission timer 7 keeps apart the speech events, some with a cut scene, that
   lvb_CheckComplexObjectives starts, each of them once. The music goes over to the Fallback song while flag
   111 is set and for six seconds after it, as long as flag 125 is set and flag 124 is not. */

/* the mission timer that spaces the level's speech */
#ifndef SPEECH_TIMER
#define SPEECH_TIMER 7
#endif
/* what SPEECH_TIMER has to show before the next speech event may start */
#ifndef SPEECH_GAP
#define SPEECH_GAP 12.0f
#endif
/* how near one of the three AT-PTs has to be to player 0's craft */
#ifndef ATPT_NEAR_DIST
#define ATPT_NEAR_DIST 16.0f
#endif
/* the friendlies saved when counters 86 and 88 are both 0 */
#ifndef NUM_FRIENDLIES
#define NUM_FRIENDLIES 7
#endif
/* classes of turrets, as mission_SetTurretActive takes them */
#ifndef GTURRET_TWIN_LASER
#define GTURRET_TWIN_LASER 0
#endif
#ifndef GTURRET_MISSILE
#define GTURRET_MISSILE 1
#endif
/* the songs of the level's music switch, as mission_SetMusic takes them: its members EnterMusic, Choice1,
   Fallback and LeaveMusic */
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
/* seconds the song MUSIC_SWITCH_FALLBACK goes on once flag 111 is 0 again */
#ifndef MUSIC_HOLD_TIME
#define MUSIC_HOLD_TIME 6.0f
#endif

/* queued last where counter 87 fails the mission */
#ifndef SPEECH_GR13I09
#define SPEECH_GR13I09 85
#endif
/* voice lines, by the names of their clips */
#ifndef SPEECH_IV32I04
#define SPEECH_IV32I04 146
#endif
#ifndef SPEECH_KM00R06
#define SPEECH_KM00R06 173
#endif
#ifndef SPEECH_LU00R12
#define SPEECH_LU00R12 264
#endif
#ifndef SPEECH_LU00R25
#define SPEECH_LU00R25 282
#endif
#ifndef SPEECH_LU00R26
#define SPEECH_LU00R26 283
#endif
#ifndef SPEECH_LU32I08
#define SPEECH_LU32I08 362
#endif
#ifndef SPEECH_WE00R37
#define SPEECH_WE00R37 504
#endif
#ifndef SPEECH_WE00R69
#define SPEECH_WE00R69 541
#endif
#ifndef SPEECH_WE00R70
#define SPEECH_WE00R70 542
#endif
#ifndef SPEECH_GP00R14
#define SPEECH_GP00R14 754
#endif
#ifndef SPEECH_DA00R27
#define SPEECH_DA00R27 45
#endif
#ifndef SPEECH_FE00R08
#define SPEECH_FE00R08 66
#endif
#ifndef SPEECH_GR14I26
#define SPEECH_GR14I26 93
#endif
#ifndef SPEECH_JA00R09
#define SPEECH_JA00R09 155
#endif
#ifndef SPEECH_LU32C03
#define SPEECH_LU32C03 361
#endif
#ifndef SPEECH_LU32I09
#define SPEECH_LU32I09 363
#endif
#ifndef SPEECH_LU32I11
#define SPEECH_LU32I11 364
#endif
#ifndef SPEECH_WE32I05
#define SPEECH_WE32I05 583
#endif
#ifndef SPEECH_WE32I06
#define SPEECH_WE32I06 584
#endif
#ifndef SPEECH_WE32I10
#define SPEECH_WE32I10 586
#endif
#ifndef SPEECH_ZE00R10
#define SPEECH_ZE00R10 605
#endif

/* Starts level 11, the escape from Fest: clears what the script keeps between its calls, hides objective 2,
   switches the twin laser and the missile turrets off, sets flag 12 and the laser homing rate, and registers
   the level's three game events. lvb_music_song starts as MUSIC_SWITCH_LEAVE, though no song is asked for here.
   Always returns 0. */
int __cdecl lvb_Init(void)
{
    lvb_shuttle_win_done = 0;
    lvb_facility_win_done = 0;
    lvb_win_done = 0;
    lvb_facility_cam_done = 0;
    lvb_said_LU00R12 = 0;
    lvb_objective1_done = 0;
    lvb_objective3_done = 0;
    lvb_said_LU32I08 = 0;
    lvb_said_IV32I04 = 0;
    lvb_atpt_near_done = 0;
    lvb_turret0_on_done = 0;
    lvb_turret1_on_done = 0;
    lvb_speech_busy = 0;
    lvb_music_started = 0;
    lvb_win_music = 0;
    lvb_music_next = MUSIC_SWITCH_LEAVE;
    lvb_music_song = MUSIC_SWITCH_LEAVE;
    lvb_music_hold_timer = 0.0f;
    mission_SetObjectiveHidden(1, 2);
    mission_SetTurretActive(GTURRET_TWIN_LASER, 0);
    mission_SetTurretActive(GTURRET_MISSILE, 0);
    mission_SetFlag(12, 1);
    mission_SetLaserHomingRate(7.5f);
    mission_AddCondition(lvb_PlayKM00R06, 55, 1, 0, 0);
    mission_AddCondition(lvb_PlayWE00R37, 0, 0, 11, 4);
    mission_AddCondition(lvb_PlayGP00R14, 92, 1, 0, 0);
    return 0;
}

/* Level 11's restart hook: does nothing and returns 0. */
int __cdecl lvb_Restart(void)
{
    return 0;
}

/* Level 11's check, once a frame while the level is played. It fails the mission with counter 86 at 3 or more
   or counter 87 at 1, and completes it once flag 22 (the heavy lifter shuttle's) and flag 124 (objective 2's)
   have both been at 1, in either order: the first of them starts a speech event and sets lvb_win_done, the
   second ends the level. Otherwise it sets the flags, the turrets and objective 1 that follow from other flags
   and from the player's distance to the AT-PTs, and starts at most one of the level's speech events, each of
   them once. dt, the time step in seconds, goes to lvb_UpdateMusic, which a call that ends the mission or
   starts a speech event leaves out. Always returns 0. */
int __cdecl lvb_CheckComplexObjectives(float dt)
{
    if (mission_GetCounter(86) >= 3) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_LU32I09, 1.0f);
        return 0;
    }
    if (mission_GetCounter(87) == 1) {
        mission_Fail();
        mission_PlaySpeechDelayed(SPEECH_GR14I26, 1.0f);
        mission_PlaySpeechDelayed(SPEECH_GR13I09, 0.3f);
        return 0;
    }

    /* the second of the two flags */
    if (mission_GetFlag(22) == 1 && lvb_win_done == 1 && lvb_facility_win_done == 1) {
        mission_Complete();
        mission_PlayJingle(0);
        lvb_win_music = 1;
        mission_CompleteObjective(1);
        mission_CompleteObjective(4);
        mission_SetObjectiveHidden(0, 2);
        mission_SetCutSceneCamera("HeavyLifterShuttleCamera");
        mission_PlaySpeechDelayed(SPEECH_WE32I10, 1.0f);
        return 0;
    }
    if (mission_GetFlag(124) == 1 && lvb_win_done == 1 && lvb_shuttle_win_done == 1) {
        mission_Complete();
        mission_SetObjectiveHidden(0, 2);
        mission_CompleteObjective(2);
        mission_PlaySpeechDelayed(SPEECH_WE00R70, 1.0f);
        return 0;
    }

    if (mission_GetFlag(22) == 1 && mission_GetFlag(70) == 0) {
        mission_SetFlag(70, 1);
        mission_SetFlag(87, 1);
        mission_SetFlag(88, 1);
        mission_SetFlag(89, 1);
    }
    if (mission_GetFlag(61) == 0) {
        mission_SetFlag(62, 0);
    }
    if (mission_GetFlag(123) == 1 && lvb_turret0_on_done == 0) {
        lvb_turret0_on_done = 1;
        mission_SetTurretActive(GTURRET_TWIN_LASER, 1);
    }
    if (mission_GetFlag(125) == 1 && lvb_turret1_on_done == 0) {
        lvb_turret1_on_done = 1;
        mission_SetTurretActive(GTURRET_MISSILE, 1);
    }
    if ((mission_GetDistanceToPlayer("AT_PT_01") <= ATPT_NEAR_DIST
         || mission_GetDistanceToPlayer("AT_PT_02") <= ATPT_NEAR_DIST
         || mission_GetDistanceToPlayer("AT_PT_03") <= ATPT_NEAR_DIST)
        && lvb_atpt_near_done == 0) {
        lvb_atpt_near_done = 1;
        mission_CompleteObjective(1);
    }

    /* The speech: the time an event sets the timer to shortens the wait behind it. */
    if (lvb_speech_busy == 1 && mission_GetTimer(SPEECH_TIMER) >= SPEECH_GAP) {
        lvb_speech_busy = 0;
    }
    if (lvb_speech_busy == 0) {
        /* the first of the two flags */
        if (mission_GetFlag(22) == 1 && lvb_win_done == 0) {
            lvb_win_done = 1;
            lvb_shuttle_win_done = 1;
            lvb_speech_busy = 1;
            mission_PlayJingle(0);
            lvb_win_music = 1;
            mission_CompleteObjective(1);
            mission_CompleteObjective(4);
            mission_SetObjectiveHidden(0, 2);
            mission_SetCutSceneCamera("HeavyLifterShuttleCamera");
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_WE32I10, 1.0f);
            mission_PlaySpeechDelayed(SPEECH_LU32I11, 0.3f);
            mission_SetFlag(116, 1);
            return 0;
        }
        if (mission_GetFlag(124) == 1 && lvb_win_done == 0) {
            lvb_win_done = 1;
            lvb_facility_win_done = 1;
            lvb_speech_busy = 1;
            mission_SetObjectiveHidden(0, 2);
            mission_CompleteObjective(2);
            mission_SetTimer(SPEECH_TIMER, 9.0f);
            mission_PlaySpeechDelayed(SPEECH_WE00R70, 1.0f);
            return 0;
        }
        if (mission_GetFlag(125) == 1 && lvb_facility_cam_done == 0) {
            lvb_facility_cam_done = 1;
            lvb_speech_busy = 1;
            mission_PlayJingle(3);
            mission_SetTimer(SPEECH_TIMER, 9.0f);
            mission_SetCutSceneCamera("FacilityCamera");
            mission_StopSpeech();
            mission_PlaySpeechDelayed(SPEECH_WE00R69, 1.0f);
            return 0;
        }
        if (lvb_said_LU00R12 == 0) {
            lvb_said_LU00R12 = 1;
            lvb_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 6.0f);
            mission_PlaySpeechDelayed(SPEECH_LU00R12, 0.3f);
            mission_PlaySpeechDelayed(SPEECH_FE00R08, 0.3f);
            mission_PlaySpeechDelayed(SPEECH_JA00R09, 0.3f);
            mission_PlaySpeechDelayed(SPEECH_ZE00R10, 0.3f);
            mission_PlaySpeechDelayed(SPEECH_DA00R27, 0.3f);
            return 0;
        }
        if (mission_GetFlag(1) == 0 && mission_GetFlag(2) == 1 && lvb_objective1_done == 0) {
            lvb_objective1_done = 1;
            lvb_speech_busy = 1;
            mission_CompleteObjective(1);
            mission_SetTimer(SPEECH_TIMER, 3.0f);
            mission_PlaySpeechDelayed(SPEECH_LU32C03, 1.0f);
            return 0;
        }
        if (mission_GetFlag(1) == 1 && lvb_objective3_done == 0) {
            lvb_objective3_done = 1;
            lvb_speech_busy = 1;
            mission_CompleteObjective(3);
            mission_SetTimer(SPEECH_TIMER, 8.0f);
            mission_PlaySpeechDelayed(SPEECH_WE32I06, 0.5f);
            mission_AddCounter(44, 2);
            return 0;
        }
        if (mission_GetCounter(44) == 2 && lvb_said_LU32I08 == 0) {
            lvb_said_LU32I08 = 1;
            lvb_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 7.0f);
            mission_PlaySpeechDelayed(SPEECH_LU32I08, 0.0f);
            return 0;
        }
        /* not for objective 1 completed by way of an AT-PT or of flag 22 */
        if (lvb_objective1_done == 1 && lvb_said_IV32I04 == 0) {
            lvb_said_IV32I04 = 1;
            lvb_speech_busy = 1;
            mission_SetTimer(SPEECH_TIMER, 0.0f);
            mission_PlaySpeechDelayed(SPEECH_IV32I04, 7.0f);
            mission_PlaySpeechDelayed(SPEECH_WE32I05, 1.0f);
            return 0;
        }
    }
    lvb_UpdateMusic(dt);
    return 0;
}

/* Reports NUM_FRIENDLIES less counters 86 and 88 as the number of friendlies saved. Always returns 0. */
int __cdecl lvb_CalculateFriendliesSaved(void)
{
    int lost;

    lost = mission_GetCounter(86);
    lost += mission_GetCounter(88);
    mission_SetFriendliesSaved(NUM_FRIENDLIES - lost);
    return 0;
}

/* Game event that lvb_Init registers for flag 55 at 1: queues the voice lines KM00R06 and LU00R25. */
void __cdecl lvb_PlayKM00R06(void)
{
    mission_PlaySpeechDelayed(SPEECH_KM00R06, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R25, 0.0f);
}

/* Game event that lvb_Init registers for counter 11 at 4 or more: queues the voice lines WE00R37 and
   LU00R26. */
void __cdecl lvb_PlayWE00R37(void)
{
    mission_PlaySpeechDelayed(SPEECH_WE00R37, 0.0f);
    mission_PlaySpeechDelayed(SPEECH_LU00R26, 0.0f);
}

/* Game event that lvb_Init registers for flag 92 at 1: queues the voice line GP00R14. */
void __cdecl lvb_PlayGP00R14(void)
{
    mission_PlaySpeechDelayed(SPEECH_GP00R14, 2.0f);
}

/* Picks the level's song: MUSIC_SWITCH_ENTER once flag 1 is 1 while flag 100 is 0 or flag 125 is 1, MUSIC_SWITCH_CHOICE1 once
   lvb_CheckComplexObjectives has set lvb_win_music. While flag 124 is 0 and flag 125 is 1, flag 111 at 1 puts
   MUSIC_SWITCH_FALLBACK in its place, until the flag has been 0 for MUSIC_HOLD_TIME, or until flag 124 or 125
   changes; then lvb_music_next follows, which is MUSIC_SWITCH_LEAVE where neither of the first two was picked. dt is the
   time step in seconds. */
void __cdecl lvb_UpdateMusic(float dt)
{
    if (lvb_music_started == 0 && mission_GetFlag(1) == 1
        && (mission_GetFlag(100) == 0 || mission_GetFlag(125) == 1)) {
        lvb_music_started = 1;
        lvb_music_next = MUSIC_SWITCH_ENTER;
        if (lvb_music_song != MUSIC_SWITCH_FALLBACK) {
            lvb_music_song = lvb_music_next;
            mission_SetMusic("MUSICRNG_LevelSettings", lvb_music_song);
        }
    }
    if (lvb_win_music == 1) {
        lvb_win_music = 2;
        lvb_music_next = MUSIC_SWITCH_CHOICE1;
        if (lvb_music_song != MUSIC_SWITCH_FALLBACK) {
            lvb_music_song = lvb_music_next;
            mission_SetMusic("MUSICRNG_LevelSettings", lvb_music_song);
        }
    }
    if (mission_GetFlag(124) == 0 && mission_GetFlag(125) == 1) {
        if (mission_GetFlag(111) != 0) {
            if (lvb_music_song != MUSIC_SWITCH_FALLBACK) {
                lvb_music_song = MUSIC_SWITCH_FALLBACK;
                mission_SetMusic("MUSICRNG_LevelSettings", lvb_music_song);
            }
            lvb_music_hold_timer = MUSIC_HOLD_TIME;
        } else if (lvb_music_song == MUSIC_SWITCH_FALLBACK) {
            lvb_music_hold_timer -= dt;
            if (lvb_music_hold_timer <= 0.0f) {
                lvb_music_song = lvb_music_next;
                mission_SetMusic("MUSICRNG_LevelSettings", lvb_music_song);
            }
        }
    } else if (lvb_music_song == MUSIC_SWITCH_FALLBACK) {
        lvb_music_song = lvb_music_next;
        mission_SetMusic("MUSICRNG_LevelSettings", lvb_music_song);
    }
}
