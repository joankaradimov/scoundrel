#include "rs3d_decls.h"

/* audio.c: the game's sound data and its 3D listener, on top of the sound library MusyX. The sound project,
   pool and sample directory are loaded anew for each level, cutscene and front-end screen, while the
   samples, once loaded, stay. Songs are loaded one by one into song_tab, by their numbers in song_names;
   whoever plays one gets its data from audio_GetSongData. In a level the listener follows the camera of
   viewport 0. */

#ifndef MAX_SONGS
#define MAX_SONGS 16
#endif
#ifndef NO_SONG
#define NO_SONG (-1)            /* the id of a free song_tab entry, and of the end of song_names */
#endif
#ifndef ALL_SONGS
#define ALL_SONGS (-1)          /* audio_UnloadSong's song_id for every loaded song */
#endif
#ifndef GSYS_MEM_PERSISTENT
#define GSYS_MEM_PERSISTENT 0x20
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
/* MusyX's volume groups that stand for all music and for all sound effects */
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
/* the listener's speed of sound, and the share of it that its own speed may reach */
#ifndef LISTENER_SOUND_SPEED
#define LISTENER_SOUND_SPEED 50.0f
#endif
#ifndef LISTENER_MAX_SPEED_RATIO
#define LISTENER_MAX_SPEED_RATIO 0.75f
#endif

/* Marks every song_tab entry free (without freeing what it holds), loads the sound project, pool
   and sample directory, and the samples unless they are loaded already, installs sound group 36,
   sets the volume groups of the music and the effects to 0 and applies the game's audio settings,
   which are other volumes: the two groups stay silent until somebody raises them. */
void __cdecl audio_LoadSndFiles(void)
{
    int i;

    for (i = 0; i < MAX_SONGS; i++) {
        song_tab[i].song_id = NO_SONG;
    }
    proj_snd = data_LoadResourceFlags("sound/proj_SND", 0);
    pool_snd = data_LoadResourceFlags("sound/pool_SND", 0);
    sdir_snd = data_LoadResourceFlags("sound/sdir_SND", 0);
    if (samp_snd == NULL) {
        samp_snd = data_LoadResourceFlags("sound/samp_SND", GSYS_MEM_PERSISTENT);
    }
    sndPushGroup(proj_snd, 36, samp_snd, sdir_snd, pool_snd);
    sndVolume(0, 0, SND_FX_VOLGROUPS);
    sndVolume(0, 0, SND_MUSIC_VOLGROUPS);
    load_save_ApplyAudioSettings();
}

/* Registers the 3D sound listener at viewport 0's camera: its position, the camera matrix's third
   column as direction and heading, and the negated second column as up; full volume, front and back
   surround distances of 2. */
void __cdecl audio_InitListener(void)
{
    camera *cam = viewports[0].cam;

    listener_pos[0] = cam->matrix.pos[0];
    listener_pos[1] = cam->matrix.pos[1];
    listener_pos[2] = cam->matrix.pos[2];
    listener_dir[0] = cam->matrix.rot[2];
    listener_dir[1] = cam->matrix.rot[5];
    listener_dir[2] = cam->matrix.rot[8];
    listener_up[0] = -cam->matrix.rot[1];
    listener_up[1] = -cam->matrix.rot[4];
    listener_up[2] = -cam->matrix.rot[7];
    /* note: the heading is passed as the direction too, where audio_UpdateListener passes the
       velocity */
    sndAddListener(&listener, listener_pos, listener_dir, listener_dir, listener_up, 2.0f, 2.0f,
                   LISTENER_SOUND_SPEED, 0, MAX_VOLUME);
}

/* Removes the listener audio_InitListener registered. */
void __cdecl audio_FreeListener(void)
{
    sndRemoveListener(&listener);
}

/* Silences the sound system, waits until it is idle and, unless a cutscene is playing, frees the
   project, pool and sample directory. The samples stay loaded; the pointers keep their values. */
void __cdecl audio_FreeSndFiles(void)
{
    sndSilence();
    while (!sndIsIdle()) {
    }
    if (!cutscene_playing) {
        gsys_free(proj_snd);
        gsys_free(pool_snd);
        gsys_free(sdir_snd);
    }
}

/* Installs a sound group of the loaded sound project. Always returns 1, also when MusyX refuses. */
int __cdecl audio_PushGroup(uint group)
{
    sndPushGroup(proj_snd, (ushort)group, samp_snd, sdir_snd, pool_snd);
    return 1;
}

/* Loads song song_id ("sound/<name>_SNG") into a free song_tab entry. thread_id is the gsys id of the
   calling thread, which waits for the reads.
   Returns 1 when the song is loaded, now or from before, and 0 when no entry is free or song_names
   does not have the id. Whether the reading succeeded is not tested. */
int __cdecl audio_LoadSong(int thread_id, int song_id)
{
    int i;
    int j;
    int handle;
    char res_name[40];
    uint size;

    for (i = 0; i < MAX_SONGS; i++) {
        if (song_tab[i].song_id == song_id) {
            return 1;
        }
    }
    for (i = 0; i < MAX_SONGS; i++) {
        if (song_tab[i].song_id == NO_SONG) {
            for (j = 0; song_names[j].song_id != NO_SONG; j++) {
                if (song_names[j].song_id == song_id) {
                    sprintf(res_name, "sound/%s_SNG", song_names[j].name);
                    size = gsys_GetResourceLength(game_resource_file, res_name);
                    song_tab[i].song_data = gsys_malloc(size, 0);
                    if (song_tab[i].song_data == NULL) {
                        _assert("song_tab[i].song_data != NULL",
                                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\audio.c", 294);
                    }
                    handle = gsys_LoadResource(thread_id, NULL, game_resource_file, res_name, 0);
                    gsys_GetData(thread_id, NULL, handle, 0, size, song_tab[i].song_data);
                    gsys_UnloadResource(thread_id, handle);
                    song_tab[i].song_id = song_id;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Frees the loaded song song_id, or every loaded song for ALL_SONGS. Nothing happens when the song
   is not loaded. */
void __cdecl audio_UnloadSong(int song_id)
{
    int i;

    if (song_id == ALL_SONGS) {
        for (i = 0; i < MAX_SONGS; i++) {
            if (song_tab[i].song_id != NO_SONG) {
                gsys_free(song_tab[i].song_data);
                song_tab[i].song_id = NO_SONG;
            }
        }
    } else {
        for (i = 0; i < MAX_SONGS; i++) {
            if (song_tab[i].song_id == song_id) {
                gsys_free(song_tab[i].song_data);
                song_tab[i].song_id = NO_SONG;
            }
        }
    }
}

/* Returns the data of the loaded song song_id, or NULL when it is not loaded. */
uchar *__cdecl audio_GetSongData(int song_id)
{
    int i;

    for (i = 0; i < MAX_SONGS; i++) {
        if (song_tab[i].song_id == song_id) {
            return song_tab[i].song_data;
        }
    }
    return NULL;
}

/* Moves the 3D sound listener to viewport 0's camera. Its velocity is the way since the last
   position over dt, at most three quarters of the speed of sound, and 0 when dt is not positive. */
void __cdecl audio_UpdateListener(float dt)
{
    camera *cam = viewports[0].cam;
    float speed;

    listener_pos[0] = cam->matrix.pos[0];
    listener_pos[1] = cam->matrix.pos[1];
    listener_pos[2] = cam->matrix.pos[2];
    if (dt > 0.0f) {
        listener_vel.x = (listener_pos[0] - listener_last_pos[0]) / dt;
        listener_vel.y = (listener_pos[1] - listener_last_pos[1]) / dt;
        listener_vel.z = (listener_pos[2] - listener_last_pos[2]) / dt;
    } else {
        listener_vel.x = listener_vel.y = listener_vel.z = 0.0f;
    }
    speed = hal_vec_Length(&listener_vel);
    if (speed > LISTENER_MAX_SPEED_RATIO * LISTENER_SOUND_SPEED) {
        speed = speed / LISTENER_MAX_SPEED_RATIO;
        listener_vel.x = LISTENER_SOUND_SPEED / speed * listener_vel.x;
        listener_vel.y = LISTENER_SOUND_SPEED / speed * listener_vel.y;
        listener_vel.z = LISTENER_SOUND_SPEED / speed * listener_vel.z;
    }
    listener_last_pos[0] = listener_pos[0];
    listener_last_pos[1] = listener_pos[1];
    listener_last_pos[2] = listener_pos[2];
    listener_dir[0] = cam->matrix.rot[2];
    listener_dir[1] = cam->matrix.rot[5];
    listener_dir[2] = cam->matrix.rot[8];
    listener_up[0] = -cam->matrix.rot[1];
    listener_up[1] = -cam->matrix.rot[4];
    listener_up[2] = -cam->matrix.rot[7];
    sndUpdateListener(&listener, listener_pos, &listener_vel.x, listener_dir, listener_up,
                      MAX_VOLUME);
}

/* Sets the listener's position and its last position to viewport 0's camera, so that the next
   audio_UpdateListener takes no velocity from a jump of the camera. MusyX is not told here. */
void __cdecl audio_ResetListener(void)
{
    camera *cam = viewports[0].cam;

    listener_pos[0] = listener_last_pos[0] = cam->matrix.pos[0];
    listener_pos[1] = listener_last_pos[1] = cam->matrix.pos[1];
    listener_pos[2] = listener_last_pos[2] = cam->matrix.pos[2];
}
