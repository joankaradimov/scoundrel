#include "rs3d_decls.h"

/* MusyX's sound groups. The game pushes a group of its project file by id: what the group names is
   looked up in the pool and in the sample directory and entered in the data layer's tables, from
   where the synthesizer takes it; popping the last group takes it out again. The module keeps the
   stack of the pushed groups, and starts a song by finding it in one of them. */

/* GROUP_DATA.type */
#ifndef GROUP_TYPE_SONG
#define GROUP_TYPE_SONG 0
#endif
#ifndef GROUP_TYPE_FX
#define GROUP_TYPE_FX 1
#endif

/* nextOff of the record that ends a chain, of a project's groups or of a pool's data */
#ifndef DATA_CHAIN_END
#define DATA_CHAIN_END 0xffffffff
#endif

/* the id that ends a group's id list, a sample directory and a song group's list of MIDI setups */
#ifndef DATA_ID_END
#define DATA_ID_END 0xffff
#endif

/* no sequence */
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* A part of a group: its offset counts from the group's first offset, macroOff, not from the start
   of the group. */
#define GROUP_PART(group, type, offset) ((type *)((uchar *)&(group)->macroOff + (offset)))

/* Empties the group stack. The data layer's tables keep what they hold. */
void __cdecl dataInitStack(void)
{
    groupStackDepth = 0;
}

/* Enters every curve of an id list that the pool has. */
void __fastcall InsertCurves(ushort *ref, POOL_DATA *pool)
{
    MEM_DATA *m;

    while (*ref != DATA_ID_END) {
        m = GetCurveAddr(*ref, pool);
        if (m != NULL) {
            dataInsertCurve(*ref, m->data.tab);
        }
        ref++;
    }
}

/* The pool's curve with this id, or NULL. */
MEM_DATA *__fastcall GetCurveAddr(ushort id, POOL_DATA *pool)
{
    return GetPoolAddr(id, (MEM_DATA *)((uchar *)pool + pool->curveOff));
}

/* The record with this id in the chain that starts at m, or NULL. */
MEM_DATA *__fastcall GetPoolAddr(ushort id, MEM_DATA *m)
{
    while (m->nextOff != DATA_CHAIN_END) {
        if (m->id == id) {
            return m;
        }
        m = (MEM_DATA *)((uchar *)m + m->nextOff);
    }
    return NULL;
}

/* Enters every keymap of an id list that the pool has. */
void __fastcall InsertKeymaps(ushort *ref, POOL_DATA *pool)
{
    MEM_DATA *m;

    while (*ref != DATA_ID_END) {
        m = GetKeymapAddr(*ref, pool);
        if (m != NULL) {
            dataInsertKeymap(*ref, m->data.map);
        }
        ref++;
    }
}

/* The pool's keymap with this id, or NULL. */
MEM_DATA *__fastcall GetKeymapAddr(ushort id, POOL_DATA *pool)
{
    return GetPoolAddr(id, (MEM_DATA *)((uchar *)pool + pool->keymapOff));
}

/* Enters every layer of an id list that the pool has. */
void __fastcall InsertLayers(ushort *ref, POOL_DATA *pool)
{
    MEM_DATA *m;

    while (*ref != DATA_ID_END) {
        m = GetLayerAddr(*ref, pool);
        if (m != NULL) {
            dataInsertLayer(*ref, m->data.layer.entry, (ushort)m->data.layer.num);
        }
        ref++;
    }
}

/* The pool's layer with this id, or NULL. */
MEM_DATA *__fastcall GetLayerAddr(ushort id, POOL_DATA *pool)
{
    return GetPoolAddr(id, (MEM_DATA *)((uchar *)pool + pool->layerOff));
}

/* Enters every sample of an id list that the sample directory has. samples is where the sample data
   starts, from which the directory's offsets count. */
void __fastcall InsertSamples(ushort *ref, void *samples, SDIR_DATA *sdir)
{
    SAMPLE_HEADER *header;
    void *smpdata;

    samples = hwTransAddr(samples);
    while (*ref != DATA_ID_END) {
        header = GetSampleAddr(*ref, samples, sdir, &smpdata);
        if (header != NULL) {
            dataInsertSample(*ref, header, smpdata);
        }
        ref++;
    }
}

/* The header of the sample with this id in the sample directory, and in *smpdata the address of the
   sample itself; NULL, with *smpdata as it was, when the directory does not have it. */
SAMPLE_HEADER *__fastcall GetSampleAddr(ushort sid, void *samples, SDIR_DATA *sdir, void **smpdata)
{
    SDIR_DATA *s;

    s = sdir;
    while (s->id != DATA_ID_END) {
        if (s->id == sid) {
            *smpdata = (uchar *)samples + s->offset;
            return &s->header;
        }
        s++;
    }
    return NULL;
}

/* Enters every sound effect of a group's table. */
void __fastcall InsertFXTab(FX_DATA *fd)
{
    int i;

    for (i = 0; i < fd->fxNum; i++) {
        dataInsertFX(fd->fx[i].fid, fd->fx[i].sfxid, fd->fx[i].pan, fd->fx[i].vol, fd->fx[i].prio,
                     fd->fx[i].maxVoices, fd->fx[i].attr);
    }
}

/* Takes every sound effect of a group's table out again. */
void __fastcall RemoveFXTab(FX_DATA *fd)
{
    int i;

    for (i = 0; i < fd->fxNum; i++) {
        dataRemoveFX(fd->fx[i].fid);
    }
}

/* Pushes the group with this id: finds it in the project, whose first group is prj_data, and enters
   its macros, samples, curves, keymaps and layers, and a sound-effect group's effects, in the data
   layer's tables. The tables and the stack point into all four files, which have to stay in memory
   until the group is popped and nothing of it plays any more: a voice goes on reading its macro and
   its sample, and a sequence the group's pages. Returns false when the sound system is off or the
   project has no such group. The result is true also when something was passed over: what the pool or
   the directory lacks, what a table has no room for, and an id that is entered already, which keeps
   its old entry (but a sound effect gets the new values).
   note: nothing checks that the stack has room: a 17th group would be stored over groupStackDepth,
   which lies right behind it. */
bool __fastcall sndPushGroup(GROUP_DATA *prj_data, ushort gid, void *samples, SDIR_DATA *sdir,
                             POOL_DATA *pool)
{
    GROUP_DATA *g;

    if (sndActive != 0) {
        g = prj_data;
        while (g->nextOff != DATA_CHAIN_END) {
            if (g->id == gid) {
                groupStack[groupStackDepth] = g;
                InsertMacros(GROUP_PART(g, ushort, g->macroOff), pool);
                InsertSamples(GROUP_PART(g, ushort, g->sampleOff), samples, sdir);
                InsertCurves(GROUP_PART(g, ushort, g->curveOff), pool);
                InsertKeymaps(GROUP_PART(g, ushort, g->keymapOff), pool);
                InsertLayers(GROUP_PART(g, ushort, g->layerOff), pool);
                if (g->type == GROUP_TYPE_FX) {
                    InsertFXTab(GROUP_PART(g, FX_DATA, g->data.fx.tableOff));
                }
                groupStackDepth++;
                return true;
            }
            g = (GROUP_DATA *)((uchar *)g + g->nextOff);
        }
    }
    return false;
}

/* Enters every macro of an id list that the pool has. */
void __fastcall InsertMacros(ushort *ref, POOL_DATA *pool)
{
    MEM_DATA *m;

    while (*ref != DATA_ID_END) {
        m = GetMacroAddr(*ref, pool);
        if (m != NULL) {
            dataInsertMacro(*ref, m->data.cmd);
        }
        ref++;
    }
}

/* The pool's macro with this id, or NULL. */
MEM_DATA *__fastcall GetMacroAddr(ushort id, POOL_DATA *pool)
{
    return GetPoolAddr(id, (MEM_DATA *)((uchar *)pool + pool->macroOff));
}

/* Pops the group pushed last and takes out of the data layer's tables what it names. Returns false
   when the sound system is off or no group is pushed.
   note: an id that another pushed group names too is gone for that group as well, since the tables
   hold an id once and count no users. */
bool __cdecl sndPopGroup(void)
{
    GROUP_DATA *g;

    if (sndActive != 0 && groupStackDepth != 0) {
        groupStackDepth--;
        g = groupStack[groupStackDepth];
        RemoveMacros(GROUP_PART(g, ushort, g->macroOff));
        RemoveSamples(GROUP_PART(g, ushort, g->sampleOff));
        RemoveCurves(GROUP_PART(g, ushort, g->curveOff));
        RemoveKeymaps(GROUP_PART(g, ushort, g->keymapOff));
        RemoveLayers(GROUP_PART(g, ushort, g->layerOff));
        if (g->type == GROUP_TYPE_FX) {
            RemoveFXTab(GROUP_PART(g, FX_DATA, g->data.fx.tableOff));
        }
        return true;
    }
    return false;
}

/* Takes every macro of an id list out of its table. */
void __fastcall RemoveMacros(ushort *ref)
{
    while (*ref != DATA_ID_END) {
        dataRemoveMacro(*ref);
        ref++;
    }
}

/* Takes every curve of an id list out of its table. */
void __fastcall RemoveCurves(ushort *ref)
{
    while (*ref != DATA_ID_END) {
        dataRemoveCurve(*ref);
        ref++;
    }
}

/* Takes every keymap of an id list out of its table. */
void __fastcall RemoveKeymaps(ushort *ref)
{
    while (*ref != DATA_ID_END) {
        dataRemoveKeymap(*ref);
        ref++;
    }
}

/* Takes every layer of an id list out of its table. */
void __fastcall RemoveLayers(ushort *ref)
{
    while (*ref != DATA_ID_END) {
        dataRemoveLayer(*ref);
        ref++;
    }
}

/* Takes every sample of an id list out of its table. */
void __fastcall RemoveSamples(ushort *ref)
{
    while (*ref != DATA_ID_END) {
        dataRemoveSample(*ref);
        ref++;
    }
}

/* Does nothing with its arguments and returns false. Nothing in the program calls it. */
bool __fastcall dataUnusedStub(uint unused1, ushort unused2, uint unused3, uint unused4)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;
    (void)unused4;
    return false;
}

/* Starts the song sid of the pushed song group sgid. arrfile is the song's own data, and para how to
   play it, or NULL for the defaults. With irq_call 0 the start is made under the sound library's
   lock; with any other value no lock is taken here. Returns the sequence's id, or SND_ID_ERROR when
   the sound system is off, the group is not pushed, is no song group or has no such song, or all
   sequences are in use. Of two pushed groups with one id only the first pushed is searched. */
uint __fastcall seqPlaySong(ushort sgid, ushort sid, void *arrfile, SND_PLAYPARA *para,
                            byte irq_call)
{
    int i;
    GROUP_DATA *g;
    SEQ_PAGE *norm;
    SEQ_PAGE *drum;
    MIDISETUP *midiSetup;
    uint seqId;

    if (sndActive != 0) {
        for (i = 0; i < groupStackDepth; i++) {
            if (groupStack[i]->id == sgid) {
                if (groupStack[i]->type == GROUP_TYPE_SONG) {
                    g = groupStack[i];
                    norm = GROUP_PART(g, SEQ_PAGE, g->data.song.normpageOff);
                    drum = GROUP_PART(g, SEQ_PAGE, g->data.song.drumpageOff);
                    for (midiSetup = GROUP_PART(g, MIDISETUP, g->data.song.midiSetupOff);
                         midiSetup->songId != DATA_ID_END; midiSetup++) {
                        if (midiSetup->songId == sid) {
                            if (irq_call != 0) {
                                seqId = seqStartPlay(norm, drum, midiSetup, arrfile, para);
                            } else {
                                hwDisableIrq();
                                seqId = seqStartPlay(norm, drum, midiSetup, arrfile, para);
                                hwEnableIrq();
                            }
                            return seqId;
                        }
                    }
                }
                return SND_ID_ERROR;
            }
        }
    }
    return SND_ID_ERROR;
}

/* Starts a song as seqPlaySong does, taking the sound library's lock for it. */
uint __fastcall sndSeqPlay(ushort sgid, ushort sid, void *arrfile, SND_PLAYPARA *para)
{
    return seqPlaySong(sgid, sid, arrfile, para, 0);
}
