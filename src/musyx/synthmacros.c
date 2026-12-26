#include "rs3d_decls.h"

/* The sound macros of MusyX: a sound is a macro, a list of steps of 8 bytes each, that runs on a
   voice of synthVoice. macStart puts a macro on a voice, for StartKeymap and StartLayer and for a
   macro that starts another one. HandleVoices calls macHandleActive for each voice with a macro, once
   for each block of the output, and that runs the macro's steps until one of them has the voice wait
   or ends the macro. Each mcmd function runs one command on the voice's record; it gets a copy of the
   step (cstep) and returns true where the macro stops for this block. */

/* no voice, or no id */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* no MIDI channel or set; a voice of set MIDI_NONE has its own index as its channel */
#ifndef MIDI_NONE
#define MIDI_NONE 0xff
#endif

/* a key, 0 to 127, with this bit is a sound effect's: macStart gives its voice a channel of its own */
#ifndef KEY_FX_FLAG
#define KEY_FX_FLAG 0x80
#endif

/* SYNTH_VOICE.cFlags: the hardware voice still plays its old sound, which is to be broken off before
   the macro runs */
#ifndef SV_FLAG_BREAK
#define SV_FLAG_BREAK 0x1
#endif

/* SYNTH_VOICE.cFlags: the voice was just started, and its macro has not run yet */
#ifndef SV_FLAG_NEW
#define SV_FLAG_NEW 0x2
#endif

/* SYNTH_VOICE.cFlags: the wait ends once the key is off and the pedal does not hold the voice */
#ifndef SV_FLAG_WAIT_KEYOFF
#define SV_FLAG_WAIT_KEYOFF 0x4
#endif

/* SYNTH_VOICE.cFlags: the key is off */
#ifndef SV_FLAG_KEYOFF
#define SV_FLAG_KEYOFF 0x8
#endif

/* SYNTH_VOICE.cFlags: the voice's sample was started, and its hardware voice has not been keyed off */
#ifndef SV_FLAG_PLAYING
#define SV_FLAG_PLAYING 0x10
#endif

/* SYNTH_VOICE.cFlags: the macro asked to start the sample */
#ifndef SV_FLAG_START
#define SV_FLAG_START 0x20
#endif

/* SYNTH_VOICE.cFlags: the wait ends once the hardware voice no longer sounds */
#ifndef SV_FLAG_WAIT_SAMPLE_END
#define SV_FLAG_WAIT_SAMPLE_END 0x80000
#endif

/* SYNTH_VOICE.cFlags: the pedal holds the voice, whether its key is off or not */
#ifndef SV_FLAG_PEDAL
#define SV_FLAG_PEDAL 0x4000000
#endif

/* SYNTH_VOICE.age, ageSpeed: what a voice starts with. The upper half of the age is the counter that
   the macro commands set; ageSpeed is taken off the age for each 1/256 ms, so this lasts 16 minutes */
#ifndef SV_AGE_START
#define SV_AGE_START 0xea600000
#endif
#ifndef SV_AGE_SPEED_START
#define SV_AGE_SPEED_START 16
#endif

/* SYNTH_VOICE.wait: a wait that no time ends */
#ifndef MAC_WAIT_ENDLESS
#define MAC_WAIT_ENDLESS 0xffff
#endif

/* mcmdLoop: the count meant for a loop without an end */
#ifndef MAC_LOOP_ENDLESS
#define MAC_LOOP_ENDLESS 0xffff
#endif

/* the number of the wait command (mcmdWait) in a step's low byte */
#ifndef MAC_CMD_WAIT
#define MAC_CMD_WAIT 4
#endif

/* SYNTH_VOICE.cFlags */
#ifndef SV_FLAG_STOP
#define SV_FLAG_STOP 0x40 /* the voice ends in place of starting its macro; nothing in the program sets it */
#endif
#ifndef SV_FLAG_HW_KEYOFF
#define SV_FLAG_HW_KEYOFF 0x80 /* the macro asked to let go of the hardware's key */
#endif
#ifndef SV_FLAG_NO_KEYWAIT
#define SV_FLAG_NO_KEYWAIT 0x100 /* mcmdSetPitch set the pitch: a sample starts without the pitch of the key, and without a wait */
#endif
#ifndef SV_FLAG_ADSR_SET
#define SV_FLAG_ADSR_SET 0x200 /* the macro gave the voice an envelope */
#endif
#ifndef SV_FLAG_PORTAMENTO
#define SV_FLAG_PORTAMENTO 0x800 /* portamento is on */
#endif
#ifndef SV_FLAG_PORTAMENTO_SET
#define SV_FLAG_PORTAMENTO_SET 0x1000 /* the macro switched portamento, and the MIDI controller for it counts no more */
#endif
#ifndef SV_FLAG_VIBRATO
#define SV_FLAG_VIBRATO 0x2000
#endif
#ifndef SV_FLAG_VIBRATO_MOD
#define SV_FLAG_VIBRATO_MOD 0x4000 /* the modulation controllers set the vibrato's depth */
#endif
#ifndef SV_FLAG_PAN_MOVE
#define SV_FLAG_PAN_MOVE 0x8000 /* the panning moves to panTarget */
#endif
#ifndef SV_FLAG_VOL_MOVE
#define SV_FLAG_VOL_MOVE 0x10000 /* the volume moves to envTarget */
#endif
#ifndef SV_FLAG_BEND_AFTER_KEYOFF
#define SV_FLAG_BEND_AFTER_KEYOFF 0x20000 /* the voice follows the pitch bend while SV_FLAG_PLAYING (0x10) is clear, too */
#endif
#ifndef SV_FLAG_SCALE_REVERB
#define SV_FLAG_SCALE_REVERB 0x40000 /* the macro asked to scale the reverb */
#endif
#ifndef SV_FLAG_VOLUME_SELECT
#define SV_FLAG_VOLUME_SELECT 0x100000 /* the macro chose the controllers of the volume; the next ones likewise */
#endif
#ifndef SV_FLAG_PANNING_SELECT
#define SV_FLAG_PANNING_SELECT 0x200000
#endif
#ifndef SV_FLAG_PITCHBEND_SELECT
#define SV_FLAG_PITCHBEND_SELECT 0x400000
#endif
#ifndef SV_FLAG_MODULATION_SELECT
#define SV_FLAG_MODULATION_SELECT 0x800000
#endif
#ifndef SV_FLAG_REVERB_SELECT
#define SV_FLAG_REVERB_SELECT 0x1000000
#endif
#ifndef SV_FLAG_PEDAL_SELECT
#define SV_FLAG_PEDAL_SELECT 0x2000000 /* the pedal and portamento share this bit */
#endif
#ifndef SV_FLAG_PORTAMENTO_SELECT
#define SV_FLAG_PORTAMENTO_SELECT 0x2000000
#endif

#ifndef SND_VOL_MAX
#define SND_VOL_MAX 0x7f0000 /* the greatest volume and the greatest pan, 127 as 16.16 numbers */
#endif
#ifndef SND_PAN_MAX
#define SND_PAN_MAX 0x7f0000
#endif
#ifndef MAC_CMD_SET_KEY
#define MAC_CMD_SET_KEY 0x19 /* the command of mcmdSetKey */
#endif
#ifndef PORTAMENTO_DEFAULT_TIME
#define PORTAMENTO_DEFAULT_TIME 500
#endif
#ifndef PORTAMENTO_TYPE_ALWAYS
#define PORTAMENTO_TYPE_ALWAYS 1 /* SYNTH_VOICE.portType: switching portamento on starts a glide from the channel's last key */
#endif
#ifndef SINFO_START
#define SINFO_START 0x4000ac44 /* a voice's sample information until it has a sample: key 64, 44100 Hz */
#endif

/* the controllers, as CTRL_SOURCE.midiCtrl names them */
#ifndef SND_MIDICTRL_PITCHBEND
#define SND_MIDICTRL_PITCHBEND 0x80
#endif
#ifndef SND_MIDICTRL_AFTERTOUCH
#define SND_MIDICTRL_AFTERTOUCH 0x82
#endif
#ifndef SND_MIDICTRL_SPANNING
#define SND_MIDICTRL_SPANNING 0x83 /* surround panning */
#endif
#ifndef SND_MIDICTRL_DOPPLER
#define SND_MIDICTRL_DOPPLER 0x84
#endif
#ifndef SND_MIDICTRL_LFO1
#define SND_MIDICTRL_LFO1 0xa0 /* the voice's lfo[0] */
#endif
#ifndef SND_MIDICTRL_LFO2
#define SND_MIDICTRL_LFO2 0xa1 /* the voice's lfo[1] */
#endif
#ifndef CTRL_COMBINE_SET
#define CTRL_COMBINE_SET 0 /* CTRL_SOURCE.combine: the source replaces what those before it gave */
#endif
#ifndef CTRL_SCALE_ONE
#define CTRL_SCALE_ONE 0x100 /* CTRL_SOURCE.scale: 1.0 */
#endif
#ifndef CTRL_VALUE_CENTER
#define CTRL_VALUE_CENTER 0x2000 /* the middle of a 14-bit controller: no pitch bend */
#endif
#ifndef CTRL_NUM_SOURCES
#define CTRL_NUM_SOURCES 4 /* the room in CTRL_DEST.source */
#endif

/* Starts a macro on a voice; its first step runs when macHandleActive next comes to the voice. The
   top half of id is the macro's id, its second byte the priority and its low byte the most voices the
   sound object allocId may have. step is the step to start at; vol and pan are 7-bit values, 0x80 in
   pan being surround. A key with KEY_FX_FLAG is a sound effect's: its voice gets a MIDI channel of its
   own, put back to the defaults, and midi and midiSet do not count. The voice stands alone, without
   parent or child. With makeVid it gets a public id, and that is returned, or SND_ID_ERROR where none
   is free, though the voice was started; without makeVid the voice's internal id is returned: the
   macro, the key and the voice's index. Returns SND_ID_ERROR, too, when there is no such macro or no
   voice to be had. */
uint __fastcall macStart(uint id, ushort allocId, byte key, byte vol, byte pan, byte midi, byte midiSet, ushort step,
                         ushort trackid, byte makeVid, byte vGroup)
{
    uint voice;
    byte maxVoices;
    byte prio;
    MSTEP *addr;
    ushort macroId;

    prio = (byte)(id >> 8);
    maxVoices = (byte)id;
    macroId = (ushort)(id >> 16);

    addr = dataGetMacro(macroId);
    if (addr != NULL) {
        voice = voiceAllocate(prio, maxVoices, allocId, (key & KEY_FX_FLAG) != 0);
        if (voice != SND_ID_ERROR) {
            vidRemoveVoiceReferences(&synthVoice[voice]);
            synthVoice[voice].cFlags = (synthVoice[voice].cFlags & SV_FLAG_PLAYING) | SV_FLAG_NEW;
            if (hwIsActive(voice)) {
                synthVoice[voice].cFlags |= SV_FLAG_BREAK;
            }
            synthVoice[voice].wait = 0;

            if ((key & KEY_FX_FLAG) != 0) {
                synthVoice[voice].fxFlag = 1;
                key &= 0x7f;
                inpResetMidiCtrl((byte)voice, MIDI_NONE);
                synthVoice[voice].setup.midi = (byte)voice;
                synthVoice[voice].setup.midiSet = MIDI_NONE;
            } else {
                synthVoice[voice].fxFlag = 0;
                synthVoice[voice].setup.midi = midi;
                synthVoice[voice].setup.midiSet = midiSet;
            }

            synthVoice[voice].prio = prio;
            synthVoice[voice].macroId = macroId;
            synthVoice[voice].allocId = allocId;
            synthVoice[voice].age = SV_AGE_START;
            synthVoice[voice].ageSpeed = SV_AGE_SPEED_START;
            synthVoice[voice].addr = addr;
            synthVoice[voice].curAddr = &addr[step];
            synthVoice[voice].orgNote = key;
            synthVoice[voice].curNote = key;
            synthVoice[voice].curDetune = 0;
            synthVoice[voice].setup.vol = vol;
            synthVoice[voice].setup.pan = pan;
            synthVoice[voice].setup.track = (byte)trackid;
            synthVoice[voice].callStack.addr = NULL;
            synthVoice[voice].child = SND_ID_ERROR;
            synthVoice[voice].parent = SND_ID_ERROR;
            synthVoice[voice].setupVGroup = vGroup;
            synthVoice[voice].id = macroId << 16 | key << 8 | voice;

            if (makeVid != 0) {
                return vidMakeNew(&synthVoice[voice]);
            }
            return synthVoice[voice].id;
        }
    }
    return SND_ID_ERROR;
}

/* Has the voice wait for a time, or until its key is off or its sample has ended, whichever comes
   first; returns false where there is nothing to wait for. Other commands end in it, too. */
bool __fastcall mcmdWait(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    /* para[0], bit 8: key off ends the wait, too; there is no wait at all, whatever the time, unless a
       sample plays or is about to start */
    if (((byte)(cstep->para[0] >> 8) & 1) != 0) {
        if ((svoice->cFlags & (SV_FLAG_PLAYING | SV_FLAG_START)) == 0) {
            return false;
        }
        svoice->cFlags |= SV_FLAG_WAIT_KEYOFF;
    } else {
        svoice->cFlags &= ~SV_FLAG_WAIT_KEYOFF;
    }

    /* para[0], bit 24: the sample's end ends the wait, too; there is no wait at all unless the hardware
       voice sounds or a sample is about to start */
    if (((byte)(cstep->para[0] >> 24) & 1) != 0) {
        if ((svoice->cFlags & SV_FLAG_START) == 0 && !hwIsActive(svoice->id & 0xff)) {
            return false;
        }
        svoice->cFlags |= SV_FLAG_WAIT_SAMPLE_END;
    } else {
        svoice->cFlags &= ~SV_FLAG_WAIT_SAMPLE_END;
    }

    /* para[1], upper half: the time; para[0], bit 16: a random time below it */
    if (((byte)(cstep->para[0] >> 16) & 1) != 0) {
        /* note: a time of 0 divides by 0 here */
        svoice->wait = sndRand() % (ushort)(cstep->para[1] >> 16);
    } else {
        svoice->wait = (ushort)(cstep->para[1] >> 16);
    }

    if (svoice->wait != MAC_WAIT_ENDLESS) {
        /* para[1], bit 8: the time is in milliseconds, not in ticks */
        if (((byte)(cstep->para[1] >> 8) & 1) != 0) {
            sndConvertMs((uint *)&svoice->wait);
        } else {
            sndConvertTicks((uint *)&svoice->wait, svoice);
        }
    }
    return svoice->wait != 0;
}

/* Waits as mcmdWait does, with the same operands, but always takes the time in milliseconds. */
bool __fastcall mcmdWaitMs(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    ((byte *)&cstep->para[1])[1] = 1; /* bits 8 to 15: mcmdWait's flag for milliseconds */
    return mcmdWait(svoice, cstep);
}

/* Ends the macro: the voice runs no macro any more, has priority 0, so that a sound of any priority can take
   it, and leaves its sound. The hardware voice is not touched here. */
bool __fastcall mcmdEndOfMacro(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    svoice->addr = NULL;
    svoice->prio = 0;
    vidRemoveVoiceReferences(svoice);
    svoice->id = SND_ID_ERROR;
    return true;
}

/* Ends the macro, or goes back to the step behind the last mcmdGoto. */
bool __fastcall mcmdStop(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    /* para[0], bits 8 to 15: not 0 to go back, where there was a mcmdGoto */
    if ((byte)(cstep->para[0] >> 8) == 0 || svoice->callStack.addr == NULL) {
        return mcmdEndOfMacro(svoice, cstep);
    }
    svoice->addr = svoice->callStack.addr;
    svoice->curAddr = svoice->callStack.curAddr;
    return false;
}

/* Goes on in a macro when the voice's key is at least the one given; else, or when there is no such
   macro, with the next step. */
bool __fastcall mcmdIfKey(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;

    /* para[0]: bits 8 to 15 the key, upper half the macro; para[1], lower half: the step in it */
    if (svoice->curNote >= (byte)(cstep->para[0] >> 8)) {
        addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
        if (addr != NULL) {
            svoice->addr = addr;
            svoice->curAddr = &addr[(ushort)cstep->para[1]];
        }
    }
    return false;
}

/* Goes on in a macro when the voice's volume as it is now, 0 to 127, is at least the one given; else,
   or when there is no such macro, with the next step. */
bool __fastcall mcmdIfVelocity(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;

    /* para[0]: bits 8 to 15 the volume, upper half the macro; para[1], lower half: the step in it */
    if (svoice->volume >> 16 >= (byte)(cstep->para[0] >> 8)) {
        addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
        if (addr != NULL) {
            svoice->addr = addr;
            svoice->curAddr = &addr[(ushort)cstep->para[1]];
        }
    }
    return false;
}

/* Goes on in a macro when the voice's modulation, 0 to 127, is at least the one given; else, when
   there is no such macro, or for a voice without a MIDI channel, with the next step. */
bool __fastcall mcmdIfModulation(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;
    byte modulation;

    if (svoice->midi != MIDI_NONE) {
        modulation = (byte)(inpGetModulation(svoice) >> 7);
        /* para[0]: bits 8 to 15 the modulation, upper half the macro; para[1], lower half: the step in it */
        if (modulation >= (byte)(cstep->para[0] >> 8)) {
            addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
            if (addr != NULL) {
                svoice->addr = addr;
                svoice->curAddr = &addr[(ushort)cstep->para[1]];
            }
        }
    }
    return false;
}

/* Goes on in a macro when a random number, 0 to 255, is at least the one given: always for 0, half of
   the time for 128. Else, or when there is no such macro, goes on with the next step. */
bool __fastcall mcmdIfRandom(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;

    /* note: nothing here needs a MIDI channel, yet a voice without one never takes the branch */
    if (svoice->midi != MIDI_NONE) {
        /* para[0]: bits 8 to 15 the number, upper half the macro; para[1], lower half: the step in it */
        if ((byte)sndRand() >= (byte)(cstep->para[0] >> 8)) {
            addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
            if (addr != NULL) {
                svoice->addr = addr;
                svoice->curAddr = &addr[(ushort)cstep->para[1]];
            }
        }
    }
    return false;
}

/* Goes on in another macro and keeps the place it leaves, one place for each voice, for mcmdStop to go
   back to. Ends the voice's macro when there is no such macro. */
bool __fastcall mcmdGoto(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;

    /* para[0], upper half: the macro; para[1], lower half: the step in it */
    addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
    if (addr != NULL) {
        svoice->callStack.addr = svoice->addr;
        svoice->callStack.curAddr = svoice->curAddr;
        svoice->addr = addr;
        svoice->curAddr = &addr[(ushort)cstep->para[1]];
        return false;
    }
    return mcmdEndOfMacro(svoice, cstep);
}

/* Sets where the voice goes on, once, when its key is off and the pedal does not hold it: a wait is
   broken off for it. When there is no such macro, what was set before stays. */
bool __fastcall mcmdTrapEvent(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    MSTEP *addr;

    /* para[0], upper half: the macro; para[1], lower half: the step in it */
    addr = dataGetMacro((ushort)(cstep->para[0] >> 16));
    if (addr != NULL) {
        svoice->trapEventAddr = addr;
        svoice->trapEventCurAddr = &addr[(ushort)cstep->para[1]];
    }
    return false;
}

/* Takes back what mcmdTrapEvent set. */
bool __fastcall mcmdUntrapEvent(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    svoice->trapEventCurAddr = NULL;
    svoice->trapEventAddr = NULL;
    return false;
}

/* Goes back to a step of the macro a number of times: with a count of 3 the steps between run four
   times in all. The voice has one counter, so loops cannot lie in one another. */
bool __fastcall mcmdLoop(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    if (svoice->loop == 0) {
        /* the loop starts. para[1], upper half: the count; para[0], bit 16: a random count below it */
        if (((byte)(cstep->para[0] >> 16) & 1) != 0) {
            /* note: a count of 0 divides by 0 here */
            svoice->loop = (ushort)(sndRand() % (ushort)(cstep->para[1] >> 16));
        } else {
            svoice->loop = (ushort)(cstep->para[1] >> 16);
        }
        /* note: only this first pass leaves the counter alone; the next ones count MAC_LOOP_ENDLESS
           down, and the loop ends after 65535 jumps */
        if (svoice->loop == MAC_LOOP_ENDLESS) {
            goto jump;
        }
        svoice->loop++;
    }
    svoice->loop--;
    if (svoice->loop == 0) {
        return false;
    }

jump:
    /* para[0], bit 8: the loop ends once the key is off and the pedal does not hold the voice */
    if (((byte)(cstep->para[0] >> 8) & 1) != 0 && (svoice->cFlags & SV_FLAG_PEDAL) == 0 &&
        (svoice->cFlags & SV_FLAG_KEYOFF) != 0) {
        svoice->loop = 0;
        return false;
    }
    /* para[1], lower half: the step to go back to */
    svoice->curAddr = &svoice->addr[(ushort)cstep->para[1]];
    return false;
}

/* Starts another macro on a voice of its own, as part of the same sound: at the voice's first key and
   a number of semitones from it, with the volume, panning, channel, track and volume group the voice
   has now. */
bool __fastcall mcmdPlayMacro(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    int key;
    uint id;

    /* para[0], upper half: the macro; para[1]: bits 16 to 23 the priority, bits 8 to 15 the most voices,
       lower half the step to start at */
    /* note: the most voices is also the upper byte of the step. For a step below 256 it is 0, and
       voiceAllocate takes only a voice that plays the same sound object, which this one does itself */
    id = (ushort)(cstep->para[0] >> 16) << 16 | (byte)(cstep->para[1] >> 16) << 8 | (byte)(cstep->para[1] >> 8);

    /* para[0], bits 8 to 15: the semitones, with a sign */
    key = svoice->orgNote + (sbyte)(cstep->para[0] >> 8);
    key = key < 0 ? 0 : key > 127 ? 127 : key;
    if (svoice->fxFlag != 0) {
        key |= KEY_FX_FLAG;
    }

    /* note: a child the voice had before is lost: it still has this voice as its parent, but child
       names the new one */
    svoice->child = macStart(id, svoice->allocId, (byte)key, (byte)(svoice->volume >> 16),
                             (byte)(svoice->panning >> 16), svoice->midi, svoice->midiSet, (ushort)cstep->para[1],
                             svoice->track, 0, svoice->vGroup);
    /* the test is not in the original: where no voice was started, it writes far behind the array */
    if (svoice->child != SND_ID_ERROR) {
        synthVoice[svoice->child & 0xff].parent = svoice->id;
    }
    return false;
}

/* Is meant to let go of the key of the voices that run a macro at a key. */
bool __fastcall mcmdSendKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint id;
    uint i;

    /* para[0]: bits 8 to 15 the key, upper half the macro */
    /* note: the voice's own key is added below the one given, where an id has the index of its voice.
       So only voices are found whose index has all the bits of that key: every voice for key 0, none
       for a key from 64 on */
    id = svoice->orgNote + ((byte)(cstep->para[0] >> 8) << 8);
    id |= (ushort)(cstep->para[0] >> 16) << 16;
    for (i = 0; i < voiceNum; i++) {
        if (synthVoice[i].id == (id | i)) {
            SendSingleKeyOff(id | i);
        }
    }
    return false;
}

/* Marks the key of one voice, given by its internal id, as off; its macro acts on it. The other voices
   of its sound are left alone. Returns 0, or -1 when the sound system is not active or the voice has
   another id by now. */
int __fastcall SendSingleKeyOff(uint vid)
{
    uint voice;

    if (sndActive != 0 && vid != SND_ID_ERROR) {
        voice = vid & 0xff;
        if (synthVoice[voice].id == vid) {
            synthVoice[voice].cFlags |= SV_FLAG_KEYOFF;
            return 0;
        }
    }
    return -1;
}

/* Adds to the voice's age counter, which stays within 0 to 0xffff. Of voices of the same priority a
   new sound takes the one with the lowest age. */
bool __fastcall mcmdAddAgeCounter(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    int age;
    short add;

    add = (short)(cstep->para[0] >> 16); /* para[0], upper half: what to add, with a sign */
    age = (svoice->age >> 16) + add;
    if (age < 0) {
        svoice->age = 0;
    } else if (age > 0xffff) {
        svoice->age = 0xffff0000;
    } else {
        svoice->age = age << 16;
    }
    return false;
}

/* Sets the voice's age counter. */
bool __fastcall mcmdSetAgeCounter(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    svoice->age = (ushort)(cstep->para[0] >> 16) << 16; /* para[0], upper half: the counter */
    return false;
}

/* Sets how fast the voice's age runs down: from what it is now to about 0 in the time given, or not at
   all for a time of 0. */
bool __fastcall mcmdSetAgeCounterSpeed(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint time;

    time = cstep->para[1]; /* para[1]: the time in milliseconds */
    if (time != 0) {
        /* note: only the low 16 bits are kept, too few for a high age and a time below 256 ms */
        svoice->ageSpeed = (ushort)((svoice->age >> 8) / time);
    } else {
        svoice->ageSpeed = 0;
    }
    return false;
}

/* Adds to the voice's priority, which stays within 0 to 255. */
bool __fastcall mcmdAddPriority(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    short prio;
    short add;

    add = (short)(cstep->para[0] >> 16); /* para[0], upper half: what to add, with a sign */
    prio = (short)(svoice->prio + add);
    if (prio < 0) {
        svoice->prio = 0;
    } else if (prio > 255) {
        svoice->prio = 255;
    } else {
        svoice->prio = (byte)prio;
    }
    return false;
}

/* Sets the voice's priority: a new sound of a lower one cannot take the voice. */
bool __fastcall mcmdSetPriority(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    svoice->prio = (byte)(cstep->para[0] >> 8); /* para[0], bits 8 to 15: the priority */
    return false;
}

/* Sets one of the 16 flags that the program can read with sndReadFlag. */
bool __fastcall mcmdSendFlag(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    /* para[0]: bits 8 to 15 the flag's number, bits 16 to 23 its value */
    /* the original does not keep the number below 16 here, as sndWriteFlag does */
    flagTable[(byte)(cstep->para[0] >> 8) & 0xf] = (byte)(cstep->para[0] >> 16);
    return false;
}

/* Sets how many semitones the pitch wheel bends the voice at most. */
bool __fastcall mcmdSetPitchWheelRange(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    /* para[0]: bits 16 to 23 the semitones down, bits 8 to 15 the semitones up */
    svoice->pbLowerKeyRange = (byte)(cstep->para[0] >> 16);
    svoice->pbUpperKeyRange = (byte)(cstep->para[0] >> 8);
    return false;
}

/* The end of the commands that set the voice's key, and of mcmdStartSample: makes curPitch, a whole
   number until now, a 16.16 number, and has the voice wait for the time in the step's para[1], as
   mcmdWait reads it. Returns what mcmdWait does. oldPitch, the pitch before the command, is not used. */
bool __fastcall DoKeyWait(SYNTH_VOICE *svoice, MSTEP *cstep, int oldPitch)
{
    svoice->curPitch <<= 16;
    /* a wait with none of the options in para[0]: a fixed time, which the sample's end does not cut
       short, and key off only where mcmdTrapEvent set a place to go on */
    cstep->para[0] = MAC_CMD_WAIT;
    return mcmdWait(svoice, cstep);
}

/* Returns what curDetune, in hundredths of a semitone, adds to curPitch while that has no fraction: the part of the way
   to the pitch sndPitchUpOne gives, or below 0 to that of sndPitchDownOne. */
int __fastcall CalcKeyBend(SYNTH_VOICE *svoice)
{
    int offset;
    int diff;

    if (svoice->curDetune != 0) {
        if (svoice->curDetune > 0) {
            diff = (int)((sndPitchUpOne((ushort)svoice->curPitch) & 0xffff) - svoice->curPitch);
            offset = diff * svoice->curDetune / 100;
        } else {
            diff = (int)(svoice->curPitch - (sndPitchDownOne((ushort)svoice->curPitch) & 0xffff));
            offset = diff * svoice->curDetune / 100;
        }
    } else {
        offset = 0;
    }
    return offset;
}

/*
 * Macro command 0x19: sets the voice's key and detune, and with them its pitch, and then waits as mcmdWait does.
 * Returns true when the macro has to wait.
 * para[0]: byte 1 the key, byte 2 the detune in hundredths of a semitone, signed; para[1]: the wait's, as for mcmdWait
 */
bool __fastcall mcmdSetKey(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint oldPitch;

    oldPitch = svoice->curPitch;
    svoice->curNote = (byte)(cstep->para[0] >> 8);
    svoice->curPitch = sndGetPitch((byte)svoice->curNote, svoice->sInfo) & 0xffff;
    svoice->curDetune = (sbyte)(cstep->para[0] >> 16);
    svoice->curPitch += CalcKeyBend(svoice);
    return DoKeyWait(svoice, cstep, oldPitch);
}

/*
 * Macro command 0x18: adds to the voice's key, and goes on as mcmdSetKey does.
 * para[0]: byte 1 what to add, byte 2 the detune, byte 3: 0 adds to the key the voice has now, else to the one it was
 * started with; para[1]: the wait's
 */
bool __fastcall mcmdAddKey(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint oldPitch;

    oldPitch = svoice->curPitch;
    if ((byte)(cstep->para[0] >> 24) == 0) {
        svoice->curNote += (byte)(cstep->para[0] >> 8);
    } else {
        svoice->curNote = (ushort)(svoice->orgNote + (byte)(cstep->para[0] >> 8));
    }
    /* what is added has no sign, but only the low byte of the sum counts here, so 0xff takes one off */
    svoice->curPitch = sndGetPitch((byte)svoice->curNote, svoice->sInfo) & 0xffff;
    svoice->curDetune = (sbyte)(cstep->para[0] >> 16);
    svoice->curPitch += CalcKeyBend(svoice);
    return DoKeyWait(svoice, cstep, oldPitch);
}

/*
 * Macro command 0x1a: sets the voice's key to its lastNote and something more, and goes on as mcmdSetKey does.
 * para[0]: byte 1 what to add, byte 2 the detune; para[1]: the wait's
 */
bool __fastcall mcmdLastKey(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint oldPitch;

    oldPitch = svoice->curPitch;
    svoice->curNote = (ushort)(svoice->lastNote + (byte)(cstep->para[0] >> 8));
    svoice->curPitch = sndGetPitch((byte)svoice->curNote, svoice->sInfo) & 0xffff;
    svoice->curDetune = (sbyte)(cstep->para[0] >> 16);
    svoice->curPitch += CalcKeyBend(svoice);
    return DoKeyWait(svoice, cstep, oldPitch);
}

/*
 * Macro command 0x10: gives the hardware voice a sample and asks HandleVoices, by SV_FLAG_START, to start it. Unless
 * mcmdSetPitch has set the pitch, the voice then gets the pitch of its key for this sample. Without such a sample
 * nothing happens.
 * para[0]: bytes 1 and 2 the sample's id, byte 3: 0 starts the sample at the offset, else the offset is the one for
 * volume 0, and a louder voice starts nearer to the sample's beginning; para[1]: the offset
 */
bool __fastcall mcmdStartSample(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint voice;
    uint oldPitch;

    if (dataGetSample((ushort)(cstep->para[0] >> 8), &startSample) == 0) {
        if ((byte)(cstep->para[0] >> 24) == 0) {
            startSample.offset = cstep->para[1];
        } else {
            startSample.offset = (127 - (svoice->volume >> 16)) * cstep->para[1] / 127;
        }
        if (startSample.offset >= startSample.length) {
            startSample.offset = startSample.length - 1;
        }

        voice = svoice->id & 0xff;
        /* the default envelope only where the macro has set none */
        if ((svoice->cFlags & SV_FLAG_ADSR_SET) == 0) {
            hwInitSamplePlayback(voice, &startSample, 1);
        } else {
            hwInitSamplePlayback(voice, &startSample, 0);
        }
        SetPortamentoPitch(svoice, startSample.info);
        svoice->sInfo = startSample.info;
        svoice->sAddr = startSample.addr;
        svoice->cFlags |= SV_FLAG_START;
        if ((svoice->cFlags & SV_FLAG_NO_KEYWAIT) == 0) {
            oldPitch = svoice->curPitch;
            svoice->curPitch = sndGetPitch((byte)svoice->curNote, svoice->sInfo) & 0xffff;
            svoice->curPitch += CalcKeyBend(svoice);
            /* note: para[1] is the offset here, and the wait takes it for its time: from 0x10000 on the macro waits */
            return DoKeyWait(svoice, cstep, oldPitch);
        }
    }
    return false;
}

/* Sets the pitch a portamento starts from to that of the voice's lastNote, for a sample with this key and rate, packed
   as in SAMPLE_INFO.info. */
void __fastcall SetPortamentoPitch(SYNTH_VOICE *svoice, uint sInfo)
{
    svoice->portCurPitch = sndGetPitch(svoice->lastNote, sInfo) << 16;
}

/* Macro command 0x11: puts the hardware voice into a short release, so that its sample fades out. It has no operands. */
bool __fastcall mcmdStopSample(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    (void)cstep;
    hwRelease(svoice->id & 0xff, 1);
    return false;
}

/* Macro command 0x12: asks HandleVoices to let go of the hardware voice's key, which it does once no pedal holds the
   voice. It has no operands. */
bool __fastcall mcmdKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    (void)cstep;
    svoice->cFlags |= SV_FLAG_HW_KEYOFF;
    return false;
}

/*
 * Macro command 0x1c: starts the voice's vibrato, or with a period of 0 ends it.
 * para[0]: byte 1 the depth in semitones, below 0 for a vibrato that goes down first, byte 2 the hundredths of a
 * semitone more, byte 3: with one of its two low bits set the modulation controllers scale the depth;
 * para[1]: byte 1: bit 0 is set for a period in milliseconds, else it is in ticks, bytes 2 and 3 the period
 */
bool __fastcall mcmdVibrato(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint time;
    sbyte keyRange;

    if (((byte)(cstep->para[0] >> 24) & 3) != 0) {
        svoice->cFlags |= SV_FLAG_VIBRATO_MOD;
    } else {
        svoice->cFlags &= ~SV_FLAG_VIBRATO_MOD;
    }

    time = cstep->para[1] >> 16;
    if (((byte)(cstep->para[1] >> 8) & 1) != 0) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }

    if (time != 0) {
        svoice->cFlags |= SV_FLAG_VIBRATO;
        svoice->vibPeriod = time;
        keyRange = (sbyte)(cstep->para[0] >> 8);
        svoice->vibCentRange = (byte)(cstep->para[0] >> 16);
        if (keyRange < 0) {
            svoice->vibKeyRange = (byte)-keyRange;
            /* half a turn on, where the sine goes down */
            svoice->vibCurTime = svoice->vibPeriod >> 1;
        } else {
            svoice->vibKeyRange = (byte)keyRange;
            svoice->vibCurTime = 0;
        }
    } else {
        svoice->cFlags &= ~SV_FLAG_VIBRATO;
    }
    return false;
}

/*
 * Macro command 0x50: sets the period of one of the voice's two LFOs; one that runs already starts over, and a period
 * of 0 stops it where it is.
 * para[0]: byte 1 the LFO, 0 or 1, which is not checked, bytes 2 and 3 the period in milliseconds
 */
bool __fastcall mcmdSetupLFO(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte lfo;
    uint time;

    lfo = (byte)(cstep->para[0] >> 8);
    time = cstep->para[0] >> 16;
    sndConvertMs(&time);
    if (svoice->lfo[lfo].period != 0) {
        svoice->lfo[lfo].time = 0;
    }
    svoice->lfo[lfo].period = time;
    return false;
}

/*
 * Macro command 0x1f: sets the voice's pitch by the rate to play the sample at. A sample started later in the macro
 * does not bring the pitch of the key back.
 * para[0]: bytes 1 and 2 the rate in Hz
 */
bool __fastcall mcmdSetPitch(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    svoice->cFlags |= SV_FLAG_NO_KEYWAIT;
    svoice->curPitch = salCalcPitch((ushort)(cstep->para[0] >> 8)) << 16;
    return false;
}

/*
 * Macro command 0x0c: gives the voice the envelope that lies in the curve table, which the next sample then keeps.
 * Without such a curve nothing happens.
 * para[0]: bytes 1 and 2 the curve's id
 */
bool __fastcall mcmdSetADSR(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    ADSR_INFO *curve;
    ADSR_INFO adsr;

    curve = dataGetCurve((ushort)(cstep->para[0] >> 8));
    if (curve != NULL) {
        adsr.atime = curve->atime;
        adsr.dtime = curve->dtime;
        adsr.slevel = curve->slevel;
        adsr.rtime = curve->rtime;
        hwSetADSR(svoice->id & 0xff, &adsr);
        svoice->cFlags |= SV_FLAG_ADSR_SET;
    }
    return false;
}

/*
 * Macro commands 0x1d and 0x1e: set up the voice's pitch sweep num, 0 or 1, and then wait. HandleVoices adds the step to
 * the pitch once a block and starts over with every count-th block. Returns true when the macro has to wait.
 * para[0]: byte 1 the count, 0 for no sweep, bytes 2 and 3 the step, as a rate in Hz; para[1]: the wait's, as for
 * mcmdWait
 */
bool __fastcall mcmdPitchSweep(SYNTH_VOICE *svoice, MSTEP *cstep, int num)
{
    uint delta; /* the rate, then its pitch */

    svoice->sweepOff[num] = 0;
    svoice->sweepNum[num] = (byte)(cstep->para[0] >> 8);
    svoice->sweepCnt[num] = svoice->sweepNum[num];
    delta = cstep->para[0] >> 16;
    delta = salCalcPitch(delta) & 0xffff;
    svoice->sweepAdd[num] = delta << 16;
    /* a wait for the time alone */
    cstep->para[0] = 0;
    return mcmdWait(svoice, cstep);
}

/*
 * Macro command 0x0e: sets the panning and lets it move from there.
 * para[0]: byte 1 the pan to start from, 0 to 127, bytes 2 and 3 the time of the move in milliseconds;
 * para[1]: byte 0 how far it moves, signed
 */
bool __fastcall mcmdSetPanning(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint time; /* in milliseconds */
    int width;

    svoice->cFlags |= SV_FLAG_PAN_MOVE;
    svoice->panTime = cstep->para[0] >> 16;
    time = svoice->panTime;
    sndConvertMs(&svoice->panTime);
    width = (sbyte)cstep->para[1];
    svoice->panning = (uint)(byte)(cstep->para[0] >> 8) << 16;
    svoice->panTarget = width * 0x10000 + svoice->panning;
    if (svoice->panTime != 0) {
        /* note: the division has no sign, so a move to the left gets a wrong step, but where it takes 1 ms */
        svoice->panDelta = (uint)(width * 0x10000) / time;
    } else {
        svoice->panDelta = width * 0x10000;
    }
    return false;
}

/*
 * Macro command 0x0b: sets the panning by the voice's key.
 * para[0]: byte 1 how much of the distance between the keys counts, in 128ths, signed, byte 2 the key in the middle,
 * byte 3 the pan of that key
 */
bool __fastcall mcmdSetPianoPanning(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    int pan; /* a 16.16 number: the distance from the middle key first */
    int scale;

    pan = (svoice->curNote << 16) - ((byte)(cstep->para[0] >> 16) << 16);
    scale = (sbyte)(cstep->para[0] >> 8);
    pan = pan * scale / 128;
    pan += (byte)(cstep->para[0] >> 24) << 16;
    if (pan < 0) {
        pan = 0;
    } else if (pan > SND_PAN_MAX) {
        pan = SND_PAN_MAX;
    }
    svoice->panning = pan;
    return false;
}

/* Returns the volume, a 16.16 number up to SND_VOL_MAX, as a curve of 128 bytes gives it, with the values between two
   of its points on a straight line. Only the low byte of the curve's id counts; for 0, and where there is no such
   curve, the volume comes back as it is. */
uint __fastcall TranslateVolume(uint volume, ushort curve)
{
    byte *tab;
    uint high;
    uint low;
    uint delta;

    if ((curve & 0xff) != 0) {
        tab = dataGetCurve((byte)curve);
        if (tab != NULL) {
            high = volume >> 16;
            low = volume & 0xffff;
            if (high < 127) {
                delta = (tab[high + 1] - tab[high]) * low;
                volume = ((uint)tab[high] << 16) + delta;
            } else {
                volume = (uint)tab[high] << 16;
            }
        }
    }
    return volume;
}

/*
 * Macro command 0x0d: scales the voice's volume, adds to it and takes it through a curve.
 * para[0]: byte 1 the scale, 128 for 1.0, byte 2 what to add, byte 3 the curve's id, 0 for none;
 * para[1]: byte 0 the upper byte of the curve's id, which gets lost, byte 1: 0 scales the volume the voice has now,
 * else the one it started with
 */
bool __fastcall mcmdScaleVolume(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte curve;

    if ((byte)(cstep->para[1] >> 8) == 0) {
        svoice->volume = svoice->volume * (byte)(cstep->para[0] >> 8) >> 7;
    } else {
        svoice->volume = svoice->orgVolume * (byte)(cstep->para[0] >> 8) >> 7;
    }
    svoice->volume += (uint)(byte)(cstep->para[0] >> 16) << 16;
    if (svoice->volume > SND_VOL_MAX) {
        svoice->volume = SND_VOL_MAX;
    }
    curve = (byte)(cstep->para[0] >> 24);
    /* note: the id has 16 bits and the variable 8, so this adds nothing */
    curve |= (byte)cstep->para[1] << 8;
    svoice->volume = TranslateVolume(svoice->volume, curve);
    return false;
}

/*
 * Macro command 0x0f: lets the voice's volume move to a new one, which is worked out from the volume it has now as
 * mcmdScaleVolume does.
 * para[0]: byte 1 the scale, 128 for 1.0, byte 2 what to add, byte 3 the curve's id, 0 for none;
 * para[1]: byte 0 the upper byte of the curve's id, which gets lost, byte 1: bit 0 is set for a time in milliseconds,
 * else it is in ticks, bytes 2 and 3 the time
 */
bool __fastcall mcmdEnvelope(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    int msTime;
    uint target;
    byte curve;

    svoice->envTime = cstep->para[1] >> 16;
    if (((byte)(cstep->para[1] >> 8) & 1) != 0) {
        sndConvertMs(&svoice->envTime);
    } else {
        sndConvertTicks(&svoice->envTime, svoice);
    }
    msTime = sndConvert2Ms(svoice->envTime);
    if (msTime == 0) {
        msTime = 1;
    }

    target = svoice->volume * (byte)(cstep->para[0] >> 8) >> 7;
    target += (uint)(byte)(cstep->para[0] >> 16) << 16;
    if (target > SND_VOL_MAX) {
        target = SND_VOL_MAX;
    }
    curve = (byte)(cstep->para[0] >> 24);
    /* note: as in mcmdScaleVolume, this adds nothing */
    curve |= (byte)cstep->para[1] << 8;
    target = TranslateVolume(target, curve);
    svoice->envTarget = target;
    svoice->envDelta = (int)(target - svoice->volume) / msTime;
    svoice->cFlags |= SV_FLAG_VOL_MOVE;
    return false;
}

/* Returns a time in the synthesizer's unit, 1/256 ms, in whole milliseconds. */
uint __fastcall sndConvert2Ms(uint time)
{
    return time >> 8;
}

/*
 * Macro command 0x17: sets the voice's key to a random one of a range, both its ends included. It makes the step one of
 * mcmdSetKey and runs that, without a wait.
 * para[0]: byte 1 and byte 3 the ends of the range, byte 2 the detune;
 * para[1]: byte 0: other than 0 for a random detune of up to a semitone up or down, byte 1: 0 for ends that are keys,
 * in either order, else they are the distances down and up from the voice's key
 */
bool __fastcall mcmdRandomKey(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte low;
    byte high;
    byte swap;
    byte detune;
    short lowSum;
    short highSum;

    if ((byte)(cstep->para[1] >> 8) == 0) {
        low = (byte)(cstep->para[0] >> 8);
        high = (byte)(cstep->para[0] >> 24);
        if (low > high) {
            swap = low;
            low = high;
            high = swap;
        }
    } else {
        lowSum = (short)(svoice->curNote - (byte)(cstep->para[0] >> 8));
        highSum = (short)(svoice->curNote + (byte)(cstep->para[0] >> 24));
        low = (byte)(lowSum < 0 ? 0 : lowSum > 127 ? 127 : lowSum);
        high = (byte)(highSum < 0 ? 0 : highSum > 127 ? 127 : highSum);
    }

    if ((byte)cstep->para[1] != 0) {
        detune = (byte)(sndRand() % 201 - 100);
    } else {
        detune = (byte)(cstep->para[0] >> 16);
    }

    cstep->para[0] = detune << 16 | MAC_CMD_SET_KEY | (low + sndRand() % (high - low + 1)) << 8;
    cstep->para[1] = 0;
    mcmdSetKey(svoice, cstep);
    return false;
}

/* Macro command 0x35: lets the voice follow the pitch bend all the time. Without it the voice keeps the last bend where
   its sample was not started yet, and once HandleVoices has let go of the hardware voice's key for mcmdKeyOff. It has
   no operands. */
bool __fastcall mcmdSetPitchbendAfterKeyOff(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    (void)cstep;
    svoice->cFlags |= SV_FLAG_BEND_AFTER_KEYOFF;
    return false;
}

/* Macro command 0x34: asks HandleVoices to scale the voice's reverb, which has no effect: hwScaleReverb does nothing.
   The step's operands are not read. */
bool __fastcall mcmdScaleReverb(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    (void)cstep;
    svoice->cFlags |= SV_FLAG_SCALE_REVERB;
    return false;
}

/*
 * Adds the controller a macro step names to the sources of a controller destination; one that has CTRL_NUM_SOURCES
 * already stays as it is.
 * para[0]: byte 1 the controller, bytes 2 and 3 its scale in percent, signed; para[1]: byte 0 how it goes together with
 * the sources before it, a CTRL_SOURCE.combine
 */
void __fastcall SelectSource(CTRL_DEST *dest, MSTEP *cstep)
{
    byte index;
    byte ctrl;

    if (dest->numSource < CTRL_NUM_SOURCES) {
        index = dest->numSource;
        dest->numSource++;
        ctrl = (byte)(cstep->para[0] >> 8);
        /* from 0x80 on the macros number the controllers another way */
        switch (ctrl) {
        case 0x80:
            ctrl = SND_MIDICTRL_PITCHBEND;
            break;
        case 0x81:
            ctrl = SND_MIDICTRL_AFTERTOUCH;
            break;
        case 0x82:
            ctrl = SND_MIDICTRL_LFO1;
            break;
        case 0x83:
            ctrl = SND_MIDICTRL_LFO2;
            break;
        case 0x84:
            ctrl = SND_MIDICTRL_SPANNING;
            break;
        case 0x85:
            ctrl = SND_MIDICTRL_DOPPLER;
            break;
        }
        dest->source[index].midiCtrl = ctrl;
        dest->source[index].combine = (byte)cstep->para[1];
        dest->source[index].scale = (short)((short)(cstep->para[0] >> 16) * CTRL_SCALE_ONE / 100);
    }
}

/*
 * Macro command 0x40: chooses a controller for the voice's volume. The macro's first such command, and each whose combine
 * is CTRL_COMBINE_SET, takes the place of all sources so far; another one adds a source to them.
 * para[0] and para[1]: those of SelectSource
 */
bool __fastcall mcmdVolumeSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_VOLUME_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_VOLUME_SELECT;
        svoice->inpVolume.numSource = 0;
    }
    SelectSource(&svoice->inpVolume, cstep);
    return false;
}

/* Macro command 0x41: chooses a controller for the voice's panning, as mcmdVolumeSelect does for the volume. */
bool __fastcall mcmdPanningSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_PANNING_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_PANNING_SELECT;
        svoice->inpPanning.numSource = 0;
    }
    SelectSource(&svoice->inpPanning, cstep);
    return false;
}

/* Macro command 0x42: chooses a controller for the voice's pitch bend, as mcmdVolumeSelect does for the volume. */
bool __fastcall mcmdPitchWheelSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_PITCHBEND_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_PITCHBEND_SELECT;
        svoice->inpPitchBend.numSource = 0;
    }
    SelectSource(&svoice->inpPitchBend, cstep);
    return false;
}

/* Macro command 0x43: chooses a controller for the voice's modulation, as mcmdVolumeSelect does for the volume. */
bool __fastcall mcmdModWheelSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_MODULATION_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_MODULATION_SELECT;
        svoice->inpModulation.numSource = 0;
    }
    SelectSource(&svoice->inpModulation, cstep);
    return false;
}

/* Macro command 0x44: chooses a controller for the voice's pedal, as mcmdVolumeSelect does for the volume. */
/* note: mcmdPortamentoSelect has the same flag, so behind that command the first one here can add to the default
   source in place of replacing it */
bool __fastcall mcmdPedalSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_PEDAL_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_PEDAL_SELECT;
        svoice->inpPedal.numSource = 0;
    }
    SelectSource(&svoice->inpPedal, cstep);
    return false;
}

/* Macro command 0x45: chooses a controller for the voice's portamento switch, as mcmdVolumeSelect does for the volume. */
/* note: mcmdPedalSelect has the same flag, so behind that command the first one here can add to the default
   source in place of replacing it */
bool __fastcall mcmdPortamentoSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_PORTAMENTO_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_PORTAMENTO_SELECT;
        svoice->inpPortamento.numSource = 0;
    }
    SelectSource(&svoice->inpPortamento, cstep);
    return false;
}

/* Macro command 0x46: chooses a controller for the voice's reverb, as mcmdVolumeSelect does for the volume. */
bool __fastcall mcmdReverbSelect(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    byte combine;

    combine = (byte)cstep->para[1];
    if ((svoice->cFlags & SV_FLAG_REVERB_SELECT) == 0 || combine == CTRL_COMBINE_SET) {
        svoice->cFlags |= SV_FLAG_REVERB_SELECT;
        svoice->inpReverb.numSource = 0;
    }
    SelectSource(&svoice->inpReverb, cstep);
    return false;
}

/* Gets a voice ready for portamento, when it is switched on: with PORTAMENTO_TYPE_ALWAYS the voice glides from the pitch
   of its lastNote now, else it has the pitch of its key at once, and only a later key makes it glide. Portamento is then
   recorded as on for the voice's MIDI channel. The caller sets SV_FLAG_PORTAMENTO. */
void __fastcall synthInitPortamento(SYNTH_VOICE *svoice)
{
    if (svoice->portType != PORTAMENTO_TYPE_ALWAYS) {
        svoice->portTime = svoice->portDuration;
    } else {
        svoice->portTime = 0;
    }
    svoice->portCurPitch = sndGetPitch(svoice->lastNote, svoice->sInfo) << 16;
    if (svoice->midi != MIDI_NONE) {
        inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
    }
}

/*
 * Macro command 0x1b: switches the voice's portamento, from then on without regard to the MIDI controller for it, and
 * sets the time a glide takes.
 * para[0]: byte 1: 0 for off, 1 for on, another number leaves the switch alone, byte 2 the type, a SYNTH_VOICE.portType;
 * para[1]: byte 1: bit 0 is set for a time in milliseconds, else it is in ticks, bytes 2 and 3 the time
 */
bool __fastcall mcmdPortamento(SYNTH_VOICE *svoice, MSTEP *cstep)
{
    uint time;

    svoice->portType = (byte)(cstep->para[0] >> 16);
    time = cstep->para[1] >> 16;
    if (((byte)(cstep->para[1] >> 8) & 1) != 0) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    svoice->portDuration = time;

    switch ((byte)(cstep->para[0] >> 8)) {
    case 0:
        svoice->cFlags &= ~SV_FLAG_PORTAMENTO;
        svoice->cFlags |= SV_FLAG_PORTAMENTO_SET;
        if (svoice->midi != MIDI_NONE) {
            inpSetMidiPortState(svoice->midi, svoice->midiSet, 0);
        }
        break;
    case 1:
        if ((svoice->cFlags & SV_FLAG_PORTAMENTO) == 0) {
            synthInitPortamento(svoice);
        }
        /* note: this clears all other flags, a key off and a sample's start among them; |= was probably meant */
        svoice->cFlags = SV_FLAG_PORTAMENTO | SV_FLAG_PORTAMENTO_SET;
        break;
    }
    return false;
}

/*
 * Runs a voice's macro for a block of deltaTime. A voice that is new is set up first, and a key off, once no pedal holds
 * the voice, takes the macro to the step mcmdTrapEvent named, if any. Then the steps run one after the other until one
 * returns true, to wait or because the macro is over. A macro that waits has its wait shortened, or ended where the key
 * off or the sample's end it waits for has come, and goes on with the next call after the one that brought the wait to 0.
 * The caller sees to it that the voice has a macro, in addr.
 */
void __fastcall macHandleActive(SYNTH_VOICE *svoice)
{
    bool stop;

    if ((svoice->cFlags & (SV_FLAG_BREAK | SV_FLAG_NEW)) != 0) {
        if ((svoice->cFlags & SV_FLAG_BREAK) != 0) {
            svoice->cFlags &= ~SV_FLAG_BREAK;
            hwBreak(svoice->id & 0xff);
        }

        svoice->wait -= deltaTime;
        if (svoice->wait > 0) {
            return;
        }
        svoice->wait = 0;

        if ((svoice->cFlags & SV_FLAG_STOP) == 0) {
            inpInit(svoice);
            svoice->panning = (uint)svoice->setup.pan << 16;
            svoice->volume = (uint)svoice->setup.vol << 16;
            svoice->orgVolume = svoice->volume;
            svoice->midi = svoice->setup.midi;
            svoice->midiSet = svoice->setup.midiSet;
            svoice->track = svoice->setup.track;
            if (inpGetMidiLastNote(svoice->midi, svoice->midiSet) != MIDI_NONE) {
                svoice->lastNote = inpGetMidiLastNote(svoice->midi, svoice->midiSet);
            } else {
                svoice->lastNote = (byte)svoice->orgNote;
            }
            inpSetMidiLastNote(svoice->midi, svoice->midiSet, (byte)svoice->orgNote);
            svoice->vGroup = svoice->setupVGroup;
            svoice->portTime = 0;
            /* note: in 1/256 ms this is less than 2 ms; probably 500 ms were meant */
            svoice->portDuration = PORTAMENTO_DEFAULT_TIME;
            svoice->portType = 0;
            svoice->pbLowerKeyRange = 2;
            svoice->pbUpperKeyRange = 2;
            svoice->loop = 0;
            svoice->sweepNum[0] = 0;
            svoice->sweepNum[1] = 0;
            svoice->sweepOff[0] = 0;
            svoice->sweepOff[1] = 0;
            svoice->lfo[0].period = 0;
            svoice->lfo[0].value = 0;
            svoice->lfo[1].period = 0;
            svoice->lfo[1].value = 0;
            svoice->trapEventAddr = NULL;
            svoice->trapEventCurAddr = NULL;
            svoice->sInfo = SINFO_START;
            svoice->pbLast = CTRL_VALUE_CENTER;
            svoice->curOutputVolume = 0;
            svoice->cFlags &= SV_FLAG_KEYOFF;
        } else {
            svoice->prio = 0;
            svoice->addr = NULL;
            svoice->cFlags = 0;
            return;
        }
    }

    if (svoice->trapEventCurAddr != NULL && (svoice->cFlags & SV_FLAG_PEDAL) == 0 &&
        (svoice->cFlags & SV_FLAG_KEYOFF) != 0) {
        svoice->curAddr = svoice->trapEventCurAddr;
        svoice->addr = svoice->trapEventAddr;
        svoice->wait = 0;
        svoice->trapEventCurAddr = NULL;
        svoice->trapEventAddr = NULL;
    }

    if (svoice->wait == 0) {
        do {
            /* the commands work on a copy, which some of them change */
            cstep.para[0] = svoice->curAddr->para[0];
            cstep.para[1] = svoice->curAddr->para[1];
            svoice->curAddr++;

            switch (cstep.para[0] & 0x7f) {
            case 0x00:
                stop = mcmdEndOfMacro(svoice, &cstep);
                break;
            case 0x01:
                stop = mcmdStop(svoice, &cstep);
                break;
            case 0x02:
                stop = mcmdIfKey(svoice, &cstep);
                break;
            case 0x03:
                stop = mcmdIfVelocity(svoice, &cstep);
                break;
            case MAC_CMD_WAIT:
                stop = mcmdWait(svoice, &cstep);
                break;
            case 0x05:
                stop = mcmdLoop(svoice, &cstep);
                break;
            case 0x06:
                stop = mcmdGoto(svoice, &cstep);
                break;
            case 0x07:
                stop = mcmdWaitMs(svoice, &cstep);
                break;
            case 0x08:
                stop = mcmdPlayMacro(svoice, &cstep);
                break;
            case 0x09:
                stop = mcmdSendKeyOff(svoice, &cstep);
                break;
            case 0x0a:
                stop = mcmdIfModulation(svoice, &cstep);
                break;
            case 0x0b:
                stop = mcmdSetPianoPanning(svoice, &cstep);
                break;
            case 0x0c:
                stop = mcmdSetADSR(svoice, &cstep);
                break;
            case 0x0d:
                stop = mcmdScaleVolume(svoice, &cstep);
                break;
            case 0x0e:
                stop = mcmdSetPanning(svoice, &cstep);
                break;
            case 0x0f:
                stop = mcmdEnvelope(svoice, &cstep);
                break;
            case 0x10:
                stop = mcmdStartSample(svoice, &cstep);
                break;
            case 0x11:
                stop = mcmdStopSample(svoice, &cstep);
                break;
            case 0x12:
                stop = mcmdKeyOff(svoice, &cstep);
                break;
            case 0x13:
                stop = mcmdIfRandom(svoice, &cstep);
                break;
            case 0x17:
                stop = mcmdRandomKey(svoice, &cstep);
                break;
            case 0x18:
                stop = mcmdAddKey(svoice, &cstep);
                break;
            case MAC_CMD_SET_KEY:
                stop = mcmdSetKey(svoice, &cstep);
                break;
            case 0x1a:
                stop = mcmdLastKey(svoice, &cstep);
                break;
            case 0x1b:
                stop = mcmdPortamento(svoice, &cstep);
                break;
            case 0x1c:
                stop = mcmdVibrato(svoice, &cstep);
                break;
            case 0x1d:
                stop = mcmdPitchSweep(svoice, &cstep, 0);
                break;
            case 0x1e:
                stop = mcmdPitchSweep(svoice, &cstep, 1);
                break;
            case 0x1f:
                stop = mcmdSetPitch(svoice, &cstep);
                break;
            case 0x28:
                stop = mcmdTrapEvent(svoice, &cstep);
                break;
            case 0x29:
                stop = mcmdUntrapEvent(svoice, &cstep);
                break;
            case 0x30:
                stop = mcmdAddAgeCounter(svoice, &cstep);
                break;
            case 0x31:
                stop = mcmdSetAgeCounter(svoice, &cstep);
                break;
            case 0x32:
                stop = mcmdSendFlag(svoice, &cstep);
                break;
            case 0x33:
                stop = mcmdSetPitchWheelRange(svoice, &cstep);
                break;
            case 0x34:
                stop = mcmdScaleReverb(svoice, &cstep);
                break;
            case 0x35:
                stop = mcmdSetPitchbendAfterKeyOff(svoice, &cstep);
                break;
            case 0x36:
                stop = mcmdSetPriority(svoice, &cstep);
                break;
            case 0x37:
                stop = mcmdAddPriority(svoice, &cstep);
                break;
            case 0x38:
                stop = mcmdSetAgeCounterSpeed(svoice, &cstep);
                break;
            case 0x40:
                stop = mcmdVolumeSelect(svoice, &cstep);
                break;
            case 0x41:
                stop = mcmdPanningSelect(svoice, &cstep);
                break;
            case 0x42:
                stop = mcmdPitchWheelSelect(svoice, &cstep);
                break;
            case 0x43:
                stop = mcmdModWheelSelect(svoice, &cstep);
                break;
            case 0x44:
                stop = mcmdPedalSelect(svoice, &cstep);
                break;
            case 0x45:
                stop = mcmdPortamentoSelect(svoice, &cstep);
                break;
            case 0x46:
                stop = mcmdReverbSelect(svoice, &cstep);
                break;
            case 0x50:
                stop = mcmdSetupLFO(svoice, &cstep);
                break;
            default:
                stop = false;
                break;
            }
        } while (!stop);
    } else {
        if ((svoice->cFlags & SV_FLAG_WAIT_KEYOFF) != 0 && (svoice->cFlags & SV_FLAG_PEDAL) == 0 &&
            (svoice->cFlags & SV_FLAG_KEYOFF) != 0) {
            svoice->cFlags &= ~SV_FLAG_WAIT_KEYOFF;
            svoice->wait = 0;
        }
        if ((svoice->cFlags & SV_FLAG_WAIT_SAMPLE_END) != 0 && !hwIsActive(svoice->id & 0xff)) {
            svoice->cFlags &= ~SV_FLAG_WAIT_SAMPLE_END;
            svoice->wait = 0;
        }
        if (svoice->wait != MAC_WAIT_ENDLESS) {
            svoice->wait -= deltaTime;
            if (svoice->wait < 0) {
                svoice->wait = 0;
            }
        }
    }
}
