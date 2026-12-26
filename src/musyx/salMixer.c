#include "rs3d_decls.h"

/* The switch between MusyX's two software mixers. The hardware layer (the hw functions) hands it everything the sound
   library does to a voice, and the output's callback asks it for each block of output; the mixer salMixerType names does
   the work. salSetupMixer always chooses salMix1, so that once it has run none of the ways into salMix0 below is taken.
   The module keeps the mixer's type and the memory of salMix0's buses. */

/* salMixerType, which is SAL_MIXER_MIX0 until salSetupMixer has run */
#ifndef SAL_MIXER_MIX0
#define SAL_MIXER_MIX0 0
#endif
#ifndef SAL_MIXER_MIX1
#define SAL_MIXER_MIX1 1
#endif

/* the result of setting a mixer up where its buses cannot be allocated */
#ifndef MIX1_NO_MEMORY
#define MIX1_NO_MEMORY 3
#endif

/* the largest pitch salSetPitch gives a voice of salMix0: two samples a frame, with 12 bits of fraction */
#ifndef SAL_MIX0_PITCH_LIMIT
#define SAL_MIX0_PITCH_LIMIT 0x2000
#endif
/* the release a voice of salMix0 gets with the default envelope, in milliseconds */
#ifndef SAL_MIX0_DEFAULT_RELEASE
#define SAL_MIX0_DEFAULT_RELEASE 40
#endif

/* the greatest volume and the greatest pan, 127 as 16.16 numbers */
#ifndef SND_VOL_MAX
#define SND_VOL_MAX 0x7f0000
#endif
#ifndef SND_PAN_MAX
#define SND_PAN_MAX 0x7f0000
#endif
/* a pan that means surround */
#ifndef SND_PAN_SURROUND
#define SND_PAN_SURROUND 0x800000
#endif
/* salPanTab has an entry every 0x400000 of the pan */
#ifndef PAN_TAB_SHIFT
#define PAN_TAB_SHIFT 22
#endif
#ifndef PAN_TAB_FRACTION
#define PAN_TAB_FRACTION 0x3fffff
#endif

/* The runtime's function behind the 16-bit FISTP, as <math.h> declares it: the sources include no system header. */
long lrintf(float x);

/* Mixes the next block of len frames and writes it to dest. voices is the start of salMix0's voice array, which
   salMix1 does not need. */
void __fastcall salMixOutput(SAL_MIX0_VOICE *voices, uint len, void *dest)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        MixVoices(voices, (int)len, dest);
        break;
    case SAL_MIXER_MIX1:
        salMix1MixOutput(len, dest);
        break;
    }
}

/* note: result is not set for a mixer type other than the two, and the return reads it */
#pragma warning(push)
#pragma warning(disable: 4701)
/* Tells whether voice v sounds. */
bool __fastcall salIsActive(byte v)
{
    bool result;

    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        result = salMix0Voice[v].active != 0;
        break;
    case SAL_MIXER_MIX1:
        result = salMix1IsActive(v);
        break;
    }
    return result;
}
#pragma warning(pop)

/* Gives voice v an envelope: the times are in milliseconds, and a sustain level of 0x1000 is the full one. */
void __fastcall salSetADSR(byte v, ADSR_INFO *adsr)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Voice[v].attack = adsr->atime;
        salMix0Voice[v].decay = adsr->dtime;
        salMix0Voice[v].sustain = (float)(adsr->slevel / 4096.0);
        salMix0Voice[v].release = adsr->rtime;
        break;
    case SAL_MIXER_MIX1:
        salMix1SetADSR(v, adsr);
        break;
    }
}

/* Sets how long the release of voice v takes, in milliseconds. */
void __fastcall salSetRelease(byte v, ushort release)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Voice[v].release = release;
        break;
    case SAL_MIXER_MIX1:
        salMix1SetRelease(v, release);
        break;
    }
}

/* Gives voice v the sample newsmp, to play from its offset on: with a loopLength other than 0 it repeats that many
   samples from loop on. With set_defadsr the voice gets the default envelope, too: full level at once and a release
   of 40 milliseconds. The voice does not start by this. */
void __fastcall salInitSamplePlayback(byte v, SAMPLE_INFO *newsmp, byte set_defadsr)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        if (set_defadsr != 0) {
            salMix0Voice[v].attack = 0;
            salMix0Voice[v].decay = 0;
            salMix0Voice[v].sustain = 1.0f;
            salMix0Voice[v].release = SAL_MIX0_DEFAULT_RELEASE;
        }
        salMix0Voice[v].start = (short *)newsmp->addr + newsmp->offset;
        salMix0Voice[v].loop = (short *)newsmp->addr + newsmp->loop;
        salMix0Voice[v].len = (int)(newsmp->length - newsmp->offset);
        salMix0Voice[v].looplen = newsmp->loopLength;
        break;
    case SAL_MIXER_MIX1:
        salMix1InitSamplePlayback(v, newsmp, set_defadsr);
        break;
    }
}

/* Sets the pitch of voice v: the low 16 bits of speed, with 12 bits of fraction, are the samples it moves on a frame.
   salMix0's voices get two at most, salMix1 cuts at four. */
void __fastcall salSetPitch(byte v, uint speed)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        if ((ushort)speed > SAL_MIX0_PITCH_LIMIT) {
            salMix0Voice[v].pitch = SAL_MIX0_PITCH_LIMIT;
        } else {
            salMix0Voice[v].pitch = (ushort)speed;
        }
        break;
    case SAL_MIXER_MIX1:
        salMix1SetPitch(v, speed);
        break;
    }
}

/* Starts voice v with the sample, the pitch, the volumes and the envelope it was given. studio goes to salMix0 alone,
   where it helps to decide whether the voice interpolates (salMix0Start). */
void __fastcall salStart(byte v, byte studio)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Start(&salMix0Voice[v], studio);
        break;
    case SAL_MIXER_MIX1:
        salMix1Start(v);
        break;
    }
}

/* Silences voice v at once. Its last values go into the mixer's de-pop sums, which fade out, so that the cut does not
   click. */
void __fastcall salBreak(byte v)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Break(&salMix0Voice[v]);
        break;
    case SAL_MIXER_MIX1:
        salMix1Break(v);
        break;
    }
}

/* Lets go of the key of voice v: the next block starts its release, and a loop with samples behind it is left for
   them. */
void __fastcall salKeyOff(byte v)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0KeyOff(&salMix0Voice[v]);
        break;
    case SAL_MIXER_MIX1:
        salMix1KeyOff(v);
        break;
    }
}

/* Sends voice v into its release, which fades it out from the level it has. */
void __fastcall salRelease(byte v)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Release(&salMix0Voice[v]);
        break;
    case SAL_MIXER_MIX1:
        salMix1Release(v);
        break;
    }
}

/* Sets the volumes of voice v on the mixer's buses from its volume, its pan, its surround pan (span) and its reverb
   volume, 16.16 numbers as salCalcVolume takes them. salMix0 has no use for span and reverb. */
void __fastcall salSetVolume(byte v, uint vol, uint pan, uint span, uint reverb)
{
    float mix0;
    float mix1;
    float mix2;
    float mix3;
    short vol0;
    short vol1;
    short vol2;
    short vol3;

    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        CalcBus(&salMix0Voice[v].vol[0], &salMix0Voice[v].vol[1], vol, pan);
        break;
    case SAL_MIXER_MIX1:
        salCalcVolume(&mix0, &mix1, &mix2, &mix3, (int)vol, (int)pan, (int)span, (int)reverb);
        /* the first bus of salMix1 takes the side that grows with the pan */
        vol3 = (short)lrintf(mix3 * salVolumeScale);
        vol0 = (short)lrintf(mix1 * salVolumeScale);
        vol2 = (short)lrintf(mix2 * salVolumeScale);
        vol1 = (short)lrintf(mix0 * salVolumeScale);
        salMix1SetVolume(v, vol0, vol1, vol2, vol3);
        break;
    }
}

/* Works out a voice's gains on salMix1's four buses, all from 16.16 numbers. *mix1 grows with the pan and *mix0 falls;
   with SND_PAN_SURROUND both get the gain of the middle, *mix1 with the opposite sign. span moves the voice from these
   two (0) to the surround bus, *mix2 (SND_PAN_MAX). *mix3, the aux bus's gain, comes from reverb alone. A vol or a
   reverb above SND_VOL_MAX counts as SND_VOL_MAX; span and any other pan have to lie between 0 and SND_PAN_MAX. */
void __fastcall salCalcVolume(float *mix0, float *mix1, float *mix2, float *mix3, int vol, int pan, int span,
                              int reverb)
{
    int idx;
    float frac;      /* how far the value lies between two entries of a table */
    float level;     /* the volume's gain, then what span leaves of it, then the reverb's */
    float panLevel;

    if (vol > SND_VOL_MAX) {
        vol = SND_VOL_MAX;
    }
    /* note: at SND_VOL_MAX the entry behind the volume's is the one the original does not have, multiplied by 0 */
    idx = vol >> 16;
    frac = (float)(vol & 0xffff) * (1.0f / 65536.0f);
    level = (1.0f - frac) * salVolumeTab[idx] + frac * salVolumeTab[idx + 1];

    /* 0.7079f: 3 dB down */
    idx = span >> PAN_TAB_SHIFT;
    frac = (float)(span & PAN_TAB_FRACTION) * (1.0f / 4194304.0f);
    panLevel = (1.0f - frac) * salPanTab[idx] + frac * salPanTab[idx + 1];
    *mix2 = level * panLevel * 0.7079f;

    span = SND_PAN_MAX - span;
    idx = span >> PAN_TAB_SHIFT;
    frac = (float)(span & PAN_TAB_FRACTION) * (1.0f / 4194304.0f);
    panLevel = (1.0f - frac) * salPanTab[idx] + frac * salPanTab[idx + 1];
    level *= panLevel;

    if (pan == SND_PAN_SURROUND) {
        *mix0 = level * 0.7079f;
        *mix1 = level * -0.7079f;
    } else {
        idx = pan >> PAN_TAB_SHIFT;
        frac = (float)(pan & PAN_TAB_FRACTION) * (1.0f / 4194304.0f);
        panLevel = (1.0f - frac) * salPanTab[idx] + frac * salPanTab[idx + 1];
        *mix1 = level * panLevel;

        pan = SND_PAN_MAX - pan;
        idx = pan >> PAN_TAB_SHIFT;
        frac = (float)(pan & PAN_TAB_FRACTION) * (1.0f / 4194304.0f);
        panLevel = (1.0f - frac) * salPanTab[idx] + frac * salPanTab[idx + 1];
        *mix0 = level * panLevel;
    }

    if (reverb > SND_VOL_MAX) {
        reverb = SND_VOL_MAX;
    }
    idx = reverb >> 16;
    frac = (float)(reverb & 0xffff) * (1.0f / 65536.0f);
    level = (1.0f - frac) * salVolumeTab[idx] + frac * salVolumeTab[idx + 1];
    *mix3 = level * 0.7079f;
}

/* Silences voice v at once, without what salBreak does against the click. */
void __fastcall salClearActive(byte v)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Voice[v].active = 0;
        break;
    case SAL_MIXER_MIX1:
        salMix1ClearActive(v);
        break;
    }
}

/* The position of voice v in samples: with salMix1 from the start of the sample's data, with salMix0 from the offset
   the voice was given to play from. */
uint __fastcall salGetPos(byte v)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        return ((uint)salMix0Voice[v].pos - (uint)salMix0Voice[v].start) >> 1;
    case SAL_MIXER_MIX1:
        return salMix1GetPos(v);
    }
    return 0;
}

/* Chooses the mixer, always salMix1, and sets it up for voices voices at rate frames a second, all of them silent;
   maxdelay and flags are salInitMixer's. state, the voice array, format, numStudios and frames are for salMix0 alone:
   salInitMixer is given frames, too, but takes outputBlockFrames in its place. The result is 0, or MIX1_NO_MEMORY. */
uchar __fastcall salSetupMixer(SAL_MIX0_VOICE *state, uint voices, uint rate, uchar format, uchar numStudios,
                               uint frames, uint maxdelay, uint flags)
{
    uchar result;
    uint size;

    salMixerType = SAL_MIXER_MIX1;
    result = MIX1_NO_MEMORY;
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        /* note: never taken. Each bus gets one float for each of frames, where salMix0 keeps two for each frame of a
           block */
        size = frames * sizeof(float) * 2;
        mix0BusBlock = malloc(size);
        if (mix0BusBlock != NULL) {
            salMix0Init(state, voices, rate, format, numStudios, mix0BusBlock,
                        mix0BusBlock + size / 2 / sizeof(float));
            result = 0;
        }
        break;
    case SAL_MIXER_MIX1:
        mix0BusBlock = NULL;
        result = salInitMixer(voices, rate, frames, maxdelay, flags);
        break;
    }
    return result;
}

/* Takes the mixer down and frees its buses. */
void __cdecl salExitMixer(void)
{
    switch (salMixerType) {
    case SAL_MIXER_MIX0:
        salMix0Exit();
        break;
    case SAL_MIXER_MIX1:
        salMix1Exit();
        break;
    }
    /* with salMix1 this is NULL */
    if (mix0BusBlock != NULL) {
        free(mix0BusBlock);
    }
}
