#include "rs3d_decls.h"

/* songmgr.c: the song manager, which decides what music plays during a level and crossfades from one song to
   the next. Each level has a default song; the music boxes the player flies into and out of (soundboxes.c)
   and the level's script ask for others, a box also under a condition on the game's flags and counters, for
   a time or for a number of loops. A jingle goes before all of them, and the music goes back to the song
   before when it is over. Such requests are only noted when they are made; sm_Update, called in each frame,
   chooses among them and starts the choice. Songs that are to go on later stay paused in sm_PausedSongs. */

/* A music value of a box or a song: 0 is silence, 1 gives no sm_Songs entry (a box with it keeps the
   base or the current song), and from 2 on it is an sm_Songs index plus 2. As a box's Choice1 or
   Fallback, and in a music switch, 0 names no song either. */
#ifndef MUSIC_SILENCE
#define MUSIC_SILENCE 0
#endif
#ifndef MUSIC_KEEP
#define MUSIC_KEEP 1
#endif
#ifndef MUSIC_FIRST_SONG
#define MUSIC_FIRST_SONG 2
#endif

/* The group and the song of silence, and the group that ends sm_Songs. */
#ifndef SM_NO_SONG
#define SM_NO_SONG 0xffff
#endif

#ifndef SM_STACK_SIZE
#define SM_STACK_SIZE 8
#endif
#ifndef MAX_PAUSED_SONGS
#define MAX_PAUSED_SONGS 8
#endif
/* The key of an unused sm_PausedSongs entry. */
#ifndef PAUSED_SONG_FREE
#define PAUSED_SONG_FREE 0xffffffff
#endif

/* The sound groups of the jingles. */
#ifndef JINGLE_GROUP
#define JINGLE_GROUP 29
#endif
#ifndef JINGLE_3_GROUP
#define JINGLE_3_GROUP 30
#endif
#ifndef NUM_JINGLES
#define NUM_JINGLES 8
#endif
#ifndef JINGLE_FADE_MS
#define JINGLE_FADE_MS 100
#endif

/* The songs of the jingles, by their names in song_names. sm_JingleSongIds has them in another order:
   jingles 0 to 7 are 01, 02, 03, CUT_JING1, 08, 06, 05 and 07. */
#ifndef SONG_JINGLE01
#define SONG_JINGLE01 53
#endif
#ifndef SONG_JINGLE02
#define SONG_JINGLE02 54
#endif
#ifndef SONG_JINGLE03
#define SONG_JINGLE03 55
#endif
#ifndef SONG_JINGLE05
#define SONG_JINGLE05 57
#endif
#ifndef SONG_JINGLE06
#define SONG_JINGLE06 58
#endif
#ifndef SONG_JINGLE07
#define SONG_JINGLE07 59
#endif
#ifndef SONG_JINGLE08
#define SONG_JINGLE08 60
#endif
#ifndef SONG_CUT_JING1
#define SONG_CUT_JING1 89
#endif

#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef ALL_SONGS
#define ALL_SONGS (-1)
#endif

/* The bit of game_loop_pending whose request GameLoop_EndJingle handles. */
#ifndef GAME_LOOP_REQUEST_END_JINGLE
#define GAME_LOOP_REQUEST_END_JINGLE 0x100
#endif

#ifndef L3D_CAT_TYPE_BOX
#define L3D_CAT_TYPE_BOX 6
#endif
#ifndef L3DP_TYPE_MUSIC_Switch
#define L3DP_TYPE_MUSIC_Switch 16
#endif
#ifndef MUSIC_SWITCH_ENTER
#define MUSIC_SWITCH_ENTER 0 /* the songs of a music switch, as sm_SetMusic and mission_SetMusic count them */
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

/* MusyX */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SND_CROSSFADE_STOP
#define SND_CROSSFADE_STOP 0x0
#endif
#ifndef SND_CROSSFADE_START
#define SND_CROSSFADE_START 0x0
#endif
#ifndef SND_CROSSFADE_PAUSE
#define SND_CROSSFADE_PAUSE 0x1
#endif
#ifndef SND_CROSSFADE_CONTINUE
#define SND_CROSSFADE_CONTINUE 0x2
#endif
#ifndef SND_CROSSFADE_SYNC
#define SND_CROSSFADE_SYNC 0x4
#endif
#ifndef SND_CROSSFADE_MUTE
#define SND_CROSSFADE_MUTE 0x40
#endif
#ifndef LEVEL_CORELLIA
#define LEVEL_CORELLIA 3
#endif
#ifndef LEVEL_KESSEL_2
#define LEVEL_KESSEL_2 9 /* the second of the two levels called Kessel */
#endif

/* Resets the song manager for a level, pushes the two sound groups of the jingles and loads the
   jingle songs: four and the one of jingle 3 on every level, the others on the levels that play
   them. Always returns true; a 0 from audio_LoadSong fails an assert. */
bool __cdecl sm_Init(void)
{
    int res;

    sm_Reset(true);
    sm_Started = false;
    sm_BoxInfo.PlayTime = 0.0f;
    sm_BoxInfo.MaxLoops = 0;
    sm_BoxInfo.Loops = 0;
    sm_BoxInfo.Interrupt = 0;
    sm_BoxInfo.field_0x26 = 0;
    sm_BoxInfo.LeaveTime = 0.0f;

    sndPushGroup(proj_snd, JINGLE_GROUP, samp_snd, sdir_snd, pool_snd);
    res = audio_LoadSong(game_thread_id, SONG_JINGLE01);
    if (res == 0) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1428);
    }
    res = audio_LoadSong(game_thread_id, SONG_JINGLE02);
    if (res == 0) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1430);
    }
    res = audio_LoadSong(game_thread_id, SONG_JINGLE03);
    if (res == 0) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1432);
    }
    res = audio_LoadSong(game_thread_id, SONG_JINGLE08);
    if (res == 0) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1434);
    }

    switch (game_level) {
    case LEVEL_CORELLIA:
        res = audio_LoadSong(game_thread_id, SONG_JINGLE06);
        if (res == 0) {
            _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1441);
        }
        break;
    case 8:
        res = audio_LoadSong(game_thread_id, SONG_JINGLE05);
        if (res == 0) {
            _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1445);
        }
        break;
    case LEVEL_KESSEL_2:
        res = audio_LoadSong(game_thread_id, SONG_JINGLE06);
        if (res == 0) {
            _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1449);
        }
        res = audio_LoadSong(game_thread_id, SONG_JINGLE07);
        if (res == 0) {
            _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1451);
        }
        break;
    case 18:
        res = audio_LoadSong(game_thread_id, SONG_JINGLE07);
        if (res == 0) {
            _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1455);
        }
        break;
    }

    sndPushGroup(proj_snd, JINGLE_3_GROUP, samp_snd, sdir_snd, pool_snd);
    res = audio_LoadSong(game_thread_id, SONG_CUT_JING1);
    if (res == 0) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1464);
    }
    return true;
}

/* Clears the song manager's state, the paused songs and the song stack, without stopping any song.
   With full it also forgets the current and the chosen song and a fade that is running. */
void __cdecl sm_Reset(bool full)
{
    int i;

    /* note: the distance within which radar_DrawBlips counts an object as near, 0.25 in the file, is set
       here and nowhere else */
    radar_near_radius = 0.7225f;
    BYTE_0064bedc = BYTE_0064bea4 = 0;
    BYTE_0064beac = 0;
    if (full) {
        sm_CurrentSong.sid = sm_ChosenSong.sid = SND_ID_ERROR;
        sm_Fading = false;
    }
    sm_Playing = sm_JinglePlaying = false;
    sm_JingleRequest = sm_JingleStarting = sm_JingleEnded = sm_ChangePending = false;
    sm_BoxRequest = false;
    sm_NewLevelSongPending = false;
    sm_NumPausedSongs = 0;
    sm_CountingLoops = false;
    sm_TimerActive = false;
    sm_Timer = 0.0f;
    sm_LoopTarget = 0;
    sm_ConditionActive = false;
    sm_ChoiceActive = sm_ChoiceWasActive = sm_ChoiceChanged = false;
    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        sm_PausedSongs[i].Key = PAUSED_SONG_FREE;
        sm_PausedSongs[i].Age = 0;
    }
    sm_StackPtr = 0;
    sm_StartLoop = -1;
}

/* Stops the current song, and the next one while a fade to it runs, unloads every song and resets
   the song manager. Always returns true. */
bool __cdecl sm_Exit(void)
{
    if (sm_Fading) {
        sndSeqStop(sm_NextSong.sid);
    }
    sndSeqStop(sm_CurrentSong.sid);
    audio_UnloadSong(ALL_SONGS);
    sm_Reset(true);
    return true;
}

/* Loads the music of the level that is loaded (sm_LoadLevelSongs). Always returns true. */
bool __cdecl sm_LoadLevel(void)
{
    sm_LoadLevelSongs();
    return true;
}

/* Collects the songs that the level's boxes with flag 0x80 name and the level's default song,
   pushes the sound group of each in ascending order of the songs' priority, and loads the songs.
   A group that several of the songs share is pushed once for each. */
void __cdecl sm_LoadLevelSongs(void)
{
    int NumUsed;
    char *List;
    int MaxSongs;
    songmgr_push *Push;
    int i;
    l3d_soundbox *box;
    songmgr_push *Prev;
    int NumPush;
    songmgr_push *Item;
    int res;

    for (MaxSongs = 0; sm_Songs[MaxSongs].Group != SM_NO_SONG; MaxSongs++) {
    }
    if (MaxSongs == 0) {
        _assert("MaxSongs != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1184);
    }
    List = gsys_malloc(MaxSongs, 0);
    if (List == NULL) {
        _assert("List != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1186);
    }
    memset(List, 0, MaxSongs);

    /* mark the songs in use */
    for (i = 0; (uint)i < l3d.dat->lists[L3D_CAT_TYPE_BOX].count; i++) {
        if (((l3d_soundbox *)l3d.dat->lists[L3D_CAT_TYPE_BOX].items[i])->Flags & 0x80) {
            box = l3d.dat->lists[L3D_CAT_TYPE_BOX].items[i];
            if (box->EnterMusic >= (uint)(MaxSongs + MUSIC_FIRST_SONG)) {
                _assert("box->EnterMusic < MaxSongs+2",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1196);
            }
            if (box->EnterMusic >= MUSIC_FIRST_SONG) {
                List[box->EnterMusic - MUSIC_FIRST_SONG] = 1;
            }
            if (box->Choice1 >= (uint)(MaxSongs + MUSIC_FIRST_SONG)) {
                _assert("box->Choice1 < MaxSongs+2",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1199);
            }
            if (box->Choice1 >= MUSIC_FIRST_SONG) {
                List[box->Choice1 - MUSIC_FIRST_SONG] = 1;
            }
            if (box->Fallback >= (uint)(MaxSongs + MUSIC_FIRST_SONG)) {
                _assert("box->Fallback < MaxSongs+2",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1207);
            }
            if (box->Fallback >= MUSIC_FIRST_SONG) {
                List[box->Fallback - MUSIC_FIRST_SONG] = 1;
            }
            if (box->LeaveMusic >= (uint)(MaxSongs + MUSIC_FIRST_SONG)) {
                _assert("box->LeaveMusic < MaxSongs+2",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1210);
            }
            if (box->LeaveMusic >= MUSIC_FIRST_SONG) {
                List[box->LeaveMusic - MUSIC_FIRST_SONG] = 1;
            }
        }
    }
    List[sm_FindLevelSong(game_level)] = 1;

    NumUsed = 0;
    for (i = 0; i < MaxSongs; i++) {
        if (List[i]) {
            NumUsed++;
        }
    }

    if (NumUsed > 0) {
        /* a list sorted by priority, linked by index; entry 0 is its head */
        Push = gsys_malloc((NumUsed + 1) * sizeof(songmgr_push), 0);
        if (Push == NULL) {
            _assert("Push != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1229);
        }
        Push[0].Priority = -1;
        Push[0].Next = -1;
        NumPush = 1;
        for (i = 0; i < NumUsed + 1; i++) {
            Push[i].Index = (ushort)i;
        }
        for (i = 0; i < MaxSongs; i++) {
            if (List[i]) {
                Item = &Push[NumPush];
                NumPush++;
                Item->Priority = sm_Songs[i].Priority;
                Item->Group = sm_Songs[i].Group;
                Prev = Push;
                while (Prev->Next != -1 && Push[Prev->Next].Priority <= Item->Priority) {
                    Prev = &Push[Prev->Next];
                }
                Item->Next = Prev->Next;
                Prev->Next = Item->Index;
            }
        }
        Prev = Push;
        while (Prev->Next != -1) {
            Prev = &Push[Prev->Next];
            audio_PushGroup(Prev->Group);
        }

        for (i = 0; i < MaxSongs; i++) {
            if (List[i]) {
                res = audio_LoadSong(game_thread_id, sm_Songs[i].Song);
                if (res == 0) {
                    _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c",
                            1275);
                }
            }
        }
        gsys_free(Push);
    }
    gsys_free(List);
}

/* Returns the sm_Songs index of a level's default song. The song has to be in the table: the search
   has no end of its own. */
int __cdecl sm_FindLevelSong(int level)
{
    int i;

    for (i = 0; sm_Songs[i].Song != sm_LevelSongIds[level]; i++) {
    }
    return i;
}

/* Makes the level song the base song again and starts it. Returns true, or false when sm_Update has
   not started the level's music yet and nothing is done. */
bool __cdecl sm_RestartLevelSong(void)
{
    if (!sm_Started) {
        return false;
    }
    sm_NextSong = sm_LevelSong;
    sm_BaseSong = sm_LevelSong;
    sm_PlayNextSong();
    sm_LevelSong.sid = sm_CurrentSong.sid;
    return true;
}

/* Starts sm_NextSong, which the caller has filled. When no song plays it starts at once and becomes
   the current song; music 0 is then only recorded. When one plays, music 0 fades it out and any
   other song crossfades from it, both finished by sm_Update; when that song has ended by itself, the
   next one starts at once. StopPrev stops the old song, else it is kept paused, or muted with
   MutePrev; Resume continues a paused copy of the next song, where there is one, in place of a new
   start; with no song playing a paused copy is continued without it too. */
void __cdecl sm_PlayNextSong(void)
{
    songmgr_paused *Paused;
    SND_CROSSFADE CrossFade;
    uint Flags;

    sm_AgePausedSongs();
    if (!sm_Playing) {
        if (sm_NextSong.Music == MUSIC_SILENCE) {
            sm_CurrentSong = sm_NextSong;
            sm_CurrentSong.sid = SND_ID_ERROR;
        } else {
            Paused = sm_FindPausedSong(sm_NextSong.Group, sm_NextSong.Song);
            if (Paused != NULL && sndSeqGetValid(Paused->sid)) {
                /* note: unlike below, sm_NextSong.sid does not get the paused song's id */
                sndSeqContinue(Paused->sid);
                sndSeqVolume(sm_NextSong.Volume, sm_NextSong.FadeInTime, Paused->sid,
                             SND_SEQVOL_CONTINUE);
                sm_RemovePausedSong(Paused);
            } else {
                if (Paused != NULL) {
                    sm_RemovePausedSong(Paused);
                }
                sm_FreeOldestPausedSong();
                sm_NextSong.sid = sndSeqPlay(sm_NextSong.Group, sm_NextSong.Song,
                                             audio_GetSongData(sm_NextSong.Song), NULL);
                sndVolume(sm_NextSong.Volume, 0, SND_MUSIC_VOLGROUPS);
            }
            sm_CurrentSong = sm_NextSong;
            sm_Playing = true;
        }
    } else if (sm_NextSong.Music == MUSIC_SILENCE) {
        sm_Fading = true;
        sm_FadingOut = true;
        sm_NextSong.sid = SND_ID_ERROR;
        sndSeqVolume(0, sm_NextSong.FadeOutTime, sm_CurrentSong.sid, SND_SEQVOL_STOP);
    } else if (sndSeqGetValid(sm_CurrentSong.sid)) {
        Flags = sm_NextSong.StopPrev
                    ? SND_CROSSFADE_STOP
                    : (sm_NextSong.MutePrev ? SND_CROSSFADE_MUTE : SND_CROSSFADE_PAUSE);
        if (sm_NextSong.Sync == true) {
            Flags |= SND_CROSSFADE_SYNC;
        }
        Paused = sm_FindPausedSong(sm_NextSong.Group, sm_NextSong.Song);
        if (sm_NextSong.Resume == true) {
            if (Paused == NULL) {
                Flags |= SND_CROSSFADE_START;
                CrossFade.arrfile = audio_GetSongData(sm_NextSong.Song);
                CrossFade.sgid = sm_NextSong.Group;
                CrossFade.sid = sm_NextSong.Song;
                sm_FreeOldestPausedSong();
            } else if (sndSeqGetValid(Paused->sid)) {
                Flags |= SND_CROSSFADE_CONTINUE;
                CrossFade.newSeqId = Paused->sid;
                if (Paused->Muted == true) {
                    sndSeqMute(Paused->sid, 0xffffffff, 0xffffffff);
                }
                sm_NextSong.sid = Paused->sid;
                sm_RemovePausedSong(Paused);
            } else {
                sm_RemovePausedSong(Paused);
                Flags |= SND_CROSSFADE_START;
                CrossFade.arrfile = audio_GetSongData(sm_NextSong.Song);
                CrossFade.sgid = sm_NextSong.Group;
                CrossFade.sid = sm_NextSong.Song;
                sm_FreeOldestPausedSong();
            }
        } else {
            if (Paused != NULL) {
                sndSeqStop(Paused->sid);
                sm_RemovePausedSong(Paused);
            }
            Flags |= SND_CROSSFADE_START;
            CrossFade.arrfile = audio_GetSongData(sm_NextSong.Song);
            CrossFade.sgid = sm_NextSong.Group;
            CrossFade.sid = sm_NextSong.Song;
            sm_FreeOldestPausedSong();
        }
        if (!sm_NextSong.StopPrev) {
            sm_FreeOldestPausedSong();
            sm_AddPausedSong(sm_NextSong.MutePrev);
        }
        CrossFade.seqId = sm_CurrentSong.sid;
        CrossFade.fadeOutTime = sm_NextSong.FadeOutTime;
        CrossFade.fadeInTime = sm_NextSong.FadeInTime;
        CrossFade.volume = sm_NextSong.Volume;
        CrossFade.flags = (byte)Flags;
        sm_Fading = true;
        sm_FadingOut = false;
        sndSeqCrossFade(&CrossFade, &sm_NextSong.sid);
    } else {
        Paused = sm_FindPausedSong(sm_NextSong.Group, sm_NextSong.Song);
        if (sm_NextSong.Resume == true) {
            if (Paused == NULL) {
                sm_FreeOldestPausedSong();
                sm_NextSong.sid = sndSeqPlay(sm_NextSong.Group, sm_NextSong.Song,
                                             audio_GetSongData(sm_NextSong.Song), NULL);
                sndVolume(sm_NextSong.Volume, 0, SND_MUSIC_VOLGROUPS);
            } else if (sndSeqGetValid(Paused->sid)) {
                if (Paused->Muted == true) {
                    sndSeqMute(Paused->sid, 0xffffffff, 0xffffffff);
                }
                sndSeqContinue(Paused->sid);
                sndSeqVolume(sm_NextSong.Volume, sm_NextSong.FadeInTime, Paused->sid,
                             SND_SEQVOL_CONTINUE);
                sm_NextSong.sid = Paused->sid;
                sm_RemovePausedSong(Paused);
            } else {
                sm_RemovePausedSong(Paused);
                sm_FreeOldestPausedSong();
                sm_NextSong.sid = sndSeqPlay(sm_NextSong.Group, sm_NextSong.Song,
                                             audio_GetSongData(sm_NextSong.Song), NULL);
                sndVolume(sm_NextSong.Volume, 0, SND_MUSIC_VOLGROUPS);
            }
        } else {
            if (Paused != NULL) {
                if (sndSeqGetValid(Paused->sid)) {
                    sndSeqStop(Paused->sid);
                }
                sm_RemovePausedSong(Paused);
            }
            sm_FreeOldestPausedSong();
            sm_NextSong.sid = sndSeqPlay(sm_NextSong.Group, sm_NextSong.Song,
                                         audio_GetSongData(sm_NextSong.Song), NULL);
            sndVolume(sm_NextSong.Volume, 0, SND_MUSIC_VOLGROUPS);
        }
        sm_CurrentSong = sm_NextSong;
        sm_Fading = false;
        sm_FadingOut = false;
    }
}

/* Returns the sm_PausedSongs entry kept for a sound group and song, or NULL. */
songmgr_paused *__cdecl sm_FindPausedSong(ushort group, ushort song)
{
    int i;

    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        if (sm_PausedSongs[i].Key == (((uint)group << 16) | song)) {
            return &sm_PausedSongs[i];
        }
    }
    return NULL;
}

/* Adds one to the age of every sm_PausedSongs entry in use. */
void __cdecl sm_AgePausedSongs(void)
{
    int i;

    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        if (sm_PausedSongs[i].Key != PAUSED_SONG_FREE) {
            sm_PausedSongs[i].Age++;
        }
    }
}

/* When sm_NumPausedSongs says that all eight entries are in use, stops the oldest paused song and
   frees its entry; else does nothing. */
void __cdecl sm_FreeOldestPausedSong(void)
{
    int Oldest;
    uint OldestAge;
    int i;

    /* note: nothing adds to sm_NumPausedSongs, sm_RemovePausedSong only counts it down */
    if (sm_NumPausedSongs == MAX_PAUSED_SONGS) {
        Oldest = 0;
        OldestAge = 0;
        for (i = 0; i < MAX_PAUSED_SONGS; i++) {
            if (sm_PausedSongs[i].Age > OldestAge) {
                OldestAge = sm_PausedSongs[i].Age;
                Oldest = i;
            }
        }
        sndSeqStop(sm_PausedSongs[Oldest].sid);
        sm_PausedSongs[Oldest].Key = PAUSED_SONG_FREE;
    }
}

/* Records the current song in sm_PausedSongs with age 0, in the entry its group and song already
   have or else in the first free one; with neither it is not recorded. muted says that the song
   plays on with its tracks muted, which whoever resumes it has to undo. */
void __cdecl sm_AddPausedSong(bool muted)
{
    int i;

    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        if (sm_PausedSongs[i].Key == (((uint)sm_CurrentSong.Group << 16) | sm_CurrentSong.Song)) {
            sm_PausedSongs[i].Key = ((uint)sm_CurrentSong.Group << 16) | sm_CurrentSong.Song;
            sm_PausedSongs[i].sid = sm_CurrentSong.sid;
            sm_PausedSongs[i].Muted = muted;
            sm_PausedSongs[i].Age = 0;
            return;
        }
    }
    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        if (sm_PausedSongs[i].Key == PAUSED_SONG_FREE) {
            sm_PausedSongs[i].Key = ((uint)sm_CurrentSong.Group << 16) | sm_CurrentSong.Song;
            sm_PausedSongs[i].sid = sm_CurrentSong.sid;
            sm_PausedSongs[i].Muted = muted;
            sm_PausedSongs[i].Age = 0;
            return;
        }
    }
}

/* Frees an sm_PausedSongs entry, without stopping its song, and counts sm_NumPausedSongs down. */
void __cdecl sm_RemovePausedSong(songmgr_paused *entry)
{
    entry->Key = PAUSED_SONG_FREE;
    entry->sid = 0;
    entry->Age = 0;
    sm_NumPausedSongs--;
}

/* Stops the paused songs, fades the music out over the given seconds, after which it stops, and
   resets the song manager at once. While a fade runs, the current song stops at once and the next
   one is faded out. */
void __cdecl sm_FadeOut(float seconds)
{
    int i;

    for (i = 0; i < MAX_PAUSED_SONGS; i++) {
        if (sm_PausedSongs[i].Key != PAUSED_SONG_FREE) {
            sm_PausedSongs[i].Key = PAUSED_SONG_FREE;
            sndSeqStop(sm_PausedSongs[i].sid);
        }
    }
    if (sm_Fading) {
        sndSeqStop(sm_CurrentSong.sid);
        sndSeqVolume(0, (ushort)(int)(seconds * 1000.0f), sm_NextSong.sid, SND_SEQVOL_STOP);
    } else {
        sndSeqVolume(0, (ushort)(int)(seconds * 1000.0f), sm_CurrentSong.sid, SND_SEQVOL_STOP);
    }
    sm_Reset(true);
}

/* The song manager's update of one frame, dt seconds long. The first call after sm_Init starts the
   level's default song. While a fade runs it only waits for its end and then makes the next song the
   current one; otherwise it runs the song logic (sm_UpdateSong). */
void __cdecl sm_Update(float dt)
{
    songmgr_box_request box;

    if (!sm_Started) {
        box.PlayTime = 0.0f;
        box.Loops = 0;
        box.MaxLoops = 0;
        box.Music = (ushort)(sm_FindLevelSong(game_level) + MUSIC_FIRST_SONG);
        box.Fallback = MUSIC_KEEP;
        box.Choice1 = MUSIC_KEEP;
        box.field_0x26 = 1;
        box.FadeInTime = 0;
        box.FadeOutTime = 0;
        box.BoxIndex = 0xffff;
        box.Enter = true;
        box.StopPrev = true;
        box.field_0x30 = 0;
        box.Interrupt = 0;
        sm_Started = true;
        sm_SetDefaultBox(&box);
    }
    if (sm_Fading == true) {
        if (sm_FadingOut == true) {
            if (!sndSeqGetValid(sm_CurrentSong.sid)) {
                sm_Fading = sm_FadingOut = false;
                sm_CurrentSong = sm_NextSong;
                sm_Playing = false;
                sm_Timer = 0.0f;
            }
        } else if (sndSeqCrossFadeDone(&sm_NextSong.sid)) {
            sm_Fading = sm_FadingOut = false;
            sm_CurrentSong = sm_NextSong;
            if (sm_CurrentSong.sid == SND_ID_ERROR) {
                _assert("sm_CurrentSong.sid != 0xffffffff",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1615);
            }
            sm_Timer = 0.0f;
            if (sm_JingleStarting) {
                sm_JingleStarting = false;
                sm_JinglePlaying = true;
                sndSeqLoop(sm_CurrentSong.sid, false);
            }
        }
    } else {
        sm_UpdateSong(dt);
    }
}

/* The song logic of a frame without a fade: runs the box song's timer or loop count, notices the end
   of a jingle (and reports it to the game loop) and a change of the box's condition, and when one of
   them or a request asks for it chooses a song and starts it, if it is not the current one. */
void __cdecl sm_UpdateSong(float dt)
{
    if (sm_TimerActive == true) {
        sm_Timer += dt;
        if (sm_Timer >= sm_TimerLimit) {
            sm_TimerActive = false;
            sm_ChangePending = true;
            sm_ChoiceActive = false;
        }
    } else if (sm_CountingLoops == true) {
        if (sm_StartLoop == -1) {
            sm_StartLoop = sndSeqGetLoopCnt(sm_CurrentSong.sid);
            sm_LoopTarget += sm_StartLoop;
        }
        if (sndSeqGetLoopCnt(sm_CurrentSong.sid) >= sm_LoopTarget) {
            sm_CountingLoops = false;
            sm_ChangePending = true;
            sm_ChoiceActive = false;
        }
    }

    if (sm_JinglePlaying || sm_JingleStarting) {
        if (sm_JinglePlaying && !sndSeqGetValid(sm_CurrentSong.sid)) {
            sm_JinglePlaying = false;
            sm_JingleEnded = true;
            sm_ChangePending = true;
            game_loop_pending |= GAME_LOOP_REQUEST_END_JINGLE;
        }
    }

    if (sm_ConditionActive == true) {
        sm_ChoiceWasActive = sm_ChoiceActive;
        sm_ChoiceActive = sm_TestCondition();
        if (sm_ChoiceActive != sm_ChoiceWasActive) {
            sm_ChoiceWasActive = sm_ChoiceActive;
            sm_ChoiceChanged = true;
            sm_ChangePending = true;
        }
    }

    if (sm_ChangePending == true) {
        sm_ChooseSong();
        if (!sm_Fading) {
            sm_ChangePending = false;
            if (sm_CurrentSong.Group != sm_ChosenSong.Group ||
                sm_CurrentSong.Song != sm_ChosenSong.Song) {
                sm_NextSong = sm_ChosenSong;
                sm_PlayNextSong();
            }
        }
    } else if (sm_NewLevelSongPending == true && sm_CurrentSong.Group == sm_LevelSong.Group &&
               sm_CurrentSong.Song == sm_LevelSong.Song) {
        sm_ApplyLevelSong(true);
    }
}

/* Tests the condition of the music box entered last: the game flag it names has its value, and the
   game counter it names has reached its limit, or with a negative limit is still below the limit's
   absolute value. An index of 0 names none; returns false when both are 0 or no condition is
   active. */
bool __cdecl sm_TestCondition(void)
{
    if (sm_ConditionActive == true && (sm_FlagIndex != 0 || sm_CounterIndex != 0)) {
        if (sm_FlagIndex != 0 && game_flags[sm_FlagIndex] != sm_FlagValue) {
            return false;
        }
        if (sm_CounterIndex != 0) {
            if (sm_CounterLimit < 0 && game_counters[sm_CounterIndex] >= -sm_CounterLimit) {
                return false;
            }
            if (sm_CounterLimit >= 0 && game_counters[sm_CounterIndex] < sm_CounterLimit) {
                return false;
            }
        }
        return true;
    }
    return false;
}

/* Makes sm_NewLevelSong the level, the base and the chosen song and stops a paused copy of the old
   level song. change becomes sm_ChangePending: true has sm_UpdateSong choose a song again, false is
   for sm_ChooseSong, whose caller starts the chosen song. */
void __cdecl sm_ApplyLevelSong(bool change)
{
    songmgr_paused *Paused;
    int i;

    Paused = sm_FindPausedSong(sm_LevelSong.Group, sm_LevelSong.Song);
    if (Paused != NULL) {
        sndSeqStop(Paused->sid);
        Paused->Key = PAUSED_SONG_FREE;
    }
    for (i = 0; i < SM_STACK_SIZE; i++) {
        /* note: two assignments where comparisons look meant: every entry of the stack is overwritten,
           not only those that hold the old level song */
        if ((sm_Stack[i].Group = sm_LevelSong.Group) != 0 &&
            (sm_Stack[i].Song = sm_LevelSong.Song) != 0) {
            sm_Stack[i].Group = sm_NewLevelSong.Group;
            sm_Stack[i].Song = sm_NewLevelSong.Song;
            sm_Stack[i].sid = SND_ID_ERROR;
        }
    }
    sm_NewLevelSongPending = false;
    sm_ChosenSong = sm_NewLevelSong;
    sm_BaseSong = sm_NewLevelSong;
    sm_LevelSong = sm_NewLevelSong;
    sm_ChangePending = change;
}

/* Chooses the song that should play now into sm_ChosenSong, which the caller starts. A requested
   jingle comes first (one requested while another plays or starts is dropped), and nothing changes
   while a jingle plays or starts. Then come the latest music box request, with its condition, timer
   and loop count, the song to go back to after a jingle, a change of the box's condition, and last
   the end of the box song's loops, after which the box's Fallback plays if it names a song, or of its
   time, after which the base song does. */
void __cdecl sm_ChooseSong(void)
{
    songmgr_song FallbackSong;
    int Fallback;

    if (sm_JingleRequest == true) {
        if (!sm_JinglePlaying && !sm_JingleStarting) {
            sm_ChosenSong = sm_JingleSong;
            sm_JingleStarting = true;
            sm_JinglePlaying = false;
            sm_JingleEnded = false;
            sm_CountingLoops = false;
            sm_TimerActive = false;
        }
        sm_JingleRequest = false;
    } else if (!sm_JinglePlaying && !sm_JingleStarting) {
        if (sm_BoxRequest == true) {
            if (sm_BoxInfo.Enter) {
                sm_ChoiceActive = sm_ChoiceWasActive = false;
                sm_ConditionActive = true;
                sm_FlagIndex = sm_BoxInfo.FlagIndex;
                sm_FlagValue = sm_BoxInfo.FlagValue;
                sm_CounterIndex = sm_BoxInfo.CounterIndex;
                sm_CounterLimit = sm_BoxInfo.CounterLimit;
                if (sm_BoxInfo.Interrupt == 1) {
                    sm_CountingLoops = false;
                    sm_TimerActive = false;
                }
                if (sm_CheckChoice()) {
                    sm_BoxRequest = false;
                    sm_ChosenSong = sm_BoxSong;
                } else if (!sm_TimerActive && !sm_CountingLoops) {
                    sm_BoxRequest = false;
                    if (sm_BoxInfo.PlayTime != 0.0f) {
                        sm_TimerLimit = sm_BoxInfo.PlayTime;
                        sm_TimerActive = true;
                    } else if (sm_BoxInfo.Loops != 1) {
                        sm_CountingLoops = true;
                        sm_StartLoop = -1;
                        sm_LoopTarget = sm_BoxInfo.Loops;
                        if (sm_LoopTarget == 0) {
                            if (sm_BoxInfo.MaxLoops == 0) {
                                _assert("sm_BoxInfo.MaxLoops != 0",
                                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 862);
                            }
                            sm_LoopTarget = rand() % sm_BoxInfo.MaxLoops + 1;
                        }
                    }
                    sm_ChosenSong = sm_BoxSong;
                } else {
                    /* the request waits for the timer or the loop count of the box before */
                    sm_ChosenSong = sm_CurrentSong;
                }
            } else {
                if (sm_ChoiceActive == true && sm_BoxInfo.LeaveTime > 0.0f) {
                    sm_TimerActive = true;
                    sm_CountingLoops = false;
                    sm_TimerLimit = sm_BoxInfo.LeaveTime;
                    sm_BoxInfo.LeaveTime = 0.0f;
                    sm_Timer = 0.0f;
                    sm_BoxRequest = false;
                    sm_ChoiceActive = sm_ChoiceWasActive = false;
                } else {
                    sm_ChoiceActive = sm_ChoiceWasActive = false;
                    sm_BoxRequest = false;
                    if (!sm_TimerActive && !sm_CountingLoops) {
                        sm_ChosenSong = sm_BoxSong;
                    }
                }
                sm_ConditionActive = false;
            }
        } else if (sm_JingleEnded) {
            sm_JingleEnded = false;
            if (sm_ChoiceActive) {
                sm_ChosenSong = sm_BoxSong;
            } else {
                sm_ChosenSong = sm_BaseSong;
            }
            sm_ChosenSong.Music = MUSIC_KEEP;
            sm_ChosenSong.Sync = false;
            sm_ChosenSong.FadeOutTime = JINGLE_FADE_MS;
            sm_ChosenSong.FadeInTime = JINGLE_FADE_MS;
            sm_ChosenSong.StopPrev = true;
            sm_ChosenSong.MutePrev = false;
            sm_ChosenSong.Resume = true;
        } else {
            if (sm_ChoiceChanged == true) {
                if (sm_ChoiceActive) {
                    sm_CheckChoice();
                    sm_ChosenSong = sm_BoxSong;
                } else {
                    sm_ChosenSong = sm_BaseSong;
                    if (sm_BoxInfo.PlayTime != 0.0f) {
                        sm_TimerLimit = sm_BoxInfo.PlayTime;
                        sm_TimerActive = true;
                    } else if (sm_BoxInfo.Loops != 1) {
                        sm_CountingLoops = true;
                        sm_StartLoop = -1;
                        sm_LoopTarget = sm_BoxInfo.Loops;
                        if (sm_LoopTarget == 0) {
                            if (sm_BoxInfo.MaxLoops == 0) {
                                _assert("sm_BoxInfo.MaxLoops != 0",
                                        "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 933);
                            }
                            sm_LoopTarget = rand() % sm_BoxInfo.MaxLoops + 1;
                        }
                    }
                }
            } else if (sm_StartLoop != -1) {
                sm_StartLoop = -1;
                Fallback = sm_BoxInfo.Fallback;
                if (Fallback >= MUSIC_FIRST_SONG) {
                    FallbackSong = sm_CurrentSong;
                    FallbackSong.Music = (short)Fallback;
                    FallbackSong.Group = sm_Songs[Fallback - MUSIC_FIRST_SONG].Group;
                    FallbackSong.Song = sm_Songs[Fallback - MUSIC_FIRST_SONG].Song;
                    FallbackSong.Volume = sm_Songs[Fallback - MUSIC_FIRST_SONG].Volume;
                    FallbackSong.StopPrev = true;
                    FallbackSong.MutePrev = false;
                    FallbackSong.Resume = true;
                    FallbackSong.Sync = false;
                    FallbackSong.FadeOutTime = 0;
                    FallbackSong.FadeInTime = 0;
                    sm_ChosenSong = FallbackSong;
                }
            } else {
                sm_ChosenSong = sm_BaseSong;
            }
            sm_ChoiceChanged = false;
        }
    }

    if (sm_NewLevelSongPending == true && sm_ChosenSong.Group == sm_LevelSong.Group &&
        sm_ChosenSong.Song == sm_LevelSong.Song) {
        sm_ApplyLevelSong(false);
    }
}

/* When the music box's condition holds, makes the song of its Choice1 the box song, or the current
   song where neither the box nor the level's default names one, and returns true; else returns
   false and changes nothing. */
bool __cdecl sm_CheckChoice(void)
{
    int Choice;

    if (sm_TestCondition() == true) {
        sm_ChoiceWasActive = sm_ChoiceActive = true;
        Choice = sm_BoxInfo.Choice1;
        if (Choice < MUSIC_FIRST_SONG) {
            Choice = sm_DefaultBoxInfo.Choice1;
        }
        if (Choice == MUSIC_KEEP) {
            sm_BoxSong = sm_CurrentSong;
            return true;
        }
        sm_BoxSong.Music = (short)Choice;
        sm_BoxSong.Group = sm_Songs[Choice - MUSIC_FIRST_SONG].Group;
        sm_BoxSong.Song = sm_Songs[Choice - MUSIC_FIRST_SONG].Song;
        sm_BoxSong.Volume = sm_Songs[Choice - MUSIC_FIRST_SONG].Volume;
        sm_BoxSong.StopPrev = sm_BoxSong.Resume = false;
        sm_BoxSong.MutePrev = false;
        sm_BoxSong.Sync = false;
        return true;
    }
    return false;
}

/* Takes the level's default request: its song becomes the level and the base song and is started,
   its other settings go into sm_DefaultBoxInfo. The request's fade times, BoxIndex, Enter and
   StopPrev are not read. */
void __cdecl sm_SetDefaultBox(songmgr_box_request *box)
{
    sm_LevelSong.sid = SND_ID_ERROR;
    sm_LevelSong.Music = box->Music;
    if (box->Music >= MUSIC_FIRST_SONG) {
        sm_LevelSong.Group = sm_Songs[box->Music - MUSIC_FIRST_SONG].Group;
        sm_LevelSong.Song = sm_Songs[box->Music - MUSIC_FIRST_SONG].Song;
        sm_LevelSong.Volume = sm_Songs[box->Music - MUSIC_FIRST_SONG].Volume;
    } else {
        sm_LevelSong.Group = SM_NO_SONG;
        sm_LevelSong.Song = SM_NO_SONG;
        sm_LevelSong.Volume = 0;
    }
    sm_LevelSong.StopPrev = false;
    sm_LevelSong.MutePrev = false;
    sm_LevelSong.Resume = false;
    sm_LevelSong.Sync = false;
    sm_LevelSong.FadeOutTime = 0;
    sm_LevelSong.FadeInTime = 0;

    sm_DefaultBoxInfo.PlayTime = box->PlayTime;
    sm_DefaultBoxInfo.Loops = box->Loops;
    sm_DefaultBoxInfo.MaxLoops = box->MaxLoops;
    sm_DefaultBoxInfo.Fallback = box->Fallback;
    sm_DefaultBoxInfo.Choice1 = box->Choice1;
    sm_DefaultBoxInfo.field_0x24 = box->field_0x26;
    sm_DefaultBoxInfo.field_0x26 = box->field_0x30;
    sm_DefaultBoxInfo.Interrupt = box->Interrupt;

    sm_NextSong = sm_LevelSong;
    sm_PlayNextSong();
    sm_LevelSong.sid = sm_CurrentSong.sid;
    sm_BaseSong = sm_LevelSong;
}

/* Requests a song as a jingle, at full volume and with 100 ms fades; sm_ChooseSong takes it up, or
   drops it while another jingle plays or starts. The song has to be loaded and its group pushed. The
   last two parameters are not read. */
void __cdecl sm_PlayJingleSong(ushort group, ushort song, int unused3, int unused4)
{
    sm_JingleSong.Music = MUSIC_KEEP;
    sm_JingleSong.Group = group;
    sm_JingleSong.Song = song;
    sm_JingleSong.Volume = MAX_VOLUME;
    sm_JingleSong.Sync = false;
    sm_JingleSong.FadeOutTime = JINGLE_FADE_MS;
    sm_JingleSong.FadeInTime = JINGLE_FADE_MS;
    sm_JingleSong.StopPrev = false;
    sm_JingleSong.MutePrev = false;
    sm_JingleSong.Resume = false;
    sm_JingleRequest = true;
    sm_ChangePending = true;
}

/* Requests one of the jingles 0 to 7; any other number does nothing. sm_Init loads jingles 5 to 7
   only on the levels that play them. */
void __cdecl sm_PlayJingle(int jingle)
{
    ushort group;

    if (jingle >= 0 && jingle < NUM_JINGLES) {
        switch (jingle) {
        case 3:
            group = JINGLE_3_GROUP;
            break;
        default:
            group = JINGLE_GROUP;
            break;
        }
        sm_PlayJingleSong(group, sm_JingleSongIds[jingle], 0, 1);
    }
}

/* Returns the volume sm_CurrentSong records. */
uchar __cdecl sm_GetVolume(void)
{
    return sm_CurrentSong.Volume;
}

/* Takes the request of a music box the player enters or leaves (box->Enter): entering pushes the
   base song on the stack, leaving pops the stack into the box song. The request's music then sets
   the box song, which becomes the base song too, and the settings go into sm_BoxInfo for
   sm_ChooseSong. Does nothing unless the mission is being played. Always returns false. */
bool __cdecl sm_SetBoxInfo(songmgr_box_request *box)
{
    if (game_loop_state == GAME_LOOP_PLAYING) {
        if (box->Enter == true) {
            sm_Push();
            if (box->Music == MUSIC_SILENCE) {
                sm_BoxSong.Music = MUSIC_SILENCE;
                sm_BoxSong.Group = sm_BoxSong.Song = SM_NO_SONG;
            } else if (box->Music == MUSIC_KEEP) {
                sm_BoxSong.Group = sm_BaseSong.Group;
                sm_BoxSong.Song = sm_BaseSong.Song;
                sm_BoxSong.Volume = sm_BaseSong.Volume;
                sm_BoxSong.Music = MUSIC_KEEP;
            } else {
                sm_BoxSong.Group = sm_Songs[box->Music - MUSIC_FIRST_SONG].Group;
                sm_BoxSong.Song = sm_Songs[box->Music - MUSIC_FIRST_SONG].Song;
                sm_BoxSong.Volume = sm_Songs[box->Music - MUSIC_FIRST_SONG].Volume;
                sm_BoxSong.Music = box->Music;
            }
        } else {
            sm_Pop();
            if (box->Music == MUSIC_SILENCE) {
                sm_BoxSong.Music = MUSIC_SILENCE;
                sm_BoxSong.Group = sm_BoxSong.Song = SM_NO_SONG;
            } else if (box->Music == MUSIC_KEEP) {
                sm_BoxSong.Music = MUSIC_KEEP;
            } else {
                sm_BoxSong.Group = sm_Songs[box->Music - MUSIC_FIRST_SONG].Group;
                sm_BoxSong.Song = sm_Songs[box->Music - MUSIC_FIRST_SONG].Song;
                sm_BoxSong.Volume = sm_Songs[box->Music - MUSIC_FIRST_SONG].Volume;
                sm_BoxSong.Music = box->Music;
            }
        }
        sm_BoxSong.StopPrev = box->StopPrev;
        sm_BoxSong.MutePrev = false;
        sm_BoxSong.Resume = sm_BoxSong.Music == MUSIC_KEEP;
        sm_BoxSong.Sync = box->Sync;
        sm_BoxSong.FadeOutTime = box->FadeOutTime;
        sm_BoxSong.FadeInTime = box->FadeInTime;
        sm_BoxRequest = true;
        sm_BaseSong = sm_BoxSong;

        sm_BoxInfo.Enter = box->Enter;
        sm_BoxInfo.PlayTime = box->PlayTime;
        sm_BoxInfo.LeaveTime = box->LeaveTime;
        sm_BoxInfo.Loops = box->Loops;
        sm_BoxInfo.MaxLoops = box->MaxLoops;
        sm_BoxInfo.Fallback = box->Fallback;
        sm_BoxInfo.Choice1 = box->Choice1;
        sm_BoxInfo.field_0x24 = box->field_0x26;
        sm_BoxInfo.field_0x26 = box->field_0x30;
        sm_BoxInfo.FlagIndex = box->FlagIndex;
        sm_BoxInfo.FlagValue = box->FlagValue;
        sm_BoxInfo.CounterIndex = box->CounterIndex;
        sm_BoxInfo.CounterLimit = box->CounterLimit;
        sm_BoxInfo.Interrupt = box->Interrupt;
        sm_ChangePending = true;
    }
    return false;
}

/* Pushes the base song's id, group, song, volume and music on sm_Stack. */
void __cdecl sm_Push(void)
{
    if (sm_StackPtr >= SM_STACK_SIZE) {
        _assert("sm_StackPtr < SM_STACK_SIZE",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1104);
    }
    sm_Stack[sm_StackPtr].sid = sm_BaseSong.sid;
    sm_Stack[sm_StackPtr].Group = sm_BaseSong.Group;
    sm_Stack[sm_StackPtr].Song = sm_BaseSong.Song;
    sm_Stack[sm_StackPtr].Volume = sm_BaseSong.Volume;
    sm_Stack[sm_StackPtr].Music = sm_BaseSong.Music;
    sm_StackPtr++;
}

/* Pops what sm_Push stored into the box song, whose other members keep their values. */
void __cdecl sm_Pop(void)
{
    if (sm_StackPtr == 0) {
        _assert("sm_StackPtr != 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1122);
    }
    sm_StackPtr--;
    sm_BoxSong.sid = sm_Stack[sm_StackPtr].sid;
    sm_BoxSong.Group = sm_Stack[sm_StackPtr].Group;
    sm_BoxSong.Song = sm_Stack[sm_StackPtr].Song;
    sm_BoxSong.Volume = sm_Stack[sm_StackPtr].Volume;
    sm_BoxSong.Music = sm_Stack[sm_StackPtr].Music;
}

/* Queues a song of the music switch box_name as the new level song, which takes the old one's place
   once that one is playing or chosen. which picks it: 0 EnterMusic, 1 Choice1, 2 Fallback, 3 LeaveMusic.
   Does nothing unless the mission is being played, for a box the level does not have, for another
   which, and where the switch names no song. */
void __cdecl sm_SetMusic(char *box_name, int which)
{
    l3d_soundbox *box;
    int song;

    if (game_loop_state != GAME_LOOP_PLAYING) {
        return;
    }
    box = l3d_Find(box_name);
    if (box == NULL) {
        return;
    }
    if (box->BaseType != L3DP_TYPE_MUSIC_Switch) {
        _assert("box->BaseType == L3DP_TYPE_MUSIC_Switch",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 1953);
    }
    switch (which) {
    case MUSIC_SWITCH_ENTER:
        song = box->EnterMusic;
        break;
    case MUSIC_SWITCH_CHOICE1:
        song = box->Choice1;
        break;
    case MUSIC_SWITCH_FALLBACK:
        song = box->Fallback;
        break;
    case MUSIC_SWITCH_LEAVE:
        song = box->LeaveMusic;
        break;
    default:
        return;
    }
    song -= MUSIC_FIRST_SONG;
    if (song >= 0) {
        sm_NewLevelSongPending = true;
        sm_NewLevelSong.sid = SND_ID_ERROR;
        sm_NewLevelSong.Group = sm_Songs[song].Group;
        sm_NewLevelSong.Song = sm_Songs[song].Song;
        sm_NewLevelSong.Volume = sm_Songs[song].Volume;
        sm_NewLevelSong.Music =
            (short)(sm_FindSong(sm_NewLevelSong.Group, sm_NewLevelSong.Song) + MUSIC_FIRST_SONG);
        sm_NewLevelSong.StopPrev = false;
        sm_NewLevelSong.MutePrev = false;
        sm_NewLevelSong.Resume = false;
        sm_NewLevelSong.Sync = false;
        sm_NewLevelSong.FadeOutTime = (ushort)(int)(box->EnterFadeOutTime * 1000.0f);
        sm_NewLevelSong.FadeInTime = (ushort)(int)(box->EnterFadeInTime * 1000.0f);
    }
}

/* Returns the index of the first sm_Songs entry that has the song or the group. One of them has to
   be in the table: the search has no end of its own. */
int __cdecl sm_FindSong(ushort group, ushort song)
{
    int i;

    /* note: an entry of the same group with another song is taken too, so that the index can be of a
       song before the one asked for */
    for (i = 0; sm_Songs[i].Song != song && sm_Songs[i].Group != group; i++) {
    }
    return i;
}

/* Like sm_SetMusic, but the song becomes the level song at once, whatever plays, and in every state
   of the game loop. */
void __cdecl sm_SetMusicNow(char *box_name, int which)
{
    l3d_soundbox *box;
    int song;

    box = l3d_Find(box_name);
    if (box == NULL) {
        return;
    }
    if (box->BaseType != L3DP_TYPE_MUSIC_Switch) {
        _assert("box->BaseType == L3DP_TYPE_MUSIC_Switch",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\SongMgr.c", 2004);
    }
    switch (which) {
    case MUSIC_SWITCH_ENTER:
        song = box->EnterMusic;
        break;
    case MUSIC_SWITCH_CHOICE1:
        song = box->Choice1;
        break;
    case MUSIC_SWITCH_FALLBACK:
        song = box->Fallback;
        break;
    case MUSIC_SWITCH_LEAVE:
        song = box->LeaveMusic;
        break;
    default:
        return;
    }
    song -= MUSIC_FIRST_SONG;
    if (song >= 0) {
        sm_NewLevelSongPending = true;
        sm_NewLevelSong.sid = SND_ID_ERROR;
        sm_NewLevelSong.Group = sm_Songs[song].Group;
        sm_NewLevelSong.Song = sm_Songs[song].Song;
        sm_NewLevelSong.Volume = sm_Songs[song].Volume;
        sm_NewLevelSong.Music =
            (short)(sm_FindSong(sm_NewLevelSong.Group, sm_NewLevelSong.Song) + MUSIC_FIRST_SONG);
        sm_NewLevelSong.StopPrev = false;
        sm_NewLevelSong.MutePrev = false;
        sm_NewLevelSong.Resume = false;
        sm_NewLevelSong.Sync = false;
        sm_NewLevelSong.FadeOutTime = (ushort)(int)(box->EnterFadeOutTime * 1000.0f);
        sm_NewLevelSong.FadeInTime = (ushort)(int)(box->EnterFadeInTime * 1000.0f);
        sm_ApplyLevelSong(true);
    }
}

/* Does nothing. The player craft's damage function calls it after a hit. */
void __cdecl sm_NotifyPlayerHit(int arg1, int arg2)
{
}

/* Does nothing. Outside cut scenes object handlers call it with 500 when an enemy is hit, and
   weapons_Fire with 250 for the weapon types 2 to 6, 9 and 11. */
void __cdecl sm_AddActivity(int value)
{
}
