#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* pc_cifr.c: force feedback on the first joystick, by way of an I-Force project file and DirectInput. A
   cifr_project has six slots, each for a range of effect names and holding the effects of one name at a
   time; the functions create, start, stop and release a slot's effects and set their direction (degrees),
   gain (percent) and duration (milliseconds). Everything here does nothing while gsys_ff_disabled is set.
   Which of the game's effects plays when is up to the callers. */

/* DirectInput's own constants (dinput.h), under the SDK's names */
#ifndef DIERR_MOREDATA
#define DIERR_MOREDATA ((HRESULT)0x80040202L)
#endif
#ifndef DIEFF_OBJECTIDS
#define DIEFF_OBJECTIDS 0x00000001
#endif
#ifndef DIEFF_POLAR
#define DIEFF_POLAR 0x00000020
#endif
#ifndef DIEP_DURATION
#define DIEP_DURATION 0x00000001
#endif
#ifndef DIEP_GAIN
#define DIEP_GAIN 0x00000004
#endif
#ifndef DIEP_DIRECTION
#define DIEP_DIRECTION 0x00000040
#endif
#ifndef DIEP_TYPESPECIFICPARAMS
#define DIEP_TYPESPECIFICPARAMS 0x00000100
#endif
#ifndef DIEP_ALLPARAMS_DX5
#define DIEP_ALLPARAMS_DX5 0x000001FF
#endif
#ifndef DIEP_START
#define DIEP_START 0x20000000
#endif
#ifndef DIEP_NORESTART
#define DIEP_NORESTART 0x40000000
#endif
#ifndef DIEGES_PLAYING
#define DIEGES_PLAYING 0x00000001
#endif

/* the number of effect slots of a project, and of axes of an effect */
#ifndef CIFR_NUM_EFFECTS
#define CIFR_NUM_EFFECTS 6
#endif
#ifndef CIFR_NUM_AXES
#define CIFR_NUM_AXES 32
#endif

/* Clears the project record and its six effect slots, and caches the first joystick's two
   DirectInput device pointers. Releases nothing; does nothing when force feedback is off.
   note: a slot's type-specific parameter buffer is not freed either, its pointer is cleared first */
void __cdecl pc_cifr_ResetProject(cifr_project *proj)
{
    int i;
    cifr_effect *e;

    if (gsys_ff_disabled) {
        return;
    }
    proj->field_0x0 = 0;
    proj->handle = NULL;
    proj->field_0x44 = 0;
    for (i = 0; i < CIFR_NUM_EFFECTS; i++) {
        proj->effects[i].name_index = -1;
        proj->effects[i].name[0] = '\0';
        proj->effects[i].name_index_last = 0xffffffff;
        e = &proj->effects[i];
        e->num_effects = 0;
        e->effects = NULL;
        e->type_params = NULL;
        pc_cifr_ResetEffectDesc(e);
    }
    pc_cifr_device = gsys_joysticks[0].device;
    pc_cifr_device2 = gsys_joysticks[0].device2;
}

/* Releases the slots' effects, then the I-Force project, and clears the record; nothing when force
   feedback is off. */
void __cdecl pc_cifr_ReleaseProject(cifr_project *proj)
{
    if (gsys_ff_disabled) {
        return;
    }
    pc_cifr_ReleaseProjectEffects(proj);
    if (proj->handle != NULL) {
        IFReleaseProject(proj->handle);
    }
    pc_cifr_ResetProject(proj);
}

/* Loads an I-Force project file and gives each slot its range of effect names: slot i serves the
   names up to name_index_last[i] and starts on the first of them. Returns the number of slots,
   -1 when the file did not load, 0 when force feedback is off. */
int __cdecl pc_cifr_LoadProject(cifr_project *proj, char *file_name, int *name_index_last, char **names)
{
    int i;
    int name_index;

    if (gsys_ff_disabled) {
        return 0;
    }
    proj->handle = IFLoadProjectFile(file_name, pc_cifr_device2);
    if (proj->handle == NULL) {
        return -1;
    }
    for (i = 0; i < CIFR_NUM_EFFECTS; i++) {
        name_index = 0;
        if (i > 0) {
            name_index = name_index_last[i - 1] + 1;
        }
        proj->effects[i].name_index = name_index;
        strcpy(proj->effects[i].name, names[name_index]);
        proj->effects[i].name_index_last = name_index_last[i];
    }
    return CIFR_NUM_EFFECTS;
}

/* Creates the effects of all six slots by the names they hold; returns how many slots succeeded,
   -1 without a device or a project, 0 when force feedback is off. */
int __cdecl pc_cifr_CreateProjectEffects(cifr_project *proj)
{
    int i;
    int created = 0;

    if (gsys_ff_disabled) {
        return 0;
    }
    if (pc_cifr_device2 == NULL || proj->handle == NULL) {
        return -1;
    }
    for (i = 0; i < CIFR_NUM_EFFECTS; i++) {
        if (pc_cifr_CreateEffect(&proj->effects[i], proj->effects[i].name, proj->handle)) {
            created++;
        }
    }
    return created;
}

/* Releases the effects of all six slots; returns for how many slots the DLL reported success, -1
   without a device or a project, 0 when force feedback is off. */
int __cdecl pc_cifr_ReleaseProjectEffects(cifr_project *proj)
{
    int i;
    int released = 0;

    if (gsys_ff_disabled) {
        return 0;
    }
    if (pc_cifr_device2 == NULL || proj->handle == NULL) {
        return -1;
    }
    for (i = 0; i < CIFR_NUM_EFFECTS; i++) {
        if (pc_cifr_ReleaseEffect(&proj->effects[i], proj->handle)) {
            released++;
        }
    }
    return released;
}

/* Creates the named effects of a project in a slot and reads back each one's parameters, with a
   type-specific parameter buffer of the size DirectInput asks for. */
bool __cdecl pc_cifr_CreateEffect(cifr_effect *e, char *name, void *project)
{
    int i;
    int size;
    HRESULT hr;

    if (gsys_ff_disabled || e == NULL) {
        return false;
    }
    if (e->effects != NULL) {
        pc_cifr_ReleaseEffect(e, project);
    }
    e->effects = IFCreateEffects(project, name, &e->num_effects);
    if (e->effects == NULL) {
        return false;
    }
    /* note: every effect of the slot is read into the same description; the last one's stays */
    for (i = 0; i < e->num_effects; i++) {
        pc_cifr_ResetEffectDesc(e);
        hr = e->effects[i]->lpVtbl->GetParameters(e->effects[i], (LPDIEFFECT)&e->eff, DIEP_ALLPARAMS_DX5);
        if (hr == DIERR_MOREDATA) {
            size = e->eff.cbTypeSpecificParams;
            pc_cifr_ResetEffectDesc(e);
            if (!(size > 0)) {
                _assert("size > 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\PC_force\\PC_cifr.c", 205);
            }
            e->type_params = gsys_malloc(size, 0);
            e->eff.cbTypeSpecificParams = size;
            e->eff.lpvTypeSpecificParams = e->type_params;
            hr = e->effects[i]->lpVtbl->GetParameters(e->effects[i], (LPDIEFFECT)&e->eff, DIEP_ALLPARAMS_DX5);
        }
        if (hr != 0) {
            IFReleaseEffects(project, e->effects);
            e->effects = NULL;
            return false;
        }
    }
    return true;
}

/* Releases a slot's effects; returns the low byte of the DLL's BOOL, false when there was nothing to release. */
bool __cdecl pc_cifr_ReleaseEffect(cifr_effect *e, void *project)
{
    bool ok;

    if (gsys_ff_disabled) {
        return false;
    }
    if (e->effects == NULL) {
        return false;
    }
    ok = (bool)IFReleaseEffects(project, e->effects);
    e->effects = NULL;
    return ok;
}

/* Starts every effect of a slot once; without restart, a slot already playing is left alone (0).
   Returns 1 on success, -1 on failure or without force feedback, a device or effects. */
int __cdecl pc_cifr_StartEffect(cifr_effect *e, bool restart)
{
    int i;
    HRESULT hr;

    if (gsys_ff_disabled) {
        return -1;
    }
    if (pc_cifr_device2 == NULL || e->effects == NULL) {
        return -1;
    }
    if (!restart && pc_cifr_IsEffectPlaying(e)) {
        return 0;
    }
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->Start(e->effects[i], 1, 0);
        if (hr < 0) {
            return -1;
        }
    }
    return 1;
}

/* Stops every effect of a slot; false when there is none or a Stop call fails. */
bool __cdecl pc_cifr_StopEffect(cifr_effect *e)
{
    int i;
    HRESULT hr;

    if (gsys_ff_disabled) {
        return false;
    }
    if (e == NULL || e->effects == NULL) {
        return false;
    }
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->Stop(e->effects[i]);
        if (hr < 0) {
            return false;
        }
    }
    return true;
}

/* True when any effect of a slot reports that it is playing. */
bool __cdecl pc_cifr_IsEffectPlaying(cifr_effect *e)
{
    int i;
    HRESULT hr;
    DWORD status;

    if (gsys_ff_disabled) {
        return false;
    }
    if (pc_cifr_device2 == NULL || e->effects == NULL) {
        return false;
    }
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->GetEffectStatus(e->effects[i], &status);
        if (hr < 0) {
            return false;
        }
        if (status & DIEGES_PLAYING) {
            return true;
        }
    }
    return false;
}

/* The slot's direction in whole degrees; -1 without force feedback or effects. */
int __cdecl pc_cifr_GetDirection(cifr_effect *e)
{
    if (gsys_ff_disabled) {
        return -1;
    }
    if (e->effects == NULL) {
        return -1;
    }
    return e->eff.rglDirection[0] / 100;
}

/* Sets the slot's direction, 0 to 360 degrees, on all its effects, and starts them when start.
   Returns 1 when set, 2 when it already was that direction, 0 on failure. */
int __cdecl pc_cifr_SetDirection(cifr_effect *e, int direction, bool start)
{
    int i;
    HRESULT hr;
    DWORD flags;

    if (gsys_ff_disabled) {
        return 0;
    }
    if (e->effects == NULL) {
        return 0;
    }
    if (direction < 0 || direction > 360) {
        return 0;
    }
    if (pc_cifr_GetDirection(e) == direction) {
        return 2;
    }
    if (start) {
        flags = DIEP_START;
    } else {
        flags = DIEP_NORESTART;
    }
    e->eff.rglDirection[0] = direction * 100;
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->SetParameters(e->effects[i], (LPCDIEFFECT)&e->eff, flags | DIEP_DIRECTION);
        if (hr < 0) {
            return 0;
        }
    }
    return 1;
}

/* The slot's gain as a percentage; -1 without force feedback or effects. */
int __cdecl pc_cifr_GetGain(cifr_effect *e)
{
    if (gsys_ff_disabled) {
        return -1;
    }
    if (e->effects == NULL) {
        return -1;
    }
    return e->eff.dwGain / 100;
}

/* Sets the slot's gain, 0 to 100 percent, on all its effects, and starts them when start.
   Returns 1 when set, 2 when it already was that gain, 0 on failure. */
int __cdecl pc_cifr_SetGain(cifr_effect *e, int gain, bool start)
{
    int i;
    HRESULT hr;
    DWORD flags;

    if (gsys_ff_disabled) {
        return 0;
    }
    if (e->effects == NULL) {
        return 0;
    }
    if (gain < 0 || gain > 100) {
        return 0;
    }
    if (pc_cifr_GetGain(e) == gain) {
        return 2;
    }
    if (start) {
        flags = DIEP_START;
    } else {
        flags = DIEP_NORESTART;
    }
    e->eff.dwGain = gain * 100;
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->SetParameters(e->effects[i], (LPCDIEFFECT)&e->eff, flags | DIEP_GAIN);
        if (hr < 0) {
            return 0;
        }
    }
    return 1;
}

/* The slot's duration in milliseconds (DirectInput's unit is the microsecond); -1 without force
   feedback or effects. */
int __cdecl pc_cifr_GetDuration(cifr_effect *e)
{
    if (gsys_ff_disabled) {
        return -1;
    }
    if (e->effects == NULL) {
        return -1;
    }
    return e->eff.dwDuration / 1000;
}

/* Sets the slot's duration, in milliseconds, on all its effects, and starts them when start.
   Returns 1 when set, 2 when it already was that duration, 0 on failure. */
int __cdecl pc_cifr_SetDuration(cifr_effect *e, int duration, bool start)
{
    int i;
    HRESULT hr;
    DWORD flags;

    if (gsys_ff_disabled) {
        return 0;
    }
    if (e->effects == NULL) {
        return 0;
    }
    if (pc_cifr_GetDuration(e) == duration) {
        return 2;
    }
    if (start) {
        flags = DIEP_START;
    } else {
        flags = DIEP_NORESTART;
    }
    e->eff.dwDuration = duration * 1000;
    for (i = 0; i < e->num_effects; i++) {
        hr = e->effects[i]->lpVtbl->SetParameters(e->effects[i], (LPCDIEFFECT)&e->eff, flags | DIEP_DURATION);
        if (hr < 0) {
            return 0;
        }
    }
    return 1;
}

/* The slot's type-specific parameter buffer; NULL without force feedback or effects. */
void * __cdecl pc_cifr_GetTypeParams(cifr_effect *e)
{
    if (gsys_ff_disabled) {
        return NULL;
    }
    if (e->effects == NULL) {
        return NULL;
    }
    return e->type_params;
}

/* Replaces the slot's type-specific parameters with a copy of src and applies them to its first
   effect, starting it when start. */
bool __cdecl pc_cifr_SetTypeParams(cifr_effect *e, uint dwSize, void *src, bool start)
{
    HRESULT hr;
    DWORD flags;

    if (gsys_ff_disabled) {
        return false;
    }
    if (e->effects == NULL) {
        return false;
    }
    if (start) {
        flags = DIEP_START;
    } else {
        flags = DIEP_NORESTART;
    }
    gsys_free(e->type_params);
    if (!(dwSize > 0)) {
        _assert("dwSize > 0", "D:\\Scoundrel\\Code\\RoguePC\\src\\PC_force\\PC_cifr.c", 504);
    }
    e->type_params = gsys_malloc(dwSize, 0);
    memcpy(e->type_params, src, dwSize);
    e->eff.cbTypeSpecificParams = dwSize;
    e->eff.lpvTypeSpecificParams = e->type_params;
    /* note: only the first effect, where the other setters go through all of them */
    hr = e->effects[0]->lpVtbl->SetParameters(e->effects[0], (LPCDIEFFECT)&e->eff, flags | DIEP_TYPESPECIFICPARAMS);
    if (hr < 0) {
        return false;
    }
    return true;
}

/* Writes the GUID of the slot's first effect to *guid; false without one or when the call fails. */
bool __cdecl pc_cifr_GetEffectGuid(cifr_effect *e, GUID *guid)
{
    HRESULT hr;

    if (gsys_ff_disabled) {
        return false;
    }
    if (e->effects == NULL) {
        return false;
    }
    hr = e->effects[0]->lpVtbl->GetEffectGuid(e->effects[0], guid);
    if (hr < 0) {
        return false;
    }
    return true;
}

/* Sets up a slot's effect description afresh (DirectX 5 size, polar, 32 axes, an envelope) and
   frees its type-specific parameter buffer. */
void __cdecl pc_cifr_ResetEffectDesc(cifr_effect *e)
{
    memset(&e->eff, 0, sizeof(e->eff));
    e->eff.dwSize = sizeof(e->eff);
    e->eff.dwFlags = DIEFF_OBJECTIDS | DIEFF_POLAR;
    e->eff.cAxes = CIFR_NUM_AXES;
    e->eff.rglDirection = e->directions;
    e->eff.rgdwAxes = e->axes;
    e->eff.lpEnvelope = &e->envelope;
    memset(&e->envelope, 0, sizeof(e->envelope));
    e->envelope.dwSize = sizeof(e->envelope);
    if (e->type_params != NULL) {
        gsys_free(e->type_params);
        e->type_params = NULL;
    }
}
