#include "rs3d_decls.h"

/*
 * The sequencer of the sound library: it plays up to eight songs at once, each in an entry of seqInstance that holds
 * the song's page tables, tempo, tracks, sounding notes and a crossfade that waits for its moment. The sound output's
 * callback moves the running ones on with seqHandle; the rest starts, stops and changes them by the public id that a
 * start gives out. The seq... functions take no lock of their own, and most have an sndSeq... counterpart for the
 * game that takes the library's lock around the same work.
 */

#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* the bit of a public id that seqCrossFade sets while a crossfade waits: the id means the song still to come */
#ifndef SND_SEQ_CROSSFADE_ID
#define SND_SEQ_CROSSFADE_ID 0x80000000
#endif

#ifndef SYNTH_NUM_SEQUENCES
#define SYNTH_NUM_SEQUENCES 8
#endif

/* the volume group of the first sequence; each of the SYNTH_NUM_SEQUENCES has its own, one after the other */
#ifndef SEQ_FIRST_VOLGROUP
#define SEQ_FIRST_VOLGROUP 23
#endif
#ifndef SEQ_NUM_TRACKS
#define SEQ_NUM_TRACKS 64
#endif
#ifndef SEQ_NUM_CHANNELS
#define SEQ_NUM_CHANNELS 16
#endif

/* the MIDI channel whose programs are looked up among the drum pages */
#ifndef SEQ_DRUM_CHANNEL
#define SEQ_DRUM_CHANNEL 9
#endif

/* SEQ_INSTANCE.normTrans and drumTrans: the programs they have an entry for */
#ifndef SEQ_NUM_PROGRAMS
#define SEQ_NUM_PROGRAMS 128
#endif

/* SEQ_INSTANCE.normTrans and drumTrans: no page has this program; SEQ_PAGE.index: the end of the table */
#ifndef SEQ_PAGE_NONE
#define SEQ_PAGE_NONE 0xff
#endif

/* SEQ_INSTANCE.prg: the channel has no sound object yet, and its notes are silent */
#ifndef SEQ_PRG_NONE
#define SEQ_PRG_NONE 0xffffffff
#endif

/* SEQ_INSTANCE.mask: all tracks of one word play */
#ifndef SEQ_ALL_TRACKS
#define SEQ_ALL_TRACKS 0xffffffff
#endif

/* SEQ_INSTANCE.speed: 1.0 */
#ifndef SEQ_SPEED_NORMAL
#define SEQ_SPEED_NORMAL 0x100
#endif

/* synthTrackVolume: the full volume */
#ifndef SEQ_TRACK_VOLUME_MAX
#define SEQ_TRACK_VOLUME_MAX 127
#endif

#ifndef MIDI_NONE
#define MIDI_NONE 0xff
#endif
#ifndef SND_MIDICTRL_VOLUME
#define SND_MIDICTRL_VOLUME 0x07
#endif
#ifndef SND_MIDICTRL_PANNING
#define SND_MIDICTRL_PANNING 0x0a
#endif
#ifndef SND_MIDICTRL_REVERB
#define SND_MIDICTRL_REVERB 0x5b
#endif
#ifndef SND_MIDICTRL_CHORUS
#define SND_MIDICTRL_CHORUS 0x5d
#endif

#ifndef VOLGROUP_TYPE_MUSIC
#define VOLGROUP_TYPE_MUSIC 0
#endif

/* what happens to a sequence when the fade of its volume group ends */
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
#ifndef SND_SEQVOL_MODEMASK
#define SND_SEQVOL_MODEMASK 0xf
#endif

/* SND_PLAYPARA.flags: which of its members count */
#ifndef SND_PLAYPARA_TRACKMUTE
#define SND_PLAYPARA_TRACKMUTE 0x1 /* mask1 and mask2 */
#endif
#ifndef SND_PLAYPARA_SPEED
#define SND_PLAYPARA_SPEED 0x2 /* speed */
#endif
#ifndef SND_PLAYPARA_VOLUME
#define SND_PLAYPARA_VOLUME 0x4 /* volume, fadeInTime and volGroups */
#endif
#ifndef SND_PLAYPARA_SEQVOLDEF
#define SND_PLAYPARA_SEQVOLDEF 0x8 /* trackVolGroups */
#endif
#ifndef SND_PLAYPARA_PAUSE
#define SND_PLAYPARA_PAUSE 0x10 /* no member: the song waits for a seqContinue */
#endif

/*
 * SND_CROSSFADE.flags: what a crossfade does with the new song. PAUSENEW and MUTENEW are for a song it starts; where it
 * lets a paused one go on, seqCrossFade does not read them.
 */
#ifndef SND_CROSSFADE_PAUSENEW
#define SND_CROSSFADE_PAUSENEW 0x8 /* starts it paused */
#endif
#ifndef SND_CROSSFADE_TRACKMUTE
#define SND_CROSSFADE_TRACKMUTE 0x10 /* gives it mask1 and mask2 */
#endif
#ifndef SND_CROSSFADE_SPEED
#define SND_CROSSFADE_SPEED 0x20 /* gives it speed */
#endif
#ifndef SND_CROSSFADE_MUTENEW
#define SND_CROSSFADE_MUTENEW 0x80 /* starts it with all tracks muted */
#endif

/* a part of a song's data, by its offset from the start */
#ifndef ARR_PART
#define ARR_PART(song, type, offset) ((type *)((uchar *)(song) + (offset)))
#endif

/* the notes that all sequences share */
#ifndef SEQ_NUM_NOTES
#define SEQ_NUM_NOTES 256
#endif

/* SND_CROSSFADE.flags: what becomes of the old song when it is faded out (without either it stops) */
#ifndef SND_CROSSFADE_PAUSE
#define SND_CROSSFADE_PAUSE 0x1
#endif

#ifndef SND_CROSSFADE_MUTE
#define SND_CROSSFADE_MUTE 0x40
#endif

/* SND_CROSSFADE.flags: go on with the song newSeqId instead of starting one */
#ifndef SND_CROSSFADE_CONTINUE
#define SND_CROSSFADE_CONTINUE 0x2
#endif

/* SND_CROSSFADE.flags: wait for the sync event in the old song */
#ifndef SND_CROSSFADE_SYNC
#define SND_CROSSFADE_SYNC 0x4
#endif

/* a group that sndSeqAssignVolGroup2Track put a track in */
#ifndef VOLGROUP_TYPE_MUSIC_ASSIGNED
#define VOLGROUP_TYPE_MUSIC_ASSIGNED 2
#endif

#ifndef SND_MIDICTRL_MODULATION
#define SND_MIDICTRL_MODULATION 0x01
#endif

#ifndef SND_MIDICTRL_MODULATION_FINE
#define SND_MIDICTRL_MODULATION_FINE 0x21
#endif

#ifndef SND_MIDICTRL_PITCHBEND
#define SND_MIDICTRL_PITCHBEND 0x80
#endif

#ifndef SND_MIDICTRL_PITCHBEND_FINE
#define SND_MIDICTRL_PITCHBEND_FINE 0x81
#endif

/* a controller of the library's own, set by a song's aftertouch events */
#ifndef SND_MIDICTRL_AFTERTOUCH
#define SND_MIDICTRL_AFTERTOUCH 0x82
#endif

/* the middle of a 14-bit controller: no pitch bend */
#ifndef CTRL_VALUE_CENTER
#define CTRL_VALUE_CENTER 0x2000
#endif

/* the middle, as a pan of 0 to 127 */
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif

/* SEQ_TENTRY.pattern: no pattern, but the end of the track, or a jump back to the entry arg.loopEntry */
#ifndef SEQ_PATTERN_END
#define SEQ_PATTERN_END 0xffff
#endif

#ifndef SEQ_PATTERN_LOOP
#define SEQ_PATTERN_LOOP 0xfffe
#endif

/* SEQ_TENTRY.prgChange and volume: leave the channel's as it is */
#ifndef SEQ_TENTRY_KEEP
#define SEQ_TENTRY_KEEP 0xff
#endif

/* SEQ_MTRACK_DATA.time: behind the last tempo */
#ifndef SEQ_MTRACK_END
#define SEQ_MTRACK_END 0xffffffff
#endif

/* SEQ_NOTE_DATA.key: with this bit the event is no note; the low 7 bits are a value, and velocity says what for:
   one of the two kinds below, or with its own bit 7 the controller in its low 7 bits */
#ifndef SEQ_EVENT_NO_NOTE
#define SEQ_EVENT_NO_NOTE 0x80
#endif

#ifndef SEQ_EVENT_PROGRAM
#define SEQ_EVENT_PROGRAM 0
#endif

#ifndef SEQ_EVENT_AFTERTOUCH
#define SEQ_EVENT_AFTERTOUCH 1
#endif

#ifndef SEQ_EVENT_CONTROLLER
#define SEQ_EVENT_CONTROLLER 0x80
#endif

/* SEQ_NOTE_DATA: key and velocity both this: the end of the pattern */
#ifndef SEQ_EVENT_END
#define SEQ_EVENT_END 0xff
#endif

/* the controller (104) that is not stored: a crossfade with SND_CROSSFADE_SYNC waits for it */
#ifndef SEQ_CTRL_SYNC
#define SEQ_CTRL_SYNC 0x68
#endif

/* a pitch or modulation stream: the byte has a second one behind it, for 15 bits together */
#ifndef SEQ_STREAM_LONG
#define SEQ_STREAM_LONG 0x80
#endif

/* the ticks of a beat */
#ifndef SEQ_TICKS_PER_BEAT
#define SEQ_TICKS_PER_BEAT 384
#endif

/*
 * Starts a song in a free instance and returns its public id, or SND_ID_ERROR when all eight are in use. norm and drum
 * are the page tables of its song group, each ended by an index of SEQ_PAGE_NONE. midiSetup gives each channel its
 * first program, volume, panning, reverb and chorus; with NULL the controllers have their defaults. With NULL, and for
 * a program that has no page, the channel's program is that of the page that names the channel. para says how to play,
 * by its flags; NULL is all tracks at normal speed, at once, with the volume group's volume left as it is. The tables
 * and the song's data are used in place while the song plays.
 */
uint __fastcall seqStartPlay(SEQ_PAGE *norm, SEQ_PAGE *drum, MIDISETUP *midiSetup, SEQ_ARR *song, SND_PLAYPARA *para)
{
    uint seqId; /* the instance's index, at the end the public id */
    SEQ_INSTANCE *nseq;
    uint *trackTab;
    int i;
    int pass;
    SEQ_PAGE *pages;
    byte *transTab;
    byte page;
    byte midi;

    for (seqId = 0; seqId < SYNTH_NUM_SEQUENCES; seqId++) {
        if (seqInstance[seqId].free != 0) {
            break;
        }
    }
    if (seqId == SYNTH_NUM_SEQUENCES) {
        return SND_ID_ERROR;
    }

    nseq = &seqInstance[seqId];
    nseq->xfadePending = 0;
    nseq->normPages = norm;
    nseq->drumPages = drum;
    nseq->song = song;
    BuildTransTab(nseq->normTrans, nseq->normPages);
    BuildTransTab(nseq->drumTrans, nseq->drumPages);
    nseq->vGroup = (byte)(seqId + SEQ_FIRST_VOLGROUP);
    for (i = 0; i < SEQ_NUM_TRACKS; i++) {
        nseq->trackVolGroup[i] = nseq->vGroup;
    }

    if (para == NULL) {
        nseq->mask[0] = SEQ_ALL_TRACKS;
        nseq->mask[1] = SEQ_ALL_TRACKS;
        nseq->speed = SEQ_SPEED_NORMAL;
    } else {
        if ((para->flags & SND_PLAYPARA_TRACKMUTE) != 0) {
            nseq->mask[0] = para->mask1;
            nseq->mask[1] = para->mask2;
        } else {
            nseq->mask[0] = SEQ_ALL_TRACKS;
            nseq->mask[1] = SEQ_ALL_TRACKS;
        }
        if ((para->flags & SND_PLAYPARA_SPEED) != 0) {
            nseq->speed = para->speed;
        } else {
            nseq->speed = SEQ_SPEED_NORMAL;
        }
        if ((para->flags & SND_PLAYPARA_SEQVOLDEF) != 0) {
            for (i = 0; i < para->trackVolGroupCount; i++) {
                nseq->trackVolGroup[para->trackVolGroups[i].track] = para->trackVolGroups[i].volGroup;
                synthSetMusicVolumeType(para->trackVolGroups[i].volGroup, VOLGROUP_TYPE_MUSIC);
            }
        }
        if ((para->flags & SND_PLAYPARA_VOLUME) != 0) {
            synthVolume(para->volume, para->fadeInTime, nseq->vGroup, SND_SEQVOL_CONTINUE, 0);
            for (i = 0; i < para->volGroupCount; i++) {
                synthVolume(para->volume, para->fadeInTime, para->volGroups[i], SND_SEQVOL_CONTINUE, 0);
            }
        }
    }

    nseq->bpm = song->bpm;
    synthSetBpm(nseq->bpm, (byte)seqId);
    nseq->mtrackBase = ARR_PART(song, SEQ_MTRACK_DATA, song->mTrack);
    nseq->mtrackCur = nseq->mtrackBase;
    nseq->mtrackTimeFrac = 0;
    nseq->mtrackTime = 0;
    nseq->noLoop = 0;

    trackTab = ARR_PART(song, uint, song->tTab);
    for (i = 0; i < SEQ_NUM_TRACKS; i++) {
        /* note: there is one table for all sequences, so this sets the tracks of the other songs, too */
        synthTrackVolume[i] = SEQ_TRACK_VOLUME_MAX;
        nseq->arr[i].timeFrac = 0;
        nseq->arr[i].time = 0;
        nseq->track[i].event = NULL;
        nseq->track[i].pitchStream = NULL;
        nseq->track[i].modStream = NULL;
        if (trackTab[i] != 0) {
            nseq->arr[i].base = ARR_PART(song, void, trackTab[i]);
            nseq->arr[i].cur = nseq->arr[i].base;
        } else {
            nseq->arr[i].base = NULL;
            nseq->arr[i].cur = NULL;
        }
    }

    nseq->notes = NULL;
    nseq->keyOffNotes = NULL;
    for (i = 0; i < SEQ_NUM_CHANNELS; i++) {
        inpResetMidiCtrl((byte)i, (byte)seqId);
    }

    /* a page that names a channel is its first program; the drum pages come second, and so win over the normal ones */
    for (i = 0; i < SEQ_NUM_CHANNELS; i++) {
        nseq->prg[i] = SEQ_PRG_NONE;
    }
    pages = nseq->normPages;
    transTab = nseq->normTrans;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < SEQ_NUM_PROGRAMS; i++) {
            page = transTab[i];
            if (page != SEQ_PAGE_NONE) {
                midi = pages[page].midi;
                if (midi != MIDI_NONE) {
                    nseq->prg[midi] = pages[page].macro << 16 | pages[page].prio << 8 | pages[page].maxVoices;
                }
            }
        }
        pages = nseq->drumPages;
        transTab = nseq->drumTrans;
    }

    if (midiSetup != NULL) {
        for (i = 0; i < SEQ_NUM_CHANNELS; i++) {
            DoPrgChange(nseq, midiSetup->channel[i].program, (byte)i);
            inpSetMidiCtrl(SND_MIDICTRL_VOLUME, (byte)i, (byte)seqId, midiSetup->channel[i].volume);
            inpSetMidiCtrl(SND_MIDICTRL_PANNING, (byte)i, (byte)seqId, midiSetup->channel[i].panning);
            inpSetMidiCtrl(SND_MIDICTRL_REVERB, (byte)i, (byte)seqId, midiSetup->channel[i].reverb);
            inpSetMidiCtrl(SND_MIDICTRL_CHORUS, (byte)i, (byte)seqId, midiSetup->channel[i].chorus);
        }
    }

    nseq->loopCnt = 0;
    if (para != NULL) {
        if ((para->flags & SND_PLAYPARA_PAUSE) == 0) {
            nseq->running = 1;
        }
    } else {
        nseq->running = 1;
    }
    seqId = GetPublicId(seqId);
    nseq->free = 0;
    return seqId;
}

/*
 * Gives the instance with the index privId its public id and returns it: the next number of 31 bits that no instance in
 * use has.
 */
uint __fastcall GetPublicId(uint privId)
{
    uint id;
    uint i;

    do {
        id = nextPublicId;
        nextPublicId++;
        nextPublicId &= ~SND_SEQ_CROSSFADE_ID;
        for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
            if (seqInstance[i].free == 0 && seqInstance[i].id == id) {
                id = SND_ID_ERROR;
                break;
            }
        }
    } while (id == SND_ID_ERROR);

    seqInstance[privId].id = id;
    return id;
}

/*
 * Changes the program of the MIDI channel midi: looks prg, 0 to 127, up among the drum pages for SEQ_DRUM_CHANNEL and
 * among the normal ones for any other, and keeps the page's sound object, priority and largest number of voices for
 * the channel's next notes, in the form StartKeymap takes. Without a page for prg the old program stays.
 */
void __fastcall DoPrgChange(SEQ_INSTANCE *seq, byte prg, byte midi)
{
    if (midi != SEQ_DRUM_CHANNEL) {
        prg = seq->normTrans[prg]; /* from here on the page's place in the table */
        if (prg != SEQ_PAGE_NONE) {
            seq->prg[midi] = seq->normPages[prg].macro << 16 | seq->normPages[prg].prio << 8 |
                             seq->normPages[prg].maxVoices;
        }
    } else {
        prg = seq->drumTrans[prg]; /* from here on the page's place in the table */
        if (prg != SEQ_PAGE_NONE) {
            seq->prg[midi] = seq->drumPages[prg].macro << 16 | seq->drumPages[prg].prio << 8 |
                             seq->drumPages[prg].maxVoices;
        }
    }
}

/*
 * Fills tab, of SEQ_NUM_PROGRAMS entries, with the place in the page table of the page for each program, and
 * SEQ_PAGE_NONE where there is none. The page with an index of SEQ_PAGE_NONE ends the table; of two pages for one
 * program the later one counts.
 */
void __fastcall BuildTransTab(byte *tab, SEQ_PAGE *page)
{
    byte i;

    for (i = 0; i < SEQ_NUM_PROGRAMS; i++) {
        tab[i] = SEQ_PAGE_NONE;
    }
    for (i = 0; page->index != SEQ_PAGE_NONE; i++, page++) {
        tab[page->index] = i;
    }
}

/*
 * Returns how many times a song has gone back to its loop point since its start, or 0 when the sound system is off, no
 * song has the id, or it is the id of a crossfade that still waits.
 */
ushort __fastcall sndSeqGetLoopCnt(uint seqId)
{
    if (sndActive != 0) {
        seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
        if (seqId != SND_ID_ERROR && (seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            return seqInstance[seqId].loopCnt;
        }
    }
    return 0;
}

/*
 * Returns the index in seqInstance of the song, playing or paused, with a public id, or SND_ID_ERROR when there is
 * none. The id of a waiting crossfade finds the old song, and its SND_SEQ_CROSSFADE_ID is set in the result, too.
 */
uint __fastcall seqGetPrivateId(uint seqId)
{
    uint i;

    for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
        if (seqInstance[i].free == 0 && seqInstance[i].id == (seqId & ~SND_SEQ_CROSSFADE_ID)) {
            return i | (seqId & SND_SEQ_CROSSFADE_ID);
        }
    }
    return SND_ID_ERROR;
}

/*
 * Says whether a song, playing or paused, has the id; false while the sound system is off. For the id of a waiting
 * crossfade it is the old song that counts.
 */
bool __fastcall sndSeqGetValid(uint seqId)
{
    if (sndActive != 0) {
        return seqGetPrivateId(seqId) != SND_ID_ERROR;
    }
    return false;
}

/*
 * Pauses a song: kills the voices of its notes and forgets the notes; seqContinue lets it go on. With the id of a
 * waiting crossfade it is the new song that will start paused, if the crossfade starts one (SND_CROSSFADE_PAUSENEW);
 * nothing happens then when the old song is paused.
 */
void __fastcall seqPause(uint seqId)
{
    seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
    if (seqId != SND_ID_ERROR) {
        if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].running = 0;
                KillNotes(&seqInstance[seqId]);
                ResetNotes(&seqInstance[seqId]);
            }
        } else {
            seqId &= ~SND_SEQ_CROSSFADE_ID;
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].xfade.flags |= SND_CROSSFADE_PAUSENEW;
            }
        }
    }
}

/*
 * Gives all notes of an instance, the sounding ones and those let go of, back to freeNotes. It leaves their voices
 * alone: those who call it kill them first, with KillNotes.
 */
void __fastcall ResetNotes(SEQ_INSTANCE *si)
{
    SEQ_NOTE *note;

    note = si->notes;
    if (note != NULL) {
        while (note->next != NULL) {
            note = note->next;
        }
        if (freeNotes != NULL) {
            note->next = freeNotes;
            freeNotes->prev = note;
        }
        freeNotes = si->notes;
        si->notes = NULL;
    }

    note = si->keyOffNotes;
    if (note != NULL) {
        while (note->next != NULL) {
            note = note->next;
        }
        if (freeNotes != NULL) {
            note->next = freeNotes;
            freeNotes->prev = note;
        }
        freeNotes = si->keyOffNotes;
        si->keyOffNotes = NULL;
    }
}

/* Kills the voices of all notes of an instance, the sounding ones and those let go of. The notes stay in their lists. */
void __fastcall KillNotes(SEQ_INSTANCE *si)
{
    SEQ_NOTE *note;

    for (note = si->notes; note != NULL; note = note->next) {
        voiceKillSound(note->vid);
    }
    for (note = si->keyOffNotes; note != NULL; note = note->next) {
        voiceKillSound(note->vid);
    }
}

/* seqPause for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqPause(uint seqId)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqPause(seqId);
        hwEnableIrq();
    }
}

/*
 * Stops a song, playing or paused: kills the voices of its notes and frees its instance. With the id of a waiting
 * crossfade no new song will play, and the old one still fades out when the crossfade's moment comes; nothing happens
 * then when the old song is paused.
 */
void __fastcall seqStop(uint seqId)
{
    seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
    if (seqId != SND_ID_ERROR) {
        if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].running = 0;
                KillNotes(&seqInstance[seqId]);
                ResetNotes(&seqInstance[seqId]);
            }
            seqInstance[seqId].free = 1;
        } else {
            seqId &= ~SND_SEQ_CROSSFADE_ID;
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].xfadeNewSeqId = NULL;
            }
        }
    }
}

/* seqStop for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqStop(uint seqId)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqStop(seqId);
        hwEnableIrq();
    }
}

/* Stops all songs, the paused ones, too. */
void __cdecl seqKillAllInstances(void)
{
    uint i;

    for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
        seqStop(seqInstance[i].id);
    }
}

/*
 * Says what a song does at the end of its loop: go back to its loop point (on true, as after its start) or end.
 * Returns false, with nothing changed, when the sound system is off, no song has the id, or it is the id of a crossfade
 * that still waits.
 */
bool __fastcall sndSeqLoop(uint seqId, bool on)
{
    if (sndActive != 0) {
        seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
        if (seqId != SND_ID_ERROR && (seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            seqInstance[seqId].noLoop = !on;
            return true;
        }
    }
    return false;
}

/*
 * Sets a song's speed, which its tempo is multiplied with: SEQ_SPEED_NORMAL is 1.0. With the id of a waiting crossfade
 * the new song gets the speed.
 */
void __fastcall seqSpeed(uint seqId, ushort speed)
{
    seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
    if (seqId != SND_ID_ERROR) {
        if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            seqInstance[seqId].speed = speed;
        } else {
            seqId &= ~SND_SEQ_CROSSFADE_ID;
            seqInstance[seqId].xfade.flags |= SND_CROSSFADE_SPEED;
            seqInstance[seqId].xfade.speed = speed;
        }
    }
}

/* seqSpeed for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqSpeed(uint seqId, ushort speed)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqSpeed(seqId, speed);
        hwEnableIrq();
    }
}

/*
 * Lets a paused song go on from where it was; one that plays is left as it is. With the id of a waiting crossfade the
 * new song will not start paused (SND_CROSSFADE_PAUSENEW).
 */
void __fastcall seqContinue(uint seqId)
{
    seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
    if (seqId != SND_ID_ERROR) {
        if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            seqInstance[seqId].running = 1;
        } else {
            seqId &= ~SND_SEQ_CROSSFADE_ID;
            seqInstance[seqId].xfade.flags &= ~SND_CROSSFADE_PAUSENEW;
        }
    }
}

/* seqContinue for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqContinue(uint seqId)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqContinue(seqId);
        hwEnableIrq();
    }
}

/*
 * Says which tracks of a song start notes: bit n of mask1 is track n, bit n of mask2 track 32 + n, and a track whose
 * bit is 0 is mute. Notes that sound already end as they would have. With the id of a waiting crossfade the new song
 * gets the masks.
 */
void __fastcall seqMute(uint seqId, uint mask1, uint mask2)
{
    seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
    if (seqId != SND_ID_ERROR) {
        if ((seqId & SND_SEQ_CROSSFADE_ID) == 0) {
            seqInstance[seqId].mask[0] = mask1;
            seqInstance[seqId].mask[1] = mask2;
        } else {
            seqId &= ~SND_SEQ_CROSSFADE_ID;
            seqInstance[seqId].xfade.flags |= SND_CROSSFADE_TRACKMUTE;
            seqInstance[seqId].xfade.mask1 = mask1;
            seqInstance[seqId].xfade.mask2 = mask2;
        }
    }
}

/* seqMute for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqMute(uint seqId, uint mask1, uint mask2)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqMute(seqId, mask1, mask2);
        hwEnableIrq();
    }
}

/*
 * Fades a song to a volume, 0 to 127, in time milliseconds: its own volume group, and that of each track that was put
 * in another. mode (SND_SEQVOL_...) says what happens to the song at the end of the fade. With the id of a waiting
 * crossfade nothing fades and time is not used: the new song gets the volume and will start paused
 * (SND_SEQVOL_PAUSE), or muted (SND_SEQVOL_MUTE), where the crossfade starts one and does not let a paused one go on.
 * SND_SEQVOL_STOP leaves the volume alone, and no new song will play.
 */
void __fastcall seqVolume(byte volume, ushort time, uint seqId, byte mode)
{
    uint privId;
    uint i;

    privId = seqGetPrivateId(seqId);
    if (privId != SND_ID_ERROR) {
        if ((privId & SND_SEQ_CROSSFADE_ID) == 0) {
            synthVolume(volume, time, seqInstance[privId].vGroup, mode, seqId);
            for (i = 0; i < SEQ_NUM_TRACKS; i++) {
                if (seqInstance[privId].trackVolGroup[i] != seqInstance[privId].vGroup) {
                    synthVolume(volume, time, seqInstance[privId].trackVolGroup[i], SND_SEQVOL_CONTINUE, 0);
                }
            }
        } else {
            privId &= ~SND_SEQ_CROSSFADE_ID;
            switch (mode & SND_SEQVOL_MODEMASK) {
            case SND_SEQVOL_CONTINUE:
                seqInstance[privId].xfade.volume = volume;
                break;
            case SND_SEQVOL_STOP:
                seqInstance[privId].xfadeNewSeqId = NULL;
                break;
            case SND_SEQVOL_PAUSE:
                seqInstance[privId].xfade.flags |= SND_CROSSFADE_PAUSENEW;
                seqInstance[privId].xfade.volume = volume;
                break;
            case SND_SEQVOL_MUTE:
                seqInstance[privId].xfade.flags |= SND_CROSSFADE_MUTENEW;
                seqInstance[privId].xfade.volume = volume;
                break;
            }
        }
    }
}

/* seqVolume for the game: under the library's lock, and nothing while the sound system is off. */
void __fastcall sndSeqVolume(byte volume, ushort time, uint seqId, byte mode)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqVolume(volume, time, seqId, mode);
        hwEnableIrq();
    }
}

/* Returns the volume group of a song, or 0, a group as well, when the sound system is off or no song has the id. */
byte __fastcall sndSeqGetVolGroup(uint seqId)
{
    if (sndActive != 0) {
        seqId = seqGetPrivateId(seqId); /* from here on the instance's index */
        if (seqId != SND_ID_ERROR) {
            /*
             * note: SND_SEQ_CROSSFADE_ID is not taken off the index: the address comes out as the old song's only
             * because the bit is lost in 32 bits
             */
            return seqInstance[seqId].vGroup;
        }
    }
    return 0;
}

/* Puts a track of a song in the volume group vGroup, instead of the song's own, and makes that a
   group of the assigned music. Notes that sound already keep the group they started with. track is not
   checked. Nothing happens when the sound system is off or there is no such song. */
void __fastcall sndSeqAssignVolGroup2Track(uint seqId, byte track, byte vGroup)
{
    uint privId;

    if (sndActive != 0) {
        privId = seqGetPrivateId(seqId);
        if (privId != SND_ID_ERROR) {
            /* note: the bit of a waiting crossfade's id is not cut off: it falls out of the 32-bit
               address, and the track is one of the song that plays */
            seqInstance[privId].trackVolGroup[track] = vGroup;
            synthSetMusicVolumeType(vGroup, VOLGROUP_TYPE_MUSIC_ASSIGNED);
        }
    }
}

/* Fades the song ci->seqId out in ci->fadeOutTime milliseconds, after which it stops, pauses or goes on
   muted, and at the same time starts the song ci->sid of the group ci->sgid, or goes on with the song
   ci->newSeqId, with a fade to ci->volume in ci->fadeInTime. *new_seqId gets the new song's id, or
   SND_ID_ERROR when there is none; with new_seqId NULL the old song only fades out.
   With SND_CROSSFADE_SYNC nothing of this happens yet: the request is kept, in place of one that waits
   already, until the old song comes to its sync event. *new_seqId gets a waiting id until then, so that it
   has to stay valid, and may not be NULL.
   With the id of a crossfade that waits as ci->seqId, and no SND_CROSSFADE_SYNC, the old song does not fade now:
   seqVolume changes the request that waits, so that its new song does not play, or starts paused or muted.
   Nothing happens, and *new_seqId stays as it is, when there is no song ci->seqId. irq_call is 0 for a caller
   outside the sound library's callback, whose songs are reached through the functions that take the lock. */
void __fastcall seqCrossFade(SND_CROSSFADE *ci, uint *new_seqId, byte irq_call)
{
    uint privId;
    SND_PLAYPARA para;

    privId = seqGetPrivateId(ci->seqId);
    if (privId == SND_ID_ERROR) {
        return;
    }

    if ((ci->flags & SND_CROSSFADE_SYNC) != 0) {
        /* note: the bit of a waiting crossfade's id falls out of the address here too */
        seqInstance[privId].xfade = *ci;
        seqInstance[privId].xfadePending = 1;
        seqInstance[privId].xfadeNewSeqId = new_seqId;
        seqInstance[privId].xfade.flags &= ~SND_CROSSFADE_SYNC;
        *new_seqId = ci->seqId | SND_SEQ_CROSSFADE_ID;
        return;
    }

    if (irq_call != 0) {
        if ((ci->flags & SND_CROSSFADE_PAUSE) != 0) {
            seqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_PAUSE);
        } else if ((ci->flags & SND_CROSSFADE_MUTE) != 0) {
            seqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_MUTE);
        } else {
            seqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_STOP);
        }
    } else {
        if ((ci->flags & SND_CROSSFADE_PAUSE) != 0) {
            sndSeqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_PAUSE);
        } else if ((ci->flags & SND_CROSSFADE_MUTE) != 0) {
            sndSeqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_MUTE);
        } else {
            sndSeqVolume(0, ci->fadeOutTime, ci->seqId, SND_SEQVOL_STOP);
        }
    }

    if (new_seqId == NULL) {
        return;
    }

    if ((ci->flags & SND_CROSSFADE_CONTINUE) != 0) {
        if (seqGetPrivateId(ci->newSeqId) != SND_ID_ERROR) {
            if (irq_call != 0) {
                seqContinue(ci->newSeqId);
                seqVolume(ci->volume, ci->fadeInTime, ci->newSeqId, SND_SEQVOL_CONTINUE);
                if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) {
                    seqMute(ci->newSeqId, ci->mask1, ci->mask2);
                }
                if ((ci->flags & SND_CROSSFADE_SPEED) != 0) {
                    seqSpeed(ci->newSeqId, ci->speed);
                }
            } else {
                sndSeqContinue(ci->newSeqId);
                sndSeqVolume(ci->volume, ci->fadeInTime, ci->newSeqId, SND_SEQVOL_CONTINUE);
                if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) {
                    sndSeqMute(ci->newSeqId, ci->mask1, ci->mask2);
                }
                if ((ci->flags & SND_CROSSFADE_SPEED) != 0) {
                    sndSeqSpeed(ci->newSeqId, ci->speed);
                }
            }
            *new_seqId = ci->newSeqId;
        } else {
            *new_seqId = SND_ID_ERROR;
        }
    } else {
        para.flags = SND_PLAYPARA_VOLUME;
        if ((ci->flags & SND_CROSSFADE_PAUSENEW) != 0) {
            para.flags |= SND_PLAYPARA_PAUSE;
        }
        if ((ci->flags & SND_CROSSFADE_SPEED) != 0) {
            para.flags |= SND_PLAYPARA_SPEED;
            para.speed = ci->speed;
        }
        if ((ci->flags & SND_CROSSFADE_TRACKMUTE) != 0) {
            para.flags |= SND_PLAYPARA_TRACKMUTE;
            para.mask1 = ci->mask1;
            para.mask2 = ci->mask2;
        }
        para.fadeInTime = ci->fadeInTime;
        para.volume = ci->volume;
        para.volGroupCount = 0;

        if (irq_call != 0) {
            *new_seqId = seqPlaySong(ci->sgid, ci->sid, ci->arrfile, &para, 1);
            if (*new_seqId != SND_ID_ERROR && (ci->flags & SND_CROSSFADE_MUTENEW) != 0) {
                seqMute(*new_seqId, 0, 0);
            }
        } else {
            *new_seqId = sndSeqPlay(ci->sgid, ci->sid, ci->arrfile, &para);
            if (*new_seqId != SND_ID_ERROR && (ci->flags & SND_CROSSFADE_MUTENEW) != 0) {
                sndSeqMute(*new_seqId, 0, 0);
            }
        }
    }
}

/* Crossfades from one song to another as seqCrossFade does, under the sound library's lock. Nothing happens,
   and *new_seqId stays as it is, when the sound system is off. */
void __fastcall sndSeqCrossFade(SND_CROSSFADE *ci, uint *new_seqId)
{
    if (sndActive != 0) {
        hwDisableIrq();
        seqCrossFade(ci, new_seqId, 0);
        hwEnableIrq();
    }
}

/* Tells whether the id that a crossfade left in *new_seqId is its last: the new song's, or SND_ID_ERROR, and
   not that of a request that waits. */
bool __fastcall sndSeqCrossFadeDone(uint *new_seqId)
{
    if (*new_seqId == SND_ID_ERROR) {
        return true;
    }
    return (*new_seqId & SND_SEQ_CROSSFADE_ID) == 0;
}

/* Moves every running song on by one block of the output. A song that had no track, no pattern and no
   sounding note left in this block ends here, and its sequence is free again. salCallback calls it before
   each block it mixes. */
void __cdecl seqHandle(void)
{
    uint i;
    bool arrActive;
    bool eventActive;
    bool noteActive;

    if (outputBlockFrames != 0) {
        for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
            if (seqInstance[i].running != 0) {
                curSeq = &seqInstance[i];
                curSet = i;
                curFadeOut = synthIsFadeOutActive(seqInstance[i].vGroup);

                HandleMasterTrack();
                SetTickDelta();
                AdvanceMasterTime();
                arrActive = HandleTrackEvents();
                eventActive = HandleEvent();
                HandlePitchStream();
                HandleModStream();
                AdvanceTrackTimes();
                noteActive = HandleNotes();
                HandleKeyOffNotes();

                if (!arrActive && !eventActive && !noteActive) {
                    /* note: let-go notes whose sound goes on do not count, and none of them is given back to
                       the free ones: seqStartPlay clears the list */
                    seqInstance[i].running = 0;
                    seqInstance[i].free = 1;
                }
            }
        }
    }
}

/* Frees the current song's let-go notes whose sound has ended. */
void __cdecl HandleKeyOffNotes(void)
{
    SEQ_NOTE *note;
    SEQ_NOTE *next;

    for (note = curSeq->keyOffNotes; note != NULL; note = next) {
        next = note->next;
        if (sndFXCheck(note->vid) == SND_ID_ERROR) {
            seqFreeKeyOffNote(note);
        }
    }
}

/* Takes a note off the current song's list of let-go notes and gives it back to the free ones. */
void __fastcall seqFreeKeyOffNote(SEQ_NOTE *n)
{
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        curSeq->keyOffNotes = n->next;
    }

    n->next = freeNotes;
    if (freeNotes != NULL) {
        freeNotes->prev = n;
    }
    n->prev = NULL;
    freeNotes = n;
}

/* Plays the events of the current song's patterns that are due: notes, changes of program, aftertouch and
   controllers, and the sync event, which carries out a crossfade that waits for it. An event is due up to
   half a block ahead of its track's clock. A note of a muted track, of a channel without a program, or for
   which no SEQ_NOTE is free is left out. Returns whether any track had a pattern under way. */
bool __cdecl HandleEvent(void)
{
    SEQ_NOTE *note;
    bool active;
    byte midi;
    int trackId;
    uint prg;
    uint vid;
    int key;
    int track;
    int velocity;

    active = false;
    for (track = 0; track < SEQ_NUM_TRACKS; track++) {
        if (curSeq->track[track].event != NULL) {
            active = true;
        }

        while (curSeq->track[track].event != NULL &&
               curSeq->track[track].event->time <= curSeq->track[track].time + curSeq->tickDeltaHalf) {
            key = curSeq->track[track].event->key;
            velocity = curSeq->track[track].event->velocity;
            midi = curSeq->track[track].midi;

            if (key == SEQ_EVENT_END && velocity == SEQ_EVENT_END) {
                curSeq->track[track].event = NULL;
                continue;
            }

            if ((key & SEQ_EVENT_NO_NOTE) != 0 && velocity == SEQ_EVENT_PROGRAM) {
                DoPrgChange(curSeq, (byte)(key & 0x7f), midi);
            } else if ((key & SEQ_EVENT_NO_NOTE) != 0 && velocity == SEQ_EVENT_AFTERTOUCH) {
                DoAftertouchChange((byte)(key & 0x7f), midi);
            } else if ((key & SEQ_EVENT_NO_NOTE) != 0 && (velocity & SEQ_EVENT_CONTROLLER) != 0) {
                if ((velocity & 0x7f) == SEQ_CTRL_SYNC) {
                    if (curSeq->xfadePending != 0) {
                        seqCrossFade(&curSeq->xfade, curSeq->xfadeNewSeqId, 1);
                        curSeq->xfadePending = 0;
                    }
                } else {
                    inpSetMidiCtrl((byte)(velocity & 0x7f), midi, (byte)curSet, (byte)(key & 0x7f));
                }
            } else {
                /* note: a key with SEQ_EVENT_NO_NOTE and any other velocity comes here too, as a note: its key is
                   128 or more, and 127 unless keyOffset takes it lower */
                trackId = curSeq->track[track].trackId;
                if ((curSeq->mask[trackId / 32] & (1u << (trackId & 31))) != 0) {
                    prg = curSeq->prg[midi];
                    if (prg != SEQ_PRG_NONE) {
                        key += curSeq->track[track].keyOffset;
                        key = key > 127 ? 127 : key < 0 ? 0 : key;
                        velocity += curSeq->track[track].velOffset;
                        velocity = velocity > 127 ? 127 : velocity < 0 ? 0 : velocity;

                        note = AllocateNote();
                        if (note != NULL) {
                            /* while the song's volume fades down, to 0 or not, a note's priority is one lower */
                            vid = StartKeymap(prg, (byte)key, (byte)velocity, SND_PAN_CENTER, midi, (byte)curSet, 0,
                                              (ushort)trackId, curSeq->trackVolGroup[trackId], curFadeOut ? -1 : 0);
                            if (vid != SND_ID_ERROR) {
                                note->vid = vid;
                                note->endTime =
                                    curSeq->track[track].event->time + curSeq->track[track].event->length;
                                note->timeFrac = curSeq->track[track].timeFrac;
                                note->time = curSeq->track[track].time;
                            } else {
                                FreeNote(note);
                            }
                        }
                    }
                }
            }
            curSeq->track[track].event++;
        }
    }
    return active;
}

/* Takes a free note and puts it first in the current song's list of sounding notes. Returns NULL when none
   is free. */
SEQ_NOTE *__cdecl AllocateNote(void)
{
    SEQ_NOTE *note;

    note = freeNotes;
    if (note != NULL) {
        freeNotes = freeNotes->next;
        if (freeNotes != NULL) {
            freeNotes->prev = NULL;
        }

        note->prev = NULL;
        note->next = curSeq->notes;
        if (note->next != NULL) {
            curSeq->notes->prev = note;
        }
        curSeq->notes = note;
    }
    return note;
}

/* Takes a note off the current song's list of sounding notes and gives it back to the free ones. */
void __fastcall FreeNote(SEQ_NOTE *n)
{
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        curSeq->notes = n->next;
    }

    n->next = freeNotes;
    if (freeNotes != NULL) {
        freeNotes->prev = n;
    }
    n->prev = NULL;
    freeNotes = n;
}

/* Sets the aftertouch controller of a channel of the current song. */
void __fastcall DoAftertouchChange(byte value, byte midi)
{
    inpSetMidiCtrl(SND_MIDICTRL_AFTERTOUCH, midi, (byte)curSet, value);
}

/* Moves the clocks of all tracks of the current song on by one block. They count from the start of the
   track's pattern. */
void __cdecl AdvanceTrackTimes(void)
{
    int frac; /* the sum of the fractions, then what it carries into the whole ticks */
    int track;

    for (track = 0; track < SEQ_NUM_TRACKS; track++) {
        frac = curSeq->track[track].timeFrac + curSeq->tickDeltaFrac;
        curSeq->track[track].timeFrac = frac & 0xffff;
        frac >>= 16;
        curSeq->track[track].time += frac + curSeq->tickDelta;
    }
}

/* Lets go of the keys of the current song's notes that have reached their end, and moves the clocks of the
   others on by one block. Returns whether any note was sounding, one that ended now included. */
bool __cdecl HandleNotes(void)
{
    SEQ_NOTE *note;
    SEQ_NOTE *next;
    int frac; /* the sum of the fractions, then what it carries into the whole ticks */
    int time;

    if (curSeq->notes == NULL) {
        return false;
    }

    for (note = curSeq->notes; note != NULL; note = next) {
        next = note->next;
        time = note->time + curSeq->tickDeltaHalf;
        if (time >= note->endTime) {
            synthSendKeyOff(note->vid);
            MoveNoteToKeyOff(note);
        } else {
            frac = note->timeFrac + curSeq->tickDeltaFrac;
            note->timeFrac = frac & 0xffff;
            frac >>= 16;
            note->time += frac + curSeq->tickDelta;
        }
    }
    return true;
}

/* Moves a note from the current song's list of sounding notes to that of the let-go ones, where it stays
   until HandleKeyOffNotes finds its sound ended. */
void __fastcall MoveNoteToKeyOff(SEQ_NOTE *n)
{
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        curSeq->notes = n->next;
    }

    n->next = curSeq->keyOffNotes;
    if (n->next != NULL) {
        curSeq->keyOffNotes->prev = n;
    }
    n->prev = NULL;
    curSeq->keyOffNotes = n;
}

/* Moves the pitch bends of the current song's channels along the pitch streams of its patterns. A stream is
   pairs of a time in ticks since the last pair and a step, which is added to the bend. Each of
   the two is one byte, for 7 bits, or two with SEQ_STREAM_LONG in the first, for 15; the step is signed. The
   bytes 0x80 0x00 in place of a time end the stream. */
void __cdecl HandlePitchStream(void)
{
    byte lo;
    uint nextTime;
    ushort ticks;
    short delta;
    bool done;
    int track;
    int size;
    byte hi;

    for (track = 0; track < SEQ_NUM_TRACKS; track++) {
        if (curSeq->track[track].pitchStream != NULL) {
            done = false;
            do {
                hi = curSeq->track[track].pitchStream[0];
                lo = curSeq->track[track].pitchStream[1];
                if (hi == 0x80 && lo == 0) {
                    curSeq->track[track].pitchStream = NULL;
                    done = true;
                } else {
                    if ((hi & SEQ_STREAM_LONG) != 0) {
                        ticks = (ushort)((hi & 0x7f) << 8 | lo);
                        size = 2;
                    } else {
                        ticks = hi;
                        size = 1;
                    }

                    nextTime = curSeq->track[track].pitchTime + ticks;
                    if (curSeq->track[track].time + curSeq->tickDeltaHalf >= nextTime) {
                        curSeq->track[track].pitchStream += size;
                        curSeq->track[track].pitchTime = nextTime;

                        hi = curSeq->track[track].pitchStream[0];
                        lo = curSeq->track[track].pitchStream[1];
                        if ((hi & SEQ_STREAM_LONG) != 0) {
                            /* up and down again: bit 14 is the sign */
                            delta = (short)((hi & 0x7f) << 8 | lo);
                            delta <<= 1;
                            delta >>= 1;
                            curSeq->track[track].pitchStream += 2;
                        } else {
                            /* bit 6 is the sign */
                            delta = (sbyte)hi;
                            delta <<= 9;
                            delta >>= 9;
                            curSeq->track[track].pitchStream += 1;
                        }

                        curSeq->track[track].pitch += delta;
                        inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND, curSeq->track[track].midi, (byte)curSet,
                                       (byte)(curSeq->track[track].pitch >> 7));
                        inpSetMidiCtrl(SND_MIDICTRL_PITCHBEND_FINE, curSeq->track[track].midi, (byte)curSet,
                                       (byte)(curSeq->track[track].pitch & 0x7f));
                    } else {
                        done = true;
                    }
                }
            } while (!done);
        }
    }
}

/* Moves the modulation of the current song's channels along the modulation streams of its patterns, which
   are built as the pitch streams are (HandlePitchStream), but for the sign of a step of one byte. */
void __cdecl HandleModStream(void)
{
    byte lo;
    uint nextTime;
    short delta; /* the ticks since the last pair, then the step */
    bool done;
    int track;
    int size;
    byte hi;

    for (track = 0; track < SEQ_NUM_TRACKS; track++) {
        if (curSeq->track[track].modStream != NULL) {
            done = false;
            do {
                hi = curSeq->track[track].modStream[0];
                lo = curSeq->track[track].modStream[1];
                if (hi == 0x80 && lo == 0) {
                    curSeq->track[track].modStream = NULL;
                    done = true;
                } else {
                    if ((hi & SEQ_STREAM_LONG) != 0) {
                        delta = (short)((hi & 0x7f) << 8 | lo);
                        size = 2;
                    } else {
                        delta = hi;
                        size = 1;
                    }

                    nextTime = curSeq->track[track].modTime + delta;
                    if (curSeq->track[track].time + curSeq->tickDeltaHalf >= nextTime) {
                        curSeq->track[track].modStream += size;
                        curSeq->track[track].modTime = nextTime;

                        hi = curSeq->track[track].modStream[0];
                        lo = curSeq->track[track].modStream[1];
                        if ((hi & SEQ_STREAM_LONG) != 0) {
                            /* up and down again: bit 14 is the sign */
                            delta = (short)((hi & 0x7f) << 8 | lo);
                            delta <<= 1;
                            delta >>= 1;
                            curSeq->track[track].modStream += 2;
                        } else {
                            /* note: bit 7 is clear here and bit 6 is not taken for the sign, as the pitch
                               stream has it: a step of one byte only goes up, by 0 to 127 */
                            delta = (sbyte)hi;
                            curSeq->track[track].modStream += 1;
                        }

                        curSeq->track[track].mod += delta;
                        inpSetMidiCtrl(SND_MIDICTRL_MODULATION, curSeq->track[track].midi, (byte)curSet,
                                       (byte)(curSeq->track[track].mod >> 7));
                        inpSetMidiCtrl(SND_MIDICTRL_MODULATION_FINE, curSeq->track[track].midi, (byte)curSet,
                                       (byte)(curSeq->track[track].mod & 0x7f));
                    } else {
                        done = true;
                    }
                }
            } while (!done);
        }
    }
}

/* Runs the tracks of the current song: starts each pattern that is due, with its program and volume where
   its entry has them, ends a track at SEQ_PATTERN_END, and sends it back at SEQ_PATTERN_LOOP, or ends it there
   when the song is not to loop. Then moves the clock of each track that goes on by one block. Returns
   whether any track was under way. */
bool __cdecl HandleTrackEvents(void)
{
    SEQ_TENTRY *entry;
    bool firstLoop;
    bool active;
    int track;
    uint *patternTab;
    uint loopEntry;
    uint frac; /* the sum of the fractions, then what it carries into the whole ticks */
    SEQ_PATTERN *pattern;

    firstLoop = true;
    active = false;
    for (track = 0; track < SEQ_NUM_TRACKS; track++) {
        if (curSeq->arr[track].cur != NULL) {
            active = true;
            while (curSeq->arr[track].cur->time <= curSeq->arr[track].time + curSeq->tickDeltaHalf) {
                entry = curSeq->arr[track].cur;
                switch (entry->pattern) {
                case SEQ_PATTERN_END:
                    curSeq->arr[track].cur = NULL;
                    goto track_done;

                case SEQ_PATTERN_LOOP:
                    if (curSeq->noLoop != 0) {
                        curSeq->arr[track].cur = NULL;
                        goto track_done;
                    }
                    loopEntry = entry->arg.loopEntry;
                    curSeq->arr[track].cur = &curSeq->arr[track].base[loopEntry];
                    curSeq->arr[track].time = curSeq->song->loopPoint;
                    curSeq->arr[track].timeFrac = 0;
                    /* the first track that loops in this block takes the tempo track back with it */
                    if (firstLoop) {
                        RewindMTrack(curSeq->song->loopPoint);
                        curSeq->loopCnt++;
                        firstLoop = false;
                    }
                    break;

                default:
                    patternTab = ARR_PART(curSeq->song, uint, curSeq->song->pTab);
                    pattern = ARR_PART(curSeq->song, SEQ_PATTERN, patternTab[entry->pattern]);
                    curSeq->track[track].time = 0;
                    curSeq->track[track].timeFrac = 0;
                    curSeq->track[track].event = pattern->noteData;

                    if (pattern->pitchBend != 0) {
                        curSeq->track[track].pitchStream = ARR_PART(curSeq->song, byte, pattern->pitchBend);
                    } else {
                        curSeq->track[track].pitchStream = NULL;
                    }
                    curSeq->track[track].pitchTime = 0;
                    curSeq->track[track].pitch = CTRL_VALUE_CENTER;

                    if (pattern->modulation != 0) {
                        curSeq->track[track].modStream = ARR_PART(curSeq->song, byte, pattern->modulation);
                    } else {
                        curSeq->track[track].modStream = NULL;
                    }
                    curSeq->track[track].modTime = 0;
                    curSeq->track[track].mod = 0;

                    curSeq->track[track].midi = ARR_PART(curSeq->song, byte, curSeq->song->tmTab)[track];
                    curSeq->track[track].velOffset = entry->arg.add.velocityAdd;
                    curSeq->track[track].keyOffset = entry->arg.add.transpose;
                    curSeq->track[track].trackId = (byte)track;

                    if (entry->prgChange != SEQ_TENTRY_KEEP) {
                        DoPrgChange(curSeq, entry->prgChange, curSeq->track[track].midi);
                    }
                    if (entry->volume != SEQ_TENTRY_KEEP) {
                        DoVolChange(entry->volume, curSeq->track[track].midi);
                    }
                    curSeq->arr[track].cur++;
                    break;
                }
            }

            frac = curSeq->arr[track].timeFrac + curSeq->tickDeltaFrac;
            curSeq->arr[track].timeFrac = frac & 0xffff;
            frac >>= 16;
            curSeq->arr[track].time += frac + curSeq->tickDelta;
        }
    track_done:;
    }
    return active;
}

/* Sets the volume controller of a channel of the current song. */
void __fastcall DoVolChange(byte vol, byte midi)
{
    inpSetMidiCtrl(SND_MIDICTRL_VOLUME, midi, (byte)curSet, vol);
}

/* Works out how many ticks one block of the output is for the current song, by its tempo in beats per minute
   and its speed, where 0x100 is 1.0: tickDelta whole ticks and tickDeltaFrac 1/65536 ticks.
   tickDeltaHalf is half the whole ticks. */
void __cdecl SetTickDelta(void)
{
    uint delta;

    /* the ticks of a second, times 4 on both sides of the division, by the block's seconds, a 16.16 number */
    delta = curSeq->bpm * (SEQ_TICKS_PER_BEAT * 4) / (60 * 4) * ((int)(outputBlockFrames << 16) / mixFrq);
    delta = delta * curSeq->speed >> 8;
    curSeq->tickDeltaFrac = delta & 0xffff;
    curSeq->tickDelta = delta >> 16;
    curSeq->tickDeltaHalf = curSeq->tickDelta >> 1;
}

/* Sets the tempo of the current song, and of its MIDI set in the synthesizer, by the entries of the tempo
   track that are due: of several the last one stays. */
void __cdecl HandleMasterTrack(void)
{
    for (; curSeq->mtrackCur->time != SEQ_MTRACK_END; curSeq->mtrackCur++) {
        if (curSeq->mtrackCur->time > curSeq->mtrackTime + curSeq->tickDeltaHalf) {
            break;
        }
        curSeq->bpm = curSeq->mtrackCur->bpm;
        synthSetBpm(curSeq->bpm, (byte)curSet);
    }
}

/* Moves the clock of the current song's tempo track on by one block. */
void __cdecl AdvanceMasterTime(void)
{
    uint frac; /* the sum of the fractions, then what it carries into the whole ticks */

    frac = curSeq->mtrackTimeFrac + curSeq->tickDeltaFrac;
    curSeq->mtrackTimeFrac = frac & 0xffff;
    frac >>= 16;
    curSeq->mtrackTime += frac + curSeq->tickDelta;
}

/* Sets the clock of the current song's tempo track to time, for a loop, and finds the tempo there from the
   track's start. */
void __fastcall RewindMTrack(uint time)
{
    curSeq->mtrackCur = curSeq->mtrackBase;
    curSeq->mtrackTime = time;
    curSeq->mtrackTimeFrac = 0;
    HandleMasterTrack();
    SetTickDelta();
}

/* Makes all sequences and all notes free, and lets the songs' public ids start at 0. */
void __cdecl seqInit(void)
{
    uint i;

    for (i = 0; i < SYNTH_NUM_SEQUENCES; i++) {
        seqInstance[i].running = 0;
        seqInstance[i].free = 1;
    }
    ClearNotes();
    InitPublicIds();
}

/* Links all notes of the pool into the list of free ones. The sequences' own lists stay as they are. */
void __cdecl ClearNotes(void)
{
    int i;
    SEQ_NOTE *prev;

    prev = NULL;
    freeNotes = notePool;
    for (i = 0; i < SEQ_NUM_NOTES; i++) {
        notePool[i].prev = prev;
        if (prev != NULL) {
            prev->next = &notePool[i];
        }
        prev = &notePool[i];
    }
    prev->next = NULL;
}

/* Lets the songs' public ids start at 0 again. */
void __cdecl InitPublicIds(void)
{
    nextPublicId = 0;
}
