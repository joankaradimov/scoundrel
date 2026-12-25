#include "rs3d_decls.h"

/* sou: the sounds of the front end's views, as script natives and for the rollover sounds of the screen
   objects (object.c). A sound is a number from 0 to 255, a slot of sou_sounds that holds the id of a MusyX
   sound effect; sou_SoundLoadAllSounds gives the slots 1 to 147 the effect of the same number. The natives
   for volumes and for stopping all sounds are there for the scripts, but change nothing. */

/* Marks all 256 sound slots free and their FX ids unset at start-up; returns 0. */
int __cdecl sou_Initialize(void)
{
    int sound;

    for (sound = 0; sound < 256; sound++) {
        sou_sounds[sound].type = 0;
        sou_sounds[sound].fxid = -1;
    }
    return 0;
}

/* Frees all 256 sound slots at shutdown, the counterpart of sou_Initialize; nothing calls it. */
void __cdecl sou_Terminate(void)
{
    int sound;

    for (sound = 0; sound < 256; sound++)
        sou_SoundFree(sound);
}

/* Frees all 256 sou_sounds slots: sou_Terminate's body again, a second source function; nothing calls it. */
void __cdecl sou_SoundFreeAll(void)
{
    int sound;

    for (sound = 0; sound < 256; sound++)
        sou_SoundFree(sound);
}

/* Frees a sound slot and marks it type 2, sou_SoundLoad's sibling without an FX id; 0, or -105 outside 0..255. */
int __cdecl FUN_005033c5(int sound)
{
    int err = 0;

    if (sound < 0 || sound >= 256)
        return -105;
    sou_SoundFree(sound);
    sou_sounds[sound].type = 2;
    return err;
}

/* Script native: frees a sound slot and loads an FX id into it as type 1; 0, or -105 for a slot outside 0..255. */
int __cdecl sou_SoundLoad(int sound, int fxid)
{
    int err = 0;

    if (sound < 0 || sound >= 256)
        return -105;
    sou_SoundFree(sound);
    sou_sounds[sound].fxid = fxid;
    sou_sounds[sound].type = 1;
    return err;
}

/* Marks a sound slot as free (type 0), with no range check and its FX id left as it was. */
void __cdecl sou_SoundFree(int sound)
{
    sou_sounds[sound].type = 0;
}

/* Script native: keys off the MusyX voice handle unless it is negative; returns 0. */
int __cdecl sou_SoundStop(int handle)
{
    if (handle > -1)
        sndFXKeyOff(handle);
    return 0;
}

/* Script native: does nothing in this build; returns 0. */
int __cdecl sou_SoundStopAll(void)
{
    return 0;
}

/* Script native: does nothing in this build (hvol is not read); returns 0. */
int __cdecl sou_SoundSetHVol(int hvol)
{
    return 0;
}

/* Script native: does nothing in this build; returns 0. */
int __cdecl sou_SoundGetHVol(void)
{
    return 0;
}

/* Script native: starts a slot's FX and returns its voice id; -105 outside 0..255, -1 if free or no FX id. */
int __cdecl sou_SoundStart(int sound, int vol, int pan, int unused4)
{
    if (sound < 0 || sound >= 256)
        return -105;
    if (sou_sounds[sound].type == 0)
        return -1;
    if (sou_sounds[sound].fxid != -1)
        return sndFXStart((ushort)sou_sounds[sound].fxid, (byte)vol, (byte)pan);
    return -1;
}

/* Script native: checks the slot only; -105 for a slot outside 0..255, -1 for a free slot, else 0. */
int __cdecl sou_SoundSetVol(int sound, int vol)
{
    /* note: vol is not read: nothing sets a volume, and a loaded slot gives 0. */
    if (sound < 0 || sound >= 256)
        return -105;
    if (sou_sounds[sound].type == 0)
        return -1;
    return 0;
}

/* Script native: checks the slot only; -105 for a slot outside 0..255, -1 for a free slot, else 0. */
int __cdecl sou_SoundGetVol(int sound)
{
    /* note: no volume is read: a loaded slot gives 0. */
    if (sound < 0 || sound >= 256)
        return -105;
    if (sou_sounds[sound].type == 0)
        return -1;
    return 0;
}

/* Starts a slot's FX like sou_SoundStart, vol and pan outside 0..127 forced to 0xff; 0 (voice id dropped), -1, -105. */
int __cdecl sou_SoundPlay(int sound, int vol, int pan, int unused4, int unused5)
{
    if (sound < 0 || sound >= 256)
        return -105;
    if (sou_sounds[sound].type == 0)
        return -1;
    if ((vol < 0 || vol > 0x7f) && vol != 0xff)
        vol = 0xff;
    if ((pan < 0 || pan > 0x7f) && pan != 0xff)
        pan = 0xff;
    /* note: an unset FX id starts nothing and still returns 0, where sou_SoundStart returns -1. */
    if (sou_sounds[sound].fxid != -1)
        sndFXStart((ushort)sou_sounds[sound].fxid, (byte)vol, (byte)pan);
    return 0;
}

/* Script native: loads FX ids 1 to 147 into sound slots 1 to 147, each slot the FX id of its own number. */
void __cdecl sou_SoundLoadAllSounds(void)
{
    int sound;

    for (sound = 1; sound < 148; sound++)
        sou_SoundLoad(sound, sound);
}
