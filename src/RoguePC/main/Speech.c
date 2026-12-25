#include "rs3d_decls.h"

/* speech.c: the spoken lines, clips of the speech package that is read into memory for a level, a cut scene
   and the menus. Clips play in eight slots, each started in the next one, and a handle is the slot plus one.
   In front of them stands a queue of 16 clips with a delay and SPEECH_ flags each: SpeechUpdate, called in
   each frame, starts them one after another, lowers the music and the effects around them where a flag asks
   for it, and starts their subtitles. The lists of clips in queue.c start theirs without this queue. The
   queue can be paused, locked, or switched off, and the clip that plays can be faded out. */

/* The flags of a queued clip. */
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001 /* shows its subtitle */
#endif
#ifndef SPEECH_LOWER_SOUNDS
#define SPEECH_LOWER_SOUNDS 0x0006 /* either bit: music and effects are lowered in the last half second of its delay */
#endif
#ifndef SPEECH_IF_EMPTY
#define SPEECH_IF_EMPTY 0x0008 /* queued only while the queue is empty */
#endif
#ifndef SPEECH_INTERRUPT
#define SPEECH_INTERRUPT 0x0010 /* stops the clip playing and empties the queue first */
#endif
#ifndef SPEECH_LOCK
#define SPEECH_LOCK 0x0020 /* locks the queue behind it */
#endif
#ifndef SPEECH_IGNORE_LOCK
#define SPEECH_IGNORE_LOCK 0x0040 /* queued although the queue is locked */
#endif
#ifndef SPEECH_WHILE_PAUSED
#define SPEECH_WHILE_PAUSED 0x0080 /* starts although speech is paused */
#endif

/* Two flags of current_game.Flags. */
#ifndef GAME_FLAG_SPEECH_SILENT
#define GAME_FLAG_SPEECH_SILENT 0x8 /* the speech volume is 0 */
#endif
#ifndef GAME_FLAG_NO_SUBTITLES
#define GAME_FLAG_NO_SUBTITLES 0x10
#endif

#ifndef SPEECH_NUM_PACKAGES
#define SPEECH_NUM_PACKAGES 1
#endif
#ifndef SPEECH_NUM_LINES
#define SPEECH_NUM_LINES 756
#endif
#ifndef SPEECH_NO_LINE
#define SPEECH_NO_LINE 652 /* the clip id SpeechQueueLine never queues */
#endif
#ifndef SPEECH_NUM_SLOTS
#define SPEECH_NUM_SLOTS 8
#endif
#ifndef SPEECH_QUEUE_SIZE
#define SPEECH_QUEUE_SIZE 16
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef SPEECH_KEEP_ON_DISK
#define SPEECH_KEEP_ON_DISK false /* the package is read into memory */
#endif

#ifndef GSYS_HANDLE_ERROR
#define GSYS_HANDLE_ERROR (-1)
#endif

/* MusyX: no stream, and the volume groups that stand for several */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
#ifndef SND_ALL_VOLGROUPS
#define SND_ALL_VOLGROUPS 0xff
#endif

/* Brings the stream player up, reads speech package package_id (there is one, 0) into memory and
   hands it to the player; sets the volume from 0..127, empties the queue and clears its lock, the
   pause and the disable flag. Returns whether the player took the package. */
bool __cdecl SpeechLoadPackage(uchar package_id, uchar volume)
{
    bool res;
    int i;

    stream_init();
    if (package_id >= SPEECH_NUM_PACKAGES) {
        _assert("package_id < SPEECH_NUM_PACKAGES",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\Speech.c", 297);
    }

    SpeechVolume = (float)volume / 127.0f;
    SpeechBaseVolume = SpeechVolume;
    SpeechVolumeScale = 1.0f;
    SpeechClearQueue();

    if (SPEECH_KEEP_ON_DISK) {
        /* note: never runs; the player would be given the resource's handle, not an address */
        SpeechPackageHandle = gsys_LoadResource(game_thread_id, NULL, game_resource_file,
                                                SpeechPackageNames[package_id], 1);
        SpeechRAM = NULL;
        if (SpeechPackageHandle == GSYS_HANDLE_ERROR) {
            _assert("SpeechPackageHandle != GSYS_HANDLE_ERROR",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\Speech.c", 311);
        }
        res = stream_set_package((void *)SpeechPackageHandle, game_thread_id);
    } else {
        SpeechRAM = data_LoadResource(SpeechPackageNames[package_id]);
        if (SpeechRAM == NULL) {
            _assert("SpeechRAM", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\Speech.c", 317);
        }
        res = stream_set_package(SpeechRAM, game_thread_id);
    }
    if (!res) {
        _assert("res != FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\Speech.c", 320);
    }

    for (i = 0; i < SPEECH_NUM_SLOTS; i++) {
        SpeechStreams[i] = SND_ID_ERROR;
    }
    SpeechSlot = 0;
    SpeechSoundsLowered = 0;
    SpeechLocked = 0;
    SpeechPaused = 0;
    SpeechDisabled = 0;

    return res;
}

/* Empties the queue, ends its delay and any fade out, and forgets the clip now playing without
   stopping it. */
void __cdecl SpeechClearQueue(void)
{
    SpeechQueueWrite = 0;
    SpeechQueueRead = 0;
    SpeechQueueFree = SPEECH_QUEUE_SIZE;
    SpeechPlaying = 0;
    SpeechDelay = 0.0f;
    SpeechFade = 0.0f;
}

/* Takes the stream player down and releases the package: its memory, or its resource handle where
   it was not read into memory. Always returns true. */
bool __cdecl SpeechFreePackage(void)
{
    stream_exit();
    if (SpeechRAM != NULL) {
        gsys_free(SpeechRAM);
    } else {
        gsys_UnloadResource(game_thread_id, SpeechPackageHandle);
    }
    return true;
}

/* Starts clip id in the next of the eight slots, stopping what plays there, at volume times
   SpeechVolume. Returns the clip's handle, its slot plus one, or 0 where there is no such clip or
   its stream does not start. */
byte __cdecl SpeechStartLine(int id, uchar volume)
{
    uint stream;

    if (id >= 0 && id < SPEECH_NUM_LINES) {
        SpeechSlot = (short)((SpeechSlot + 1) % SPEECH_NUM_SLOTS);
        SpeechStopSlot((byte)SpeechSlot);
        stream = stream_start(SpeechTextIndex[id], 0, 0xff, (byte)((float)volume * SpeechVolume),
                              SND_PAN_CENTER, 0, 0);
        if (stream != SND_ID_ERROR) {
            SpeechStreams[SpeechSlot] = stream;
            SpeechStreamVolumes[SpeechSlot] = volume;
            return (byte)(SpeechSlot + 1);
        }
    }
    return 0;
}

/* Stops the stream in a slot, 0 to 7, and marks the slot free; nothing happens where it is. */
void __cdecl SpeechStopSlot(byte slot)
{
    if (SpeechStreams[slot] != SND_ID_ERROR) {
        if (stream_is_busy(SpeechStreams[slot])) {
            stream_stop(SpeechStreams[slot]);
        }
        SpeechStreams[slot] = SND_ID_ERROR;
    }
}

/* Stops the streams of all slots and sets SpeechSlot back to 0, so that the next clip goes into slot 1.
   Nothing calls it. */
void __cdecl SpeechStopAllSlots(void)
{
    byte slot;

    for (slot = 0; slot < SPEECH_NUM_SLOTS; slot++) {
        SpeechStopSlot(slot);
    }
    SpeechSlot = 0;
}

/* Stops the stream in the slot used last and steps back to the slot before it. Nothing calls it. */
void __cdecl SpeechStopLastSlot(void)
{
    SpeechStopSlot((byte)SpeechSlot);
    SpeechSlot--;
    if (SpeechSlot < 0) {
        SpeechSlot += SPEECH_NUM_SLOTS;
    }
}

/* Stops the clip a handle of SpeechStartLine names; a handle outside 1 to 8 is ignored. */
void __cdecl SpeechStop(byte handle)
{
    if (handle != 0 && handle <= SPEECH_NUM_SLOTS) {
        SpeechStopSlot((byte)(handle - 1));
    }
}

/* Whether the clip a handle, 0 to 8, names is still playing; false for handle 0 and a free slot. */
bool __cdecl SpeechIsBusy(byte handle)
{
    if (handle != 0 && SpeechStreams[handle - 1] != SND_ID_ERROR) {
        return stream_is_busy(SpeechStreams[handle - 1]);
    }
    return false;
}

/* Sets the scale on the base volume and mixes every clip still playing again, at its own volume
   times the new speech volume. */
void __cdecl SpeechSetVolumeScale(float scale)
{
    byte handle;

    SpeechVolumeScale = scale;
    SpeechVolume = SpeechBaseVolume * scale;
    for (handle = 1; handle <= SPEECH_NUM_SLOTS; handle++) {
        if (SpeechIsBusy(handle) == true) {
            SpeechSetMix(handle, (uchar)((float)SpeechStreamVolumes[handle - 1] * SpeechVolume));
        }
    }
}

/* Sets the volume of the clip a handle, 1 to 8, names, with its pan in the center; nothing happens
   where the slot is free. */
void __cdecl SpeechSetMix(byte handle, uchar vol)
{
    if (SpeechStreams[handle - 1] != SND_ID_ERROR) {
        stream_set_mix(SpeechStreams[handle - 1], vol, SND_PAN_CENTER, 0, 0);
    }
}

/* Sets the base volume from 0..127 and applies it, with the current scale, to the clips playing. */
void __cdecl SpeechSetBaseVolume(uchar volume)
{
    SpeechBaseVolume = (float)volume / 127.0f;
    SpeechSetVolumeScale(SpeechVolumeScale);
}

/* Queues clip id, without a subtitle, only while the game loop is in its playing state and, with
   only_when_empty, only while the queue is empty. Nothing calls it. */
void __cdecl SpeechQueueLineWhilePlaying(int id, uchar volume, float delay, bool only_when_empty)
{
    if (game_loop_state != GAME_LOOP_PLAYING
        || (only_when_empty && SpeechQueueFree != SPEECH_QUEUE_SIZE)) {
        return;
    }
    SpeechQueueLine(id, volume, delay, only_when_empty ? SPEECH_IF_EMPTY : 0);
}

/* Appends clip id to the queue, to start delay seconds after the clip before it, at volume 0..127;
   flags are the SPEECH_ flags above. Nothing happens for an id past the last clip or SPEECH_NO_LINE,
   while speech is disabled or its volume setting is 0, while the queue is locked (but for
   SPEECH_IGNORE_LOCK), or while it holds a clip and flags has SPEECH_IF_EMPTY. A full queue drops
   the clip, and SPEECH_LOCK still locks it. */
void __cdecl SpeechQueueLine(int id, uchar volume, float delay, ushort flags)
{
    if (id >= SPEECH_NUM_LINES || SpeechDisabled
        || (SpeechLocked && !(flags & SPEECH_IGNORE_LOCK))
        || (SpeechQueueFree != SPEECH_QUEUE_SIZE && (flags & SPEECH_IF_EMPTY))
        || (current_game.Flags & GAME_FLAG_SPEECH_SILENT) || id == SPEECH_NO_LINE) {
        return;
    }

    if (flags & SPEECH_INTERRUPT) {
        SpeechStop(SpeechPlaying);
        SpeechClearQueue();
    }

    if (SpeechQueueFree != 0) {
        if (SpeechQueueFree == SPEECH_QUEUE_SIZE) {
            /* leaves the time to lower the other sounds */
            if (delay < 0.5f && !SpeechSoundsLowered && (flags & SPEECH_LOWER_SOUNDS)) {
                delay = 0.5f;
            }
            SpeechDelay = delay;
        }
        SpeechQueue[SpeechQueueWrite].Id = (ushort)id;
        SpeechQueue[SpeechQueueWrite].Flags = flags;
        SpeechQueue[SpeechQueueWrite].Volume = volume;
        SpeechQueue[SpeechQueueWrite].Delay = delay;
        SpeechQueueWrite = (byte)((SpeechQueueWrite + 1) % SPEECH_QUEUE_SIZE);
        SpeechQueueFree--;
    }

    if (flags & SPEECH_LOCK) {
        SpeechLocked = 1;
    }
}

/* Puts clip id in front of the queue, to start delay seconds from now or from the end of the clip
   playing. Otherwise as SpeechQueueLine, but it tests neither the id's range nor SPEECH_NO_LINE, and
   it raises a short delay and sets SpeechDelay also when the queue holds clips already. */
void __cdecl SpeechQueueLineFirst(int id, uchar volume, float delay, ushort flags)
{
    int index;

    if (SpeechDisabled || (SpeechLocked && !(flags & SPEECH_IGNORE_LOCK))
        || (SpeechQueueFree != SPEECH_QUEUE_SIZE && (flags & SPEECH_IF_EMPTY))
        || (current_game.Flags & GAME_FLAG_SPEECH_SILENT)) {
        return;
    }

    if (flags & SPEECH_INTERRUPT) {
        SpeechStop(SpeechPlaying);
        SpeechClearQueue();
    }

    if (SpeechQueueFree != 0) {
        index = (SpeechQueueRead + SPEECH_QUEUE_SIZE - 1) % SPEECH_QUEUE_SIZE;
        if (delay < 0.5f && !SpeechSoundsLowered && (flags & SPEECH_LOWER_SOUNDS)) {
            delay = 0.5f;
        }
        /* note: what was left of the delay of the clip that was first is lost */
        SpeechDelay = delay;
        SpeechQueue[index].Id = (ushort)id;
        SpeechQueue[index].Flags = flags;
        SpeechQueue[index].Volume = volume;
        SpeechQueue[index].Delay = delay;
        SpeechQueueRead = (byte)index;
        SpeechQueueFree--;
    }

    if (flags & SPEECH_LOCK) {
        SpeechLocked = 1;
    }
}

/* The step of each frame, dt seconds long. While no clip plays and speech is not paused, it counts
   down the delay of the first queued clip, lowering music and effects in its last half second where
   the clip's flags ask for it, and then starts the clip; 0.25 seconds after the last clip it raises
   the sounds again. A pause holds the queue, but for a first clip with SPEECH_WHILE_PAUSED once the
   fade out is over. A fade out takes half a second and ends with the clip stopped and the subtitle
   hidden. */
void __cdecl SpeechUpdate(float dt)
{
    if (SpeechQueueWrite != SpeechQueueRead || SpeechQueueFree != SPEECH_QUEUE_SIZE) {
        if (!SpeechIsBusy(SpeechPlaying)
            && (!SpeechPaused
                || (SpeechFade <= 0.0f
                    && (SpeechQueue[SpeechQueueRead].Flags & SPEECH_WHILE_PAUSED)))) {
            if (SpeechDelay <= 0.0f) {
                SpeechPlaying = SpeechStartLine(SpeechQueue[SpeechQueueRead].Id,
                                                SpeechQueue[SpeechQueueRead].Volume);
                SpeechPlayingId = SpeechQueue[SpeechQueueRead].Id;
                if ((SpeechQueue[SpeechQueueRead].Flags & SPEECH_SUBTITLE)
                    && !(current_game.Flags & GAME_FLAG_NO_SUBTITLES)) {
                    /* note: where the clip did not start, SpeechPlaying is 0 and this reads the
                       word before the array */
                    Subtitles_Start((ushort)SpeechTextIndex[SpeechQueue[SpeechQueueRead].Id],
                                    SpeechStreams[SpeechPlaying - 1]);
                }
                SpeechQueueRead = (byte)((SpeechQueueRead + 1) % SPEECH_QUEUE_SIZE);
                SpeechQueueFree++;
                if (SpeechQueueWrite != SpeechQueueRead) {
                    SpeechDelay = SpeechQueue[SpeechQueueRead].Delay;
                } else {
                    SpeechDelay = 0.0f;
                }
            } else if (!SpeechSoundsLowered
                       && (SpeechQueue[SpeechQueueRead].Flags & SPEECH_LOWER_SOUNDS)) {
                SpeechDelay -= dt;
                if (SpeechDelay < 0.5f) {
                    sndPauseVolume(70, 600, SND_MUSIC_VOLGROUPS);
                    sndPauseVolume(90, 600, SND_FX_VOLGROUPS);
                    SpeechSoundsLowered = 1;
                }
            } else {
                SpeechDelay -= dt;
                if (SpeechDelay < 0.0f) {
                    SpeechDelay = 0.0f;
                }
            }
        }
    } else if (SpeechSoundsLowered && !SpeechIsBusy(SpeechPlaying)) {
        /* with the queue empty the delay counts up */
        SpeechDelay += dt;
        if (SpeechDelay >= 0.25f) {
            sndPauseVolume(MAX_VOLUME, 300, SND_ALL_VOLGROUPS);
            SpeechSoundsLowered = 0;
        }
    }

    if (SpeechFade > 0.0f) {
        SpeechFade -= dt * 2.0f;
        /* note: a fade that ends at exactly 0 leaves the clip playing, silent, and its subtitle */
        if (SpeechFade < 0.0f) {
            SpeechFade = 0.0f;
            SpeechStop(SpeechPlaying);
            Subtitles_Stop();
        }
        if (SpeechIsBusy(SpeechPlaying)) {
            SpeechSetMix(SpeechPlaying, (uchar)((float)SpeechStreamVolumes[SpeechPlaying - 1]
                                                * SpeechVolume * SpeechFade));
        }
    }
}

/* 1 when the queue is empty, or full, and the clip started last no longer plays, else 0. */
int __cdecl SpeechIsIdle(void)
{
    /* note: only the indexes are compared, and they are equal for a full queue too */
    if (SpeechQueueWrite == SpeechQueueRead && !SpeechIsBusy(SpeechPlaying)) {
        return 1;
    }
    return 0;
}

/* Stops the clip playing, empties the queue and refuses new clips until SpeechEnable or
   SpeechLoadPackage. */
void __cdecl SpeechDisable(void)
{
    SpeechStop(SpeechPlaying);
    SpeechClearQueue();
    SpeechDisabled = 1;
}

/* Empties the queue, starts to fade out the clip playing and locks the queue: until SpeechEnable or
   SpeechLoadPackage only clips with SPEECH_IGNORE_LOCK are queued. */
void __cdecl SpeechFadeOut(void)
{
    byte playing;

    playing = SpeechPlaying;
    SpeechClearQueue();
    SpeechPlaying = playing;
    SpeechFade = 1.0f;
    SpeechLocked = 1;
}

/* Has the queue take clips again: clears its lock and the disable flag. */
void __cdecl SpeechEnable(void)
{
    SpeechLocked = 0;
    SpeechDisabled = 0;
}

/* Pauses the queue and starts to fade out the clip playing. */
void __cdecl SpeechPause(void)
{
    SpeechPaused = 1;
    SpeechFade = 1.0f;
}

/* Ends the pause of the queue; a fade out that SpeechPause started goes on. */
void __cdecl SpeechResume(void)
{
    SpeechPaused = 0;
}

/* Returns the id of the clip now playing, or -1 where none is, and writes the seconds left of it to
   time_left, unless that is NULL or no clip plays. */
int __cdecl SpeechGetPlayingText(float *time_left)
{
    float elapsed;
    float duration;

    if (SpeechIsBusy(SpeechPlaying)) {
        if (time_left != NULL) {
            elapsed = stream_get_time(SpeechStreams[SpeechPlaying - 1], &duration);
            *time_left = duration - elapsed;
        }
        return SpeechPlayingId;
    }
    return -1;
}
