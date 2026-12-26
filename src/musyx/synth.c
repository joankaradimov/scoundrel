#include "rs3d_decls.h"

/* The synthesizer of MusyX: it starts sounds, which are macros, or keymaps and layers that lead to
   macros, on the voices in synthVoice, and changes the volume, panning, pitch and other controllers
   of a sound effect that plays. Once for each block of the output it runs every voice's macro, works
   out the voice's pitch and volume, and moves the faders of the volume groups (synthMasterFader).
   The output's callback has synthHandle do that. The game calls the snd functions, the 3D emitters
   and the sequencer the synth functions and StartKeymap, too. */

/* no voice, or no id */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* no MIDI channel, set or track; a voice of set MIDI_NONE has its own index as its channel */
#ifndef MIDI_NONE
#define MIDI_NONE 0xff
#endif

/* synthTicksPerSecond: the entry behind those of the eight MIDI sets, for the voices without a set */
#ifndef SYNTH_DEFAULT_BPM_SET
#define SYNTH_DEFAULT_BPM_SET 8
#endif

/* SYNTH_VOICE.cFlags: the voice was just started, and its macro has not run yet: its MIDI channel
   and set are still in setup */
#ifndef SV_FLAG_NEW
#define SV_FLAG_NEW 0x2
#endif

/* SYNTH_VOICE.cFlags: the key is off */
#ifndef SV_FLAG_KEYOFF
#define SV_FLAG_KEYOFF 0x8
#endif

/* SYNTH_VOICE.cFlags: the voice's sample was started, and its hardware voice has not been keyed off */
#ifndef SV_FLAG_PLAYING
#define SV_FLAG_PLAYING 0x10
#endif

/* SYNTH_VOICE.cFlags: portamento is on */
#ifndef SV_FLAG_PORTAMENTO
#define SV_FLAG_PORTAMENTO 0x800
#endif

/* SYNTH_VOICE.cFlags: the pedal holds the voice, whether its key is off or not */
#ifndef SV_FLAG_PEDAL
#define SV_FLAG_PEDAL 0x4000000
#endif

/* what the top two bits of a sound object's 16-bit id say it is */
#ifndef SNDOBJ_KIND_MASK
#define SNDOBJ_KIND_MASK 0xc000
#endif
#ifndef SNDOBJ_MACRO
#define SNDOBJ_MACRO 0x0000
#endif
#ifndef SNDOBJ_KEYMAP
#define SNDOBJ_KEYMAP 0x4000
#endif
#ifndef SNDOBJ_LAYER
#define SNDOBJ_LAYER 0x8000
#endif

/* KEYMAP.id, LAYER.id: the entry names no sound object */
#ifndef SNDOBJ_NONE
#define SNDOBJ_NONE 0xffff
#endif

/* a key, 0 to 127, with this bit is a sound effect's: macStart gives its voice a channel of its own */
#ifndef KEY_FX_FLAG
#define KEY_FX_FLAG 0x80
#endif

/* a panning of one byte: 0 to 127, or with this bit surround */
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef PAN_SURROUND_FLAG
#define PAN_SURROUND_FLAG 0x80
#endif

/* synthFXStart, sndFXStart: take the volume or the panning of the effect's entry in the table */
#ifndef FX_TABLE_VALUE
#define FX_TABLE_VALUE 0xff
#endif

/* the volume group of a sound effect that has been given no other */
#ifndef FX_DEFAULT_VOLGROUP
#define FX_DEFAULT_VOLGROUP 31
#endif

/* all volume groups of the sound effects; for sndFXAssignVolGroup2FXId, the default group */
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif

/* synthMasterFader.type: a group that sndFXAssignVolGroup2FXId gave to a sound effect */
#ifndef VOLGROUP_TYPE_FX_ASSIGNED
#define VOLGROUP_TYPE_FX_ASSIGNED 3
#endif

/* MIDI controllers; from 0x80 on they are the library's own */
#ifndef SND_MIDICTRL_MODULATION
#define SND_MIDICTRL_MODULATION 0x01
#endif
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#endif
#ifndef SND_MIDICTRL_PANNING
#define SND_MIDICTRL_PANNING 0x0a
#endif
#ifndef SND_MIDICTRL_MODULATION_FINE
#define SND_MIDICTRL_MODULATION_FINE 0x21
#endif
#ifndef SND_MIDICTRL_PEDAL
#define SND_MIDICTRL_PEDAL 0x40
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

#ifndef SYNTH_MAX_VOICES
#define SYNTH_MAX_VOICES 64
#endif

/* SYNTH_VOICE.cFlags: the macro asked to start the sample */
#ifndef SV_FLAG_START
#define SV_FLAG_START 0x20
#endif

/* SYNTH_VOICE.cFlags: the macro asked to let go of the hardware's key */
#ifndef SV_FLAG_HW_KEYOFF
#define SV_FLAG_HW_KEYOFF 0x80
#endif

/* SYNTH_VOICE.cFlags: the macro switched portamento, and the MIDI controller for it counts no more */
#ifndef SV_FLAG_PORTAMENTO_SET
#define SV_FLAG_PORTAMENTO_SET 0x1000
#endif

#ifndef SV_FLAG_VIBRATO
#define SV_FLAG_VIBRATO 0x2000
#endif

/* SYNTH_VOICE.cFlags: the modulation controllers set the vibrato's depth */
#ifndef SV_FLAG_VIBRATO_MOD
#define SV_FLAG_VIBRATO_MOD 0x4000
#endif

/* SYNTH_VOICE.cFlags: the panning moves to panTarget */
#ifndef SV_FLAG_PAN_MOVE
#define SV_FLAG_PAN_MOVE 0x8000
#endif

/* SYNTH_VOICE.cFlags: the volume moves to envTarget */
#ifndef SV_FLAG_VOL_MOVE
#define SV_FLAG_VOL_MOVE 0x10000
#endif

/* SYNTH_VOICE.cFlags: the voice follows the pitch bend while SV_FLAG_PLAYING is clear, too */
#ifndef SV_FLAG_BEND_AFTER_KEYOFF
#define SV_FLAG_BEND_AFTER_KEYOFF 0x20000
#endif

/* SYNTH_VOICE.cFlags: the macro asked to scale the reverb */
#ifndef SV_FLAG_SCALE_REVERB
#define SV_FLAG_SCALE_REVERB 0x40000
#endif

#ifndef SND_MIDICTRL_REVERB
#define SND_MIDICTRL_REVERB 0x5b
#endif

/* a pedal or portamento controller above this value is on */
#ifndef CTRL_SWITCH_OFF_MAX
#define CTRL_SWITCH_OFF_MAX 0x1f80
#endif

/* the middle of a 14-bit controller: no pitch bend */
#ifndef CTRL_VALUE_CENTER
#define CTRL_VALUE_CENTER 0x2000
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

/* a volume group in place of a single one: all groups of one or two kinds */
#ifndef SND_USERMUSIC_VOLGROUPS
#define SND_USERMUSIC_VOLGROUPS 0xfa
#endif

#ifndef SND_USERFX_VOLGROUPS
#define SND_USERFX_VOLGROUPS 0xfb
#endif

#ifndef SND_USERALL_VOLGROUPS
#define SND_USERALL_VOLGROUPS 0xfc
#endif

#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif

#ifndef SND_ALL_VOLGROUPS
#define SND_ALL_VOLGROUPS 0xff
#endif

/* what happens to the sequence of a volume group (SYNTHMasterFader.seqMode) when the group's fade ends */
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif

#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif

#ifndef SND_SEQVOL_PAUSE
#define SND_SEQVOL_PAUSE 2
#endif

#ifndef SND_SEQVOL_MUTE
#define SND_SEQVOL_MUTE 3
#endif

/* the entries of synthMasterFader: the volume groups, with the two master volumes among them */
#ifndef SYNTH_NUM_FADERS
#define SYNTH_NUM_FADERS 32
#endif

/* the entry of synthMasterFader that scales all voices but those of sound effects */
#ifndef SYNTH_MASTER_MUSIC
#define SYNTH_MASTER_MUSIC 21
#endif

/* the entry of synthMasterFader that scales the voices of sound effects */
#ifndef SYNTH_MASTER_FX
#define SYNTH_MASTER_FX 22
#endif

/* the volume group of the first sequence; each of the SYNTH_NUM_SEQUENCES has its own, one after the other */
#ifndef SEQ_FIRST_VOLGROUP
#define SEQ_FIRST_VOLGROUP 23
#endif

#ifndef SYNTH_NUM_SEQUENCES
#define SYNTH_NUM_SEQUENCES 8
#endif

/* the kinds of volume groups (SYNTHMasterFader.type) */
#ifndef VOLGROUP_TYPE_MUSIC
#define VOLGROUP_TYPE_MUSIC 0
#endif

#ifndef VOLGROUP_TYPE_FX
#define VOLGROUP_TYPE_FX 1
#endif

/* a group that sndSeqAssignVolGroup2Track put a track in */
#ifndef VOLGROUP_TYPE_MUSIC_ASSIGNED
#define VOLGROUP_TYPE_MUSIC_ASSIGNED 2
#endif

/* a group nobody uses yet, or a master volume: of the selectors only SND_ALL_VOLGROUPS of synthPauseVolume takes it */
#ifndef VOLGROUP_TYPE_NONE
#define VOLGROUP_TYPE_NONE 4
#endif

/* Sets the tempo of a MIDI set, in beats per minute; set MIDI_NONE is the entry for the voices
   without a set. A beat has 384 ticks. */
void __fastcall synthSetBpm(uint bpm, byte set)
{
    if (set == MIDI_NONE) {
        set = SYNTH_DEFAULT_BPM_SET;
    }
    /* 1536 ticks in a whole note, which lasts 240 / bpm seconds */
    synthTicksPerSecond[set] = bpm * 1536 / 240;
}

/* Returns the ticks per second of the MIDI set a voice plays in, or those for the voices without a
   set. */
uint __fastcall synthGetTicksPerSecond(SYNTH_VOICE *svoice)
{
    return synthTicksPerSecond[svoice->midiSet == MIDI_NONE ? SYNTH_DEFAULT_BPM_SET : svoice->midiSet];
}

/* Returns the pitch a voice has now, a 16.16 number: curPitch, or while portamento is on and its time
   is not over, a pitch on the straight way from portCurPitch to curPitch. Such a call also moves the
   portamento on by deltaTime. */
uint __fastcall apply_portamento(SYNTH_VOICE *svoice)
{
    uint frac;
    uint pitch;

    if ((svoice->cFlags & SV_FLAG_PORTAMENTO) != 0) {
        if (svoice->portTime < svoice->portDuration) {
            /* the part of the way that is done, 0x10000 for all of it */
            /* note: a duration below 256, 1 ms, would divide by 0 here */
            frac = (svoice->portTime << 8) / (svoice->portDuration >> 8);
            pitch = frac * (svoice->curPitch >> 16) + (0x10000 - frac) * (svoice->portCurPitch >> 16);
            svoice->portTime += deltaTime;
        } else {
            pitch = svoice->curPitch;
        }
    } else {
        pitch = svoice->curPitch;
    }
    return pitch;
}

/* Returns the volume last worked out for the first voice of a sound, at most 0x7f00, its volume group
   and controllers included; 0 when there is no sound with the public id vid, or its macro has not run
   yet. */
ushort __fastcall synthGetVolume(uint vid)
{
    uint i;

    /* from here on vid is the internal id */
    vid = vidGetInternalId(vid);
    if (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id == vid && (synthVoice[i].cFlags & SV_FLAG_NEW) == 0) {
            return synthVoice[i].curOutputVolume;
        }
    }
    return 0;
}

/* Where portamento is recorded as on for a MIDI channel, takes the voices that sound there to a new
   key, as do_voice_portamento does, and returns their new public id. Returns SND_ID_ERROR when it is
   off, when no voice sounds there, or for channel MIDI_NONE: the caller then starts a voice. */
uint __fastcall check_portamento(byte key, byte midi, byte midiSet)
{
    uint vid;

    if (midi != MIDI_NONE && inpGetMidiPortState(midi, midiSet) != 0) {
        vid = do_voice_portamento(key & 0x7f, midi, midiSet);
        if (vid != SND_ID_ERROR) {
            return vid;
        }
    }
    return SND_ID_ERROR;
}

/* Sends every voice that sounds on a MIDI channel, its key still down or held by the pedal, from the
   pitch it has now to that of a new key, links these voices to one sound and returns its new public
   id; the public ids they had are no longer theirs. Returns SND_ID_ERROR when no voice sounds there,
   or when no public id is free. */
uint __fastcall do_voice_portamento(byte key, byte midi, byte midiSet)
{
    uint vid;
    uint i;
    uint lastVoice; /* the internal id of the sound's last voice so far */

    vid = SND_ID_ERROR;
    for (i = 0; i < voiceNum; i++) {
        if (synthVoice[i].midi == midi && synthVoice[i].midiSet == midiSet &&
            (synthVoice[i].cFlags & SV_FLAG_PLAYING) != 0 &&
            ((synthVoice[i].cFlags & SV_FLAG_KEYOFF) == 0 || (synthVoice[i].cFlags & SV_FLAG_PEDAL) != 0) &&
            hwIsActive(i)) {
            synthVoice[i].portCurPitch = apply_portamento(&synthVoice[i]);
            synthVoice[i].lastNote = (byte)synthVoice[i].curNote;
            synthVoice[i].curNote = key;
            synthVoice[i].portTime = 0;
            synthVoice[i].curPitch = sndGetPitch((byte)synthVoice[i].curNote, synthVoice[i].sInfo) << 16;
            vidRemoveVoiceReferences(&synthVoice[i]);
            if (vid == SND_ID_ERROR) {
                synthVoice[i].child = SND_ID_ERROR;
                synthVoice[i].parent = SND_ID_ERROR;
                vid = vidMakeNew(&synthVoice[i]);
                lastVoice = synthVoice[i].id;
            } else {
                /* note: the voice's own child stays as it was */
                synthVoice[lastVoice & 0xff].child = synthVoice[i].id;
                synthVoice[i].parent = lastVoice;
                lastVoice = synthVoice[i].id;
            }
        }
    }
    if (vid != SND_ID_ERROR) {
        /* note: i is voiceNum here, so this is the set of the record behind the last voice's, and
           not the channel's; with 64 voices it lies behind the array */
        inpSetMidiLastNote(midi, synthVoice[i].midiSet, key);
    }
    return vid;
}

/* Starts a voice for each macro a layer has for a key, links the voices to one sound and returns its
   public id, or SND_ID_ERROR when none was started. The top half of id is the layer's id, its second
   byte the priority and its low byte the most voices the object allocId may have; the entry adds to
   the key, the priority and the panning and scales the volume, 127 being all of it. The other
   parameters are macStart's. An entry that names a keymap or another layer is passed over. Where
   portamento takes voices that sound already to the key, their public id is returned at once. */
uint __fastcall StartLayer(uint id, ushort allocId, byte baseKey, byte vol, byte pan, byte midi, byte midiSet,
                           ushort step, ushort trackid, byte vGroup)
{
    ushort num;
    LAYER *layer;
    int i;
    int key;
    int layerPan;
    int prio;
    byte layerVol;
    uint vid;
    uint portaVid;
    uint macroId; /* id with the entry's macro and priority */
    uint lastVoice; /* the internal id of the sound's last voice so far */
    uint voice;

    vid = SND_ID_ERROR;
    layer = dataGetLayer((ushort)(id >> 16), &num);
    if (layer != NULL) {
        for (i = 0; i < num; i++) {
            if (layer[i].id != SNDOBJ_NONE && layer[i].keyLow <= (baseKey & 0x7f) &&
                layer[i].keyHigh >= (baseKey & 0x7f)) {
                key = (baseKey & 0x7f) + layer[i].transpose;
                key = key > 127 ? 127 : key < 0 ? 0 : key;

                portaVid = check_portamento((byte)key, midi, midiSet);
                if (portaVid != SND_ID_ERROR) {
                    return portaVid;
                }

                if ((layer[i].panning & PAN_SURROUND_FLAG) == 0) {
                    layerPan = layer[i].panning - SND_PAN_CENTER;
                    layerPan += pan;
                    layerPan = layerPan < 0 ? 0 : layerPan > 127 ? 127 : layerPan;
                } else {
                    layerPan = PAN_SURROUND_FLAG;
                }

                layerVol = (byte)(vol * layer[i].volume / 127);

                prio = id >> 8 & 0xff;
                prio += layer[i].prioOffset;
                prio = prio > 255 ? 255 : prio < 0 ? 0 : prio;

                macroId = id & 0xff;
                macroId |= prio << 8;
                macroId |= layer[i].id << 16;

                switch (layer[i].id & SNDOBJ_KIND_MASK) {
                case SNDOBJ_MACRO:
                    if (vid == SND_ID_ERROR) {
                        lastVoice = macStart(macroId, allocId, (byte)(key | (baseKey & KEY_FX_FLAG)), layerVol,
                                             (byte)layerPan, midi, midiSet, step, trackid, 0, vGroup);
                        if (lastVoice != SND_ID_ERROR) {
                            vid = vidMakeNew(&synthVoice[lastVoice & 0xff]);
                        }
                    } else {
                        voice = macStart(macroId, allocId, (byte)(key | (baseKey & KEY_FX_FLAG)), layerVol,
                                         (byte)layerPan, midi, midiSet, step, trackid, 0, vGroup);
                        if (voice != SND_ID_ERROR) {
                            synthVoice[lastVoice & 0xff].child = voice;
                            synthVoice[voice & 0xff].parent = lastVoice;
                            lastVoice = voice;
                        }
                    }
                    break;
                }
            }
        }
    }
    return vid;
}

/* Starts a sound object, a macro, a keymap or a layer, and returns the sound's public id, or
   SND_ID_ERROR when nothing was started or no public id was free. The top half of id is the object's
   id, its second byte the priority, to which prioOffset is added, and its low byte the most voices the
   object may have. A keymap names a macro or a layer for each key, with changes to the key, the
   panning and the priority. A key with KEY_FX_FLAG starts a sound effect, for which midi and midiSet
   are MIDI_NONE. Where portamento takes voices that sound already to the key, their public id is
   returned instead. step is the macro's step to start at; trackid, a sequence's track or MIDI_NONE,
   and vGroup are those whose volumes the sound follows. */
uint __fastcall StartKeymap(uint id, byte baseKey, byte vol, byte pan, byte midi, byte midiSet, ushort step,
                            ushort trackid, byte vGroup, short prioOffset)
{
    ushort cid;
    int prio;
    uint vid;
    KEYMAP *keymap;
    byte mapKey;
    int mapPan;
    int key;

    cid = (ushort)(id >> 16);
    prio = (id >> 8 & 0xff) + prioOffset;
    prio = prio < 0 ? 0 : prio > 255 ? 255 : prio;
    id = (id & 0xffff00ff) | prio << 8;

    switch (cid & SNDOBJ_KIND_MASK) {
    case SNDOBJ_MACRO:
        vid = check_portamento(baseKey, midi, midiSet);
        if (vid != SND_ID_ERROR) {
            return vid;
        }
        return macStart(id, (ushort)(id >> 16), baseKey, vol, pan, midi, midiSet, step, trackid, 1, vGroup);

    case SNDOBJ_KEYMAP:
        keymap = dataGetKeymap(cid);
        if (keymap != NULL) {
            mapKey = baseKey & 0x7f;
            if (keymap[mapKey].id != SNDOBJ_NONE) {
                if ((keymap[mapKey].panning & PAN_SURROUND_FLAG) == 0) {
                    /* note: baseKey and not mapKey: with KEY_FX_FLAG this reads 128 entries further on,
                       behind the keymap */
                    mapPan = keymap[baseKey].panning - SND_PAN_CENTER;
                    mapPan += pan;
                    if (mapPan < 0) {
                        pan = 0;
                    } else if (mapPan > 127) {
                        pan = 127;
                    } else {
                        pan = (byte)mapPan;
                    }
                } else {
                    pan = PAN_SURROUND_FLAG;
                }

                key = (baseKey & 0x7f) + keymap[mapKey].transpose;
                key = key > 127 ? 127 : key < 0 ? 0 : key;

                prio += keymap[mapKey].prioOffset;
                prio = prio > 255 ? 255 : prio < 0 ? 0 : prio;

                id &= 0xff;
                id |= prio << 8;
                id |= keymap[mapKey].id << 16;

                if ((keymap[mapKey].id & SNDOBJ_KIND_MASK) == SNDOBJ_MACRO) {
                    vid = check_portamento((byte)key, midi, midiSet);
                    if (vid != SND_ID_ERROR) {
                        return vid;
                    }
                    return macStart(id, cid, (byte)(key | (baseKey & KEY_FX_FLAG)), vol, pan, midi, midiSet, step,
                                    trackid, 1, vGroup);
                }
                /* note: an entry that names a keymap goes this way too */
                return StartLayer(id, cid, (byte)(key | (baseKey & KEY_FX_FLAG)), vol, pan, midi, midiSet, step,
                                  trackid, vGroup);
            }
        }
        break;

    case SNDOBJ_LAYER:
        return StartLayer(id, (ushort)(id >> 16), baseKey, vol, pan, midi, midiSet, step, trackid, vGroup);
    }
    return SND_ID_ERROR;
}

/* Starts the sound effect fid with a volume and a panning, 0 to 127 each, or FX_TABLE_VALUE for the
   effect's own. Returns the sound's public id, or SND_ID_ERROR when there is no such effect or
   nothing was started. */
uint __fastcall synthFXStart(ushort fid, byte vol, byte pan)
{
    uint vid;
    FX_TAB *fx;

    vid = SND_ID_ERROR;
    fx = dataGetFX(fid);
    if (fx != NULL) {
        if (vol == FX_TABLE_VALUE) {
            vol = fx->vol;
        }
        if (pan == FX_TABLE_VALUE) {
            pan = fx->pan;
        }
        /* attr is the key the effect is played at */
        vid = StartKeymap(fx->sfxid << 16 | fx->prio << 8 | fx->maxVoices, fx->attr | KEY_FX_FLAG, vol, pan,
                          MIDI_NONE, MIDI_NONE, 0, MIDI_NONE, fx->vGroup, 0);
    }
    return vid;
}

/* synthFXStart, with the sound library's data locked meanwhile. Returns SND_ID_ERROR, too, when the
   sound system is not active. */
uint __fastcall sndFXStart(ushort fid, byte vol, byte pan)
{
    uint vid;

    vid = SND_ID_ERROR;
    if (sndActive != 0) {
        hwDisableIrq();
        vid = synthFXStart(fid, vol, pan);
        hwEnableIrq();
    }
    return vid;
}

/* Returns vid itself while there is a sound with that public id, and SND_ID_ERROR when it is gone. */
uint __fastcall sndFXCheck(uint vid)
{
    return vidGetInternalId(vid) != SND_ID_ERROR ? vid : SND_ID_ERROR;
}

/* Puts the sound effect fid into a volume group, or with SND_FX_VOLGROUPS back into the default one,
   for the sounds started from now on; those that play stay in theirs. Nothing happens when there is
   no such effect or the sound system is not active. */
void __fastcall sndFXAssignVolGroup2FXId(ushort fid, byte vGroup)
{
    FX_TAB *fx;

    if (sndActive != 0) {
        hwDisableIrq();
        fx = dataGetFX(fid);
        if (fx != NULL) {
            if (vGroup != SND_FX_VOLGROUPS) {
                fx->vGroup = vGroup;
                synthSetMusicVolumeType(vGroup, VOLGROUP_TYPE_FX_ASSIGNED);
            } else {
                fx->vGroup = FX_DEFAULT_VOLGROUP;
            }
        }
        hwEnableIrq();
    }
}

/* The functions from here to sndFXVolume set a controller of a sound effect: for each voice of the
   sound with the public id vid, on the channel that is the voice's index. A voice whose macro has not
   run yet has its MIDI set in setup only. They return 0, or -1 when they found no voice; the sndFX
   functions return -1, too, when the sound system is not active, and lock the sound library's data
   meanwhile. */

/* Sets the sustain pedal, pressed from 64 up. */
int __fastcall sndFXPedal(uint vid, byte pedal)
{
    int result;
    uint i;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        /* from here on vid is the internal id of one voice after the other */
        vid = vidGetInternalId(vid);
        while (vid != SND_ID_ERROR) {
            i = vid & 0xff;
            if (synthVoice[i].id != vid) {
                hwEnableIrq();
                return result;
            }
            if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
                inpSetMidiCtrl(SND_MIDICTRL_PEDAL, (byte)i, synthVoice[i].setup.midiSet, pedal);
            } else {
                inpSetMidiCtrl(SND_MIDICTRL_PEDAL, (byte)i, synthVoice[i].midiSet, pedal);
            }
            vid = synthVoice[i].child;
            result = 0;
        }
        hwEnableIrq();
    }
    return result;
}

/* Sets the panning, 0 to 127, which shifts the panning each voice has of its own, from its start and
   its macro: 64 leaves that as it is, and a voice started at 0 is in the center only with 127. A voice
   that plays surround does not follow. */
int __fastcall synthFXPanning(uint vid, byte pan)
{
    int result;
    uint i;

    result = -1;
    /* from here on vid is the internal id of one voice after the other */
    vid = vidGetInternalId(vid);
    while (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id != vid) {
            break;
        }
        if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
            inpSetMidiCtrl(SND_MIDICTRL_PANNING, (byte)i, synthVoice[i].setup.midiSet, pan);
        } else {
            inpSetMidiCtrl(SND_MIDICTRL_PANNING, (byte)i, synthVoice[i].midiSet, pan);
        }
        result = 0;
        vid = synthVoice[i].child;
    }
    return result;
}

/* synthFXPanning, locked. */
int __fastcall sndFXPanning(uint vid, byte pan)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthFXPanning(vid, pan);
        hwEnableIrq();
    }
    return result;
}

/* Sets the surround panning, 0 to 127. */
int __fastcall synthFXSurroundPanning(uint vid, byte span)
{
    int result;
    uint i;

    result = -1;
    /* from here on vid is the internal id of one voice after the other */
    vid = vidGetInternalId(vid);
    while (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id != vid) {
            break;
        }
        if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
            inpSetMidiCtrl(SND_MIDICTRL_SPANNING, (byte)i, synthVoice[i].setup.midiSet, span);
        } else {
            inpSetMidiCtrl(SND_MIDICTRL_SPANNING, (byte)i, synthVoice[i].midiSet, span);
        }
        result = 0;
        vid = synthVoice[i].child;
    }
    return result;
}

/* synthFXSurroundPanning, locked. */
int __fastcall sndFXSurroundPanning(uint vid, byte span)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthFXSurroundPanning(vid, span);
        hwEnableIrq();
    }
    return result;
}

/* Sets the factor the pitch is multiplied by, 0 to 0x3fff, 0x2000 being 1.0. The low 7 bits are
   stored, but inpGetMidiCtrl leaves them out. */
int __fastcall synthFXDoppler(uint vid, ushort doppler)
{
    int result;
    uint i;

    result = -1;
    /* from here on vid is the internal id of one voice after the other */
    vid = vidGetInternalId(vid);
    while (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id != vid) {
            break;
        }
        if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
            inpSetMidiCtrl(SND_MIDICTRL_DOPPLER, (byte)i, synthVoice[i].setup.midiSet, (byte)(doppler >> 7));
            inpSetMidiCtrl(SND_MIDICTRL_DOPPLER_FINE, (byte)i, synthVoice[i].setup.midiSet, doppler & 0x7f);
        } else {
            inpSetMidiCtrl(SND_MIDICTRL_DOPPLER, (byte)i, synthVoice[i].midiSet, (byte)(doppler >> 7));
            inpSetMidiCtrl(SND_MIDICTRL_DOPPLER_FINE, (byte)i, synthVoice[i].midiSet, doppler & 0x7f);
        }
        result = 0;
        vid = synthVoice[i].child;
    }
    return result;
}

/* synthFXDoppler, locked. */
int __fastcall sndFXDoppler(uint vid, ushort doppler)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthFXDoppler(vid, doppler);
        hwEnableIrq();
    }
    return result;
}

/* Sets the pitch bend, 0 to 0x3fff, 0x2000 being none. */
int __fastcall synthFXPitchBend(uint vid, ushort pb)
{
    int result;
    uint i;

    result = -1;
    /* from here on vid is the internal id of one voice after the other */
    vid = vidGetInternalId(vid);
    while (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id != vid) {
            break;
        }
        if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
            inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND, (byte)i, synthVoice[i].setup.midiSet, (byte)(pb >> 7));
            inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND_FINE, (byte)i, synthVoice[i].setup.midiSet, pb & 0x7f);
        } else {
            inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND, (byte)i, synthVoice[i].midiSet, (byte)(pb >> 7));
            inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND_FINE, (byte)i, synthVoice[i].midiSet, pb & 0x7f);
        }
        result = 0;
        vid = synthVoice[i].child;
    }
    return result;
}

/* synthFXPitchBend, locked. */
int __fastcall sndFXPitchBend(uint vid, ushort pb)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthFXPitchBend(vid, pb);
        hwEnableIrq();
    }
    return result;
}

/* Sets the modulation, 0 to 127. */
int __fastcall sndFXModulation(uint vid, byte modu)
{
    int result;
    uint i;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        /* from here on vid is the internal id of one voice after the other */
        vid = vidGetInternalId(vid);
        while (vid != SND_ID_ERROR) {
            i = vid & 0xff;
            if (synthVoice[i].id != vid) {
                hwEnableIrq();
                return result;
            }
            if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
                inpSetMidiCtrl(SND_MIDICTRL_MODULATION, (byte)i, synthVoice[i].setup.midiSet, modu);
                inpSetMidiCtrl(SND_MIDICTRL_MODULATION_FINE, (byte)i, synthVoice[i].setup.midiSet, 0);
            } else {
                inpSetMidiCtrl(SND_MIDICTRL_MODULATION, (byte)i, synthVoice[i].midiSet, modu);
                inpSetMidiCtrl(SND_MIDICTRL_MODULATION_FINE, (byte)i, synthVoice[i].midiSet, 0);
            }
            vid = synthVoice[i].child;
            result = 0;
        }
        hwEnableIrq();
    }
    return result;
}

/* Sets the volume, 0 to 127, which scales the volume each voice has of its own, from its start and its
   macro. */
int __fastcall synthFXVolume(uint vid, byte vol)
{
    int result;
    uint i;

    result = -1;
    /* from here on vid is the internal id of one voice after the other */
    vid = vidGetInternalId(vid);
    while (vid != SND_ID_ERROR) {
        i = vid & 0xff;
        if (synthVoice[i].id != vid) {
            break;
        }
        if ((synthVoice[i].cFlags & SV_FLAG_NEW) != 0) {
            inpSetMidiCtrl(SND_MIDICTRL_VOLUME, (byte)i, synthVoice[i].setup.midiSet, vol);
        } else {
            inpSetMidiCtrl(SND_MIDICTRL_VOLUME, (byte)i, synthVoice[i].midiSet, vol);
        }
        result = 0;
        vid = synthVoice[i].child;
    }
    return result;
}

/* synthFXVolume, locked. */
int __fastcall sndFXVolume(uint vid, byte vol)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthFXVolume(vid, vol);
        hwEnableIrq();
    }
    return result;
}

/*
 * Sets the reverb controller (0 to 127) of the voices of the sound with the public id vid, up to the first one that has
 * another sound by now. Returns 0, or -1 when it set none: the id is not in use, that voice is the first one, or the
 * sound system is not active.
 */
int __fastcall sndFXReverb(uint vid, byte reverb)
{
    int result;
    uint voice;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        /* from here on vid is the internal id of one voice after the other */
        vid = vidGetInternalId(vid);
        while (vid != SND_ID_ERROR) {
            voice = vid & 0xff;
            if (synthVoice[voice].id == vid) {
                /*
                 * note: the channel is the voice's index, which is right for a sound effect's voice (set MIDI_NONE)
                 * alone; a voice in a MIDI set has its channel in midi
                 */
                if ((synthVoice[voice].cFlags & SV_FLAG_NEW) != 0) {
                    inpSetMidiCtrl(SND_MIDICTRL_REVERB, (byte)voice, synthVoice[voice].setup.midiSet, reverb);
                } else {
                    inpSetMidiCtrl(SND_MIDICTRL_REVERB, (byte)voice, synthVoice[voice].midiSet, reverb);
                }
                vid = synthVoice[voice].child;
                result = 0;
            } else {
                /* the voice has another sound by now */
                hwEnableIrq();
                return result;
            }
        }
        hwEnableIrq();
    }
    return result;
}

/*
 * Lets go of the key of all voices of the sound with the public id vid: it marks them, and their macros act on it.
 * Returns 0, or -1 when it found no voice: the id is not in use, the voices have other sounds by now, or the sound
 * system is not active. It does not take the lock on the sound library's data; sndFXKeyOff does.
 */
int __fastcall synthSendKeyOff(uint vid)
{
    int result;
    uint voice;

    result = -1;
    if (sndActive != 0) {
        /* from here on vid is the internal id of one voice after the other */
        vid = vidGetInternalId(vid);
        while (vid != SND_ID_ERROR) {
            voice = vid & 0xff;
            if (synthVoice[voice].id == vid) {
                synthVoice[voice].cFlags |= SV_FLAG_KEYOFF;
                result = 0;
            }
            vid = synthVoice[voice].child;
        }
    }
    return result;
}

/* synthSendKeyOff under the lock on the sound library's data; it returns the same. */
int __fastcall sndFXKeyOff(uint vid)
{
    int result;

    result = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        result = synthSendKeyOff(vid);
        hwEnableIrq();
    }
    return result;
}

/* Turns *time from milliseconds into the synthesizer's unit of time, 1/256 ms. */
void __fastcall sndConvertMs(uint *time)
{
    *time <<= 8;
}

/* Turns *out from ticks into the synthesizer's unit of time, 1/256 ms, at the tempo svoice plays in now. */
void __fastcall sndConvertTicks(uint *out, SYNTH_VOICE *svoice)
{
    uint ticks;

    /* 32000 * 8 is 256 * 1000; the product before the division stays within 32 bits up to 134217 ticks */
    ticks = *out * 32000;
    *out = ticks / synthGetTicksPerSecond(svoice) * 8;
}

/*
 * The synthesizer's work for one block of the output, for salCallback: sets deltaTime to the time the block lasts, in
 * 1/256 ms, and runs the voices and the fades for it.
 */
void __cdecl synthHandle(void)
{
    if (outputBlockFrames != 0) {
        deltaTime = (int)(outputBlockFrames * 32000) / mixFrq * 8;
        HandleVoices();
    }
}

/*
 * Runs all voices and then all volume groups for deltaTime. A voice's macro comes first; then, unless the voice is
 * blocked, its LFOs, vibrato, pitch sweeps, pedal, portamento and moves of panning and volume go on, what the macro
 * asked of the hardware is passed on, and the hardware gets the new pitch, volume, pans and reverb. A volume group's
 * fades go on, and at the end of a fade its sequence is stopped, paused or muted where synthVolume was told so.
 */
void __cdecl HandleVoices(void)
{
    int i;
    int j;
    uint pitch;
    uint bendFrom;
    uint bendTo;
    int bend; /* the controller's value, then its distance from the center, then steps of 1/64 semitone */
    int bendFrac;
    int vibPitch;
    int vibNext;
    int vibDelta;
    int modulation;
    int pitchSum;
    int pan;
    int span;
    int vol;
    int reverb;
    byte midi;

    for (i = 0; i < voiceNum; i++) {
        if (synthVoice[i].addr != NULL) {
            macHandleActive(&synthVoice[i]);
        }

        if (synthVoice[i].block == 0) {
            for (j = 0; j < 2; j++) {
                if (synthVoice[i].lfo[j].period != 0) {
                    synthVoice[i].lfo[j].time += deltaTime;
                    /* a period is a full turn of 4096 */
                    synthVoice[i].lfo[j].value =
                        sndSin((ushort)(((synthVoice[i].lfo[j].time % synthVoice[i].lfo[j].period) << 4) /
                                        (synthVoice[i].lfo[j].period >> 8)));
                }
            }

            if ((synthVoice[i].cFlags & SV_FLAG_VIBRATO) != 0) {
                synthVoice[i].vibCurTime += deltaTime;
                synthVoice[i].vibCurOffset =
                    sndSin((ushort)(((synthVoice[i].vibCurTime % synthVoice[i].vibPeriod) << 4) /
                                    (synthVoice[i].vibPeriod >> 8)));
            }

            /* a sweep adds sweepAdd once a block, and starts over at the sweepNum-th */
            for (j = 0; j < 2; j++) {
                if (synthVoice[i].sweepNum[j] != 0) {
                    synthVoice[i].sweepCnt[j]--;
                    if (synthVoice[i].sweepCnt[j] == 0) {
                        synthVoice[i].sweepCnt[j] = synthVoice[i].sweepNum[j];
                        synthVoice[i].sweepOff[j] = 0;
                    } else {
                        synthVoice[i].sweepOff[j] += synthVoice[i].sweepAdd[j];
                    }
                }
            }

            if (synthVoice[i].midi != MIDI_NONE) {
                if (inpGetPedal(&synthVoice[i]) <= CTRL_SWITCH_OFF_MAX) {
                    synthVoice[i].cFlags &= ~SV_FLAG_PEDAL;
                } else {
                    synthVoice[i].cFlags |= SV_FLAG_PEDAL;
                }
            } else {
                synthVoice[i].cFlags &= ~SV_FLAG_PEDAL;
            }

            /* the controller switches portamento only while no sample plays, and only where the macro did not */
            if ((synthVoice[i].cFlags & SV_FLAG_PORTAMENTO_SET) == 0 && (synthVoice[i].cFlags & SV_FLAG_PLAYING) == 0 &&
                synthVoice[i].midi != MIDI_NONE) {
                if (inpGetPortamento(&synthVoice[i]) <= CTRL_SWITCH_OFF_MAX) {
                    synthVoice[i].cFlags &= ~SV_FLAG_PORTAMENTO;
                    inpSetMidiPortState(synthVoice[i].midi, synthVoice[i].midiSet, 0);
                } else {
                    if ((synthVoice[i].cFlags & SV_FLAG_PORTAMENTO) == 0) {
                        synthInitPortamento(&synthVoice[i]);
                    }
                    synthVoice[i].cFlags |= SV_FLAG_PORTAMENTO;
                }
            }

            if ((synthVoice[i].cFlags & SV_FLAG_START) != 0) {
                synthVoice[i].cFlags &= ~SV_FLAG_START;
                synthVoice[i].cFlags |= SV_FLAG_PLAYING;
                hwStart(i);
            }
            if ((synthVoice[i].cFlags & SV_FLAG_HW_KEYOFF) != 0 && (synthVoice[i].cFlags & SV_FLAG_PEDAL) == 0) {
                synthVoice[i].cFlags &= ~(SV_FLAG_HW_KEYOFF | SV_FLAG_PLAYING);
                hwKeyOff(i);
            }
            if ((synthVoice[i].cFlags & SV_FLAG_SCALE_REVERB) != 0) {
                synthVoice[i].cFlags &= ~SV_FLAG_SCALE_REVERB;
                hwScaleReverb(i);
            }

            if (synthVoice[i].age != 0) {
                /*
                 * note: the original tests for an age below 0 next, to set it to 0; the age has no sign, so an age that
                 * does not come to 0 exactly starts over from the top
                 */
                synthVoice[i].age -= synthVoice[i].ageSpeed * deltaTime;
            }

            if ((synthVoice[i].cFlags & SV_FLAG_PAN_MOVE) != 0) {
                synthVoice[i].panning =
                    synthVoice[i].panTarget - (synthVoice[i].panTime >> 8) * synthVoice[i].panDelta;
                if ((int)synthVoice[i].panning < 0) {
                    synthVoice[i].panning = 0;
                }
                if (synthVoice[i].panning > SND_PAN_MAX) {
                    synthVoice[i].panning = SND_PAN_MAX;
                }
                /*
                 * note: panTime has no sign, so the move ends only where it comes to 0 exactly; else, and for a move
                 * in no time, it starts over from the top. With a panDelta of 0 the panning then stays at its target;
                 * otherwise it runs on past it or, as the product above overflows, jumps to one of the ends
                 */
                synthVoice[i].panTime -= deltaTime;
                if (synthVoice[i].panTime == 0) {
                    synthVoice[i].cFlags &= ~SV_FLAG_PAN_MOVE;
                    synthVoice[i].panning = synthVoice[i].panTarget;
                }
            }

            /* the pitch, a 16.16 number */
            pitch = apply_portamento(&synthVoice[i]);

            /*
             * the pitch bend: before the sample starts, and after the hardware's key was let go of, the last one
             * stays, unless the macro said otherwise
             */
            if ((synthVoice[i].cFlags & (SV_FLAG_PLAYING | SV_FLAG_BEND_AFTER_KEYOFF)) != 0) {
                if (synthVoice[i].midi == MIDI_NONE) {
                    goto bend_done;
                }
                bend = inpGetPitchBend(&synthVoice[i]);
                synthVoice[i].pbLast = (ushort)bend;
            } else {
                bend = synthVoice[i].pbLast;
            }
            if (bend != CTRL_VALUE_CENTER) {
                bend -= CTRL_VALUE_CENTER;
                if (bend < 0) {
                    bend = -bend * synthVoice[i].pbLowerKeyRange;
                    bendFrac = bend & 0x7f;
                    bend >>= 7;
                    sndPitchBendDown((ushort)bend, &bendFrom, &bendTo, (ushort)(pitch >> 16));
                    pitch = bendFrom - (((bendFrom - bendTo) * bendFrac) >> 7);
                } else {
                    bend *= synthVoice[i].pbUpperKeyRange;
                    bendFrac = bend & 0x7f;
                    bend >>= 7;
                    sndPitchBendUp((ushort)bend, &bendFrom, &bendTo, (ushort)(pitch >> 16));
                    pitch = bendFrom + (((bendTo - bendFrom) * bendFrac) >> 7);
                }
                /* the bent pitch has no fraction: back to 16.16 */
                if ((int)pitch < 0) {
                    pitch = 0;
                } else if (pitch > 0xffff) {
                    pitch = 0xffff0000;
                } else {
                    pitch <<= 16;
                }
            }
        bend_done:

            if ((synthVoice[i].cFlags & SV_FLAG_VIBRATO) != 0) {
                /*
                 * vibPitch is the pitch at the vibrato's full depth: vibKeyRange semitones and vibCentRange
                 * hundredths of one away; vibDelta is the way there times the sine (4096 for 1.0)
                 */
                if (synthVoice[i].vibCurOffset < 0) {
                    vibPitch = sndPitchDown((ushort)(pitch >> 16), synthVoice[i].vibKeyRange) & 0xffff;
                    if (synthVoice[i].vibCentRange != 0) {
                        vibNext = sndPitchDownOne((ushort)vibPitch) & 0xffff;
                        vibPitch -= synthVoice[i].vibCentRange * (vibPitch - vibNext) / 100;
                    }
                    vibDelta = (synthVoice[i].vibCurOffset * ((int)(pitch >> 16) - vibPitch)) >> 12;
                } else {
                    vibPitch = sndPitchUp((ushort)(pitch >> 16), synthVoice[i].vibKeyRange) & 0xffff;
                    if (synthVoice[i].vibCentRange != 0) {
                        vibNext = sndPitchUpOne((ushort)vibPitch) & 0xffff;
                        vibPitch += (vibNext - vibPitch) * synthVoice[i].vibCentRange / 100;
                    }
                    vibDelta = (synthVoice[i].vibCurOffset * (vibPitch - (int)(pitch >> 16))) >> 12;
                }

                /* 64 is the full depth, and the modulation controllers go up to 127 */
                if ((synthVoice[i].cFlags & SV_FLAG_VIBRATO_MOD) != 0 && synthVoice[i].midi != MIDI_NONE) {
                    modulation = inpGetModulation(&synthVoice[i]) >> 7;
                } else {
                    modulation = 64;
                }
                pitchSum = (int)(pitch >> 16) + (vibDelta >> 6) * modulation;
                if (pitchSum > 0x7fff) {
                    pitch = 0x7fff0000;
                } else if (pitchSum >= 0) {
                    pitch += vibDelta * 1024 * modulation;
                } else {
                    pitch = 0;
                }
            }

            pitch += synthVoice[i].sweepOff[0] + synthVoice[i].sweepOff[1];

            /* from here on without the fraction */
            if (synthVoice[i].midi != MIDI_NONE) {
                pitch = ((pitch >> 16) * inpGetDoppler(&synthVoice[i])) >> 13;
            } else {
                pitch >>= 16;
            }
            hwSetPitch(i, pitch);

            if ((synthVoice[i].cFlags & SV_FLAG_VOL_MOVE) != 0) {
                synthVoice[i].volume =
                    synthVoice[i].envTarget - (synthVoice[i].envTime >> 8) * synthVoice[i].envDelta;
                if ((int)synthVoice[i].volume < 0) {
                    synthVoice[i].volume = 0;
                }
                if ((int)synthVoice[i].volume > SND_VOL_MAX) {
                    synthVoice[i].volume = SND_VOL_MAX;
                }
                synthVoice[i].envTime -= deltaTime;
                if ((int)synthVoice[i].envTime <= 0) {
                    synthVoice[i].cFlags &= ~SV_FLAG_VOL_MOVE;
                    synthVoice[i].volume = synthVoice[i].envTarget;
                }
            }

            pan = synthVoice[i].panning;
            midi = synthVoice[i].midi;

            /* the voice's volume, scaled by its group's two faders, the master volume, its track and its controllers */
            vol = synthVoice[i].volume;
            vol = (vol >> 7) * (synthMasterFader[synthVoice[i].vGroup].pauseVolume >> 16);
            vol = (vol >> 7) * (synthMasterFader[synthVoice[i].vGroup].volume >> 16);
            vol = (vol >> 7) *
                  (synthMasterFader[synthVoice[i].fxFlag != 0 ? SYNTH_MASTER_FX : SYNTH_MASTER_MUSIC].volume >> 16);
            if (synthVoice[i].track != MIDI_NONE) {
                vol = (vol >> 7) * synthTrackVolume[synthVoice[i].track];
            }
            if (midi != MIDI_NONE) {
                vol = (vol >> 7) * (inpGetVolume(&synthVoice[i]) >> 7);
                if (pan != SND_PAN_SURROUND) {
                    pan += ((inpGetPanning(&synthVoice[i]) >> 7) - SND_PAN_CENTER) * 0x10000;
                    pan = pan < 0 ? 0 : pan > SND_PAN_MAX ? SND_PAN_MAX : pan;
                }
                span = inpGetSurPanning(&synthVoice[i]) << 9;
                if (span > SND_PAN_MAX) {
                    span = SND_PAN_MAX;
                }
            } else {
                span = 0;
            }
            if (monoMode != 0) {
                pan = SND_PAN_CENTER << 16;
                span = 0;
            }
            if (midi != MIDI_NONE) {
                reverb = ((inpGetReverb(&synthVoice[i]) >> 7) * vol) >> 7;
                if (reverb > SND_VOL_MAX) {
                    reverb = SND_VOL_MAX;
                }
            } else {
                reverb = 0;
            }
            synthVoice[i].curOutputVolume = (ushort)(vol >> 8);
            hwSetVolume(i, vol, pan, span, reverb);
        }
    }

    for (i = 0; i < SYNTH_NUM_FADERS; i++) {
        if (synthMasterFader[i].time != 0) {
            synthMasterFader[i].volume =
                synthMasterFader[i].target - (synthMasterFader[i].time >> 8) * synthMasterFader[i].delta;
            if (synthMasterFader[i].volume < 0) {
                synthMasterFader[i].volume = 0;
            }
            synthMasterFader[i].time -= deltaTime;
            if (synthMasterFader[i].time <= 0) {
                synthMasterFader[i].volume = synthMasterFader[i].target;
                synthMasterFader[i].time = 0;
                switch (synthMasterFader[i].seqMode) {
                case SND_SEQVOL_STOP:
                    seqStop(synthMasterFader[i].seqId);
                    break;
                case SND_SEQVOL_PAUSE:
                    seqPause(synthMasterFader[i].seqId);
                    break;
                case SND_SEQVOL_MUTE:
                    seqMute(synthMasterFader[i].seqId, 0, 0);
                    break;
                }
            }
        }

        if (synthMasterFader[i].pauseTime != 0) {
            synthMasterFader[i].pauseVolume =
                synthMasterFader[i].pauseTarget - (synthMasterFader[i].pauseTime >> 8) * synthMasterFader[i].pauseDelta;
            if (synthMasterFader[i].pauseVolume < 0) {
                synthMasterFader[i].pauseVolume = 0;
            }
            synthMasterFader[i].pauseTime -= deltaTime;
            if (synthMasterFader[i].pauseTime <= 0) {
                synthMasterFader[i].pauseVolume = synthMasterFader[i].pauseTarget;
                synthMasterFader[i].pauseTime = 0;
            }
        }
    }
}

/* Stops all sequences, removes all 3D emitters and kills all voices. The sound system stays active. */
void __cdecl sndSilence(void)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqKillAllInstances();
        s3dKillAllEmitter();
        synthKillAllVoices(0);
        hwEnableIrq();
    }
}

/* Returns one of the 16 flags that sound macros can set, too (mcmdSendFlag); of num the low 4 bits count. */
byte __fastcall sndReadFlag(byte num)
{
    return flagTable[num & 0xf];
}

/* Sets one of the 16 flags that sndReadFlag returns; of num the low 4 bits count. */
void __fastcall sndWriteFlag(byte num, byte value)
{
    flagTable[num & 0xf] = value;
}

/* Switches the voices, but not the streams' ones, to mono (in the middle, no surround) or, with 0, back to stereo. */
void __fastcall sndMono(byte mono)
{
    monoMode = mono;
}

/*
 * Fades volume groups to a volume (0 to 127) in time milliseconds; 0 counts as 1. vGroup is one group, 0 to 31, which
 * is not checked, or one of the SND_..._VOLGROUPS for all groups of a kind. For one group, seqMode (SND_SEQVOL_...)
 * says what happens to the sequence seqId when the fade ends. With several, their old seqMode stays, but no
 * sequence is left for it to act on: a fade that was to stop one does so no more.
 */
void __fastcall synthVolume(uchar volume, ushort time, uchar vGroup, uchar seqMode, uint seqId)
{
    uint i;
    uint fadeTime;
    byte type;

    if (time == 0) {
        time++;
    }
    fadeTime = time;
    sndConvertMs(&fadeTime);

    switch (vGroup) {
    case SND_ALL_VOLGROUPS:
        /* note: not all: the groups of the two user kinds and those of VOLGROUP_TYPE_NONE are left out */
        for (i = 0; i < SYNTH_NUM_FADERS; i++) {
            if (synthMasterFader[i].type == VOLGROUP_TYPE_MUSIC || synthMasterFader[i].type == VOLGROUP_TYPE_FX) {
                synthMasterFader[i].target = volume << 16;
                synthMasterFader[i].time = fadeTime;
                synthMasterFader[i].delta = (synthMasterFader[i].target - synthMasterFader[i].volume) / time;
                synthMasterFader[i].seqId = SND_ID_ERROR;
            }
        }
        return;
    case SND_USERALL_VOLGROUPS:
        for (i = 0; i < SYNTH_NUM_FADERS; i++) {
            if (synthMasterFader[i].type == VOLGROUP_TYPE_MUSIC_ASSIGNED ||
                synthMasterFader[i].type == VOLGROUP_TYPE_FX_ASSIGNED) {
                synthMasterFader[i].target = volume << 16;
                synthMasterFader[i].time = fadeTime;
                synthMasterFader[i].delta = (synthMasterFader[i].target - synthMasterFader[i].volume) / time;
                synthMasterFader[i].seqId = SND_ID_ERROR;
            }
        }
        return;
    case SND_USERMUSIC_VOLGROUPS:
        type = VOLGROUP_TYPE_MUSIC_ASSIGNED;
        break;
    case SND_USERFX_VOLGROUPS:
        type = VOLGROUP_TYPE_FX_ASSIGNED;
        break;
    case SND_MUSIC_VOLGROUPS:
        type = VOLGROUP_TYPE_MUSIC;
        break;
    case SND_FX_VOLGROUPS:
        type = VOLGROUP_TYPE_FX;
        break;
    default:
        synthMasterFader[vGroup].target = volume << 16;
        synthMasterFader[vGroup].time = fadeTime;
        synthMasterFader[vGroup].delta = (synthMasterFader[vGroup].target - synthMasterFader[vGroup].volume) / time;
        synthMasterFader[vGroup].seqMode = seqMode;
        synthMasterFader[vGroup].seqId = seqId;
        return;
    }

    for (i = 0; i < SYNTH_NUM_FADERS; i++) {
        if (synthMasterFader[i].type == type) {
            synthMasterFader[i].target = volume << 16;
            synthMasterFader[i].time = fadeTime;
            synthMasterFader[i].delta = (synthMasterFader[i].target - synthMasterFader[i].volume) / time;
            synthMasterFader[i].seqId = SND_ID_ERROR;
        }
    }
}

/*
 * Fades a volume group, or all of a kind (SND_..._VOLGROUPS), to a volume (0 to 127) in time milliseconds. The
 * sequences go on when the fade ends.
 */
void __fastcall sndVolume(uchar volume, ushort time, uchar volgroup)
{
    if (sndActive != 0) {
        hwDisableIrq();
        synthVolume(volume, time, volgroup, SND_SEQVOL_CONTINUE, 0);
        hwEnableIrq();
    }
}

/*
 * Fades the master volume of the music, where music is set, and that of the sound effects, where sfx is set, to a
 * volume (0 to 127) in time milliseconds. They scale the volume groups' own volumes.
 */
void __fastcall sndMasterVolume(uchar volume, ushort time, byte music, byte sfx)
{
    if (sndActive != 0) {
        hwDisableIrq();
        if (music != 0) {
            synthVolume(volume, time, SYNTH_MASTER_MUSIC, SND_SEQVOL_CONTINUE, 0);
        }
        if (sfx != 0) {
            synthVolume(volume, time, SYNTH_MASTER_FX, SND_SEQVOL_CONTINUE, 0);
        }
        hwEnableIrq();
    }
}

/* Tells whether a volume group fades to a lower volume now; never for one of VOLGROUP_TYPE_NONE, such as a master
   volume. vGroup is not checked. */
bool __fastcall synthIsFadeOutActive(uchar vGroup)
{
    if (synthMasterFader[vGroup].type != VOLGROUP_TYPE_NONE && synthMasterFader[vGroup].time != 0 &&
        synthMasterFader[vGroup].delta < 0) {
        return true;
    }
    return false;
}

/*
 * Fades the pause volume of volume groups, a second factor beside the volume synthVolume sets, to volume (0 to 127) in
 * time milliseconds; 0 counts as 1. vGroup is one group, 0 to 31, SND_MUSIC_VOLGROUPS, SND_FX_VOLGROUPS, or
 * SND_ALL_VOLGROUPS for every group of whatever kind. note: any other number is taken for a group unchecked, those for
 * all groups of the user kinds that synthVolume knows, too.
 */
void __fastcall synthPauseVolume(uchar volume, ushort time, uchar vGroup)
{
    uint i;
    uint fadeTime;

    if (time == 0) {
        time++;
    }
    fadeTime = time;
    sndConvertMs(&fadeTime);

    switch (vGroup) {
    case SND_ALL_VOLGROUPS:
        for (i = 0; i < SYNTH_NUM_FADERS; i++) {
            synthMasterFader[i].pauseTarget = volume << 16;
            synthMasterFader[i].pauseTime = fadeTime;
            synthMasterFader[i].pauseDelta = (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVolume) / time;
        }
        break;
    case SND_MUSIC_VOLGROUPS:
        for (i = 0; i < SYNTH_NUM_FADERS; i++) {
            if (synthMasterFader[i].type == VOLGROUP_TYPE_MUSIC) {
                synthMasterFader[i].pauseTarget = volume << 16;
                synthMasterFader[i].pauseTime = fadeTime;
                synthMasterFader[i].pauseDelta =
                    (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVolume) / time;
            }
        }
        break;
    case SND_FX_VOLGROUPS:
        for (i = 0; i < SYNTH_NUM_FADERS; i++) {
            if (synthMasterFader[i].type == VOLGROUP_TYPE_FX) {
                synthMasterFader[i].pauseTarget = volume << 16;
                synthMasterFader[i].pauseTime = fadeTime;
                synthMasterFader[i].pauseDelta =
                    (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVolume) / time;
            }
        }
        break;
    default:
        synthMasterFader[vGroup].pauseTarget = volume << 16;
        synthMasterFader[vGroup].pauseTime = fadeTime;
        synthMasterFader[vGroup].pauseDelta =
            (synthMasterFader[vGroup].pauseTarget - synthMasterFader[vGroup].pauseVolume) / time;
        break;
    }
}

/* synthPauseVolume under the lock on the sound library's data; nothing happens while the sound system is not active. */
void __fastcall sndPauseVolume(uchar volume, ushort time, uchar vGroup)
{
    if (sndActive != 0) {
        hwDisableIrq();
        synthPauseVolume(volume, time, vGroup);
        hwEnableIrq();
    }
}

/*
 * Sets the kind of a volume group (VOLGROUP_TYPE_...), of music or of sound effects alike: by it synthVolume and
 * synthPauseVolume find all groups of a kind. vGroup is not checked.
 */
void __fastcall synthSetMusicVolumeType(uchar vGroup, byte type)
{
    if (sndActive != 0) {
        synthMasterFader[vGroup].type = type;
    }
}

/*
 * Tells whether no voice sounds; true, too, while the sound system is not active. No voice is given to a new sound
 * while it looks.
 */
bool __cdecl sndIsIdle(void)
{
    byte active;
    int i;

    active = 0;
    if (sndActive != 0) {
        allocBlocked = 1;
        if (hwGlobalActivity() == 0) {
            for (i = 0; i < voiceNum; i++) {
                active |= hwIsActive(i);
            }
        } else {
            active = 1;
        }
        allocBlocked = 0;
    }
    return active == 0;
}

/*
 * Puts the synthesizer into its first state, for an output of frequency frames a second: 120 beats a minute where no
 * sequence sets the tempo, stereo, no voice in use. The volume groups start silent and at full pause volume, the two
 * master volumes at full. Of the groups only the sequences' own and the sound effects' default one have a kind.
 */
void __fastcall synthInit(uint frequency)
{
    int i;

    mixFrq = frequency;
    synthInitTime = 0x2800;
    synthSetBpm(120, MIDI_NONE);
    monoMode = 0;

    for (i = 0; i < SYNTH_MAX_VOICES; i++) {
        synthVoice[i].id = SND_ID_ERROR;
        synthVoice[i].addr = NULL;
        synthVoice[i].cFlags = 0;
        synthVoice[i].age = 0;
        synthVoice[i].prio = 0;
        synthVoice[i].loop = 0;
        synthVoice[i].midi = MIDI_NONE;
        synthVoice[i].volume = 0;
        synthVoice[i].panning = 0x3f0000;
        synthVoice[i].sweepOff[0] = 0;
        synthVoice[i].sweepOff[1] = 0;
        synthVoice[i].sweepNum[0] = 0;
        synthVoice[i].sweepNum[1] = 0;
        synthVoice[i].block = 0;
        synthVoice[i].vGroup = SEQ_FIRST_VOLGROUP;
        synthVoice[i].lfo[0].period = 0;
        synthVoice[i].lfo[0].value = 0;
        synthVoice[i].lfo[1].period = 0;
        synthVoice[i].lfo[1].value = 0;
        synthVoice[i].portTime = 500;
        synthVoice[i].portType = 0;
    }

    for (i = 0; i < SYNTH_NUM_FADERS; i++) {
        synthMasterFader[i].volume = 0;
        synthMasterFader[i].target = 0;
        synthMasterFader[i].time = 0;
        synthMasterFader[i].type = VOLGROUP_TYPE_NONE;
        synthMasterFader[i].pauseVolume = SND_VOL_MAX;
    }
    synthMasterFader[FX_DEFAULT_VOLGROUP].type = VOLGROUP_TYPE_FX;
    for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
        synthMasterFader[SEQ_FIRST_VOLGROUP + i].type = VOLGROUP_TYPE_MUSIC;
    }
    synthMasterFader[SYNTH_MASTER_MUSIC].volume = SND_VOL_MAX;
    synthMasterFader[SYNTH_MASTER_FX].volume = SND_VOL_MAX;

    vidInit();
}
