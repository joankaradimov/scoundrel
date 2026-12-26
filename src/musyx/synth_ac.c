#include "rs3d_decls.h"

/* The sound library's pitch and volume arithmetic. The synthesizer calls the pitch functions when
   it gives a voice a key or a sample and when it bends, detunes or vibrates a voice's pitch;
   salSetVolume calls CalcBus for the voices of the first software mixer. A pitch is the mixer's
   playback rate, the factors on it are fixed-point numbers from tables, and the module keeps no
   state. */

/* the fractional bits of a pitch factor: 0x100000 leaves the pitch as it is */
#ifndef PITCH_FACTOR_SHIFT
#define PITCH_FACTOR_SHIFT 20
#endif

/* sndPitchUpOne's factor, 1.0516510 */
#ifndef PITCH_FACTOR_UP_ONE
#define PITCH_FACTOR_UP_ONE 0x10d390
#endif

/* one semitone down, tonedown_tab[1] */
#ifndef PITCH_FACTOR_DOWN_ONE
#define PITCH_FACTOR_DOWN_ONE 0xf1a1c
#endif

/* the steps of an octave in the bend tables, 64 to a semitone */
#ifndef BEND_STEPS_PER_OCTAVE
#define BEND_STEPS_PER_OCTAVE 768
#endif

/* a sample's information: the key it was recorded at in the top byte, below it its rate in Hz */
#ifndef SINFO_RATE_MASK
#define SINFO_RATE_MASK 0xffffff
#endif

/* key 64, 22050 Hz */
#ifndef SINFO_DEFAULT
#define SINFO_DEFAULT 0x40005622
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

/* pan_tab has an entry every 0x400000 of the pan */
#ifndef PAN_TAB_SHIFT
#define PAN_TAB_SHIFT 22
#endif

#ifndef PAN_TAB_FRACTION
#define PAN_TAB_FRACTION 0x3fffff
#endif

/* The pitch that plays a sample at a key: the sample's rate, raised or lowered by the semitones
   between the key and the sample's own key, as salCalcPitch converts it. An sInfo of 0 stands for
   a sample of key 64 and 22050 Hz. */
uint __cdecl sndGetPitch(byte key, uint sInfo)
{
    byte baseKey;
    uint factor;

    if (sInfo == 0) {
        sInfo = SINFO_DEFAULT;
    }
    baseKey = (byte)(sInfo >> 24);
    if (key < baseKey) {
        factor = tonedown_tab[baseKey - key];
    } else {
        factor = toneup_tab[key - baseKey];
    }
    return salCalcPitch((uint)(((ulonglong)(sInfo & SINFO_RATE_MASK) * factor) >> PITCH_FACTOR_SHIFT));
}

/* Returns the pitch note raised by a little less than a semitone. */
uint __cdecl sndPitchUpOne(ushort note)
{
    /* note: the factor is 0.87 of a semitone; toneup_tab[1], a whole one, is 0x10f390, one digit
       away, and probably what was meant */
    return (uint)(((ulonglong)note * PITCH_FACTOR_UP_ONE) >> PITCH_FACTOR_SHIFT);
}

/* Returns the pitch note lowered by one semitone. */
uint __cdecl sndPitchDownOne(ushort note)
{
    return (uint)(((ulonglong)note * PITCH_FACTOR_DOWN_ONE) >> PITCH_FACTOR_SHIFT);
}

/* Returns the pitch note raised by a number of semitones, at most 127, which is not checked. */
uint __cdecl sndPitchUp(ushort note, uint semitones)
{
    return (uint)(((ulonglong)note * toneup_tab[semitones]) >> PITCH_FACTOR_SHIFT);
}

/* Returns the pitch note lowered by a number of semitones, at most 127, which is not checked. */
uint __cdecl sndPitchDown(ushort note, uint semitones)
{
    return (uint)(((ulonglong)note * tonedown_tab[semitones]) >> PITCH_FACTOR_SHIFT);
}

/* Bends the pitch note up by bend steps of 1/64 semitone: *from gets the pitch at that step and *to
   the one at the next step, for the caller to interpolate between. */
void __cdecl sndPitchBendUp(ushort bend, uint *from, uint *to, ushort note)
{
    uint octaves;
    uint step;

    step = bend % BEND_STEPS_PER_OCTAVE;
    octaves = bend / BEND_STEPS_PER_OCTAVE;
    *from = (uint)(((ulonglong)note * bendup_tab[step]) >> PITCH_FACTOR_SHIFT) << octaves;
    *to = (uint)(((ulonglong)note * bendup_tab[step + 1]) >> PITCH_FACTOR_SHIFT) << octaves;
}

/* Bends the pitch note down by bend steps of 1/64 semitone: *from gets the pitch at that step and
   *to the one at the next step, for the caller to interpolate between. */
void __cdecl sndPitchBendDown(ushort bend, uint *from, uint *to, ushort note)
{
    uint octaves;
    uint step;

    step = bend % BEND_STEPS_PER_OCTAVE;
    octaves = bend / BEND_STEPS_PER_OCTAVE;
    *from = (uint)(((ulonglong)note * benddown_tab[step]) >> PITCH_FACTOR_SHIFT) >> octaves;
    *to = (uint)(((ulonglong)note * benddown_tab[step + 1]) >> PITCH_FACTOR_SHIFT) >> octaves;
}

/* Works out a voice's gains on the two sides of the bus it is mixed into from its volume and its
   pan, both 16.16 numbers. *volA grows with the pan and *volB falls. With SND_PAN_SURROUND both sides get the
   gain of the middle, *volB with the opposite sign. A volume above SND_VOL_MAX counts as
   SND_VOL_MAX; any other pan has to be SND_PAN_MAX or less. */
void __cdecl CalcBus(float *volA, float *volB, uint vol, uint pan)
{
    union {
        uint bits;
        float value;
    } fraction;
    uint index;
    float gain;

    if (vol >= SND_VOL_MAX) {
        vol = SND_VOL_MAX;
    }
    index = vol >> 16;
    /* note: the volume's fraction is read as a float's bits and not converted, which makes it a
       number next to 0: the gain is the table's entry, not interpolated. At SND_VOL_MAX the entry
       behind it is past the table's end (the original has a 0.7079f there), multiplied by 0 */
    fraction.bits = vol & 0xffff;
    gain = (musyx_vol_tab[index + 1] - musyx_vol_tab[index]) * (fraction.value / 65536.0f) + musyx_vol_tab[index];

    if (pan == SND_PAN_SURROUND) {
        gain *= 0.7079f;
        *volA = gain;
        *volB = 0.0f - gain;
    } else {
        /* 2.38e-07f: about 1 / 0x400000, the distance of two entries */
        index = pan >> PAN_TAB_SHIFT;
        *volA = gain * ((float)(int)(pan & PAN_TAB_FRACTION) * 2.38e-07f * (pan_tab[index + 1] - pan_tab[index]) +
                        pan_tab[index]);
        pan = SND_PAN_MAX - pan;
        index = pan >> PAN_TAB_SHIFT;
        *volB = ((float)(int)(pan & PAN_TAB_FRACTION) * 2.38e-07f * (pan_tab[index + 1] - pan_tab[index]) +
                 pan_tab[index]) * gain;
    }
}
