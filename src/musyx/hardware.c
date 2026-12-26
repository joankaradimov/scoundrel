#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* MusyX's hardware layer: what the synthesizer, the streams and the sound library's interface ask of the voices goes
   through here. On this platform it is thin: the calls for a voice go on to the software mixers (the sal functions), and
   what this platform has no use for is an empty function. The module also has the lock that keeps the output's callback out
   while the library's data changes, and keeps its nesting count. */

/* WaitForSingleObject's time limit for a wait without an end */
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif

/* the release a voice gets that is to fall silent soon, in milliseconds */
#ifndef HW_OFF_RELEASE
#define HW_OFF_RELEASE 17
#endif

/* Takes the lock on the sound library's data, which the output's callback holds while it works. Calls nest: the
   outermost one waits, for as long as it takes, and each needs its hwEnableIrq.
   note: the count does not know its threads: a thread that calls while another is inside does not wait. */
void __cdecl hwDisableIrq(void)
{
    if (hwIrqLevel == 0) {
        WaitForSingleObject(irqSemaphore, INFINITE);
    }
    hwIrqLevel++;
}

/* Undoes one hwDisableIrq; the call that undoes the outermost one gives the lock back. */
void __cdecl hwEnableIrq(void)
{
    hwIrqLevel--;
    if (hwIrqLevel == 0) {
        ReleaseSemaphore(irqSemaphore, 1, NULL);
    }
}

/* Tells whether voice v sounds. */
bool __fastcall hwIsActive(uint v)
{
    return salIsActive((byte)v);
}

/* Tells whether the hardware is busy with something besides the voices, for sndIsIdle: here it never is, and the result
   is 0. */
byte __cdecl hwGlobalActivity(void)
{
    return 0;
}

/* Gives voice v the sample newsmp, to play from its offset on. With set_defadsr other than 0 the voice gets the default
   envelope, too: full level at once and a short release. The voice does not start by this: hwStart does that. */
void __fastcall hwInitSamplePlayback(uint v, SAMPLE_INFO *newsmp, byte set_defadsr)
{
    salInitSamplePlayback((byte)v, newsmp, set_defadsr);
}

/* Sets the release of voice v to HW_OFF_RELEASE, whatever it was. With off other than 0 the voice goes into its
   release, too, and fades out; with 0 it plays on. */
void __fastcall hwRelease(uint v, byte off)
{
    salSetRelease((byte)v, HW_OFF_RELEASE);
    if (off != 0) {
        salRelease((byte)v);
    }
}

/* Silences voice v at once; the mixer fades its last values out, so that the cut does not click. */
void __fastcall hwBreak(uint v)
{
    salBreak((byte)v);
}

/* Gives voice v an envelope: the times in adsr are in milliseconds, and a sustain level of 0x1000 is the full one. */
void __fastcall hwSetADSR(uint v, ADSR_INFO *adsr)
{
    salSetADSR((byte)v, adsr);
}

/* Starts voice v with the sample, the pitch, the volumes and the envelope it was given. */
void __fastcall hwStart(uint v)
{
    salStart((byte)v, 1);
}

/* Lets go of the key of voice v: the mixer's next block starts its release, with the release time the voice has. */
void __fastcall hwKeyOff(uint v)
{
    salKeyOff((byte)v);
}

/* Does nothing here: HandleVoices calls it for a voice whose macro asked to scale its reverb (mcmdScaleReverb). */
void __fastcall hwScaleReverb(uint v)
{
}

/* Sets the pitch of voice v: the low 16 bits of speed are the samples it moves on a frame of the output, with 12 bits of
   fraction (0x1000 plays the sample at the output's rate). The mixer cuts a pitch that is too high for it. */
void __fastcall hwSetPitch(uint v, uint speed)
{
    salSetPitch((byte)v, speed);
}

/* Sets the volume of voice v, its pan, its surround pan (span) and its reverb volume, each from 0 to 0x7f0000; a pan of
   0x800000 means surround. */
void __fastcall hwSetVolume(uint v, uint vol, uint pan, uint span, uint reverb)
{
    salSetVolume((byte)v, vol, pan, span, reverb);
}

/* Fades voice v out within HW_OFF_RELEASE, from the level it has. Nothing happens to a voice that does not sound. */
void __fastcall hwOff(uint v)
{
    if (salIsActive((byte)v)) {
        salSetRelease((byte)v, HW_OFF_RELEASE);
        salRelease((byte)v);
    }
}

/* Silences voice v at once, without what hwBreak does against the click. Nothing in the program calls it. */
void __fastcall hwClearActive(uint v)
{
    salClearActive((byte)v);
}

/* Turns the aux bus of the first software mixer (salMix0) on, where bit 0 of state is set, or off: with it on, the voices
   started from then on go to that bus, which has the reverb. Nothing in the program calls it. */
void __fastcall hwSetAuxBusActive(byte state)
{
    auxBusActive = state;
}

/* Does nothing here: sndActivateReverb hands it the settings of the reverb, and nobody reads them. */
void __fastcall hwActivateReverb(SND_REVERB *rev)
{
}

/* Does nothing here: the other half of hwActivateReverb, for sndDeactivateReverb. */
void __cdecl hwDeactivateReverb(void)
{
}

/* The position of voice v in its sample, in samples, as the mixer's last block left it; salMix0 counts it from the
   offset the voice was given to play from. In a looped sample, such as a stream's buffer, it goes back at the loop's
   end. */
uint __fastcall hwGetPos(uint v)
{
    return salGetPos((byte)v);
}

/* Does nothing here: streamHandle calls it for each stretch of a stream's buffer that was filled again, with its start
   and its length in samples. */
void __fastcall hwFlushStream(short *samples, int count)
{
}

/* Copies the first four samples of a buffer of len samples behind its end, so that a mixer that reads past the end finds
   the start again. The buffer needs room for these four more. */
void __fastcall hwCopyLoopSamples(void *samples, int len)
{
    short *buffer = samples;

    buffer[len] = buffer[0];
    buffer[len + 1] = buffer[1];
    buffer[len + 2] = buffer[2];
    buffer[len + 3] = buffer[3];
}

/* The address at which the mixer finds the samples: the one it is given, since they stay in main memory here. */
void *__fastcall hwTransAddr(void *samples)
{
    return samples;
}

/* Pauses the output, with state other than 0, or lets it go on. The output's next service acts on it: it stops the
   sound buffer and mixes nothing while the pause lasts, and starts the buffer again after it.
   note: where salCallbackThread services the output, and not the timer, the stop ends that thread, and nothing starts
   the buffer again. */
void __fastcall hwSetPaused(byte state)
{
    outputPaused = state;
}
