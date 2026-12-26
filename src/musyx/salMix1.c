#include "rs3d_decls.h"

/* MusyX's second software mixer, the one salSetupMixer selects. It keeps a record for each voice (salMix1Voice), one
   block of memory cut into the buses it mixes into, and the de-pop sums that fade out the last value of a voice cut
   off. salMixer hands it what the sound library does to a voice (start, pitch, volume, envelope, key off, break) and
   asks it for each block of output, which it mixes in 16-bit numbers or, for most of its types, in floating point. */

/* mixType: what the kernels of the floating-point path do. The 16-bit path has the first type only. */
#ifndef MIX1_TYPE_INTERPOLATE
#define MIX1_TYPE_INTERPOLATE 0          /* four buses, each value interpolated from four samples */
#endif
#ifndef MIX1_TYPE_STEREO_INTERPOLATE
#define MIX1_TYPE_STEREO_INTERPOLATE 1   /* the same for the two main buses alone */
#endif
#ifndef MIX1_TYPE_NO_INTERP
#define MIX1_TYPE_NO_INTERP 2            /* four buses, one sample for each value */
#endif
#ifndef MIX1_TYPE_STEREO_NO_INTERP
#define MIX1_TYPE_STEREO_NO_INTERP 3     /* the same for the two main buses alone */
#endif
#ifndef MIX1_TYPE_MASK
#define MIX1_TYPE_MASK 0x3               /* the bits of the mixer flags that choose the type */
#endif

/* SAL_MIX1_VOICE.phase */
#ifndef MIX1_ENV_ATTACK
#define MIX1_ENV_ATTACK 0
#endif
#ifndef MIX1_ENV_DECAY
#define MIX1_ENV_DECAY 1
#endif
#ifndef MIX1_ENV_SUSTAIN
#define MIX1_ENV_SUSTAIN 2
#endif
#ifndef MIX1_ENV_RELEASE
#define MIX1_ENV_RELEASE 3
#endif

/* an envelope's level at its loudest, with 16 bits of fraction */
#ifndef MIX1_LEVEL_FULL
#define MIX1_LEVEL_FULL 0x10000
#endif
/* the release a voice gets with the default envelope, in milliseconds */
#ifndef MIX1_DEFAULT_RELEASE
#define MIX1_DEFAULT_RELEASE 40
#endif

/* the largest pitch salMix1SetPitch takes, with 12 bits of fraction, and the step a frame it stands for, with 16 */
#ifndef MIX1_PITCH_MAX
#define MIX1_PITCH_MAX 0x4000
#endif
#ifndef MIX1_STEP_MAX
#define MIX1_STEP_MAX 0x40000
#endif

/* the buses in the block of memory in front of the aux buses: two main ones and two surround ones */
#ifndef MIX1_FIXED_BUSES
#define MIX1_FIXED_BUSES 4
#endif
/* the aux buses, used in turn, where the caller asks for a delay */
#ifndef MIX1_MAX_AUX
#define MIX1_MAX_AUX 64
#endif

/* the frames a kernel mixes before it moves the volumes on */
#ifndef MIX1_GROUP
#define MIX1_GROUP 4
#endif
/* the interpolation takes MIX1_TAPS samples; its coefficients are chosen by the top six bits of the fraction */
#ifndef MIX1_TAPS
#define MIX1_TAPS 4
#endif
/* the numbers in mixCoefTab: the six bits reach the first half of them, and the second half is all 0 */
#ifndef MIX1_COEF_COUNT
#define MIX1_COEF_COUNT 512
#endif
#ifndef MIX1_PHASE_SHIFT
#define MIX1_PHASE_SHIFT 26
#endif
/* the samples behind its end that a voice without a loop repeats until its block is full */
#ifndef MIX1_TAIL
#define MIX1_TAIL 8
#endif

/* what is left of the de-pop sums after each block: 0.97, with 16 bits of fraction for the 16-bit path */
#ifndef MIX1_DPOP_DECAY_16
#define MIX1_DPOP_DECAY_16 0xf850
#endif
#ifndef MIX1_DPOP_DECAY
#define MIX1_DPOP_DECAY 0.97f
#endif

/* 32767.0f, the largest value StoreOutputFloat does not cut, as the float's bits */
#ifndef MIX1_LIMIT_BITS
#define MIX1_LIMIT_BITS 0x46fffe00
#endif

/* salInitMixer's result where the buses cannot be allocated */
#ifndef MIX1_NO_MEMORY
#define MIX1_NO_MEMORY 3
#endif

/* a value of a bus, and its bits, whose highest is the sign */
typedef union MIX1_FLOAT_BITS {
    float value;
    int bits;
} MIX1_FLOAT_BITS;

/* The runtime's functions behind FRNDINT and the 16-bit FISTP, as <math.h> declares them: the sources include no
   system header. */
float rintf(float x);
long lrintf(float x);

/* Fills count bytes from dst on with value. */
void __fastcall FillBytes(void *dst, byte value, uint count)
{
    byte *cur = dst;

    for (; count != 0; count--) {
        *cur++ = value;
    }
}

/* Sets the mixer up for voices voices at rate frames a second, all of them silent: chooses the type by the two low
   bits of flags (MIX1_TYPE_...) and the path by the type (the 16-bit one for the first type, else floating point), and
   allocates and clears the buses; the two main ones stay as they are, since each block
   fills them first. With a maxdelay there are MIX1_MAX_AUX aux buses, without one there is one. The result is 0, or
   MIX1_NO_MEMORY, and then no voice is touched. frames is not read: a block has outputBlockFrames frames. */
uchar __fastcall salInitMixer(uint voices, uint rate, uint frames, uint maxdelay, uint flags)
{
    uint delayFrames;
    uint sampleSize;
    uint i;

    frames = outputBlockFrames;
    if (maxdelay != 0) {
        /* note: the count worked out here is overwritten at once */
        delayFrames = (rate * 1000 + maxdelay - 1) / maxdelay;
        mixAuxCount = (byte)((frames + delayFrames - 1) / frames);
        mixAuxCount = MIX1_MAX_AUX;
    } else {
        mixAuxCount = 1;
    }

    mixType = mixTypeTab[flags & MIX1_TYPE_MASK];
    /* the original's 16-bit path is made of MMX instructions, and it asks the processor whether it has them */
    mixFloatMode = mixType != MIX1_TYPE_INTERPOLATE;
    sampleSize = mixFloatMode != 0 ? sizeof(float) : sizeof(short);

    mixBusBlock = malloc(sampleSize * frames * (mixAuxCount + MIX1_FIXED_BUSES));
    if (mixBusBlock == NULL) {
        return MIX1_NO_MEMORY;
    }
    mixRate = rate;
    mixBus0 = mixBusBlock;
    mixBus1 = mixBusBlock + frames * sampleSize;
    mixBusSur[0] = mixBusBlock + frames * sampleSize * 2;
    mixBusSur[1] = mixBusBlock + frames * sampleSize * 3;
    for (i = 0; i < mixAuxCount; i++) {
        mixBusAux[i] = mixBusBlock + (i + MIX1_FIXED_BUSES) * (frames * sampleSize);
        FillBytes(mixBusAux[i], 0, frames * sampleSize);
    }
    mixAuxIndex = 0;
    mix1VoiceCount = voices;
    mixSurIndex = 0;
    FillBytes(mixBusSur[0], 0, frames * sampleSize);
    FillBytes(mixBusSur[1], 0, frames * sampleSize);
    for (i = 0; i < mix1VoiceCount; i++) {
        salMix1Voice[i].active = 0;
    }

    if (mixFloatMode == 0) {
        dpopSum0.i = 0;
        dpopSum1.i = 0;
        dpopSum2.i = 0;
        dpopSum3.i = 0;
    } else {
        dpopSum0.f = 0.0f;
        dpopSum1.f = 0.0f;
        dpopSum2.f = 0.0f;
        dpopSum3.f = 0.0f;
        for (i = 0; i < MIX1_COEF_COUNT; i++) {
            mixInterpCoefsFloat[i] = (float)mixCoefTab[i] * (1.0f / 32768.0f);
        }
    }
    return 0;
}

/* Frees the buses that salInitMixer allocated. */
void __cdecl salMix1Exit(void)
{
    free(mixBusBlock);
}

/* Writes len frames of the 16-bit path's two main buses to dest, two samples a frame, that of mixBus1 first. */
void __fastcall StoreOutput(short *dest, uint len)
{
    short *src1 = mixBus1;
    short *src0 = mixBus0;

    for (; len != 0; len--) {
        *dest++ = *src1++;
        *dest++ = *src0++;
    }
}

/* Writes len frames of the floating-point path's two main buses to dest, two samples a frame, that of mixBus1 first,
   each rounded and cut to 16 bits. len must not be 0. */
void __cdecl StoreOutputFloat(short *dest, uint len)
{
    MIX1_FLOAT_BITS *src1 = mixBus1;
    MIX1_FLOAT_BITS *src0 = mixBus0;
    int size1;   /* the values without their signs, as bits, which compare as the values do */
    int size0;

    do {
        size1 = src1->bits & 0x7fffffff;
        size0 = src0->bits & 0x7fffffff;
        if (size1 > MIX1_LIMIT_BITS) {
            /* note: the sign is that of the other bus's value, so that a cut sample can come out with the wrong one */
            if (src0->bits < 0) {
                *dest = -32768;
            } else {
                *dest = 32767;
            }
        } else {
            *dest = (short)lrintf(src1->value);
        }
        dest++;
        if (size0 > MIX1_LIMIT_BITS) {
            if (src0->bits < 0) {
                *dest = -32768;
            } else {
                *dest = 32767;
            }
        } else {
            *dest = (short)lrintf(src0->value);
        }
        dest++;
        src1++;
        src0++;
        len--;
    } while (len != 0);
}

/* Puts a voice's envelope at the start of its attack, at level 0. */
void __fastcall StartADSR(SAL_MIX1_VOICE *voice)
{
    voice->phase = MIX1_ENV_ATTACK;
    voice->time = 0;
    voice->level = 0;
}

/* Moves the envelope of voice v on by one block, blockMs16 long, and works out the level the block ends at. A phase
   whose time has run out gives way to the next in the same call, and a voice whose key is off goes to the release from
   whatever phase it is in. The result is false once the release has run out, with the level at 0. */
bool __fastcall HandleADSR(byte v)
{
    SAL_MIX1_VOICE *voice = &salMix1Voice[v];
    bool active = true;

    switch (voice->phase) {
    case MIX1_ENV_ATTACK:
        voice->time += blockMs16;
        if (voice->keyon == 0) {
            goto release;
        }
        if (voice->time >> 16 < voice->attack) {
            voice->level = voice->time / voice->attack;
            break;
        }
        voice->phase = MIX1_ENV_DECAY;
        voice->time -= (uint)voice->attack << 16;
        goto decay;

    case MIX1_ENV_DECAY:
        voice->time += blockMs16;
        if (voice->keyon == 0) {
            goto release;
        }
    decay:
        if (voice->time >> 16 < voice->decay) {
            voice->level = InterpolateLevel(voice->time / voice->decay, MIX1_LEVEL_FULL, voice->sustain);
            break;
        }
        voice->phase = MIX1_ENV_SUSTAIN;
        voice->level = voice->sustain;
        goto sustain;

    case MIX1_ENV_SUSTAIN:
    sustain:
        if (voice->keyon != 0) {
            break;
        }
    release:
        voice->phase = MIX1_ENV_RELEASE;
        voice->time = 0;
        voice->startlevel = voice->level;
        goto fade;

    case MIX1_ENV_RELEASE:
        voice->time += blockMs16;
    fade:
        if (voice->time >> 16 < voice->release) {
            voice->level = InterpolateLevel(voice->time / voice->release, voice->startlevel, 0);
        } else {
            voice->level = 0;
            active = false;
        }
        break;
    }
    return active;
}

/* The level that lies frac, with 16 bits of fraction, of the way from from to to. */
int __cdecl InterpolateLevel(int frac, int from, int to)
{
    return (int)(((longlong)(to - from) * (longlong)frac) >> 16) + from;
}

/* Sends voice v into its release at once, from the level it has, its key on or off. */
void __fastcall salMix1Release(byte v)
{
    uint voice = v;

    salMix1Voice[voice].time = 0;
    salMix1Voice[voice].phase = MIX1_ENV_RELEASE;
    salMix1Voice[voice].startlevel = salMix1Voice[voice].level;
}

/* Mixes the next block of len frames and writes it to dest as 16-bit stereo. The buses start with the de-pop sums;
   then each voice that sounds is mixed in, its four volumes moving over the block from those of the last block to its
   volumes times the envelope's level. A voice whose release runs out in this block, or whose sample without a loop
   ends in it, is still mixed and then marked silent. In the end the surround and the aux bus change places with the
   next ones: the surround bus filled here goes into the main buses of the next block. Nothing reads the
   aux buses. */
void __fastcall salMix1MixOutput(uint len, void *dest)
{
    SAL_MIX1_PARA para;
    bool active;
    float deltaScale;
    int vol0, vol1, vol2, vol3;           /* the volumes at the end of the block, with 31 bits of fraction */
    int ramp0, ramp1, ramp2, ramp3;       /* those at its start, moved on by the deltas */
    int delta0, delta1, delta2, delta3;   /* the change a frame */
    uint i;
    uint j;

    blockMs16 = (len << 16) / mixRate * 1000;
    if (mixFloatMode == 0) {
        FillMixBuses(len);
    } else {
        FillMixBusesFloat(len);
    }

    for (i = 0; i < mix1VoiceCount; i++) {
        if (salMix1Voice[i].active != 0) {
            active = true;
            para.len = len;
            para.dest0 = mixBus0;
            para.dest1 = mixBus1;
            para.dest2 = mixBusSur[mixSurIndex];
            para.dest3 = mixBusAux[mixAuxIndex];

            active = HandleADSR((byte)i);
            vol0 = salMix1Voice[i].vol[0] * salMix1Voice[i].level;
            vol1 = salMix1Voice[i].vol[1] * salMix1Voice[i].level;
            vol2 = salMix1Voice[i].vol[2] * salMix1Voice[i].level;
            vol3 = salMix1Voice[i].vol[3] * salMix1Voice[i].level;
            if (salMix1Voice[i].volreset != 0) {
                salMix1Voice[i].lastvol[0] = vol0;
                salMix1Voice[i].lastvol[1] = vol1;
                salMix1Voice[i].lastvol[2] = vol2;
                salMix1Voice[i].lastvol[3] = vol3;
            }

            if (mixFloatMode == 0) {
                ramp0 = salMix1Voice[i].lastvol[0];
                delta0 = (vol0 - ramp0) / (int)len;
                ramp1 = salMix1Voice[i].lastvol[1];
                delta1 = (vol1 - ramp1) / (int)len;
                ramp2 = salMix1Voice[i].lastvol[2];
                delta2 = (vol2 - ramp2) / (int)len;
                ramp3 = salMix1Voice[i].lastvol[3];
                delta3 = (vol3 - ramp3) / (int)len;
                for (j = 0; j < MIX1_GROUP; j++) {
                    para.ramp.i.vol0[j] = ramp0;
                    para.ramp.i.vol1[j] = ramp1;
                    para.vol2[j] = ramp2;
                    para.vol3[j] = ramp3;
                    para.delta0[j] = delta0 << 2;
                    para.delta1[j] = delta1 << 2;
                    para.delta2[j] = delta2 << 2;
                    para.delta3[j] = delta3 << 2;
                    ramp0 += delta0;
                    ramp1 += delta1;
                    ramp2 += delta2;
                    ramp3 += delta3;
                }
            } else {
                deltaScale = 4.0f / ((float)len * 2147483648.0f);
                ramp0 = salMix1Voice[i].lastvol[0];
                para.ramp.f.delta[0] = (float)(vol0 - ramp0) * deltaScale;
                ramp1 = salMix1Voice[i].lastvol[1];
                para.ramp.f.delta[1] = (float)(vol1 - ramp1) * deltaScale;
                ramp2 = salMix1Voice[i].lastvol[2];
                para.ramp.f.delta[2] = (float)(vol2 - ramp2) * deltaScale;
                ramp3 = salMix1Voice[i].lastvol[3];
                para.ramp.f.delta[3] = (float)(vol3 - ramp3) * deltaScale;
                para.ramp.f.vol[0] = (float)ramp0 * (1.0f / 2147483648.0f);
                para.ramp.f.vol[1] = (float)ramp1 * (1.0f / 2147483648.0f);
                para.ramp.f.vol[2] = (float)ramp2 * (1.0f / 2147483648.0f);
                para.ramp.f.vol[3] = (float)ramp3 * (1.0f / 2147483648.0f);
            }
            salMix1Voice[i].lastvol[0] = vol0;
            salMix1Voice[i].lastvol[1] = vol1;
            salMix1Voice[i].lastvol[2] = vol2;
            salMix1Voice[i].lastvol[3] = vol3;

            if (salMix1Voice[i].looplen == 0
                || (salMix1Voice[i].keyon == 0
                    && salMix1Voice[i].end > salMix1Voice[i].loop + salMix1Voice[i].looplen)) {
                /* no loop, or one the key off leaves for the rest of the sample */
                para.wraplimit = salMix1Voice[i].end + MIX1_TAIL;
                para.wrapbase = salMix1Voice[i].end;
                /* note: this takes the step a frame for one sample. With a larger step the voice can pass the end a
                   block before it is found here, with a smaller one it can stop before it gets there */
                if (salMix1Voice[i].pos + len >= salMix1Voice[i].end) {
                    active = false;
                }
            } else {
                para.wraplimit = salMix1Voice[i].loop + salMix1Voice[i].looplen;
                para.wrapbase = salMix1Voice[i].loop;
            }
            para.base = salMix1Voice[i].base;
            para.stepint = salMix1Voice[i].pitch >> 16;
            para.stepfrac = salMix1Voice[i].pitch << 16;
            para.pos = salMix1Voice[i].pos;
            para.frac = salMix1Voice[i].frac;

            if (mixFloatMode == 0) {
                MixVoice16(&para);
                salMix1Voice[i].dpop = para.dpop;
            } else {
                switch (mixType) {
                case MIX1_TYPE_INTERPOLATE:
                    MixVoiceFloat(&para);
                    break;
                case MIX1_TYPE_STEREO_INTERPOLATE:
                    MixVoiceFloatStereo(&para);
                    para.dpop.f.out[2] = para.dpop.f.out[3] = 0.0f;
                    break;
                case MIX1_TYPE_NO_INTERP:
                    MixVoiceFloatNoInterp(&para);
                    break;
                case MIX1_TYPE_STEREO_NO_INTERP:
                    MixVoiceFloatStereoNoInterp(&para);
                    para.dpop.f.out[2] = para.dpop.f.out[3] = 0.0f;
                    break;
                }
                salMix1Voice[i].dpop.f = para.dpop.f;
            }
            salMix1Voice[i].pos = para.pos;
            salMix1Voice[i].frac = para.frac;
            salMix1Voice[i].volreset = 0;
            salMix1Voice[i].active = active;
        }
    }

    if (mixFloatMode == 0) {
        FadeDpopSums();
        StoreOutput(dest, len);
    } else {
        FadeDpopSumsFloat();
        StoreOutputFloat(dest, len);
    }
    mixSurIndex ^= 1;
    mixAuxIndex = (byte)((mixAuxIndex + 1) % mixAuxCount);
}

/* Cuts a value to 16 bits. */
static short Clamp16(int value)
{
    if (value > 32767) {
        return 32767;
    }
    if (value < -32768) {
        return -32768;
    }
    return (short)value;
}

/* Adds a group of samples to a 16-bit bus at dst, each times one of the volumes, moves the volumes on and leaves the
   four products in dpop. The volumes have 31 bits of fraction, of which the upper 16 bits of the number count. The
   result is where the next group goes. */
static short *MixGroup16(short *dst, short *dpop, int *vol, const int *delta, const short *samples)
{
    int gains[MIX1_GROUP];
    uint i;

    /* note: the third and the fourth sample get the second and the third volume: the original loads the second pair
       of volumes from 4 bytes behind the first, not 8. The last volume is not used and does not move */
    gains[0] = vol[0] >> 16;
    gains[1] = vol[1] >> 16;
    gains[2] = vol[1] >> 16;
    gains[3] = vol[2] >> 16;
    for (i = 0; i < MIX1_GROUP - 1; i++) {
        vol[i] += delta[i];
    }

    for (i = 0; i < MIX1_GROUP; i++) {
        dpop[i] = Clamp16((samples[i] * gains[i]) >> 15);
    }
    for (i = 0; i < MIX1_GROUP; i++) {
        dst[i] = Clamp16(dst[i] + dpop[i]);
    }
    return dst + MIX1_GROUP;
}

/* The 16-bit path's kernel, which the original wrote in MMX: mixes para->len frames of a voice, rounded down to whole
   groups of four, of which there must be one, into the four buses. Each value is interpolated from the four samples
   at the voice's position, which goes back to wrapbase, with what it is beyond, where it reaches wraplimit. para comes
   back with the position, the buses' pointers and the volumes moved on, and the last group's products in dpop. */
void __cdecl MixVoice16(SAL_MIX1_PARA *para)
{
    uint frac = para->frac;
    uint pos = para->pos;
    uint groups = para->len >> 2;
    short samples[MIX1_GROUP];
    short *src;
    short *coef;
    short half0;   /* what the first two samples give, */
    short half1;   /* and the other two */
    uint nextFrac;
    int overshoot;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            src = para->base + pos;
            coef = &mixCoefTab[(frac >> MIX1_PHASE_SHIFT) * MIX1_TAPS];
            half0 = Clamp16((src[0] * coef[0] + src[1] * coef[1]) >> 15);
            half1 = Clamp16((src[2] * coef[2] + src[3] * coef[3]) >> 15);
            samples[i] = Clamp16(half0 + half1);

            nextFrac = frac + para->stepfrac;
            pos += para->stepint + (nextFrac < frac);   /* the fraction's carry */
            frac = nextFrac;
            overshoot = pos - para->wraplimit;
            if (overshoot >= 0) {
                pos = overshoot + para->wrapbase;
            }
        }

        para->dest0 = MixGroup16(para->dest0, para->dpop.i.out0, para->ramp.i.vol0, para->delta0, samples);
        para->dest1 = MixGroup16(para->dest1, para->dpop.i.out1, para->ramp.i.vol1, para->delta1, samples);
        para->dest2 = MixGroup16(para->dest2, para->dpop.i.out2, para->vol2, para->delta2, samples);
        para->dest3 = MixGroup16(para->dest3, para->dpop.i.out3, para->vol3, para->delta3, samples);
        groups--;
    } while (groups != 0);
    para->frac = frac;
    para->pos = pos;
}

/* Starts a block of the 16-bit path, len frames rounded down to whole groups of four, of which there must be one:
   fills the four buses with the de-pop sums, cut to 16 bits, and mixes the surround bus of the last block into the
   two main ones, taken from mixBus0 and added to mixBus1. */
void __cdecl FillMixBuses(uint len)
{
    short *dst3 = mixBusAux[mixAuxIndex];
    short *dst2 = mixBusSur[mixSurIndex];
    short *src = mixBusSur[mixSurIndex ^ 1];
    short dpop0 = Clamp16(dpopSum0.i);
    short dpop1 = Clamp16(dpopSum1.i);
    short dpop2 = Clamp16(dpopSum2.i);
    short dpop3 = Clamp16(dpopSum3.i);
    uint groups = len >> 2;
    short *dst0 = mixBus0;
    short *dst1 = mixBus1;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            *dst0++ = Clamp16(dpop0 - *src);
            *dst1++ = Clamp16(dpop1 + *src);
            *dst2++ = dpop2;
            *dst3++ = dpop3;
            src++;
        }
        groups--;
    } while (groups != 0);
}

/* Starts a block of len frames of the floating-point path: fills the four buses with the de-pop sums and mixes the
   surround bus of the last block into the two main ones, taken from mixBus0 and added to mixBus1. */
void __cdecl FillMixBusesFloat(uint len)
{
    float *dst0 = mixBus0;
    float *dst1 = mixBus1;
    float *dst3 = mixBusAux[mixAuxIndex];
    float *dst2 = mixBusSur[mixSurIndex];
    float *src = mixBusSur[mixSurIndex ^ 1];
    float dpop0 = dpopSum0.f;
    float dpop1 = dpopSum1.f;
    float dpop2 = dpopSum2.f;
    float dpop3 = dpopSum3.f;
    float surround;
    uint i;

    for (i = 0; i < len; i++) {
        surround = *src;
        *dst0 = dpop0 - surround;
        dst0++;
        src++;
        *dst1 = dpop1 + surround;
        dst1++;
        *dst2 = dpop2;
        dst2++;
        *dst3 = dpop3;
        dst3++;
    }
}

/* Lets the 16-bit path's de-pop sums fade by a block: 0.97 of each stays, rounded down, so that a sum below zero stops
   at -33 or above and does not get to 0. */
void __cdecl FadeDpopSums(void)
{
    dpopSum0.i = (int)(((longlong)dpopSum0.i * MIX1_DPOP_DECAY_16) >> 16);
    dpopSum1.i = (int)(((longlong)dpopSum1.i * MIX1_DPOP_DECAY_16) >> 16);
    dpopSum2.i = (int)(((longlong)dpopSum2.i * MIX1_DPOP_DECAY_16) >> 16);
    dpopSum3.i = (int)(((longlong)dpopSum3.i * MIX1_DPOP_DECAY_16) >> 16);
}

/* Lets the floating-point path's de-pop sums fade by a block: 0.97 of each stays, rounded to the nearest whole
   number, so that one of 16 or less on either side of 0 stays where it is once it is whole. */
void __cdecl FadeDpopSumsFloat(void)
{
    dpopSum3.f = rintf(dpopSum3.f * MIX1_DPOP_DECAY);
    dpopSum2.f = rintf(dpopSum2.f * MIX1_DPOP_DECAY);
    dpopSum1.f = rintf(dpopSum1.f * MIX1_DPOP_DECAY);
    dpopSum0.f = rintf(dpopSum0.f * MIX1_DPOP_DECAY);
}

/* Tells whether voice v sounds: from salMix1Start on, until its release or its sample has run out or it is stopped. */
bool __fastcall salMix1IsActive(byte v)
{
    return salMix1Voice[v].active;
}

/* Gives voice v the sample newsmp, to play from its offset on: with a loopLength other than 0 it repeats that many
   samples from loop on. With set_defadsr the voice gets the default envelope, too: full level at once and a release
   of MIX1_DEFAULT_RELEASE milliseconds. The voice does not start by this. */
void __fastcall salMix1InitSamplePlayback(byte v, SAMPLE_INFO *newsmp, byte set_defadsr)
{
    if (set_defadsr != 0) {
        salMix1Voice[v].attack = 0;
        salMix1Voice[v].decay = 0;
        salMix1Voice[v].sustain = MIX1_LEVEL_FULL;
        salMix1Voice[v].release = MIX1_DEFAULT_RELEASE;
    }
    salMix1Voice[v].base = newsmp->addr;
    salMix1Voice[v].pos = newsmp->offset;
    salMix1Voice[v].frac = 0;
    salMix1Voice[v].loop = newsmp->loop;
    salMix1Voice[v].end = newsmp->length;
    salMix1Voice[v].looplen = newsmp->loopLength;
}

/* Sets the pitch of voice v: the low 16 bits of speed, with 12 bits of fraction, are the samples it moves on a frame,
   four at most. */
void __fastcall salMix1SetPitch(byte v, uint speed)
{
    if ((ushort)speed > MIX1_PITCH_MAX) {
        salMix1Voice[v].pitch = MIX1_STEP_MAX;
    } else {
        salMix1Voice[v].pitch = (ushort)speed << 4;
    }
}

/* Starts voice v with the sample, the pitch, the volumes and the envelope it was given: its key is on, the envelope at
   its start, and its first block does not ramp from the volumes the record held before. */
void __fastcall salMix1Start(byte v)
{
    salMix1Voice[v].keyon = 1;
    StartADSR(&salMix1Voice[v]);
    salMix1Voice[v].volreset = 1;
    salMix1Voice[v].active = 1;
    FillBytes(&salMix1Voice[v].dpop, 0, sizeof(salMix1Voice[v].dpop));
}

/* Silences voice v at once. The last value it gave each bus goes into the de-pop sums, which fade from block to block,
   so that the cut does not click. A voice that is silent already adds its values, too. */
void __fastcall salMix1Break(byte v)
{
    if (mixFloatMode == 0) {
        AddDpop(&dpopSum0.i, salMix1Voice[v].dpop.i.out0[MIX1_GROUP - 1]);
        AddDpop(&dpopSum1.i, salMix1Voice[v].dpop.i.out1[MIX1_GROUP - 1]);
        AddDpop(&dpopSum2.i, salMix1Voice[v].dpop.i.out2[MIX1_GROUP - 1]);
        AddDpop(&dpopSum3.i, salMix1Voice[v].dpop.i.out3[MIX1_GROUP - 1]);
    } else {
        dpopSum0.f += salMix1Voice[v].dpop.f.out[0];
        dpopSum1.f += salMix1Voice[v].dpop.f.out[1];
        dpopSum2.f += salMix1Voice[v].dpop.f.out[2];
        dpopSum3.f += salMix1Voice[v].dpop.f.out[3];
    }
    salMix1Voice[v].active = 0;
}

/* Adds delta to a de-pop sum, which stays at the largest or the smallest int where it would pass it. */
void __fastcall AddDpop(int *sum, short delta)
{
    if (delta < 0) {
        if (*sum < 0) {
            *sum += delta;
            if (*sum > 0) {
                *sum = 0x80000000;
            }
        } else {
            *sum += delta;
        }
    } else {
        if (*sum > 0) {
            *sum += delta;
            if (*sum < 0) {
                *sum = 0x7fffffff;
            }
        } else {
            *sum += delta;
        }
    }
}

/* Silences voice v at once, without what salMix1Break does against the click. */
void __fastcall salMix1ClearActive(byte v)
{
    salMix1Voice[v].active = 0;
}

/* Sets the volumes of voice v on the four buses: mixBus0, mixBus1, the surround and the aux bus. The next block moves
   to them from those of the last. */
void __fastcall salMix1SetVolume(byte v, short vol0, short vol1, short vol2, short vol3)
{
    salMix1Voice[v].vol[0] = vol0;
    salMix1Voice[v].vol[1] = vol1;
    salMix1Voice[v].vol[2] = vol2;
    salMix1Voice[v].vol[3] = vol3;
}

/* Gives voice v an envelope: the times are in milliseconds, and a sustain level of 0x1000 is the full one. */
void __fastcall salMix1SetADSR(byte v, ADSR_INFO *adsr)
{
    salMix1Voice[v].attack = adsr->atime;
    salMix1Voice[v].decay = adsr->dtime;
    salMix1Voice[v].sustain = adsr->slevel << 4;
    salMix1Voice[v].release = adsr->rtime;
}

/* Sets how long the release of voice v takes, in milliseconds. */
void __fastcall salMix1SetRelease(byte v, ushort release)
{
    salMix1Voice[v].release = release;
}

/* Lets go of the key of voice v: the next block sends it into its release, and a loop with samples behind it is left
   for them. */
void __fastcall salMix1KeyOff(byte v)
{
    salMix1Voice[v].keyon = 0;
}

/* The position of voice v, in samples from the start of the sample's data, as the last block left it. */
uint __fastcall salMix1GetPos(byte v)
{
    return salMix1Voice[v].pos;
}

/* The floating-point path's kernel for MIX1_TYPE_INTERPOLATE: mixes para->len frames of a voice, rounded down to whole
   groups of four, of which there must be one, into the four buses. Each value is interpolated from the four samples
   at the voice's position, which goes back to wrapbase, with what it is beyond, where it reaches wraplimit. The
   volumes move on after each group. para comes back with the position and the buses' pointers moved on, the volumes as
   they were, and the last frame's values in dpop. */
void __cdecl MixVoiceFloat(SAL_MIX1_PARA *para)
{
    uint frac = para->frac;
    uint pos = para->pos;
    float vol3 = para->ramp.f.vol[3];
    float vol2 = para->ramp.f.vol[2];
    float vol1 = para->ramp.f.vol[1];
    float vol0 = para->ramp.f.vol[0];
    uint groups = para->len >> 2;
    short *src;
    float *coef;
    float *dstA;   /* mixBus0, then mixBus1 */
    float *dstB;   /* the surround bus, then the aux bus */
    float sample;
    uint nextFrac;
    int overshoot;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            src = para->base + pos;
            coef = &mixInterpCoefsFloat[(frac >> MIX1_PHASE_SHIFT) * MIX1_TAPS];
            sample = (float)src[2] * coef[2] + (float)src[3] * coef[3] + (float)src[0] * coef[0]
                     + (float)src[1] * coef[1];

            nextFrac = frac + para->stepfrac;
            pos += para->stepint + (nextFrac < frac);   /* the fraction's carry */
            frac = nextFrac;
            overshoot = pos - para->wraplimit;
            if (overshoot >= 0) {
                pos = overshoot + para->wrapbase;
            }

            dstA = para->dest0;
            dstB = para->dest2;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[0] = sample * vol0;
                para->dpop.f.out[2] = sample * vol2;
            }
            *dstA += sample * vol0;
            *dstB += sample * vol2;
            para->dest0 = dstA + 1;
            para->dest2 = dstB + 1;

            dstA = para->dest1;
            dstB = para->dest3;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[1] = sample * vol1;
                para->dpop.f.out[3] = sample * vol3;
            }
            *dstA += sample * vol1;
            *dstB += sample * vol3;
            para->dest1 = dstA + 1;
            para->dest3 = dstB + 1;
        }
        vol0 += para->ramp.f.delta[0];
        vol1 += para->ramp.f.delta[1];
        vol2 += para->ramp.f.delta[2];
        vol3 += para->ramp.f.delta[3];
        groups--;
    } while (groups != 0);
    para->frac = frac;
    para->pos = pos;
}

/* The kernel for MIX1_TYPE_NO_INTERP: MixVoiceFloat without the interpolation. Each value is the second of the four
   samples at the voice's position. */
void __cdecl MixVoiceFloatNoInterp(SAL_MIX1_PARA *para)
{
    uint frac = para->frac;
    uint pos = para->pos;
    float vol3 = para->ramp.f.vol[3];
    float vol2 = para->ramp.f.vol[2];
    float vol1 = para->ramp.f.vol[1];
    float vol0 = para->ramp.f.vol[0];
    uint groups = para->len >> 2;
    float *dstA;   /* mixBus0, then mixBus1 */
    float *dstB;   /* the surround bus, then the aux bus */
    float sample;
    uint nextFrac;
    int overshoot;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            sample = (float)para->base[pos + 1];

            nextFrac = frac + para->stepfrac;
            pos += para->stepint + (nextFrac < frac);   /* the fraction's carry */
            frac = nextFrac;
            overshoot = pos - para->wraplimit;
            if (overshoot >= 0) {
                pos = overshoot + para->wrapbase;
            }

            dstA = para->dest0;
            dstB = para->dest2;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[0] = sample * vol0;
                para->dpop.f.out[2] = sample * vol2;
            }
            *dstA += sample * vol0;
            *dstB += sample * vol2;
            para->dest0 = dstA + 1;
            para->dest2 = dstB + 1;

            dstA = para->dest1;
            dstB = para->dest3;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[1] = sample * vol1;
                para->dpop.f.out[3] = sample * vol3;
            }
            *dstA += sample * vol1;
            *dstB += sample * vol3;
            para->dest1 = dstA + 1;
            para->dest3 = dstB + 1;
        }
        vol0 += para->ramp.f.delta[0];
        vol1 += para->ramp.f.delta[1];
        vol2 += para->ramp.f.delta[2];
        vol3 += para->ramp.f.delta[3];
        groups--;
    } while (groups != 0);
    para->frac = frac;
    para->pos = pos;
}

/* The kernel for MIX1_TYPE_STEREO_NO_INTERP: MixVoiceFloatNoInterp for the two main buses alone. The other two buses
   and the last two values of dpop stay as they are. */
void __cdecl MixVoiceFloatStereoNoInterp(SAL_MIX1_PARA *para)
{
    uint frac = para->frac;
    uint pos = para->pos;
    float vol1 = para->ramp.f.vol[1];
    float vol0 = para->ramp.f.vol[0];
    uint groups = para->len >> 2;
    float *dst0;
    float *dst1;
    float sample;
    uint nextFrac;
    int overshoot;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            sample = (float)para->base[pos + 1];

            nextFrac = frac + para->stepfrac;
            pos += para->stepint + (nextFrac < frac);   /* the fraction's carry */
            frac = nextFrac;
            overshoot = pos - para->wraplimit;
            if (overshoot >= 0) {
                pos = overshoot + para->wrapbase;
            }

            dst0 = para->dest0;
            dst1 = para->dest1;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[0] = sample * vol0;
                para->dpop.f.out[1] = sample * vol1;
            }
            *dst0 += sample * vol0;
            *dst1 += sample * vol1;
            para->dest0 = dst0 + 1;
            para->dest1 = dst1 + 1;
        }
        vol0 += para->ramp.f.delta[0];
        vol1 += para->ramp.f.delta[1];
        groups--;
    } while (groups != 0);
    para->frac = frac;
    para->pos = pos;
}

/* The kernel for MIX1_TYPE_STEREO_INTERPOLATE: MixVoiceFloat for the two main buses alone. The other two buses and the
   last two values of dpop stay as they are. */
void __cdecl MixVoiceFloatStereo(SAL_MIX1_PARA *para)
{
    uint frac = para->frac;
    uint pos = para->pos;
    float vol1 = para->ramp.f.vol[1];
    float vol0 = para->ramp.f.vol[0];
    uint groups = para->len >> 2;
    short *src;
    float *coef;
    float *dst0;
    float *dst1;
    float sample;
    uint nextFrac;
    int overshoot;
    uint i;

    do {
        for (i = 0; i < MIX1_GROUP; i++) {
            src = para->base + pos;
            coef = &mixInterpCoefsFloat[(frac >> MIX1_PHASE_SHIFT) * MIX1_TAPS];
            sample = (float)src[2] * coef[2] + (float)src[3] * coef[3] + (float)src[0] * coef[0]
                     + (float)src[1] * coef[1];

            nextFrac = frac + para->stepfrac;
            pos += para->stepint + (nextFrac < frac);   /* the fraction's carry */
            frac = nextFrac;
            overshoot = pos - para->wraplimit;
            if (overshoot >= 0) {
                pos = overshoot + para->wrapbase;
            }

            dst0 = para->dest0;
            dst1 = para->dest1;
            if (i == MIX1_GROUP - 1) {
                para->dpop.f.out[0] = sample * vol0;
                para->dpop.f.out[1] = sample * vol1;
            }
            *dst0 += sample * vol0;
            *dst1 += sample * vol1;
            para->dest0 = dst0 + 1;
            para->dest1 = dst1 + 1;
        }
        vol0 += para->ramp.f.delta[0];
        vol1 += para->ramp.f.delta[1];
        groups--;
    } while (groups != 0);
    para->frac = frac;
    para->pos = pos;
}
