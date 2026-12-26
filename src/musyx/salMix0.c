#include "rs3d_decls.h"

/* salMix0: MusyX's first software mixer, the floating-point back end that salMixer reaches as mixer type 0.
   salMix0Init gives it the output format, the voice count and two buses of float pairs, the salMix0 functions
   start, release and break single voices, and MixVoices mixes one block: every voice's envelope, its samples into
   its bus, the de-pop sums, the reverb of the aux bus and the conversion to the output's format.
   salSetupMixer always picks mixer type 1: once it has run, this program calls only salCalcPitch. */

/* the bits of SAL_MIX0_VOICE.flags */
#ifndef MIX0_VOICE_INTERPOLATE
#define MIX0_VOICE_INTERPOLATE 0x1   /* interpolates between two samples, else takes the one before the place */
#endif
#ifndef MIX0_VOICE_MAIN_BUS
#define MIX0_VOICE_MAIN_BUS 0x2      /* goes to the main bus, else to the aux bus */
#endif

/* SAL_MIX0_VOICE.phase */
#ifndef MIX0_ENV_ATTACK
#define MIX0_ENV_ATTACK 0
#endif
#ifndef MIX0_ENV_DECAY
#define MIX0_ENV_DECAY 1
#endif
#ifndef MIX0_ENV_SUSTAIN
#define MIX0_ENV_SUSTAIN 2
#endif
#ifndef MIX0_ENV_RELEASE
#define MIX0_ENV_RELEASE 3
#endif

/* SAL_MIX0_VOICE.tail once the samples behind the loop are being played: the voice ends with them */
#ifndef MIX0_TAIL_PLAYING
#define MIX0_TAIL_PLAYING (-1)
#endif
/* fewer samples than this behind the loop are not played */
#ifndef MIX0_MIN_TAIL
#define MIX0_MIN_TAIL 10
#endif

/* mixFormat: the swap bit apart, one of the two 8-bit formats; any other value is 16-bit stereo */
#ifndef MIX0_FORMAT_SWAP
#define MIX0_FORMAT_SWAP 0x2         /* stereo with the two channels in the other order */
#endif
#ifndef MIX0_FORMAT_8BIT_MONO
#define MIX0_FORMAT_8BIT_MONO 0x8
#endif
#ifndef MIX0_FORMAT_8BIT_STEREO
#define MIX0_FORMAT_8BIT_STEREO 0x9
#endif

/* auxBusActive's bit: the aux bus is in use */
#ifndef MIX0_AUX_BUS_ON
#define MIX0_AUX_BUS_ON 0x1
#endif

/* the entries salMix0Init marks silent, whatever the voice count */
#ifndef SYNTH_MAX_VOICES
#define SYNTH_MAX_VOICES 64
#endif

/* a pitch: samples a frame, with 12 bits of fraction */
#ifndef MIX0_PITCH_ONE
#define MIX0_PITCH_ONE 0x1000
#endif
#ifndef MIX0_PITCH_MAX
#define MIX0_PITCH_MAX 0x4000
#endif
#ifndef MIX0_PITCH_SCALE
#define MIX0_PITCH_SCALE (1.0f / 4096.0f)
#endif

/* what is left of the de-pop sums after each pass over a bus */
#ifndef MIX0_DPOP_DECAY
#define MIX0_DPOP_DECAY 0.98f
#endif

/* 1.5 * 2^23: a float with this added has its value as a rounded whole number in its low bits */
#ifndef MIX0_ROUND_BIAS
#define MIX0_ROUND_BIAS 12582912.0f
#endif
#ifndef MIX0_ROUND_BIAS_BITS
#define MIX0_ROUND_BIAS_BITS 0x4b400000   /* the bias itself, as the float's bits */
#endif

/* The runtime's functions behind FRNDINT and the 64-bit FISTP, as <math.h> declares them, and the compilers' intrinsic
   for RDTSC, as <intrin.h> does: the sources include no system header. */
float rintf(float x);
long long llrintf(float x);
unsigned long long __rdtsc(void);

/* Mixes the next block of frames frames and writes it to out in the format salMix0Init was given. voices is the
   start of the voice array, of which mixVoiceCount entries are looked at (at least one). The first voice of a bus
   overwrites it and the others add to it; a bus no voice reached is cleared, the aux bus only while it is on. A voice
   whose release runs out in this block is still mixed into it. */
void __cdecl MixVoices(SAL_MIX0_VOICE *voices, int frames, void *out)
{
    SAL_MIX0_VOICE *voice = voices;
    uint voicesLeft;
    uint format;
    bool auxMixed;
    bool mainMixed;

    blockMs = (float)(frames * 1000) / (float)(int)mixRate;
    mainMixed = false;
    auxMixed = false;
    voicesLeft = mixVoiceCount;
    do {
        if (voice->active == 1) {
            voice = HandleEnvelope(voice, frames);
            if ((voice->flags & MIX0_VOICE_MAIN_BUS) == 0) {
                if (auxMixed) {
                    voice = MixVoiceAdd(voice, frames, auxBusBuffer);
                } else {
                    auxMixed = true;
                    voice = MixVoiceStore(voice, frames, auxBusBuffer);
                }
            } else {
                if (mainMixed) {
                    voice = MixVoiceAdd(voice, frames, mainBusBuffer);
                } else {
                    mainMixed = true;
                    voice = MixVoiceStore(voice, frames, mainBusBuffer);
                }
            }
        }
        voice++;
        voicesLeft--;
    } while (voicesLeft != 0);

    if ((auxBusActive & MIX0_AUX_BUS_ON) != 0 && !auxMixed) {
        memset(auxBusBuffer, 0, (uint)(frames * 2) * sizeof(float));
    }
    if (!mainMixed) {
        memset(mainBusBuffer, 0, (uint)(frames * 2) * sizeof(float));
    }

    if ((auxBusActive & MIX0_AUX_BUS_ON) != 0) {
        AddDpopSums(auxBusBuffer, frames);
    }
    AddDpopSums(mainBusBuffer, frames);
    if ((auxBusActive & MIX0_AUX_BUS_ON) != 0) {
        HandleReverb(auxBusBuffer, frames);
    }

    format = mixFormat & 0xff & ~MIX0_FORMAT_SWAP;
    if (format == MIX0_FORMAT_8BIT_MONO) {
        if ((auxBusActive & MIX0_AUX_BUS_ON) != 0) {
            StoreOutput8MonoAux(auxBusBuffer, mainBusBuffer, out, frames);
        } else {
            StoreOutput8Mono(mainBusBuffer, out, frames);
        }
    } else if (format == MIX0_FORMAT_8BIT_STEREO) {
        if ((auxBusActive & MIX0_AUX_BUS_ON) != 0) {
            StoreOutput8StereoAux(auxBusBuffer, mainBusBuffer, out, frames);
        } else {
            StoreOutput8Stereo(mainBusBuffer, out, frames);
        }
    } else {
        if ((auxBusActive & MIX0_AUX_BUS_ON) != 0) {
            StoreOutput16StereoAux(auxBusBuffer, mainBusBuffer, out, frames);
        } else {
            StoreOutput16Stereo(mainBusBuffer, out, frames);
        }
    }
}

/* Starts a voice's envelope: the key is on, and the level climbs from 0 to 1 over the attack time (in ms; 0 is taken
   as 1). step is the level's change a frame. */
void __cdecl StartEnvelope(SAL_MIX0_VOICE *voice)
{
    float attackMs;

    voice->keyon = 1;
    voice->phase = MIX0_ENV_ATTACK;
    voice->startlevel = 0.0f;
    voice->level = 0.0f;
    if (voice->attack == 0) {
        attackMs = 1.0f;
    } else {
        attackMs = (float)(short)voice->attack;
    }
    voice->time = attackMs;
    voice->step = 1000.0f / ((float)(int)mixRate * attackMs);
}

/* Moves a voice's envelope on by one block of frames frames, blockMs long, and returns the voice. The key off starts
   the release from whatever phase the voice is in; else the phase changes when its time has run out: attack to decay,
   decay to sustain, and the end of the release clears active. Then startlevel is the level the block starts at,
   level the one it ends at, and step the change a frame between them, cut where it would pass 1, the sustain level or
   0. */
SAL_MIX0_VOICE * __cdecl HandleEnvelope(SAL_MIX0_VOICE *voice, int frames)
{
    float phaseMs;

    if (voice->keyon == 0 && voice->phase != MIX0_ENV_RELEASE) {
        voice->phase = MIX0_ENV_RELEASE;
        if (voice->release == 0) {
            phaseMs = 1.0f;
        } else {
            phaseMs = (float)(short)voice->release;
        }
        voice->time = phaseMs;
        voice->step = (0.0f - voice->level) / (phaseMs * (float)(int)mixRate / 1000.0f);
    } else if (voice->phase != MIX0_ENV_SUSTAIN) {
        voice->time -= blockMs;
        if (voice->time <= 0.0f) {
            if (voice->phase == MIX0_ENV_ATTACK) {
                voice->phase = MIX0_ENV_DECAY;
                voice->level = 1.0f;
                if (voice->decay == 0) {
                    phaseMs = 1.0f;
                } else {
                    phaseMs = (float)(short)voice->decay;
                }
                voice->time = phaseMs;
                voice->step = (voice->sustain - 1.0f) / (phaseMs * (float)(int)mixRate / 1000.0f);
            } else if (voice->phase == MIX0_ENV_DECAY) {
                voice->phase = MIX0_ENV_SUSTAIN;
                voice->startlevel = voice->sustain;
                voice->level = voice->sustain;
                voice->step = 0.0f;
            } else {
                voice->active = 0;
            }
        }
    }

    voice->startlevel = voice->level;
    if (voice->phase == MIX0_ENV_ATTACK) {
        voice->level = voice->step * (float)frames + voice->startlevel;
        if (voice->level > 1.0f) {
            voice->level = 1.0f;
            voice->step = (1.0f - voice->startlevel) / (float)frames;
        }
    } else if (voice->phase == MIX0_ENV_DECAY) {
        voice->level = voice->step * (float)frames + voice->startlevel;
        if (voice->step < 0.0f ? voice->sustain > voice->level : voice->sustain < voice->level) {
            voice->level = voice->sustain;
            voice->step = (voice->sustain - voice->startlevel) / (float)frames;
        }
    } else if (voice->phase == MIX0_ENV_RELEASE) {
        voice->level = voice->step * (float)frames + voice->startlevel;
        if (voice->level < 0.0f) {
            voice->level = 0.0f;
            voice->step = (0.0f - voice->startlevel) / (float)frames;
        }
    }
    return voice;
}

/* Releases a voice: the next block starts its release, anew where one runs already, and fades it out from the level
   it has. */
void __cdecl salMix0Release(SAL_MIX0_VOICE *svoice)
{
    svoice->phase = MIX0_ENV_SUSTAIN;
    svoice->keyon = 0;
}

/* Sends a voice to the main bus, until its next start picks the bus again. Nothing calls it. */
void __cdecl SetVoiceMainBus(SAL_MIX0_VOICE *voice)
{
    voice->flags |= MIX0_VOICE_MAIN_BUS;
}

/* Sets the mixer up: voices is the voice array, of SYNTH_MAX_VOICES entries, all marked silent, and voiceCount how
   many of them MixVoices looks at; rate is the output's frames a second, and format picks its form as the
   MIX0_FORMAT constants say. The buses have to hold two floats for each frame of a block; salExitMixer frees them. A
   voice interpolates only where numStudios and the studio it is started with are both odd (salMix0Start). */
void __cdecl salMix0Init(SAL_MIX0_VOICE *voices, uint voiceCount, uint rate, uint format, uchar numStudios,
                         float *auxBus, float *mainBus)
{
    int left;

    mixRate = rate;
    mixFormat = format;
    mixNumStudios = numStudios;
    auxBusBuffer = auxBus;
    mainBusBuffer = mainBus;
    mixVoiceCount = voiceCount;
    left = SYNTH_MAX_VOICES;
    do {
        voices->active = 0;
        voices++;
        left--;
    } while (left != 0);
    mixDpopSum0 = 0.0f;
    mixDpopSum1 = 0.0f;
}

/* Takes the mixer down, for which there is nothing to do: salExitMixer frees the buses. */
void __cdecl salMix0Exit(void)
{
}

/* Starts a voice from the beginning of the sample that start, len, loop and looplen describe, with a new envelope.
   It goes to the main bus unless the aux bus is on. A looped sample first plays up to its loop's end (remain); the
   samples behind it (tail) play after the key off, unless there are fewer than MIX0_MIN_TAIL. */
void __cdecl salMix0Start(SAL_MIX0_VOICE *svoice, byte studio)
{
    byte flags;
    uint remain;
    uint tail;

    /* note: the studio does not choose the bus: with the count of studios it says whether the voice interpolates */
    flags = studio & mixNumStudios & MIX0_VOICE_INTERPOLATE;
    if ((auxBusActive & MIX0_AUX_BUS_ON) == 0) {
        flags |= MIX0_VOICE_MAIN_BUS;
    }
    svoice->flags = flags;
    svoice->pos = svoice->start;
    if (svoice->looplen != 0) {
        remain = svoice->looplen + (((uint)svoice->loop - (uint)svoice->start) >> 1);
        svoice->remain = (int)remain;
        tail = (uint)svoice->len - remain;
        if (tail < MIX0_MIN_TAIL) {
            tail = 0;
        }
        svoice->tail = (int)tail;
    } else {
        svoice->tail = 0;
        svoice->remain = svoice->len;
    }
    svoice->frac = 0;
    svoice->interp = 0.0f;
    svoice->dpop[0] = 0.0f;
    svoice->dpop[1] = 0.0f;
    svoice->active = 1;
    StartEnvelope(svoice);
}

/* Silences a voice at once. Its last pair of values goes into the de-pop sums, from which AddDpopSums fades it out,
   so that the cut does not click. A voice that is silent already has the pair it kept added once more. */
void __cdecl salMix0Break(SAL_MIX0_VOICE *svoice)
{
    svoice->active = 0;
    mixDpopSum0 += svoice->dpop[0];
    mixDpopSum1 += svoice->dpop[1];
}

/* Takes a voice's key off: the next block starts its release, unless that runs already, and at the loop's end a looped
   sample with a tail goes on into it. */
void __cdecl salMix0KeyOff(SAL_MIX0_VOICE *svoice)
{
    svoice->keyon = 0;
}

/* Returns the pitch that plays a sample of frq samples a second at the mixer's rate, rounded to the nearest;
   MIX0_PITCH_ONE is one sample a frame, and MIX0_PITCH_MAX, four, the most it gives. */
uint __cdecl salCalcPitch(uint frq)
{
    uint pitch;

    /* the quotient has one bit more than the pitch, for the rounding */
    /* note: the original divides with DIV, which faults where the quotient passes 32 bits, from a frq of 2^19 times
       the rate on; here its upper bits are lost */
    pitch = ((uint)(((ulonglong)frq << 13) / mixRate) + 1) >> 1;
    if (pitch > MIX0_PITCH_MAX) {
        pitch = MIX0_PITCH_MAX;
    }
    return pitch;
}

/* Mixes frames frames of a voice into a bus, overwriting it, and returns the voice. The level starts at startlevel and
   changes by step a frame. Past the end of its loop a voice goes on at the loop's start, or, with the key off, once
   through its tail. Where the sample is over, active is cleared and the rest of the block is silence. The voice's
   last pair stays in dpop for salMix0Break; where silence was written dpop keeps its old pair. */
SAL_MIX0_VOICE * __cdecl MixVoiceStore(SAL_MIX0_VOICE *voice, int frames, float *bus)
{
    short *pos;
    int remain;              /* samples up to the loop's or the sample's end */
    ushort pitch;
    uint frac;               /* the place between two samples, in 2^-32 */
    uint stepFrac;           /* the pitch's fraction, in the same unit */
    int stepInt;             /* the pitch's whole samples */
    bool carry;
    float level;
    float step;              /* the level's change: a sample in the first loop, a frame in the others */
    float interp;            /* frac as a number from 0 to 1 */
    float interpStep;
    float sample;
    float cur0, cur1;        /* the sample at pos, in each channel's volume */
    float next0, next1;      /* the one behind it */
    float diff0, diff1;

    pos = voice->pos;
    remain = voice->remain;
    pitch = voice->pitch;
    if ((voice->flags & MIX0_VOICE_INTERPOLATE) != 0) {
        if (pitch < MIX0_PITCH_ONE) {
            /* several frames to a sample: the outer loop takes the samples, the inner one the frames between two */
            frac = voice->frac;
            stepFrac = (uint)pitch << 20;
            interpStep = (float)pitch * MIX0_PITCH_SCALE;
            step = voice->step / interpStep;   /* note: a pitch of 0 divides by 0 */
            level = voice->startlevel;
            interp = voice->interp;
            sample = (float)pos[0] * level;
            cur1 = sample * voice->vol[1];
            cur0 = sample * voice->vol[0];
            for (;;) {
                sample = (float)pos[1] * level;
                level += step;
                next1 = sample * voice->vol[1];
                next0 = sample * voice->vol[0];
                diff0 = next0 - cur0;
                diff1 = next1 - cur1;
                do {
                    bus[1] = diff1 * interp + cur1;
                    bus[0] = diff0 * interp + cur0;
                    interp += interpStep;
                    carry = frac + stepFrac < frac;
                    frac += stepFrac;
                    bus += 2;
                    frames--;
                } while (frames != 0 && !carry);

                if (frames == 0) {
                    if (carry) {
                        interp -= 1.0f;
                        pos++;
                        remain--;
                        if (remain == 0) {
                            if (voice->looplen == 0) {
                                voice->active = 0;
                                goto keep_dpop;
                            }
                            if (voice->keyon == 0 && voice->tail != 0) {
                                remain = voice->tail;
                                if (remain < 0) {
                                    voice->active = 0;
                                    goto keep_dpop;
                                }
                                voice->tail = MIX0_TAIL_PLAYING;
                            } else {
                                remain = (int)voice->looplen;
                                pos = voice->loop;
                            }
                        }
                    }
                    voice->interp = interp;
                    voice->pos = pos;
                    voice->remain = remain;
                    voice->frac = frac;
                    voice->startlevel = level;
                    goto keep_dpop;
                }

                interp -= 1.0f;
                cur1 = next1;
                cur0 = next0;
                pos++;
                remain--;
                if (remain == 0) {
                    if (voice->keyon == 0 && voice->tail != 0) {
                        remain = voice->tail;
                        if (remain == MIX0_TAIL_PLAYING) {
                            voice->active = 0;
                            goto silence;
                        }
                        voice->tail = MIX0_TAIL_PLAYING;
                    } else {
                        pos = voice->loop;
                        remain = (int)voice->looplen;
                        if (remain == 0) {
                            voice->active = 0;
                            goto silence;
                        }
                    }
                }
            }
        }

        /* one sample a frame or more */
        interpStep = (float)(pitch & 0xfff) * MIX0_PITCH_SCALE;
        stepFrac = (uint)pitch << 20;
        stepInt = pitch >> 12;
        frac = voice->frac;
        interp = voice->interp;
        level = voice->startlevel;
        step = voice->step;
        do {
            sample = (((float)pos[1] - (float)pos[0]) * interp + (float)pos[0]) * level;
            level += step;
            bus[1] = sample * voice->vol[1];
            bus[0] = sample * voice->vol[0];
            bus += 2;
            carry = frac + stepFrac < frac;
            frac += stepFrac;
            interp += interpStep;
            if (carry) {
                interp -= 1.0f;
            }
            remain -= stepInt + carry;
            if (remain > 0) {
                pos += stepInt + carry;
            } else if (voice->keyon == 0 && voice->tail != 0) {
                if (voice->tail == MIX0_TAIL_PLAYING) {
                    voice->active = 0;
                    goto silence;
                }
                remain += voice->tail;
                voice->tail = MIX0_TAIL_PLAYING;
                pos += stepInt + 1;   /* note: one sample too far where the fraction did not carry */
            } else if (voice->looplen == 0) {
                voice->active = 0;
                goto silence;
            } else {
                pos = voice->loop - remain;
                remain += (int)voice->looplen;
            }
            frames--;
        } while (frames != 0);
        voice->startlevel = level;
        voice->interp = interp;
        voice->pos = pos;
        voice->remain = remain;
        voice->frac = frac;
    } else {
        /* the sample before each place */
        stepFrac = (uint)pitch << 20;
        stepInt = pitch >> 12;
        frac = voice->frac;
        level = voice->startlevel;
        step = voice->step;
        do {
            sample = (float)pos[0] * level;
            level += step;
            bus[1] = sample * voice->vol[1];
            bus[0] = sample * voice->vol[0];
            bus += 2;
            carry = frac + stepFrac < frac;
            frac += stepFrac;
            remain -= stepInt + carry;
            if (remain > 0) {
                pos += stepInt + carry;
            } else if (voice->keyon == 0 && voice->tail != 0) {
                if (voice->tail == MIX0_TAIL_PLAYING) {
                    voice->active = 0;
                    goto silence;
                }
                remain += voice->tail;
                voice->tail = MIX0_TAIL_PLAYING;
                pos += stepInt + 1;   /* note: one sample too far where the fraction did not carry */
            } else if (voice->looplen == 0) {
                voice->active = 0;
                goto silence;
            } else {
                pos = voice->loop - remain;
                remain += (int)voice->looplen;
            }
            frames--;
        } while (frames != 0);
        voice->startlevel = level;
        voice->pos = pos;
        voice->remain = remain;
        voice->frac = frac;
        voice->interp = 0.0f;
    }

keep_dpop:
    voice->dpop[0] = bus[-2];
    voice->dpop[1] = bus[-1];
    return voice;

silence:
    /* note: frames still counts the pair just written where the voice does not interpolate or takes a sample a frame or
       more, so this clears one pair behind the block's end */
    do {
        bus[0] = 0.0f;
        bus[1] = 0.0f;
        bus += 2;
        frames--;
    } while (frames != 0);
    return voice;
}

/* Mixes frames frames of a voice into a bus as MixVoiceStore does, but adds to what the bus holds, and leaves the rest
   of the block alone where the sample is over. For the voice's own last pair the bus's last pair is put aside in
   busTail0 and busTail1 first and taken off again. */
SAL_MIX0_VOICE * __cdecl MixVoiceAdd(SAL_MIX0_VOICE *voice, int frames, float *bus)
{
    short *pos;
    int remain;              /* samples up to the loop's or the sample's end */
    ushort pitch;
    uint frac;               /* the place between two samples, in 2^-32 */
    uint stepFrac;           /* the pitch's fraction, in the same unit */
    int stepInt;             /* the pitch's whole samples */
    bool carry;
    float level;
    float step;              /* the level's change: a sample in the first loop, a frame in the others */
    float interp;            /* frac as a number from 0 to 1 */
    float interpStep;
    float sample;
    float cur0, cur1;        /* the sample at pos, in each channel's volume */
    float next0, next1;      /* the one behind it */
    float diff0, diff1;

    busTail0 = bus[frames * 2 - 2];
    busTail1 = bus[frames * 2 - 1];
    pos = voice->pos;
    remain = voice->remain;
    pitch = voice->pitch;
    if ((voice->flags & MIX0_VOICE_INTERPOLATE) != 0) {
        if (pitch < MIX0_PITCH_ONE) {
            /* several frames to a sample: the outer loop takes the samples, the inner one the frames between two */
            frac = voice->frac;
            stepFrac = (uint)pitch << 20;
            interpStep = (float)pitch * MIX0_PITCH_SCALE;
            step = voice->step / interpStep;   /* note: a pitch of 0 divides by 0 */
            level = voice->startlevel;
            interp = voice->interp;
            sample = (float)pos[0] * level;
            cur1 = sample * voice->vol[1];
            cur0 = sample * voice->vol[0];
            for (;;) {
                sample = (float)pos[1] * level;
                level += step;
                next1 = sample * voice->vol[1];
                next0 = sample * voice->vol[0];
                diff0 = next0 - cur0;
                diff1 = next1 - cur1;
                do {
                    bus[1] = diff1 * interp + cur1 + bus[1];
                    bus[0] = diff0 * interp + cur0 + bus[0];
                    interp += interpStep;
                    carry = frac + stepFrac < frac;
                    frac += stepFrac;
                    bus += 2;
                    frames--;
                } while (frames != 0 && !carry);

                if (frames == 0) {
                    if (carry) {
                        interp -= 1.0f;
                        pos++;
                        remain--;
                        if (remain == 0) {
                            /* note: unlike everywhere else the loop starts again here with the key off too: a tail
                               is skipped, or one being played goes back into the loop */
                            pos = voice->loop;
                            remain = (int)voice->looplen;
                            if (remain == 0) {
                                voice->active = 0;
                                goto keep_dpop;
                            }
                        }
                    }
                    voice->interp = interp;
                    voice->pos = pos;
                    voice->remain = remain;
                    voice->frac = frac;
                    voice->startlevel = level;
                    goto keep_dpop;
                }

                interp -= 1.0f;
                cur1 = next1;
                cur0 = next0;
                pos++;
                remain--;
                if (remain == 0) {
                    if (voice->keyon == 0 && voice->tail != 0) {
                        remain = voice->tail;
                        if (remain == MIX0_TAIL_PLAYING) {
                            voice->active = 0;
                            goto keep_dpop;
                        }
                        voice->tail = MIX0_TAIL_PLAYING;
                    } else {
                        pos = voice->loop;
                        remain = (int)voice->looplen;
                        if (remain == 0) {
                            voice->active = 0;
                            goto keep_dpop;
                        }
                    }
                }
            }
        }

        /* one sample a frame or more */
        interpStep = (float)(pitch & 0xfff) * MIX0_PITCH_SCALE;
        stepFrac = (uint)pitch << 20;
        stepInt = pitch >> 12;
        frac = voice->frac;
        interp = voice->interp;
        level = voice->startlevel;
        step = voice->step;
        do {
            sample = (((float)pos[1] - (float)pos[0]) * interp + (float)pos[0]) * level;
            level += step;
            bus[1] = sample * voice->vol[1] + bus[1];
            bus[0] = sample * voice->vol[0] + bus[0];
            bus += 2;
            carry = frac + stepFrac < frac;
            frac += stepFrac;
            interp += interpStep;
            if (carry) {
                interp -= 1.0f;
            }
            remain -= stepInt + carry;
            if (remain > 0) {
                pos += stepInt + carry;
            } else if (voice->keyon == 0 && voice->tail != 0) {
                if (voice->tail == MIX0_TAIL_PLAYING) {
                    voice->active = 0;
                    return voice;
                }
                remain += voice->tail;
                voice->tail = MIX0_TAIL_PLAYING;
                pos += stepInt + 1;   /* note: one sample too far where the fraction did not carry */
            } else if (voice->looplen == 0) {
                voice->active = 0;
                return voice;
            } else {
                pos = voice->loop - remain;
                remain += (int)voice->looplen;
            }
            frames--;
        } while (frames != 0);
        voice->startlevel = level;
        voice->interp = interp;
        voice->pos = pos;
        voice->remain = remain;
        voice->frac = frac;
    } else {
        /* the sample before each place */
        stepFrac = (uint)pitch << 20;
        stepInt = pitch >> 12;
        frac = voice->frac;
        level = voice->startlevel;
        step = voice->step;
        do {
            sample = (float)pos[0] * level;
            level += step;
            bus[1] = sample * voice->vol[1] + bus[1];
            bus[0] = sample * voice->vol[0] + bus[0];
            bus += 2;
            carry = frac + stepFrac < frac;
            frac += stepFrac;
            remain -= stepInt + carry;
            if (remain > 0) {
                pos += stepInt + carry;
            } else if (voice->keyon == 0 && voice->tail != 0) {
                if (voice->tail == MIX0_TAIL_PLAYING) {
                    voice->active = 0;
                    goto keep_dpop;
                }
                remain += voice->tail;
                voice->tail = MIX0_TAIL_PLAYING;
                pos += stepInt + 1;   /* note: one sample too far where the fraction did not carry */
            } else if (voice->looplen == 0) {
                voice->active = 0;
                goto keep_dpop;
            } else {
                pos = voice->loop - remain;
                remain += (int)voice->looplen;
            }
            frames--;
        } while (frames != 0);
        voice->startlevel = level;
        voice->pos = pos;
        voice->remain = remain;
        voice->frac = frac;
        voice->interp = 0.0f;
    }

keep_dpop:
    /* note: where the sample ended inside the block, bus is not at its end, and the pair taken off is another's. The
       loop of one sample a frame or more returns there without coming here, and dpop keeps its old pair */
    voice->dpop[0] = bus[-2] - busTail0;
    voice->dpop[1] = bus[-1] - busTail1;
    return voice;
}

/* Writes a block of the two buses' sum as 16-bit stereo, each value rounded and cut to 16 bits. The bus pair's second
   value comes first in the output, or its first one with MIX0_FORMAT_SWAP. */
void __cdecl StoreOutput16StereoAux(float *auxBus, float *mainBus, short *out, int frames)
{
    union {
        float value;
        int bits;
    } sum0, sum1;
    int sample0;
    int sample1;
    int place0;              /* where in the output's frame each channel goes */
    int place1;

    place1 = 0;
    place0 = 1;
    if ((mixFormat & MIX0_FORMAT_SWAP) != 0) {
        place1 = 1;
        place0 = 0;
    }
    do {
        /* note: the bias rounds right only up to 2^22 either way */
        sum1.value = auxBus[1] + mainBus[1] + MIX0_ROUND_BIAS;
        sum0.value = auxBus[0] + mainBus[0] + MIX0_ROUND_BIAS;
        auxBus += 2;
        mainBus += 2;
        sample1 = sum1.bits - MIX0_ROUND_BIAS_BITS;
        if (sample1 > 0x7fff) {
            sample1 = 0x7fff;
        } else if (sample1 < -0x8000) {
            sample1 = -0x8000;
        }
        out[place1] = (short)sample1;
        sample0 = sum0.bits - MIX0_ROUND_BIAS_BITS;
        if (sample0 > 0x7fff) {
            sample0 = 0x7fff;
        } else if (sample0 < -0x8000) {
            sample0 = -0x8000;
        }
        out[place0] = (short)sample0;
        out += 2;
        frames--;
    } while (frames != 0);
}

/* Writes a block of the main bus as 16-bit stereo, each value rounded and cut to 16 bits. The bus pair's second value
   comes first in the output, or its first one with MIX0_FORMAT_SWAP. */
/* note: the cut looks at the rounded value's two halves apart, the low one as a signed number, and goes wrong from 2^31
   on: 2^31 to 2^32 is not cut at all, and most of -2^32 to -2^31 becomes 0x7fff */
void __cdecl StoreOutput16Stereo(float *mainBus, short *out, int frames)
{
    long long rounded0;
    long long rounded1;
    int high;
    int sample;
    int place0;              /* where in the output's frame each channel goes */
    int place1;

    place1 = 0;
    place0 = 1;
    if ((mixFormat & MIX0_FORMAT_SWAP) != 0) {
        place1 = 1;
        place0 = 0;
    }
    do {
        rounded1 = llrintf(mainBus[1]);
        rounded0 = llrintf(mainBus[0]);
        mainBus += 2;

        high = (int)(rounded1 >> 32);
        sample = (int)rounded1;
        if (high < -1 || (high == -1 && sample < -0x8000)) {
            sample = -0x8000;
        } else if (high > 0 || sample > 0x7fff) {
            sample = 0x7fff;
        }
        out[place1] = (short)sample;

        high = (int)(rounded0 >> 32);
        sample = (int)rounded0;
        if (high < -1 || (high == -1 && sample < -0x8000)) {
            sample = -0x8000;
        } else if (high > 0 || sample > 0x7fff) {
            sample = 0x7fff;
        }
        out[place0] = (short)sample;
        out += 2;
        frames--;
    } while (frames != 0);
}

/* Writes a block of the main bus as 8-bit mono: the pair's sum, rounded and cut to 16 bits, of which the high byte is
   stored with 0x80 as silence. */
void __cdecl StoreOutput8Mono(float *mainBus, byte *out, int frames)
{
    int sample;

    do {
        sample = lrintf(mainBus[0] + mainBus[1]);
        mainBus += 2;
        if (sample > 0x7fff) {
            sample = 0x7fff;
        } else if (sample < -0x8000) {
            sample = -0x8000;
        }
        *out = (byte)((sample >> 8) + 0x80);
        out++;
        frames--;
    } while (frames != 0);
}

/* Writes a block of the two buses' sum as 8-bit mono, as StoreOutput8Mono does. */
void __cdecl StoreOutput8MonoAux(float *auxBus, float *mainBus, byte *out, int frames)
{
    int sample;

    do {
        sample = lrintf(auxBus[0] + auxBus[1] + mainBus[0] + mainBus[1]);
        auxBus += 2;
        mainBus += 2;
        if (sample > 0x7fff) {
            sample = 0x7fff;
        } else if (sample < -0x8000) {
            sample = -0x8000;
        }
        *out = (byte)((sample >> 8) + 0x80);
        out++;
        frames--;
    } while (frames != 0);
}

/* Writes a block of the main bus as 8-bit stereo: each value rounded and cut to 16 bits, of which the high byte is
   stored. The bus pair's first value comes first in the output, or its second one with MIX0_FORMAT_SWAP. */
/* note: the bytes are signed, with 0 as silence, where the mono formats store 0x80; and the channels' order is the
   other way round than in the 16-bit formats */
void __cdecl StoreOutput8Stereo(float *mainBus, byte *out, int frames)
{
    int sample0;
    int sample1;
    int place0;              /* where in the output's frame each channel goes */
    int place1;

    place0 = 0;
    place1 = 1;
    if ((mixFormat & MIX0_FORMAT_SWAP) != 0) {
        place0 = 1;
        place1 = 0;
    }
    do {
        sample1 = lrintf(mainBus[1]);
        sample0 = lrintf(mainBus[0]);
        mainBus += 2;
        if (sample0 > 0x7fff) {
            sample0 = 0x7fff;
        } else if (sample0 < -0x8000) {
            sample0 = -0x8000;
        }
        out[place0] = (byte)(sample0 >> 8);
        if (sample1 > 0x7fff) {
            sample1 = 0x7fff;
        } else if (sample1 < -0x8000) {
            sample1 = -0x8000;
        }
        out[place1] = (byte)(sample1 >> 8);
        out += 2;
        frames--;
    } while (frames != 0);
}

/* Writes a block of the two buses' sum as 8-bit stereo, as StoreOutput8Stereo does. */
void __cdecl StoreOutput8StereoAux(float *auxBus, float *mainBus, byte *out, int frames)
{
    int sample0;
    int sample1;
    int place0;              /* where in the output's frame each channel goes */
    int place1;

    place1 = 1;
    place0 = 0;
    if ((mixFormat & MIX0_FORMAT_SWAP) != 0) {
        place1 = 0;
        place0 = 1;
    }
    do {
        sample1 = lrintf(auxBus[1] + mainBus[1]);
        sample0 = lrintf(auxBus[0] + mainBus[0]);
        auxBus += 2;
        mainBus += 2;
        if (sample1 > 0x7fff) {
            sample1 = 0x7fff;
        } else if (sample1 < -0x8000) {
            sample1 = -0x8000;
        }
        out[place1] = (byte)(sample1 >> 8);
        if (sample0 > 0x7fff) {
            sample0 = 0x7fff;
        } else if (sample0 < -0x8000) {
            sample0 = -0x8000;
        }
        out[place0] = (byte)(sample0 >> 8);
        out += 2;
        frames--;
    } while (frames != 0);
}

/* Runs the reverb over a block of a bus: each pair becomes its dry part plus the wet part of the taps' sum, and the
   pair plus the fed-back sum goes into the delay line. The line is written from its end to its start, so a tap's lag
   leads to older pairs; each lag counts from the tap before. salReverb has to hold a line of indexMask + 1 pairs and at
   least one tap. */
/* note: nothing in the program fills salReverb in, and nothing calls hwSetAuxBusActive, which would turn the aux bus
   on, so MixVoices never gets here */
void __cdecl HandleReverb(float *bus, int frames)
{
    uint index;
    uint indexMask;
    float *line;
    uint readIndex;
    uint tap;
    uint tapsLeft;
    float sum0;
    float sum1;
    float in0;
    float in1;

    index = salReverb.index;
    indexMask = salReverb.indexMask;
    line = salReverb.delayLine;
    do {
        sum0 = 0.0f;
        sum1 = 0.0f;
        readIndex = index;
        tap = 0;
        tapsLeft = salReverb.tapCount;
        do {
            readIndex = (readIndex + salReverb.tapLag[tap][0]) & indexMask;
            sum0 += line[readIndex * 2] * salReverb.tapGain[tap][0];
            sum1 += line[readIndex * 2 + 1] * salReverb.tapGain[tap][1];
            tap++;
            tapsLeft--;
        } while (tapsLeft != 0);

        in1 = bus[1];
        in0 = bus[0];
        line[index * 2] = rintf(sum0 * salReverb.feedbackGain[0] + in0);
        line[index * 2 + 1] = rintf(sum1 * salReverb.feedbackGain[1] + in1);
        bus[1] = in1 * salReverb.dryGain[1] + sum1 * salReverb.wetGain[1];
        bus[0] = in0 * salReverb.dryGain[0] + sum0 * salReverb.wetGain[0];
        index = (index - 1) & indexMask;
        bus += 2;
        frames--;
    } while (frames != 0);
    salReverb.index = index;
}

/* Fades out what salMix0Break cut off: takes both de-pop sums times MIX0_DPOP_DECAY, adds them to every pair of the
   bus and keeps them, rounded to whole numbers, for the next call. It does nothing while both are 0. MixVoices calls it
   for each bus, so with the aux bus on they fade twice a block. */
/* note: the rounding ends the fade early: 24 * 0.98 = 23.52 is 24 again, and any smaller whole number stays as it is
   too, so an offset of that much stays in the bus */
void __cdecl AddDpopSums(float *bus, int frames)
{
    float sum0;
    float sum1;

    if (mixDpopSum0 != 0.0f || mixDpopSum1 != 0.0f) {
        sum0 = mixDpopSum0 * MIX0_DPOP_DECAY;
        sum1 = mixDpopSum1 * MIX0_DPOP_DECAY;
        do {
            bus[0] += sum0;
            bus[1] += sum1;
            bus += 2;
            frames--;
        } while (frames != 0);
        mixDpopSum1 = rintf(sum1);
        mixDpopSum0 = rintf(sum0);
    }
}

/* Returns the processor's time-stamp counter. Nothing calls it. */
ulonglong __cdecl ReadTimeStamp(void)
{
    return __rdtsc();
}
