#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* gsys_input: GSYS's input, over DirectInput: the keyboard, the mouse, up to four joysticks and their force
   feedback. The game registers a state buffer for each kind of device at its start, and each gsys_ReadInput,
   which the loops of the game, the menus and the cut scenes call in each round, fills them. The keyboard's
   buffer also gets the key presses and releases since the last read, which the main window's procedure
   queues here with their virtual key codes. Force feedback is one sine effect a joystick, played for a given
   time and named by a handle that the module craft keeps for each player. */

/* DirectInput's own constants (dinput.h) */
#ifndef DIDC_FORCEFEEDBACK
#define DIDC_FORCEFEEDBACK 0x100
#endif
#ifndef DIEFF_OBJECTOFFSETS
#define DIEFF_OBJECTOFFSETS 0x2
#endif
#ifndef DIEFF_POLAR
#define DIEFF_POLAR 0x20
#endif
#ifndef DIEB_NOTRIGGER
#define DIEB_NOTRIGGER 0xffffffff
#endif
#ifndef DIEP_DURATION
#define DIEP_DURATION 0x1
#endif
#ifndef DIEP_START
#define DIEP_START 0x20000000
#endif
#ifndef DIEGES_PLAYING
#define DIEGES_PLAYING 0x1
#endif
#ifndef DIEFT_CONSTANTFORCE
#define DIEFT_CONSTANTFORCE 0x1
#endif
#ifndef DIEFT_RAMPFORCE
#define DIEFT_RAMPFORCE 0x2
#endif
#ifndef DIEFT_PERIODIC
#define DIEFT_PERIODIC 0x3
#endif
#ifndef DIEFT_CONDITION
#define DIEFT_CONDITION 0x4
#endif
#ifndef DIEFT_CUSTOMFORCE
#define DIEFT_CUSTOMFORCE 0x5
#endif
#ifndef DIEFT_HARDWARE
#define DIEFT_HARDWARE 0xff
#endif
#ifndef DIEFT_FFATTACK
#define DIEFT_FFATTACK 0x200
#endif
#ifndef DIEFT_FFFADE
#define DIEFT_FFFADE 0x400
#endif
#ifndef DIEFT_SATURATION
#define DIEFT_SATURATION 0x800
#endif
#ifndef DIEFT_POSNEGCOEFFICIENTS
#define DIEFT_POSNEGCOEFFICIENTS 0x1000
#endif
#ifndef DIEFT_POSNEGSATURATION
#define DIEFT_POSNEGSATURATION 0x2000
#endif
#ifndef DIEFT_DEADBAND
#define DIEFT_DEADBAND 0x4000
#endif
#ifndef DISCL_EXCLUSIVE
#define DISCL_EXCLUSIVE 0x1
#endif
#ifndef DISCL_NONEXCLUSIVE
#define DISCL_NONEXCLUSIVE 0x2
#endif
#ifndef DISCL_FOREGROUND
#define DISCL_FOREGROUND 0x4
#endif
#ifndef DISCL_BACKGROUND
#define DISCL_BACKGROUND 0x8
#endif
#ifndef DIPH_DEVICE
#define DIPH_DEVICE 0
#endif
#ifndef DIPH_BYOFFSET
#define DIPH_BYOFFSET 1
#endif
#ifndef DIPROP_RANGE
#define DIPROP_RANGE ((GUID *)4)
#endif
#ifndef DIPROP_DEADZONE
#define DIPROP_DEADZONE ((GUID *)5)
#endif
#ifndef DIPROP_AUTOCENTER
#define DIPROP_AUTOCENTER ((GUID *)9)
#endif
#ifndef DIJOFS_X
#define DIJOFS_X 0x0
#endif
#ifndef DIJOFS_Y
#define DIJOFS_Y 0x4
#endif
#ifndef DIJOFS_Z
#define DIJOFS_Z 0x8
#endif
#ifndef DIJOFS_RX
#define DIJOFS_RX 0xc
#endif
#ifndef DIJOFS_RY
#define DIJOFS_RY 0x10
#endif
#ifndef DIJOFS_RZ
#define DIJOFS_RZ 0x14
#endif
#ifndef DIDEVTYPE_JOYSTICK
#define DIDEVTYPE_JOYSTICK 4
#endif
#ifndef DIEDFL_ATTACHEDONLY
#define DIEDFL_ATTACHEDONLY 0x1
#endif
#ifndef DIENUM_CONTINUE
#define DIENUM_CONTINUE 1
#endif
#ifndef DIDEVTYPEJOYSTICK_UNKNOWN
#define DIDEVTYPEJOYSTICK_UNKNOWN 1
#endif
#ifndef DIDEVTYPEJOYSTICK_TRADITIONAL
#define DIDEVTYPEJOYSTICK_TRADITIONAL 2
#endif
#ifndef DIDEVTYPEJOYSTICK_FLIGHTSTICK
#define DIDEVTYPEJOYSTICK_FLIGHTSTICK 3
#endif
#ifndef DIDEVTYPEJOYSTICK_GAMEPAD
#define DIDEVTYPEJOYSTICK_GAMEPAD 4
#endif
#ifndef DIDEVTYPEJOYSTICK_RUDDER
#define DIDEVTYPEJOYSTICK_RUDDER 5
#endif
#ifndef DIDEVTYPEJOYSTICK_WHEEL
#define DIDEVTYPEJOYSTICK_WHEEL 6
#endif
#ifndef DIDEVTYPEJOYSTICK_HEADTRACKER
#define DIDEVTYPEJOYSTICK_HEADTRACKER 7
#endif
#ifndef DIDEVTYPEMOUSE_UNKNOWN
#define DIDEVTYPEMOUSE_UNKNOWN 1
#endif
#ifndef DIDEVTYPEMOUSE_TRADITIONAL
#define DIDEVTYPEMOUSE_TRADITIONAL 2
#endif
#ifndef DIDEVTYPEMOUSE_FINGERSTICK
#define DIDEVTYPEMOUSE_FINGERSTICK 3
#endif
#ifndef DIDEVTYPEMOUSE_TOUCHPAD
#define DIDEVTYPEMOUSE_TOUCHPAD 4
#endif
#ifndef DIDEVTYPEMOUSE_TRACKBALL
#define DIDEVTYPEMOUSE_TRACKBALL 5
#endif
#ifndef DIDEVTYPEKEYBOARD_UNKNOWN
#define DIDEVTYPEKEYBOARD_UNKNOWN 0
#endif
#ifndef DIDEVTYPEKEYBOARD_PCXT
#define DIDEVTYPEKEYBOARD_PCXT 1
#endif
#ifndef DIDEVTYPEKEYBOARD_OLIVETTI
#define DIDEVTYPEKEYBOARD_OLIVETTI 2
#endif
#ifndef DIDEVTYPEKEYBOARD_PCAT
#define DIDEVTYPEKEYBOARD_PCAT 3
#endif
#ifndef DIDEVTYPEKEYBOARD_PCENH
#define DIDEVTYPEKEYBOARD_PCENH 4
#endif
#ifndef DIDEVTYPEKEYBOARD_NOKIA1050
#define DIDEVTYPEKEYBOARD_NOKIA1050 5
#endif
#ifndef DIDEVTYPEKEYBOARD_NOKIA9140
#define DIDEVTYPEKEYBOARD_NOKIA9140 6
#endif
#ifndef DIDEVTYPEKEYBOARD_NEC98
#define DIDEVTYPEKEYBOARD_NEC98 7
#endif
#ifndef DIDEVTYPEKEYBOARD_NEC98LAPTOP
#define DIDEVTYPEKEYBOARD_NEC98LAPTOP 8
#endif
#ifndef DIDEVTYPEKEYBOARD_NEC98106
#define DIDEVTYPEKEYBOARD_NEC98106 9
#endif
#ifndef DIDEVTYPEKEYBOARD_JAPAN106
#define DIDEVTYPEKEYBOARD_JAPAN106 10
#endif
#ifndef DIDEVTYPEKEYBOARD_JAPANAX
#define DIDEVTYPEKEYBOARD_JAPANAX 11
#endif
#ifndef DIDEVTYPEKEYBOARD_J3100
#define DIDEVTYPEKEYBOARD_J3100 12
#endif

/* the axes a joystick has: gsys_joystick.axes and gsys_joystate.axes */
#ifndef JOYSTICK_HAS_X
#define JOYSTICK_HAS_X 0x1
#endif
#ifndef JOYSTICK_HAS_Y
#define JOYSTICK_HAS_Y 0x2
#endif
#ifndef JOYSTICK_HAS_Z
#define JOYSTICK_HAS_Z 0x4
#endif
#ifndef JOYSTICK_HAS_RX
#define JOYSTICK_HAS_RX 0x8
#endif
#ifndef JOYSTICK_HAS_RY
#define JOYSTICK_HAS_RY 0x10
#endif
#ifndef JOYSTICK_HAS_RZ
#define JOYSTICK_HAS_RZ 0x20
#endif

/* gsys_joystate.pov of a hat that is not pushed */
#ifndef POV_CENTERED
#define POV_CENTERED 0xffff
#endif

/* the bit of gsys_keystroke.code for a key press; a release has it clear */
#ifndef KEYSTROKE_DOWN
#define KEYSTROKE_DOWN 0x200
#endif
#ifndef INPUT_BUFFER_JOYSTICKS
#define INPUT_BUFFER_JOYSTICKS 2
#endif
#ifndef INPUT_BUFFER_KEYBOARD
#define INPUT_BUFFER_KEYBOARD 3
#endif
#ifndef INPUT_BUFFER_MOUSE
#define INPUT_BUFFER_MOUSE 4
#endif

/* Finds a free force-feedback slot, gives it a new handle and returns its index, or -1. */
int __cdecl _gsys_AllocFFSlot(void)
{
    int slot;

    for (slot = 0; slot < 16; slot++) {
        if (gsys_ff_slots[slot].handle == -1) {
            gsys_ff_serial++;
            if (gsys_ff_serial == -1) {
                gsys_ff_serial = 0;
            }
            gsys_ff_slots[slot].handle = gsys_ff_serial;
            return slot;
        }
    }
    return -1;
}

/* Frees the slot with this handle and its play record. */
void __fastcall _gsys_FreeFFSlot(int handle)
{
    int slot;

    for (slot = 0; slot < 16; slot++) {
        if (gsys_ff_slots[slot].handle == handle) {
            if (gsys_ff_slots[slot].play != NULL) {
                gsys_free(gsys_ff_slots[slot].play);
            }
            gsys_ff_slots[slot].handle = -1;
        }
    }
}

/* Creates the joystick's sine effect (2 axes, magnitude 4000, period 50 ms, 20 ms) into *effect. */
bool __fastcall gsys_CreateSineEffect(LPDIRECTINPUTDEVICE2A device, LPDIRECTINPUTEFFECT *effect)
{
    DIPERIODIC periodic;
    DIEFFECT_DX5 eff;

    if (device != NULL) {
        periodic.dwMagnitude = 4000;
        periodic.lOffset = 0;
        periodic.dwPhase = 0;
        periodic.dwPeriod = 50000;
        eff.dwSize = sizeof(DIEFFECT_DX5);
        eff.dwFlags = DIEFF_POLAR | DIEFF_OBJECTOFFSETS;
        eff.dwDuration = 20000;
        eff.dwSamplePeriod = 0;
        eff.dwGain = 10000;
        eff.dwTriggerButton = DIEB_NOTRIGGER;
        eff.dwTriggerRepeatInterval = 0; /* not in the original */
        eff.cAxes = 2;
        eff.rgdwAxes = gsys_ff_axes;
        eff.rglDirection = gsys_ff_direction;
        eff.lpEnvelope = NULL;
        eff.cbTypeSpecificParams = sizeof(DIPERIODIC);
        eff.lpvTypeSpecificParams = &periodic;
        if (device->lpVtbl->CreateEffect(device, &GUID_Sine, (LPCDIEFFECT)&eff, effect, NULL) == 0) {
            return true;
        }
    }
    return false;
}

/* Starts a joystick's effect for the duration in params (ms) and returns its handle, or -1. */
int __fastcall gsys_StartFFEffect(uchar joystick, craft_ff_effect *params)
{
    gsys_ffplay *play;
    int slot;
    LPDIRECTINPUTEFFECT effect;
    DIEFFECT_DX5 eff;

    if (joystick < gsys_joy_count && gsys_joysticks[joystick].ff.ok && !gsys_ff_disabled) {
        play = gsys_malloc(sizeof(gsys_ffplay), 0);
        if (play != NULL) {
            /* note: play is not freed when no slot is free */
            slot = _gsys_AllocFFSlot();
            if (slot != -1) {
                gsys_ff_slots[slot].field0_0x0 = 0; /* note: never set to anything else, so the tests of it always hold */
                gsys_ff_slots[slot].play = play;
                play->params = params;
                play->device = gsys_joysticks[joystick].device2;
                play->joystick = joystick;
                eff.dwSize = sizeof(DIEFFECT_DX5);
                eff.dwFlags = DIEFF_POLAR | DIEFF_OBJECTOFFSETS;
                eff.dwDuration = play->params->duration * 1000;
                effect = gsys_joysticks[joystick].ff.effect;
                if (effect->lpVtbl->SetParameters(effect, (LPCDIEFFECT)&eff, DIEP_START | DIEP_DURATION) == 0) {
                    return gsys_ff_slots[slot].handle;
                }
                _gsys_FreeFFSlot(gsys_ff_slots[slot].handle);
            }
        }
    }
    return -1;
}

/* Stops the effect with this handle if it is playing and frees its slot; false if there is none
   or force feedback is disabled. */
bool __fastcall gsys_StopFFEffect(int handle)
{
    int slot;
    gsys_ffplay *play;
    LPDIRECTINPUTEFFECT effect;
    DWORD status;

    if (handle != -1 && !gsys_ff_disabled) {
        for (slot = 0; slot < 16; slot++) {
            if (gsys_ff_slots[slot].handle == handle) {
                play = gsys_ff_slots[slot].play;
                effect = gsys_joysticks[play->joystick].ff.effect;
                if (effect->lpVtbl->GetEffectStatus(effect, &status) == 0 && (status & DIEGES_PLAYING)) {
                    effect = gsys_joysticks[play->joystick].ff.effect;
                    effect->lpVtbl->Stop(effect);
                }
                _gsys_FreeFFSlot(handle);
                return true;
            }
        }
    }
    return false;
}

/* True when a slot has this handle and force feedback is enabled. */
bool __fastcall gsys_IsFFEffectActive(int handle)
{
    int slot;

    if (!gsys_ff_disabled) {
        for (slot = 0; slot < 16; slot++) {
            if (gsys_ff_slots[slot].handle == handle) {
                return true;
            }
        }
    }
    return false;
}

/* Stops every playing effect and frees all slots, unless force feedback is disabled. */
void __cdecl gsys_StopAllFFEffects(void)
{
    int slot;
    gsys_ffplay *play;
    LPDIRECTINPUTEFFECT effect;
    DWORD status;

    if (!gsys_ff_disabled) {
        for (slot = 0; slot < 16; slot++) {
            if (gsys_ff_slots[slot].handle != -1 && gsys_ff_slots[slot].field0_0x0 == 0) {
                play = gsys_ff_slots[slot].play;
                effect = gsys_joysticks[play->joystick].ff.effect;
                if (effect->lpVtbl->GetEffectStatus(effect, &status) == 0 && (status & DIEGES_PLAYING)) {
                    effect = gsys_joysticks[play->joystick].ff.effect;
                    effect->lpVtbl->Stop(effect);
                }
                _gsys_FreeFFSlot(gsys_ff_slots[slot].handle);
            }
        }
    }
}

/* Marks all entries of a second table free and clears its counter; nothing reads either. */
void __cdecl _gsys_InitFFTable(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        gsys_ff_table[i].handle = -1;
    }
    gsys_ff_table_serial = 0;
}

/* Frees the slots of the effects that have stopped playing. */
void __cdecl gsys_UpdateFFEffects(void)
{
    int slot;
    LPDIRECTINPUTEFFECT effect;
    DWORD status;

    for (slot = 0; slot < 16; slot++) {
        if (gsys_ff_slots[slot].handle != -1 && gsys_ff_slots[slot].field0_0x0 == 0) {
            effect = gsys_joysticks[gsys_ff_slots[slot].play->joystick].ff.effect;
            if (effect->lpVtbl->GetEffectStatus(effect, &status) == 0 && !(status & DIEGES_PLAYING)) {
                _gsys_FreeFFSlot(gsys_ff_slots[slot].handle);
            }
        }
    }
}

/* Records one supported effect (type, flags, GUID, name) in the joystick's force-feedback block. */
BOOL __stdcall gsys_EnumFFEffectsCallback(LPCDIEFFECTINFOA pdei, LPVOID pvRef)
{
    gsys_joyff *ff;
    int effect_type;

    ff = gsys_ff_enum_target;
    /* note: only the type is guarded by the table's size; the rest is written past it */
    if (ff->count < 64) {
        effect_type = (char)pdei->dwEffType;
        switch (effect_type) {
        case DIEFT_CONSTANTFORCE:
            ff->effects[ff->count].type = 1;
            break;
        case DIEFT_CONDITION:
            ff->effects[ff->count].type = 2;
            break;
        case DIEFT_CUSTOMFORCE:
            ff->effects[ff->count].type = 3;
            break;
        case DIEFT_HARDWARE: /* note: never taken, the type is sign-extended and 0xff is -1 */
            ff->effects[ff->count].type = 4;
            break;
        case DIEFT_PERIODIC:
            ff->effects[ff->count].type = 5;
            break;
        case DIEFT_RAMPFORCE:
            ff->effects[ff->count].type = 6;
            break;
        default:
            ff->effects[ff->count].type = 7;
            break;
        }
    }
    ff->effects[ff->count].guid = pdei->guid;
    /* note: the flags are only ever set, never cleared first */
    if (pdei->dwEffType & DIEFT_DEADBAND) {
        ff->effects[ff->count].flags |= 0x1;
    }
    if (pdei->dwEffType & DIEFT_FFATTACK) {
        ff->effects[ff->count].flags |= 0x2;
    }
    if (pdei->dwEffType & DIEFT_FFFADE) {
        ff->effects[ff->count].flags |= 0x4;
    }
    if (pdei->dwEffType & DIEFT_POSNEGCOEFFICIENTS) {
        ff->effects[ff->count].flags |= 0x8;
    }
    if (pdei->dwEffType & DIEFT_POSNEGSATURATION) {
        ff->effects[ff->count].flags |= 0x10;
    }
    if (pdei->dwEffType & DIEFT_SATURATION) {
        ff->effects[ff->count].flags |= 0x20;
    }
    strcpy(ff->effects[ff->count].name, pdei->tszName);
    ff->count++;
    return DIENUM_CONTINUE;
}

/* Enumerates a joystick's effects and creates its sine effect, unless the configuration disables
   force feedback. */
void __fastcall gsys_InitJoystickFF(LPDIRECTINPUTDEVICE2A device, gsys_joyff *ff)
{
    ff->count = 0;
    ff->ok = false;
    if (!(boot_app_config->hal.flags2 & 1)) {
        gsys_ff_enum_target = ff;
        /* note: device is NULL here for a joystick without IDirectInputDevice2 */
        if (device->lpVtbl->EnumEffects(device, gsys_EnumFFEffectsCallback, device, 0) == 0 && ff->count > 0) {
            log_Print("Initializing force feedback...");
            gsys_ff_disabled = false;
            ff->ok = gsys_CreateSineEffect(device, &ff->effect);
        }
    }
}

/* Releases a joystick's effect if one was created. */
void __fastcall gsys_ExitJoystickFF(LPDIRECTINPUTDEVICE2A device, gsys_joyff *ff)
{
    if (ff->ok) {
        ff->effect->lpVtbl->Release(ff->effect);
    }
}

/* Resets the force-feedback slots and the handle counter. */
void __cdecl gsys_InitForceFeedback(void)
{
    int slot;

    gsys_ff_serial = 0;
    for (slot = 0; slot < 16; slot++) {
        gsys_ff_slots[slot].handle = -1;
    }
    _gsys_InitFFTable();
}

/* Stops all playing effects at input shutdown. */
void __cdecl gsys_ExitForceFeedback(void)
{
    int slot;

    for (slot = 0; slot < 16; slot++) {
        if (gsys_ff_slots[slot].handle != -1 && gsys_ff_slots[slot].field0_0x0 == 0) {
            gsys_StopFFEffect(gsys_ff_slots[slot].handle);
        }
    }
}

/* Creates and configures one joystick (data format, cooperative level, axis ranges and dead zones,
   autocenter, force feedback) and adds it to the joystick table, up to 4. */
BOOL __stdcall gsys_EnumJoysticksCallback(LPCDIDEVICEINSTANCEA lpddi, LPVOID pvRef)
{
    LPDIRECTINPUTDEVICEA device;
    LPDIRECTINPUTDEVICE2A device2;
    LPDIRECTINPUTDEVICE2A coop_device;
    DIPROPDWORD prop_dword;
    DIPROPRANGE prop_range;
    ushort axes;

    if (gsys_joy_count >= 4) {
        return DIENUM_CONTINUE;
    }
    if (gsys_dinput->lpVtbl->CreateDevice(gsys_dinput, &lpddi->guidInstance, &device, NULL) != 0) {
        return DIENUM_CONTINUE;
    }
    if (device->lpVtbl->QueryInterface(device, &IID_IDirectInputDevice2A, (LPVOID *)&device2) != 0) {
        device2 = NULL;
    }
    if (device->lpVtbl->SetDataFormat(device, &c_dfDIJoystick) != 0) {
        goto fail;
    }
    coop_device = device2;
    if (coop_device == NULL) {
        coop_device = (LPDIRECTINPUTDEVICE2A)device;
    }
    if (coop_device->lpVtbl->SetCooperativeLevel(coop_device, boot_hWnd, DISCL_BACKGROUND | DISCL_EXCLUSIVE) != 0) {
        goto fail;
    }
    gsys_joysticks[gsys_joy_count].info.dwSize = sizeof(DIDEVICEINSTANCE_DX3A);
    if (device->lpVtbl->GetDeviceInfo(device, (LPDIDEVICEINSTANCEA)&gsys_joysticks[gsys_joy_count].info) < 0) {
        goto fail;
    }
    gsys_joysticks[gsys_joy_count].caps.dwSize = sizeof(DIDEVCAPS);
    if (device->lpVtbl->GetCapabilities(device, &gsys_joysticks[gsys_joy_count].caps) < 0) {
        goto fail;
    }

    /* the X and Y axes, which every joystick has to have */
    prop_range.diph.dwSize = sizeof(DIPROPRANGE);
    prop_range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    prop_range.diph.dwObj = DIJOFS_X;
    prop_range.diph.dwHow = DIPH_BYOFFSET;
    prop_range.lMin = -1024;
    prop_range.lMax = 1024;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) != 0) {
        goto fail;
    }
    prop_range.diph.dwObj = DIJOFS_Y;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) != 0) {
        goto fail;
    }
    prop_dword.diph.dwSize = sizeof(DIPROPDWORD);
    prop_dword.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    prop_dword.diph.dwObj = DIJOFS_X;
    prop_dword.diph.dwHow = DIPH_BYOFFSET;
    prop_dword.dwData = 512;
    if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) != 0) {
        goto fail;
    }
    prop_dword.diph.dwObj = DIJOFS_Y;
    if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) != 0) {
        goto fail;
    }
    axes = JOYSTICK_HAS_X | JOYSTICK_HAS_Y;

    /* the axes a joystick may have */
    prop_range.diph.dwObj = DIJOFS_Z;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) == 0) {
        prop_dword.diph.dwObj = DIJOFS_Z;
        if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) == 0) {
            axes |= JOYSTICK_HAS_Z;
        }
    }
    prop_range.diph.dwObj = DIJOFS_RX;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) == 0) {
        prop_dword.diph.dwObj = DIJOFS_RX;
        if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) == 0) {
            axes |= JOYSTICK_HAS_RX;
        }
    }
    prop_range.diph.dwObj = DIJOFS_RY;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) == 0) {
        prop_dword.diph.dwObj = DIJOFS_RY;
        if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) == 0) {
            axes |= JOYSTICK_HAS_RY;
        }
    }
    prop_range.diph.dwObj = DIJOFS_RZ;
    if (device->lpVtbl->SetProperty(device, DIPROP_RANGE, &prop_range.diph) == 0) {
        prop_dword.diph.dwObj = DIJOFS_RZ;
        if (device->lpVtbl->SetProperty(device, DIPROP_DEADZONE, &prop_dword.diph) == 0) {
            axes |= JOYSTICK_HAS_RZ;
        }
    }

    prop_dword.diph.dwObj = 0;
    prop_dword.diph.dwHow = DIPH_DEVICE;
    prop_dword.dwData = (boot_app_config->hal.flags2 >> 1) & 1;
    device->lpVtbl->SetProperty(device, DIPROP_AUTOCENTER, &prop_dword.diph);
    log_printf("Joystick #%d detected and initialized.\n", gsys_joy_count);
    gsys_joysticks[gsys_joy_count].device = device;
    gsys_joysticks[gsys_joy_count].device2 = device2;
    gsys_joysticks[gsys_joy_count].axes = axes;
    gsys_joysticks[gsys_joy_count].need_acquire = true;
    gsys_InitJoystickFF(device2, &gsys_joysticks[gsys_joy_count].ff);
    gsys_joy_count++;
    return DIENUM_CONTINUE;

fail:
    device->lpVtbl->Release(device);
    return DIENUM_CONTINUE;
}

/* Enumerates the attached joysticks into the joystick table. */
void __cdecl gsys_InitJoysticks(void)
{
    gsys_joy_count = 0;
    gsys_joy_state = NULL;
    gsys_dinput->lpVtbl->EnumDevices(gsys_dinput, DIDEVTYPE_JOYSTICK, gsys_EnumJoysticksCallback, NULL,
                                     DIEDFL_ATTACHEDONLY);
}

/* Releases every joystick's effect and device. note: device2, another interface of the device with a
   reference of its own, is never released. */
void __cdecl gsys_ExitJoysticks(void)
{
    int index;

    for (index = 0; index < gsys_joy_count; index++) {
        gsys_ExitJoystickFF(gsys_joysticks[index].device2, &gsys_joysticks[index].ff);
        gsys_joysticks[index].device->lpVtbl->Release(gsys_joysticks[index].device);
    }
}

/* Polls every joystick and copies its axes, POVs and buttons into the registered buffer; false if
   no buffer is registered. */
bool __cdecl gsys_ReadJoysticks(void)
{
    int index;
    int pov;
    int button;
    DIJOYSTATE state;

    if (gsys_joy_state == NULL) {
        return false;
    }
    for (index = 0; index < 4; index++) {
        gsys_joy_state[index].valid = false;
    }
    for (index = 0; index < gsys_joy_count; index++) {
        if (gsys_joysticks[index].need_acquire) {
            gsys_joysticks[index].need_acquire = !gsys_AcquireJoystick(index);
            if (gsys_joysticks[index].need_acquire) {
                continue;
            }
        }
        if (gsys_joysticks[index].device2 != NULL) {
            gsys_joysticks[index].device2->lpVtbl->Poll(gsys_joysticks[index].device2);
        }
        if (gsys_joysticks[index].device->lpVtbl->GetDeviceState(gsys_joysticks[index].device, sizeof(DIJOYSTATE),
                                                                 &state) == 0) {
            gsys_joy_state[index].valid = true;
            gsys_joy_state[index].x = (short)state.lX;
            gsys_joy_state[index].y = (short)state.lY;
            gsys_joy_state[index].z = (gsys_joysticks[index].axes & JOYSTICK_HAS_Z) ? (short)state.lZ : 0;
            gsys_joy_state[index].rx = (gsys_joysticks[index].axes & JOYSTICK_HAS_RX) ? (short)state.lRx : 0;
            gsys_joy_state[index].ry = (gsys_joysticks[index].axes & JOYSTICK_HAS_RY) ? (short)state.lRy : 0;
            gsys_joy_state[index].rz = (gsys_joysticks[index].axes & JOYSTICK_HAS_RZ) ? (short)state.lRz : 0;
            gsys_joy_state[index].axes = gsys_joysticks[index].axes;
            for (pov = 0; pov < 4; pov++) {
                if ((state.rgdwPOV[pov] & 0xffff) == 0xffff) {
                    gsys_joy_state[index].pov[pov] = POV_CENTERED;
                } else {
                    gsys_joy_state[index].pov[pov] = (ushort)(state.rgdwPOV[pov] / 10);
                }
            }
            gsys_joy_state[index].buttons = 0;
            for (button = 0; button < 32; button++) {
                if (state.rgbButtons[button] & 0x80) {
                    gsys_joy_state[index].buttons |= 1 << button;
                }
            }
        } else {
            gsys_joysticks[index].need_acquire = !gsys_AcquireJoystick(index);
        }
    }
    return true;
}

/* Acquires a joystick's device; true on success. */
bool __fastcall gsys_AcquireJoystick(int index)
{
    return gsys_joysticks[index].device->lpVtbl->Acquire(gsys_joysticks[index].device) == 0;
}

/* Fills 4 joystick descriptions (type, axes, buttons, POVs, force feedback, product name); the
   unused ones get present = 0. */
void __fastcall gsys_GetJoystickInfo(gsys_joyinfo *info)
{
    uchar index;

    for (index = 0; index < gsys_joy_count; index++) {
        switch ((char)(gsys_joysticks[index].info.dwDevType >> 8)) {
        case DIDEVTYPEJOYSTICK_TRADITIONAL:
            info->type = 0;
            break;
        case DIDEVTYPEJOYSTICK_FLIGHTSTICK:
            info->type = 1;
            break;
        case DIDEVTYPEJOYSTICK_GAMEPAD:
            info->type = 2;
            break;
        case DIDEVTYPEJOYSTICK_RUDDER:
            info->type = 3;
            break;
        case DIDEVTYPEJOYSTICK_WHEEL:
            info->type = 4;
            break;
        case DIDEVTYPEJOYSTICK_HEADTRACKER:
            info->type = 5;
            break;
        case DIDEVTYPEJOYSTICK_UNKNOWN:
            info->type = 0xff;
            break;
        }
        strncpy(info->name, gsys_joysticks[index].info.tszProductName, 255);
        info->name[255] = '\0';
        info->axes = gsys_joysticks[index].axes;
        info->buttons = (uchar)gsys_joysticks[index].caps.dwButtons;
        info->povs = (uchar)gsys_joysticks[index].caps.dwPOVs;
        if (info->povs > 4) {
            info->povs = 4;
        }
        info->ff = (gsys_joysticks[index].caps.dwFlags & DIDC_FORCEFEEDBACK) != 0;
        info->present = true;
        info++;
    }
    for (; index < 4; index++) {
        info->present = false;
        info++;
    }
}

/* Creates and sets up the system mouse. */
void __cdecl gsys_InitMouse(void)
{
    gsys_mouse_present = false;
    gsys_mouse_state = NULL;
    if (gsys_dinput->lpVtbl->CreateDevice(gsys_dinput, &GUID_SysMouse, &gsys_mouse_device, NULL) < 0) {
        return;
    }
    if (gsys_mouse_device->lpVtbl->SetDataFormat(gsys_mouse_device, &c_dfDIMouse) < 0) {
        return;
    }
    if (gsys_mouse_device->lpVtbl->SetCooperativeLevel(gsys_mouse_device, boot_hWnd,
                                                       DISCL_FOREGROUND | DISCL_NONEXCLUSIVE) < 0) {
        return;
    }
    gsys_mouse_info.dwSize = sizeof(DIDEVICEINSTANCE_DX3A);
    if (gsys_mouse_device->lpVtbl->GetDeviceInfo(gsys_mouse_device, (LPDIDEVICEINSTANCEA)&gsys_mouse_info) < 0) {
        return;
    }
    gsys_mouse_caps.dwSize = sizeof(DIDEVCAPS);
    if (gsys_mouse_device->lpVtbl->GetCapabilities(gsys_mouse_device, &gsys_mouse_caps) < 0) {
        return;
    }
    gsys_mouse_present = true;
    gsys_mouse_need_acquire = true;
    log_Print("Mouse detected and initialized.");
}

/* Releases the mouse device. */
void __cdecl gsys_ExitMouse(void)
{
    gsys_mouse_device->lpVtbl->Release(gsys_mouse_device);
}

/* Reads the mouse's movement and buttons into the registered buffer, acquiring the device when
   needed. */
bool __cdecl gsys_ReadMouse(void)
{
    uint button;
    DIMOUSESTATE state;

    if (gsys_mouse_state == NULL) {
        return true;
    }
    gsys_mouse_state->valid = false;
    if (!gsys_mouse_present) {
        return true;
    }
    if (gsys_mouse_need_acquire) {
        gsys_mouse_need_acquire = !gsys_AcquireMouse();
        if (gsys_mouse_need_acquire) {
            return true;
        }
    }
    if (gsys_mouse_device->lpVtbl->GetDeviceState(gsys_mouse_device, sizeof(DIMOUSESTATE), &state) != 0) {
        gsys_mouse_need_acquire = !gsys_AcquireMouse();
        return true;
    }
    gsys_mouse_state->dx = state.lX;
    gsys_mouse_state->dy = state.lY;
    gsys_mouse_state->dz = state.lZ;
    gsys_mouse_state->buttons = 0;
    for (button = 0; button < 4; button++) {
        if (state.rgbButtons[button] & 0x80) {
            gsys_mouse_state->buttons |= 1 << button;
        }
    }
    gsys_mouse_state->valid = true;
    return true;
}

/* Acquires the mouse device; true on success. */
bool __cdecl gsys_AcquireMouse(void)
{
    return gsys_mouse_device->lpVtbl->Acquire(gsys_mouse_device) == 0;
}

/* Fills the mouse description: present, subtype, buttons, product name. */
void __fastcall gsys_GetMouseInfo(gsys_mouseinfo *info)
{
    if (!gsys_mouse_present) {
        info->present = 0;
        return;
    }
    switch ((gsys_mouse_info.dwDevType >> 8) & 0xff) {
    case DIDEVTYPEMOUSE_UNKNOWN:
        info->type = 0xff;
        break;
    case DIDEVTYPEMOUSE_TRADITIONAL:
        info->type = 0;
        break;
    case DIDEVTYPEMOUSE_FINGERSTICK:
        info->type = 1;
        break;
    case DIDEVTYPEMOUSE_TOUCHPAD:
        info->type = 2;
        break;
    case DIDEVTYPEMOUSE_TRACKBALL:
        info->type = 3;
        break;
    }
    strncpy(info->name, gsys_mouse_info.tszProductName, sizeof(info->name) - 1);
    info->name[sizeof(info->name) - 1] = '\0';
    info->buttons = (uchar)gsys_mouse_caps.dwButtons;
    info->present = 1;
}

/* Creates and sets up the DirectInput system keyboard and the key event queue. */
void __cdecl gsys_InitKeyboard(void)
{
    HRESULT hr;

    gsys_key_present = false;
    gsys_key_state = NULL;
    hr = gsys_dinput->lpVtbl->CreateDevice(gsys_dinput, &GUID_SysKeyboard, &gsys_key_device, NULL);
    if (hr < 0) {
        return;
    }
    hr = gsys_key_device->lpVtbl->SetDataFormat(gsys_key_device, &c_dfDIKeyboard);
    if (hr < 0) {
        return;
    }
    hr = gsys_key_device->lpVtbl->SetCooperativeLevel(gsys_key_device, boot_hWnd,
                                                      DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
    if (hr < 0) {
        return;
    }
    gsys_key_info.dwSize = sizeof(gsys_key_info);
    hr = gsys_key_device->lpVtbl->GetDeviceInfo(gsys_key_device,
                                                (LPDIDEVICEINSTANCEA)&gsys_key_info);
    if (hr < 0) {
        return;
    }
    gsys_key_present = true;
    gsys_key_need_acquire = true;
    InitializeCriticalSection(&gsys_key_lock);
    gsys_key_event_count = 0;
    gsys_key_events_on = true;
    log_Print("Keyboard detected and initialized.");
}

/* Releases the keyboard device. */
void __cdecl gsys_ExitKeyboard(void)
{
    /* note: the device is released even where gsys_InitKeyboard could not create it */
    gsys_key_device->lpVtbl->Release(gsys_key_device);
}

/* Reads the 256 key states and the queued key events into the registered keyboard buffer, acquiring
   the device when needed. */
bool __cdecl gsys_ReadKeyboard(void)
{
    uchar state[256];
    HRESULT hr;
    int i;

    if (gsys_key_state == NULL) {
        return true;
    }
    gsys_key_state->valid = 0;
    if (!gsys_key_present) {
        return true;
    }
    if (gsys_key_need_acquire) {
        gsys_key_need_acquire = !gsys_AcquireKeyboard();
        if (gsys_key_need_acquire) {
            return true;
        }
    }
    hr = gsys_key_device->lpVtbl->GetDeviceState(gsys_key_device, sizeof(state), state);
    if (hr != 0) {
        gsys_key_need_acquire = !gsys_AcquireKeyboard();
        return true;
    }
    for (i = 0; i < 256; i++) {
        gsys_key_state->keys[i] = (state[i] >> 7) & 1;
    }
    gsys_key_state->valid = 1;

    EnterCriticalSection(&gsys_key_lock);
    gsys_key_state->count = gsys_key_event_count;
    for (i = 0; i < gsys_key_event_count; i++) {
        gsys_key_state->strokes[i].vkey = gsys_key_events[i].vkey;
        gsys_key_state->strokes[i].code =
            (gsys_key_events[i].down ? KEYSTROKE_DOWN : 0) | gsys_key_events[i].scancode;
    }
    gsys_key_event_count = 0;
    LeaveCriticalSection(&gsys_key_lock);
    return true;
}

/* Acquires the keyboard device; true on success. */
bool __cdecl gsys_AcquireKeyboard(void)
{
    return gsys_key_device->lpVtbl->Acquire(gsys_key_device) == 0;
}

/* Appends a key press or release from the window procedure to the key event queue (up to 64). */
void __fastcall gsys_QueueKeyEvent(WPARAM vkey, ushort scancode, bool down)
{
    if (gsys_key_events_on) {
        EnterCriticalSection(&gsys_key_lock);
        if (gsys_key_event_count < 64) {
            gsys_keyevent *event = &gsys_key_events[gsys_key_event_count];

            event->vkey = vkey;
            event->scancode = scancode;
            event->down = down;
            gsys_key_event_count++;
        }
        LeaveCriticalSection(&gsys_key_lock);
    }
}

/* Fills the keyboard description: present, subtype, product name. */
void __fastcall gsys_GetKeyboardInfo(gsys_keyinfo *info)
{
    if (!gsys_key_present) {
        info->present = 0;
        return;
    }
    switch ((gsys_key_info.dwDevType >> 8) & 0xff) {
    case DIDEVTYPEKEYBOARD_UNKNOWN:
        info->type = 0xff;
        break;
    case DIDEVTYPEKEYBOARD_PCXT:
        info->type = 0;
        break;
    case DIDEVTYPEKEYBOARD_OLIVETTI:
        info->type = 1;
        break;
    case DIDEVTYPEKEYBOARD_PCAT:
        info->type = 2;
        break;
    case DIDEVTYPEKEYBOARD_PCENH:
        info->type = 3;
        break;
    case DIDEVTYPEKEYBOARD_NOKIA1050:
        info->type = 4;
        break;
    case DIDEVTYPEKEYBOARD_NOKIA9140:
        info->type = 5;
        break;
    case DIDEVTYPEKEYBOARD_NEC98:
        info->type = 6;
        break;
    case DIDEVTYPEKEYBOARD_NEC98LAPTOP:
        info->type = 7;
        break;
    case DIDEVTYPEKEYBOARD_NEC98106:
        info->type = 8;
        break;
    case DIDEVTYPEKEYBOARD_JAPAN106:
        info->type = 9;
        break;
    case DIDEVTYPEKEYBOARD_JAPANAX:
        info->type = 10;
        break;
    case DIDEVTYPEKEYBOARD_J3100:
        info->type = 11;
        break;
    }
    strncpy(info->name, gsys_key_info.tszProductName, sizeof(info->name) - 1);
    info->name[sizeof(info->name) - 1] = '\0';
    info->present = 1;
}

/* Creates DirectInput (version 5, or 3 on NT) and initialises force feedback, keyboard, joysticks
   and mouse. */
bool __cdecl gsys_InitInputManager(void)
{
    HRESULT hr;

    gsys_dinput_version = boot_win_version != 2 ? 0x500 : 0x300;
    hr = DirectInputCreateA(boot_hInstance, gsys_dinput_version, &gsys_dinput, NULL);
    if (hr < 0) {
        log_Print("*** Failed to initialize DirectInput.");
        gsys_joy_count = 0;
        gsys_key_present = false;
        return false;
    }
    gsys_InitForceFeedback();
    gsys_InitKeyboard();
    gsys_InitJoysticks();
    gsys_InitMouse();
    return true;
}

/* Stops force feedback and releases the input devices and DirectInput (skipped on NT). */
void __cdecl gsys_ExitInputManager(void)
{
    if (boot_win_version != 2) {
        gsys_ExitForceFeedback();
        gsys_ExitMouse();
        gsys_ExitJoysticks();
        gsys_ExitKeyboard();
        gsys_dinput->lpVtbl->Release(gsys_dinput);
    }
}

/* Registers the caller's state buffer for an input device type: 2 joysticks (returns whether any
   exist), 3 keyboard, 4 mouse; type 1 only clears a 24-byte buffer and returns false. */
bool __fastcall gsys_SetInputBuffer(uchar device, void *buffer)
{
    uchar *bytes;
    int i;

    switch (device) {
    case 1:
        /* four entries of 6 bytes; no caller passes this type */
        bytes = buffer;
        memset(bytes, 0, 4 * 6);
        for (i = 0; i < 4; i++) {
            bytes[i * 6 + 4] = 0;
        }
        break;
    case INPUT_BUFFER_JOYSTICKS:
        gsys_joy_state = buffer;
        for (i = 0; i < 4; i++) {
            gsys_joy_state[i].valid = 0;
        }
        return gsys_joy_count != 0;
    case INPUT_BUFFER_KEYBOARD:
        gsys_key_state = buffer;
        gsys_key_state->valid = 0;
        return true;
    case INPUT_BUFFER_MOUSE:
        gsys_mouse_state = buffer;
        gsys_mouse_state->valid = 0;
        return true;
    }
    return false;
}

/* Updates the force-feedback slots, then reads the joysticks, the keyboard and the mouse into their
   registered buffers; stops at the first reader that returns false. */
bool __cdecl gsys_ReadInput(void)
{
    gsys_UpdateFFEffects();
    return gsys_ReadJoysticks() && gsys_ReadKeyboard() && gsys_ReadMouse();
}

/* Fills the descriptions of the mouse, the 4 joysticks and the keyboard. */
bool __fastcall gsys_GetInputInfo(gsys_inputinfo *info)
{
    gsys_GetMouseInfo(&info->mouse);
    gsys_GetJoystickInfo(info->joy);
    gsys_GetKeyboardInfo(&info->key);
    return true;
}

/* Enables or disables force feedback; disabling stops all playing effects. */
bool __fastcall gsys_DisableForceFeedback(bool disable)
{
    if (!gsys_ff_disabled && disable) {
        _gsys_StopAllFFEffects();
    }
    gsys_ff_disabled = disable;
    return true;
}

/* Hands every force-feedback effect that holds a slot to gsys_StopFFEffect. */
void __cdecl _gsys_StopAllFFEffects(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (gsys_ff_slots[i].handle != -1 && gsys_ff_slots[i].field0_0x0 == 0) {
            gsys_StopFFEffect(gsys_ff_slots[i].handle);
        }
    }
}
