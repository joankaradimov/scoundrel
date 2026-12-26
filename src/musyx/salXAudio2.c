#include "rs3d_platform.h"
#include "rs3d_decls.h"
#include "xaudio_out.h"

/* MusyX's sound output through XAudio2 (not in the original, whose output is DirectSound). xaudio_out.c has the device and
   the thread; it asks MixBlock for the sound, block by block. For each block the sequencer, the synthesizer, the streams
   and the mixer move on by its length, and every second time the sounds with a place in the world do, too: about every
   40 ms, as in the original. The hw functions at the end start and stop all of it for the sound library's start-up and
   shutdown. */

/* The platform's constant, by the name of its header. */
#define INFINITE 0xffffffff

/* the blocks mixed for a second of sound, before their length is rounded down to a multiple of 16 frames */
#define BLOCKS_PER_SECOND 50
/* the blocks from one look at the sounds in the world to the next */
#define BLOCKS_PER_EMITTER_STEP 2

/* what hwInit and hwReInit return besides 0; salSetupMixer has the same number for the same thing */
#define SAL_ERR_NO_MEMORY 3

/* salSetupMixer's format; the mixer in use does not read it */
#define FORMAT_16BIT_STEREO 0x11

/* The runtime's functions for the FPU's control word, and their constants, as <float.h> has them. */
void __cdecl _fpreset(void);
unsigned int __cdecl _control87(unsigned int newValue, unsigned int mask);
#define _MCW_PC 0x00030000
#define _PC_24 0x00020000

/* What the rest of the sound library uses of the output, under the original's names. salMix0Voice belongs to a mixer that is
   never chosen, but the mixer's functions are handed it. */
HANDLE irqSemaphore;                /* taken while the sound library works, by the game's calls and by the output */
byte outputActive;                  /* the output is open */
byte outputPaused;                  /* the game has asked for a pause */
SAL_MIX0_VOICE salMix0Voice[64];

static bool firstBlock;             /* the next block is the output's first, on a thread that is new */
static uint blocksToEmitterStep;

/* Mixes the next block, outputBlockFrames frames of 16-bit stereo, into out; silence while the sound library is not up.
   irqSemaphore keeps the game's calls into the sound library out until the block is done. */
static void __cdecl MixBlock(void *out)
{
    WaitForSingleObject(irqSemaphore, INFINITE);
    if (firstBlock) {
        /* MusyX counts on it that its numbers with a fraction are rounded to single precision */
        _fpreset();
        _control87(_PC_24, _MCW_PC);
        firstBlock = false;
    }
    if (outputActive != 0 && sndActive != 0) {
        if (blocksToEmitterStep == 0) {
            s3dHandle();
            blocksToEmitterStep = BLOCKS_PER_EMITTER_STEP;
        }
        blocksToEmitterStep--;
        streamCorrectLoops();
        seqHandle();
        synthHandle();
        salMixOutput(salMix0Voice, outputBlockFrames, out);
        streamHandle();
    } else {
        memset(out, 0, outputBlockFrames * 4);
    }
    ReleaseSemaphore(irqSemaphore, 1, NULL);
}

/* Sets the mixer up and starts the output, 16-bit stereo at rate frames a second. The result is 0, or what salSetupMixer
   returns, or SAL_ERR_NO_MEMORY. A missing sound device is no error: the output then waits for one. */
static uchar StartOutput(uint rate, ushort numVoices, uchar numStudios, uint maxdelay, uint flags)
{
    uchar result;

    outputBlockFrames = rate / BLOCKS_PER_SECOND & ~15;
    outputPaused = 0;
    firstBlock = true;
    blocksToEmitterStep = 0;
    result = salSetupMixer(salMix0Voice, numVoices, rate, FORMAT_16BIT_STEREO, numStudios, outputBlockFrames, maxdelay, flags);
    if (result != 0) {
        return result;
    }
    irqSemaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
    sndPlayBackInfo.frq = rate;
    sndPlayBackInfo.bits = 16;
    sndPlayBackInfo.stereo = 1;
    strcpy(sndPlayBackInfo.version_text, "XAudio2");
    strcpy(sndPlayBackInfo.devname, "");
    outputActive = 1;
    if (!xaudio_Open(rate, outputBlockFrames, MixBlock, &outputPaused)) {
        outputActive = 0;
        CloseHandle(irqSemaphore);
        salExitMixer();
        return SAL_ERR_NO_MEMORY;
    }
    return 0;
}

/* Starts the output for sndInit at *frq frames a second, with the mixer set up for numVoices voices and numStudios studios;
   maxdelay and flags are salSetupMixer's. hwnd is not used: XAudio2 needs no window. The result is StartOutput's. */
uint __fastcall hwInit(HWND hwnd, uint *frq, ushort numVoices, uchar numStudios, uint maxdelay, uint flags)
{
    return StartOutput(*frq, numVoices, numStudios, maxdelay, flags);
}

/* Starts the output for sndReInit after hwReExit: the same with one studio. */
int __fastcall hwReInit(uint *frq, ushort numVoices, uint maxdelay, uint flags)
{
    return StartOutput(*frq, numVoices, 1, maxdelay, flags);
}

/* Stops the output for sndQuit: once this returns, no block is being mixed, and the mixer's memory is given back. */
void __cdecl hwExit(void)
{
    outputActive = 0;
    xaudio_Close();
    CloseHandle(irqSemaphore);
    salExitMixer();
}

/* Stops the output for sndShutdown, so that hwReInit can start it again. */
void __cdecl hwReExit(void)
{
    hwExit();
}
