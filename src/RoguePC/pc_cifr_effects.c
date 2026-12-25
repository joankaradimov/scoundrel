#include "rs3d_decls.h"

/* pc_cifr_effects: the game's force-feedback effects, by their ids: loaded when a craft is set up, from the
   same file for every craft type, played, stopped and changed by the craft and the throttle, each in the
   slot of the I-Force project that serves its id. An effect with a higher id is not pushed out of its slot
   by another with a lower one while it plays. The module also records how long a running effect holds the
   joystick's x and y axis and, as the controller module reads the joystick, keeps its position within limits
   that depend on the craft type. */

#define NUM_CRAFT_TYPES 9   /* as pc_cifr_loaded_craft: none loaded */
#define NUM_EFFECT_IDS 19
#define NUM_SLOTS 6
#define ENDLESS_MS 4294967  /* DirectInput's INFINITE, 0xffffffff microseconds, in milliseconds */

/* current_game.Flags: a recorded demo is played back in place of the player's input */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_RECORD_DEMO
/* current_game.Flags: a level starts as for a demo, but the player steers: most likely to record one;
   nothing sets it */
#define GAME_FLAG_RECORD_DEMO 0x40
#endif
/* the ids of the effects that set limits of their own for the joystick's Y axis */
#ifndef EFFECT_DECELERATION
#define EFFECT_DECELERATION 1
#endif
#ifndef EFFECT_ACCELERATION
#define EFFECT_ACCELERATION 2
#endif
/* the axes masks of pc_cifr_PlayEffect and pc_cifr_ClampAxes: the joystick axes an effect holds */
#ifndef EFFECT_AXIS_X
#define EFFECT_AXIS_X 0x1
#endif
#ifndef EFFECT_AXIS_Y
#define EFFECT_AXIS_Y 0x2
#endif

#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))
#define IN_RANGE(v, lo, hi) ((v) >= (lo) && (v) <= (hi) ? 1 : 0)

/* Makes the force-feedback bundle the one loaded for craft type craft: releases the bundle loaded
   before and clears every effect's started flag; a negative craft does only that. Returns false for a
   craft of NUM_CRAFT_TYPES or more, for which it does nothing, and when the bundle does not load; else
   true, with force feedback off too, when there is nothing to load.
   note: after a failed load pc_cifr_loaded_craft still names the craft before, whose bundle is released:
   a call for that craft then returns true and loads nothing */
bool __cdecl pc_cifr_LoadCraftEffects(int craft)
{
    char craft_letters[9] = {'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'};   /* note: never read */
    int i;
    int count;    /* of slots; negative on failure */
    char bundle_path[64];

    (void)craft_letters;
    if (pc_cifr_loaded_craft == craft)
        return true;
    if (craft >= NUM_CRAFT_TYPES)
        return false;
    if (pc_cifr_loaded_craft < NUM_CRAFT_TYPES)
        pc_cifr_ReleaseProject(&pc_cifr_project);
    for (i = 0; i < NUM_EFFECT_IDS; i++)
        pc_cifr_effect_started[i] = 0;
    if (craft < 0) {
        pc_cifr_loaded_craft = NUM_CRAFT_TYPES;
        return true;
    }

    strcpy(bundle_path, ".\\bundle.003");
    pc_cifr_ResetProject(&pc_cifr_project);
    count = pc_cifr_LoadProject(&pc_cifr_project, bundle_path, pc_cifr_name_index_last,
                                pc_cifr_effect_names);
    if (count < 0)
        return false;
    count = pc_cifr_CreateProjectEffects(&pc_cifr_project);
    if (count < 0)
        return false;
    pc_cifr_loaded_craft = (byte)craft;
    return true;
}

/* Plays effect id on the joystick with the gain, direction and duration that are not negative; one that
   is playing already is started again only by a new direction. When either started it, records how long it
   holds the axes of the mask (EFFECT_AXIS_X, EFFECT_AXIS_Y): 0.3 seconds more than its duration, at most
   2.5, and 3 for an endless one. Returns true when the effect plays, and when force feedback is off, a
   demo is played back or GAME_FLAG_RECORD_DEMO is set, where it does nothing; false when its
   slot cannot take it or it does not start. */
bool __cdecl pc_cifr_PlayEffect(uint id, int gain, int direction, int duration, byte axes)
{
    int slot;
    cifr_effect *effect;
    int result;
    int dir_changed = 0; /* 0 is not in the original */
    int effect_ms;
    float effect_time;

    slot = pc_cifr_FindEffectSlot(id);
    effect = &pc_cifr_project.effects[slot];
    if (gsys_ff_disabled || (current_game.Flags & GAME_FLAG_DEMO) || (current_game.Flags & GAME_FLAG_RECORD_DEMO))
        return true;

    result = pc_cifr_PrepareEffect(id, false);
    if (pc_cifr_effect_started[id] && !pc_cifr_IsEffectPlaying(effect)) {
        pc_cifr_StopEffect(effect);
        pc_cifr_effect_started[id] = 0;
    }
    if (!result)
        return false;

    if (gain >= 0)
        pc_cifr_SetGain(effect, gain, false);
    if (direction >= 0)
        dir_changed = pc_cifr_SetDirection(effect, direction, true);
    if (duration >= 0)
        pc_cifr_SetDuration(effect, duration, false);
    result = pc_cifr_StartEffect(effect, false);
    if (result < 0)
        return false;

    /* note: dir_changed is not set when the caller passes no direction */
    if ((result != 0 || dir_changed == 1) && axes) {
        effect_ms = pc_cifr_GetDuration(effect);
        if (effect_ms == ENDLESS_MS)
            effect_time = 3.0f;
        else if ((effect_time = effect_ms / 1000.0f + 0.3f) > 2.5)
            effect_time = 2.5f;
        if (axes & EFFECT_AXIS_X)
            axis_effect_time[0][0] = effect_time;
        if (axes & EFFECT_AXIS_Y)
            axis_effect_time[0][1] = effect_time;
        pc_cifr_ClampAxes(axes, id);
    }
    pc_cifr_effect_started[id] = 1;
    return true;
}

/* Clears effect id's started flag and stops the effect when its slot still holds it. Always returns
   true. */
bool __cdecl pc_cifr_StopEffectById(uint id)
{
    int slot;
    cifr_effect *effect;

    slot = pc_cifr_FindEffectSlot(id);
    effect = &pc_cifr_project.effects[slot];
    if (pc_cifr_effect_started[id])
        pc_cifr_effect_started[id] = 0;
    if (effect && effect->effects && pc_cifr_CompareSlotEffect(slot, id) == 0)
        pc_cifr_StopEffect(effect);
    return true;
}

/* Stops the effect that each slot of the project holds.
   note: a slot that holds none has the name_index -1 after pc_cifr_ResetProject. pc_cifr_StopEffectById
   then clears pc_cifr_effect_started[-1], the last byte of pc_cifr_axis_duration_y */
void __cdecl pc_cifr_StopAllEffects(void)
{
    int i;

    for (i = 0; i < NUM_SLOTS; i++)
        pc_cifr_StopEffectById(pc_cifr_project.effects[i].name_index);
}

/* Returns the project slot that serves effect id, the first whose name_index_last is at least id,
   or -1 when the id is past the last slot's range. */
int __cdecl pc_cifr_FindEffectSlot(uint id)
{
    int slot;

    slot = 0;
    while (slot < NUM_SLOTS && id > pc_cifr_project.effects[slot].name_index_last)
        slot++;
    if (slot >= NUM_SLOTS)
        return -1;
    return slot;
}

/* Says how the effect in slot relates to effect id: -1 no slot, 0 the same, 1 another id of the
   same name, 2 the slot is empty, 3 the slot's id is lower and 4 it is higher. */
int __cdecl pc_cifr_CompareSlotEffect(int slot, uint id)
{
    cifr_effect *effect;

    if (slot < 0)
        return -1;
    effect = &pc_cifr_project.effects[slot];
    if (effect->name_index < 0)
        return 2;
    if ((uint)effect->name_index == id)
        return 0;
    if (strcmp(effect->name, pc_cifr_effect_names[id]) == 0)
        return 1;
    if ((uint)effect->name_index < id)
        return 3;
    /* note: the original tests name_index > id here, always true, and has no return after it */
    return 4;
}

/* Makes sure the slot that serves effect id holds it, creating the effect unless the slot has one of
   the same name. Without force, a slot that still plays an effect of a higher id and another name is
   refused. Returns true when the slot is ready. */
bool __cdecl pc_cifr_PrepareEffect(uint id, bool force)
{
    int slot;
    int state;
    cifr_effect *effect;

    slot = pc_cifr_FindEffectSlot(id);
    state = pc_cifr_CompareSlotEffect(slot, id);
    if (state < 0)
        return false;
    effect = &pc_cifr_project.effects[slot];
    if (state >= 4 && !force && pc_cifr_IsEffectPlaying(effect))
        return false;

    effect->name_index = id;
    if (state > 1) {
        strcpy(effect->name, pc_cifr_effect_names[id]);
        return pc_cifr_CreateEffect(effect, pc_cifr_effect_names[id], pc_cifr_project.handle);
    }
    return true;
}

/* Sets the positive and negative coefficients of both axes of condition effect id and applies them,
   which starts the effect when it is not playing. Returns false when the effect has no slot or the
   change failed. */
bool __cdecl pc_cifr_SetConditionCoefficient(uint id, int coefficient)
{
    int slot;
    bool start;
    cifr_effect *effect;
    uint params_size;
    void *params;
    DICONDITION *conditions;    /* one per axis */
    bool ok;

    slot = pc_cifr_FindEffectSlot(id);
    start = false;
    if (slot < 0)
        return false;
    effect = &pc_cifr_project.effects[slot];
    params_size = effect->eff.cbTypeSpecificParams;
    params = gsys_malloc(params_size, 0);
    memcpy(params, effect->type_params, params_size);
    conditions = params;
    conditions[0].lPositiveCoefficient = coefficient;
    conditions[0].lNegativeCoefficient = conditions[0].lPositiveCoefficient;
    conditions[1].lPositiveCoefficient = coefficient;
    conditions[1].lNegativeCoefficient = conditions[1].lPositiveCoefficient;
    if (!pc_cifr_IsEffectPlaying(effect))
        start = true;
    ok = pc_cifr_SetTypeParams(effect, params_size, params, start);
    gsys_free(params);
    return ok;
}

/* Keeps the game from reading the joystick past where a running effect holds it: an effect id loads
   the X limits of the craft's row, EFFECT_ACCELERATION its upper Y limits too and EFFECT_DECELERATION its
   lower ones (the other side gets 1024 or -1024), the mask's axes record the effect's whole time, and the
   current joystick's x and y are clamped to one pair of limits in the first 40% of that time and to
   another in the rest. An id of -1 keeps the limits. Does nothing while force feedback is off or
   idf_enabled is not set, nor in a demo or while GAME_FLAG_RECORD_DEMO is set. */
void __cdecl pc_cifr_ClampAxes(byte axes, int id)
{
    if (gsys_ff_disabled || !idf_enabled || (current_game.Flags & GAME_FLAG_DEMO)
        || (current_game.Flags & GAME_FLAG_RECORD_DEMO))
        return;

    if (pc_cifr_loaded_craft < NUM_CRAFT_TYPES && id > -1) {
        pc_cifr_axis_clamp[0] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][0];
        pc_cifr_axis_clamp[1] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][1];
        pc_cifr_axis_clamp[2] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][2];
        pc_cifr_axis_clamp[3] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][3];
        if (id == EFFECT_ACCELERATION) {
            pc_cifr_axis_clamp[5] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][5];
            pc_cifr_axis_clamp[7] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][7];
            pc_cifr_axis_clamp[4] = pc_cifr_axis_clamp[6] = -1024.0f;
        } else if (id == EFFECT_DECELERATION) {
            pc_cifr_axis_clamp[4] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][4];
            pc_cifr_axis_clamp[6] = (float)pc_cifr_axis_limits[pc_cifr_loaded_craft][6];
            pc_cifr_axis_clamp[5] = pc_cifr_axis_clamp[7] = 1024.0f;
        }
    }

    if (axes & EFFECT_AXIS_X)
        pc_cifr_axis_duration_x = axis_effect_time[0][0];
    if (axis_effect_time[0][0] > 0.0f) {
        if (IN_RANGE(axis_effect_time[0][0], pc_cifr_axis_duration_x * 0.6,
                     pc_cifr_axis_duration_x))
            joystick_state[current_joystick].x =
                (short)CLAMP(joystick_state[current_joystick].x, pc_cifr_axis_clamp[0],
                           pc_cifr_axis_clamp[1]);
        else if (IN_RANGE(axis_effect_time[0][0], 0.0, pc_cifr_axis_duration_x * 0.6))
            joystick_state[current_joystick].x =
                (short)CLAMP(joystick_state[current_joystick].x, pc_cifr_axis_clamp[2],
                           pc_cifr_axis_clamp[3]);
    }

    if (axes & EFFECT_AXIS_Y)
        pc_cifr_axis_duration_y = axis_effect_time[0][1];
    if (axis_effect_time[0][1] > 0.0f) {
        if (IN_RANGE(axis_effect_time[0][1], pc_cifr_axis_duration_y * 0.6,
                     pc_cifr_axis_duration_y))
            joystick_state[current_joystick].y =
                (short)CLAMP(joystick_state[current_joystick].y, pc_cifr_axis_clamp[4],
                           pc_cifr_axis_clamp[5]);
        else if (IN_RANGE(axis_effect_time[0][1], 0.0, pc_cifr_axis_duration_y * 0.6))
            joystick_state[current_joystick].y =
                (short)CLAMP(joystick_state[current_joystick].y, pc_cifr_axis_clamp[6],
                           pc_cifr_axis_clamp[7]);
    }
}
