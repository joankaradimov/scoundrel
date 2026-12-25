#include "rs3d_decls.h"

/* queue.c: a speech_queue, a list of speech clips played one after the other with a pause between them. The
   spoken texts of the front end are played with it: the level briefings, the descriptions of the craft in
   the hangar, and the biographies and speech samples of the title's screens. The owner calls queue_Update
   each frame until it returns true; a queue that is stopped fades its clip out over a second. */

#ifndef SPEECH_MAX_QUEUE_LENGTH
#define SPEECH_MAX_QUEUE_LENGTH 8
#endif

/* ends a list of speech ids */
#ifndef SPEECH_IDS_END
#define SPEECH_IDS_END 0xffff
#endif

/* Creates a queue that plays the speech clips of ids, a list of at most SPEECH_MAX_QUEUE_LENGTH ids
   that SPEECH_IDS_END ends, at volume and with a pause of delay seconds after each clip. The list is
   copied. The speech volume scale is set back to 1. Nothing plays before queue_Update is called. */
speech_queue * __cdecl queue_Create(ushort *ids, float delay, uchar volume)
{
    ushort i;
    speech_queue *q;

    q = gsys_malloc(sizeof(speech_queue), 0);
    if (q == NULL) {
        _assert("q", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\queue.c", 28);
    }
    q->Delay = delay;
    q->Volume = volume;
    q->Timer = 0.0f;
    q->Current = 0;
    q->Voice = 0;
    q->Playing = false;
    q->Stopping = false;
    q->Fade = 0.0f;
    SpeechSetVolumeScale(1.0f);
    i = 0;
    while (ids[i] != SPEECH_IDS_END) {
        /* note: the ninth id of a list too long is written, over Count, before the assert sees it */
        q->Ids[i] = ids[i];
        i++;
        if (i > SPEECH_MAX_QUEUE_LENGTH) {
            _assert("i <= SPEECH_MAX_QUEUE_LENGTH", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\queue.c", 45);
        }
    }
    q->Count = i;
    return q;
}

/* Advances a queue by dt seconds: starts its next clip, waits for the clip's end and then for the
   pause after it. After queue_Stop it fades the clip that plays out over a second instead. Returns
   true when the queue is over, and the caller must not use it again: it has been freed, unless a
   clip was faded out. true for a NULL q too. */
bool __cdecl queue_Update(speech_queue *q, float dt)
{
    if (q == NULL) {
        return true;
    }
    if (q->Stopping == true) {
        if (q->Voice == 0) {
            gsys_free(q);
            return true;
        }
        q->Fade += dt;
        if (q->Fade > 1.0f) {
            q->Fade = 1.0f;
        }
        SpeechSetVolumeScale(1.0f - q->Fade);
        if (q->Fade == 1.0f) {
            /* note: q is not freed here */
            SpeechStop(q->Voice);
            return true;
        }
        return false;
    }
    if (q->Playing) {
        if (q->Voice != 0) {
            if (!SpeechIsBusy(q->Voice)) {
                q->Voice = 0;
            }
        } else {
            q->Timer += dt;
            if (q->Timer > q->Delay) {
                q->Timer = 0.0f;
                q->Playing = false;
            }
        }
    } else {
        if (q->Current == q->Count) {
            gsys_free(q);
            return true;
        }
        q->Voice = SpeechStartLine(q->Ids[q->Current], q->Volume);
        q->Playing = true;
        q->Current++;
    }
    return false;
}

/* Makes a queue end early: the next calls of queue_Update fade it out. q must not be NULL. */
void __cdecl queue_Stop(speech_queue *q)
{
    q->Stopping = true;
}
