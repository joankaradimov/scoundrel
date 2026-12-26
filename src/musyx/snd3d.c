#include "rs3d_decls.h"

/* MusyX's 3D sound: sounds with a place in the world (emitters), heard by listeners. The game owns the
   records and adds, moves and removes them; the module links them into two lists, and once in each
   service of the sound output s3dHandle works out from them how loud each emitter is and from where it
   comes, starts and stops its sound and sets the sound's volume, pannings and doppler factor. */

#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff /* no voice, or no id */
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64 /* the middle, as a pan of 0 to 127 */
#endif

/* SND_EMITTER.flags, the lower half: what the game asks for */
#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x1 /* worked out again in every step, and started by way of the start list */
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x2 /* started again when its sound is gone or did not start */
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x4 /* has no sound while its volume is 0 */
#endif
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif

/* SND_EMITTER.flags, the upper half: the module's own */
#ifndef EMITTER_LINKED
#define EMITTER_LINKED 0x10000 /* in emitterList */
#endif
#ifndef EMITTER_START
#define EMITTER_START 0x20000 /* waits for its sound to be started */
#endif
#ifndef EMITTER_REMOVE
#define EMITTER_REMOVE 0x40000 /* the next s3dHandle takes it out of the list */
#endif
#ifndef EMITTER_PAUSED
#define EMITTER_PAUSED 0x80000 /* silent until its volume is not 0 */
#endif
#ifndef EMITTER_FADE_IN
#define EMITTER_FADE_IN 0x100000 /* its volume is multiplied by fade */
#endif

#ifndef SND_LISTENER_DOPPLERFX
#define SND_LISTENER_DOPPLERFX 0x1 /* SND_LISTENER.flags: hears every emitter with the doppler effect */
#endif

#ifndef EMITTER_GROUP_FXID
#define EMITTER_GROUP_FXID 0x80000000 /* SND_EMITTER.group: made from the effect's id, not given by the caller */
#endif

#ifndef MAX_START_GROUPS
#define MAX_START_GROUPS 32 /* the entries of startGroup */
#endif
#ifndef MAX_STARTING_EMITTERS
#define MAX_STARTING_EMITTERS 32 /* the entries of startListNum */
#endif

#ifndef DOPPLER_STEP
#define DOPPLER_STEP (1.0f / 60.0f) /* seconds */
#endif
#ifndef FADE_IN_STEP
#define FADE_IN_STEP 0.3f
#endif
#ifndef START_MIN_LOUDER
#define START_MIN_LOUDER 0.08f /* no louder than the running emitter by more than this: not started */
#endif
#ifndef START_AT_ONCE_LOUDER
#define START_AT_ONCE_LOUDER 0.15f /* louder than the running emitter by more than this: started at once */
#endif
#ifndef START_LOUDER_STEPS
#define START_LOUDER_STEPS 20 /* started when it was louder by an amount between the two this often */
#endif

/* Gives an emitter a new position, velocity (dir, in units a second) and maximum volume, 0 to 127; a
   minimum volume above the maximum is lowered to it. Returns false, and does nothing, when the sound
   system is not active. */
bool __fastcall sndUpdateEmitter(SND_EMITTER *em, float *pos, float *dir, uchar maxvol)
{
    if (sndActive) {
        hwDisableIrq();
        em->pos[0] = pos[0];
        em->pos[1] = pos[1];
        em->pos[2] = pos[2];
        em->dir[0] = dir[0];
        em->dir[1] = dir[1];
        em->dir[2] = dir[2];
        em->maxvol = maxvol / 127.0f;
        if (em->minvol > em->maxvol) {
            em->minvol = em->maxvol;
        }
        hwEnableIrq();
        return true;
    }
    return false;
}

/* Returns true while the emitter is in the emitter list, whether or not it has a sound just then. It is
   false once it was removed, by sndRemoveEmitter, sndSilence or s3dHandle, and when the sound system is not
   active. */
bool __fastcall sndCheckEmitter(SND_EMITTER *em)
{
    if (sndActive) {
        return (em->flags & EMITTER_LINKED) != 0;
    }
    return false;
}

/* Adds an emitter for the sound effect fxid, in a group with the others of that effect. See AddEmitter
   for the parameters and the result; SND_ID_ERROR, too, when the sound system is not active. */
uint __fastcall sndAddEmitter(SND_EMITTER *em, float *pos, float *dir, float max_dis, float comp, uint flags,
                              ushort fxid, uchar maxvol, uchar minvol)
{
    if (sndActive) {
        return AddEmitter(em, pos, dir, max_dis, comp, flags, fxid, fxid | EMITTER_GROUP_FXID, maxvol, minvol);
    }
    return SND_ID_ERROR;
}

/* Adds an emitter at pos with the velocity dir (units a second). Its volume falls from maxvol at the
   listener to minvol at the distance max_dis, 0 to 127 both, and it is not heard from farther away; comp
   bends the way there, from linear (0) to the square of the distance (1). flags are SND_EMITTER_ flags,
   groupid names the emitters that compete with each other in StartContinousEmitters.
   With a record in em, which has to stay until the emitter is removed, the emitter is linked into the
   list, s3dHandle starts its sound, and the result is always SND_ID_ERROR. With NULL the sound is started
   here, with the volume and pannings of this moment, which nothing updates later; the result is its
   public id, or SND_ID_ERROR when no listener hears it or it was not started. */
uint __fastcall AddEmitter(SND_EMITTER *em, float *pos, float *dir, float max_dis, float comp, uint flags,
                           ushort fxid, uint groupid, uchar maxvol, uchar minvol)
{
    SND_EMITTER *emitter;
    float vol;
    float doppler;
    float xPan;
    float yPan;
    float zPan;

    hwDisableIrq();
    emitter = em == NULL ? &tmpEmitter : em;
    emitter->flags = flags;
    emitter->pos[0] = pos[0];
    emitter->pos[1] = pos[1];
    emitter->pos[2] = pos[2];
    emitter->dir[0] = dir[0];
    emitter->dir[1] = dir[1];
    emitter->dir[2] = dir[2];
    emitter->max_dis = max_dis;
    emitter->fxid = fxid;
    emitter->maxvol = maxvol / 127.0f;
    emitter->minvol = minvol / 127.0f;
    emitter->volpush = comp;
    emitter->group = groupid;
    if (em == NULL) {
        CalcEmitter(emitter, &vol, &doppler, &xPan, &yPan, &zPan);
        if (vol == 0.0f) {
            hwEnableIrq();
            return SND_ID_ERROR;
        }
        emitter->vid = sndFXStart(emitter->fxid, MAX_VOLUME, SND_PAN_CENTER);
        if (emitter->vid == SND_ID_ERROR) {
            hwEnableIrq();
            return SND_ID_ERROR;
        }
        SetFXParameters(emitter, vol, xPan, yPan, zPan, doppler);
        hwEnableIrq();
        return emitter->vid;
    }
    emitter->next = emitterList;
    if (emitterList != NULL) {
        emitterList->prev = emitter;
    }
    emitter->prev = NULL;
    emitterList = emitter;
    emitter->vid = SND_ID_ERROR;
    emitter->vollevel_cnt = 0;
    emitter->flags |= EMITTER_START | EMITTER_LINKED;
    hwEnableIrq();
    return SND_ID_ERROR;
}

/* Works out how the listeners hear an emitter. vol is the sum of what each listener within max_dis hears,
   0 when there is none. xPan, -1 (left) to 1 (right), and yPan, -1 (above) to 1 (below), are the direction
   the emitter lies in; zPan is how far it is ahead, 1 from the listener's front surround distance on, or
   behind, -1 from the back one on. They are those of the last listener in the list that is near enough;
   without one, and for a paused emitter, they are not written. doppler is the factor for the pitch, that of
   the last near listener the effect applies to, or 1. */
void __fastcall CalcEmitter(SND_EMITTER *em, float *vol, float *doppler, float *xPan, float *yPan, float *zPan)
{
    SND_LISTENER *li;
    float d[3];   /* from the listener to the emitter; then the same, one step later */
    float v[3];   /* the listener's velocity against the emitter's */
    float rel[3]; /* the emitter as the listener sees it: right, down, ahead */
    float distance_square;
    float distance;
    float next_distance;
    float ratio;
    float speed;
    float step = DOPPLER_STEP;

    *vol = 0.0f;
    *doppler = 1.0f;
    for (li = listenerList; li != NULL; li = li->next) {
        d[0] = em->pos[0] - li->pos[0];
        d[1] = em->pos[1] - li->pos[1];
        d[2] = em->pos[2] - li->pos[2];
        distance_square = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        distance = sndSqrt(distance_square);
        if (em->max_dis >= distance) {
            ratio = distance / em->max_dis;
            *vol += (em->minvol + (em->maxvol - em->minvol) *
                                      (1.0f - ((1.0f - em->volpush) * ratio + ratio * em->volpush * ratio))) *
                    li->vol;
            if ((em->flags & EMITTER_PAUSED) == 0) {
                if ((em->flags & SND_EMITTER_DOPPLERFX) != 0 || (li->flags & SND_LISTENER_DOPPLERFX) != 0) {
                    v[0] = li->dir[0] - em->dir[0];
                    v[1] = li->dir[1] - em->dir[1];
                    v[2] = li->dir[2] - em->dir[2];
                    speed = sndSqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                    if (speed > 0.0f) {
                        d[0] = (step * em->dir[0] + em->pos[0]) - (step * li->dir[0] + li->pos[0]);
                        d[1] = (step * em->dir[1] + em->pos[1]) - (step * li->dir[1] + li->pos[1]);
                        d[2] = (step * em->dir[2] + em->pos[2]) - (step * li->dir[2] + li->pos[2]);
                        next_distance = sndSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                        /* note: the whole relative speed counts, not its part along the line between the
                           two; at the speed of sound the first division is one by 0 */
                        if (next_distance < distance) {
                            *doppler = li->soundspeed / (li->soundspeed - speed);
                        } else {
                            *doppler = li->soundspeed / (speed + li->soundspeed);
                        }
                    }
                }
                salApplyMatrix(li->mat, em->pos, rel);
                if (rel[2] >= 0.0f) {
                    *zPan = (float)(li->surround_dis_front > rel[2] ? rel[2] / li->surround_dis_front : 1.0);
                } else {
                    *zPan = (float)(-li->surround_dis_back < rel[2] ? rel[2] / li->surround_dis_back : -1.0);
                }
                if (rel[0] != 0.0 || rel[1] != 0.0 || rel[2] != 0.0f) {
                    salNormalizeVector(rel);
                }
                *xPan = rel[0];
                *yPan = rel[1];
            }
        }
    }
}

/* Sets the volume, the two pannings and the doppler factor of the sound em->vid from CalcEmitter's
   numbers; while the emitter fades in, its fade scales the volume. yPan is not used. */
void __fastcall SetFXParameters(SND_EMITTER *em, float vol, float xPan, float yPan, float zPan, float doppler)
{
    uint vid = em->vid;

    (void)yPan;
    /* note: of the products for the volume and the pannings only the low byte is clipped, so that a volume
       of 256 / 127 and more, which several listeners can add up to, starts again at 0; that for the doppler
       factor is clipped whole */
    if ((em->flags & EMITTER_FADE_IN) != 0) {
        synthFXVolume(vid, clip127((byte)(int)(vol * em->fade * 127.0f)));
    } else {
        synthFXVolume(vid, clip127((byte)(int)(vol * 127.0f)));
    }
    synthFXPanning(vid, clip127((byte)(int)((1.0f + xPan) * 64.0f)));
    synthFXSurroundPanning(vid, clip127((byte)(int)((1.0f - zPan) * 64.0f)));
    synthFXDoppler(vid, clip3FFF((int)(doppler * 8192.0f)));
}

/* Returns v, or 127 when it is more. */
byte __fastcall clip127(byte v)
{
    if (v > 127) {
        return 127;
    }
    return v;
}

/* Returns v, or 0x3fff, the largest number of 14 bits, when it is more. */
ushort __fastcall clip3FFF(uint v)
{
    if (v > 0x3fff) {
        return 0x3fff;
    }
    return (ushort)v;
}

/* sndAddEmitter with a group of the caller's choice, whatever the effect. */
uint __fastcall sndAddEmitterEx(SND_EMITTER *em, float *pos, float *dir, float max_dis, float comp, uint flags,
                                ushort fxid, ushort groupid, uchar maxvol, uchar minvol)
{
    if (sndActive) {
        return AddEmitter(em, pos, dir, max_dis, comp, flags, fxid, groupid, maxvol, minvol);
    }
    return SND_ID_ERROR;
}

/* Takes an emitter out of the list and lets go of its sound's key. The emitter has to be in the list, which
   is not tested. Returns false, and does nothing, when the sound system is not active. */
bool __fastcall sndRemoveEmitter(SND_EMITTER *em)
{
    if (sndActive) {
        hwDisableIrq();
        EmitterShutdown(em);
        hwEnableIrq();
        return true;
    }
    return false;
}

/* Unlinks an emitter from the list, clears the module's own flags in it and lets go of the key of its
   sound, if it has one. */
void __fastcall EmitterShutdown(SND_EMITTER *em)
{
    if (em->next != NULL) {
        em->next->prev = em->prev;
    }
    if (em->prev != NULL) {
        em->prev->next = em->next;
    } else {
        emitterList = em->next;
    }
    em->flags &= 0xffff;
    if (em->vid != SND_ID_ERROR) {
        synthSendKeyOff(em->vid);
    }
}

/* Returns the public id of the emitter's sound, or SND_ID_ERROR when it has none, is not in the list or the
   sound system is not active. A sound that has just ended keeps its id here until the next s3dHandle. */
uint __fastcall sndEmitterVoiceID(SND_EMITTER *em)
{
    uint vid = SND_ID_ERROR;

    if (sndActive) {
        hwDisableIrq();
        if ((em->flags & EMITTER_LINKED) != 0) {
            vid = em->vid;
        }
        hwEnableIrq();
    }
    return vid;
}

/* Removes every emitter. */
void __cdecl s3dKillAllEmitter(void)
{
    SND_EMITTER *em;
    SND_EMITTER *next;

    for (em = emitterList; em != NULL; em = next) {
        next = em->next;
        sndRemoveEmitter(em);
    }
}

/* Moves a listener: its position, its velocity (dir, in units a second), the directions it looks in and up,
   both of length 1, and its volume, 0 to 127. Returns false, and does nothing, when the sound system is not
   active. */
bool __fastcall sndUpdateListener(SND_LISTENER *li, float *pos, float *dir, float *heading, float *up, uchar vol)
{
    if (sndActive) {
        hwDisableIrq();
        li->pos[0] = pos[0];
        li->pos[1] = pos[1];
        li->pos[2] = pos[2];
        li->dir[0] = dir[0];
        li->dir[1] = dir[1];
        li->dir[2] = dir[2];
        li->heading[0] = heading[0];
        li->heading[1] = heading[1];
        li->heading[2] = heading[2];
        li->down[0] = -up[0];
        li->down[1] = -up[1];
        li->down[2] = -up[2];
        MakeListenerMatrix(li);
        li->vol = vol / 127.0f;
        hwEnableIrq();
        return true;
    }
    return false;
}

/* Works out the listener's right from its down and heading, and the matrix that takes a position in the
   world to one seen by the listener: x to the right, y down, z ahead. */
void __fastcall MakeListenerMatrix(SND_LISTENER *li)
{
    float mat[12]; /* the way back, from the listener to the world */

    salCrossProduct(li->right, li->down, li->heading);
    mat[0] = li->right[0];
    mat[3] = li->right[1];
    mat[6] = li->right[2];
    mat[1] = li->down[0];
    mat[4] = li->down[1];
    mat[7] = li->down[2];
    mat[2] = li->heading[0];
    mat[5] = li->heading[1];
    mat[8] = li->heading[2];
    mat[9] = li->pos[0];
    mat[10] = li->pos[1];
    mat[11] = li->pos[2];
    salInvertMatrix(li->mat, mat);
}

/* Adds a listener; the record has to stay until it is removed. front_sur and back_sur are the distances
   ahead and behind from which on a sound comes wholly from there, soundspeed is the speed of sound in units
   a second, flags 0 or SND_LISTENER_DOPPLERFX, and the rest is as in sndUpdateListener. Returns false, and
   does nothing, when the sound system is not active. */
bool __fastcall sndAddListener(SND_LISTENER *li, float *pos, float *dir, float *heading, float *up,
                               float front_sur, float back_sur, float soundspeed, uint flags, uchar vol)
{
    if (sndActive) {
        hwDisableIrq();
        li->next = listenerList;
        if (listenerList != NULL) {
            listenerList->prev = li;
        }
        li->prev = NULL;
        listenerList = li;
        li->pos[0] = pos[0];
        li->pos[1] = pos[1];
        li->pos[2] = pos[2];
        li->dir[0] = dir[0];
        li->dir[1] = dir[1];
        li->dir[2] = dir[2];
        li->heading[0] = heading[0];
        li->heading[1] = heading[1];
        li->heading[2] = heading[2];
        li->down[0] = -up[0];
        li->down[1] = -up[1];
        li->down[2] = -up[2];
        li->surround_dis_front = front_sur;
        li->surround_dis_back = back_sur;
        li->soundspeed = soundspeed;
        MakeListenerMatrix(li);
        li->flags = flags;
        li->vol = vol / 127.0f;
        hwEnableIrq();
        return true;
    }
    return false;
}

/* Takes a listener out of the list, in which it has to be. Returns false, and does nothing, when the sound
   system is not active. */
bool __fastcall sndRemoveListener(SND_LISTENER *li)
{
    if (sndActive) {
        hwDisableIrq();
        if (li->next != NULL) {
            li->next->prev = li->prev;
        }
        if (li->prev != NULL) {
            li->prev->next = li->next;
        } else {
            listenerList = li->next;
        }
        hwEnableIrq();
        return true;
    }
    return false;
}

/* One step of the 3D sound, called in each service of the output: removes the emitters marked for it, starts
   those that wait, pauses the pausable ones nobody hears and takes them up again, and sets the volume,
   pannings and doppler factor of those that sound. An emitter whose sound is over waits for a new start when
   it is restartable, and is marked for removal when not. */
void __cdecl s3dHandle(void)
{
    SND_EMITTER *em;
    SND_EMITTER *next;
    float vol;
    float doppler;
    float xPan;
    float yPan;
    float zPan;

    ClearStartList();
    for (em = emitterList; em != NULL; em = next) {
        next = em->next;
        if ((em->flags & EMITTER_REMOVE) != 0) {
            EmitterShutdown(em);
            continue;
        }
        /* note: a paused emitter that is not continuous is not worked out: whether it is taken up again hangs
           on the volume left by an emitter before it in the list, which none may have set. The pannings, too,
           are such leftovers for an emitter that has no listener near enough. */
        if ((em->flags & (EMITTER_START | SND_EMITTER_CONTINOUS)) != 0) {
            CalcEmitter(em, &vol, &doppler, &xPan, &yPan, &zPan);
        }
        if ((em->flags & EMITTER_PAUSED) == 0) {
            if ((em->flags & EMITTER_START) != 0) {
                if (vol == 0.0f && (em->flags & SND_EMITTER_PAUSABLE) != 0) {
                    em->flags |= EMITTER_PAUSED;
                    em->flags &= ~EMITTER_START;
                } else if ((em->flags & SND_EMITTER_CONTINOUS) != 0) {
                    if (AddStartingEmitter(em, vol, xPan, yPan, zPan, doppler)) {
                        continue;
                    }
                } else {
                    /* note: EMITTER_START stays set when the sound starts, so that the next step starts it
                       once more */
                    em->vid = synthFXStart(em->fxid, MAX_VOLUME, SND_PAN_CENTER);
                    if (em->vid == SND_ID_ERROR) {
                        if ((em->flags & SND_EMITTER_RESTARTABLE) != 0) {
                            continue;
                        }
                        em->flags |= EMITTER_REMOVE;
                        em->flags &= ~EMITTER_START;
                    }
                }
            } else {
                em->vid = sndFXCheck(em->vid);
                if (em->vid == SND_ID_ERROR) {
                    if ((em->flags & SND_EMITTER_RESTARTABLE) != 0) {
                        em->flags |= EMITTER_START;
                    } else {
                        em->flags |= EMITTER_REMOVE;
                    }
                }
            }
            if (em->vid != SND_ID_ERROR) {
                if ((em->flags & SND_EMITTER_CONTINOUS) != 0) {
                    AddRunningEmitter(em, vol);
                }
                if (vol == 0.0f && (em->flags & SND_EMITTER_PAUSABLE) != 0) {
                    em->flags |= EMITTER_PAUSED;
                    synthSendKeyOff(em->vid);
                    em->vid = SND_ID_ERROR;
                } else {
                    SetFXParameters(em, vol, xPan, yPan, zPan, doppler);
                }
            }
            if ((em->flags & EMITTER_FADE_IN) != 0) {
                em->fade += FADE_IN_STEP;
                if (em->fade >= 1.0f) {
                    em->flags &= ~EMITTER_FADE_IN;
                }
            }
        } else if (vol != 0.0f) {
            em->flags &= ~EMITTER_PAUSED;
            em->flags |= EMITTER_START;
        }
    }
    StartContinousEmitters();
}

/* Empties the groups and the lists of starting and of running emitters, which s3dHandle fills anew in each
   step. */
void __cdecl ClearStartList(void)
{
    startGroupNum = 0;
    startListNumnum = 0;
    runListNum = 0;
}

/* Enters a continuous emitter that has a sound into its group's list of running emitters, the quietest
   first, and makes the group when it is the first of it. */
void __fastcall AddRunningEmitter(SND_EMITTER *em, float vol)
{
    int i;
    RUN_LIST *cur;
    RUN_LIST *prev;

    for (i = 0; i < startGroupNum; i++) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }
    /* note: the ends of startGroup and runList are not tested here, 32 entries each */
    if (i == startGroupNum) {
        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].id = em->group;
        startGroupNum++;
    }
    prev = NULL;
    for (cur = startGroup[i].running; cur != NULL; cur = cur->next) {
        if (cur->vol > vol) {
            break;
        }
        prev = cur;
    }
    if (prev == NULL) {
        startGroup[i].running = &runList[runListNum];
    } else {
        prev->next = &runList[runListNum];
    }
    runList[runListNum].next = cur;
    runList[runListNum].em = em;
    runList[runListNum].vol = vol;
    runListNum++;
}

/* Enters a continuous emitter that waits for its start into its group's start list, with what
   SetFXParameters needs once StartContinousEmitters has started it. Returns false when there is no room for
   the emitter or for its group. */
bool __fastcall AddStartingEmitter(SND_EMITTER *em, float vol, float xPan, float yPan, float zPan, float pitch)
{
    int i;
    START_LIST *cur;

    for (i = 0; i < startGroupNum; i++) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }
    if (i == startGroupNum) {
        if (startGroupNum == MAX_START_GROUPS) {
            return false;
        }
        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].id = em->group;
        startGroupNum++;
    }
    if (startListNumnum == MAX_STARTING_EMITTERS) {
        return false;
    }
    cur = startGroup[i].list;
    if (cur != NULL) {
        /* note: this looks like a list with the loudest first, but the new entry goes behind the first
           quieter one, not before it (behind the last where none is quieter), and the group's first entry
           always stays the first: 0.5, 0.9 and 0.7, added in this order, stand as 0.5, 0.7, 0.9 */
        for (; cur->next != NULL; cur = cur->next) {
            if (cur->vol < vol) {
                break;
            }
        }
        startListNum[startListNumnum].next = cur->next;
        cur->next = &startListNum[startListNumnum];
    } else {
        startListNum[startListNumnum].next = startGroup[i].list;
        startGroup[i].list = &startListNum[startListNumnum];
    }
    startListNum[startListNumnum].em = em;
    startListNum[startListNumnum].pitch = pitch;
    startListNum[startListNumnum].xPan = xPan;
    startListNum[startListNumnum].yPan = yPan;
    startListNum[startListNumnum].zPan = zPan;
    startListNum[startListNumnum].vol = vol;
    startListNumnum++;
    return true;
}

/* Starts the emitters of each group's start list, in the list's order. While the group has running emitters
   left to compare with, one is started only when it is louder than the quietest of them: at once by a clear
   margin, by a small one only when that was so in 20 steps; each start uses up one of the running ones. A
   sound starts silent and fades in. An emitter that is not started waits for the next step, but one whose
   sound could not be started and that is not restartable is marked for removal. */
void __cdecl StartContinousEmitters(void)
{
    int i;
    START_LIST *cur;
    SND_EMITTER *em;
    float louder;

    for (i = 0; i < startGroupNum; i++) {
        for (cur = startGroup[i].list; cur != NULL; cur = cur->next) {
            if (startGroup[i].running != NULL) {
                louder = cur->vol - startGroup[i].running->vol;
                if (louder <= START_MIN_LOUDER) {
                    continue;
                }
                if (louder <= START_AT_ONCE_LOUDER) {
                    /* the steps need not follow each other: a step without the margin leaves the count */
                    cur->em->vollevel_cnt++;
                    if (cur->em->vollevel_cnt < START_LOUDER_STEPS) {
                        continue;
                    }
                } else {
                    cur->em->vollevel_cnt = 0;
                }
            }
            em = cur->em;
            em->vid = synthFXStart(em->fxid, MAX_VOLUME, SND_PAN_CENTER);
            if (em->vid == SND_ID_ERROR) {
                if ((em->flags & SND_EMITTER_RESTARTABLE) == 0) {
                    em->flags |= EMITTER_REMOVE;
                    em->flags &= ~EMITTER_START;
                }
            } else {
                em->flags |= EMITTER_FADE_IN;
                em->fade = 0.0f;
                SetFXParameters(em, cur->vol, cur->xPan, cur->yPan, cur->zPan, cur->pitch);
                em->flags &= ~EMITTER_START;
                if (startGroup[i].running != NULL) {
                    startGroup[i].running = startGroup[i].running->next;
                }
            }
        }
    }
}

/* Starts with no emitters and no listeners. */
void __cdecl s3dInit(void)
{
    emitterList = NULL;
    listenerList = NULL;
}

/* The counterpart of s3dInit: there is nothing to give back. */
void __cdecl s3dExit(void)
{
}
