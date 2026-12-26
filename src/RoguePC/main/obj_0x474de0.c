#include "rs3d_decls.h"

/* obj@0x474de0: what the game sets by the speed of the machine, and the debug keys. At the program's start
   PickDetailSettings chooses, where the command line left it open, the terrain's level of detail and whether
   there are fewer effects by the processor's clock, and opkg_type by the depth of the textures. In each
   frame of a level GameLoop_Run has the terrain's two view distances grow or shrink with the frame rate, and
   has the keys looked at: F12 saves a screenshot, Ctrl+J and Ctrl+M switch the joystick and the mouse. The
   cut scenes and the menus ask for the screenshot key alone. */

/* gsys_keystate.keys is indexed by DirectInput's scan codes. */
#ifndef DIK_LCONTROL
#define DIK_LCONTROL 0x1d
#endif
#ifndef DIK_J
#define DIK_J 0x24
#endif
#ifndef DIK_M
#define DIK_M 0x32
#endif
#ifndef DIK_F12
#define DIK_F12 0x58
#endif
#ifndef DIK_RCONTROL
#define DIK_RCONTROL 0x9d
#endif

#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1 /* current_game.Volumes */
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef FX_GLOW_ERASE_LINE
#define FX_GLOW_ERASE_LINE 66 /* the briefing's sound of an erased line; here a device is switched on */
#endif
#ifndef FX_DEVICE_OFF
#define FX_DEVICE_OFF 124
#endif

/* What SetDetailLevel takes beside a level. */
#ifndef DETAIL_LEVEL_UP
#define DETAIL_LEVEL_UP (-2)
#endif
#ifndef DETAIL_LEVEL_DOWN
#define DETAIL_LEVEL_DOWN (-3)
#endif
#ifndef NUM_DETAIL_LEVELS
#define NUM_DETAIL_LEVELS 6
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3 /* 3 bytes a texel in the data, unless it has an alpha */
#endif
#ifndef TEST_TEXTURE_SIZE
#define TEST_TEXTURE_SIZE 32
#endif

/* Prints a line of debug text on the screen. */
void __cdecl DebugPrint(char *text)
{
    hal_PrintDebugText(text);
}

/* Moves the terrain's view distances a step towards what the frame rate allows, dt being the frame's
   time in seconds, and sets them: both grow above 20 frames a second, view_dist_lo to about 16
   and view_dist_hi to about 24. Below 15 view_dist_hi shrinks first, and view_dist_lo, down to about 14.8,
   once view_dist_hi is no longer above it. Returns whether this call changed one of them. */
bool __cdecl AdjustViewDists(float dt)
{
    float fps;
    float lo_limit;
    float hi_limit;
    bool slow;
    bool fast;
    float frames; /* how many thirtieths of a second dt is */

    fps = 1.0f / dt;
    frames = frame_time_Frames(dt); /* the original changes the distances by whole steps in each frame */
    /* note: nothing reads the two limits; the steps below have numbers of their own */
    lo_limit = 16.0f;
    hi_limit = 24.0f;
    slow = false;
    fast = false;
    view_dist_lo_prev = view_dist_lo;
    view_dist_hi_prev = view_dist_hi;

    slow = fps < 15.0f;
    fast = fps > 20.0f;
    if (slow) {
        lo_limit = 14.8f;
        hi_limit = 16.0f;
    } else if (fast) {
        lo_limit = 16.0f;
        hi_limit = 24.0f;
    }

    if (slow) {
        if (view_dist_hi > 16.0) {
            view_dist_hi -= 0.2f * frames;
        } else if (view_dist_hi > view_dist_lo) {
            view_dist_hi -= 0.1f * frames;
        } else {
            view_dist_hi = view_dist_lo;
            if (view_dist_lo > 14.8) {
                view_dist_lo -= 0.1f * frames;
            } else {
                view_dist_lo = 14.8f;
            }
            if (view_dist_hi < view_dist_lo) {
                view_dist_hi = view_dist_lo;
            }
        }
    } else if (fast) {
        if (view_dist_lo < 16.0) {
            view_dist_lo += 0.1f * frames;
        }
        if (view_dist_hi < view_dist_lo) {
            view_dist_hi = view_dist_lo;
        } else if (view_dist_hi < 24.0) {
            view_dist_hi += 0.1f * frames;
        }
    }

    world_SetViewDists(view_dist_lo, view_dist_hi);
    return view_dist_lo_prev != view_dist_lo || view_dist_hi_prev != view_dist_hi;
}

/* Saves a screenshot, "snap_" and a number, when F12 is down. A call that finds the key still down after
   one that saved only makes ready for the next, so a key held down saves at every other call. */
void __cdecl CheckSnapKey(void)
{
    if (snap_keys->valid == 1 && snap_keys->keys[DIK_F12] && !snap_key_down) {
        screenshot_SaveBMP("snap_");
        snap_key_down = true;
    } else {
        snap_key_down = false;
    }
}

/* Handles the debug keys of a frame: F12 saves a screenshot, Ctrl+J turns the joystick on or off and
   Ctrl+M the mouse, each with a sound and a line of debug text, which is shown only while crap_enabled
   is set. It also works out screen_aspect while aspect_dirty is set. */
void __cdecl UpdateDebugKeys(void)
{
    if (aspect_dirty) {
        screen_width = params_GetScreenWidth();
        screen_height = params_GetScreenHeight();
        screen_aspect = (float)screen_width / (float)screen_height;
        aspect_dirty = false;
    }

    if (debug_keys->valid == 1) {
        /* note: CheckSnapKey never sees the key up from here, so its snap_key_down can stay set after a
           release, and the first frame of the next press then only clears it */
        if (debug_keys->keys[DIK_F12]) {
            CheckSnapKey();
        }
        if (debug_keys->keys[DIK_LCONTROL] || debug_keys->keys[DIK_RCONTROL]) {
            if (debug_keys->keys[DIK_J]) {
                if (!debug_key_down) {
                    debug_keys->keys[DIK_J] = 0;
                    debug_keys->keys[DIK_RCONTROL] = 0;
                    debug_keys->keys[DIK_LCONTROL] = 0;
                    joystick_enabled = !joystick_enabled;
                    debug_key_down = true;
                    if (joystick_enabled) {
                        strcat(debug_key_msg, "Joystick ENABLED\n");
                        sndFXStart(FX_GLOW_ERASE_LINE, current_game.Volumes[EFFECTS_VOLUME], SND_PAN_CENTER);
                    } else {
                        strcat(debug_key_msg, "Joystick DISABLED\n");
                        sndFXStart(FX_DEVICE_OFF, current_game.Volumes[EFFECTS_VOLUME], SND_PAN_CENTER);
                    }
                }
            } else if (debug_keys->keys[DIK_M]) {
                if (!debug_key_down) {
                    debug_keys->keys[DIK_M] = 0;
                    debug_keys->keys[DIK_RCONTROL] = 0;
                    debug_keys->keys[DIK_LCONTROL] = 0;
                    mouse_enabled = !mouse_enabled;
                    debug_key_down = true;
                    if (mouse_enabled) {
                        strcat(debug_key_msg, "Mouse ENABLED\n");
                        sndFXStart(FX_GLOW_ERASE_LINE, current_game.Volumes[EFFECTS_VOLUME], SND_PAN_CENTER);
                    } else {
                        strcat(debug_key_msg, "Mouse DISABLED\n");
                        sndFXStart(FX_DEVICE_OFF, current_game.Volumes[EFFECTS_VOLUME], SND_PAN_CENTER);
                    }
                }
            } else {
                debug_key_down = false;
            }
        } else {
            debug_key_down = false;
        }
    } else {
        debug_key_down = false;
    }

    /* note: without crap_enabled nothing empties debug_key_msg, and each toggle makes it longer */
    if (debug_key_down && crap_enabled) {
        hal_PrintDebugText(debug_key_msg);
        debug_key_msg[0] = '\0';
    }
}

/* Selects the distances at which the terrain's level of detail changes: one of the presets, 0 to
   NUM_DETAIL_LEVELS - 1, the preset after or before the present one (DETAIL_LEVEL_UP,
   DETAIL_LEVEL_DOWN), or, for any other negative level, the present one again; the first and the last
   preset are where stepping ends. Returns false, and changes nothing, for a level that is too high. */
bool __cdecl SetDetailLevel(int level)
{
    if (level >= NUM_DETAIL_LEVELS) {
        return false;
    }
    if (level > -1) {
        detail_level = level;
    } else if (level == DETAIL_LEVEL_UP) {
        detail_level++;
    } else if (level == DETAIL_LEVEL_DOWN) {
        detail_level--;
    }
    detail_level = detail_level < 0 ? 0
                   : detail_level <= NUM_DETAIL_LEVELS - 1 ? detail_level
                                                           : NUM_DETAIL_LEVELS - 1;
    world_SetLodDists(detail_presets[detail_level]);
    return true;
}

/* Chooses what the command line left open: fewer effects on a processor of 210 MHz or less, unless
   all_fx_enabled is set; opkg_type 0 where textures have 24 bits or more, else 1; and the terrain's
   level of detail by the processor's clock. */
void __cdecl PickDetailSettings(void)
{
    gsys_cpuinfo cpu;

    gsys_GetCPUInfo(&cpu);
    if (!all_fx_enabled) {
        reduced_fx = cpu.mhz <= 210;
    } else {
        reduced_fx = false;
    }
    if (!opkg_type_set) {
        opkg_type = !TestTextureDepth();
    }
    if (lod_switch_level < 0) {
        if (cpu.mhz < 190) {
            SetDetailLevel(0);
        } else if (cpu.mhz < 210) {
            SetDetailLevel(1);
        } else if (cpu.mhz < 290) {
            SetDetailLevel(5);
        } else {
            SetDetailLevel(3);
        }
    }
}

/* Returns whether the driver keeps a true-color texture with 24 bits a texel or more, which it finds out
   with a material it creates and deletes again; false also when that cannot be created. */
bool __cdecl TestTextureDepth(void)
{
    hal_material_desc desc;
    hal_tex_info tex;
    hal_texform form;
    void *pixels;
    ushort mat;
    bool deep;

    /* note: of desc only the name is set, and of tex not every member */
    desc.name[0] = '\0';
    /* note: nothing here frees the block */
    pixels = gsys_malloc(TEST_TEXTURE_SIZE * TEST_TEXTURE_SIZE * 3, 0);
    tex.data[0] = pixels;
    if (pixels != NULL) {
        tex.name = "tempmat";
        tex.width = tex.height = TEST_TEXTURE_SIZE;
        tex.level = 1;
        tex.format = HAL_FORMAT_RGB32;
        mat = hal_CreateMaterial(&desc, &tex, true);
        if (mat != HAL_MATERR) {
            hal_GetTexForm(mat, &form);
            deep = form.bpp >= 24;
            hal_DeleteMaterial(mat);
            return deep;
        }
    }
    return false;
}
