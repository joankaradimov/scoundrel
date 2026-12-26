#include "rs3d_decls.h"

/*
 * The voices of the synthesizer and their ids. A voice has an internal id, whose low byte is its index in synthVoice;
 * the callers of the sound library get a public id instead, which stays the same while the voices of one sound (linked
 * by parent and child) come and go. This module keeps the list that leads from a public id to the first voice of its
 * sound, picks the voice a new sound plays on, reserves voices for streams, and kills voices.
 */

/* no voice, or no id */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

#ifndef SYNTH_MAX_VOICES
#define SYNTH_MAX_VOICES 64
#endif

/* SYNTH_VOICE.cFlags: the voice was started while its old sound still played, which has to be broken off first */
#ifndef SV_FLAG_BREAK
#define SV_FLAG_BREAK 0x1
#endif

/* SYNTH_VOICE.cFlags: the voice was just started, and its macro has not run yet */
#ifndef SV_FLAG_NEW
#define SV_FLAG_NEW 0x2
#endif

/*
 * Takes a voice out of its sound. Between two voices, or at the end, the neighbors are linked to each other; the first
 * voice hands the sound's public id on to the next one; the only voice gives its public id up, and the id's node goes
 * back to the free list. The voice's own id, parent and child stay as they are. Nothing happens to a voice without an id.
 */
void __fastcall vidRemoveVoiceReferences(SYNTH_VOICE *svoice)
{
    if (svoice->id == SND_ID_ERROR) {
        return;
    }

    if (svoice->parent != SND_ID_ERROR) {
        synthVoice[svoice->parent & 0xff].child = svoice->child;
        if (svoice->child != SND_ID_ERROR) {
            synthVoice[svoice->child & 0xff].parent = svoice->parent;
        }
    } else if (svoice->child != SND_ID_ERROR) {
        svoice->vidList->voice = svoice->child;
        synthVoice[svoice->child & 0xff].parent = SND_ID_ERROR;
        synthVoice[svoice->child & 0xff].vidList = svoice->vidList;
    } else {
        if (svoice->vidList->prev != NULL) {
            svoice->vidList->prev->next = svoice->vidList->next;
        } else {
            vidList = svoice->vidList->next;
        }
        if (svoice->vidList->next != NULL) {
            svoice->vidList->next->prev = svoice->vidList->prev;
        }

        svoice->vidList->next = vidFreeList;
        if (vidFreeList != NULL) {
            vidFreeList->prev = svoice->vidList;
        }
        svoice->vidList->prev = NULL;
        vidFreeList = svoice->vidList;
    }
}

/*
 * Gives a voice, the first of its sound, a new public id and returns it. The voice's internal id has to be set: the
 * public one leads to it. Returns SND_ID_ERROR, and leaves the voice as it is, when all nodes are in use.
 */
uint __fastcall vidMakeNew(SYNTH_VOICE *svoice)
{
    uint vid;
    VID_LIST *prev;
    VID_LIST *next;
    VID_LIST *node;

    /* find the place in the list, which is sorted by the public id; an id still in use is skipped */
    vid = get_newvid();
    prev = NULL;
    for (next = vidList; next != NULL; next = next->next) {
        if (next->vid > vid) {
            break;
        }
        if (next->vid == vid) {
            vid = get_newvid();
        }
        prev = next;
    }

    node = vidFreeList;
    if (node == NULL) {
        return SND_ID_ERROR;
    }
    vidFreeList = vidFreeList->next;
    if (vidFreeList != NULL) {
        vidFreeList->prev = NULL;
    }

    if (prev == NULL) {
        vidList = node;
    } else {
        prev->next = node;
    }
    node->prev = prev;
    node->next = next;
    if (next != NULL) {
        next->prev = node;
    }

    node->vid = vid;
    node->voice = svoice->id;
    svoice->vidList = node;
    return vid;
}

/* Returns the next number for a public id. The numbers count up from 0 and leave SND_ID_ERROR out. */
uint __cdecl get_newvid(void)
{
    uint vid;

    do {
        vid = nextVid;
        nextVid++;
    } while (vid == SND_ID_ERROR);
    return vid;
}

/*
 * Returns the internal id of the first voice of the sound with the public id vid (its low byte is the voice's index),
 * or SND_ID_ERROR when no sound has that id.
 */
uint __fastcall vidGetInternalId(uint vid)
{
    VID_LIST *node;

    if (vid != SND_ID_ERROR) {
        node = get_vidlist(vid);
        if (node != NULL) {
            return node->voice;
        }
    }
    return SND_ID_ERROR;
}

/* Returns the node of the public id vid, or NULL when the id is not in use. The list is sorted by the id. */
VID_LIST *__fastcall get_vidlist(uint vid)
{
    VID_LIST *node;

    node = vidList;
    while (node != NULL) {
        if (node->vid == vid) {
            return node;
        }
        if (node->vid > vid) {
            break;
        }
        node = node->next;
    }
    return NULL;
}

/*
 * Picks the voice for a new sound of the given priority and returns its index; the caller has to take it over, whatever
 * it plays. The voice is the one of the lowest priority, of several the one with the lowest age counter, and never one of
 * a higher priority than the new sound's. Where maxVoices voices play the sound object allocId already, it is one of
 * those; else, where the sound effects (fxFlag 1) or the music (fxFlag 0) have all the voices they may have, one of
 * theirs. A blocked voice, or one that waits to break its old sound off, is not taken. Returns SND_ID_ERROR when there is
 * no such voice, or while allocation is blocked.
 */
uint __fastcall voiceAllocate(byte priority, byte maxVoices, ushort allocId, byte fxFlag)
{
    int kindMax;
    int idCount;
    int kindCount;
    uint cand;
    uint kindCand;
    int i;

    if (allocBlocked == 0) {
        kindMax = fxFlag != 0 ? sfxVoiceNum : musicVoiceNum;

        /* the voices are counted only where a limit lies below their number */
        if (maxVoices < voiceNum || kindMax < voiceNum) {
            idCount = 0;
            kindCount = 0;
            cand = SND_ID_ERROR;
            kindCand = SND_ID_ERROR;
            for (i = 0; i < voiceNum; i++) {
                if (synthVoice[i].block == 0 && synthVoice[i].addr != NULL) {
                    if (synthVoice[i].fxFlag == fxFlag) {
                        kindCount++;
                        if ((synthVoice[i].cFlags & SV_FLAG_BREAK) == 0) {
                            if (kindCand != SND_ID_ERROR) {
                                if (synthVoice[i].prio == synthVoice[kindCand].prio) {
                                    if (synthVoice[i].age < synthVoice[kindCand].age) {
                                        kindCand = i;
                                    }
                                } else if (synthVoice[i].prio < synthVoice[kindCand].prio) {
                                    kindCand = i;
                                }
                            } else {
                                kindCand = i;
                            }
                        }
                    }
                    if (synthVoice[i].allocId == allocId) {
                        idCount++;
                        if ((synthVoice[i].cFlags & SV_FLAG_BREAK) == 0) {
                            if (cand != SND_ID_ERROR) {
                                if (synthVoice[i].prio == synthVoice[cand].prio) {
                                    if (synthVoice[i].age < synthVoice[cand].age) {
                                        cand = i;
                                    }
                                } else if (synthVoice[i].prio < synthVoice[cand].prio) {
                                    cand = i;
                                }
                            } else {
                                cand = i;
                            }
                        }
                    }
                }
            }

            if (idCount >= maxVoices) {
                if (cand != SND_ID_ERROR && priority >= synthVoice[cand].prio) {
                    return cand;
                }
                return SND_ID_ERROR;
            }
            if (kindCount >= kindMax) {
                if (kindCand != SND_ID_ERROR && priority >= synthVoice[kindCand].prio) {
                    return kindCand;
                }
                return SND_ID_ERROR;
            }
        }

        /* no limit is reached: any voice will do, and one that runs no macro has priority 0 */
        cand = SND_ID_ERROR;
        for (i = 0; i < voiceNum; i++) {
            if ((synthVoice[i].cFlags & SV_FLAG_BREAK) == 0 && synthVoice[i].block == 0) {
                if (cand != SND_ID_ERROR) {
                    if (synthVoice[i].prio < synthVoice[cand].prio) {
                        cand = i;
                    } else if (synthVoice[cand].prio == synthVoice[i].prio && synthVoice[cand].age > synthVoice[i].age) {
                        cand = i;
                    }
                } else {
                    cand = i;
                }
            }
        }
        if (cand != SND_ID_ERROR && synthVoice[cand].prio <= priority) {
            return cand;
        }
    }
    return SND_ID_ERROR;
}

/*
 * Reserves a voice for a caller that drives the hardware voice itself, such as a stream: takes one as a sound effect of
 * priority prio would, silences it and marks it blocked, so that voiceAllocate leaves it alone until voiceUnblock.
 * Returns the voice's index, or SND_ID_ERROR when there is none to take.
 */
uint __fastcall voiceBlock(byte prio)
{
    uint voice;

    /* no limit of voices per sound object: 0xff voices of the object 0xffff */
    voice = voiceAllocate(prio, 0xff, 0xffff, 1);
    if (voice != SND_ID_ERROR) {
        synthVoice[voice].block = 1;
        vidRemoveVoiceReferences(&synthVoice[voice]);
        synthVoice[voice].id = SND_ID_ERROR;
        if (hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].addr = NULL;
        synthVoice[voice].prio = 0;
    }
    return voice;
}

/* Gives a voice that voiceBlock reserved back, silenced. Nothing happens for SND_ID_ERROR. */
void __fastcall voiceUnblock(uint voice)
{
    if (voice != SND_ID_ERROR) {
        if (hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].block = 0;
    }
}

/*
 * Ends a voice's macro and takes the voice out of its sound, which leaves it without an id and among the first in line
 * for a new sound. The hardware voice plays on: silencing it is the caller's part. The voice's child stays set, so that
 * a caller can go on to the next voice of the sound.
 */
void __fastcall voiceKill(SYNTH_VOICE *svoice)
{
    vidRemoveVoiceReferences(svoice);
    svoice->id = SND_ID_ERROR;
    svoice->addr = NULL;
    svoice->cFlags &= ~(SV_FLAG_BREAK | SV_FLAG_NEW);
    svoice->prio = 0;
    svoice->age = 0;
}

/*
 * Kills all voices of the sound with the public id voiceid and fades them out. Returns 0, or -1 when it found no voice:
 * the id is not in use, the voices have other sounds by now, or the sound system is not active.
 */
int __fastcall voiceKillSound(uint voiceid)
{
    int result;
    uint voice;

    result = -1;
    if (sndActive != 0) {
        /* from here on voiceid is the internal id of one voice after the other */
        voiceid = vidGetInternalId(voiceid);
        while (voiceid != SND_ID_ERROR) {
            voice = voiceid & 0xff;
            if (synthVoice[voice].id == voiceid) {
                if (synthVoice[voice].addr != NULL) {
                    voiceKill(&synthVoice[voice]);
                }
                hwOff(voice);
                result = 0;
            }
            voiceid = synthVoice[voice].child;
        }
    }
    return result;
}

/*
 * Kills all voices and fades them out; with musiconly set, the voices whose macro plays a sound effect are left alone.
 * A voice that runs no macro, a stream's too, is faded out either way.
 */
void __fastcall synthKillAllVoices(byte musiconly)
{
    int i;

    for (i = 0; i < voiceNum; i++) {
        if (synthVoice[i].addr != NULL) {
            if (musiconly == 0 || (musiconly != 0 && synthVoice[i].fxFlag == 0)) {
                voiceKill(&synthVoice[i]);
                /* note: voiceKill has done all of this already */
                synthVoice[i].addr = NULL;
                synthVoice[i].cFlags &= ~(SV_FLAG_BREAK | SV_FLAG_NEW);
                synthVoice[i].prio = 0;
                synthVoice[i].age = 0;
            } else {
                continue;
            }
        }
        hwOff(i);
    }
}

/* Puts all nodes for public ids, one per voice, into the free list and starts the ids at 0 again. */
void __cdecl vidInit(void)
{
    VID_LIST *prev;
    int i;

    nextVid = 0;
    vidList = NULL;
    vidFreeList = vidTable;
    prev = NULL;
    for (i = 0; i < SYNTH_MAX_VOICES; i++) {
        vidTable[i].prev = prev;
        if (prev != NULL) {
            prev->next = &vidTable[i];
        }
        prev = &vidTable[i];
    }
    prev->next = NULL;
}
