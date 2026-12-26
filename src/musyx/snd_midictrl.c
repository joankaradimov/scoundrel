#include "rs3d_decls.h"

/* MusyX's MIDI controllers: the current value of every controller, the key played last and the
   portamento state, for each channel of each MIDI set (midi_*) and for each sound-effect voice
   (fx_*). The sequencer and the sndFX functions store the controllers' values here, the voices and
   their macros the key and the portamento state. A voice reads the controllers through its controller
   destinations (volume, panning, pitch bend and so on), each of which puts one to four sources
   together, controllers or the voice's LFOs. HandleVoices asks for the results when it works out a
   voice's pitch, volume, pans and reverb and whether its pedal and portamento are on, and
   mcmdIfModulation asks for the modulation. */

/* the MIDI set of a sound-effect voice, whose channel is the voice's index, and "no key yet" */
#ifndef MIDI_NONE
#define MIDI_NONE 0xff
#endif

/* The controllers. Below 0x40 a controller is a pair, its fine byte 0x20 above its coarse one;
   0x40 to 0x45 are switches; from 0x80 on they are the library's own. */
#ifndef SND_MIDICTRL_MODULATION
#define SND_MIDICTRL_MODULATION 0x01
#endif
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#endif
#ifndef SND_MIDICTRL_PANNING
#define SND_MIDICTRL_PANNING 0x0a
#endif
#ifndef SND_MIDICTRL_PEDAL
#define SND_MIDICTRL_PEDAL 0x40
#endif
#ifndef SND_MIDICTRL_PORTAMENTO
#define SND_MIDICTRL_PORTAMENTO 0x41
#endif
#ifndef SND_MIDICTRL_REVERB
#define SND_MIDICTRL_REVERB 0x5b
#endif
#ifndef SND_MIDICTRL_PITCHBEND
#define SND_MIDICTRL_PITCHBEND 0x80
#endif
#ifndef SND_MIDICTRL_PITCHBEND_FINE
#define SND_MIDICTRL_PITCHBEND_FINE 0x81
#endif
#ifndef SND_MIDICTRL_SPANNING
#define SND_MIDICTRL_SPANNING 0x83 /* surround panning */
#endif
#ifndef SND_MIDICTRL_DOPPLER
#define SND_MIDICTRL_DOPPLER 0x84
#endif
#ifndef SND_MIDICTRL_DOPPLER_FINE
#define SND_MIDICTRL_DOPPLER_FINE 0x85
#endif
#ifndef SND_MIDICTRL_LFO1
#define SND_MIDICTRL_LFO1 0xa0 /* no stored controller: the voice's lfo[0] */
#endif
#ifndef SND_MIDICTRL_LFO2
#define SND_MIDICTRL_LFO2 0xa1 /* no stored controller: the voice's lfo[1] */
#endif

/* controllers a channel has room for */
#ifndef SND_MIDICTRL_NUM
#define SND_MIDICTRL_NUM 134
#endif

/* CTRL_SOURCE.combine: what a source does with the value of the sources before it */
#ifndef CTRL_COMBINE_SET
#define CTRL_COMBINE_SET 0
#endif
#ifndef CTRL_COMBINE_ADD
#define CTRL_COMBINE_ADD 1
#endif
#ifndef CTRL_COMBINE_MUL
#define CTRL_COMBINE_MUL 2
#endif

/* CTRL_SOURCE.scale: 1.0 */
#ifndef CTRL_SCALE_ONE
#define CTRL_SCALE_ONE 0x100
#endif

/* a 14-bit controller value: its largest, and the middle, which is the zero of a signed one */
#ifndef CTRL_VALUE_MAX
#define CTRL_VALUE_MAX 0x3fff
#endif
#ifndef CTRL_VALUE_CENTER
#define CTRL_VALUE_CENTER 0x2000
#endif
#ifndef CTRL_SIGNED_MIN
#define CTRL_SIGNED_MIN (-0x2000)
#endif
#ifndef CTRL_SIGNED_MAX
#define CTRL_SIGNED_MAX 0x1fff
#endif

#ifndef CLAMP
#define CLAMP(value, low, high) ((value) < (low) ? (low) : (value) > (high) ? (high) : (value))
#endif
#ifndef MIN
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#endif

/* Stores the low 7 bits of value as a controller of a channel; in set MIDI_NONE the channel is a
   voice's index. None of ctrl, channel and set is checked. */
void __fastcall inpSetMidiCtrl(byte ctrl, byte channel, byte set, byte value)
{
    if (set != MIDI_NONE) {
        midi_ctrl[set][channel][ctrl] = value & 0x7f;
    } else {
        fx_ctrl[channel][ctrl] = value & 0x7f;
    }
}

/* Records the key played last on a channel, MIDI_NONE for none; in set MIDI_NONE the channel is a
   voice's index. */
void __fastcall inpSetMidiLastNote(byte midi, byte midiSet, byte key)
{
    if (midiSet != MIDI_NONE) {
        midi_lastNote[midiSet][midi] = key;
    } else {
        fx_lastNote[midi] = key;
    }
}

/* Returns the key played last on a channel, or MIDI_NONE where none was since the channel's reset;
   in set MIDI_NONE the channel is a voice's index. */
byte __fastcall inpGetMidiLastNote(byte midi, byte midiSet)
{
    if (midiSet != MIDI_NONE) {
        return midi_lastNote[midiSet][midi];
    }
    return fx_lastNote[midi];
}

/* Records whether portamento is on for a channel, 1 or 0; in set MIDI_NONE the channel is a
   voice's index. */
void __fastcall inpSetMidiPortState(byte midi, byte midiSet, byte state)
{
    if (midiSet != MIDI_NONE) {
        midi_portstate[midiSet][midi] = state;
    } else {
        fx_portstate[midi] = state;
    }
}

/* Returns the portamento state recorded for a channel, 0 when it is off; in set MIDI_NONE the
   channel is a voice's index. */
byte __fastcall inpGetMidiPortState(byte midi, byte midiSet)
{
    if (midiSet != MIDI_NONE) {
        return midi_portstate[midiSet][midi];
    }
    return fx_portstate[midi];
}

/* Puts a channel back to its defaults: full volume, panning, pitch bend and doppler in the middle,
   every other controller 0, no last key and no portamento. In set MIDI_NONE the channel is a
   voice's index. */
void __fastcall inpResetMidiCtrl(byte midi, byte midiSet)
{
    uint i;

    if (midiSet != MIDI_NONE) {
        for (i = 0; i < SND_MIDICTRL_NUM; i++) {
            midi_ctrl[midiSet][midi][i] = 0;
        }
    } else {
        for (i = 0; i < SND_MIDICTRL_NUM; i++) {
            fx_ctrl[midi][i] = 0;
        }
    }
    inpSetMidiCtrl(SND_MIDICTRL_VOLUME, midi, midiSet, 0x7f);
    inpSetMidiCtrl(SND_MIDICTRL_PANNING, midi, midiSet, 0x40);
    inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND, midi, midiSet, 0x40);
    inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND_FINE, midi, midiSet, 0);
    inpSetMidiCtrl(SND_MIDICTRL_PEDAL, midi, midiSet, 0);
    inpSetMidiCtrl(SND_MIDICTRL_PORTAMENTO, midi, midiSet, 0);
    inpSetMidiCtrl(SND_MIDICTRL_REVERB, midi, midiSet, 0);
    inpSetMidiCtrl(SND_MIDICTRL_SPANNING, midi, midiSet, 0);
    inpSetMidiCtrl(SND_MIDICTRL_DOPPLER, midi, midiSet, 0x40);
    inpSetMidiCtrl(SND_MIDICTRL_DOPPLER_FINE, midi, midiSet, 0);
    inpSetMidiLastNote(midi, midiSet, MIDI_NONE);
    inpSetMidiPortState(midi, midiSet, 0);
}

/* Returns the value of a controller of a channel as a 14-bit number, 0 to CTRL_VALUE_MAX. Either
   controller of a pair (one below 0x40, or the pitch bend's two) gives the whole pair's value; a
   switch gives 0 or CTRL_VALUE_MAX; 0x60 to 0x65, MIDI's increments and parameter numbers,
   give 0; any other gives its 7 bits, shifted up. In set MIDI_NONE the channel is a voice's index. */
/* note: the doppler has a fine byte too, which synthFXDoppler stores, but it is not put together
   with the coarse one here: SND_MIDICTRL_DOPPLER gives the coarse byte alone. */
ushort __fastcall inpGetMidiCtrl(byte ctrl, byte channel, byte set)
{
    if (set != MIDI_NONE) {
        if (ctrl < 0x40) {
            return (ushort)(midi_ctrl[set][channel][ctrl & 0x1f] << 7 |
                            midi_ctrl[set][channel][(ctrl & 0x1f) + 0x20]);
        }
        if (ctrl == SND_MIDICTRL_PITCHBEND || ctrl == SND_MIDICTRL_PITCHBEND_FINE) {
            return (ushort)(midi_ctrl[set][channel][ctrl & 0xfe] << 7 |
                            midi_ctrl[set][channel][(ctrl & 0xfe) + 1]);
        }
        if (ctrl < 0x46) {
            return midi_ctrl[set][channel][ctrl] < 0x40 ? 0 : CTRL_VALUE_MAX;
        }
        if (ctrl >= 0x60 && ctrl < 0x66) {
            return 0;
        }
        return (ushort)(midi_ctrl[set][channel][ctrl] << 7);
    }
    if (ctrl < 0x40) {
        return (ushort)(fx_ctrl[channel][ctrl & 0x1f] << 7 |
                        fx_ctrl[channel][(ctrl & 0x1f) + 0x20]);
    }
    if (ctrl == SND_MIDICTRL_PITCHBEND || ctrl == SND_MIDICTRL_PITCHBEND_FINE) {
        return (ushort)(fx_ctrl[channel][ctrl & 0xfe] << 7 |
                        fx_ctrl[channel][(ctrl & 0xfe) + 1]);
    }
    if (ctrl < 0x46) {
        return fx_ctrl[channel][ctrl] < 0x40 ? 0 : CTRL_VALUE_MAX;
    }
    if (ctrl >= 0x60 && ctrl < 0x66) {
        return 0;
    }
    return (ushort)(fx_ctrl[channel][ctrl] << 7);
}

/* Gives each of a voice's nine controller destinations its one default source, unscaled. The macro
   commands that select a source (mcmdVolumeSelect and the like) can replace those of all but the
   surround panning and the doppler, or add to them. */
void __fastcall inpInit(SYNTH_VOICE *svoice)
{
    svoice->inpVolume.source[0].midiCtrl = SND_MIDICTRL_VOLUME;
    svoice->inpVolume.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpVolume.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpVolume.numSource = 1;
    svoice->inpPanning.source[0].midiCtrl = SND_MIDICTRL_PANNING;
    svoice->inpPanning.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpPanning.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpPanning.numSource = 1;
    svoice->inpSurroundPanning.source[0].midiCtrl = SND_MIDICTRL_SPANNING;
    svoice->inpSurroundPanning.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpSurroundPanning.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpSurroundPanning.numSource = 1;
    svoice->inpPitchBend.source[0].midiCtrl = SND_MIDICTRL_PITCHBEND;
    svoice->inpPitchBend.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpPitchBend.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpPitchBend.numSource = 1;
    svoice->inpModulation.source[0].midiCtrl = SND_MIDICTRL_MODULATION;
    svoice->inpModulation.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpModulation.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpModulation.numSource = 1;
    svoice->inpPedal.source[0].midiCtrl = SND_MIDICTRL_PEDAL;
    svoice->inpPedal.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpPedal.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpPedal.numSource = 1;
    svoice->inpPortamento.source[0].midiCtrl = SND_MIDICTRL_PORTAMENTO;
    svoice->inpPortamento.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpPortamento.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpPortamento.numSource = 1;
    svoice->inpReverb.source[0].midiCtrl = SND_MIDICTRL_REVERB;
    svoice->inpReverb.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpReverb.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpReverb.numSource = 1;
    svoice->inpDoppler.source[0].midiCtrl = SND_MIDICTRL_DOPPLER;
    svoice->inpDoppler.source[0].combine = CTRL_COMBINE_SET;
    svoice->inpDoppler.source[0].scale = CTRL_SCALE_ONE;
    svoice->inpDoppler.numSource = 1;
}

/* Returns the value of a voice's volume controllers, a factor of its volume. */
ushort __fastcall inpGetVolume(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpVolume);
}

/* Returns the value of one of a voice's controller destinations: its sources in turn, each scaled
   and then set, added to or multiplied with the value so far, as its combine says (another number
   leaves the value alone). A source that swings around a middle (pitch bend, modulation, panning,
   surround panning, doppler and the two LFOs) is worked out as a signed number around
   CTRL_VALUE_CENTER, any other as a number from 0 up. Without a source the value is 0. */
/* note: a source of the second kind with a negative scale has no lower bound: its negative number
   goes into the value as it is, and added to a smaller value it wraps and ends as CTRL_VALUE_MAX. */
ushort __fastcall GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp)
{
    uint value;
    int tmp;  /* the source's value */
    int vtmp; /* the value so far, around 0 */
    uint i;
    byte ctrl;

    value = 0;
    for (i = 0; i < inp->numSource; i++) {
        ctrl = inp->source[i].midiCtrl;
        if (ctrl == SND_MIDICTRL_PITCHBEND || ctrl == SND_MIDICTRL_MODULATION ||
            ctrl == SND_MIDICTRL_PANNING || ctrl == SND_MIDICTRL_LFO1 ||
            ctrl == SND_MIDICTRL_LFO2 || ctrl == SND_MIDICTRL_SPANNING ||
            ctrl == SND_MIDICTRL_DOPPLER) {
            vtmp = value - CTRL_VALUE_CENTER;
            switch (ctrl) {
            case SND_MIDICTRL_LFO1:
                tmp = svoice->lfo[0].value << 1;
                break;
            case SND_MIDICTRL_LFO2:
                tmp = svoice->lfo[1].value << 1;
                break;
            default:
                tmp = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) - CTRL_VALUE_CENTER;
                break;
            }
            tmp = tmp * inp->source[i].scale >> 8;
            tmp = CLAMP(tmp, CTRL_SIGNED_MIN, CTRL_SIGNED_MAX);
            switch (inp->source[i].combine) {
            case CTRL_COMBINE_SET:
                vtmp = tmp;
                break;
            case CTRL_COMBINE_ADD:
                vtmp += tmp;
                vtmp = CLAMP(vtmp, CTRL_SIGNED_MIN, CTRL_SIGNED_MAX);
                break;
            case CTRL_COMBINE_MUL:
                vtmp = vtmp * tmp >> 13;
                vtmp = CLAMP(vtmp, CTRL_SIGNED_MIN, CTRL_SIGNED_MAX);
                break;
            }
            value = vtmp + CTRL_VALUE_CENTER;
        } else {
            tmp = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) * inp->source[i].scale >> 8;
            if (tmp > CTRL_VALUE_MAX) {
                tmp = CTRL_VALUE_MAX;
            }
            switch (inp->source[i].combine) {
            case CTRL_COMBINE_SET:
                value = tmp;
                break;
            case CTRL_COMBINE_ADD:
                value += tmp;
                value = MIN(value, CTRL_VALUE_MAX);
                break;
            case CTRL_COMBINE_MUL:
                value = value * tmp >> 14;
                value = MIN(value, CTRL_VALUE_MAX);
                break;
            }
        }
    }
    return (ushort)value;
}

/* Returns the value of a voice's panning controllers; CTRL_VALUE_CENTER leaves the voice's own
   panning as it is. */
ushort __fastcall inpGetPanning(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpPanning);
}

/* Returns the value of a voice's surround panning controllers, 0 where nothing set one. */
ushort __fastcall inpGetSurPanning(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpSurroundPanning);
}

/* Returns the value of a voice's pitch bend controllers; CTRL_VALUE_CENTER is no bend. */
ushort __fastcall inpGetPitchBend(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpPitchBend);
}

/* Returns the value of a voice's doppler controllers, a factor of the pitch: CTRL_VALUE_CENTER is
   1.0. */
ushort __fastcall inpGetDoppler(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpDoppler);
}

/* Returns the value of a voice's modulation controllers. */
ushort __fastcall inpGetModulation(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpModulation);
}

/* Returns the value of a voice's pedal controllers; HandleVoices takes the pedal as held from 0x1f81
   up. */
ushort __fastcall inpGetPedal(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpPedal);
}

/* Returns the value of a voice's portamento controllers; HandleVoices takes portamento as on from
   0x1f81 up. */
ushort __fastcall inpGetPortamento(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpPortamento);
}

/* Returns the value of a voice's reverb controllers, the share of its volume that goes to the reverb. */
ushort __fastcall inpGetReverb(SYNTH_VOICE *svoice)
{
    return GetInputValue(svoice, &svoice->inpReverb);
}
