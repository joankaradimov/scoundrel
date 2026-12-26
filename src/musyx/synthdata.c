#include "rs3d_decls.h"

/* MusyX's data layer: the tables that find a sound's data by its id. sndPushGroup enters what a
   sound group names (macros, samples, curves, keymaps, layers and sound effects), sndPopGroup takes
   it out again, and the synthesizer looks it up when it starts a sound or runs a macro. Each table
   is an array sorted by id, the macros' within each group of ids alone, and searched by halves. An
   effect is held in its table; of the rest a table holds only the address, so the data has to stay
   in memory as long as its entry. */

/* the room in each of the keymap, layer, curve, sample and sound-effect tables */
#ifndef DATA_MAX_ENTRIES
#define DATA_MAX_ENTRIES 256
#endif

/* The macros of all ids share one table. Ids that differ only in their low six bits are a group,
   whose macros lie side by side; macroGroups says where, and how many there are. */
#ifndef DATA_MAX_MACROS
#define DATA_MAX_MACROS 1024
#endif
#ifndef DATA_MACRO_GROUPS
#define DATA_MACRO_GROUPS 512
#endif
#ifndef DATA_MACRO_GROUP_SHIFT
#define DATA_MACRO_GROUP_SHIFT 6
#endif

/* the volume group of a sound effect that has been given no other */
#ifndef FX_DEFAULT_VOLGROUP
#define FX_DEFAULT_VOLGROUP 31
#endif

/* SAMPLE_HEADER.length: the length in the low 24 bits, the kind of compression above them */
#ifndef SAMPLE_LENGTH_MASK
#define SAMPLE_LENGTH_MASK 0xffffff
#endif
#ifndef SAMPLE_COMPTYPE_SHIFT
#define SAMPLE_COMPTYPE_SHIFT 24
#endif

/* Enters a keymap under its id; keymapdata is its first entry, one for each of the 128 keys. Returns
   false, with the table as it was, when the id is there already or the table is full. */
bool __fastcall dataInsertKeymap(ushort cid, KEYMAP *keymapdata)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < keymapNum && keymapTable[i].id < cid; i++) {
    }
    if (i < keymapNum) {
        if (keymapTable[i].id == cid) {
            hwEnableIrq();
            return false;
        }
        if (keymapNum >= DATA_MAX_ENTRIES) {
            hwEnableIrq();
            return false;
        }
        for (j = keymapNum - 1; j >= i; j--) {
            keymapTable[j + 1] = keymapTable[j];
        }
    } else if (keymapNum >= DATA_MAX_ENTRIES) {
        hwEnableIrq();
        return false;
    }
    keymapNum++;
    keymapTable[i].id = cid;
    keymapTable[i].data = keymapdata;
    hwEnableIrq();
    return true;
}

/* Takes the keymap with this id out of the table. Returns false when there is none. */
bool __fastcall dataRemoveKeymap(ushort sid)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < keymapNum && keymapTable[i].id != sid; i++) {
    }
    if (i == keymapNum) {
        hwEnableIrq();
        return false;
    }
    for (j = i + 1; j < keymapNum; j++) {
        keymapTable[j - 1] = keymapTable[j];
    }
    keymapNum--;
    hwEnableIrq();
    return true;
}

/* Enters a layer, size entries from layerdata on, under its id. Returns false, with the table as it
   was, when the id is there already or the table is full. */
bool __fastcall dataInsertLayer(ushort cid, LAYER *layerdata, ushort size)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < layerNum && layerTable[i].id < cid; i++) {
    }
    if (i < layerNum) {
        if (layerTable[i].id == cid) {
            hwEnableIrq();
            return false;
        }
        if (layerNum >= DATA_MAX_ENTRIES) {
            hwEnableIrq();
            return false;
        }
        for (j = layerNum - 1; j >= i; j--) {
            layerTable[j + 1] = layerTable[j];
        }
    } else if (layerNum >= DATA_MAX_ENTRIES) {
        hwEnableIrq();
        return false;
    }
    layerNum++;
    layerTable[i].id = cid;
    layerTable[i].data = layerdata;
    layerTable[i].num = size;
    hwEnableIrq();
    return true;
}

/* Takes the layer with this id out of the table. Returns false when there is none. */
bool __fastcall dataRemoveLayer(ushort sid)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < layerNum && layerTable[i].id != sid; i++) {
    }
    if (i == layerNum) {
        hwEnableIrq();
        return false;
    }
    for (j = i + 1; j < layerNum; j++) {
        layerTable[j - 1] = layerTable[j];
    }
    layerNum--;
    hwEnableIrq();
    return true;
}

/* Enters a curve under its id: a table of volumes or the four numbers of an envelope, as the macro
   that names it reads it. Returns false, with the table as it was, when the id is there already or
   the table is full. */
bool __fastcall dataInsertCurve(ushort cid, void *curvedata)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < curveNum && curveTable[i].id < cid; i++) {
    }
    if (i < curveNum) {
        if (curveTable[i].id == cid) {
            hwEnableIrq();
            return false;
        }
        if (curveNum >= DATA_MAX_ENTRIES) {
            hwEnableIrq();
            return false;
        }
        for (j = curveNum - 1; j >= i; j--) {
            curveTable[j + 1] = curveTable[j];
        }
    } else if (curveNum >= DATA_MAX_ENTRIES) {
        hwEnableIrq();
        return false;
    }
    curveNum++;
    curveTable[i].id = cid;
    curveTable[i].data = curvedata;
    hwEnableIrq();
    return true;
}

/* Takes the curve with this id out of the table. Returns false when there is none. */
bool __fastcall dataRemoveCurve(ushort sid)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < curveNum && curveTable[i].id != sid; i++) {
    }
    if (i == curveNum) {
        hwEnableIrq();
        return false;
    }
    for (j = i + 1; j < curveNum; j++) {
        curveTable[j - 1] = curveTable[j];
    }
    curveNum--;
    hwEnableIrq();
    return true;
}

/* Enters a sample under its id: sdir is the header in its sample directory's entry, smp_data the
   sample itself. Returns false, with the table as it was, when the id is there already or the table
   is full. */
bool __fastcall dataInsertSample(ushort sid, SAMPLE_HEADER *sdir, void *smp_data)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < sampleNum && sampleTable[i].id < sid; i++) {
    }
    if (i < sampleNum) {
        if (sampleTable[i].id == sid) {
            hwEnableIrq();
            return false;
        }
        if (sampleNum >= DATA_MAX_ENTRIES) {
            hwEnableIrq();
            return false;
        }
        for (j = sampleNum - 1; j >= i; j--) {
            sampleTable[j + 1] = sampleTable[j];
        }
    } else if (sampleNum >= DATA_MAX_ENTRIES) {
        hwEnableIrq();
        return false;
    }
    sampleNum++;
    sampleTable[i].id = sid;
    sampleTable[i].header = sdir;
    sampleTable[i].data = smp_data;
    hwEnableIrq();
    return true;
}

/* Takes the sample with this id out of the table. Returns false when there is none. */
bool __fastcall dataRemoveSample(ushort sid)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < sampleNum && sampleTable[i].id != sid; i++) {
    }
    if (i == sampleNum) {
        hwEnableIrq();
        return false;
    }
    for (j = i + 1; j < sampleNum; j++) {
        sampleTable[j - 1] = sampleTable[j];
    }
    sampleNum--;
    hwEnableIrq();
    return true;
}

/* Enters a sound effect under its id: sfxid is the macro, keymap or layer it plays, the rest what it
   is played with. An effect that is there already gets the new values. Either way its volume group
   is the default one again. Returns false when the id is new and the table is full. */
bool __fastcall dataInsertFX(ushort fid, ushort sfxid, byte pan, byte vol, byte prio, byte maxVoices,
                             byte attr)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < fxNum && fxTable[i].fid < fid; i++) {
    }
    if (i < fxNum) {
        if (fxTable[i].fid != fid) {
            if (fxNum >= DATA_MAX_ENTRIES) {
                hwEnableIrq();
                return false;
            }
            for (j = fxNum - 1; j >= i; j--) {
                fxTable[j + 1] = fxTable[j];
            }
            fxNum++;
        }
    } else {
        if (fxNum >= DATA_MAX_ENTRIES) {
            hwEnableIrq();
            return false;
        }
        fxNum++;
    }
    fxTable[i].fid = fid;
    fxTable[i].sfxid = sfxid;
    fxTable[i].pan = pan;
    fxTable[i].vol = vol;
    fxTable[i].prio = prio;
    fxTable[i].maxVoices = maxVoices;
    fxTable[i].attr = attr;
    fxTable[i].vGroup = FX_DEFAULT_VOLGROUP;
    hwEnableIrq();
    return true;
}

/* Takes the sound effect with this id out of the table. Returns false when there is none. */
bool __fastcall dataRemoveFX(ushort fid)
{
    int i;
    int j;

    hwDisableIrq();
    for (i = 0; i < fxNum && fxTable[i].fid != fid; i++) {
    }
    if (i == fxNum) {
        hwEnableIrq();
        return false;
    }
    for (j = i + 1; j < fxNum; j++) {
        fxTable[j - 1] = fxTable[j];
    }
    fxNum--;
    hwEnableIrq();
    return true;
}

/* Enters a macro, whose first step is macroaddr, under its id, which has to be below 0x8000: the
   groups end there, and nothing checks it. Returns false when the id is there already or the table
   is full. */
bool __fastcall dataInsertMacro(ushort mid, MSTEP *macroaddr)
{
    int group;
    int base; /* where the group's macros start */
    int pos;  /* where the new one goes */
    int i;

    hwDisableIrq();
    group = mid >> DATA_MACRO_GROUP_SHIFT;
    if (macroGroups[group].num == 0) {
        /* an empty group starts behind all the others */
        pos = base = macroGroups[group].subTabIndex = (ushort)macroNum;
    } else {
        base = macroGroups[group].subTabIndex;
        for (i = 0; i < macroGroups[group].num && macroTable[base + i].id < mid; i++) {
        }
        if (i < macroGroups[group].num) {
            pos = base + i;
            if (macroTable[pos].id == mid) {
                hwEnableIrq();
                return false;
            }
        } else {
            pos = base + i;
        }
    }

    if (macroNum < DATA_MAX_MACROS) {
        for (i = 0; i < DATA_MACRO_GROUPS; i++) {
            if (macroGroups[i].subTabIndex > base) {
                macroGroups[i].subTabIndex++;
            }
        }
        for (i = macroNum - 1; i >= pos; i--) {
            macroTable[i + 1] = macroTable[i];
        }
        macroTable[pos].id = mid;
        macroTable[pos].data = macroaddr;
        macroGroups[group].num++;
        macroNum++;
        hwEnableIrq();
        return true;
    }
    hwEnableIrq();
    return false;
}

/* Takes the macro with this id, below 0x8000 like dataInsertMacro's, out of the table, if it is
   there.
   note: it returns false in every case, where the other dataRemove functions return true for an
   entry they took out. */
bool __fastcall dataRemoveMacro(ushort mid)
{
    int group;
    int base; /* where the group's macros start */
    int i;

    hwDisableIrq();
    group = mid >> DATA_MACRO_GROUP_SHIFT;
    if (macroGroups[group].num != 0) {
        base = macroGroups[group].subTabIndex;
        for (i = 0; i < macroGroups[group].num && macroTable[base + i].id != mid; i++) {
        }
        if (i < macroGroups[group].num) {
            for (i = base + i + 1; i < macroNum; i++) {
                macroTable[i - 1] = macroTable[i];
            }
            for (i = 0; i < DATA_MACRO_GROUPS; i++) {
                if (macroGroups[i].subTabIndex > base) {
                    macroGroups[i].subTabIndex--;
                }
            }
            macroGroups[group].num--;
            macroNum--;
        }
    }
    hwEnableIrq();
    return false;
}

/* Searches the num elements of len bytes at base, sorted in cmp's order, by halves. cmp gets the key
   and an element, in this order, and returns less than 0, 0 or more than 0 as the key comes before
   the element, is equal to it or comes behind it. Returns the element equal to the key, or NULL. */
void * __fastcall sndBSearch(void *key, void *base, int num, int len, datacmp cmp)
{
    int lo; /* it and hi count the elements from 1 */
    int hi;
    int mid;
    int rel;
    void *elem;

    if (num != 0) {
        lo = 1;
        hi = num;
        do {
            mid = (lo + hi) >> 1;
            elem = (byte *)base + len * (mid - 1);
            rel = cmp(key, elem);
            if (rel == 0) {
                return elem;
            }
            if (rel < 0) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        } while (lo <= hi);
    }
    return NULL;
}

/* Compares two entries of the macro table by their ids, for sndBSearch. */
int __cdecl maccmp(void *p1, void *p2)
{
    return ((MAC_SUBTAB *)p1)->id - ((MAC_SUBTAB *)p2)->id;
}

/* The first step of the macro with this id, which has to be below 0x8000, or NULL when there is
   none. */
MSTEP * __fastcall dataGetMacro(ushort mid)
{
    macroGroup = mid >> DATA_MACRO_GROUP_SHIFT;
    if (macroGroups[macroGroup].num != 0) {
        macroBase = macroGroups[macroGroup].subTabIndex;
        macroKey.id = mid;
        macroResult = sndBSearch(&macroKey, &macroTable[macroBase], macroGroups[macroGroup].num,
                                 sizeof(MAC_SUBTAB), maccmp);
        if (macroResult != NULL) {
            return macroResult->data;
        }
    }
    return NULL;
}

/* Compares two entries of the sample table by their ids, for sndBSearch. */
int __cdecl smpcmp(void *p1, void *p2)
{
    return ((SAMPLE_TAB *)p1)->id - ((SAMPLE_TAB *)p2)->id;
}

/* Fills newsmp with what is known of the sample with this id, to be played from its start (offset
   0), and returns 0. Returns -1 when there is none, and newsmp stays as it was. */
int __fastcall dataGetSample(ushort sid, SAMPLE_INFO *newsmp)
{
    sampleKey.id = sid;
    sampleResult = sndBSearch(&sampleKey, sampleTable, sampleNum, sizeof(SAMPLE_TAB), smpcmp);
    if (sampleResult != NULL) {
        sampleHeader = sampleResult->header;
        newsmp->info = sampleHeader->info;
        newsmp->addr = sampleResult->data;
        newsmp->offset = 0;
        newsmp->loop = sampleHeader->loopOffset;
        newsmp->length = sampleHeader->length & SAMPLE_LENGTH_MASK;
        newsmp->loopLength = sampleHeader->loopLength;
        newsmp->compType = (byte)(sampleHeader->length >> SAMPLE_COMPTYPE_SHIFT);
        return 0;
    }
    return -1;
}

/* Compares two entries of the curve table, or of the keymap table, by their ids, for sndBSearch. */
int __cdecl curvecmp(void *p1, void *p2)
{
    return ((DATA_TAB *)p1)->id - ((DATA_TAB *)p2)->id;
}

/* The curve with this id, or NULL when there is none. */
void * __fastcall dataGetCurve(ushort cid)
{
    curveKey.id = cid;
    curveResult = sndBSearch(&curveKey, curveTable, curveNum, sizeof(DATA_TAB), curvecmp);
    if (curveResult != NULL) {
        return curveResult->data;
    }
    return NULL;
}

/* The first entry of the keymap with this id, or NULL when there is none. */
KEYMAP * __fastcall dataGetKeymap(ushort cid)
{
    keymapKey.id = cid;
    keymapResult = sndBSearch(&keymapKey, keymapTable, keymapNum, sizeof(DATA_TAB), curvecmp);
    if (keymapResult != NULL) {
        return keymapResult->data;
    }
    return NULL;
}

/* Compares two entries of the layer table by their ids, for sndBSearch. */
int __cdecl layercmp(void *p1, void *p2)
{
    return ((LAYER_TAB *)p1)->id - ((LAYER_TAB *)p2)->id;
}

/* The first entry of the layer with this id, the number of its entries in *n; or NULL when there is
   none, and *n stays as it was. */
LAYER * __fastcall dataGetLayer(ushort cid, ushort *n)
{
    layerKey.id = cid;
    layerResult = sndBSearch(&layerKey, layerTable, layerNum, sizeof(LAYER_TAB), layercmp);
    if (layerResult != NULL) {
        *n = layerResult->num;
        return layerResult->data;
    }
    return NULL;
}

/* Compares two entries of the sound-effect table by their ids, for sndBSearch. */
int __cdecl fxcmp(void *p1, void *p2)
{
    return ((FX_TAB *)p1)->fid - ((FX_TAB *)p2)->fid;
}

/* The table's own entry of the sound effect with this id, or NULL when there is none. It may be
   changed there; dataInsertFX and dataRemoveFX move the entries. */
FX_TAB * __fastcall dataGetFX(ushort fid)
{
    fxKey.fid = fid;
    return sndBSearch(&fxKey, fxTable, fxNum, sizeof(FX_TAB), fxcmp);
}

/* Empties the tables, each time the sound system starts.
   note: all but the sound effects' one, whose count stays as it is. */
void __cdecl dataInit(void)
{
    int i;

    sampleNum = 0;
    curveNum = 0;
    keymapNum = 0;
    layerNum = 0;
    macroNum = 0;
    for (i = 0; i < DATA_MACRO_GROUPS; i++) {
        macroGroups[i].num = 0;
        macroGroups[i].subTabIndex = 0;
    }
}
