#include "rs3d_decls.h"

/* weapons2.c: the secondary weapons of the player's craft: the ion cannon, missiles, torpedoes and cluster
   missiles, plain or homing, and bombs. It keeps two slots, weapons2_vars, each with a weapon, its ammo, its
   upgrade and how far the player is with charging, aiming or locking on: slot 0 has the weapon that goes
   with the craft and the level, slot 1 only the Y-wing's ion cannon. The craft's module runs a slot with
   weapons2_UpdateFire, which says whether it fires now, and then has weapons2_Fire make the shot. The module
   also draws the crosshair, the lock-on markers and the place a bomb would hit. */

/* The types of secondary weapon: WEAPONS2_VARS.type, game_progress.scnd_type. */
#ifndef SCND_ION_CANNON
#define SCND_ION_CANNON 1 /* charges while the button is held */
#endif
#ifndef SCND_MISSILE
#define SCND_MISSILE 2
#endif
#ifndef SCND_HOMING_MISSILE
#define SCND_HOMING_MISSILE 3
#endif
#ifndef SCND_BOMB
#define SCND_BOMB 4
#endif
#ifndef SCND_TORPEDO
#define SCND_TORPEDO 5
#endif
#ifndef SCND_CLUSTER_MISSILE
#define SCND_CLUSTER_MISSILE 7
#endif
#ifndef SCND_HOMING_TORPEDO
#define SCND_HOMING_TORPEDO 8
#endif
#ifndef SCND_HOMING_CLUSTER_MISSILE
#define SCND_HOMING_CLUSTER_MISSILE 9
#endif

/* WEAPONS2_VARS.state; what the values after SCND_IDLE mean depends on the type. */
#ifndef SCND_IDLE
#define SCND_IDLE 0
#endif
#ifndef ION_CHARGING
#define ION_CHARGING 1
#endif
#ifndef ION_REFUSED
#define ION_REFUSED 2 /* until the button is up */
#endif
#ifndef MISSILE_WAIT_RELEASE
#define MISSILE_WAIT_RELEASE 1
#endif

/* the homing missile, the homing torpedo and the bomb */
#ifndef AIM_FADE_IN
#define AIM_FADE_IN 1 /* marker_alpha rises */
#endif
#ifndef AIM_ACTIVE
#define AIM_ACTIVE 2
#endif
#ifndef AIM_FADE_OUT
#define AIM_FADE_OUT 3
#endif
#ifndef AIM_REFUSED
#define AIM_REFUSED 4 /* until the button is up */
#endif
#ifndef AIM_FADE_TIME
#define AIM_FADE_TIME 0.5f
#endif
#ifndef HOMING_MARKER_ALPHA
#define HOMING_MARKER_ALPHA 190
#endif
#ifndef BOMB_MARKER_ALPHA
#define BOMB_MARKER_ALPHA 200
#endif

/* The entries of overlay_names, and so of WEAPONS2_VARS.mid and layers. */
#ifndef OVERLAY_TARGET
#define OVERLAY_TARGET 0
#endif
#ifndef OVERLAY_TRACK
#define OVERLAY_TRACK 1
#endif
#ifndef OVERLAY_BOMB
#define OVERLAY_BOMB 2
#endif
#ifndef OVERLAY_LOCK
#define OVERLAY_LOCK 3 /* the first of NUM_LOCK_MARKERS: center, left, right, top and bottom */
#endif
#ifndef OVERLAY_MTARGET
#define OVERLAY_MTARGET 8
#endif
#ifndef OVERLAY_MTRACK
#define OVERLAY_MTRACK 9
#endif
#ifndef NUM_LOCK_MARKERS
#define NUM_LOCK_MARKERS 5
#endif
#ifndef NUM_OVERLAYS
#define NUM_OVERLAYS 10
#endif

#ifndef NUM_SCND_SLOTS
#define NUM_SCND_SLOTS 2
#endif
#ifndef UNLIMITED_AMMO
#define UNLIMITED_AMMO 255
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif

/* current_game.Options */
#ifndef OPTION_IMMORTAL_CROSSHAIR
#define OPTION_IMMORTAL_CROSSHAIR 0x100
#endif
#ifndef OPTION_MISSILE_UPGRADE
#define OPTION_MISSILE_UPGRADE 0x800
#endif
#ifndef OPTION_TORPEDO_UPGRADE
#define OPTION_TORPEDO_UPGRADE 0x2000
#endif
#ifndef OPTION_BOMB_UPGRADE
#define OPTION_BOMB_UPGRADE 0x10000
#endif

/* game_loop_flags: the homing missile, the homing torpedo and the bomb fire when the button goes up, not at a
   second press. Nothing in the program sets it. */
#ifndef GAME_LOOP_FIRE_ON_RELEASE
#define GAME_LOOP_FIRE_ON_RELEASE 0x400
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000
#endif
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_NO_AUTO_AIM
#define OBJ_NO_AUTO_AIM 0x100 /* message_obj.flags: the craft's target searches pass it over */
#endif
#ifndef LOCK_GROUPS_END
#define LOCK_GROUPS_END 0xffff
#endif

#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x1
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x2
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x4
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef FX_ION_CHARGE
#define FX_ION_CHARGE 0x3a
#endif
#ifndef FX_SCND_REFUSE
#define FX_SCND_REFUSE 0x67
#endif

/* game_loop_flags: the HUD fades out, and these overlays are not drawn */
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100
#endif

#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif

/* the types weapons_Fire takes */
#ifndef WEAPON_BOMB
#define WEAPON_BOMB 8
#endif
#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef WEAPON_CLUSTER_MISSILE
#define WEAPON_CLUSTER_MISSILE 14
#endif

#ifndef MSG_WEAPON_SET
#define MSG_WEAPON_SET 10
#endif
#ifndef WEAPON_SET_TARGET
#define WEAPON_SET_TARGET 0
#endif

#ifndef NUM_VIEWPORTS
#define NUM_VIEWPORTS 1
#endif

/* Sets up a secondary-weapon slot with a weapon of the given type and ammo shots (UNLIMITED_AMMO: they
   never run out), loads its overlay materials and prepares its layers. It also marks the charge sound
   of both slots as off, without stopping one that plays. Returns type. */
uchar __cdecl weapons2_InitSlot(uchar slot, uchar type, uchar ammo, bool upgraded)
{
    WEAPONS2_VARS *l;
    uint i;

    l = &weapons2_vars[slot];
    l->type = type;
    l->ammo = ammo;
    l->ammo_start = ammo;
    l->upgraded = upgraded;
    l->show_crosshair = (current_game.Options[0] & OPTION_IMMORTAL_CROSSHAIR) != 0;
    l->fire_on_release = (game_loop_flags & GAME_LOOP_FIRE_ON_RELEASE) != 0;

    for (i = 0; i < NUM_OVERLAYS; i++) {
        l->mid[i] = hal_helper_LoadMaterial(overlay_names[i], NULL, HAL_FORMAT_VALUE_ALPHA);
        if (l->mid[i] == HAL_MATERR) {
            _assert("l->mid[i]!=HAL_MATERR", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\weapons2.c", 432);
        }
    }

    l->layers[OVERLAY_TARGET].width = 1;
    l->layers[OVERLAY_TARGET].height = 1;
    l->layers[OVERLAY_TARGET].depth = 0.0f;
    l->layers[OVERLAY_TARGET].flags = LAYER_TRANSLUCENT | LAYER_COLORED;
    l->layers[OVERLAY_TARGET].map = &l->mid[OVERLAY_TARGET];

    l->layers[OVERLAY_TRACK] = l->layers[OVERLAY_TARGET];
    l->layers[OVERLAY_TRACK].map = &l->mid[OVERLAY_TRACK];

    l->layers[OVERLAY_MTARGET] = l->layers[OVERLAY_TARGET];
    l->layers[OVERLAY_MTARGET].map = &l->mid[OVERLAY_MTARGET];
    l->layers[OVERLAY_MTARGET].r = 0xff;
    l->layers[OVERLAY_MTARGET].g = 0xd2;
    l->layers[OVERLAY_MTARGET].b = 0x00;

    l->layers[OVERLAY_MTRACK] = l->layers[OVERLAY_MTARGET];
    l->layers[OVERLAY_MTRACK].map = &l->mid[OVERLAY_MTRACK];

    l->layers[OVERLAY_BOMB].width = 1;
    l->layers[OVERLAY_BOMB].height = 1;
    l->layers[OVERLAY_BOMB].depth = 0.0f;
    l->layers[OVERLAY_BOMB].flags = LAYER_TRANSLUCENT | LAYER_COLORED;
    l->layers[OVERLAY_BOMB].r = 0xff;
    l->layers[OVERLAY_BOMB].g = 0xd2;
    l->layers[OVERLAY_BOMB].b = 0x00;
    l->layers[OVERLAY_BOMB].map = &l->mid[OVERLAY_BOMB];

    for (i = 0; i < NUM_LOCK_MARKERS; i++) {
        l->layers[OVERLAY_LOCK + i].width = 1;
        l->layers[OVERLAY_LOCK + i].height = 1;
        l->layers[OVERLAY_LOCK + i].depth = 0.0f;
        l->layers[OVERLAY_LOCK + i].flags = LAYER_TRANSLUCENT | LAYER_COLORED;
        l->layers[OVERLAY_LOCK + i].r = 0xff;
        l->layers[OVERLAY_LOCK + i].g = 0x00;
        l->layers[OVERLAY_LOCK + i].b = 0x00;
        l->layers[OVERLAY_LOCK + i].a = 0xbe;
        l->layers[OVERLAY_LOCK + i].map = &l->mid[OVERLAY_LOCK + i];
    }

    weapons2_ResetSlot(l);
    for (i = 0; i < NUM_SCND_SLOTS; i++) {
        weapons2_vars[i].snd_on = false;
    }
    return l->type;
}

/* Makes a slot idle, and sets fade, which weapons2_Draw multiplies the alpha of the crosshair and homing
   markers by, to 1, or to 0 where the player flies an X-wing whose wings are closed. A homing missile or
   torpedo also loses its lock; the lock's watch group is the caller's to free. The cluster missiles keep
   their state. */
void __cdecl weapons2_ResetSlot(WEAPONS2_VARS *l)
{
    switch (l->type) {
    case SCND_HOMING_MISSILE:
    case SCND_HOMING_TORPEDO:
        l->state = SCND_IDLE;
        l->locked = false;
        l->fire_unguided = false;
        break;
    case SCND_BOMB:
        l->state = SCND_IDLE;
        break;
    case SCND_MISSILE:
    case SCND_TORPEDO:
        l->state = SCND_IDLE;
        break;
    case SCND_ION_CANNON:
        l->state = SCND_IDLE;
        break;
    }

    if (add_craft_GetPlayerCraft(0) == CRAFT_XWING && !xwing_AreWingsOpen(0)) {
        l->fade = 0.0f;
    } else {
        l->fade = 1.0f;
    }
}

/* Sets up a slot with the secondary weapon and the ammo of the player's progress. Only slot 0 gets the
   upgrade that the game's options hold for the weapon. Returns the weapon's type. */
uchar __cdecl weapons2_InitPlayerSlot(uchar slot)
{
    bool upgraded;

    if (slot == 0) {
        switch (current_progress.scnd_type[0]) {
        case SCND_MISSILE:
        case SCND_HOMING_MISSILE:
            upgraded = (current_game.Options[0] & OPTION_MISSILE_UPGRADE) != 0;
            break;
        case SCND_TORPEDO:
        case SCND_HOMING_TORPEDO:
            upgraded = (current_game.Options[0] & OPTION_TORPEDO_UPGRADE) != 0;
            break;
        case SCND_BOMB:
            upgraded = (current_game.Options[0] & OPTION_BOMB_UPGRADE) != 0;
            break;
        default:
            upgraded = false;
            break;
        }
    } else {
        upgraded = false;
    }
    return weapons2_InitSlot(slot, current_progress.scnd_type[0], current_progress.scnd_ammo[0], upgraded);
}

/* Stops both slots: frees the watch group of a homing missile's or torpedo's lock, ends the charge sound
   and resets the slot. */
void __cdecl weapons2_Stop(void)
{
    uchar slot;

    for (slot = 0; slot < NUM_SCND_SLOTS; slot++) {
        if ((weapons2_vars[slot].type == SCND_HOMING_MISSILE || weapons2_vars[slot].type == SCND_HOMING_TORPEDO)
            && weapons2_vars[slot].locked) {
            message_FreeGroup(weapons2_vars[slot].lock_group);
        }
        if (weapons2_vars[slot].snd_on) {
            sndRemoveEmitter(&weapons2_vars[slot].snd);
            weapons2_vars[slot].snd_on = false;
        }
        weapons2_ResetSlot(&weapons2_vars[slot]);
    }
}

/* Resets both slots; unlike weapons2_Stop it frees no watch group and leaves the charge sound alone. */
void __cdecl weapons2_Reset(void)
{
    uchar slot;

    for (slot = 0; slot < NUM_SCND_SLOTS; slot++) {
        weapons2_ResetSlot(&weapons2_vars[slot]);
    }
}

/* Gives both slots the ammo again that they were set up with. */
void __cdecl weapons2_RestoreAmmo(void)
{
    uchar slot;

    for (slot = 0; slot < NUM_SCND_SLOTS; slot++) {
        weapons2_vars[slot].ammo = weapons2_vars[slot].ammo_start;
    }
}

/* Runs a slot for one frame of dt seconds. common and inst are the craft's, pressed says whether the
   fire button is down, and owner, the craft's object, goes to message_CreateWatchGroup, which does not
   use it. Returns true when the weapon fires now, which takes one round unless the ammo is unlimited;
   the caller makes the shot. target gets the id of the locked object when a homing missile or torpedo
   fires with a lock, and is left alone otherwise. An X-wing with closed wings cannot fire.
   The ion cannon charges while the button is down and fires when it goes up. Missiles, torpedoes and
   both kinds of cluster missile fire when it goes down. The homing missile, the homing torpedo and the
   bomb start to aim when it goes down and fire at the next press, or, with fire_on_release, when it goes
   up; a homing missile or torpedo that has no lock then just stops aiming, but without fire_on_release a
   second press within 0.42 seconds fires it unguided. The bomb also stops aiming, without a shot, when
   the craft turns over. */
bool __cdecl weapons2_UpdateFire(uchar slot, float dt, obj_common *common, object_inst *inst, uchar pressed,
                                 ushort *target, ushort owner)
{
    WEAPONS2_VARS *w2;
    bool fired;
    bool disabled;
    bool lock_lost;
    float charge;
    ushort bend;
    ushort id;
    uchar group;
    hal_vec3 target_pos;
    message_obj *obj;

    w2 = &weapons2_vars[slot];
    fired = false;
    w2->show_crosshair = (current_game.Options[0] & OPTION_IMMORTAL_CROSSHAIR) != 0;

    if (add_craft_GetPlayerCraft(0) == CRAFT_XWING && !xwing_AreWingsOpen(0)) {
        if (w2->fade > 0.0f) {
            w2->fade -= 4.0f * dt;
            if (w2->fade < 0.0f) {
                w2->fade = 0.0f;
            }
        }
        disabled = true;
    } else {
        if (w2->fade < 1.0f) {
            w2->fade += 4.0f * dt;
            if (w2->fade > 1.0f) {
                w2->fade = 1.0f;
            }
        }
        disabled = false;
    }

    switch (w2->type) {
    case SCND_HOMING_MISSILE:
    case SCND_HOMING_TORPEDO:
        switch (w2->state) {
        case SCND_IDLE:
            if (pressed) {
                if (w2->ammo != 0 && !disabled) {
                    w2->state = AIM_FADE_IN;
                    w2->marker_alpha = 0;
                    w2->state_timer = AIM_FADE_TIME;
                    w2->released = false;
                    w2->aim_time = 0.0f;
                } else {
                    sndFXStart(FX_SCND_REFUSE, 90, SND_PAN_CENTER);
                    w2->state = AIM_REFUSED;
                }
            }
            break;

        case AIM_FADE_IN:
            if (!disabled) {
                w2->aim_time += dt;
                w2->state_timer -= dt;
                if (w2->state_timer <= 0.0f) {
                    w2->marker_alpha = HOMING_MARKER_ALPHA;
                    w2->state = AIM_ACTIVE;
                    w2->lock_id = NODE_NIL;
                    w2->locked = false;
                    w2->lock_group = NODE_NIL;
                    break;
                }
                w2->marker_alpha =
                    (uchar)(HOMING_MARKER_ALPHA - (uchar)(190.0f * w2->state_timer / AIM_FADE_TIME));
                if (!w2->fire_on_release) {
                    if (!pressed) {
                        w2->released = true;
                        break;
                    }
                    if (!w2->released) {
                        break;
                    }
                    w2->released = false;
                    if (w2->aim_time < 0.42f) {
                        fired = true;
                        w2->fire_unguided = true;
                    }
                } else {
                    if (pressed) {
                        break;
                    }
                    w2->released = true;
                }
            }
            w2->state = AIM_FADE_OUT;
            w2->state_timer = AIM_FADE_TIME - w2->state_timer;
            break;

        case AIM_ACTIVE:
            if (disabled) {
                if (w2->locked) {
                    message_FreeGroup(w2->lock_group);
                }
                w2->locked = false;
                w2->lock_id = NODE_NIL;
                w2->state = AIM_FADE_OUT;
                w2->state_timer = AIM_FADE_TIME;
                break;
            }

            id = weapons2_FindLockTarget(common, w2->lock_id, &target_pos, w2, &group, dt);
            if (!w2->locked) {
                /* the same target for 0.8 seconds makes the lock */
                if (id != NODE_NIL && id == w2->lock_id) {
                    w2->lock_timer -= dt;
                    if (w2->lock_timer < 0.0f) {
                        w2->locked = true;
                        w2->lock_pos = target_pos;
                        w2->lock_timer = 2.5f;
                        w2->lock_group = message_CreateWatchGroup(owner, w2->lock_id);
                        /* note: weapons2_lock_groups has four groups, so the other sound is never played */
                        if (group >= 4) {
                            sndFXStart(0x69, 110, 0xff);
                        } else {
                            sndFXStart(0x68, 110, 0xff);
                        }
                    }
                } else {
                    w2->lock_timer = 0.8f;
                    w2->lock_id = id;
                }
            } else {
                lock_lost = false;
                if (id != w2->lock_id) {
                    /* the lock holds for 2.5 seconds after its target was last found */
                    w2->lock_timer -= dt;
                    if (w2->lock_timer < 0.0f) {
                        lock_lost = true;
                    } else if (message_GetWatchedObject(w2->lock_group) != NODE_NIL) {
                        obj = message_GetObject(w2->lock_id);
                        if (obj != NULL) {
                            if (obj->inst != NULL) {
                                bound_GetWorldCenter(obj->inst, &w2->lock_pos);
                            } else {
                                w2->lock_pos = obj->common->pos;
                            }
                        }
                    } else {
                        w2->lock_timer = 0.8f;
                        lock_lost = true;
                    }
                } else {
                    w2->lock_pos = target_pos;
                    w2->lock_timer = 2.5f;
                    if (message_GetWatchedObject(w2->lock_group) == NODE_NIL) {
                        w2->lock_timer = 0.8f;
                        lock_lost = true;
                    }
                }
                if (lock_lost) {
                    w2->locked = false;
                    w2->lock_id = NODE_NIL;
                    message_FreeGroup(w2->lock_group);
                }
            }

            if (!w2->fire_on_release) {
                if (!pressed) {
                    w2->released = true;
                    break;
                }
                if (!w2->released) {
                    break;
                }
                w2->released = false;
            } else if (pressed) {
                break;
            }
            if (w2->locked) {
                fired = true;
                *target = w2->lock_id;
                message_FreeGroup(w2->lock_group);
            }
            w2->locked = false;
            w2->lock_id = NODE_NIL;
            w2->state = AIM_FADE_OUT;
            w2->state_timer = AIM_FADE_TIME;
            break;

        case AIM_FADE_OUT:
            w2->state_timer -= dt;
            if (w2->state_timer > 0.0f) {
                w2->marker_alpha = (uchar)(190.0f * w2->state_timer / AIM_FADE_TIME);
                if (!disabled) {
                    if (!w2->fire_on_release) {
                        if (!pressed) {
                            w2->released = true;
                            break;
                        }
                        if (!w2->released) {
                            break;
                        }
                        w2->released = false;
                    } else if (!pressed) {
                        break;
                    }
                    /* note: aim_time goes on from where it was, not from 0 as after SCND_IDLE */
                    if (w2->ammo != 0) {
                        w2->state = AIM_FADE_IN;
                        w2->state_timer = AIM_FADE_TIME;
                    }
                }
            } else {
                w2->marker_alpha = 0;
                w2->state = SCND_IDLE;
            }
            break;

        case AIM_REFUSED:
            if (!pressed) {
                w2->state = SCND_IDLE;
            }
            break;
        }
        break;

    case SCND_BOMB:
        /* y points down: a craft whose down.y is not above 0 flies on its side or upside down, and
           cannot aim */
        switch (w2->state) {
        case SCND_IDLE:
            if (pressed) {
                if (w2->ammo != 0 && !disabled) {
                    if (common->down.y > 0.0f) {
                        w2->state = AIM_FADE_IN;
                        w2->marker_alpha = 0;
                        w2->state_timer = AIM_FADE_TIME;
                        w2->released = false;
                    }
                } else {
                    sndFXStart(FX_SCND_REFUSE, 90, SND_PAN_CENTER);
                    w2->state = AIM_REFUSED;
                }
            }
            break;

        case AIM_FADE_IN:
            if (!disabled) {
                w2->state_timer -= dt;
                if (w2->state_timer > 0.0f) {
                    w2->marker_alpha =
                        (uchar)(BOMB_MARKER_ALPHA - (uchar)(200.0f * w2->state_timer / AIM_FADE_TIME));
                } else {
                    w2->marker_alpha = BOMB_MARKER_ALPHA;
                    w2->state = AIM_ACTIVE;
                }
                w2->ground_aim_ok = weapons2_FindGroundAimPoint(&w2->lock_pos, common, inst);
                if (!w2->fire_on_release) {
                    if (!pressed) {
                        w2->released = true;
                    } else if (w2->released) {
                        w2->released = false;
                        fired = true;
                    }
                } else if (!pressed) {
                    fired = true;
                }
                if (!fired && common->down.y > 0.0f) {
                    break;
                }
            }
            w2->state = AIM_FADE_OUT;
            w2->state_timer = AIM_FADE_TIME - w2->state_timer;
            break;

        case AIM_ACTIVE:
            w2->ground_aim_ok = weapons2_FindGroundAimPoint(&w2->lock_pos, common, inst);
            if (!disabled) {
                if (w2->fire_on_release) {
                    if (!pressed) {
                        fired = true;
                    }
                } else if (!pressed) {
                    w2->released = true;
                } else if (w2->released) {
                    w2->released = false;
                    fired = true;
                }
                if (!fired && common->down.y > 0.0f) {
                    break;
                }
            }
            w2->state = AIM_FADE_OUT;
            w2->state_timer = AIM_FADE_TIME;
            break;

        case AIM_FADE_OUT:
            w2->state_timer -= dt;
            if (w2->state_timer > 0.0f) {
                w2->marker_alpha = (uchar)(200.0f * w2->state_timer / AIM_FADE_TIME);
            } else {
                w2->marker_alpha = 0;
                w2->state = pressed ? AIM_REFUSED : SCND_IDLE;
            }
            w2->ground_aim_ok = weapons2_FindGroundAimPoint(&w2->lock_pos, common, inst);
            if (!disabled && w2->ammo != 0 && common->down.y > 0.0f) {
                if (!w2->fire_on_release) {
                    if (!pressed) {
                        w2->released = true;
                        break;
                    }
                    if (!w2->released) {
                        break;
                    }
                    w2->released = false;
                } else if (!pressed) {
                    break;
                }
                w2->state = AIM_FADE_IN;
                w2->state_timer = AIM_FADE_TIME;
            }
            break;

        case AIM_REFUSED:
            if (!pressed) {
                w2->state = SCND_IDLE;
            }
            break;
        }
        break;

    case SCND_MISSILE:
    case SCND_TORPEDO:
    case SCND_CLUSTER_MISSILE:
    case SCND_HOMING_CLUSTER_MISSILE:
        switch (w2->state) {
        case SCND_IDLE:
            if (pressed) {
                if (w2->ammo != 0 && !disabled) {
                    fired = true;
                } else {
                    sndFXStart(FX_SCND_REFUSE, 90, SND_PAN_CENTER);
                }
                w2->state = MISSILE_WAIT_RELEASE;
            }
            break;
        case MISSILE_WAIT_RELEASE:
            if (!pressed) {
                w2->state = SCND_IDLE;
            }
            break;
        }
        break;

    case SCND_ION_CANNON:
        switch (w2->state) {
        case SCND_IDLE:
            if (pressed) {
                if (w2->ammo != 0 && !disabled) {
                    w2->state = ION_CHARGING;
                    w2->charge_time = 0.0f;
                    sndAddEmitter(&w2->snd, &common->pos.x, &common->vel.x, 18.0f, 0.2f,
                                  SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE,
                                  FX_ION_CHARGE, 100, 60);
                    sndFXPitchBend(sndEmitterVoiceID(&w2->snd), 0);
                    w2->snd_on = true;
                } else {
                    sndFXStart(FX_SCND_REFUSE, 90, SND_PAN_CENTER);
                    w2->state = ION_REFUSED;
                }
            }
            break;

        case ION_CHARGING:
            w2->charge_time += dt;
            charge = w2->charge_time / 3.0f + 0.1f;
            if (charge > 1.0f) {
                charge = 1.0f;
            }
            if (!pressed || disabled) {
                sndRemoveEmitter(&w2->snd);
                w2->snd_on = false;
                if (disabled) {
                    w2->state = ION_REFUSED;
                } else {
                    w2->state = SCND_IDLE;
                    if (w2->charge_time > 0.0f) {
                        fired = true;
                    }
                }
            } else {
                sndUpdateEmitter(&w2->snd, &common->pos.x, &common->vel.x, 100);
                bend = (ushort)(16383.0f * charge);
                sndFXPitchBend(sndEmitterVoiceID(&w2->snd), bend);
            }
            break;

        case ION_REFUSED:
            if (!pressed) {
                w2->state = SCND_IDLE;
            }
            break;
        }
        break;
    }

    if (w2->ammo != UNLIMITED_AMMO && fired && w2->ammo != 0) {
        w2->ammo--;
    }
    return fired;
}

/* Returns the object a homing missile or torpedo would lock on to, seen from from: the nearest object
   of the groups in weapons2_lock_groups that has no OBJ_NO_AUTO_AIM and is less than 20 away and
   within about 10 degrees of from's direction, or NODE_NIL. While current, the slot's lock_id, is still
   among them, it is returned until others have been nearer for 2 seconds on end, which w2 counts. pos
   and group get the target's position and its group's index in weapons2_lock_groups; they are left alone
   when there is none. */
ushort __cdecl weapons2_FindLockTarget(obj_common *from, ushort current, hal_vec3 *pos, WEAPONS2_VARS *w2,
                                       byte *group, float dt)
{
    ushort best_id;
    hal_vec3 best_pos; /* set, with the two below, together with best_id, and read only once that is not NODE_NIL */
    float best_dist;
    uchar best_group;
    bool found_current;
    hal_vec3 current_pos; /* set, with current_group, together with found_current, and read only once that is true */
    uchar current_group;
    int i;
    ushort id;
    message_iter iter;
    message_obj *obj;
    hal_vec3 obj_pos;
    hal_vec3 dir;
    float dist;

    best_id = NODE_NIL;
    found_current = false;
    for (i = 0; weapons2_lock_groups[i] != LOCK_GROUPS_END; i++) {
        id = message_GetFirstObject(group_ids[weapons2_lock_groups[i]], &iter);
        while (id != NODE_NIL) {
            obj = message_GetObject(id);
            if (!(obj->flags & OBJ_NO_AUTO_AIM)) {
                if (obj->inst != NULL) {
                    bound_GetWorldCenter(obj->inst, &obj_pos);
                } else {
                    obj_pos = obj->common->pos;
                }
                dir.x = obj_pos.x - from->pos.x;
                dir.y = obj_pos.y - from->pos.y;
                dir.z = obj_pos.z - from->pos.z;
                dist = hal_vec_Length(&dir);
                if (dist > 0.0f && dist < 20.0f) {
                    dir.x /= dist;
                    dir.y /= dist;
                    dir.z /= dist;
                    if (hal_vec_Dot(&dir, &from->dir) > 0.985f) {
                        if (id == current) {
                            found_current = true;
                            current_pos = obj_pos;
                            current_group = (uchar)i;
                        }
                        if (best_id == NODE_NIL || best_dist >= dist) {
                            best_pos = obj_pos;
                            best_id = id;
                            best_dist = dist;
                            best_group = (uchar)i;
                        }
                    }
                }
            }
            id = message_GetNextObject(&iter);
        }
    }

    if (found_current && best_id != current) {
        w2->switch_time += dt;
        if (w2->switch_time < 2.0f) {
            *pos = current_pos;
            *group = current_group;
            return current;
        }
    }
    w2->switch_time = 0.0f;
    if (best_id != NODE_NIL) {
        *pos = best_pos;
        *group = best_group;
    }
    return best_id;
}

/* Finds where a bomb dropped now from the craft's point "a" would meet the ground, in steps of 0.1
   seconds: pos gets the place and the result is true, or it is false, and pos left alone, when the bomb
   would fall for 5 seconds without a hit.
   note: weapons2_Fire drops the bomb from point "zb", with the same velocity. */
bool __cdecl weapons2_FindGroundAimPoint(hal_vec3 *pos, obj_common *common, object_inst *inst)
{
    obj_common point;
    hal_matrix mtx;
    hal_vec3 shot;
    hal_vec3 next;
    hal_vec3 vel;
    hal_vec3 ray;
    ray_hit hit;
    float flight_time;

    object_GetPoint(inst, "a", 0, &point, &mtx, 0);
    shot = point.pos;
    vel.x = common->dir.x * 4.0f + common->vel.x;
    vel.y = common->dir.y * 4.0f + common->vel.y + 2.0f;
    vel.z = common->dir.z * 4.0f + common->vel.z;
    for (flight_time = 0.0f; flight_time < 5.0f; flight_time += 0.1f) {
        next.x = vel.x * 0.1f + shot.x;
        next.y = vel.y * 0.1f + shot.y;
        next.z = vel.z * 0.1f + shot.z;
        vel.y += 1.2f; /* y points down */
        ray.x = next.x - shot.x;
        ray.y = next.y - shot.y;
        ray.z = next.z - shot.z;
        if (hmap_CastRay(&shot, &ray, &hmap_reserved, &hit)) {
            *pos = hit.pos;
            return true;
        }
        shot = next;
    }
    return false;
}

/* Puts a layer at the head of a view's front layers. */
#define PUSH_FRONT_LAYER(view, l)             \
    do {                                      \
        (l)->next = (view)->front_layers;     \
        if ((l)->next != NULL) {              \
            (view)->front_layers->prev = (l); \
        }                                     \
        (l)->prev = NULL;                     \
        (view)->front_layers = (l);           \
    } while (0)

/* Adds the overlay layers of a secondary weapon slot to the front layers of the view in draw; common
   is the craft's. With the crosshair option on, these are the two green crosshair markers ahead of
   the craft, whatever the weapon. While the slot's state is not idle, a homing missile or torpedo adds two
   markers of its own there and, once a target is locked, the five parts of the lock marker around it; a
   lock whose target has left the view is given up here. A bomb has a marker at its aim point
   instead. Nothing is drawn while GAME_LOOP_NO_HUD is set or, with the crosshair option on, while
   the speeder's tow cable is in use. */
void __cdecl weapons2_Draw(uchar slot, DRAW_MSG *draw, obj_common *common)
{
    WEAPONS2_VARS *vars;
    hal_matrix *cam_mtx;
    hal_vec3 pts[2];
    hal_vec3 vec;
    float scale_x;
    float scale_y;
    float half_fov;
    float proj;
    float lock_scale;
    float lock_scale_y;
    float aspect; /* not in the original, which has * 0.75f where this has / aspect */
    bool on_screen;
    uint i;

    if (game_loop_flags & GAME_LOOP_NO_HUD) {
        return;
    }
    vars = &weapons2_vars[slot];
    if (vars->show_crosshair && add_craft_GetPlayerCraft(0) == CRAFT_SPEEDER && !towcable_IsFree()) {
        return;
    }
    scale_x = draw->view->width / 640.0f;
    scale_y = draw->view->height / 480.0f;
    aspect = hal_GetViewAspect(draw->view);

    if (vars->show_crosshair) {
        if (add_craft_GetPlayerCraft(0) == CRAFT_SPEEDER) {
            vec.x = common->down.x * 0.35f;
            vec.y = common->down.y * 0.35f;
            vec.z = common->down.z * 0.35f;
        } else if (add_craft_GetPlayerCraft(0) == CRAFT_T16) {
            vec.x = common->down.x * 0.7f;
            vec.y = common->down.y * 0.7f;
            vec.z = common->down.z * 0.7f;
        } else {
            vec.x = vec.y = vec.z = 0.0f;
        }
        if (viewports[0].cam->mode != CAMERA_MODE_COCKPIT) {
            pts[0].x = vec.x * 0.3f + common->pos.x + common->dir.x * 2.0f;
            pts[0].y = vec.y * 0.3f + common->pos.y + common->dir.y * 2.0f;
            pts[0].z = vec.z * 0.3f + common->pos.z + common->dir.z * 2.0f;
            pts[1].x = common->pos.x + vec.x + common->dir.x * 6.0f;
            pts[1].y = common->pos.y + vec.y + common->dir.y * 6.0f;
            pts[1].z = common->pos.z + vec.z + common->dir.z * 6.0f;
        } else {
            for (i = 0; i < NUM_VIEWPORTS; i++) {
                if (viewports[i].active) {
                    cam_mtx = &viewports[i].cam->matrix;
                    break;
                }
            }
            /* note: with no viewport active, cam_mtx is not set */
            if (add_craft_GetPlayerCraft(0) != CRAFT_SPEEDER) {
                pts[0].x = pts[1].x = common->dir.x * 2.0f + cam_mtx->pos[0];
                pts[0].y = pts[1].y = common->dir.y * 2.0f + cam_mtx->pos[1];
                pts[0].z = pts[1].z = common->dir.z * 2.0f + cam_mtx->pos[2];
            } else {
                pts[0].x = pts[1].x = common->dir.x * 2.0f + cam_mtx->pos[0];
                pts[0].y = pts[1].y = common->dir.y * 2.0f + cam_mtx->pos[1] + 0.2f;
                pts[0].z = pts[1].z = common->dir.z * 2.0f + cam_mtx->pos[2];
            }
        }
        half_fov = draw->view->fov * HALF_DEG_TO_RAD;
        proj = (float)(cos(half_fov) / sin(half_fov));
        for (i = 0; i < 2; i++) {
            hal_mtx_TransformPoint(&draw->view->matrix, &pts[i], &vec);
            pts[i].x = vec.x * proj / vec.z / aspect;
            pts[i].y = vec.y * proj / vec.z;
            pts[i].z = vec.z;
        }

        vars->layers[OVERLAY_TARGET].x = draw->view->width / 2 * pts[0].x - 32.0f * scale_x;
        vars->layers[OVERLAY_TARGET].y = draw->view->height / 2 * pts[0].y - 32.0f * scale_y;
        vars->layers[OVERLAY_TARGET].scale_x = draw->view->width * 0.003125f;
        vars->layers[OVERLAY_TARGET].scale_y = draw->view->height * 0.004166667f;
        weapons2_SetMarkerColor(&vars->layers[OVERLAY_TARGET].r, vars->marker_alpha, vars->show_crosshair,
                                vars->state != SCND_IDLE, vars->type == SCND_BOMB && vars->state != SCND_IDLE, vars->fade);
        PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_TARGET]);

        vars->layers[OVERLAY_TRACK].x = draw->view->width / 2 * pts[1].x - 16.0f * scale_x;
        vars->layers[OVERLAY_TRACK].y = draw->view->height / 2 * pts[1].y - 16.0f * scale_y;
        vars->layers[OVERLAY_TRACK].scale_x = draw->view->width * 0.003125f;
        vars->layers[OVERLAY_TRACK].scale_y = draw->view->height * 0.004166667f;
        weapons2_SetMarkerColor(&vars->layers[OVERLAY_TRACK].r, vars->marker_alpha, vars->show_crosshair,
                                vars->state != SCND_IDLE, vars->type == SCND_BOMB && vars->state != SCND_IDLE, vars->fade);
        PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_TRACK]);
    }

    switch (vars->type) {
    case SCND_HOMING_MISSILE:
    case SCND_HOMING_TORPEDO:
        if (vars->state == SCND_IDLE) {
            break;
        }
        if (viewports[0].cam->mode != CAMERA_MODE_COCKPIT) {
            pts[0].x = common->dir.x * 2.0f + common->pos.x;
            pts[0].y = common->dir.y * 2.0f + common->pos.y;
            pts[0].z = common->dir.z * 2.0f + common->pos.z;
            pts[1].x = common->dir.x * 6.0f + common->pos.x;
            pts[1].y = common->dir.y * 6.0f + common->pos.y;
            pts[1].z = common->dir.z * 6.0f + common->pos.z;
        } else {
            for (i = 0; i < NUM_VIEWPORTS; i++) {
                if (viewports[i].active) {
                    cam_mtx = &viewports[i].cam->matrix;
                    break;
                }
            }
            /* note: with no viewport active, cam_mtx is not set */
            if (add_craft_GetPlayerCraft(0) != CRAFT_SPEEDER) {
                pts[0].x = pts[1].x = common->dir.x * 2.0f + cam_mtx->pos[0];
                pts[0].y = pts[1].y = common->dir.y * 2.0f + cam_mtx->pos[1];
                pts[0].z = pts[1].z = common->dir.z * 2.0f + cam_mtx->pos[2];
            } else {
                pts[0].x = pts[1].x = common->dir.x * 2.0f + cam_mtx->pos[0];
                pts[0].y = pts[1].y = common->dir.y * 2.0f + cam_mtx->pos[1] + 0.2f;
                pts[0].z = pts[1].z = common->dir.z * 2.0f + cam_mtx->pos[2];
            }
        }
        half_fov = draw->view->fov * HALF_DEG_TO_RAD;
        proj = (float)(cos(half_fov) / sin(half_fov));
        for (i = 0; i < 2; i++) {
            hal_mtx_TransformPoint(&draw->view->matrix, &pts[i], &vec);
            pts[i].x = vec.x * proj / vec.z / aspect;
            pts[i].y = vec.y * proj / vec.z;
            pts[i].z = vec.z;
        }

        vars->layers[OVERLAY_MTARGET].x = draw->view->width / 2 * pts[0].x - 32.0f * scale_x;
        vars->layers[OVERLAY_MTARGET].y = draw->view->height / 2 * pts[0].y - 32.0f * scale_y;
        vars->layers[OVERLAY_MTARGET].scale_x = draw->view->width * 0.003125f;
        vars->layers[OVERLAY_MTARGET].scale_y = draw->view->height * 0.004166667f;
        vars->layers[OVERLAY_MTARGET].a = (uchar)(int)(vars->marker_alpha * vars->fade);
        PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_MTARGET]);

        vars->layers[OVERLAY_MTRACK].x = draw->view->width / 2 * pts[1].x - 16.0f * scale_x;
        vars->layers[OVERLAY_MTRACK].y = draw->view->height / 2 * pts[1].y - 16.0f * scale_y;
        vars->layers[OVERLAY_MTRACK].scale_x = draw->view->width * 0.003125f;
        vars->layers[OVERLAY_MTRACK].scale_y = draw->view->height * 0.004166667f;
        vars->layers[OVERLAY_MTRACK].a = vars->layers[OVERLAY_MTARGET].a;
        PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_MTRACK]);

        if (vars->locked == 0 || message_GetWatchedObject(vars->lock_group) == NODE_NIL) {
            break;
        }
        pts[0] = vars->lock_pos;
        half_fov = draw->view->fov * HALF_DEG_TO_RAD;
        proj = (float)(cos(half_fov) / sin(half_fov));
        hal_mtx_TransformPoint(&draw->view->matrix, &pts[0], &vec);
        on_screen = false;
        if (vec.z >= 0.1f) {
            pts[0].x = vec.x * proj / vec.z / aspect;
            pts[0].y = vec.y * proj / vec.z;
            pts[0].z = vec.z;
            on_screen = fabs(pts[0].x) <= 1.1f && fabs(pts[0].y) <= 1.1f;
        }
        if (!on_screen) {
            message_FreeGroup(vars->lock_group);
            vars->locked = 0;
            vars->lock_id = NODE_NIL;
            break;
        }
        /* the nearer the target, the farther apart the parts of the lock marker */
        lock_scale = 3.0f * proj / pts[0].z;
        lock_scale = lock_scale < 1.0f ? 1.0f : (lock_scale > 5.0f ? 5.0f : lock_scale);
        lock_scale_y = draw->view->height * lock_scale / 480.0f;
        lock_scale = draw->view->width / 640.0f * lock_scale;
        for (i = 0; i < NUM_LOCK_MARKERS; i++) {
            vars->layers[OVERLAY_LOCK + i].x = draw->view->width / 2 * pts[0].x +
                                               weapons2_lock_marker_offsets[i][0] * lock_scale -
                                               weapons2_lock_marker_centers[i][0] * scale_x;
            vars->layers[OVERLAY_LOCK + i].y = draw->view->height / 2 * pts[0].y +
                                               weapons2_lock_marker_offsets[i][1] * lock_scale_y -
                                               weapons2_lock_marker_centers[i][1] * scale_y;
            vars->layers[OVERLAY_LOCK + i].scale_x = draw->view->width * 0.003125f;
            vars->layers[OVERLAY_LOCK + i].scale_y = draw->view->height * 0.004166667f;
            PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_LOCK + i]);
        }
        break;

    case SCND_BOMB:
        if (vars->state == SCND_IDLE || !vars->ground_aim_ok) {
            break;
        }
        half_fov = draw->view->fov * HALF_DEG_TO_RAD;
        proj = (float)(cos(half_fov) / sin(half_fov));
        hal_mtx_TransformPoint(&draw->view->matrix, &vars->lock_pos, &pts[0]);
        if (pts[0].z > draw->view->near_clip && pts[0].z < draw->view->far_clip) {
            pts[0].x = pts[0].x * proj / pts[0].z / aspect;
            pts[0].y = pts[0].y * proj / pts[0].z;
            if (fabs(pts[0].x) < 1.1f && fabs(pts[0].y) < 1.1f) {
                vars->layers[OVERLAY_BOMB].x = draw->view->width / 2 * pts[0].x - 20.0f * scale_x;
                vars->layers[OVERLAY_BOMB].y = draw->view->height / 2 * pts[0].y - 20.0f * scale_y;
                vars->layers[OVERLAY_BOMB].scale_x = draw->view->width * 0.003125f;
                vars->layers[OVERLAY_BOMB].scale_y = draw->view->height * 0.004166667f;
                vars->layers[OVERLAY_BOMB].a = vars->marker_alpha;
                PUSH_FRONT_LAYER(draw->view, &vars->layers[OVERLAY_BOMB]);
            }
        }
        break;
    }
}

/* Colors a crosshair marker, whose r, g, b and a color points to: green, with an alpha of 100 while
   the weapon is idle. While it is active, the alpha falls from 100 to 0 as level, the alpha of the
   weapon's own markers, rises to 190, or to 200 with bomb set, which goes before active. Without
   enabled the color stays. The alpha is then multiplied by fade in every case. */
void __cdecl weapons2_SetMarkerColor(uchar *color, uchar level, bool enabled, bool active, bool bomb, float fade)
{
    if (enabled) {
        if (bomb) {
            color[0] = 0;
            color[1] = 255;
            color[2] = 0;
            color[3] = (uchar)(int)((1.0f - level / 200.0f) * 100.0f);
        } else if (active) {
            color[0] = 0;
            color[1] = 255;
            color[2] = 0;
            color[3] = (uchar)(int)((1.0f - level / 190.0f) * 100.0f);
        } else {
            color[0] = 0;
            color[1] = 255;
            color[2] = 0;
            color[3] = 100;
        }
    }
    color[3] = (uchar)(int)(color[3] * fade);
}

/* Deletes the overlay materials of slot 0, and frees the lock group and removes the charge sound of
   each slot that has one. The slots' locked and snd_on stay set. */
void __cdecl weapons2_Free(void)
{
    uint i;

    /* note: slot 1's materials, which weapons2_InitSlot loads too, are not deleted */
    for (i = 0; i < NUM_OVERLAYS; i++) {
        hal_DeleteMaterial(weapons2_vars[0].mid[i]);
    }
    for (i = 0; i < NUM_SCND_SLOTS; i++) {
        if ((weapons2_vars[i].type == SCND_HOMING_MISSILE || weapons2_vars[i].type == SCND_HOMING_TORPEDO) &&
            weapons2_vars[i].locked != 0) {
            message_FreeGroup(weapons2_vars[i].lock_group);
        }
        if (weapons2_vars[i].snd_on != 0) {
            sndRemoveEmitter(&weapons2_vars[i].snd);
        }
    }
}

/* Fires a secondary weapon of type, one of SCND_*, for the object owner, with its launch sound at
   common, the craft's. The shot starts at point index of the model's "scnd" points, a bomb at its
   "zb" point. slot gives the upgrade, the ion shot's charge and, for the homing missile and torpedo,
   whether this one goes unguided: then it is a plain torpedo, and the slot's fire_unguided is cleared;
   else it is sent after target. The slot's ammo and state are not touched. Another type does nothing. */
void __cdecl weapons2_Fire(uchar slot, ushort owner, obj_common *common, object_inst *inst, int type, int index,
                           ushort target)
{
    hal_matrix mtx;
    hal_vec3 vec;
    obj_common point;
    hal_matrix launch_mtx;
    float charge;
    float scale;
    MISSILE_MSG msg;
    ushort shot_id;

    switch (type) {
    case SCND_ION_CANNON:
        object_GetPoint(inst, "scnd", index, &point, &mtx, 0);
        if (viewports[players[0].craft.player].cam->mode == CAMERA_MODE_COCKPIT &&
            players[0].craft.type == CRAFT_YWING) {
            cockpit_AddLocalOffset(&point.pos, &weapons2_cockpit_scnd_offset, &players[0].craft);
        }
        /* note: nothing reads launch_mtx */
        obj_common_MakeMatrix(&launch_mtx, &point, 1.0f);
        charge = weapons2_vars[slot].charge_time / 3.0f;
        if (charge > 1.0f) {
            charge = 1.0f;
        }
        scale = charge < 0.25f ? 0.25f : charge;
        vec.x = 3.0f * scale;
        vec.y = 3.0f * scale;
        vec.z = 5.0f * scale;
        charge += 0.1f;
        if (charge > 1.0f) {
            charge = 1.0f;
        }
        shot_id = weapons_Fire(WEAPON_ION, owner, &point, &vec, 1, 10.0f, 4.0f * charge);
        sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 20.0f, 0.2f, 0, 52, 120, 60);
        break;

    case SCND_HOMING_MISSILE:
    case SCND_HOMING_TORPEDO:
        if (!weapons2_vars[slot].fire_unguided) {
            object_GetPoint(inst, "scnd", index, &point, &mtx, 0);
            if (type == SCND_HOMING_MISSILE) {
                shot_id = weapons_Fire(WEAPON_MISSILE, owner, &point, &weapons2_missile_shot_scale, 1, 4.0f,
                                       weapons2_homing_missile_power[weapons2_vars[slot].upgraded]);
                msg.MaxSpeed = weapons2_homing_missile_max_speed[weapons2_vars[slot].upgraded];
                msg.TurnRate = weapons2_homing_missile_turn_rate[weapons2_vars[slot].upgraded];
            } else {
                shot_id = weapons_Fire(WEAPON_TORPEDO, owner, &point, &weapons2_missile_shot_scale, 1, 4.0f,
                                       weapons2_homing_torpedo_power[weapons2_vars[slot].upgraded]);
                msg.MaxSpeed = weapons2_homing_torpedo_max_speed[weapons2_vars[slot].upgraded];
                msg.TurnRate = weapons2_homing_torpedo_turn_rate[weapons2_vars[slot].upgraded];
            }
            msg.Type = WEAPON_SET_TARGET;
            msg.TargetID = target;
            msg.SteerInterval = 0.0f;
            msg.MaxActiveTime = 10.0f;
            msg.AvoidGround = 0;
            message_Send(shot_id, MSG_WEAPON_SET, &msg);
            /* note: both types have the same sound */
            if (type == SCND_HOMING_MISSILE) {
                sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 70, 120, 0);
            } else {
                sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 70, 120, 0);
            }
            break;
        }
        weapons2_vars[slot].fire_unguided = false;
        /* fall through */
    case SCND_MISSILE:
    case SCND_TORPEDO:
        object_GetPoint(inst, "scnd", index, &point, &mtx, 0);
        if (viewports[players[0].craft.player].cam->mode == CAMERA_MODE_COCKPIT) {
            if (players[0].craft.type == CRAFT_FALCON) {
                hal_vec_Cross(&vec, &point.dir, &point.down);
                point.dir.x -= vec.x * 0.05f;
                point.dir.y -= vec.y * 0.05f;
                point.dir.z -= vec.z * 0.05f;
                point.dir.x -= point.down.x * 0.01f;
                point.dir.y -= point.down.y * 0.01f;
                point.dir.z -= point.down.z * 0.01f;
            } else {
                point.dir.x -= point.down.x * 0.02f;
                point.dir.y -= point.down.y * 0.02f;
                point.dir.z -= point.down.z * 0.02f;
            }
        }
        /* note: an unguided SCND_HOMING_MISSILE is fired as a torpedo */
        if (type == SCND_MISSILE) {
            weapons_Fire(WEAPON_MISSILE, owner, &point, &weapons2_missile_shot_scale, 1,
                         weapons2_missile_speed[weapons2_vars[slot].upgraded],
                         weapons2_missile_power[weapons2_vars[slot].upgraded]);
            sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 70, 120, 0);
        } else {
            weapons_Fire(WEAPON_TORPEDO, owner, &point, &weapons2_missile_shot_scale, 1,
                         weapons2_torpedo_speed[weapons2_vars[slot].upgraded],
                         weapons2_torpedo_power[weapons2_vars[slot].upgraded]);
            sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 70, 120, 0);
        }
        break;

    case SCND_BOMB:
        object_GetPoint(inst, "zb", 0, &point, &mtx, 0);
        point.vel.x = common->dir.x * 4.0f + common->vel.x;
        point.vel.y = common->dir.y * 4.0f + common->vel.y + 2.0f;
        point.vel.z = common->dir.z * 4.0f + common->vel.z;
        weapons_Fire(WEAPON_BOMB, owner, &point, NULL, 0, 0.0f,
                     weapons2_bomb_power[weapons2_vars[slot].upgraded]);
        sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 71, 120, 0);
        break;

    case SCND_CLUSTER_MISSILE:
    case SCND_HOMING_CLUSTER_MISSILE:
        object_GetPoint(inst, "scnd", index, &point, &mtx, 0);
        shot_id = weapons_Fire(WEAPON_CLUSTER_MISSILE, owner, &point, &weapons2_missile_shot_scale, 1,
                               weapons2_cluster_missile_speed[weapons2_vars[slot].upgraded],
                               weapons2_cluster_missile_power[weapons2_vars[slot].upgraded]);
        if (type == SCND_HOMING_CLUSTER_MISSILE) {
            /* note: the rest of msg is not set; a cluster missile reads only the type of this one */
            msg.Type = WEAPON_SET_TARGET;
            message_Send(shot_id, MSG_WEAPON_SET, &msg);
        }
        sndAddEmitter(NULL, &common->pos.x, &common->vel.x, 18.0f, 0.2f, 0, 70, 120, 0);
        break;
    }
}

/* Stores the point on the ground slot 0's bomb is aimed at in pos and returns true, or returns false
   and leaves pos alone when the slot's weapon is not the bomb, is idle or has no such point. */
bool __cdecl weapons2_GetGroundAimPoint(hal_vec3 *pos)
{
    if (weapons2_vars[0].type == SCND_BOMB && weapons2_vars[0].state != SCND_IDLE && weapons2_vars[0].ground_aim_ok) {
        *pos = weapons2_vars[0].lock_pos;
        return true;
    }
    return false;
}

/* True while slot 0's weapon is the bomb and is not idle, whether or not it has found an aim point. A press
   it refuses, with no bombs left for one, counts until the button is up. */
bool __cdecl weapons2_IsGroundAimActive(void)
{
    return weapons2_vars[0].type == SCND_BOMB && weapons2_vars[0].state != SCND_IDLE;
}

/* The rounds left in slot 0; 255 is a supply that firing does not use up. */
uchar __cdecl weapons2_GetAmmo(void)
{
    return weapons2_vars[0].ammo;
}
