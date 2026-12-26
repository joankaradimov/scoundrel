#include "rs3d_decls.h"

/* MusyX's streams: sounds that a voice plays round and round out of a buffer, which the stream's owner keeps filled; a
   function of the owner's is told what was played. streamInfo has a record for each voice, and a stream's id is the
   number of its voice.
   The output's service, salCallback, calls streamCorrectLoops before each block it mixes and streamHandle after it; the
   speech player is what allocates, mixes and frees streams here. */

/* no voice, so no stream */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* STREAM_INFO.state: the voice has no stream */
#ifndef STREAM_STATE_FREE
#define STREAM_STATE_FREE 0
#endif

/* STREAM_INFO.state: the voice has a stream, from sndStreamAlloc to sndStreamFree */
#ifndef STREAM_STATE_ACTIVE
#define STREAM_STATE_ACTIVE 1
#endif

/* the samples behind a stream's buffer that repeat its first ones: as many as hwCopyLoopSamples writes */
#ifndef STREAM_LOOP_SAMPLES
#define STREAM_LOOP_SAMPLES 4
#endif

/* the pitch that plays a sample at the output's rate: 1 with 12 bits of fraction */
#ifndef STREAM_PITCH_ONE
#define STREAM_PITCH_ONE 4096.0f
#endif

/* Marks the stream records of the first voiceNum voices, all that the synthesizer uses, free. It gives no voice back. */
void __cdecl streamInit(void)
{
    int i;

    for (i = 0; i < voiceNum; i++) {
        streamInfo[i].state = STREAM_STATE_FREE;
    }
}

/* Tells each stream's owner how far the stream has played: where its voice's position has moved since the last call, the
   update function gets the stretch of the buffer played since then, as start and length in samples, and the stream's user
   value. A stretch that reaches the buffer's end comes in two pieces, the second from the buffer's start on, with length 0
   where the stretch stops right at the end; else the second is NULL and 0. Where the function returns true, the stretch
   was filled again, and hwFlushStream gets each piece.
   A voice that has gone round the whole buffer to the same position counts as one that has not moved. */
void __cdecl streamHandle(void)
{
    int i;
    uint cpos;

    for (i = 0; i < voiceNum; i++) {
        if (streamInfo[i].state == STREAM_STATE_ACTIVE) {
            cpos = hwGetPos(i);
            if (streamInfo[i].last != cpos) {
                if (streamInfo[i].last < cpos) {
                    if (streamInfo[i].updateFunction(&streamInfo[i].buffer[streamInfo[i].last],
                                                     cpos - streamInfo[i].last, NULL, 0, streamInfo[i].user)) {
                        hwFlushStream(&streamInfo[i].buffer[streamInfo[i].last], cpos - streamInfo[i].last);
                    }
                } else {
                    if (streamInfo[i].updateFunction(&streamInfo[i].buffer[streamInfo[i].last],
                                                     streamInfo[i].size - streamInfo[i].last, streamInfo[i].buffer,
                                                     cpos, streamInfo[i].user)) {
                        hwFlushStream(&streamInfo[i].buffer[streamInfo[i].last],
                                      streamInfo[i].size - streamInfo[i].last);
                        hwFlushStream(streamInfo[i].buffer, cpos);
                    }
                }
            }
            streamInfo[i].last = cpos;
        }
    }
}

/* Copies the first samples of each stream's buffer behind its end again, so that a mixer that reads past the end finds
   the start as it is now. */
void __cdecl streamCorrectLoops(void)
{
    int i;

    for (i = 0; i < voiceNum; i++) {
        if (streamInfo[i].state == STREAM_STATE_ACTIVE) {
            hwCopyLoopSamples(streamInfo[i].buffer, streamInfo[i].size);
        }
    }
}

/* Starts a stream on a voice of its own, taken as for a sound effect of priority prio, and returns its id, or
   SND_ID_ERROR when the sound library is not up or there is no voice to take.
   buffer: size 16-bit samples, which the voice repeats without an end, and room for the four samples behind them
   (sndStreamAllocLength has the bytes); it stays the caller's, and has to last at least until sndStreamFree.
   frq: the samples a second.
   vol, pan, span, fxvol: volume, pan, surround pan and reverb volume, each from 0 to 0x7f; a pan of 0x80 is surround.
   update_function: gets each stretch that was played, and user with it (see streamHandle). */
uint __fastcall sndStreamAlloc(byte prio, void *buffer, uint size, uint frq, byte vol, byte pan, byte span, byte fxvol,
                               SND_STREAM_UPDATE_CALLBACK update_function, uint user)
{
    uint stid;
    float pitchRatio;
    SAMPLE_INFO smpInfo;

    if (sndActive != 0) {
        hwDisableIrq();
        stid = voiceBlock(prio);
        if (stid != SND_ID_ERROR) {
            streamInfo[stid].buffer = buffer;
            streamInfo[stid].size = size;
            streamInfo[stid].updateFunction = update_function;
            streamInfo[stid].state = STREAM_STATE_ACTIVE;
            streamInfo[stid].last = 0;
            streamInfo[stid].user = user;

            /* note: a sample's info has its key in the top byte and its rate below. 0x400000 is a bit of the rate, where
               key 64 would be 0x40000000. Nothing comes of it: the mixers do not read info. */
            smpInfo.info = frq | 0x400000;
            smpInfo.addr = buffer;
            smpInfo.offset = 0;
            smpInfo.length = size;
            smpInfo.loop = 0;
            smpInfo.loopLength = size;
            smpInfo.compType = 0;
            hwInitSamplePlayback(stid, &smpInfo, 1);

            pitchRatio = (float)frq / (float)mixFrq;
            hwSetPitch(stid, (int)(pitchRatio * STREAM_PITCH_ONE));
            hwSetVolume(stid, vol << 16, pan << 16, span << 16, fxvol << 16);
            hwStart(stid);
        }
        hwEnableIrq();
        return stid;
    }
    return SND_ID_ERROR;
}

/* The bytes to allocate for a stream's buffer of num 16-bit samples, with the room for the four that repeat its start. */
uint __fastcall sndStreamAllocLength(uint num)
{
    return (num + STREAM_LOOP_SAMPLES) * sizeof(short);
}

/* Changes a stream's volume, pan, surround pan and reverb volume, with the values sndStreamAlloc takes. Nothing happens
   for SND_ID_ERROR or while the sound library is not up. It does not look whether the stream is still there: the id of a
   freed one changes the voice it had. */
void __fastcall sndStreamMixParameter(uint stid, byte vol, byte pan, byte span, byte fxvol)
{
    if (sndActive != 0 && stid != SND_ID_ERROR) {
        hwDisableIrq();
        hwSetVolume(stid, vol << 16, pan << 16, span << 16, fxvol << 16);
        hwEnableIrq();
    }
}

/* Ends a stream: silences its voice and gives it back. Its update function is not called any more, and the buffer is left
   to its owner. Nothing happens for a stream that is free already, or while the sound library is not up.
   note: stid is not compared with SND_ID_ERROR, which would read in front of streamInfo. */
void __fastcall sndStreamFree(uint stid)
{
    if (sndActive != 0) {
        hwDisableIrq();
        if (streamInfo[stid].state == STREAM_STATE_ACTIVE) {
            streamInfo[stid].state = STREAM_STATE_FREE;
            voiceUnblock(stid);
        }
        hwEnableIrq();
    }
}
