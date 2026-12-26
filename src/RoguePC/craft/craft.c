#include "rs3d_decls.h"

/* craft: what all types of the player's craft have in common; the type's own file (awing.c, xwing.c and so
   on) sets the constants and the speed and calls craft_Update in each time step. It steers and moves the
   craft, turns it back at the edge of the flyable area, keeps it off the ground, takes hits and collisions,
   and leads a lost craft from the crash through the explosion to its death, where the game loop is asked to
   take a life. It also places a craft at the level's start or at a restart point, and has the pilot's
   remarks and the wake sound. Most of the state is in the player_craft record; the globals hold the bounds
   of the area, which clips were played and the ground slope's blend. Angles are in degrees, and y points
   down. */

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* game_state.Flags */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_RECORD_DEMO
#define GAME_FLAG_RECORD_DEMO 0x40 /* a level starts as for a demo, but the player steers: most likely to record one; nothing sets it */
#endif

/* player_craft.type */
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif

#ifndef L3D_CAT_TYPE_GEOMETRY
#define L3D_CAT_TYPE_GEOMETRY 0
#endif

/* l3d_object.BaseType */
#ifndef L3D_TYPE_RESTART_POINT
#define L3D_TYPE_RESTART_POINT 2
#endif

/* the clip id SpeechQueueLine never queues */
#ifndef SPEECH_NO_LINE
#define SPEECH_NO_LINE 652
#endif

/* of the clips passed to SpeechQueueLine, but for SPEECH_LOW_HEALTH_2 */
#ifndef CRAFT_SPEECH_VOLUME
#define CRAFT_SPEECH_VOLUME 115
#endif

/* seconds that craft_PlaySpeech, craft_PlaySpeechOnce and craft_PlayDamageSpeech set craft_speech_timer to */
#ifndef CRAFT_SPEECH_PAUSE
#define CRAFT_SPEECH_PAUSE 5.0f
#endif

/* game_state.Level: "16: Calamari" in the list of the level names, which counts from 1 */
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif

/* a clip id that is another one in the level Calamari */
#ifndef SPEECH_BY_LEVEL
#define SPEECH_BY_LEVEL(id, calamari_id) (current_game.Level == LEVEL_CALAMARI ? (calamari_id) : (id))
#endif

/* the second of the two clips craft_ApplyDamage has for an X-wing, a Y-wing or a Naboo starfighter
   whose health is under a quarter for the first time */
#ifndef SPEECH_LOW_HEALTH_2
#define SPEECH_LOW_HEALTH_2 SPEECH_BY_LEVEL(SPEECH_LU00R08, SPEECH_NO_LINE)
#endif

/* length of craft_speech_once_ids and craft_speech_once_played */
#ifndef NUM_SPEECH_ONCE
#define NUM_SPEECH_ONCE 14
#endif

/* speech clips, by their names in the voice text */
#ifndef SPEECH_KM35C22
#define SPEECH_KM35C22 249
#endif
#ifndef SPEECH_LU00R06
#define SPEECH_LU00R06 258
#endif
#ifndef SPEECH_LU00R08
#define SPEECH_LU00R08 260
#endif
#ifndef SPEECH_LU00R13
#define SPEECH_LU00R13 265
#endif
#ifndef SPEECH_LU00R22
#define SPEECH_LU00R22 274
#endif
#ifndef SPEECH_LU00R23d
#define SPEECH_LU00R23d 278
#endif
#ifndef SPEECH_LU00R33
#define SPEECH_LU00R33 290
#endif
#ifndef SPEECH_LU00R34
#define SPEECH_LU00R34 291
#endif
#ifndef SPEECH_LU00R35
#define SPEECH_LU00R35 292
#endif
#ifndef SPEECH_LU00R42
#define SPEECH_LU00R42 299
#endif
#ifndef SPEECH_LU00R44
#define SPEECH_LU00R44 301
#endif
#ifndef SPEECH_LU00R45
#define SPEECH_LU00R45 302
#endif
#ifndef SPEECH_LU00R46
#define SPEECH_LU00R46 303
#endif
#ifndef SPEECH_LU00R47
#define SPEECH_LU00R47 304
#endif
#ifndef SPEECH_LU00R48
#define SPEECH_LU00R48 305
#endif
#ifndef SPEECH_LU00R49
#define SPEECH_LU00R49 306
#endif
#ifndef SPEECH_LU00R50
#define SPEECH_LU00R50 307
#endif
#ifndef SPEECH_LU00R51
#define SPEECH_LU00R51 308
#endif
#ifndef SPEECH_WE00R42b
#define SPEECH_WE00R42b 510
#endif
#ifndef SPEECH_WE00R46
#define SPEECH_WE00R46 518
#endif
#ifndef SPEECH_WE00R47
#define SPEECH_WE00R47 519
#endif
#ifndef SPEECH_WE00R48
#define SPEECH_WE00R48 520
#endif
#ifndef SPEECH_WE00R55
#define SPEECH_WE00R55 527
#endif
#ifndef SPEECH_WE00R57
#define SPEECH_WE00R57 529
#endif
#ifndef SPEECH_WE00R58
#define SPEECH_WE00R58 530
#endif
#ifndef SPEECH_WE00R59
#define SPEECH_WE00R59 531
#endif
#ifndef SPEECH_WE00R60
#define SPEECH_WE00R60 532
#endif
#ifndef SPEECH_R2_01
#define SPEECH_R2_01 620
#endif
#ifndef SPEECH_R2die
#define SPEECH_R2die 626
#endif

#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif

#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10
#endif

/* camera.mode */
#ifndef CAMERA_MODE_LOCKED
#define CAMERA_MODE_LOCKED 2
#endif
#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

/* camera.flags: the debug free camera may steer it */
#ifndef CAMERA_FREE
#define CAMERA_FREE 0x80
#endif

/* game_state.Options */
#ifndef OPTION_AUTO_LEVEL
#define OPTION_AUTO_LEVEL 0x2
#endif
#ifndef OPTION_AUTO_ROLL
#define OPTION_AUTO_ROLL 0x4
#endif

/* the stick's pitch works the other way round */
#ifndef OPTION_INVERT_PITCH
#define OPTION_INVERT_PITCH 0x8
#endif

/* the stick's values are not squared, as they never are for the V-wing and the speeder */
#ifndef OPTION_LINEAR_STICK
#define OPTION_LINEAR_STICK 0x80
#endif

/* the hits craft_TakeHit gets and the collisions of craft_Update do no damage */
#ifndef OPTION_INVULNERABLE
#define OPTION_INVULNERABLE 0x1000000
#endif

/* craft_InitVars sets it for all but the V-wing and the speeder */
#ifndef OPTION_CRAFT_ROLLS
#define OPTION_CRAFT_ROLLS 0x2000000
#endif

/* player_craft.flags */
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1
#endif
#ifndef PLAYER_CRAFT_OUT_OF_BOUNDS
#define PLAYER_CRAFT_OUT_OF_BOUNDS 0x2
#endif
#ifndef PLAYER_CRAFT_CRASHING
#define PLAYER_CRAFT_CRASHING 0x8
#endif
#ifndef PLAYER_CRAFT_EXPLODING
#define PLAYER_CRAFT_EXPLODING 0x10
#endif
#ifndef PLAYER_CRAFT_DEAD
#define PLAYER_CRAFT_DEAD 0x20
#endif
#ifndef PLAYER_CRAFT_RESPAWNING
#define PLAYER_CRAFT_RESPAWNING 0x40
#endif
#ifndef PLAYER_CRAFT_NO_SHADOW
#define PLAYER_CRAFT_NO_SHADOW 0x80
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif

/* the craft went over the vertical and is being pitched on until it is upright again */
#ifndef PLAYER_CRAFT_LOOPING
#define PLAYER_CRAFT_LOOPING 0x200
#endif

/* what collide_UpdateCraft returns, and the kinds it stores */
#ifndef COLLIDE_DEFLECTED
#define COLLIDE_DEFLECTED 1
#endif
#ifndef COLLIDE_STOPPED
#define COLLIDE_STOPPED 2
#endif
#ifndef COLLIDE_KIND_OBJECT
#define COLLIDE_KIND_OBJECT 0
#endif

/* force-feedback effects of a collision that the craft survives */
#ifndef EFFECT_GROUND_COLLISION
#define EFFECT_GROUND_COLLISION 13
#endif
#ifndef EFFECT_OBJECT_COLLISION
#define EFFECT_OBJECT_COLLISION 14
#endif

#ifndef CARDINAL_AXIS_Y
#define CARDINAL_AXIS_Y 1
#endif

#ifndef PI
#define PI 3.1415927f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.295776f /* the float just below DEG_PER_RAD */
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif

/* camera.flags, camera.type, camera.mode and an index into special_cameras */
#ifndef CAMERA_SPECIAL
#define CAMERA_SPECIAL 0x10 /* one of a viewport's special cameras */
#endif
#ifndef CAM_HAND_OFF
#define CAM_HAND_OFF 4 /* on the way from the camera src to the camera dst */
#endif
#ifndef SPECIAL_CAMERA_CRASH
#define SPECIAL_CAMERA_CRASH 1 /* the one camera_StartCrashCam and camera_StartExplosionCam set up */
#endif

/* game_loop_flags */
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100
#endif

/* The force-feedback effects, by their places in pc_cifr_effect_names. */
#ifndef EFFECT_DEV_SUCK
#define EFFECT_DEV_SUCK 15 /* "DevSuck" */
#endif
#ifndef EFFECT_CRASHING
#define EFFECT_CRASHING 17 /* "Crashing" */
#endif
#ifndef EFFECT_EXPLODING
#define EFFECT_EXPLODING 18 /* "Exploding" */
#endif

/* sndAddEmitter's flags */
#ifndef SND_EMITTER_CONTINOUS
#define SND_EMITTER_CONTINOUS 0x1
#endif
#ifndef SND_EMITTER_RESTARTABLE
#define SND_EMITTER_RESTARTABLE 0x2
#endif
#ifndef SND_EMITTER_PAUSABLE
#define SND_EMITTER_PAUSABLE 0x4
#endif
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif

/* sounds */
#ifndef FX_IMPACT
#define FX_IMPACT 12 /* a craft on the ground; a shot in a building, a pillar or a trooper */
#endif
#ifndef FX_EXPLOSION
#define FX_EXPLOSION 34 /* of a craft, a shuttle, a building or the combat vehicle */
#endif
#ifndef FX_CRAFT_HIT_OBJECT
#define FX_CRAFT_HIT_OBJECT 62
#endif
#ifndef FX_WAKE_LAND
#define FX_WAKE_LAND 126
#endif
#ifndef FX_WAKE_LIQUID
#define FX_WAKE_LIQUID 127
#endif

/* SpeechQueueLine's flags */
#ifndef SPEECH_INTERRUPT
#define SPEECH_INTERRUPT 0x10 /* stops the clip playing and empties the queue first */
#endif
#ifndef SPEECH_LOCK
#define SPEECH_LOCK 0x20 /* locks the queue behind it */
#endif

/* sfx_holger_CreateShock's kinds */
#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif
#ifndef SHOCK_COLLAPSE
#define SHOCK_COLLAPSE 0x8000 /* full size at half its time, then down to nothing */
#endif

/* others */
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12
#endif
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* A random number from -range up to nearly range. */
#ifndef RANDOM_SPREAD
#define RANDOM_SPREAD(range) (((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* Moves value toward target by step and stops it there. */
#ifndef STEP_TOWARD
#define STEP_TOWARD(value, target, step)  \
    if ((value) < (target)) {             \
        (value) += (step);                \
        if ((value) > (target)) {         \
            (value) = (target);           \
        }                                 \
    } else if ((value) > (target)) {      \
        (value) -= (step);                \
        if ((value) < (target)) {         \
            (value) = (target);           \
        }                                 \
    }
#endif

/* DAMAGE_MSG.Weapon */
#ifndef WEAPON_MISSILE
#define WEAPON_MISSILE 10
#endif
#ifndef WEAPON_ENEMY_MISSILE
#define WEAPON_ENEMY_MISSILE 11
#endif
#ifndef WEAPON_ION
#define WEAPON_ION 12
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif

/* current_game.Options, and current_progress.upgrades, which has the bits of the upgrades too */
#ifndef OPTION_LASER_UPGRADE
#define OPTION_LASER_UPGRADE 0x400 /* the craft's own shots have twice the power */
#endif
#ifndef OPTION_SHIELD_UPGRADE
#define OPTION_SHIELD_UPGRADE 0x20000
#endif

/* current_game.Cheats[1] */
#ifndef CHEAT_GFORCE_EFFECT
#define CHEAT_GFORCE_EFFECT 0x2
#endif
#ifndef CHEAT_ACCELERATION_EFFECTS
#define CHEAT_ACCELERATION_EFFECTS 0x4
#endif

#ifndef GAME_LOOP_REQUEST_PLAYER_DEAD
#define GAME_LOOP_REQUEST_PLAYER_DEAD 0x2 /* game_loop_pending: GameLoop_BeginMissionEnd takes a life */
#endif

#ifndef CAMERA_MODE_ORBIT
#define CAMERA_MODE_ORBIT 4
#endif

#ifndef MSG_AI_EVENT
#define MSG_AI_EVENT 9 /* data: AI_EVENT_MSG */
#endif
#ifndef AI_EVENT_PLAYER_HIT
#define AI_EVENT_PLAYER_HIT 11 /* AI_EVENT_MSG.Type: no data */
#endif
#ifndef GROUP_WINGMEN
#define GROUP_WINGMEN 15 /* index into group_ids: wingmen_Handler joins it */
#endif

/* the force-feedback effects, by their names in pc_cifr_effect_names */
#ifndef EFFECT_ENEMY_FIRE
#define EFFECT_ENEMY_FIRE 12
#endif
#ifndef EFFECT_SHOCKWAVE
#define EFFECT_SHOCKWAVE 16
#endif

#ifndef FX_CRAFT_HIT
#define FX_CRAFT_HIT 27
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001
#endif
#ifndef NUM_DAMAGE_SPEECHES
#define NUM_DAMAGE_SPEECHES 6 /* entries of craft_damage_speech_ids and of its twin */
#endif

/* the two clips of the low-health warning */
#ifndef SPEECH_LOW_HEALTH_1
#define SPEECH_LOW_HEALTH_1 SPEECH_BY_LEVEL(SPEECH_R2die, SPEECH_NO_LINE)
#endif
#ifndef LOW_HEALTH
#define LOW_HEALTH 0.25f /* of max_health: below it the warning comes */
#endif

/* a random number from 0 up to range, without it, in 64 steps */
#ifndef RANDOM_BELOW
#define RANDOM_BELOW(range) ((float)(rand() & 0x3f) / (64.0f / (range)))
#endif

/* Deletes every object in the craft's effect group, frees the group and stops the wake sound.
   Without a group, only the sound is stopped. */
void __cdecl craft_StopEffects(player_craft *cv)
{
    ushort id;

    if (cv->node != NODE_NIL) {
        while (true) {
            id = message_GetWatchedObject(cv->node);
            if (id == NODE_NIL) {
                break;
            }
            message_DeleteObject(id);
        }
        message_FreeGroup(cv->node);
        cv->node = NODE_NIL;
    }
    craft_StopWakeSound(cv);
}

/* Stops the craft's looping wake sound if it is on. */
void __cdecl craft_StopWakeSound(player_craft *cv)
{
    if (!cv->wake_snd_on) {
        return;
    }
    cv->wake_snd_on = false;
    sndRemoveEmitter(&cv->wake_snd);
}

/* Starts force-feedback effect number effect of craft_ff_effects on the joystick of the craft's
   player, in the place of the one this function started before. Nothing happens in a demo, with
   GAME_FLAG_RECORD_DEMO, or while the game loop is not in GAME_LOOP_PLAYING. An effect with a lower number than
   the last one started is refused while gsys_IsFFEffectActive says so. When the start fails, the
   number of the last effect stays. */
void __cdecl craft_StartFFEffect(player_craft *cv, int effect)
{
    if ((current_game.Flags & GAME_FLAG_DEMO) != 0 || (current_game.Flags & GAME_FLAG_RECORD_DEMO) != 0) {
        return;
    }
    if (game_loop_state != GAME_LOOP_PLAYING) {
        return;
    }
    /* note: gsys_IsFFEffectActive takes an effect's handle, and gets the player's number */
    if (cv->ff_effect_type > effect && gsys_IsFFEffectActive(cv->player)) {
        return;
    }
    if (cv->ff_effect != -1) {
        gsys_StopFFEffect(cv->ff_effect);
    }
    cv->ff_effect = gsys_StartFFEffect((uchar)cv->player, &craft_ff_effects[effect]);
    if (cv->ff_effect != -1) {
        cv->ff_effect_type = effect;
    }
}

/* Stops the force-feedback effects of the loaded project (pc_cifr_StopAllEffects), not one that
   craft_StartFFEffect started. */
void __cdecl craft_StopAllFFEffects(void)
{
    pc_cifr_StopAllEffects();
}

/* Passes clip id to the speech queue with the SPEECH_ flags in flags, and sets craft_speech_timer to
   CRAFT_SPEECH_PAUSE. Nothing happens for SPEECH_NO_LINE and for the clip in craft_last_speech. */
void __cdecl craft_PlaySpeech(int id, ushort flags)
{
    if (id == craft_last_speech || id == SPEECH_NO_LINE) {
        return;
    }
    SpeechQueueLine(id, CRAFT_SPEECH_VOLUME, 0.0f, flags);
    craft_speech_timer = CRAFT_SPEECH_PAUSE;
    craft_last_speech = id;
}

/* Passes clip id to the speech queue with the SPEECH_ flags in flags, sets craft_speech_timer to
   CRAFT_SPEECH_PAUSE and returns true. Returns false, and does nothing, for SPEECH_NO_LINE and for a clip
   of craft_speech_once_ids that is marked as played; one that is not gets its mark, whether or not
   the queue then takes it. Any other clip is passed on each time. */
bool __cdecl craft_PlaySpeechOnce(int id, ushort flags)
{
    int i;

    if (id == SPEECH_NO_LINE) {
        return false;
    }
    for (i = 0; i < NUM_SPEECH_ONCE; i++) {
        if (craft_speech_once_ids[i] == id) {
            if (craft_speech_once_played[i] != 0) {
                return false;
            }
            craft_speech_once_played[i] = 1;
            i = NUM_SPEECH_ONCE;
            break;
        }
    }

    /* the level Calamari has no such clip; the first test has dealt with its SPEECH_NO_LINE */
    if (id == SPEECH_LOW_HEALTH_2) {
        SpeechQueueLine(id, 120, 0.0f, flags);
    } else {
        SpeechQueueLine(id, CRAFT_SPEECH_VOLUME, 0.0f, flags);
    }
    craft_speech_timer = CRAFT_SPEECH_PAUSE;
    craft_last_speech = id;
    return true;
}

/* Clears the mark of clip id, so that craft_PlaySpeechOnce plays it once more. Nothing happens for
   SPEECH_NO_LINE and for a clip that is not in craft_speech_once_ids. */
void __cdecl craft_ResetSpeechOnce(int id)
{
    int i;

    if (id == SPEECH_NO_LINE) {
        return;
    }
    for (i = 0; i < NUM_SPEECH_ONCE; i++) {
        if (craft_speech_once_ids[i] == id) {
            craft_speech_once_played[i] = 0;
            i = NUM_SPEECH_ONCE;
            break;
        }
    }
}

/* Counts craft_speech_timer down by dt while it is above 0; the last step can leave it below. cv is
   not used. */
void __cdecl craft_UpdateSpeechTimer(player_craft *cv, float dt)
{
    (void)cv;
    if (craft_speech_timer > 0.0f) {
        craft_speech_timer -= dt;
    }
}

/* Sets the velocity, in units per second, that craft_ApplyExternalVelocity moves the player's craft by
   the next time it runs; it clears the velocity then, so a lasting push is set again each frame. */
void __cdecl craft_SetExternalVelocity(uchar player, hal_vec3 *velocity)
{
    players[player].craft.ext_velocity = *velocity;
}

/* Returns the y of the highest place the craft may fly at (y points down), as craft_PlaceAtStart set
   it. */
float __cdecl craft_GetMinY(void)
{
    return craft_min_y;
}

/* Puts the craft at a start: at the restart point nearest pos when pos is not NULL and the level has
   one in force (craft_FindRestartPoint), else at the level's record "player_StartPosition", and without
   that record 10 above the ground in the middle of the map. The two last ones also set the bounds
   the craft is to stay in, the craft_min_ and craft_max_ globals: the map's in x and z, less a margin on
   each side, and for the height the record's MinY and MaxY where MinY is the smaller, else -15 and 15. At a restart
   point the bounds stay as they are. The craft's placement, its angles and its player's matrix follow
   from the start, and the craft can be targeted again. */
void __cdecl craft_PlaceAtStart(player_craft *cv, hal_vec3 *pos)
{
    l3d_pl_param *start;
    hal_vec3 angles; /* degrees about x, y and z */
    l3d_object *restart;

    start = NULL;
    restart = NULL;
    if (pos != NULL) {
        restart = craft_FindRestartPoint(pos);
    }
    if (pos == NULL || restart == NULL) {
        start = l3d_Find("player_StartPosition");
        if (start != NULL) {
            cv->common.pos.x = start->position.x;
            cv->common.pos.y = start->position.y;
            cv->common.pos.z = start->position.z;
            angles = start->rotation;
            craft_min_x = world_hmap.min_x + start->EdgeMargin;
            craft_max_x = world_hmap.max_x - start->EdgeMargin;
            craft_min_z = world_hmap.min_z + start->EdgeMargin;
            craft_max_z = world_hmap.max_z - start->EdgeMargin;
            if (start->MinY < start->MaxY) {
                craft_min_y = start->MinY;
                craft_max_y = start->MaxY;
            } else {
                craft_min_y = -15.0f;
                craft_max_y = 15.0f;
            }
        } else {
            cv->common.pos.x = (world_hmap.max_x - world_hmap.min_x) / 2.0f + world_hmap.min_x;
            cv->common.pos.z = (world_hmap.max_z - world_hmap.min_z) / 2.0f + world_hmap.min_z;
            cv->common.pos.y = hmap_GetHeight(cv->common.pos.x, cv->common.pos.z, &hmap_reserved, NULL) - 10.0f;
            /* note: a turn of 1 degree about z; (0, 0, 1) looks like a direction, not like angles */
            angles.x = 0.0f;
            angles.y = 0.0f;
            angles.z = 1.0f;
            craft_min_x = world_hmap.min_x + 15.0f;
            craft_max_x = world_hmap.max_x - 15.0f;
            craft_min_z = world_hmap.min_z + 15.0f;
            craft_max_z = world_hmap.max_z - 15.0f;
            craft_min_y = -15.0f;
            craft_max_y = 15.0f;
        }
    } else {
        cv->common.pos.x = restart->position.x;
        cv->common.pos.y = restart->position.y;
        cv->common.pos.z = restart->position.z;
        angles = restart->rotation;
    }

    rsmath_MakeRotationMatrix(&players[cv->player].craft.matrix, 0.0f, 0.0f, 0.0f);
    hal_mtx_RotateX(&players[cv->player].craft.matrix, angles.x);
    hal_mtx_RotateY(&players[cv->player].craft.matrix, angles.y);
    hal_mtx_RotateZ(&players[cv->player].craft.matrix, angles.z);
    players[cv->player].craft.matrix.pos[0] = cv->common.pos.x;
    players[cv->player].craft.matrix.pos[1] = cv->common.pos.y;
    players[cv->player].craft.matrix.pos[2] = cv->common.pos.z;
    obj_common_SetFromMatrix(&cv->common, &players[cv->player].craft.matrix);
    /* the position goes into angles, which is not read again */
    rsmath_DecomposeMatrix(&players[cv->player].craft.matrix, &angles, &cv->angles);
    ai_MakeTargetable(message_GetObject(cv->obj_id));
}

/* Returns the level's restart point nearest pos, of those in force: a point that names a game flag
   needs it set, and one that names a game counter needs it at ValidateCount or more. Returns NULL when
   there is none. */
l3d_object *__cdecl craft_FindRestartPoint(hal_vec3 *pos)
{
    float dist;
    hal_vec3 delta;
    l3d_object *best;
    l3d_object *point;
    uint i;
    float best_dist;

    best_dist = 1.0e7f;
    best = NULL;
    for (i = 0; i < l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
        point = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
        if (point->BaseType == L3D_TYPE_RESTART_POINT) {
            if (point->ValidateFlag != 0 && game_flags[point->ValidateFlag] == 0) {
                continue;
            }
            if (point->ValidateCounter != 0 && game_counters[point->ValidateCounter] < point->ValidateCount) {
                continue;
            }
            delta.x = pos->x - point->position.x;
            delta.y = pos->y - point->position.y;
            delta.z = pos->z - point->position.z;
            dist = hal_vec_Length(&delta);
            if (dist < best_dist) {
                best_dist = dist;
                best = point;
            }
        }
    }
    return best;
}

/* Gives the X-wing, the Y-wing, the Falcon and the Naboo starfighter health back, at a rate that
   takes 180 seconds for the whole of max_health. Not at game_difficulty 3, not for a craft without
   health, and not once craft_warn_health is false: craft_ApplyDamage clears it with its warning of
   low health. */
void __cdecl craft_RegenerateHealth(player_craft *cv, float dt)
{
    if (cv->health <= 0.0f) {
        return;
    }
    if (game_difficulty == 3 || cv->health == cv->max_health) {
        return;
    }
    if (!craft_warn_health) {
        return;
    }
    switch (cv->type) {
    case CRAFT_XWING:
    case CRAFT_YWING:
    case CRAFT_FALCON:
    case CRAFT_NABOO:
        cv->health = cv->max_health / 180.0f * dt + cv->health;
        if (cv->health > cv->max_health) {
            cv->health = cv->max_health;
        }
        break;
    }
}

/* Not in the original, which has it inside craft_Update. Returns the angle by which the jolt hit turns the craft while
   it loses decay in each thirtieth of a second, in a step of that many frames. For a whole frame that is hit less
   decay, as in the original, but never less than 0; short frames add up to nearly the same angle. */
static float craft_GetJoltTurn(float hit, float decay, float frames)
{
    float turn;

    turn = (float)(fabs(hit) - decay * (1.0f + frames) / 2.0f) * frames;
    if (turn < 0.0f) {
        turn = 0.0f;
    }
    return hit < 0.0f ? -turn : turn;
}

/* Moves the player's craft on by dt seconds; the update functions of the craft files call it. It does nothing
   in a cut scene. Otherwise it drains a shield that is below 1 and runs the speech timer; then it stops where
   the free camera steers the view, and leaves a craft that crashes, explodes or is dead to the function for
   that state. A craft in flight turns by the stick's values, its automatic leveling and rolling, the edge of
   the area, the ground and what it collides with, takes the damage of a collision, and moves by its speed
   along its new direction.
   The angles are in degrees: a negative pitch step raises the nose, a positive bank has the craft's x axis
   (column 0 of its matrix) point up. The V-wing and the speeder get their matrix from the three angles. The
   others turn about their own axes in the camera modes cockpit and locked, or with OPTION_CTRL_REL; else
   they turn about the world's y axis and pitch about a level one. The same bit, or the free camera, lets
   KEYFN_ROLL turn the stick's steering into a roll alone. */
void __cdecl craft_Update(player_craft *cv, float dt)
{
    obj_common *common;
    hal_matrix *matrix;
    float frames; /* how many thirtieths of a second dt is */
    float hit_roll_turn;
    float hit_pitch_turn;
    float turn_input;
    float pitch_input;
    float heading;
    float pitch;
    float roll;
    float heading_delta;
    float pitch_delta;
    float roll_delta;
    float stick;
    float pitch_term;
    float bank_pull;
    float bank;
    float bank_target;
    float bank_step;
    float roll_step;
    float level_angle;
    float climb_angle;
    float dot;
    float damage;
    bool x_axis_up;
    bool auto_roll;
    byte contact;
    hal_vec3 v1;
    hal_vec3 v2;
    hal_vec3 down;
    hal_vec3 fwd;
    hal_vec3 flat_side;
    hal_vec3 side;
    hal_vec3 dir;
    hal_vec3 pitch_axis;
    float blend;
    hal_matrix rot_matrix;
    hal_matrix matrix_copy;
    hal_quat rot_quat;

    auto_roll = false;
    x_axis_up = false;
    common = &cv->common;
    bank_pull = 0.0f;
    bank_target = 0.0f;
    bank_step = 0.0f;
    if (game_loop_state == GAME_LOOP_CUT_SCENE)
        return;

    if (cv->shield > 0.0f && cv->shield < 1.0f) {
        cv->shield -= dt;
        if (cv->shield < 0.0f)
            cv->shield = 0.0f;
    }

    if (fabs(axis_values[cv->player][AXISFN_TURN]) > cv->steer_dead_zone) {
        turn_input = axis_values[cv->player][AXISFN_TURN] -
                     (axis_values[cv->player][AXISFN_TURN] > 0.0f ? cv->steer_dead_zone : -cv->steer_dead_zone);
    } else {
        turn_input = 0.0f;
    }
    if (fabs(axis_values[cv->player][AXISFN_PITCH]) > cv->pitch_dead_zone) {
        /* note: a positive value loses the dead zone of the other axis */
        pitch_input = axis_values[cv->player][AXISFN_PITCH] -
                      (axis_values[cv->player][AXISFN_PITCH] > 0.0f ? cv->steer_dead_zone : -cv->pitch_dead_zone);
    } else {
        pitch_input = 0.0f;
    }
    if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT ||
        viewports[cv->player].cam->mode == CAMERA_MODE_LOCKED) {
        turn_input *= 0.85f;
        pitch_input *= 0.85f;
    }
    if (!(current_game.Options[cv->player] & OPTION_LINEAR_STICK)) {
        switch (cv->type) {
        case CRAFT_VWING:
        case CRAFT_SPEEDER:
            break;
        default:
            turn_input = (float)(turn_input * fabs(turn_input));
            pitch_input = (float)(pitch_input * fabs(pitch_input));
            break;
        }
    }

    matrix = &players[cv->player].craft.matrix;
    craft_UpdateSpeechTimer(cv, dt);
    if (game_loop_free_camera && (viewports[cv->player].cam->flags & CAMERA_FREE))
        return;
    if (players[cv->player].craft.flags & PLAYER_CRAFT_CRASHING) {
        craft_UpdateCrash(cv, dt);
        return;
    }
    if (players[cv->player].craft.flags & PLAYER_CRAFT_EXPLODING) {
        craft_UpdateExplosion(cv, dt);
        return;
    }
    if (players[cv->player].craft.flags & PLAYER_CRAFT_DEAD) {
        craft_UpdateDead(cv, dt);
        return;
    }
    if (players[cv->player].craft.flags & PLAYER_CRAFT_RESPAWNING)
        craft_UpdateRespawn(cv, dt);
    craft_RegenerateHealth(cv, dt);

    heading = cv->angles.x;
    pitch = cv->angles.y;
    roll = cv->angles.z;
    heading_delta = 0.0f;
    roll_delta = 0.0f;
    pitch_delta = 0.0f;
    stick = 0.0f;

    v1.x = matrix->rot[0];
    v1.y = matrix->rot[3];
    v1.z = matrix->rot[6];
    v2.x = 0.0f;
    v2.y = -1.0f;
    v2.z = 0.0f;
    dot = hal_vec_Dot(&v1, &v2);
    if (dot > 0.0f)
        x_axis_up = true;

    /* the stick's turn: a roll, and unless the roll control is in effect a change of heading */
    stick = turn_input * cv->stick_gain;
    if (current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) {
        if (controller_IsPressed(cv->player, KEYFN_ROLL) &&
            ((current_game.Options[cv->player] & OPTION_CTRL_REL) || game_loop_free_camera)) {
            roll_delta = stick * cv->roll_rate * cv->bank_gain;
            switch (cv->type) {
            case CRAFT_XWING:
            case CRAFT_FALCON:
                roll_delta *= 1.2f;
                break;
            }
        } else {
            roll_delta -= -stick * cv->roll_rate * cv->bank_gain;
        }
    } else {
        roll_delta -= -stick * cv->roll_rate * cv->bank_gain;
    }
    if (!(current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) ||
        ((current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) &&
         (!controller_IsPressed(cv->player, KEYFN_ROLL) ||
          (!(current_game.Options[cv->player] & OPTION_CTRL_REL) && !game_loop_free_camera)))) {
        stick = turn_input * cv->stick_gain;
        heading_delta -= stick * cv->heading_rate * cv->stick_gain;
        switch (cv->type) {
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_AWING:
        case CRAFT_FALCON:
        case CRAFT_TIE_INTER:
        case CRAFT_T16:
        case CRAFT_NABOO:
            down.x = 0.0f;
            down.y = 1.0f;
            down.z = 0.0f;
            fwd.x = matrix->rot[2];
            fwd.y = matrix->rot[5];
            fwd.z = matrix->rot[8];
            hal_vec_Cross(&flat_side, &down, &fwd);
            hal_vec_Normalize(&flat_side);
            hal_vec_Cross(&down, &fwd, &flat_side);
            hal_vec_Normalize(&down);
            side.x = matrix->rot[0];
            side.y = matrix->rot[3];
            side.z = matrix->rot[6];
            dot = hal_vec_Dot(&side, &down);
            bank = -hal_Asin(dot) * 180.0f / PI;
            if ((current_game.Options[cv->player] & OPTION_CTRL_REL) && fabs(bank) >= cv->max_bank)
                heading_delta *= 0.5f;
            /* a banked craft raises its nose into the turn */
            bank_pull = (float)(fabs(heading_delta) * dt);
            bank_pull = (float)(fabs(bank) / cv->max_bank * (fabs(turn_input) * 2.5) * bank_pull);
            break;
        }
        /* while the craft is still banked against the turn it turns less and rolls faster */
        if (heading_delta < 0.0f) {
            if (x_axis_up) {
                heading_delta *= 0.5f;
                roll_delta *= 1.5f;
            }
        } else if (!x_axis_up) {
            heading_delta *= 0.5f;
            roll_delta *= 1.5f;
        }
    }
    if (!(current_game.Options[cv->player] & OPTION_CTRL_REL) &&
        viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT &&
        viewports[cv->player].cam->mode != CAMERA_MODE_LOCKED) {
        bank_pull = 0.0f;
    }
    if ((x_axis_up && turn_input > 0.0f) || (!x_axis_up && turn_input < 0.0f))
        bank_pull = 0.0f;
    if (controller_IsPressed(cv->player, KEYFN_ROLL) && !(current_game.Options[cv->player] & OPTION_CTRL_REL) &&
        cv->stick_gain > 1.0f) {
        heading_delta *= cv->stick_gain;
    }

    pitch_term = -(pitch_input * cv->stick_gain) * (cv->pitch_rate * cv->stick_gain);
    if (current_game.Options[cv->player] & OPTION_INVERT_PITCH)
        pitch_term = -pitch_term;
    pitch_delta += pitch_term;

    /* what is left of the last hits' jolts. note: the two sums are lost, angles is set again below from the
       angles read above. The jolts take effect through pitch_delta and roll_delta, but craft_auto_level and
       auto_roll replace those below: with auto_roll a roll jolt counts only while the bank is within 0.1
       degrees */
    cv->angles.z += cv->hit_roll;
    /* the original takes the whole decay off in each frame and turns the craft by all that is left, however short
       the frame is */
    frames = frame_time_Frames(dt);
    hit_roll_turn = craft_GetJoltTurn(cv->hit_roll, cv->hit_roll_decay, frames);
    if (cv->hit_roll > 0.0f) {
        cv->hit_roll -= cv->hit_roll_decay * frames;
        if (cv->hit_roll < 0.0f)
            cv->hit_roll = 0.0f;
    } else {
        cv->hit_roll += cv->hit_roll_decay * frames;
        if (cv->hit_roll > 0.0f)
            cv->hit_roll = 0.0f;
    }
    cv->angles.y += cv->hit_pitch;
    hit_pitch_turn = craft_GetJoltTurn(cv->hit_pitch, cv->hit_pitch_decay, frames);
    if (cv->hit_pitch > 0.0f) {
        cv->hit_pitch -= cv->hit_pitch_decay * frames;
        if (cv->hit_pitch < 0.0f)
            cv->hit_pitch = 0.0f;
    } else {
        cv->hit_pitch += cv->hit_pitch_decay * frames;
        if (cv->hit_pitch > 0.0f)
            cv->hit_pitch = 0.0f;
    }

    /* outside the area the stick's steps are not taken. note: the last frame's steps, which have its dt in
       them, stay and are multiplied by dt again */
    if (!(players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS)) {
        cv->heading_delta = heading_delta;
        cv->pitch_delta = pitch_delta;
        cv->roll_delta = roll_delta;
    }
    cv->heading_delta *= dt;
    cv->pitch_delta *= dt;
    cv->roll_delta *= dt;

    /* the angle between the craft's direction and the horizontal, never negative */
    v1.x = matrix->rot[2];
    v1.y = matrix->rot[5];
    v1.z = matrix->rot[8];
    v1.y = 0.0f;
    rsmath_Normalize(&v1);
    v2.x = matrix->rot[2];
    v2.y = matrix->rot[5];
    v2.z = matrix->rot[8];
    level_angle = 90.0f - hal_Asin(hal_vec_Dot(&v1, &v2)) * DEG_PER_RAD;

    /* automatic leveling: with the stick at rest and the roll control not in effect it starts in a climb of more
       than 60 degrees, on Taloraan in a dive too; it ends within half a degree of level, when the stick or the
       roll control is used, in a collision and where craft_UpdateAltitude ends it. Outside the area each frame
       turns it on again, below */
    if (current_game.Options[cv->player] & OPTION_AUTO_LEVEL) {
        if (pitch_input == 0.0f && turn_input == 0.0f &&
            (!controller_IsPressed(cv->player, KEYFN_ROLL) ||
             (!(current_game.Options[cv->player] & OPTION_CTRL_REL) && !game_loop_free_camera))) {
            if (fabs(level_angle) > 60.0) {
                if (matrix->rot[5] < 0.0f)
                    craft_auto_level = true;
                else if (current_game.Level == LEVEL_TALORAAN)
                    craft_auto_level = true;
            }
            if (fabs(level_angle) < 0.5)
                craft_auto_level = false;
        } else {
            craft_auto_level = false;
        }
    } else {
        craft_auto_level = false;
    }

    /* automatic rolling back to a bank of 0: with the stick at rest, but not in a steep climb or dive */
    if ((current_game.Options[cv->player] & OPTION_AUTO_ROLL) && pitch_input == 0.0f && turn_input == 0.0f) {
        if ((current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) &&
            controller_IsPressed(cv->player, KEYFN_ROLL) &&
            ((current_game.Options[cv->player] & OPTION_CTRL_REL) || game_loop_free_camera)) {
            auto_roll = false;
        } else {
            auto_roll = true;
        }
    }
    if (!(current_game.Options[cv->player] & OPTION_CRAFT_ROLLS)) {
        if (pitch_input == 0.0f && turn_input == 0.0f)
            auto_roll = true;
        else
            auto_roll = false;
    }
    if (fabs(level_angle) >= 75.0)
        auto_roll = false;
    if (fabs(level_angle) >= 60.0)
        cv->heading_delta = 0.0f;
    if (fabs(level_angle) >= 45.0)
        bank_pull = (float)((1.0 - (fabs(level_angle) - 45.0) / 45.0) * bank_pull);
    cv->pitch_delta -= bank_pull;

    craft_KeepInBounds(cv, dt);
    craft_UpdateAltitude(cv, dt, &pitch, &heading, &roll, &craft_auto_level, &auto_roll);
    if (players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) {
        craft_auto_level = true;
        auto_roll = true;
    } else if (controller_IsPressed(cv->player, KEYFN_CAMERA_ROTATE)) {
        /* the stick turns the camera, not the craft */
        cv->heading_delta = 0.0f;
        cv->pitch_delta = 0.0f;
        cv->roll_delta = 0.0f;
    }
    cv->pitch_delta += hit_pitch_turn;
    cv->roll_delta += hit_roll_turn;

    down.x = 0.0f;
    down.y = 1.0f;
    down.z = 0.0f;
    fwd.x = matrix->rot[2];
    fwd.y = matrix->rot[5];
    fwd.z = matrix->rot[8];
    hal_vec_Cross(&flat_side, &down, &fwd);
    hal_vec_Normalize(&flat_side);
    hal_vec_Cross(&down, &fwd, &flat_side);
    hal_vec_Normalize(&down);
    side.x = matrix->rot[0];
    side.y = matrix->rot[3];
    side.z = matrix->rot[6];
    dot = hal_vec_Dot(&side, &down);
    bank = -hal_Asin(dot) * 180.0f / PI;

    craft_ApplyExternalVelocity(cv, dt);
    v1 = cv->common.dir;
    switch (collide_UpdateCraft(cv, dt, &pitch, &heading, &roll, &contact)) {
    case COLLIDE_DEFLECTED:
        craft_auto_level = false;
        if (!(current_game.Options[cv->player] & OPTION_INVULNERABLE) &&
            !(players[cv->player].craft.flags & (PLAYER_CRAFT_CRASHING | PLAYER_CRAFT_EXPLODING |
                                                 PLAYER_CRAFT_DEAD | PLAYER_CRAFT_RESPAWNING))) {
            /* the original takes 20 in each frame of contact, however short that is */
            damage = craft_CheckShield(cv) ? 0.0f : 20.0f * frames;
            cv->health -= damage;
            if (cv->health <= 0.0f) {
                if (contact == COLLIDE_KIND_OBJECT) {
                    craft_Explode(cv, contact);
                    craft_PlayDeathSpeech(cv);
                } else {
                    craft_Crash(cv);
                }
                trails_Stop(0);
            } else if (contact == COLLIDE_KIND_OBJECT) {
                craft_PlayCollisionSound(cv, true);
                pc_cifr_PlayEffect(EFFECT_OBJECT_COLLISION, -1, -1, -1, 0);
            } else {
                /* the more the ground turned the craft, the stronger: a gain of 85 and more */
                dot = hal_vec_Dot(&v1, &cv->common.dir);
                pc_cifr_PlayEffect(EFFECT_GROUND_COLLISION, (int)(100.0f - 15.0f * dot), -1, -1, 0);
                craft_PlayCollisionSound(cv, false);
            }
        }
        break;
    case COLLIDE_STOPPED:
        craft_auto_level = false;
        craft_PlayCrashSound(cv);
        if (!(current_game.Options[cv->player] & OPTION_INVULNERABLE) &&
            !(players[cv->player].craft.flags & (PLAYER_CRAFT_CRASHING | PLAYER_CRAFT_EXPLODING |
                                                 PLAYER_CRAFT_DEAD | PLAYER_CRAFT_RESPAWNING))) {
            if (contact == COLLIDE_KIND_OBJECT) {
                craft_PlayCollisionSound(cv, true);
            } else {
                craft_PlayCollisionSound(cv, false);
                craft_LevelOnGround(cv);
            }
            craft_Explode(cv, contact);
            craft_PlayDeathSpeech(cv);
            trails_Stop(0);
            obj_common_Orthonormalize(&cv->common);
        }
        break;
    }

    if (cv->common.down.y < 0.0f)
        bank = x_axis_up ? 180.0f - bank : -180.0f - bank;
    roll_step = -bank * cv->roll_level_rate;
    roll_step *= dt;
    if (auto_roll && fabs(bank) > 0.1f)
        cv->roll_delta = roll_step;
    if (players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS)
        cv->roll_delta = roll_step;
    if (craft_auto_level) {
        v1.x = matrix->rot[2];
        v1.y = matrix->rot[5];
        v1.z = matrix->rot[8];
        v1.y = 0.0f;
        rsmath_Normalize(&v1);
        v2.x = matrix->rot[2];
        v2.y = matrix->rot[5];
        v2.z = matrix->rot[8];
        level_angle = 90.0f - hal_Asin(hal_vec_Dot(&v1, &v2)) * DEG_PER_RAD;
        if (cv->common.dir.y < 0.0f)
            cv->pitch_delta = level_angle * cv->pitch_level_rate * dt;
        else
            cv->pitch_delta = -level_angle * cv->pitch_level_rate * dt;
    }

    /* unless the roll control is in effect, the stick asks for a bank: roll toward it, the slower the nearer */
    bank_target = bank + cv->roll_delta;
    if ((!controller_IsPressed(cv->player, KEYFN_ROLL) ||
         (!(current_game.Options[cv->player] & OPTION_CTRL_REL) && !game_loop_free_camera)) &&
        (current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) &&
        !(players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) &&
        !controller_IsPressed(cv->player, KEYFN_CAMERA_ROTATE) && fabs(matrix->rot[5]) < 0.4f &&
        /* note: fabs gets the comparison, not the axis value: only a positive value of 0.5 or more fails */
        fabs((float)(axis_values[cv->player][AXISFN_PITCH] < 0.5f)) != 0.0) {
        bank_target = -turn_input * cv->max_bank * cv->bank_gain;
        if (turn_input != 0.0f) {
            bank_step = (float)(fabs(bank_target - bank) * dt);
            if (fabs(cv->roll_delta) > bank_step)
                cv->roll_delta = bank_step;
            cv->roll_delta = (float)fabs(cv->roll_delta);
            /* note: both branches do the same */
            if (bank_target > 0.0f) {
                if (bank > bank_target)
                    cv->roll_delta = -cv->roll_delta;
            } else {
                if (bank > bank_target)
                    cv->roll_delta = -cv->roll_delta;
            }
        }
    }
    /* a bank that would pass max_bank on the side of the turn goes toward max_bank instead */
    if ((!(current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) ||
         (!(players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) &&
          (!controller_IsPressed(cv->player, KEYFN_ROLL) ||
           (!(current_game.Options[cv->player] & OPTION_CTRL_REL) && !game_loop_free_camera)) &&
          !auto_roll)) &&
        fabs(bank_target) >= cv->max_bank &&
        ((x_axis_up && turn_input < 0.0f) || (!x_axis_up && turn_input > 0.0f)) &&
        (!(current_game.Options[cv->player] & OPTION_CRAFT_ROLLS) || fabs(matrix->rot[5]) < 0.3f)) {
        if (x_axis_up)
            cv->roll_delta = (float)((cv->max_bank - fabs(bank)) * dt);
        else
            cv->roll_delta = (float)(-(cv->max_bank - fabs(bank)) * dt);
    }

    /* the original drops a turn below 0.1 degrees a frame: 3 degrees a second at 30 frames a second, but 14 at 143,
       so that the craft did not follow a gentle push of the stick */
    if (fabs(cv->heading_delta) < 0.1f * frames)
        cv->heading_delta = 0.0f;
    if (fabs(cv->pitch_delta) < 0.1f * frames)
        cv->pitch_delta = 0.0f;
    if (fabs(cv->roll_delta) < 0.1f * frames)
        cv->roll_delta = 0.0f;
    /* note: the three remainders are thrown away, so the angles are not kept within 180 degrees */
    cv->angles.x = heading + cv->heading_delta;
    fmod(cv->angles.x, 180.0);
    cv->angles.y = pitch + cv->pitch_delta;
    fmod(cv->angles.y, 180.0);
    cv->angles.z = roll + cv->roll_delta;
    fmod(cv->angles.z, 180.0);

    /* beyond max_pitch, up or down, the craft gets no steeper */
    v1.x = matrix->rot[2];
    v1.y = matrix->rot[5];
    v1.z = matrix->rot[8];
    v2.x = 0.0f;
    v2.y = -1.0f;
    v2.z = 0.0f;
    climb_angle = hal_Asin(hal_vec_Dot(&v1, &v2)) * DEG_PER_RAD;
    if (climb_angle > cv->max_pitch && cv->pitch_delta < 0.0f) {
        cv->pitch_delta = 0.0f;
        cv->angles.y = pitch;
    }
    if (-cv->max_pitch > climb_angle && cv->pitch_delta > 0.0f) {
        cv->pitch_delta = 0.0f;
        cv->angles.y = pitch;
    }

    switch (cv->type) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        rsmath_MakeRotationMatrix(matrix, cv->angles.x, cv->angles.y, 0.0f);
        break;
    case CRAFT_XWING:
    case CRAFT_YWING:
    case CRAFT_AWING:
    case CRAFT_FALCON:
    case CRAFT_TIE_INTER:
    case CRAFT_T16:
    case CRAFT_NABOO:
        if (!(current_game.Options[cv->player] & OPTION_CTRL_REL) &&
            viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT &&
            viewports[cv->player].cam->mode != CAMERA_MODE_LOCKED) {
            /* pitch about the horizontal axis across the direction; near the vertical, where that axis gets
               short, about the craft's own x axis, with a blend of the two between */
            pitch_axis.x = matrix->rot[8];
            pitch_axis.y = 0.0f;
            pitch_axis.z = -matrix->rot[2];
            blend = pitch_axis.x * pitch_axis.x + pitch_axis.z * pitch_axis.z;
            if (blend < 0.25f) {
                if (blend > 0.15f) {
                    blend = (blend - 0.15f) / (0.25f - 0.15f);
                    if (matrix->rot[4] < 0.0f) {
                        pitch_axis.x = -pitch_axis.x;
                        pitch_axis.y = -pitch_axis.y;
                        pitch_axis.z = -pitch_axis.z;
                    }
                    pitch_axis.x = blend * pitch_axis.x + (1.0f - blend) * matrix->rot[0];
                    pitch_axis.y = blend * pitch_axis.y + (1.0f - blend) * matrix->rot[3];
                    pitch_axis.z = blend * pitch_axis.z + (1.0f - blend) * matrix->rot[6];
                } else {
                    pitch_axis.x = matrix->rot[0];
                    pitch_axis.y = matrix->rot[3];
                    pitch_axis.z = matrix->rot[6];
                }
            } else if (matrix->rot[4] < 0.0f) {
                pitch_axis.x = -pitch_axis.x;
                pitch_axis.y = -pitch_axis.y;
                pitch_axis.z = -pitch_axis.z;
                /* upside down: pitch on, over the top or through the bottom, until the craft is upright */
                if (!(players[cv->player].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) &&
                    !(players[cv->player].craft.flags & PLAYER_CRAFT_LOOPING)) {
                    cv->flags |= PLAYER_CRAFT_LOOPING;
                    if (cv->common.dir.y < 0.0f)
                        cv->loop_pitch_delta = -6.0f;
                    else
                        cv->loop_pitch_delta = 6.0f;
                }
            }
            if (players[cv->player].craft.flags & PLAYER_CRAFT_LOOPING) {
                if (!auto_roll) {
                    /* turn the craft's x axis toward the horizontal, by 180 degrees a second at most */
                    hal_vec3 lat;
                    hal_vec3 flat_lat;
                    hal_vec3 level_axis;
                    hal_vec3 vec;
                    hal_quat level_quat;
                    float lat_angle;
                    float max_turn;

                    hal_vec_Cross(&lat, &cv->common.down, &cv->common.dir);
                    flat_lat.x = lat.x;
                    flat_lat.y = 0.0f;
                    flat_lat.z = lat.z;
                    hal_vec_Normalize(&flat_lat);
                    lat_angle = hal_Acos(hal_vec_Dot(&lat, &flat_lat)) * RAD_TO_DEG;
                    hal_vec_Cross(&level_axis, &lat, &flat_lat);
                    max_turn = 180.0f * dt;
                    hal_quat_SetAxisAngleNormalized(&level_quat, &level_axis,
                                                    max_turn > lat_angle ? lat_angle : max_turn);
                    vec = cv->common.dir;
                    hal_quat_RotateVector(&level_quat, &vec, &cv->common.dir);
                    vec = cv->common.down;
                    hal_quat_RotateVector(&level_quat, &vec, &cv->common.down);
                    vec = cv->common.vel;
                    hal_quat_RotateVector(&level_quat, &vec, &cv->common.vel);
                    obj_common_MakeMatrix(matrix, &cv->common, 1.0f);
                    cv->roll_delta = 0.0f;
                }
                cv->heading_delta = 0.0f;
                /* the original turns by the whole step in each frame, whatever dt is */
                cv->pitch_delta = cv->loop_pitch_delta * frames;
                if (cv->common.down.y > 0.0f)
                    cv->flags &= ~PLAYER_CRAFT_LOOPING;
            }
            hal_mtx_SetRotateZ(&rot_matrix, -cv->roll_delta);
            matrix_copy = *matrix;
            hal_mtx_Multiply(&matrix_copy, &rot_matrix, matrix);
            hal_quat_SetAxisAngleNormalized(&rot_quat, &pitch_axis, -cv->pitch_delta);
            hal_mtx_RotateQuat(matrix, &rot_quat);
            hal_quat_SetCardinalAxisAngle(&rot_quat, CARDINAL_AXIS_Y, -cv->heading_delta);
            hal_mtx_RotateQuat(matrix, &rot_quat);
        } else {
            rsmath_MakeRotationMatrix(&rot_matrix, cv->heading_delta, cv->pitch_delta, cv->roll_delta);
            hal_mtx_Multiply(matrix, &rot_matrix, matrix);
        }
        break;
    default:
        rsmath_MakeRotationMatrix(&rot_matrix, cv->heading_delta, cv->pitch_delta, cv->roll_delta);
        hal_mtx_Multiply(matrix, &rot_matrix, matrix);
        break;
    }
    switch (cv->type) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        rsmath_MakeRotationMatrix(&rot_matrix, 0.0f, 0.0f, cv->angles.z);
        hal_mtx_Multiply(matrix, &rot_matrix, matrix);
        break;
    }

    dir.x = matrix->rot[2];
    dir.y = matrix->rot[5];
    dir.z = matrix->rot[8];
    rsmath_Normalize(&dir);
    common->vel.x = cv->speed * dir.x;
    common->vel.y = cv->speed * dir.y;
    common->vel.z = cv->speed * dir.z;
    common->dir = dir;
    trigger_UpdateSpheres(common, dt, cv->spheres);
    rsmath_AddScaledVec(&common->pos, &common->pos, dt, &common->vel);
    common->down.x = matrix->rot[1];
    common->down.y = matrix->rot[4];
    common->down.z = matrix->rot[7];
    craft_UpdateMatrix(cv);
}

/* Plays the sound of a collision at the craft: with an object when hit_object is set, else with the ground. */
void __cdecl craft_PlayCollisionSound(player_craft *cv, bool hit_object)
{
    if (!hit_object) {
        sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 24.0f, 0.2f, 0, FX_IMPACT, 115, 40);
    } else {
        sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 20.0f, 0.2f, 0, FX_CRAFT_HIT_OBJECT, 122, 40);
    }
}

/* Plays the sound of a collision that stopped the craft, at the craft. */
void __cdecl craft_PlayCrashSound(player_craft *cv)
{
    sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 24.0f, 0.5f, 0, FX_EXPLOSION, 126, 50);
}

/* Sets PLAYER_CRAFT_OUT_OF_BOUNDS while the craft is outside the flyable area (craft_min_x to craft_max_x,
   craft_min_z to craft_max_z), and clears it inside. Outside, the craft's heading_delta becomes a turn
   toward game_world_center, of the angle to it times dt, unless the craft heads for that point to within
   5 degrees or banks by 10 degrees or more: then heading_delta stays as it is. */
void __cdecl craft_KeepInBounds(player_craft *cv, float dt)
{
    obj_common *common;
    hal_matrix *matrix;
    hal_vec3 a;
    hal_vec3 b;
    float outside;
    float bank;
    float dot;
    float cross;
    float angle;

    common = &cv->common;
    outside = 0.0f;
    if (common->pos.x < craft_min_x) {
        outside = craft_min_x - common->pos.x;
    }
    if (common->pos.x > craft_max_x) {
        outside = common->pos.x - craft_max_x;
    }
    if (common->pos.z < craft_min_z) {
        outside = craft_min_z - common->pos.z;
    }
    if (common->pos.z > craft_max_z) {
        outside = common->pos.z - craft_max_z;
    }

    /* the bank: how far the craft's x axis is from level, in degrees */
    matrix = &players[cv->player].craft.matrix;
    a.x = matrix->rot[0];
    a.y = matrix->rot[3];
    a.z = matrix->rot[6];
    b.x = 0.0f;
    b.y = -1.0f;
    b.z = 0.0f;
    bank = hal_vec_Dot(&a, &b);
    bank = (float)fabs(hal_Asin(bank) * DEG_PER_RAD);

    if (outside > 0.0f) {
        cv->flags |= PLAYER_CRAFT_OUT_OF_BOUNDS;
        /* a: the way to the center, b: the craft's direction, both level */
        a.x = game_world_center.x - common->pos.x;
        a.y = game_world_center.y - common->pos.y;
        a.z = game_world_center.z - common->pos.z;
        a.y = 0.0f;
        rsmath_Normalize(&a);
        b = common->dir;
        b.y = 0.0f;
        rsmath_Normalize(&b);
        dot = hal_vec_Dot(&b, &a);
        cross = a.x * b.z - a.z * b.x;
        /* 0.9961946: the cosine of 5 degrees */
        if (dot < 0.9961946f && bank < 10.0f) {
            angle = 90.0f - hal_Asin(dot) * DEG_PER_RAD;
            if (cross < 0.0f) {
                cv->heading_delta = angle * dt;
            } else {
                cv->heading_delta = -(angle * dt);
            }
        }
    } else {
        cv->flags &= ~PLAYER_CRAFT_OUT_OF_BOUNDS;
    }
}

/* Queues one of three clips at random, the third twice as often as each other: SPEECH_WE00R42b and the two
   behind it in LEVEL_CALAMARI, SPEECH_LU00R23d and the two behind it in the other levels. The clip cuts off
   what is being said, except once after craft_SelfDestruct has set craft_selfdestruct_speech, and locks the
   queue behind it. cv is not used. */
void __cdecl craft_PlayDeathSpeech(player_craft *cv)
{
    ushort flags;
    int choice;

    (void)cv;
    flags = SPEECH_LOCK | SPEECH_INTERRUPT;
    choice = rand() & 3;
    if (choice > 2) {
        choice = 2;
    }
    if (craft_selfdestruct_speech != 0) {
        flags &= ~SPEECH_INTERRUPT;
        craft_selfdestruct_speech = 0;
    }
    SpeechQueueLine((current_game.Level == LEVEL_CALAMARI ? SPEECH_WE00R42b : SPEECH_LU00R23d) + choice, CRAFT_SPEECH_VOLUME, 0.0f, flags);
}

/* Moves the craft by its external velocity (craft_SetExternalVelocity) for dt seconds and sets that
   velocity to 0, so that it counts for one call. While there is one, EFFECT_DEV_SUCK plays; for the four
   thirtieths of a second after it the effect plays with a gain of 40, 30, 20 and 10, then it stops. */
void __cdecl craft_ApplyExternalVelocity(player_craft *cv, float dt)
{
    float speed;

    cv->common.pos.x += cv->ext_velocity.x * dt;
    cv->common.pos.y += cv->ext_velocity.y * dt;
    cv->common.pos.z += cv->ext_velocity.z * dt;
    if (cv->ext_velocity.x != 0.0f || cv->ext_velocity.y != 0.0f || cv->ext_velocity.z != 0.0f) {
        speed = hal_vec_Length(&cv->ext_velocity);
        craft_extvel_ff_level = 40;
        /* note: the slower the pull, the stronger the effect */
        if (speed < 0.4) {
            pc_cifr_PlayEffect(EFFECT_DEV_SUCK, 100, -1, -1, 0);
        } else if (speed < 0.8) {
            pc_cifr_PlayEffect(EFFECT_DEV_SUCK, 80, -1, -1, 0);
        } else {
            pc_cifr_PlayEffect(EFFECT_DEV_SUCK, 60, -1, -1, 0);
        }
    } else if (craft_extvel_ff_level != 0) {
        pc_cifr_PlayEffect(EFFECT_DEV_SUCK, craft_extvel_ff_level, -1, -1, 0);
        /* the original takes 10 off in each frame */
        craft_extvel_ff_level -= 10 * frame_time_Count(dt);
        if (craft_extvel_ff_level <= 0) {
            craft_extvel_ff_level = 0;
            pc_cifr_StopEffectById(EFFECT_DEV_SUCK);
        }
    }
    cv->ext_velocity.x = cv->ext_velocity.y = cv->ext_velocity.z = 0.0f;
}

/* The part of the craft's update that depends on its height. pitch, heading and roll are the craft's angles
   in degrees; heading is only read.
   - Near the ground the craft leaves a wake (not in the cockpit view) and has the wake sound.
   - Within 2.5 of its greatest height a climbing craft is turned toward level, and one above that height is
     brought back by half of what it is over in 1/30 second. The greatest height is that of craft_min_y, and for
     the V-wing and the speeder also max_altitude above the ground.
   - The V-wing and the speeder close to the ground take on the ground's slope, the more the lower they are:
     *pitch while player 0's pitch axis is not below -0.2, *roll while the turn axis is within 0.2 of 0.
     *auto_level becomes false with the first, *auto_roll with the second. At near_dist and lower they are lifted.
   - Of the others, a diving craft is turned too, but only when it is more than 2.5 below the height of
     craft_max_y (see the note there).
   At the end the craft's position goes into its player's matrix. */
void __cdecl craft_UpdateAltitude(player_craft *cv, float dt, float *pitch, float *heading, float *roll,
                                  bool *auto_level, bool *auto_roll)
{
    hal_vec3 spray_offset;
    float altitude;
    float wake_width;
    float wake_height;
    float spray_size;
    float share;
    float min_height;
    float max_height;
    float ground_height; /* set, and read, for the V-wing and the speeder alone */
    float ahead;
    float blend;
    float ground_dist;
    float near_dist;
    float far_dist;
    hal_vec3 probe;
    hal_vec3 vec;
    hal_vec3 axis;
    hal_quat rot;
    float angle;
    float slope_pitch;
    float far_pitch;
    float slope_roll;
    float far_roll;
    float old_z;
    ray_hit hits[2]; /* the ground where the craft is after this step, and after ten */
    uint i;

    spray_offset.x = 0.0f;
    spray_offset.y = 0.0f;
    spray_offset.z = 0.0f;
    craft_UpdateWakeSound(cv);
    altitude = hmap_GetHeight(cv->common.pos.x, cv->common.pos.z, &hmap_reserved, NULL) - cv->common.pos.y;
    wake_width = 0.4f;
    wake_height = 0.2f;
    spray_size = 0.7f;
    switch (cv->type) {
    case CRAFT_XWING:
        break;
    case CRAFT_AWING:
        wake_width = 0.2f;
        break;
    case CRAFT_VWING:
        wake_height = 0.3f;
        break;
    case CRAFT_SPEEDER:
        wake_height = 0.25f;
        wake_width = -0.2f;
        spray_size = 0.2f;
        if (altitude < wake_height) {
            if (viewports[0].cam->mode != CAMERA_MODE_COCKPIT) {
                sfx_jens_CreateCraftWake(cv->obj_id, &cv->common, wake_width, 4.0f, -85.0f, 0.05f, 0.2f,
                                         &spray_offset, spray_size);
            }
            craft_StartWakeSound(cv);
        } else {
            craft_StopWakeSound(cv);
        }
        /* note: meant to keep the common wake below from the speeder, but its other branch also stops the
           sound just started */
        wake_height = -10.0f;
        break;
    case CRAFT_FALCON:
        wake_height = 0.4f;
        wake_width = 1.0f;
        spray_size = 1.8f;
        break;
    case CRAFT_TIE_INTER:
        wake_width = 0.2f;
        spray_size = 0.5f;
        break;
    case CRAFT_T16:
        wake_width = 0.5f;
        wake_height = 0.4f;
        spray_size = 1.0f;
        break;
    case CRAFT_NABOO:
        wake_width = 0.2f;
        spray_size = 0.2f;
        break;
    default:
        break;
    }
    if (altitude < wake_height) {
        if (viewports[0].cam->mode != CAMERA_MODE_COCKPIT) {
            sfx_jens_CreateCraftWake(cv->obj_id, &cv->common, wake_width, 10.0f, 60.0f, 0.2f, 0.5f,
                                     &spray_offset, spray_size);
        }
        craft_StartWakeSound(cv);
    } else {
        craft_StopWakeSound(cv);
    }

    /* y points down, so heights are negated y's */
    switch (cv->type) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        ahead = cv->speed * dt;
        probe.x = cv->common.dir.x * ahead + cv->common.pos.x;
        probe.y = cv->common.dir.y * ahead + cv->common.pos.y;
        probe.z = cv->common.dir.z * ahead + cv->common.pos.z;
        ground_height = -hmap_GetHeightSmooth(probe.x, probe.z, &hmap_reserved, &hits[0]);
        min_height = -craft_max_y;
        max_height = cv->max_altitude + ground_height;
        if (-craft_min_y < max_height) {
            max_height = -craft_min_y;
        }
        cv->height = -cv->common.pos.y;
        /* how far it gets in a third of a second; in the original in ten frames, so less with short ones */
        ahead = cv->speed / 3.0f;
        probe.x = cv->common.dir.x * ahead + cv->common.pos.x;
        probe.y = cv->common.dir.y * ahead + cv->common.pos.y;
        probe.z = cv->common.dir.z * ahead + cv->common.pos.z;
        hmap_GetHeightSmooth(probe.x, probe.z, &hmap_reserved, &hits[1]);
        break;
    default:
        min_height = -craft_max_y;
        max_height = -craft_min_y;
        cv->height = -cv->common.pos.y;
        break;
    }

    if (max_height - 2.5f <= cv->height) {
        /* blend: 1 at 2.5 below the greatest height, 0 at it and above */
        if (cv->height < max_height) {
            blend = 1.0f - (cv->height - (max_height - 2.5f)) / 2.5f;
        } else {
            blend = 0.0f;
        }
        if (cv->common.dir.y < 0.0f && cv->speed > 0.0f) {
            vec = cv->common.dir;
            /* the original multiplies both this and *pitch by blend in each frame */
            cv->common.dir.y *= frame_time_Keep(blend, dt);
            hal_vec_Normalize(&cv->common.dir);
            hal_vec_Cross(&axis, &vec, &cv->common.dir);
            angle = hal_Acos(hal_vec_Dot(&vec, &cv->common.dir)) * RAD_TO_DEG;
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &vec, &cv->common.dir);
            vec = cv->common.down;
            hal_quat_RotateVector(&rot, &vec, &cv->common.down);
            *pitch *= frame_time_Keep(blend, dt);
            if (cv->pitch_delta < 0.0f) {
                cv->pitch_delta *= blend;
            }
        }
        if (blend == 0.0f) {
            cv->common.pos.y += (cv->height - max_height) * frame_time_Share(0.5f, dt); /* the original: half in each frame */
        }
    } else if (cv->type == CRAFT_SPEEDER || cv->type == CRAFT_VWING) {
        ground_dist = -ground_height - cv->common.pos.y;
        if (cv->type == CRAFT_SPEEDER) {
            far_dist = 0.5f;
            near_dist = 0.25f;
        } else {
            far_dist = 0.7f;
            near_dist = 0.35f;
        }
        if (ground_dist <= far_dist) {
            /* blend: how much the slope counts, 0 at far_dist and 1 at near_dist and below */
            if (ground_dist > near_dist) {
                blend = (far_dist - ground_dist) / (far_dist - near_dist);
            } else {
                blend = 1.0f;
            }
            if (cv->ground_normals_set) {
                for (i = 0; i < 2; i++) {
                    STEP_TOWARD(cv->ground_normals[i].x, hits[i].normal.x, dt * 0.5f)
                    STEP_TOWARD(cv->ground_normals[i].y, hits[i].normal.y, dt * 0.5f)
                    STEP_TOWARD(cv->ground_normals[i].z, hits[i].normal.z, dt * 0.5f)
                    hal_vec_Normalize(&cv->ground_normals[i]);
                }
            } else {
                cv->ground_normals[0] = hits[0].normal;
                cv->ground_normals[1] = hits[1].normal;
                cv->ground_normals_set = true;
            }

            /* the slopes along the heading, then across it, in degrees */
            vec.x = (float)sin(*heading * -DEG_TO_RAD);
            vec.y = 0.0f;
            vec.z = (float)cos(*heading * -DEG_TO_RAD);
            slope_pitch = -hal_Asin(hal_vec_Dot(&cv->ground_normals[0], &vec)) * RAD_TO_DEG;
            far_pitch = -hal_Asin(hal_vec_Dot(&cv->ground_normals[1], &vec)) * RAD_TO_DEG;
            old_z = vec.z;
            vec.z = -vec.x;
            vec.x = old_z;
            slope_roll = -hal_Asin(hal_vec_Dot(&cv->ground_normals[0], &vec)) * RAD_TO_DEG;
            far_roll = -hal_Asin(hal_vec_Dot(&cv->ground_normals[1], &vec)) * RAD_TO_DEG;
            slope_pitch = 0.6f * slope_pitch + 0.4f * far_pitch;
            slope_roll = -(0.6f * slope_roll + 0.4f * far_roll);

            if (cv->pitch_delta > 0.0f) {
                cv->pitch_delta = 0.0f;
            }
            if (axis_values[0][AXISFN_PITCH] < -0.2f) {
                craft_slope_pitch_blend = 0.0f;
            } else {
                if (craft_slope_pitch_blend != blend) {
                    if (craft_slope_pitch_blend < blend) {
                        craft_slope_pitch_blend += dt * 1.25f;
                        if (craft_slope_pitch_blend > blend) {
                            craft_slope_pitch_blend = blend;
                        }
                    } else {
                        craft_slope_pitch_blend -= dt * 1.25f;
                        if (craft_slope_pitch_blend < blend) {
                            craft_slope_pitch_blend = blend;
                        }
                    }
                }
                *auto_level = false;
                /* the original takes the part craft_slope_pitch_blend of the way in each frame; so for the roll */
                share = frame_time_Share(craft_slope_pitch_blend, dt);
                *pitch = slope_pitch * share + (1.0f - share) * *pitch;
            }
            if (fabs(axis_values[0][AXISFN_TURN]) > 0.2f) {
                craft_slope_roll_blend = 0.0f;
            } else {
                if (craft_slope_roll_blend != blend) {
                    if (craft_slope_roll_blend < blend) {
                        craft_slope_roll_blend += dt * 1.0f;
                        if (craft_slope_roll_blend > blend) {
                            craft_slope_roll_blend = blend;
                        }
                    } else {
                        craft_slope_roll_blend -= dt * 1.0f;
                        if (craft_slope_roll_blend < blend) {
                            craft_slope_roll_blend = blend;
                        }
                    }
                }
                *auto_roll = false;
                share = frame_time_Share(craft_slope_roll_blend, dt);
                *roll = slope_roll * share + (1.0f - share) * *roll;
            }
            if (blend == 1.0f) {
                cv->common.pos.y -= (near_dist - ground_dist) * frame_time_Share(0.5f, dt); /* the original: half in each frame */
            }
        }
    } else if (min_height - 2.5f > cv->height) {
        /* note: this starts 2.5 below the least height, not above it, so the first test always holds and
           blend is below 0: a diving craft's dir.y and pitch, and a pitch_delta above 0, change their signs,
           and the lift for a blend of 0 is never given */
        if (cv->height < min_height) {
            blend = 1.0f - (min_height - cv->height) / 2.5f;
        } else {
            blend = 0.0f;
        }
        if (cv->common.dir.y > 0.0f && cv->speed > 0.0f) {
            vec = cv->common.dir;
            cv->common.dir.y *= blend;
            hal_vec_Normalize(&cv->common.dir);
            hal_vec_Cross(&axis, &vec, &cv->common.dir);
            angle = hal_Acos(hal_vec_Dot(&vec, &cv->common.dir)) * RAD_TO_DEG;
            hal_quat_SetAxisAngleNormalized(&rot, &axis, angle);
            hal_quat_RotateVector(&rot, &vec, &cv->common.dir);
            vec = cv->common.down;
            hal_quat_RotateVector(&rot, &vec, &cv->common.down);
            *pitch *= blend;
            if (cv->pitch_delta > 0.0f) {
                cv->pitch_delta *= blend;
            }
        }
        if (blend == 0.0f) {
            cv->common.pos.y -= (cv->height - min_height) * 0.5f;
        }
    }

    players[cv->player].craft.matrix.pos[0] = cv->common.pos.x;
    players[cv->player].craft.matrix.pos[1] = cv->common.pos.y;
    players[cv->player].craft.matrix.pos[2] = cv->common.pos.z;
}

/* Starts the craft's looping wake sound, one for liquid or one for land by what is below the craft now.
   Nothing happens when it plays already, while the game is not in GAME_LOOP_PLAYING, or when the player's
   craft is not alive. */
void __cdecl craft_StartWakeSound(player_craft *cv)
{
    int liquid;

    if (cv->wake_snd_on || game_loop_state != GAME_LOOP_PLAYING) {
        return;
    }
    if (!(players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE)) {
        return;
    }
    cv->wake_snd_on = true;
    liquid = hmap_IsLiquid(cv->common.pos.x, cv->common.pos.z, &hmap_reserved);
    if (liquid != 1) {
        sndAddEmitter(&cv->wake_snd, &cv->common.pos.x, &cv->common.vel.x, 18.0f, 0.6f,
                      SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                      FX_WAKE_LAND, 125, 80);
    } else {
        sndAddEmitter(&cv->wake_snd, &cv->common.pos.x, &cv->common.vel.x, 18.0f, 0.6f,
                      SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX,
                      FX_WAKE_LIQUID, 125, 80);
    }
}

/* Moves the wake sound with the craft, when it plays, the game is in GAME_LOOP_PLAYING and the player's craft
   is alive. */
void __cdecl craft_UpdateWakeSound(player_craft *cv)
{
    if (!cv->wake_snd_on || game_loop_state != GAME_LOOP_PLAYING) {
        return;
    }
    if (!(players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE)) {
        return;
    }
    /* note: the craft's direction, where craft_StartWakeSound gives its velocity */
    sndUpdateEmitter(&cv->wake_snd, &cv->common.pos.x, &cv->common.dir.x, 125);
}

/* Puts the craft's position into its player's matrix, and that matrix, scaled for the model, into the root
   part of the craft's model; then copies the craft's heading, pitch and roll into the player's hpr. The
   matrix's rotation has to be up to date. */
void __cdecl craft_UpdateMatrix(player_craft *cv)
{
    hal_matrix *matrix;
    hal_matrix scale;

    matrix = &players[cv->player].craft.matrix;
    matrix->pos[0] = cv->common.pos.x;
    matrix->pos[1] = cv->common.pos.y;
    matrix->pos[2] = cv->common.pos.z;
    switch (cv->type) {
    case CRAFT_FALCON:
        hal_mtx_SetScale(&scale, 0.021875f, 0.021875f, 0.021875f);
        break;
    default:
        hal_mtx_SetScale(&scale, 0.0125f, 0.0125f, 0.0125f);
        break;
    }
    hal_mtx_Multiply(matrix, &scale, &cv->inst->parts[0].matrix);
    players[cv->player].craft.hpr = cv->angles;
}

/* Blows the craft up, unless the player's craft is exploding or dead already: it is hidden, no longer
   alive or a target, its health is 0, its wake sound stops, and craft_UpdateExplosion has half a second to run.
   The view goes to the explosion camera, unless it is that of SPECIAL_CAMERA_CRASH already or on its way
   there. With hit_ground over liquid there is a column of water, else a flash, two shock waves and 2 to 4
   explosions; 10 to 14 pieces of debris fly off in both cases. */
void __cdecl craft_Explode(player_craft *cv, bool hit_ground)
{
    hal_rgba color;
    camera *cam;
    hal_vec3 cam_to_craft;
    float cam_dist;
    hal_vec3 debris_pos;
    hal_vec3 debris_vel;
    float life;
    float size;
    float rate;
    int count;
    int i;

    color.r = 156;
    color.g = 82;
    color.b = 16;
    color.a = 255;
    if ((players[cv->player].craft.flags & PLAYER_CRAFT_EXPLODING)
        || (players[cv->player].craft.flags & PLAYER_CRAFT_DEAD)) {
        return;
    }
    weapons2_Stop();
    speeder_EndTow();
    craft_StopEffects(cv);
    cv->node = message_AllocNode(NULL);
    craft_KeepAboveGround(cv);
    game_loop_flags |= GAME_LOOP_NO_HUD;
    cv->flags &= ~(PLAYER_CRAFT_ALIVE | PLAYER_CRAFT_CRASHING);
    cv->flags |= PLAYER_CRAFT_HIDDEN | PLAYER_CRAFT_NO_SHADOW | PLAYER_CRAFT_EXPLODING;
    cv->state_timer = 0.5f;
    cv->common.vel.y = 0.0f;
    ai_MakeUntargetable(message_GetObject(cv->obj_id));
    cv->hit_roll_decay = 0.0f;

    cam = viewports[cv->player].cam;
    cam_to_craft.x = cv->common.pos.x - cam->pos.x;
    cam_to_craft.y = cv->common.pos.y - cam->pos.y;
    cam_to_craft.z = cv->common.pos.z - cam->pos.z;
    cam_dist = hal_vec_Length(&cam_to_craft);
    /* note: the tests of the mode and the distance change nothing: the last branch starts the camera for every
       other view that is not a special camera's too */
    if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT
        || (!(cam->flags & CAMERA_SPECIAL) && cam->mode == CAMERA_MODE_LOCKED && cam_dist < 0.75f)) {
        camera_StartExplosionCam(cv);
    } else if (cam != &special_cameras[cv->player][SPECIAL_CAMERA_CRASH]) {
        if (cam->flags & CAMERA_SPECIAL) {
            if (cam->type == CAM_HAND_OFF) {
                if (cam->dst != &special_cameras[cv->player][SPECIAL_CAMERA_CRASH]) {
                    camera_StartExplosionCam(cv);
                }
            } else {
                camera_StartExplosionCam(cv);
            }
        } else {
            camera_StartExplosionCam(cv);
        }
    }

    cv->health = 0.0f;
    pc_cifr_StopAllEffects();
    pc_cifr_PlayEffect(EFFECT_EXPLODING, -1, -1, 1200, 0);
    craft_KeepAboveGround(cv);
    craft_StopWakeSound(cv);
    if (hit_ground == true && hmap_IsLiquid(cv->common.pos.x, cv->common.pos.z, &hmap_reserved) == 1) {
        sfx_jens_CreateWaterColumn(&cv->common.pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
    } else {
        sfx_jens_CreateSimpleFlash(&cv->common.pos, cv->obj_id, 1.875f, 5.625f, 0.2f);
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_EXPLOSION, &cv->common.pos, NULL, NULL, 0.1875f, 1.875f,
                               1.0f, 0.6f);
        sfx_holger_CreateShock(SHOCK_COLLAPSE | SHOCK_BIG, &cv->common.pos, NULL, &color, 0.1875f, 1.875f,
                               1.0f, 0.4f);
        count = rand() % 3 + 2;
        for (i = 0; i < count; i++) {
            explosions_CreateExplosion(&cv->common.pos, (float)fabs(RANDOM_SPREAD(3.0f) + 1.0f));
        }
    }
    count = rand() % 5 + 10;
    for (i = 0; i < count; i++) {
        sfx_holger_GetRandomDir(&debris_pos, &debris_vel, 2.0f, 60, 0, 0);
        sfx_holger_ScaleRandom(&debris_vel, 3.0f, 4.0f);
        life = (float)(fabs(RANDOM_SPREAD(0.2f)) + 0.2f);
        size = (float)(fabs(RANDOM_SPREAD(0.5f)) + 0.5);
        rate = (float)(fabs(RANDOM_SPREAD(5.0f)) + 12.0);
        sfx_holger_CreateDebris(&cv->common.pos, &debris_vel, rate, size, life);
    }
}

/* Puts a craft at or below the ground 0.125 above it. */
void __cdecl craft_KeepAboveGround(player_craft *cv)
{
    ray_hit ground;

    hmap_GetHeight(cv->common.pos.x, cv->common.pos.z, &hmap_reserved, &ground);
    if (ground.pos.y <= cv->common.pos.y) {
        cv->common.pos.y = ground.pos.y - 0.125f;
    }
}

/* Sends the craft down, unless the player's craft is crashing, exploding or dead already: it is no longer
   alive or a target, its health is 0, it starts to roll at 60 degrees per second to a random side,
   trails explosions and has 6 seconds until craft_UpdateCrash blows it up, if it hits nothing before. */
void __cdecl craft_Crash(player_craft *cv)
{
    ushort trail_id;

    if ((players[cv->player].craft.flags & PLAYER_CRAFT_CRASHING)
        || (players[cv->player].craft.flags & PLAYER_CRAFT_EXPLODING)
        || (players[cv->player].craft.flags & PLAYER_CRAFT_DEAD)) {
        return;
    }
    weapons2_Stop();
    speeder_EndTow();
    game_loop_flags |= GAME_LOOP_NO_HUD;
    cv->flags &= ~PLAYER_CRAFT_ALIVE;
    cv->flags |= PLAYER_CRAFT_CRASHING;
    /* the roll of a crashing craft, in degrees per second */
    if ((float)(rand() & 0x3f) / 64.0f < 0.5f) {
        cv->hit_roll_decay = -60.0f;
    } else {
        cv->hit_roll_decay = 60.0f;
    }
    cv->health = 0.0f;
    craft_PlayDeathSpeech(cv);
    cv->crash_timer = 6.0f;
    camera_StartCrashCam(cv);
    trail_id = sfx_holger_CreateExplosionTrail(cv->obj_id, &cv->common, 1.0f, 20.0f, 3.0f);
    if (trail_id != NODE_NIL) {
        message_JoinGroup(cv->node, message_GetObject(trail_id));
    }
    ai_MakeUntargetable(message_GetObject(cv->obj_id));
    pc_cifr_StopAllEffects();
    pc_cifr_PlayEffect(EFFECT_CRASHING, -1, -1, -1, 0);
    craft_StopWakeSound(cv);
}

/* Lays the craft level, upright and in its heading, sets its player's matrix to match and leaves a mark on
   the ground. Nothing happens over liquid. */
void __cdecl craft_LevelOnGround(player_craft *cv)
{
    if (hmap_IsLiquid(cv->common.pos.x, cv->common.pos.z, &hmap_reserved) == 1) {
        return;
    }
    cv->common.dir.y = 0.0f;
    hal_vec_Normalize(&cv->common.dir);
    cv->common.down.x = 0.0f;
    cv->common.down.y = 1.0f;
    cv->common.down.z = 0.0f;
    obj_common_Orthonormalize(&cv->common);
    obj_common_MakeMatrix(&players[cv->player].craft.matrix, &cv->common, 1.0f);
    shadows_CreateMark(&cv->common, 0.375f, 0.46875f, SHADOW_TYPE_MARK);
}

/* Moves a craft that craft_Crash has sent down, for dt seconds: its nose drops until its dir.y is 0.5,
   it rolls about its direction at hit_roll_decay degrees a second, which grows by 2 in 1/30 second up to
   180 either way, and it flies on along its direction, 1% faster in 1/30 second (in the original both in
   each update, however short that is). It explodes when
   crash_timer runs out or when it runs into the ground or an object; on the ground it is laid level
   first, unless that is a liquid. */
void __cdecl craft_UpdateCrash(player_craft *cv, float dt)
{
    hal_matrix *matrix = &players[cv->player].craft.matrix;
    hal_quat spin;
    hal_vec3 pos;
    byte contact;

    /* y points down: the nose drops twice as fast while it is still above the horizon */
    if (cv->common.dir.y < 0.0f) {
        cv->common.dir.y += 0.5f * dt;
    } else {
        cv->common.dir.y += 0.25f * dt;
    }
    if (cv->common.dir.y > 0.5f) {
        cv->common.dir.y = 0.5f;
    }
    rsmath_Normalize(&cv->common.dir);

    hal_quat_SetAxisAngleNormalized(&spin, &cv->common.dir, cv->hit_roll_decay * dt);
    hal_quat_RotateVector(&spin, &cv->common.down, &cv->common.down);
    rsmath_Normalize(&cv->common.down);
    obj_common_Orthonormalize(&cv->common);
    obj_common_MakeMatrix(matrix, &cv->common, 1.0f);

    cv->common.vel.x = cv->speed * cv->common.dir.x;
    cv->common.vel.y = cv->speed * cv->common.dir.y;
    cv->common.vel.z = cv->speed * cv->common.dir.z;
    cv->speed *= frame_time_Keep(1.01f, dt);
    rsmath_AddScaledVec(&cv->common.pos, &cv->common.pos, dt, &cv->common.vel);
    matrix->pos[0] = cv->common.pos.x;
    matrix->pos[1] = cv->common.pos.y;
    matrix->pos[2] = cv->common.pos.z;
    rsmath_DecomposeMatrix(matrix, &pos, &cv->angles);
    obj_common_SetFromMatrix(&cv->common, matrix);

    if (cv->crash_timer > 0.0f) {
        cv->crash_timer -= dt;
        if (cv->crash_timer < 0.0f) {
            cv->crash_timer = 0.0f;
            craft_Explode(cv, false);
        }
    }

    craft_ApplyExternalVelocity(cv, dt);
    /* note: the heading goes where collide_UpdateCraft takes the pitch, and the pitch where it takes
       the yaw; craft_Update passes its angles in the right order */
    switch (collide_UpdateCraft(cv, dt, &cv->angles.x, &cv->angles.y, &cv->angles.z, &contact)) {
    case COLLIDE_DEFLECTED:
        if (contact == COLLIDE_KIND_OBJECT) {
            craft_PlayCollisionSound(cv, true);
        } else {
            craft_PlayCollisionSound(cv, false);
            craft_LevelOnGround(cv);
        }
        craft_Explode(cv, contact);
        break;
    case COLLIDE_STOPPED:
        if (contact == COLLIDE_KIND_OBJECT) {
            craft_PlayCollisionSound(cv, true);
        } else {
            craft_PlayCollisionSound(cv, false);
            craft_LevelOnGround(cv);
        }
        craft_Explode(cv, contact);
        obj_common_Orthonormalize(&cv->common);
        break;
    default:
        if (cv->hit_roll_decay > 0.0f) {
            cv->hit_roll_decay += 2.0f * frame_time_Frames(dt);
            if (cv->hit_roll_decay > 180.0f) {
                cv->hit_roll_decay = 180.0f;
            }
        } else {
            cv->hit_roll_decay -= 2.0f * frame_time_Frames(dt);
            if (cv->hit_roll_decay < -180.0f) {
                cv->hit_roll_decay = -180.0f;
            }
        }
        break;
    }

    obj_common_Orthonormalize(&cv->common);
    obj_common_MakeMatrix(matrix, &cv->common, 1.0f);
    craft_UpdateMatrix(cv);
}

/* Moves a craft that craft_Explode has blown up, for dt seconds, until state_timer runs out: then it
   hides the craft and has craft_Die mark it dead. Until then the wreck slides on above the ground, a
   quarter slower after each 1/30 second, until it is slower than 0.025, and an orbiting camera's pan slows
   down to a stop. In the original both get slower in each update, however short that is. */
void __cdecl craft_UpdateExplosion(player_craft *cv, float dt)
{
    hal_matrix *matrix = &players[cv->player].craft.matrix;
    hal_quat rot;

    cv->state_timer -= dt;
    if (cv->state_timer <= 0.0f) {
        cv->flags |= PLAYER_CRAFT_HIDDEN;
        craft_Die(cv);
        return;
    }

    /* note: a wreck that moves toward neither positive x nor positive z stays where it is */
    if (cv->common.vel.x > 0.0f || cv->common.vel.z > 0.0f) {
        cv->common.pos.x += cv->common.vel.x * dt;
        cv->common.pos.z += cv->common.vel.z * dt;
        rsmath_ScaleVec(&cv->common.vel, frame_time_Keep(0.75f, dt), &cv->common.vel);
        if (hal_vec_Length(&cv->common.vel) < 0.025f) {
            cv->common.vel.x = 0.0f;
            cv->common.vel.y = 0.0f;
            cv->common.vel.z = 0.0f;
            cv->speed = 0.0f;
        }
    }
    craft_KeepAboveGround(cv);

    rsmath_Normalize(&cv->common.dir);
    /* note: a turn by 0 degrees, which leaves down as it is */
    hal_quat_SetAxisAngleNormalized(&rot, &cv->common.dir, 0.0f);
    hal_quat_RotateVector(&rot, &cv->common.down, &cv->common.down);
    rsmath_Normalize(&cv->common.down);
    obj_common_Orthonormalize(&cv->common);
    obj_common_MakeMatrix(matrix, &cv->common, 1.0f);
    craft_UpdateMatrix(cv);

    if (viewports[cv->player].cam->mode == CAMERA_MODE_ORBIT) {
        if (viewports[cv->player].cam->pan_speed < 0.0f) {
            viewports[cv->player].cam->pan_speed += 0.5f * frame_time_Frames(dt);
            if (viewports[cv->player].cam->pan_speed > 0.0f) {
                viewports[cv->player].cam->pan_speed = 0.0f;
            }
        } else {
            viewports[cv->player].cam->pan_speed -= 0.5f * frame_time_Frames(dt);
            if (viewports[cv->player].cam->pan_speed < 0.0f) {
                viewports[cv->player].cam->pan_speed = 0.0f;
            }
        }
    }
}

/* Marks the player's craft dead, with no health left, and, while the mission is being played, asks the
   game loop to take a life. Nothing happens when the craft is dead already. */
void __cdecl craft_Die(player_craft *cv)
{
    if (players[cv->player].craft.flags & PLAYER_CRAFT_DEAD) {
        return;
    }
    cv->flags &= ~(PLAYER_CRAFT_ALIVE | PLAYER_CRAFT_CRASHING | PLAYER_CRAFT_EXPLODING);
    cv->flags |= PLAYER_CRAFT_DEAD;
    cv->state_timer = 20.0f;
    cv->health = 0.0f;
    obj_common_Orthonormalize(&cv->common);
    craft_KeepAboveGround(cv);
    if (game_loop_state == GAME_LOOP_PLAYING) {
        game_loop_dead_player = (byte)cv->player;
        game_loop_pending |= GAME_LOOP_REQUEST_PLAYER_DEAD;
    }
}

/* The update of a dead craft: does nothing. */
void __cdecl craft_UpdateDead(player_craft *cv, float dt)
{
}

/* Returns whether the craft's shield is up, so that a hit or a collision does no damage. A full
   shield, 1, is taken just below that by the call, and craft_Update lets one below 1 run out within a
   second. */
bool __cdecl craft_CheckShield(player_craft *cv)
{
    if (cv->shield > 0.0f) {
        if (cv->shield == 1.0f) {
            cv->shield -= 0.01f;
        }
        return true;
    }
    return false;
}

/* Counts state_timer down by dt for a craft that has just respawned. Once it has run out, the craft is
   alive with no other flag set, so that hits count again. */
void __cdecl craft_UpdateRespawn(player_craft *cv, float dt)
{
    cv->state_timer -= dt;
    if (cv->state_timer <= 0.0f) {
        cv->flags = PLAYER_CRAFT_ALIVE;
    }
}

/* Sets up what all types of craft have in common, for a new craft and for one that respawns: speech,
   velocity, shot power, shield, cameras, controls and force feedback. player, type and flags have to
   be set, and for a craft with PLAYER_CRAFT_RESPAWNING node too, whose effects are deleted; that
   craft gets 2 seconds in state_timer and keeps its camera number. */
void __cdecl craft_InitVars(player_craft *cv)
{
    craft_speech_timer = 0.0f;
    craft_last_speech = -1;
    craft_warn_health = true;
    cv->common.vel.x = 0.0f;
    cv->common.vel.y = 0.0f;
    cv->common.vel.z = 0.0f;

    if (!(players[cv->player].craft.flags & PLAYER_CRAFT_RESPAWNING)) {
        cv->state_timer = 0.0f;
        cv->fire_mode = 0;
        cv->cam_num = 2;
        cv->node = NODE_NIL;
    } else {
        cv->state_timer = 2.0f;
    }
    craft_StopEffects(cv);
    cv->node = message_AllocNode(NULL);

    if (current_game.Options[cv->player] & OPTION_LASER_UPGRADE) {
        cv->shot_power = 2.0f;
    } else {
        cv->shot_power = 1.0f;
    }
    cv->shield = (current_progress.upgrades & OPTION_SHIELD_UPGRADE) ? 1.0f : 0.0f;
    cv->field_0x188 = 0;
    cv->crash_timer = 0.0f;
    cv->field_0x17c = 0;

    camera_SetupCraft(cv->player, cv->type, &cv->common);
    craft_ClearSlopeBlend();
    craft_ClearExternalVelocity(cv);
    game_loop_flags &= ~GAME_LOOP_NO_HUD;
    craft_LockButtons(cv);
    craft_InitSpeechOnce();

    switch (cv->type) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        current_game.Options[cv->player] &= ~OPTION_CRAFT_ROLLS;
        break;
    default:
        current_game.Options[cv->player] |= OPTION_CRAFT_ROLLS;
        break;
    }

    pc_cifr_StopAllEffects();
    pc_cifr_LoadCraftEffects(cv->type);
    craft_CheckShock(cv, NULL, 0.0f, 0.0f, 0.0f);
    craft_auto_level = false;
    cv->ground_normals_set = false;
}

/* Fills the list of the remarks that craft_PlaySpeechOnce queues only once, with the clips of the
   current level, and marks none of them as played. */
void __cdecl craft_InitSpeechOnce(void)
{
    int i;

    for (i = 0; i < NUM_SPEECH_ONCE; i++) {
        craft_speech_once_played[i] = false;
    }
    craft_speech_once_ids[0] = SPEECH_LOW_HEALTH_2;
    craft_speech_once_ids[1] = SPEECH_LOW_HEALTH_1;
    craft_speech_once_ids[2] = SPEECH_BY_LEVEL(SPEECH_LU00R51, SPEECH_NO_LINE);
    craft_speech_once_ids[3] = SPEECH_BY_LEVEL(SPEECH_LU00R33, SPEECH_WE00R46);
    craft_speech_once_ids[4] = SPEECH_BY_LEVEL(SPEECH_LU00R34, SPEECH_WE00R47);
    craft_speech_once_ids[5] = SPEECH_BY_LEVEL(SPEECH_LU00R35, SPEECH_WE00R48);
    craft_speech_once_ids[6] = SPEECH_BY_LEVEL(SPEECH_LU00R42, SPEECH_WE00R55);
    craft_speech_once_ids[7] = SPEECH_BY_LEVEL(SPEECH_LU00R45, SPEECH_WE00R58);
    craft_speech_once_ids[8] = SPEECH_BY_LEVEL(SPEECH_LU00R46, SPEECH_WE00R59);
    craft_speech_once_ids[9] = SPEECH_BY_LEVEL(SPEECH_LU00R44, SPEECH_WE00R57);
    craft_speech_once_ids[10] = SPEECH_BY_LEVEL(SPEECH_LU00R47, SPEECH_WE00R60);
    craft_speech_once_ids[11] = SPEECH_BY_LEVEL(SPEECH_LU00R48, SPEECH_NO_LINE);
    craft_speech_once_ids[12] = SPEECH_BY_LEVEL(SPEECH_LU00R49, SPEECH_NO_LINE);
    craft_speech_once_ids[13] = SPEECH_BY_LEVEL(SPEECH_LU00R50, SPEECH_NO_LINE);
}

/* Zeroes the velocity that craft_SetExternalVelocity gives the craft. */
void __cdecl craft_ClearExternalVelocity(player_craft *cv)
{
    cv->ext_velocity.x = cv->ext_velocity.y = cv->ext_velocity.z = 0.0f;
}

/* Zeroes the two weights with which craft_UpdateAltitude turns a V-wing or a speeder to the slope of
   the ground. */
void __cdecl craft_ClearSlopeBlend(void)
{
    craft_slope_pitch_blend = 0.0f;
    craft_slope_roll_blend = 0.0f;
}

/* Locks five controls, so that one held down as the craft is set up does not act until it is pressed
   again. */
void __cdecl craft_LockButtons(player_craft *cv)
{
    controller_LockButton(cv->player, KEYFN_PAUSE);
    controller_LockButton(cv->player, KEYFN_CAMERA_DROP);
    controller_LockButton(cv->player, KEYFN_CAMERA_CYCLE);
    controller_LockButton(cv->player, KEYFN_FIRE_MODE);
    controller_LockButton(cv->player, KEYFN_33);
}

/* Handles MSG_DAMAGE for every type of player craft: takes hit->Damage off the craft's health with
   craft_ApplyDamage, plays the hit's force feedback, stronger the greater the damage up to 20, and
   sends the wingmen an AI event. Where hit->Hit is given, the hit also has a sound and an effect by
   its weapon, and pushes the craft's pitch and roll and jolts its cockpit. Nothing happens with a free
   camera, with OPTION_INVULNERABLE, or while the craft crashes, explodes, is dead or has just
   respawned. */
void __cdecl craft_TakeHit(player_craft *cv, DAMAGE_MSG *hit)
{
    ray_hit *surface = hit->Hit;
    hal_vec3 fx_pos;
    hal_vec3 away;
    AI_EVENT_MSG event;
    float fx_scale;
    float strength;
    float dot;

    if (game_loop_free_camera || free_camera_game_running) {
        return;
    }
    if ((current_game.Options[cv->player] & OPTION_INVULNERABLE) ||
        (players[cv->player].craft.flags & (PLAYER_CRAFT_CRASHING | PLAYER_CRAFT_EXPLODING |
                                            PLAYER_CRAFT_DEAD | PLAYER_CRAFT_RESPAWNING))) {
        return;
    }

    if (surface != NULL) {
        craft_PlayHitSound(cv);
        /* note: fx_scale stays unset for a type that is not in the list; there is none */
        switch (cv->type) {
        case CRAFT_XWING:
        case CRAFT_AWING:
        case CRAFT_NABOO:
            fx_scale = 0.2f;
            break;
        case CRAFT_VWING:
        case CRAFT_SPEEDER:
        case CRAFT_TIE_INTER:
            fx_scale = 0.3f;
            break;
        case CRAFT_YWING:
        case CRAFT_T16:
            fx_scale = 0.55f;
            break;
        case CRAFT_FALCON:
            fx_scale = 0.8f;
            break;
        }

        /* the effects lie 0.1 inside of what was hit */
        switch (hit->Weapon) {
        case WEAPON_MISSILE:
        case WEAPON_ENEMY_MISSILE:
        case WEAPON_TORPEDO:
            sfx_jens_GetPosInFront(surface, 0, &fx_pos, -0.1f);
            explosions_CreateExplosion(&fx_pos, 0.6f * fx_scale);
            break;
        case WEAPON_ION:
            sfx_jens_GetPosInFront(surface, 0, &fx_pos, -0.1f);
            sfx_jens_CreateIonEffect(&fx_pos, NODE_NIL, 0.5f * fx_scale, false);
            break;
        default:
            sfx_jens_GetPosInFront(surface, 0, &fx_pos, -0.1f);
            sfx_jens_CreateSparks(&fx_pos, 0.04f * fx_scale, 0.02f);
            break;
        }
    }

    craft_ApplyDamage(cv, (float)hit->Damage);

    strength = (float)hit->Damage / 20.0f;
    if (strength > 1.0f) {
        strength = 1.0f;
    }
    if (strength < 0.0f) {
        strength = 0.0f;
    }
    pc_cifr_PlayEffect(EFFECT_ENEMY_FIRE, (int)(65.0f * strength + 35.0f), -1, -1, 0);

    if (surface != NULL) {
        away.x = cv->common.pos.x - surface->pos.x;
        away.y = cv->common.pos.y - surface->pos.y;
        away.z = cv->common.pos.z - surface->pos.z;
        if ((away.y > 0.0f && cv->common.down.y > 0.0f) ||
            (away.y < 0.0f && cv->common.down.y < 0.0f)) {
            cv->hit_pitch += cv->hit_pitch_kick * strength;
        } else {
            cv->hit_pitch -= cv->hit_pitch_kick * strength;
        }
        rsmath_Normalize(&away);
        dot = hal_vec_Dot(&away, &cv->common.dir);
        if (dot > 0.0f) {
            cv->hit_roll += cv->hit_roll_kick * strength;
        } else {
            cv->hit_roll -= cv->hit_roll_kick * strength;
        }
        /* note: here the program works out (int)(dot * 8.0f - 0.5f) & 7, one of eight directions,
           and does not use it */
        cockpit_Jolt(cv, &away, strength);
    }

    sm_NotifyPlayerHit(0, 0);
    event.Type = AI_EVENT_PLAYER_HIT;
    message_Send(group_ids[GROUP_WINGMEN], MSG_AI_EVENT, &event);
}

/* Plays the sound of a hit at the craft's position. */
void __cdecl craft_PlayHitSound(player_craft *cv)
{
    sndAddEmitter(NULL, &cv->common.pos.x, &cv->common.vel.x, 24.0f, 0.6f, 0, FX_CRAFT_HIT, MAX_VOLUME, 90);
}

/* Takes damage off the craft's health, or nothing while its shield is up. Without health left the craft
   crashes, and the result is true. Else it is false, and the pilot may make a remark: some types
   have remarks of their own, each made once, and an X-wing, a Y-wing or a Naboo starfighter warns
   once when its health is below LOW_HEALTH. */
bool __cdecl craft_ApplyDamage(player_craft *cv, float damage)
{
    cv->health -= craft_CheckShield(cv) ? 0.0f : damage;
    if (cv->health <= 0.0f) {
        craft_Crash(cv);
        trails_Stop(0);
        return true;
    }

    switch (cv->type) {
    case CRAFT_XWING:
    case CRAFT_NABOO:
        if (craft_warn_health && cv->health / cv->max_health < LOW_HEALTH) {
            craft_PlaySpeechOnce(SPEECH_LOW_HEALTH_1, 0);
            craft_PlaySpeechOnce(SPEECH_LOW_HEALTH_2, SPEECH_SUBTITLE);
            craft_warn_health = false;
        } else {
            craft_PlayDamageSpeech(cv);
        }
        break;
    case CRAFT_YWING:
        if (!craft_PlaySpeechOnce(SPEECH_BY_LEVEL(SPEECH_LU00R33, SPEECH_WE00R46), SPEECH_SUBTITLE) &&
            !craft_PlaySpeechOnce(SPEECH_BY_LEVEL(SPEECH_LU00R34, SPEECH_WE00R47), SPEECH_SUBTITLE)) {
            if (craft_warn_health && cv->health / cv->max_health < LOW_HEALTH) {
                craft_PlaySpeechOnce(SPEECH_LOW_HEALTH_1, 0);
                craft_PlaySpeechOnce(SPEECH_LOW_HEALTH_2, SPEECH_SUBTITLE);
                craft_warn_health = false;
            } else {
                craft_PlayDamageSpeech(cv);
            }
        }
        break;
    case CRAFT_AWING:
        if (!craft_PlaySpeechOnce(SPEECH_BY_LEVEL(SPEECH_LU00R35, SPEECH_WE00R48), SPEECH_SUBTITLE)) {
            craft_PlayDamageSpeech(cv);
        }
        break;
    case CRAFT_FALCON:
        if (!craft_PlaySpeechOnce(SPEECH_BY_LEVEL(SPEECH_LU00R49, SPEECH_NO_LINE), SPEECH_SUBTITLE)) {
            craft_PlayDamageSpeech(cv);
        }
        break;
    default:
        craft_PlayDamageSpeech(cv);
        break;
    }
    return false;
}

/* Has the pilot make a random remark about damage, one time in two, and not before craft_speech_timer
   has run out. The remark is one of the level's table and not the clip in craft_last_speech. In an
   X-wing, a Y-wing or a Naboo starfighter whose low-health warning is still to come, clip 274 can take
   its place while health is above LOW_HEALTH, or a pair of clips, or a single one; there
   craft_last_speech is not set to a remark of the table, which can so be made twice in a row. */
void __cdecl craft_PlayDamageSpeech(player_craft *cv)
{
    int speech = craft_last_speech;

    if (craft_speech_timer > 0.0f) {
        return;
    }
    if (!(RANDOM_BELOW(1.0f) < 0.5f)) {
        return;
    }

    while (speech == craft_last_speech) {
        if (current_game.Level != LEVEL_CALAMARI) {
            speech = craft_damage_speech_ids[(int)RANDOM_BELOW((float)NUM_DAMAGE_SPEECHES)];
        } else {
            speech = craft_damage_speech_ids_level15[(int)RANDOM_BELOW((float)NUM_DAMAGE_SPEECHES)];
        }
    }

    switch (cv->type) {
    case CRAFT_XWING:
    case CRAFT_YWING:
    case CRAFT_NABOO:
        if (craft_warn_health == true) {
            if (RANDOM_BELOW(1.0f) < 0.2f && craft_last_speech != SPEECH_LU00R22 &&
                cv->health / cv->max_health > LOW_HEALTH) {
                speech = SPEECH_LU00R22;
                craft_last_speech = speech;
            } else if (RANDOM_BELOW(1.0f) < 0.1f) {
                /* note: on LEVEL_CALAMARI both clips are SPEECH_NO_LINE or the one after it */
                do {
                    speech = (int)((float)SPEECH_BY_LEVEL(SPEECH_LU00R13, SPEECH_NO_LINE) + RANDOM_BELOW(2.0f));
                } while (speech == craft_last_speech);
                craft_PlaySpeech(speech, 0);
                craft_last_speech = speech;
                speech = (int)((float)SPEECH_BY_LEVEL(SPEECH_R2_01, SPEECH_NO_LINE) + RANDOM_BELOW(2.0f));
            } else if (RANDOM_BELOW(1.0f) < 0.1f) {
                speech = SPEECH_BY_LEVEL(SPEECH_LU00R06, SPEECH_NO_LINE);
                craft_last_speech = speech;
            }
            /* note: a remark of the table is not recorded in craft_last_speech here, nor is the
               second clip of a pair */
        } else {
            craft_last_speech = speech;
        }
        break;
    default:
        craft_last_speech = speech;
        break;
    }

    SpeechQueueLine(speech, CRAFT_SPEECH_VOLUME, 0.0f, SPEECH_SUBTITLE);
    craft_speech_timer = CRAFT_SPEECH_PAUSE;
}

/* Destroys the player's craft: queues clip 249 in the place of what is being said and crashes the
   craft. The flag set here has the next craft_PlayDeathSpeech, which craft_Crash calls unless the
   craft is crashing, exploding or dead already, leave that clip to its end. */
void __cdecl craft_SelfDestruct(player_craft *cv)
{
    cv->health = -1.0f;
    SpeechQueueLine(SPEECH_KM35C22, CRAFT_SPEECH_VOLUME, 0.0f, SPEECH_INTERRUPT | SPEECH_SUBTITLE);
    craft_selfdestruct_speech = true;
    craft_Crash(cv);
}

/* With a craft, makes it the one that shock waves are felt in, and returns true; the other arguments
   are not used. Without one, plays the force feedback of a shock wave at pos that grows to end_size, when
   that craft is within 5 times end_size of it, or 7 times with either of two cheats. Returns whether
   the craft was that near; false, too, with force feedback off or no craft set. start_size and
   duration are not used. */
bool __cdecl craft_CheckShock(player_craft *cv, hal_vec3 *pos, float start_size, float end_size,
                              float duration)
{
    hal_vec3 delta;
    float dist;
    float range_scale;

    if (cv != NULL) {
        craft_shock_target = cv;
        return true;
    }
    if (craft_shock_target != NULL && !gsys_ff_disabled) {
        delta.x = craft_shock_target->common.pos.x - pos->x;
        delta.y = craft_shock_target->common.pos.y - pos->y;
        delta.z = craft_shock_target->common.pos.z - pos->z;
        dist = hal_vec_Length(&delta);
        if ((current_game.Cheats[1] & CHEAT_GFORCE_EFFECT) ||
            (current_game.Cheats[1] & CHEAT_ACCELERATION_EFFECTS)) {
            range_scale = 7.0f;
        } else {
            range_scale = 5.0f;
        }
        if (end_size * range_scale >= dist) {
            pc_cifr_PlayEffect(EFFECT_SHOCKWAVE, -1, -1, -1, 0);
            return true;
        }
    }
    return false;
}
