#include "rs3d_decls.h"

/* The start and the end of the sound library: it opens the output and puts the parts of the library into their first
   states, closes it all again, and keeps sndActive, which says whether the library is up and which most functions of its
   interface test first. The program calls sndInit and sndQuit once at its own start and end, and sndShutdown and
   sndReInit around a restart of the display. The switches of the reverb and of the pause, which only pass a call on to the
   hardware layer, are here, too. */

/* the entries of synthVoice, and so the most voices there can be */
#ifndef SYNTH_MAX_VOICES
#define SYNTH_MAX_VOICES 64
#endif

/* the entries of flagTable: flags that sound macros and sndWriteFlag set and sndReadFlag returns */
#ifndef SYNTH_NUM_FLAGS
#define SYNTH_NUM_FLAGS 16
#endif

/* Returns the description of the open output: its frequency, its format, the device's name and the driver's version.
   NULL while the sound library is not up. */
SND_PLAYBACKINFO *__cdecl sndGetPlayBackInfo(void)
{
    if (sndActive != 0) {
        return &sndPlayBackInfo;
    }
    return NULL;
}

/* Turns the reverb on with the settings in rev, where the library is up. On this platform that does nothing:
   hwActivateReverb is empty, and nobody reads rev. */
void __fastcall sndActivateReverb(SND_REVERB *rev)
{
    if (sndActive != 0) {
        hwActivateReverb(rev);
    }
}

/* Turns the reverb off, where the library is up. On this platform hwDeactivateReverb is empty, and all that happens is
   that the library's lock is taken and given back. */
void __cdecl sndDeactivateReverb(void)
{
    if (sndActive != 0) {
        hwDisableIrq();
        hwDeactivateReverb();
        hwEnableIrq();
    }
}

/* The second half of sndInit and sndReInit, for an output that is open at mixFrq frames a second: puts the data layer,
   the sequencer, the synthesizer, the streams and the 3D sound into their first states (dataInit leaves the sound effects'
   table as it is) and clears the flags. voiceNum has to be set. sndActive comes last, since the output's callback runs
   already and does nothing before it is set. The result is always 0. */
int __fastcall DoInit(uint mixFrq)
{
    int err;
    int i;

    err = 0;
    dataInitStack();
    for (i = 0; i < SYNTH_NUM_FLAGS; i++) {
        flagTable[i] = 0;
    }
    dataInit();
    seqInit();
    allocBlocked = 0;
    synthInit(mixFrq);
    streamInit();
    s3dInit();
    sndActive = 1;
    return err;
}

/* Starts the sound library, with its output at playfrq frames a second for the window hwnd. voices is the number of
   voices, of which there are never more than SYNTH_MAX_VOICES; music and sfx are how many of them the songs and the sound
   effects may have at a time. studios, maxdelay and flags are hwInit's. The result is 0, or hwInit's error: then the
   library is not up, and sndQuit does nothing. */
int __fastcall sndInit(uint playfrq, byte voices, byte music, byte sfx, byte studios, ushort maxdelay, uint flags,
                       HWND hwnd)
{
    int err;

    err = 0;
    sndActive = 0;
    if (voices <= SYNTH_MAX_VOICES) {
        voiceNum = voices;
    } else {
        voiceNum = SYNTH_MAX_VOICES;
    }
    musicVoiceNum = music;
    sfxVoiceNum = sfx;
    err = hwInit(hwnd, &playfrq, voiceNum, studios, maxdelay, flags);
    if (err == 0) {
        err = DoInit(playfrq);
    }
    return err;
}

/* Starts the library again after sndShutdown, on the DirectSound device that is still open. The parameters are those of
   sndInit, and may differ from the ones given there. No group is loaded then, the volume groups are silent, and a pause is
   over. The result is 0, or hwReInit's error: then the library is not up.
   note: the sound effects of groups that were still loaded at sndShutdown stay in fxTable, though the macros,
   keymaps and layers they play are gone from the tables. */
int __fastcall sndReInit(uint playfrq, byte voices, byte music, byte sfx, ushort maxdelay, uint flags)
{
    int err;

    err = 0;
    sndActive = 0;
    if (voices <= SYNTH_MAX_VOICES) {
        voiceNum = voices;
    } else {
        voiceNum = SYNTH_MAX_VOICES;
    }
    musicVoiceNum = music;
    sfxVoiceNum = sfx;
    err = hwReInit(&playfrq, voiceNum, maxdelay, flags);
    if (err == 0) {
        err = DoInit(playfrq);
    }
    return err;
}

/* Ends the sound library for good and closes the DirectSound device. Nothing happens where the library is not up.
   note: that is so after sndShutdown, too, and the device then stays open. */
void __cdecl sndQuit(void)
{
    if (sndActive != 0) {
        hwExit();
        /* note: always NULL, nothing in the program makes a delay line */
        if (salReverb.delayLine != NULL) {
            salFree(salReverb.delayLine);
        }
        s3dExit();
        sndActive = 0;
    }
}

/* Ends the sound library as sndQuit does, but leaves the DirectSound device open, so that sndReInit can start the library
   again. Nothing happens where it is not up. */
void __cdecl sndShutdown(void)
{
    if (sndActive != 0) {
        hwReExit();
        /* note: always NULL, as in sndQuit */
        if (salReverb.delayLine != NULL) {
            salFree(salReverb.delayLine);
        }
        s3dExit();
        sndActive = 0;
    }
}

/* Tells whether the sound library is up: from a sndInit or sndReInit that worked to the next sndQuit or sndShutdown. */
bool __cdecl sndIsInstalled(void)
{
    return sndActive;
}

/* Pauses the output, with paused other than 0, or lets it go on; the output's next callback acts on it. Nothing happens,
   and the call is not remembered, while the library is not up. The program's window calls it when the program loses or
   gets back the foreground. */
void __fastcall sndSetPaused(byte paused)
{
    if (sndActive != 0) {
        hwSetPaused(paused);
    }
}
