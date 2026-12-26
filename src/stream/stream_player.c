#include "rs3d_platform.h"
#include "rs3d_decls.h"

static uint __fastcall stream_swap_bytes(uint value);

/* The speech stream player: plays packed clips out of the loaded speech package, up to eight at a time. Each has a slot
   in stream_slots with a decoder, the buffer it decodes into and the MusyX stream that plays the buffer; callers name
   it by a handle.
   speech.c brings the player up and down with its package and starts, mixes and stops the clips; stream_update, a frame
   hook that a 10 ms timer calls, does the decoding and moves the slots from state to state. A semaphore keeps the two
   apart. */

/* no slot, no stream: a handle, a slot's index and a MusyX stream id alike */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* WaitForSingleObject's timeout: wait without a limit */
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif

/* the length of stream_slots */
#ifndef STREAM_NUM_SLOTS
#define STREAM_NUM_SLOTS 8
#endif

/* stream_slot.state: nothing in it */
#ifndef STREAM_SLOT_FREE
#define STREAM_SLOT_FREE 0
#endif

/* stream_slot.state: the decoder fills the buffer for the first time; no sound yet */
#ifndef STREAM_SLOT_ARMED
#define STREAM_SLOT_ARMED 1
#endif

/* stream_slot.state: a MusyX stream plays the buffer */
#ifndef STREAM_SLOT_PLAYING
#define STREAM_SLOT_PLAYING 2
#endif

/* stream_slot.state: at its end or stopped; stop_countdown runs, then the slot is free */
#ifndef STREAM_SLOT_STOPPING
#define STREAM_SLOT_STOPPING 3
#endif

/* what stop_countdown starts at: it goes down by one with each pass of stream_update */
#ifndef STREAM_STOP_PASSES
#define STREAM_STOP_PASSES 4
#endif

/* the value of stop_countdown at which the MusyX stream is freed; the buffer outlasts it until the count is 0 */
#ifndef STREAM_STOP_FREE_STREAM
#define STREAM_STOP_FREE_STREAM 2
#endif

/* stream_decoder.state: its buffer is filled and it waits for stream_decoder_play */
#ifndef STREAM_DECODER_FILLED
#define STREAM_DECODER_FILLED 2
#endif

/* stream_decoder.state: all of the clip was played, or stream_decoder_stop was called */
#ifndef STREAM_DECODER_FINISHED
#define STREAM_DECODER_FINISHED 4
#endif

/* the samples a decoder makes of one packed block */
#ifndef STREAM_BLOCK_SAMPLES
#define STREAM_BLOCK_SAMPLES 160
#endif

/* the part of a package's entry that is the clip's offset from the package's start, in bytes; the byte above it is not 0
   for a clip of 16000 samples a second, and 0 for one of 8000 */
#ifndef STREAM_ENTRY_OFFSET
#define STREAM_ENTRY_OFFSET 0xffffff
#endif

/* Starts clip number sample of the package in a free slot and returns its handle. The sound itself starts in a later
   stream_update, once the buffer is filled.
   frq: the samples a second, or 0 for the rate the package gives the clip.
   prio: the priority of the voice it will take. vol, pan, span, fxvol: as sndStreamAlloc takes them.
   Returns SND_ID_ERROR when the player is not up, the package has no such clip, all slots are busy or there is no memory
   for the buffer. */
uint __fastcall stream_start(uint sample, uint frq, byte prio, byte vol, byte pan, byte span, byte fxvol)
{
    uint lock_state;
    int slot;
    stream_slot *stream;

    if (stream_ready) {
        lock_state = stream_lock_acquire();
        if (sample < stream_package_entry_count) {
            for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
                if (stream_slots[slot].state == STREAM_SLOT_FREE) {
                    break;
                }
            }
            if (slot != STREAM_NUM_SLOTS) {
                stream = &stream_slots[slot];
                if (frq == 0) {
                    frq = ((stream_swap_bytes(stream_package_entries[sample]) >> 24) & 0xff) ? 16000 : 8000;
                }
                stream->prio = prio;
                stream->frq = frq;
                stream->vol = vol;
                stream->pan = pan;
                stream->span = span;
                stream->fxvol = fxvol;
                /* 8/30 of a second, rounded up to whole blocks */
                stream->samples = (frq * 8 / 30 + (STREAM_BLOCK_SAMPLES - 1)) / STREAM_BLOCK_SAMPLES
                                  * STREAM_BLOCK_SAMPLES;
                stream->buffer = gsys_malloc(sndStreamAllocLength(stream->samples), 0);
                if (stream->buffer != NULL) {
                    stream_decoder_init(&stream->decoder,
                                        stream_package_base
                                            + (stream_swap_bytes(stream_package_entries[sample]) & STREAM_ENTRY_OFFSET),
                                        stream->buffer, stream->samples);
                    stream->stid = SND_ID_ERROR;
                    stream->state = STREAM_SLOT_ARMED;
                    stream_lock_release(lock_state);
                    /* note: the slot is busy with its last handle until this call, which is outside the lock */
                    return stream_assign_handle(slot);
                }
            }
        }
        stream_lock_release(lock_state);
    }
    return SND_ID_ERROR;
}

/* Returns value with its four bytes in the opposite order: the package's numbers are big-endian. */
static uint __fastcall stream_swap_bytes(uint value)
{
    uint swapped;

    swapped = value >> 24;
    swapped |= (value >> 8) & 0xff00;
    swapped |= (value << 8) & 0xff0000;
    swapped |= value << 24;
    return swapped;
}

/* Takes the player's lock, which keeps stream_update out; a second call before the release only counts. Returns 0, which
   the caller hands to stream_lock_release.
   note: the count belongs to no thread: while one holds the lock, another one's call does not wait either. */
uint __cdecl stream_lock_acquire(void)
{
    if (stream_lock_depth == 0) {
        WaitForSingleObject(stream_lock, INFINITE);
    }
    stream_lock_depth++;
    return 0;
}

/* Undoes one stream_lock_acquire; the last one lets stream_update in again. lock_state, what stream_lock_acquire
   returned, is not read. */
void __fastcall stream_lock_release(uint lock_state)
{
    stream_lock_depth--;
    if (stream_lock_depth == 0) {
        ReleaseSemaphore(stream_lock, 1, NULL);
    }
}

/* Gives a slot the next handle that no other busy slot has, and returns it. Handles count up from 0, and start at 0
   again where they would reach SND_ID_ERROR. */
uint __fastcall stream_assign_handle(uint slot)
{
    uint other;

    for (;;) {
        for (other = 0; other < STREAM_NUM_SLOTS; other++) {
            if (stream_slots[other].state != STREAM_SLOT_FREE && other != slot
                && stream_slots[other].handle == stream_next_handle) {
                break;
            }
        }
        if (other == STREAM_NUM_SLOTS) {
            break;
        }
        stream_next_handle++;
        if (stream_next_handle == SND_ID_ERROR) {
            stream_next_handle = 0;
        }
    }

    stream_slots[slot].handle = stream_next_handle;
    stream_next_handle++;
    if (stream_next_handle == SND_ID_ERROR) {
        stream_next_handle = 0;
    }
    return stream_slots[slot].handle;
}

/* Stops a stream (see stream_release_slot). Returns true when the handle names a busy slot, one that is stopping
   already too; else, and while the player is not up, false, and nothing happens. */
bool __fastcall stream_stop(uint handle)
{
    uint slot;
    uint lock_state;

    if (handle != SND_ID_ERROR && stream_ready) {
        slot = stream_find_slot(handle);
        if (slot != SND_ID_ERROR) {
            lock_state = stream_lock_acquire();
            stream_release_slot(slot);
            stream_lock_release(lock_state);
            return true;
        }
    }
    return false;
}

/* Returns the index of the busy slot that has this handle, or SND_ID_ERROR when none has. It takes no lock. */
uint __fastcall stream_find_slot(uint handle)
{
    uint slot;

    for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
        if (stream_slots[slot].state != STREAM_SLOT_FREE && stream_slots[slot].handle == handle) {
            return slot;
        }
    }
    return SND_ID_ERROR;
}

/* Ends what a slot does; the caller holds the lock. An armed slot is free at once. A playing one starts to stop: it stays
   busy until stream_update has freed its stream and its buffer. A free or stopping one stays as it is. */
void __fastcall stream_release_slot(uint slot)
{
    switch (stream_slots[slot].state) {
    case STREAM_SLOT_ARMED:
        gsys_free(stream_slots[slot].buffer);
        stream_slots[slot].state = STREAM_SLOT_FREE;
        break;
    case STREAM_SLOT_PLAYING:
        stream_decoder_stop(&stream_slots[slot].decoder);
        stream_slots[slot].state = STREAM_SLOT_STOPPING;
        stream_slots[slot].stop_countdown = STREAM_STOP_PASSES;
        break;
    }
}

/* Whether a stream still has its slot: true from stream_start until its buffer is freed, so also before its sound starts
   and for some passes of stream_update after its end. False while the player is not up. */
bool __fastcall stream_is_busy(uint handle)
{
    uint slot;

    if (stream_ready) {
        slot = stream_find_slot(handle);
        if (slot == SND_ID_ERROR) {
            return false;
        }
        return stream_slots[slot].state != STREAM_SLOT_FREE;
    }
    return false;
}

/* Changes a stream's volume, pan, surround pan and reverb volume, with the values sndStreamAlloc takes; before its sound
   starts, they are kept for the start. Returns false when the player is not up or the handle names no busy slot.
   note: fxvol is not kept: a stream that has not started yet starts with the one stream_start got. */
bool __fastcall stream_set_mix(uint handle, byte vol, byte pan, byte span, byte fxvol)
{
    uint slot;
    uint lock_state;

    if (stream_ready) {
        slot = stream_find_slot(handle);
        if (slot != SND_ID_ERROR) {
            lock_state = stream_lock_acquire();
            if (stream_slots[slot].stid != SND_ID_ERROR) {
                sndStreamMixParameter(stream_slots[slot].stid, vol, pan, span, fxvol);
            }
            stream_slots[slot].pan = pan;
            stream_slots[slot].span = span;
            stream_slots[slot].vol = vol;
            stream_lock_release(lock_state);
            return true;
        }
    }
    return false;
}

/* The player's frame hook: gives the decoder of each busy slot a pass, then moves the slot on.
   An armed slot whose buffer is filled gets its MusyX stream and plays; where sndStreamAlloc gives none, it is freed.
   A playing slot whose decoder is finished starts to stop.
   A stopping slot counts stop_countdown down from 4: the pass that finds 2 frees the stream, the one that finds 0 the
   buffer and the slot. */
void __cdecl stream_update(void)
{
    int slot;

    if (stream_ready) {
        stream_semaphore_wait();
        for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
            if (stream_slots[slot].state != STREAM_SLOT_FREE) {
                stream_decoder_update(&stream_slots[slot].decoder);
                switch (stream_slots[slot].state) {
                case STREAM_SLOT_ARMED:
                    if (stream_slots[slot].decoder.state == STREAM_DECODER_FILLED) {
                        /* note: blocks_left no longer counts the blocks decoded to fill the buffer, about a quarter of a
                           second; for a clip shorter than that it has gone below 0, to 65535 and down, and the duration
                           is minutes */
                        /* note: the original divides by the rate as a signed number */
                        stream_slots[slot].duration = (float)stream_slots[slot].decoder.blocks_left
                                                      * (float)STREAM_BLOCK_SAMPLES
                                                      / (float)(int)stream_slots[slot].frq;
                        stream_slots[slot].played_samples = 0;
                        stream_slots[slot].state = STREAM_SLOT_PLAYING;
                        stream_decoder_play(&stream_slots[slot].decoder);
                        stream_slots[slot].stid =
                            sndStreamAlloc(stream_slots[slot].prio, stream_slots[slot].buffer,
                                           stream_slots[slot].samples, stream_slots[slot].frq, stream_slots[slot].vol,
                                           stream_slots[slot].pan, stream_slots[slot].span, stream_slots[slot].fxvol,
                                           stream_buffer_callback, slot);
                        if (stream_slots[slot].stid == SND_ID_ERROR) {
                            stream_decoder_stop(&stream_slots[slot].decoder);
                            gsys_free(stream_slots[slot].buffer);
                            stream_slots[slot].state = STREAM_SLOT_FREE;
                        }
                    }
                    break;
                case STREAM_SLOT_PLAYING:
                    if (stream_slots[slot].decoder.state == STREAM_DECODER_FINISHED) {
                        stream_slots[slot].state = STREAM_SLOT_STOPPING;
                        stream_slots[slot].stop_countdown = STREAM_STOP_PASSES;
                    }
                    break;
                case STREAM_SLOT_STOPPING:
                    if (stream_slots[slot].stop_countdown == 0) {
                        gsys_free(stream_slots[slot].buffer);
                        stream_slots[slot].state = STREAM_SLOT_FREE;
                    } else {
                        if (stream_slots[slot].stop_countdown == STREAM_STOP_FREE_STREAM) {
                            sndStreamFree(stream_slots[slot].stid);
                            stream_slots[slot].stid = SND_ID_ERROR;
                        }
                        stream_slots[slot].stop_countdown--;
                    }
                    break;
                }
            }
        }
        stream_semaphore_release();
    }
}

/* The update function of each slot's MusyX stream; its user value is the slot. Tells the decoder that len1 + len2 samples
   were played, so that it can decode over them, and counts them. It does not touch the buffer, and returns false: nothing
   was filled again yet, stream_update does that. */
bool __fastcall stream_buffer_callback(short *buffer1, uint len1, short *buffer2, uint len2, uint slot)
{
    if (stream_ready) {
        stream_decoder_consume(&stream_slots[slot].decoder, len1 + len2);
        stream_slots[slot].played_samples += len1 + len2;
    }
    return false;
}

/* Takes the lock for stream_update. It waits even while stream_lock_depth is not 0, when stream_lock_acquire would only
   count. */
void __cdecl stream_semaphore_wait(void)
{
    WaitForSingleObject(stream_lock, INFINITE);
}

/* Gives back the lock that stream_semaphore_wait took. */
void __cdecl stream_semaphore_release(void)
{
    ReleaseSemaphore(stream_lock, 1, NULL);
}

/* Returns the seconds a stream has played, 0 where it has not started or is stopping, and writes its length in seconds
   to duration. The length is worked out when the sound starts (before that, duration gets what the slot's last stream
   left there), and is about a quarter of a second short: see stream_update.
   Returns 0 and writes nothing when the player is not up or the handle names no busy slot. */
float __fastcall stream_get_time(uint handle, float *duration)
{
    uint slot;
    uint lock_state;
    float elapsed;

    if (handle != SND_ID_ERROR && stream_ready) {
        slot = stream_find_slot(handle);
        if (slot != SND_ID_ERROR) {
            lock_state = stream_lock_acquire();
            if (stream_slots[slot].state == STREAM_SLOT_PLAYING) {
                /* note: the original divides by the rate as a signed number */
                elapsed = (float)stream_slots[slot].played_samples / (float)(int)stream_slots[slot].frq;
            } else {
                elapsed = 0.0f;
            }
            *duration = stream_slots[slot].duration;
            stream_lock_release(lock_state);
            return elapsed;
        }
    }
    return 0.0f;
}

/* Gives the player its package: the number of clips, an entry for each (see STREAM_ENTRY_OFFSET), all big-endian dwords,
   and the packed clips. It is not copied: it stays the caller's, and has to last while clips of it are started or play.
   Returns false, and does nothing, when the player is not up. thread_id is not read. */
bool __fastcall stream_set_package(void *package, int thread_id)
{
    if (stream_ready) {
        stream_package_base = package;
        stream_package_entries = (uint *)package + 1;
        stream_package_entry_count = stream_swap_bytes(*(uint *)package);
        return true;
    }
    return false;
}

/* Brings the player up: all slots free, the lock made, stream_update installed as a frame hook. The caller
   gives it a package (stream_set_package) before it starts a clip.
   note: the number of clips of a package from before stays, so a stream_start before stream_set_package would read
   through the NULL entries. */
void __cdecl stream_init(void)
{
    int slot;

    stream_package_entries = NULL;
    for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
        stream_decoder_init(&stream_slots[slot].decoder, NULL, NULL, 0);
        stream_slots[slot].state = STREAM_SLOT_FREE;
    }
    stream_create_lock();
    hal_AddHook(stream_update);
    stream_ready = true;
    stream_next_handle = 0;
}

/* Makes the player's lock, a semaphore that one can hold at a time; it is not held yet. */
void __cdecl stream_create_lock(void)
{
    stream_lock = CreateSemaphoreA(NULL, 1, 1, NULL);
}

/* Waits, in a busy loop, until all slots are free. stream_update frees the stopping ones, so the hooks' timer has to run
   and the lock must not be held. */
void __cdecl stream_wait_idle(void)
{
    int slot;

    do {
        for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
            if (stream_slots[slot].state != STREAM_SLOT_FREE) {
                break;
            }
        }
    } while (slot != STREAM_NUM_SLOTS);
}

/* Takes the player down: stops every stream, waits until their slots are free, and removes the hook and the lock. The
   package is left to its owner. */
void __cdecl stream_exit(void)
{
    uint lock_state;
    int slot;

    lock_state = stream_lock_acquire();
    for (slot = 0; slot < STREAM_NUM_SLOTS; slot++) {
        stream_release_slot(slot);
    }
    stream_lock_release(lock_state);
    stream_wait_idle();
    stream_ready = false;
    hal_RemoveHook(stream_update);
    /* note: never frees: nothing sets stream_owns_package. The address would be wrong, too: the entries start 4 bytes
       into the package */
    if (stream_package_entries != NULL && stream_owns_package) {
        gsys_free(stream_package_entries);
    }
    stream_close_lock();
}

/* Closes the player's lock. */
void __cdecl stream_close_lock(void)
{
    CloseHandle(stream_lock);
}
