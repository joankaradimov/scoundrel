#include "rs3d_decls.h"

/* cutscene.c: plays the cutscenes, which are drawn with the game's own 3D: an intro and an extro for each of
   the 16 story levels, the ending, and the logos at the start. A cutscene is a record "cuts/id<id>_<kind>"
   with tracks of keys for its cameras and objects and a list of events (speech, songs, effects, a change of
   camera); cutscene_Play loads it with the level's world and runs its own loop until it has faded out at its
   end or at a button. Time is mostly t, the part of the cutscene that has passed, from 0 to 1. The ending
   goes by cut_medal_rank, the lowest medal of the story's levels. While cutscene_playing is set, other
   modules leave out what belongs to a played level, and l3d.c asks here for the camera's place and for
   models. */

#ifndef CUTSCENE_C_FILE
#define CUTSCENE_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\cutscene.c"
#endif

/* the kinds of cutscene: before a level, after it, and those that belong to no level */
#ifndef CUTSCENE_INTRO
#define CUTSCENE_INTRO 0
#endif
#ifndef CUTSCENE_EXTRO
#define CUTSCENE_EXTRO 1
#endif
#ifndef CUTSCENE_SPECIAL
#define CUTSCENE_SPECIAL 2
#endif

/* the two cutscenes of the kind CUTSCENE_SPECIAL */
#ifndef CUT_SCENE_ENDING
#define CUT_SCENE_ENDING 3
#endif
#ifndef CUTSCENE_LOGOS
#define CUTSCENE_LOGOS 19 /* the special cutscene with the logos, as an id and in game_level */
#endif

/* the levels with an intro and an extro */
#ifndef NUM_CUTSCENE_LEVELS
#define NUM_CUTSCENE_LEVELS 16
#endif

/* the ids of load_save_GetCutsceneSeen: the logos, and the intro of level 0, which the other intros and then the
   extros follow */
#ifndef SEEN_LOGOS
#define SEEN_LOGOS 0
#endif
#ifndef SEEN_INTROS
#define SEEN_INTROS 6
#endif

/* cutscene_data.Cameras */
#ifndef NUM_CUTSCENE_CAMERAS
#define NUM_CUTSCENE_CAMERAS 6
#endif

/* cut_node_lists */
#ifndef NUM_NODE_LISTS
#define NUM_NODE_LISTS 4
#endif

/* cut_song_handles and cut_sfx_handles */
#ifndef NUM_CUTSCENE_HANDLES
#define NUM_CUTSCENE_HANDLES 4
#endif

/* cut_blank_frames: the frames drawn blank at the start and at each change of camera, but for the logos */
#ifndef CUTSCENE_BLANK_FRAMES
#define CUTSCENE_BLANK_FRAMES 3
#endif

/* the pad buttons that skip a cutscene */
#ifndef BUTTONS_SKIP
#define BUTTONS_SKIP 0xd001
#endif

/* cut_medal_rank */
#ifndef MEDAL_NONE
#define MEDAL_NONE 0
#endif
#ifndef MEDAL_BRONZE
#define MEDAL_BRONZE 1
#endif
#ifndef MEDAL_SILVER
#define MEDAL_SILVER 2
#endif
#ifndef MEDAL_GOLD
#define MEDAL_GOLD 3
#endif

/* game_state.Flags; the last is set when a cutscene is skipped in the demo or while the cutscenes play one after
   another, and makes game_start_part2 leave off there */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_PLAY_MOVIES
#define GAME_FLAG_PLAY_MOVIES 0x400
#endif
#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif
#ifndef GAME_FLAG_CUTSCENE_SKIPPED
#define GAME_FLAG_CUTSCENE_SKIPPED 0x800
#endif

/* game_state.Cheats[0]: the car in the V-wing's place */
#ifndef CHEAT_CAR
#define CHEAT_CAR 0x2
#endif

/* indexes into current_game.Volumes */
#ifndef MUSIC_VOLUME
#define MUSIC_VOLUME 0
#endif
#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

/* the volume groups of all music and of all effects */
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif

/* indexes into group_ids */
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_FRIENDLY_BUILDINGS
#define GROUP_FRIENDLY_BUILDINGS 8
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
#ifndef GROUP_DLIGHTS
#define GROUP_DLIGHTS 27
#endif

/* messages: the time step in seconds, a float; and DRAW_MSG */
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif

/* message_CreateObject: the handler allocates the object's data itself */
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* game_level */
#ifndef LEVEL_CONSTRUCTION_YARDS
#define LEVEL_CONSTRUCTION_YARDS 6
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10
#endif
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif
#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

/* cutscene_obj_def.Parent */
#ifndef CUT_OBJ_MODEL
#define CUT_OBJ_MODEL 0x80 /* it has a model; otherwise it is a node that other objects hang from */
#endif
#ifndef CUT_OBJ_KEYED
#define CUT_OBJ_KEYED 0x40 /* its values are indexes of tracks in cutscene_data.Keys, not numbers */
#endif
#ifndef CUT_OBJ_PARENT_MASK
#define CUT_OBJ_PARENT_MASK 0x3f /* the index of the parent object */
#endif
#ifndef CUT_OBJ_NO_PARENT
#define CUT_OBJ_NO_PARENT 0x3f
#endif

/* cutscene_type.Flags, of which cutscene_obj.Flags keeps the low byte */
#ifndef CUT_TYPE_CRAFT_FX
#define CUT_TYPE_CRAFT_FX 0x1 /* window, chrome and engine effects */
#endif
#ifndef CUT_TYPE_SHADOW
#define CUT_TYPE_SHADOW 0x4
#endif
#ifndef CUT_TYPE_OWN_MESH
#define CUT_TYPE_OWN_MESH 0x10 /* the instance has a copy of the mesh, which can be changed alone */
#endif
#ifndef CUT_TYPE_NO_FOG
#define CUT_TYPE_NO_FOG 0x20
#endif

/* indexes of CUT_TypeData */
#ifndef CUT_TYPE_WRLD_DVSTR
#define CUT_TYPE_WRLD_DVSTR 14
#endif
#ifndef CUT_TYPE_CLOUDCAR
#define CUT_TYPE_CLOUDCAR 26
#endif
#ifndef CUT_TYPE_END_MEDAL
#define CUT_TYPE_END_MEDAL 27
#endif

#ifndef CUT_NO_ANIM
#define CUT_NO_ANIM 0xffff /* cutscene_obj.Anim */
#endif

#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8 /* compile into the mesh's own list */
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff /* sfx_glow.kind */
#endif

/* puts node at the head of the list that starts at head */
#ifndef CUT_LINK_NODE
#define CUT_LINK_NODE(head, node)            \
    do {                                     \
        (node)->next = (head);               \
        if ((node)->next != NULL) {          \
            (node)->next->prev = (node);     \
        }                                    \
        (node)->prev = NULL;                 \
        (head) = (node);                     \
    } while (0)
#endif

/* cutscene_event.Type: what cutscene_RunEvents does at the event's frame. An object is an index into cut_objs. */
#ifndef CUT_EVENT_SPEECH
#define CUT_EVENT_SPEECH 0 /* Args: clip, volume (0: full) */
#endif
#ifndef CUT_EVENT_PLAY_SONG
#define CUT_EVENT_PLAY_SONG 1 /* Args: index into cut_songs, volume (0: full), slot */
#endif
#ifndef CUT_EVENT_STOP_SONG
#define CUT_EVENT_STOP_SONG 2 /* Args: slot */
#endif
#ifndef CUT_EVENT_PLAY_SFX
#define CUT_EVENT_PLAY_SFX 3 /* Args: index into cut_sfx_ids, volume (0: full), pan (0: center), slot */
#endif
#ifndef CUT_EVENT_CAMERA
#define CUT_EVENT_CAMERA 4 /* Args: camera */
#endif
#ifndef CUT_EVENT_EXPLOSION
#define CUT_EVENT_EXPLOSION 5 /* Args: object, size in 500ths (0: 1), CUT_EXPLOSION_ kind */
#endif
#ifndef CUT_EVENT_SHOW
#define CUT_EVENT_SHOW 6 /* Args: object */
#endif
#ifndef CUT_EVENT_HIDE
#define CUT_EVENT_HIDE 7 /* Args: object */
#endif
#ifndef CUT_EVENT_FIRE
#define CUT_EVENT_FIRE 8 /* Args: object, weapon type, speed in tenths (0: 2.5), sound effect (0: none) */
#endif
#ifndef CUT_EVENT_SONG_FADE
#define CUT_EVENT_SONG_FADE 9 /* Args: milliseconds */
#endif
#ifndef CUT_EVENT_FINISH
#define CUT_EVENT_FINISH 10
#endif
#ifndef CUT_EVENT_ROTATE_WINGS
#define CUT_EVENT_ROTATE_WINGS 11 /* Args: object, angle in degrees, duration in frames */
#endif
#ifndef CUT_EVENT_STOP_SFX
#define CUT_EVENT_STOP_SFX 12 /* Args: slot */
#endif
#ifndef CUT_EVENT_ANIM_RATE
#define CUT_EVENT_ANIM_RATE 13 /* Args: object, rate in tenths */
#endif
#ifndef CUT_EVENT_MUSIC_VOLUME
#define CUT_EVENT_MUSIC_VOLUME 14 /* Args: volume, milliseconds */
#endif
#ifndef CUT_EVENT_EFFECT
#define CUT_EVENT_EFFECT 15 /* Args: effect */
#endif
#ifndef CUT_EVENT_EMITTER
#define CUT_EVENT_EMITTER 16 /* Args: object, kind of emitter */
#endif
#ifndef CUT_EVENT_VIEW_DISTS
#define CUT_EVENT_VIEW_DISTS 17 /* Args: the terrain's two view distances */
#endif
#ifndef CUT_EVENT_LINEAR_TRACKS
#define CUT_EVENT_LINEAR_TRACKS 19 /* Args: on or off */
#endif
#ifndef CUT_EVENT_DELETE_SHOTS
#define CUT_EVENT_DELETE_SHOTS 20
#endif
#ifndef CUT_EVENT_DESTROY_MODELS
#define CUT_EVENT_DESTROY_MODELS 21 /* Args: on or off */
#endif
#ifndef CUT_EVENT_SHOW_YWING
#define CUT_EVENT_SHOW_YWING 22 /* Args: on or off */
#endif

/* The kinds of CUT_EVENT_EXPLOSION */
#ifndef CUT_EXPLOSION_NORMAL
#define CUT_EXPLOSION_NORMAL 0
#endif
#ifndef CUT_EXPLOSION_ION
#define CUT_EXPLOSION_ION 1
#endif
#ifndef CUT_EXPLOSION_SHOCKS
#define CUT_EXPLOSION_SHOCKS 2
#endif
#ifndef CUT_EXPLOSION_DEBRIS
#define CUT_EXPLOSION_DEBRIS 3
#endif
#ifndef CUT_EXPLOSION_WATER
#define CUT_EXPLOSION_WATER 4
#endif

#ifndef CUT_MAX_EVENTS
#define CUT_MAX_EVENTS 200
#endif
#ifndef CUT_NUM_SONGS
#define CUT_NUM_SONGS 94
#endif
#ifndef CUT_NUM_WING_ROTS
#define CUT_NUM_WING_ROTS 16
#endif
#ifndef CUT_MAX_NODE_DEPTH
#define CUT_MAX_NODE_DEPTH 8
#endif
#ifndef CUT_SLOT_MASK
#define CUT_SLOT_MASK 0x3 /* of the four slots of cut_song_handles and of cut_sfx_handles */
#endif

/* Args[0] of a CUT_EVENT_PLAY_SONG event while cutscene_LoadSongs runs */
#ifndef CUT_SONG_INDEX_MASK
#define CUT_SONG_INDEX_MASK 0xffff
#endif
#ifndef CUT_SONG_GROUP_LOADED
#define CUT_SONG_GROUP_LOADED 0x10000 /* an earlier event has loaded the song's sound group */
#endif
#ifndef CUT_SONG_LOADED
#define CUT_SONG_LOADED 0x20000 /* an earlier event has loaded the song */
#endif

/* cutscene_obj.Flags, from cutscene_type.Flags */
#ifndef CUT_TYPE_SOUND
#define CUT_TYPE_SOUND 0x2
#endif

/* cutscene_obj.Type: indexes into CUT_TypeData */
#ifndef CUT_TYPE_AWING
#define CUT_TYPE_AWING 0
#endif
#ifndef CUT_TYPE_VWING
#define CUT_TYPE_VWING 1
#endif
#ifndef CUT_TYPE_XWING
#define CUT_TYPE_XWING 2
#endif
#ifndef CUT_TYPE_YWING
#define CUT_TYPE_YWING 3
#endif
#ifndef CUT_TYPE_SNOWSPEEDER
#define CUT_TYPE_SNOWSPEEDER 4
#endif
#ifndef CUT_TYPE_FALCON
#define CUT_TYPE_FALCON 5
#endif
#ifndef CUT_TYPE_KOELSCH
#define CUT_TYPE_KOELSCH 6
#endif
#ifndef CUT_TYPE_TIE_FIGHTER
#define CUT_TYPE_TIE_FIGHTER 7
#endif
#ifndef CUT_TYPE_TIE_BOMBER
#define CUT_TYPE_TIE_BOMBER 8
#endif
#ifndef CUT_TYPE_TIE_INTER
#define CUT_TYPE_TIE_INTER 9
#endif
#ifndef CUT_TYPE_TIE_D
#define CUT_TYPE_TIE_D 10
#endif
#ifndef CUT_TYPE_ATAT
#define CUT_TYPE_ATAT 11
#endif
#ifndef CUT_TYPE_SHUTTLE
#define CUT_TYPE_SHUTTLE 15
#endif
#ifndef CUT_TYPE_HEAVY_SHUTTLE
#define CUT_TYPE_HEAVY_SHUTTLE 16
#endif
#ifndef CUT_TYPE_RAPTOR
#define CUT_TYPE_RAPTOR 17
#endif

#ifndef GAME_FOV
#define GAME_FOV 65.0f
#endif
#ifndef NUM_WEAPON_TYPES
#define NUM_WEAPON_TYPES 15
#endif
#ifndef WEAPON_TORPEDO
#define WEAPON_TORPEDO 13
#endif
#ifndef SHOCK_SMALL
#define SHOCK_SMALL 0
#endif
#ifndef SPEECH_SUBTITLE
#define SPEECH_SUBTITLE 0x0001
#endif

#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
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
#ifndef SND_EMITTER_DOPPLERFX
#define SND_EMITTER_DOPPLERFX 0x8
#endif
#ifndef CUT_EMITTER_FLAGS
#define CUT_EMITTER_FLAGS \
    (SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX)
#endif
#ifndef LISTENER_SOUND_SPEED
#define LISTENER_SOUND_SPEED 50.0f
#endif

/* The sounds cutscene_StartSounds gives the types */
#ifndef FX_TIE_ENGINE
#define FX_TIE_ENGINE 0x7
#endif
#ifndef FX_XWING_ENGINE
#define FX_XWING_ENGINE 0xe
#endif
#ifndef FX_AWING_ENGINE
#define FX_AWING_ENGINE 0xf
#endif
#ifndef FX_YWING_ENGINE
#define FX_YWING_ENGINE 0x11
#endif
#ifndef FX_VWING_ENGINE
#define FX_VWING_ENGINE 0x12
#endif
#ifndef FX_SPEEDER_ENGINE
#define FX_SPEEDER_ENGINE 0x13
#endif
#ifndef FX_FALCON_ENGINE
#define FX_FALCON_ENGINE 0x2e
#endif
#ifndef FX_WDEV_ENGINE
#define FX_WDEV_ENGINE 0x38
#endif
#ifndef FX_SHUTTLE_ENGINE
#define FX_SHUTTLE_ENGINE 0x39
#endif
#ifndef FX_NABOO_ENGINE
#define FX_NABOO_ENGINE 0x6f
#endif

#ifndef MSG_DAMAGE
#define MSG_DAMAGE 5 /* data: DAMAGE_MSG */
#endif

/* index into group_ids */
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14
#endif

/* hob_tnode.flags: which parts of the template transform a node has */
#ifndef HOB_TNODE_PIVOT
#define HOB_TNODE_PIVOT 0x1
#endif
#ifndef HOB_TNODE_SCALE
#define HOB_TNODE_SCALE 0x2
#endif
#ifndef HOB_TNODE_ROTATION
#define HOB_TNODE_ROTATION 0x4
#endif
#ifndef HOB_TNODE_OFFSET
#define HOB_TNODE_OFFSET 0x8
#endif

/* the kinds of sfx_holger_CreateShock */
#ifndef SHOCK_BIG
#define SHOCK_BIG 1
#endif
#ifndef SHOCK_EXPLOSION
#define SHOCK_EXPLOSION 2
#endif

/* game_state.Level */
#ifndef LEVEL_GERRARD_V
#define LEVEL_GERRARD_V 4
#endif
#ifndef LEVEL_KILE
#define LEVEL_KILE 7
#endif

/* the variant of cutscene_GetDestroyedModel, an l3d_gend.DestroyedModel */
#ifndef DESTROYED_MODEL_BLD_A
#define DESTROYED_MODEL_BLD_A 1
#endif
#ifndef DESTROYED_MODEL_BLD_B
#define DESTROYED_MODEL_BLD_B 2
#endif
#ifndef DESTROYED_MODEL_BLD_C
#define DESTROYED_MODEL_BLD_C 3
#endif
#ifndef DESTROYED_MODEL_FUEL_TANK
#define DESTROYED_MODEL_FUEL_TANK 4
#endif

/* cutscene_effect.Type */
#ifndef CUT_EFFECT_NONE
#define CUT_EFFECT_NONE 0 /* a free slot */
#endif
#ifndef CUT_EFFECT_EXPLOSIONS
#define CUT_EFFECT_EXPLOSIONS 1 /* explosion sprites, in one of State thirtieths of a second on average */
#endif
#ifndef CUT_EFFECT_DEBRIS
#define CUT_EFFECT_DEBRIS 2
#endif
#ifndef CUT_EFFECT_BLASTS
#define CUT_EFFECT_BLASTS 3 /* Spread.x is the time since the last blast */
#endif
#ifndef CUT_EFFECT_MISSILE
#define CUT_EFFECT_MISSILE 4 /* State is a CUT_MISSILE_ state */
#endif
#ifndef CUT_EFFECT_LAUNCHER
#define CUT_EFFECT_LAUNCHER 5 /* starts the missiles */
#endif

/* cutscene_effect.State of a missile */
#ifndef CUT_MISSILE_START
#define CUT_MISSILE_START 0
#endif
#ifndef CUT_MISSILE_FLYING
#define CUT_MISSILE_FLYING 1
#endif
#ifndef CUT_MISSILE_DONE
#define CUT_MISSILE_DONE 2 /* it has arrived; Timer counts the updates until its model is freed */
#endif

/* sound effects */
#ifndef FX_GTURRET_MISSILE
#define FX_GTURRET_MISSILE 0x30
#endif
#ifndef FX_IMPACT
#define FX_IMPACT 12 /* a craft on the ground, a shot in a building; here a missile's arrival */
#endif

#ifndef HALF_PI
#define HALF_PI 1.5707964f
#endif

/* A random number from -range up to, but not including, range. */
#ifndef RANDOM_SPREAD
#define RANDOM_SPREAD(range) (((rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0
#endif
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 4
#endif
#ifndef HAL_FORMAT_GREY8
#define HAL_FORMAT_GREY8 5
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_MODE_UV
#define HAL_FACE_MODE_UV 0x3f
#endif
#ifndef HAL_FACE_MODE_NORMALS
#define HAL_FACE_MODE_NORMALS 0xfc0
#endif
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif
#ifndef VERTEX_SCALE
#define VERTEX_SCALE 256.0f
#endif
#ifndef TEXCOORD_ONE
#define TEXCOORD_ONE 4096.0f
#endif
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2 /* drawn in the layer's r, g, b and a */
#endif
#ifndef PARTICLE_RANDOM_FLIP
#define PARTICLE_RANDOM_FLIP 0x8
#endif
#ifndef PARTICLE_ANIM_ONCE
#define PARTICLE_ANIM_ONCE 0x10
#endif
#ifndef PARTICLE_RAMP_COLORS
#define PARTICLE_RAMP_COLORS 16 /* colors of one ramp in particle_colors */
#endif
#ifndef EXPLOSION_FRAMES
#define EXPLOSION_FRAMES 20
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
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
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif
#ifndef L3D_TYPE_STATIC
#define L3D_TYPE_STATIC 0x0
#endif
#ifndef L3D_TYPE_GTURRET_TWIN_LASER
#define L3D_TYPE_GTURRET_TWIN_LASER 0xd
#endif
#ifndef L3D_TYPE_GENERIC_DESTROYABLE
#define L3D_TYPE_GENERIC_DESTROYABLE 0x14
#endif
#ifndef L3D_TYPE_YACHT
#define L3D_TYPE_YACHT 0x21
#endif
#ifndef L3D_TYPE_GTURRET_MEGA
#define L3D_TYPE_GTURRET_MEGA 0x28
#endif
#ifndef L3D_TYPE_RADAR_DISH
#define L3D_TYPE_RADAR_DISH 0x2a
#endif
#ifndef L3D_TYPE_CONVOY_TRANSPORT
#define L3D_TYPE_CONVOY_TRANSPORT 0x2b
#endif
#ifndef L3D_TYPE_CONVOY_COMBAT
#define L3D_TYPE_CONVOY_COMBAT 0x2e
#endif
#ifndef L3D_TYPE_TRAIN_PILLAR
#define L3D_TYPE_TRAIN_PILLAR 0x33
#endif
#ifndef L3D_TYPE_GTURRET_SINGLE_LASER
#define L3D_TYPE_GTURRET_SINGLE_LASER 0x41
#endif
#ifndef L3D_TYPE_GTURRET_LASER_OR_MISSILE
#define L3D_TYPE_GTURRET_LASER_OR_MISSILE 0x42
#endif
#ifndef L3D_TYPE_LANDING_PLATFORM
#define L3D_TYPE_LANDING_PLATFORM 0x44
#endif
#ifndef L3D_TYPE_POWER_GENERATOR
#define L3D_TYPE_POWER_GENERATOR 0x4a
#endif
#ifndef CUT_EVENT_PLAYER_CRAFT
#define CUT_EVENT_PLAYER_CRAFT 18 /* an object takes the model of the player's craft */
#endif
#ifndef CUT_MEDAL_OBJECT
#define CUT_MEDAL_OBJECT 27 /* the ending's medal, an index into cut_objs */
#endif
#ifndef CUT_NO_CRAFT_OBJECT
#define CUT_NO_CRAFT_OBJECT 99 /* in the place of an object's index */
#endif
#ifndef FIRE_COLOR_TABLES
#define FIRE_COLOR_TABLES 3
#endif
#ifndef FIRE_COLORS
#define FIRE_COLORS 32 /* colors in one table of fire_colors */
#endif
#ifndef CUT_FADE_HOLD_FRAMES
#define CUT_FADE_HOLD_FRAMES 7 /* the call of cutscene_UpdateFade, of those that find the fade finished, that returns true */
#endif
#ifndef ENVMAP_CACHE_SIZE
#define ENVMAP_CACHE_SIZE 64 /* a power of 2 */
#endif

/* Plays the ending. medals holds the medal of each of the 16 levels; the lowest of them becomes cut_medal_rank, so
   one level without a medal makes it MEDAL_NONE. controller is the one whose buttons skip it. */
void __cdecl cutscene_PlayEnding(uchar *medals, uchar controller)
{
    uchar i;
    bool all_bronze;
    bool all_silver;
    bool all_gold;

    all_gold = all_silver = all_bronze = true;
    for (i = 0; i < NUM_CUTSCENE_LEVELS; i++) {
        if (medals[i] < MEDAL_GOLD) {
            all_gold = false;
        }
        if (medals[i] < MEDAL_SILVER) {
            all_silver = false;
        }
        if (medals[i] < MEDAL_BRONZE) {
            all_bronze = false;
        }
    }
    cut_medal_rank = MEDAL_NONE;
    if (all_bronze) {
        cut_medal_rank = MEDAL_BRONZE;
    }
    if (all_silver) {
        cut_medal_rank = MEDAL_SILVER;
    }
    if (all_gold) {
        cut_medal_rank = MEDAL_GOLD;
    }
    cutscene_Play(CUT_SCENE_ENDING, CUTSCENE_SPECIAL, controller);
}

/* Plays cutscene id of a kind (CUTSCENE_INTRO, CUTSCENE_EXTRO or CUTSCENE_SPECIAL) and returns when it has faded out,
   at its end or because a button of controller skipped it. Does nothing where cutscene_Exists says there is none.
   game_level, current_game.Level and game_difficulty are not set back. A special cutscene, and any in the demo,
   plays at full volume, whatever the volume settings, and in the high resolution where there is an
   expansion pak; both are set back afterwards. */
void __cdecl cutscene_Play(ushort id, uchar kind, uchar controller)
{
    hal_view view;
    uchar old_music_volume;
    uchar old_effects_volume;
    uchar old_voice_volume;
    uchar old_flag;
    float msg_dt;
    float t;
    float dt;
    float fade;
    float speed;
    int i;
    signed char camera_index;
    bool skip;

    if (!cutscene_Exists((uchar)id, kind)) {
        return;
    }

    old_music_volume = current_game.Volumes[MUSIC_VOLUME];
    old_effects_volume = current_game.Volumes[EFFECTS_VOLUME];
    old_voice_volume = current_game.Volumes[VOICE_VOLUME];
    old_flag = current_game.Flags & GAME_FLAG_HIGH_RES;
    if (kind == CUTSCENE_SPECIAL || (current_game.Flags & GAME_FLAG_DEMO) != 0) {
        current_game.Volumes[MUSIC_VOLUME] = MAX_VOLUME;
        current_game.Volumes[EFFECTS_VOLUME] = MAX_VOLUME;
        current_game.Volumes[VOICE_VOLUME] = MAX_VOLUME;
        if (current_game.expansion_pak != 0) {
            current_game.Flags |= GAME_FLAG_HIGH_RES;
        }
        load_save_ApplyAudioSettings();
    }

    game_level = id;
    current_game.Level = (uchar)game_level;
    game_difficulty = 0;
    cut_linear_tracks = 0;
    cut_time = 0.0f;
    cut_destroy_count = 0;
    game_frame_count = 0;
    cut_blank_frames = CUTSCENE_BLANK_FRAMES;
    cutscene_playing = true;
    cutscene_after_level = kind == CUTSCENE_EXTRO;
    cutscene_is_ending = kind == CUTSCENE_SPECIAL && id == CUT_SCENE_ENDING;
    cut_finished = 0;
    cut_destroy_models = 0;
    cut_show_ywing = 0;
    speed = 1.0f;
    cut_skip_list1_head = 0;
    game_time = 0.0f;
    cutscene_InitSceneForMission(&view, (uchar)id, kind);
    cutscene_SetupLevel(id, kind);
    cutscene_LoadYwing((uchar)id, kind);
    cut_data = cutscene_Load((uchar)id, kind);
    cutscene_ResetWingRotations();
    cutscene_ClearEffects();
    cut_frame = 0;
    t = 0.0f;

    /* the first camera that has a position track */
    for (camera_index = 0; camera_index < NUM_CUTSCENE_CAMERAS; camera_index++) {
        if (cut_data->Cameras[camera_index].Pos[0] != 0) {
            break;
        }
    }

    view.nodes = NULL;
    for (i = 0; i < NUM_NODE_LISTS; i++) {
        cut_node_lists[i] = NULL;
    }
    cut_camera_pos_ptr = cutscene_UpdateCamera(&view, cut_data, camera_index, &cut_camera.matrix, 0.0f);
    cutscene_StartSounds(cut_data, &cut_camera.matrix);

    for (;;) {
        dt = cutscene_GetFrameTime();
        gsys_ReadInput();
        buttons_Poll();
        cut_time += dt;
        game_time += dt;
        if (cutscene_UpdateFade(cut_overlay_pool, &view, dt)) {
            break;
        }
        fade = cutscene_GetFadeFactor();
        if (fade != 1.0f) {
            SpeechSetVolumeScale(fade);
        }

        /* t runs from 0 to 1 over the cutscene and stops just short of its end */
        t += dt * speed / cut_data->Duration;
        t = t < 0.99995f ? t : 0.99995f;
        cut_frame = (int)(t * cut_data->FrameRate * cut_data->Duration);

        if (kind != CUTSCENE_SPECIAL) {
            if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
                skip = true;
            } else {
                skip = load_save_GetCutsceneSeen(
                    (uchar)(id + (kind != CUTSCENE_INTRO ? NUM_CUTSCENE_LEVELS : 0) + SEEN_INTROS));
            }
        } else if (id == CUTSCENE_LOGOS) {
            skip = cut_frame < 95 ? false : load_save_GetCutsceneSeen(SEEN_LOGOS);
        } else {
            skip = false;
        }
        /* note: this voids the test above: a cutscene can be skipped whether it was seen before or not */
        skip = true;

        if (cutscene_is_ending) {
            /* the parts of the ending that a lower medal does not get to see */
            switch (cut_medal_rank) {
            case MEDAL_NONE:
                if (cut_frame > 545) {
                    cut_finished = 1;
                }
                break;
            case MEDAL_BRONZE:
                if (cut_frame > 545) {
                    cut_finished = 1;
                }
                break;
            case MEDAL_SILVER:
                if (cut_frame > 1150) {
                    cut_finished = 1;
                }
                break;
            }
        }

        if ((current_game.Flags & GAME_FLAG_PLAY_MOVIES) != 0) {
            skip = true;
        }
        if ((current_game.Flags & GAME_FLAG_DEMO) != 0) {
            skip = true;
        }
        skip = skip && (buttons_GetPressed(controller) & BUTTONS_SKIP) != 0;
        if (((current_game.Flags & GAME_FLAG_PLAY_MOVIES) != 0 || (current_game.Flags & GAME_FLAG_DEMO) != 0) && skip) {
            current_game.Flags |= GAME_FLAG_CUTSCENE_SKIPPED;
        }
        skip = skip || cut_finished != 0;
        if (((uint)cut_frame >= cut_data->NumFrames - 10 || skip) && !cutscene_IsFading()) {
            /* the ending fades more slowly */
            cutscene_StartFade(cut_overlay_pool, &view, (float)(cutscene_is_ending ? 6 : 16));
            sndVolume(0, cutscene_is_ending ? 1350 : 300, SND_MUSIC_VOLGROUPS);
            sndVolume(0, 300, SND_FX_VOLGROUPS);
        }

        FUN_00573d40();
        camera_index = cutscene_RunEvents(cut_data, cut_frame, camera_index, t, false);
        cut_camera_pos_ptr = cutscene_UpdateCamera(&view, cut_data, camera_index, &cut_camera.matrix, t);
        cutscene_BeginFrame(&view, &cut_camera.matrix);
        cutscene_UpdateObjects(&view, cut_data, t, dt);
        cutscene_UpdateWingRotations(t);
        cutscene_UpdateEffects(&view, dt);
        cutscene_UpdateEmitters(cut_data, dt);

        msg_dt = dt;
        message_Send(group_ids[GROUP_ENEMY_BUILDINGS], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[GROUP_FRIENDLY_BUILDINGS], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[GROUP_EFFECTS], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[3], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[4], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[GROUP_ENEMY_VEHICLES], MSG_UPDATE, &msg_dt);
        message_Send(group_ids[GROUP_DLIGHTS], MSG_UPDATE, &msg_dt);
        world_water_Update(dt);
        tex_anim_Update(dt);
        world_water_AnimateTextures(dt);

        if (kind == CUTSCENE_SPECIAL) {
            switch (id) {
            case CUTSCENE_LOGOS:
                speed = cutscene_UpdateLogos(cut_frame);
                break;
            case CUT_SCENE_ENDING:
                cutscene_UpdateEnding(cut_frame, dt);
                break;
            }
        }
        l3d_CreateObjectsAt(cut_camera_pos_ptr);
        cutscene_DrawObjects(&view, (uchar)id);
        SpeechUpdate(dt);
        Subtitles_Update(dt);
        cutscene_UpdateSounds(cut_data, &cut_camera.matrix, dt);
        hal_BeginFrame();
        cutscene_DrawFrame(&view, (uchar)id);
        hal_EndFrame();
        hal_RenderFrame();
        CheckSnapKey();
    }

    hal_WaitIdle();
    cutscene_EndFade(cut_overlay_pool, &view);
    audio_FreeSndFiles();
    cutscene_Unload(cut_data);
    cutscene_UnloadLevel();
    cutscene_ExitSceneForMission();
    if (kind == CUTSCENE_SPECIAL || (current_game.Flags & GAME_FLAG_DEMO) != 0) {
        current_game.Volumes[MUSIC_VOLUME] = old_music_volume;
        current_game.Volumes[EFFECTS_VOLUME] = old_effects_volume;
        current_game.Volumes[VOICE_VOLUME] = old_voice_volume;
        load_save_ApplyAudioSettings();
        current_game.Flags &= ~GAME_FLAG_HIGH_RES;
        if (old_flag != 0) {
            current_game.Flags |= GAME_FLAG_HIGH_RES;
        }
    }
    cutscene_playing = false;
    cutscene_after_level = false;
    cutscene_is_ending = false;
    if (kind == CUTSCENE_SPECIAL && id == CUTSCENE_LOGOS) {
        load_save_SetCutsceneSeen(SEEN_LOGOS);
    }
    if ((current_game.Flags & GAME_FLAG_DEMO) == 0 && kind != CUTSCENE_SPECIAL) {
        load_save_SetCutsceneSeen((uchar)(id + (kind != CUTSCENE_INTRO ? NUM_CUTSCENE_LEVELS : 0) + SEEN_INTROS));
    }
    FUN_0048886a();
}

/* The camera's position in the running cutscene, or in the last one after it; NULL before the first. */
hal_vec3 *__cdecl cutscene_GetCameraPos(void)
{
    return cut_camera_pos_ptr;
}

/* Whether there is a cutscene id of a kind: an intro and an extro for each of levels 0 to 15, and as special ones
   the ending and the logos. */
bool __cdecl cutscene_Exists(uchar id, uchar kind)
{
    bool valid;

    valid = false;
    if (kind == CUTSCENE_INTRO) {
        valid = true;
    }
    if (kind == CUTSCENE_EXTRO) {
        valid = true;
    }
    if (id >= NUM_CUTSCENE_LEVELS) {
        valid = false;
    }
    if (id == CUT_SCENE_ENDING && kind == CUTSCENE_SPECIAL) {
        valid = true;
    }
    if (id == CUTSCENE_LOGOS && kind == CUTSCENE_SPECIAL) {
        valid = true;
    }
    return valid;
}

/* Loads the record "cuts/id<id>_<kind>", sorts its events, creates its objects (cut_objs) and loads its songs.
   Returns the record. cutscene_Exists must have accepted id and kind. */
cutscene_data *__cdecl cutscene_Load(uchar id, uchar kind)
{
    char path[32];
    cutscene_data *cuts;
    uint i;
    int last;

    sprintf(path, "cuts/id%d_%s", id, cut_kind_names[kind]);
    cuts = data_LoadResourceFlags(path, 0x100);
    cutscene_ProcessActions(cuts, current_game.Craft);
    cut_event_index = 0;
    if (id == CUTSCENE_LOGOS && (current_game.Cheats[0] & CHEAT_CAR) != 0) {
        /* cutscene_SpawnObjectsFromList loads the car for this name */
        strcpy(cuts->Objects[32].Name, "pl_crafts/vwing");
        strcpy(cuts->Objects[35].Name, "pl_crafts/vwing");
    }

    cut_objs = gsys_malloc(cuts->NumObjects * sizeof(cutscene_obj), 0x100);
    if (cut_objs == NULL) {
        _assert("cut_objs", CUTSCENE_C_FILE, 1294);
    }
    memset(cut_objs, 0, cuts->NumObjects * sizeof(cutscene_obj));
    for (i = 0; i < cuts->NumObjects; i++) {
        cut_objs[i].Hidden = 0;
        cut_objs[i].AnimRate = 5.0f;
        cut_objs[i].ParticleGen = NODE_NIL;
        hal_mtx_SetIdentity(&cut_objs[i].WorldMatrix);

        /* NameLen is the index of the last character that belongs to the model's name: a number at the end, with
           the underscores in and before it, is left out, but for the T-16's */
        last = strlen(cuts->Objects[i].Name) - 1;
        cut_objs[i].NameLen = (uchar)last;
        if (strcmp(cuts->Objects[i].Name, "pl_crafts/t16") != 0 && cuts->Objects[i].Name[last] >= '0'
            && cuts->Objects[i].Name[last] <= '9') {
            while ((cuts->Objects[i].Name[last] >= '0' && cuts->Objects[i].Name[last] <= '9')
                   || cuts->Objects[i].Name[last] == '_') {
                last--;
            }
            cut_objs[i].NameLen = (uchar)last;
        }
    }

    cutscene_SortEvents(cuts);
    /* the first pass loads the models, the second creates the objects */
    cutscene_SpawnObjectsFromList(cuts, id, false);
    sfx_obj_Init();
    cutscene_SpawnObjectsFromList(cuts, id, true);
    if (id != LEVEL_TALORAAN) {
        FUN_004cf997(24000);
    }
    cutscene_LoadSongs(cuts);
    for (i = 0; i < NUM_CUTSCENE_HANDLES; i++) {
        cut_song_handles[i] = -1;
        cut_sfx_handles[i] = -1;
    }
    return cuts;
}

/* Does nothing: the counterpart of cutscene_Load. */
void __cdecl cutscene_Unload(cutscene_data *cuts)
{
}

/* Loads the world of game_level, which has to be id already, and what the effects, weapons and speech of a cutscene
   need, with the fog, the clear color, the backdrops and the models that single cutscenes have of their own. kind is
   not used: cutscene_is_ending, which has to be set too, tells the ending from the cutscenes of level 3. */
void __cdecl cutscene_SetupLevel(int id, uchar kind)
{
    object_Init();
    world_fog_start_frac = 0.9f;
    world_fog_unread = 5.0f;
    hal_EnableFog(true);
    world_LoadLevel(cut_level_tiles[id]);
    world_SetViewDists(16.0f, 24.0f);
    world_SetViewScale(1.4117647f);
    world_node_id = message_CreateObject(world_Handler, NULL, OBJ_UMEM_OWN, 100);
    if (world_node_id == NODE_NIL) {
        _assert("world_node_id != NODE_NIL", CUTSCENE_C_FILE, 1427);
    }

    switch (id) {
    case 2:
        world_fog_start_frac = 0.3f;
        break;
    case CUT_SCENE_ENDING:
        if (cutscene_is_ending) {
            world_clear_color.r = 0;
            world_clear_color.g = 0;
            world_clear_color.b = 0;
            cut_big_cor = cutscene_LoadBackdrop("big_cor", 64, 32, false);
            layer_util_AddLayer(cut_layer_pool, cutscene_GetBackdropLayer(cut_big_cor), 20);
            cutscene_CreateFireColors();
        }
        break;
    case LEVEL_CONSTRUCTION_YARDS:
        object_LoadHMTAndHOB("imp_stuff/atst", NULL, 1, 0);
        object_LoadHMTAndHOB("imp_stuff/atat", NULL, 1, 0);
        break;
    case LEVEL_CALAMARI:
        object_LoadHMTAndHOB("imp_stuff/wrld_dvfx", NULL, 0, 0);
        break;
    case CUTSCENE_LOGOS:
        world_SetViewScale(1.0f);
        world_clear_color.r = 255;
        world_clear_color.g = 255;
        world_clear_color.b = 255;
        cut_nin_pc = cutscene_LoadBackdrop("nin_pc", 64, 32, false);
        cut_f5 = cutscene_LoadBackdrop("f5", 64, 32, false);
        cut_factor = cutscene_LoadBackdrop("factor", 128, 32, true);
        layer_util_AddLayer(cut_layer_pool, cutscene_GetBackdropLayer(cut_nin_pc), 20);
        layer_util_AddLayer(cut_layer_pool, cutscene_GetBackdropLayer(cut_f5), 22);
        layer_util_AddLayer(cut_layer_pool, cutscene_GetBackdropLayer(cut_factor), 20);
        world_fog_start_frac = 0.975f;
        world_fog_unread = 5.0f;
        break;
    }

    weapons_Init();
    tex_anim_Init(16);
    shadows_InitMaterials();
    particle_Init();
    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
}

/* Frees the speech package and the world that cutscene_SetupLevel loaded. */
void __cdecl cutscene_UnloadLevel(void)
{
    SpeechFreePackage();
    world_UnloadLevel();
}

/* Empties the view's nodes, the node lists and the rectangles to clear for a new frame, fills cut_draw_msg, whose
   camera comes from the matrix camera, and makes cut_camera_node with its mesh of sprites anew, without any sprite,
   at the camera's position. cutscene_DrawObjects links that node into the view. */
void __cdecl cutscene_BeginFrame(hal_view *view, hal_matrix *camera)
{
    uchar i;

    view->nodes = NULL;
    for (i = 0; i < NUM_NODE_LISTS; i++) {
        cut_node_lists[i] = NULL;
    }
    cut_draw_msg.view = view;
    cut_draw_msg.lists[0] = &cut_node_lists[0];
    cut_draw_msg.lists[1] = &cut_node_lists[1];
    cut_draw_msg.lists[2] = &cut_node_lists[2];
    cut_draw_msg.lists[3] = &cut_node_lists[3];
    cut_draw_msg.clear_rects = &cut_clear_rect_list;
    cut_draw_msg.sprites = &cut_camera_mesh;
    cut_clear_rect_list.num = 0;
    cut_clear_rect_list.rects = cut_clear_rects;
    obj_common_SetFromMatrix(&cut_draw_msg.camera, camera);

    cut_camera_node.next = cut_camera_node.prev = cut_camera_node.parent = cut_camera_node.child = NULL;
    cut_camera_node.field_0x14 = 0;
    cut_camera_node.meshes = &cut_camera_mesh;
    hal_mtx_SetTranslate(&cut_camera_node.matrix, cut_draw_msg.camera.pos.x, cut_draw_msg.camera.pos.y,
                         cut_draw_msg.camera.pos.z);
    cut_camera_mesh.next = cut_camera_mesh.prev = cut_camera_mesh.instance_of = NULL;
    cut_camera_mesh.format = HAL_MESH_BILLBOARDS | EFFECT_MESH_FORMAT;
    cut_camera_mesh.lights = NULL;
    cut_camera_mesh.vertex_num = cut_camera_mesh.num_normals = 0;
    cut_camera_mesh.list.sprite = NULL;
    hal_InitMesh(&cut_camera_mesh);
}

/* Has the game objects of six groups and then the world draw themselves, and puts cut_camera_node at the head of the
   view's nodes. id is not used. */
void __cdecl cutscene_DrawObjects(hal_view *view, uchar id)
{
    message_Send(group_ids[3], MSG_DRAW, &cut_draw_msg);
    message_Send(group_ids[4], MSG_DRAW, &cut_draw_msg);
    message_Send(group_ids[GROUP_ENEMY_BUILDINGS], MSG_DRAW, &cut_draw_msg);
    message_Send(group_ids[GROUP_FRIENDLY_BUILDINGS], MSG_DRAW, &cut_draw_msg);
    message_Send(group_ids[GROUP_EFFECTS], MSG_DRAW, &cut_draw_msg);
    message_Send(group_ids[GROUP_ENEMY_VEHICLES], MSG_DRAW, &cut_draw_msg);
    message_Send(world_node_id, MSG_DRAW, &cut_draw_msg);

    cut_camera_node.next = view->nodes;
    if (cut_camera_node.next != NULL) {
        cut_camera_node.next->prev = &cut_camera_node;
    }
    cut_camera_node.prev = NULL;
    view->nodes = &cut_camera_node;
}

/* Draws a frame of cutscene id in passes, one after the other: the first node list with the backdrops, the second
   node list, the view's own nodes with the overlay layers and the subtitles, and, while cut_show_ywing is set and
   the model is loaded, the Y-wing overlay with clipping planes of its own and the depth buffer cleared for it.
   While cut_blank_frames is above 0, it counts that down instead and draws only the subtitles on black. */
void __cdecl cutscene_DrawFrame(hal_view *view, uchar id)
{
    hal_node *saved;
    float old_near;
    float old_far;

    if (cut_blank_frames > 0) {
        hal_SetClearColor(0, 0, 0);
        hal_SetClearRects(NULL);
        hal_EnableClear(true);
        view->nodes = NULL;
        view->front_layers = NULL;
        view->back_layers = NULL;
        Subtitles_Draw(view);
        hal_DrawView(view);
        cut_blank_frames--;
        return;
    }

    if (id != CUTSCENE_LOGOS) {
        if (id == LEVEL_TALORAAN) {
            hal_EnableClear(false);
        } else if (cut_clear_rect_list.num == 0) {
            hal_EnableClear(false);
        } else {
            hal_SetClearRects(&cut_clear_rect_list);
            hal_EnableClear(true);
        }
    } else {
        hal_EnableClear(true);
    }

    saved = view->nodes;
    view->nodes = cut_node_lists[0];
    view->front_layers = NULL;
    view->back_layers = layer_util_LinkVisibleLayers(cut_layer_pool);
    hal_SetClearColor(world_clear_color.r, world_clear_color.g, world_clear_color.b);
    hal_DrawView(view);
    hal_FlushLists();

    hal_EnableClear(false);
    view->back_layers = NULL;
    view->nodes = cut_node_lists[1];
    if (cut_skip_list1_head != 0) {
        view->nodes = view->nodes->next;
    }
    hal_DrawView(view);
    hal_FlushLists();

    view->nodes = saved;
    view->front_layers = layer_util_LinkVisibleLayers(cut_overlay_pool);
    Subtitles_Draw(view);
    hal_DrawView(view);

    if (cut_ywng != NULL && cut_show_ywing != 0) {
        hal_FlushLists();
        /* note: the pass just drawn is drawn once more; its front layers stay in the view for the next one too */
        hal_DrawView(view);
        old_near = view->near_clip;
        old_far = view->far_clip;
        view->near_clip = 0.1171875f;
        view->far_clip = 27.34375f;
        hal_EnableClear(true);
        hal_EnableColorClear(false);
        hal_EnableDepthClear(true);
        hal_SetClearRects(NULL);
        view->nodes = NULL;
        cut_ywng->parts[0].next = view->nodes;
        if (cut_ywng->parts[0].next != NULL) {
            cut_ywng->parts[0].next->prev = &cut_ywng->parts[0];
        }
        cut_ywng->parts[0].prev = NULL;
        view->nodes = &cut_ywng->parts[0];
        hal_DrawView(view);
        hal_EnableColorClear(true);
        hal_EnableClear(false);
        view->near_clip = old_near;
        view->far_clip = old_far;
    }
}

/* Moves the camera to where the tracks of cuts->Cameras[camera] have it at t (0 to 1 over the cutscene): sets the
   view's field of view and matrix, matrix (the camera's own, to the world, scaled in x and y by the view's height
   over the screen's), cut_camera_pos and the position of cut_camera, which becomes the first viewport's camera, and
   places the Y-wing overlay. Returns &cut_camera_pos. */
hal_vec3 *__cdecl cutscene_UpdateCamera(hal_view *view, cutscene_data *cuts, uchar camera, hal_matrix *matrix, float t)
{
    hal_quat rot;
    hal_vec3 axis;
    float angle;

    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Fov], &view->fov, t, 8.0f, true);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Pos[0]], &cut_camera_pos.x, t, 8.0f, false);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Pos[1]], &cut_camera_pos.y, t, 8.0f, false);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Pos[2]], &cut_camera_pos.z, t, 8.0f, false);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Angle], &angle, t, 2.5f, true);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Axis[0]], &axis.x, t, 2.5f, true);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Axis[1]], &axis.y, t, 2.5f, true);
    cutscene_EvalTrack(&cuts->Keys[cuts->Cameras[camera].Axis[2]], &axis.z, t, 2.5f, true);
    /* the tracks count four to a unit of the world */
    cut_camera_pos.x *= 0.25f;
    cut_camera_pos.y *= 0.25f;
    cut_camera_pos.z *= 0.25f;

    hal_mtx_SetScale(matrix, (float)cut_view_height / cut_screen_height, (float)cut_view_height / cut_screen_height,
                     1.0f);
    hal_quat_SetAxisAngleNormalized(&rot, &axis, angle);
    hal_mtx_RotateQuat(matrix, &rot);
    hal_mtx_Translate(matrix, cut_camera_pos.x, cut_camera_pos.y, cut_camera_pos.z);
    viewports[0].cam = &cut_camera;
    cut_camera.pos = cut_camera_pos;
    hal_mtx_Invert(&view->matrix, matrix);
    cutscene_UpdateYwing(&cut_camera_pos, &rot);
    return &cut_camera_pos;
}

/* Writes the value of a track at t (0 to 1 over the cutscene) to out: a Catmull-Rom spline through the track's
   values at four times that lie rate frames apart, two up to t and two after it. Where one of the four falls outside
   0 to 1, and for a track that is not smooth while cut_linear_tracks is set, it is the plain cutscene_EvalLinear. */
void __cdecl cutscene_EvalTrack(cutscene_key *keys, float *out, float t, float rate, bool smooth)
{
    float times[4];
    float values[4];
    float weights[4];
    ushort key_indices[4];
    ushort i;
    int sample;
    float span;
    float u;
    float u2;
    float u3;

    sample = (int)(cut_data->NumFrames / rate * t);
    times[0] = (sample - 1) / (cut_data->NumFrames / rate);
    times[1] = sample / (cut_data->NumFrames / rate);
    times[2] = (sample + 1) / (cut_data->NumFrames / rate);
    times[3] = (sample + 2) / (cut_data->NumFrames / rate);
    if (times[0] < 0.0f || times[2] > 1.0f || times[3] > 1.0f || (cut_linear_tracks != 0 && !smooth)) {
        cutscene_EvalLinear(keys, out, t);
        return;
    }

    for (i = 0; i < 4; i++) {
        key_indices[i] = cutscene_EvalLinear(keys, &values[i], times[i]);
    }
    span = times[2] - times[1];
    if (span < 5e-05f) {
        span = 5e-05f;
    }
    u = (t - times[1]) / span;
    u2 = u * u;
    u3 = u2 * u;
    weights[0] = -0.5f * u3 + u2 + -0.5f * u;
    weights[1] = 1.5f * u3 + -2.5f * u2 + 1.0f;
    weights[2] = -1.5f * u3 + 2.0f * u2 + 0.5f * u;
    weights[3] = 0.5f * u3 + -0.5f * u2;
    *out = weights[0] * values[0] + weights[1] * values[1] + weights[2] * values[2] + weights[3] * values[3];
}

/* Writes the value at t of a track of straight segments to out and returns the index of the key it starts from: the
   last one before the first key whose Time is above t, or key 0. The track has to have a key whose Time is above t:
   nothing else ends the search. */
ushort __cdecl cutscene_EvalLinear(cutscene_key *keys, float *out, float t)
{
    ushort k;

    k = 0;
    while (keys[k].Time <= t) {
        k++;
    }
    if (k != 0) {
        k--;
    }
    *out = (t - keys[k].Time) * keys[k].Slope + keys[k].Value;
    return k;
}

/* Goes through the cutscene's objects that have a model and finds the type of each in CUT_TypeData by the last part
   of its name, without an "l_" in front of it; a name that is not there gets the last entry, "***".
   create false: loads the models' files, each once, but for objects whose whole name starts with "l_".
   create true: makes the instances, with the effects, the shadow and the animation their types ask for, in cut_objs,
   which has to be allocated, cleared and have its NameLen set; for the other call too. cutscene_Load makes both
   calls, the loading one first.
   Both forget the animation sets that CUT_AnimData held, without freeing them. id is the cutscene's number, which
   matters only for the car cheat in CUTSCENE_LOGOS. */
void __cdecl cutscene_SpawnObjectsFromList(cutscene_data *cuts, uchar id, bool create)
{
    char lower_name[64];
    char loaded_models[60][32];
    char name[64];
    char *model;
    uchar num_loaded;
    uchar lod_index;
    uchar j;
    short i;
    short base;
    short pos;
    bool already_loaded;

    num_loaded = 0;
    for (i = 0; i < 32; i++) {
        CUT_AnimData[i] = NULL;
    }

    for (i = 0; i < cuts->NumObjects; i++) {
        if ((cuts->Objects[i].Parent & CUT_OBJ_MODEL) != 0) {
            strcpy(name, cuts->Objects[i].Name);
            name[cut_objs[i].NameLen + 1] = '\0';

            for (base = (short)(strlen(name) - 1); base >= 0; base--) {
                if (name[base] == '/') {
                    base++;
                    break;
                }
            }
            base = base < 0 ? 0 : base;
            if (!cutscene_BytesDiffer(&name[base], "l_", 2)) {
                base += 2;
            }

            strcpy(lower_name, name);
            /* note: only every second character is made lower case, and since pos counts from the start of the name while
               its limit is the length of the last part alone, the last base characters, or all of them, keep their case */
            for (pos = base; (uint)pos < strlen(&lower_name[base]); pos += 2) {
                if (lower_name[pos] >= 'A' && lower_name[pos] <= 'Z') {
                    lower_name[pos] |= 0x20;
                }
            }

            for (lod_index = 0; strcmp(CUT_TypeData[lod_index].Name, "***") != 0; lod_index++) {
                if (strcmp(&lower_name[base], CUT_TypeData[lod_index].Name) == 0) {
                    break;
                }
            }

            if (cutscene_BytesDiffer(name, "l_", 2)) {
                already_loaded = false;
                model = strlen(CUT_TypeData[lod_index].Path) != 0 ? CUT_TypeData[lod_index].Path : name;
                if (id == CUTSCENE_LOGOS && (current_game.Cheats[0] & CHEAT_CAR) != 0 &&
                    strcmp(model, "pl_crafts/vwing") == 0) {
                    model = "pl_crafts/rmobil";
                }
                for (j = 0; j < num_loaded; j++) {
                    if (strcmp(loaded_models[j], model) == 0) {
                        already_loaded = true;
                        break;
                    }
                }
                if (!already_loaded && !create) {
                    /* note: object_LoadHMTAndHOB tests bits 0x2 and 0x4 of its flags, not the 0x1 given here */
                    object_LoadHMTAndHOB(model, NULL, (CUT_TypeData[lod_index].Flags & 0x40) != 0,
                                         (CUT_TypeData[lod_index].Flags & CUT_TYPE_NO_FOG) != 0 ? HAL_MESH_NO_FOG : 0);
                    strcpy(loaded_models[num_loaded], model);
                    num_loaded++;
                }
            }
            if (!create) {
                continue;
            }

            cut_objs[i].Type = lod_index;
            cut_objs[i].Flags = (uchar)CUT_TypeData[lod_index].Flags;
            if ((cut_objs[i].Flags & CUT_TYPE_OWN_MESH) != 0) {
                cut_objs[i].SimpleInstance = object_CreateInstanceCopy(&lower_name[base]);
                if (cut_objs[i].SimpleInstance == NULL) {
                    _assert("cut_objs[i].SimpleInstance", CUTSCENE_C_FILE, 1912);
                }
                cut_objs[i].Instance = &cut_objs[i].SimpleInstance->inst;
                cut_objs[i].Instance->obj->root->meshes->format &= ~HAL_MESH_CACHE;
                cut_objs[i].SimpleInstance->mesh.format &= ~HAL_MESH_CACHE;
            } else {
                cut_objs[i].Instance = object_CreateInstance(&lower_name[base]);
                cut_objs[i].SimpleInstance = NULL;
                if (cut_objs[i].Instance == NULL) {
                    _assert("cut_objs[i].Instance", CUTSCENE_C_FILE, 1919);
                }
                if ((cut_objs[i].Flags & CUT_TYPE_NO_FOG) != 0 && (cut_objs[i].Flags & 0x40) == 0) {
                    object_SetMeshFormat(cut_objs[i].Instance, NULL, HAL_MESH_NO_FOG, 0);
                }
                sfx_holger_InitGlows(&cut_objs[i].Sfx, cut_objs[i].Instance);
            }
            cut_objs[i].Instance->lod_dists = CUT_TypeData[lod_index].LodDist;

            cut_objs[i].CraftFX = NULL;
            if ((cut_objs[i].Flags & CUT_TYPE_CRAFT_FX) != 0) {
                cut_objs[i].CraftFX = craft_fx_Create(cut_objs[i].Instance);
                if (cut_objs[i].CraftFX == NULL) {
                    _assert("cut_objs[i].CraftFX", CUTSCENE_C_FILE, 1933);
                }
            }

            if ((cut_objs[i].Flags & CUT_TYPE_SHADOW) != 0) {
                cut_objs[i].Shadow = shadows_Create(CUT_ShadowData[lod_index].SizeX, CUT_ShadowData[lod_index].SizeZ,
                                                    CUT_ShadowData[lod_index].Type);
                cut_objs[i].Shadow->fade_dist = 7.0f;
                cut_objs[i].Shadow->light_shift = 0.2f;
            }

            cut_objs[i].Anim = CUT_NO_ANIM;
            if (CUT_TypeData[lod_index].AnimName[0] != '\0') {
                if (CUT_AnimData[lod_index] == NULL) {
                    CUT_AnimData[lod_index] = data_LoadResourceFlags(CUT_TypeData[lod_index].AnimName, 0x100);
                    if (CUT_AnimData[lod_index] == NULL) {
                        _assert("CUT_AnimData[lod_index]", CUTSCENE_C_FILE, 1948);
                    }
                    hal_anim_RelocateSet(CUT_AnimData[lod_index]);
                }
                cut_objs[i].Anim = hal_anim_Attach(cut_objs[i].Instance->parts[0].child, CUT_AnimData[lod_index]);
                cut_objs[i].AnimHandle = hal_anim_Start(cut_objs[i].Anim, 0);
                hal_anim_SetDuration(cut_objs[i].Anim, 1.0f);
            }

            if ((cut_objs[i].Flags & 0x8) != 0 && (current_game.Flags & GAME_FLAG_HIGH_RES) == 0) {
                object_SetMeshFormat(cut_objs[i].Instance, NULL, 0x20000000, 0);
                object_UncacheInstance(cut_objs[i].Instance);
            }
            if (cut_objs[i].Type == CUT_TYPE_WRLD_DVSTR) {
                worlddevastator_CreateVortices(NULL, cut_objs[i].Instance);
            }
        }
    }
}

/* Returns whether the first n bytes of a and b differ. They are compared as bytes: a 0 does not end them. n has to be
   below 65536, which the 16-bit counter never reaches. */
bool __cdecl cutscene_BytesDiffer(char *a, char *b, uint n)
{
    ushort i;

    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return true;
        }
    }
    return false;
}

/* Places the cutscene's objects for one frame, at t, the part of the cutscene that has passed (0 to 1), and links them
   for drawing: objects without a parent into view->nodes, the others under their parent's Node, shadows into
   cut_node_lists[1]. An object with a model that is hidden, or whose bounding sphere lies outside the view, is taken out
   again; the other models have their animation, craft effects and glows brought up to date, the glows' blinking by the
   time step dt. Hidden does nothing to an object without a model, nor to what hangs from it.
   view needs its camera set and its node list started (cutscene_BeginFrame empties it). */
void __cdecl cutscene_UpdateObjects(hal_view *view, cutscene_data *cuts, float t, float dt)
{
    uint i;
    obj_common common;
    float radius;
    float depth;

    for (i = 0; i < cuts->NumObjects; i++) {
        switch (cuts->Objects[i].Parent & CUT_OBJ_MODEL) {
        case CUT_OBJ_MODEL:
            cutscene_ComputeObjectMatrix(cuts, (uchar)i, &cut_objs[i].Instance->parts[0].matrix, t);
            break;
        default:
            cutscene_ComputeObjectMatrix(cuts, (uchar)i, &cut_objs[i].Node.matrix, t);
            break;
        }
    }

    /* note: this follows the parent links that the last call left; those of this frame are made below */
    cutscene_UpdateWorldMatrices(cuts);

    for (i = 0; i < cuts->NumObjects; i++) {
        if (cut_objs[i].Instance != NULL) {
            cut_objs[i].Instance->parts[0].prev = NULL;
            cut_objs[i].Instance->parts[0].next = NULL;
            cut_objs[i].Instance->parts[0].parent = NULL;
        } else {
            cut_objs[i].Node.child = NULL;
            cut_objs[i].Node.prev = NULL;
            cut_objs[i].Node.next = NULL;
            cut_objs[i].Node.parent = NULL;
        }
    }

    for (i = 0; i < cuts->NumObjects; i++) {
        switch (cuts->Objects[i].Parent & CUT_OBJ_MODEL) {
        case CUT_OBJ_MODEL:
            if ((cuts->Objects[i].Parent & CUT_OBJ_PARENT_MASK) == CUT_OBJ_NO_PARENT) {
                CUT_LINK_NODE(view->nodes, &cut_objs[i].Instance->parts[0]);
            } else {
                cutscene_AttachNode(&cut_objs[i].Instance->parts[0],
                                    &cut_objs[cuts->Objects[i].Parent & CUT_OBJ_PARENT_MASK].Node);
            }
            if ((cut_objs[i].Flags & CUT_TYPE_SHADOW) != 0 && cut_objs[i].Hidden == 0) {
                obj_common_SetFromMatrix(&common, &cut_objs[i].WorldMatrix);
                common.pos.x += CUT_ShadowData[cut_objs[i].Type].OffsetX;
                common.pos.z += CUT_ShadowData[cut_objs[i].Type].OffsetZ;
                shadows_Draw(&cut_node_lists[1], view, &common, cut_objs[i].Shadow);
            }
            break;
        default:
            if ((cuts->Objects[i].Parent & CUT_OBJ_PARENT_MASK) == CUT_OBJ_NO_PARENT) {
                CUT_LINK_NODE(view->nodes, &cut_objs[i].Node);
            } else {
                cutscene_AttachNode(&cut_objs[i].Node,
                                    &cut_objs[cuts->Objects[i].Parent & CUT_OBJ_PARENT_MASK].Node);
            }
            break;
        }
    }

    for (i = 0; i < cuts->NumObjects; i++) {
        if ((cuts->Objects[i].Parent & CUT_OBJ_MODEL) != 0) {
            radius = cut_objs[i].Instance->obj->radius * cut_objs[i].Scale;
            if (!hal_IsSphereVisible(view, &view->matrix, &cut_objs[i].WorldPos, radius, &depth) ||
                cut_objs[i].Hidden != 0) {
                cutscene_DetachNode(&view->nodes, &cut_objs[i].Instance->parts[0]);
            } else {
                if (cut_objs[i].Anim != CUT_NO_ANIM) {
                    hal_anim_SetTime(cut_objs[i].Anim, (float)fmod(t * cut_objs[i].AnimRate, 1.0));
                    hal_anim_UpdateMatrices(cut_objs[i].Anim);
                }
                if ((cut_objs[i].Flags & CUT_TYPE_CRAFT_FX) != 0) {
                    craft_fx_Update(cut_objs[i].CraftFX, cut_camera_pos_ptr, 6.0f);
                }
                if (cut_objs[i].SimpleInstance == NULL && cut_objs[i].Sfx.kind != GLOW_NONE) {
                    sfx_holger_UpdateGlows(&cut_objs[i].Sfx, cut_objs[i].Instance, dt);
                    sfx_holger_DrawGlows(&cut_objs[i].Sfx, cut_objs[i].Instance, &cut_draw_msg);
                }
            }
        }
    }
}

/* Makes the matrix of object index, relative to its parent, at t, the part of the cutscene that has passed (0 to 1): the
   object is turned and scaled about its pivot and then moved to its position. The values come from the object's tracks
   (CUT_OBJ_KEYED) or are constant. The scale is 1 for an object without a model, the type's for one whose name starts
   with "l_", and otherwise 2/9 of the object's own, times the type's where that is not 0; it goes into the object's
   Scale too, without cut_medal_scale, by which the medal is scaled once more. Returns &cut_obj_pos, where the position
   stays until the next call. */
hal_vec3 * __cdecl cutscene_ComputeObjectMatrix(cutscene_data *cuts, uchar index, hal_matrix *matrix, float t)
{
    cutscene_obj_def *def;
    hal_vec3 pivot;
    hal_quat rot;
    float angle;
    hal_vec3 axis;
    float scale;
    float type_scale;

    def = &cuts->Objects[index];
    switch (def->Parent & CUT_OBJ_KEYED) {
    case CUT_OBJ_KEYED:
        cutscene_EvalTrack(&cuts->Keys[def->Pos[0].Key], &cut_obj_pos.x, t, 6.0f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Pos[1].Key], &cut_obj_pos.y, t, 6.0f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Pos[2].Key], &cut_obj_pos.z, t, 6.0f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Scale.Key], &scale, t, 6.0f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Pivot[0].Key], &pivot.x, t, 3.5f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Pivot[1].Key], &pivot.y, t, 3.5f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Pivot[2].Key], &pivot.z, t, 3.5f, false);
        cutscene_EvalTrack(&cuts->Keys[def->Axis[0].Key], &axis.x, t, 3.5f, true);
        cutscene_EvalTrack(&cuts->Keys[def->Axis[1].Key], &axis.y, t, 3.5f, true);
        cutscene_EvalTrack(&cuts->Keys[def->Axis[2].Key], &axis.z, t, 3.5f, true);
        cutscene_EvalTrack(&cuts->Keys[def->Angle.Key], &angle, t, 3.5f, true);
        break;
    default:
        cut_obj_pos.x = def->Pos[0].Value;
        cut_obj_pos.y = def->Pos[1].Value;
        cut_obj_pos.z = def->Pos[2].Value;
        scale = def->Scale.Value;
        pivot.x = def->Pivot[0].Value;
        pivot.y = def->Pivot[1].Value;
        pivot.z = def->Pivot[2].Value;
        axis.x = def->Axis[0].Value;
        axis.y = def->Axis[1].Value;
        axis.z = def->Axis[2].Value;
        angle = def->Angle.Value;
        break;
    }

    cut_obj_pos.x *= 0.25f;
    cut_obj_pos.y *= 0.25f;
    cut_obj_pos.z *= 0.25f;
    pivot.x *= 0.25f;
    pivot.y *= 0.25f;
    pivot.z *= 0.25f;

    if ((def->Parent & CUT_OBJ_MODEL) != 0) {
        if (!cutscene_BytesDiffer(def->Name, "l_", 2)) {
            scale = CUT_TypeData[cut_objs[index].Type].Scale;
        } else {
            type_scale = CUT_TypeData[cut_objs[index].Type].Scale;
            scale *= 0.22222222f;
            if (type_scale != 0.0f) {
                scale *= type_scale;
            }
        }
    } else {
        scale = 1.0f;
    }
    cut_objs[index].Scale = scale;

    hal_mtx_SetTranslate(matrix, -pivot.x, -pivot.y, -pivot.z);
    switch (cut_objs[index].Type) {
    case CUT_TYPE_CLOUDCAR:
        hal_mtx_RotateY(matrix, 180.0f);
        break;
    case CUT_TYPE_END_MEDAL:
        hal_mtx_RotateY(matrix, 180.0f);
        break;
    }
    hal_quat_SetAxisAngleNormalized(&rot, &axis, angle);
    hal_mtx_RotateQuat(matrix, &rot);
    hal_mtx_Scale(matrix, scale, scale, scale);
    switch (cut_objs[index].Type) {
    case CUT_TYPE_END_MEDAL:
        hal_mtx_Scale(matrix, cut_medal_scale, cut_medal_scale, cut_medal_scale);
        break;
    }
    hal_mtx_Translate(matrix, pivot.x + cut_obj_pos.x, pivot.y + cut_obj_pos.y, pivot.z + cut_obj_pos.z);
    return &cut_obj_pos;
}

/* Makes node the last child of parent. node->next has to be NULL already: it is set only for a first child. */
void __cdecl cutscene_AttachNode(hal_node *node, hal_node *parent)
{
    hal_node *last;

    node->parent = parent;
    if (parent->child == NULL) {
        parent->child = node;
        node->prev = NULL;
        node->next = NULL;
    } else {
        for (last = parent->child; last->next != NULL; last = last->next) {
        }
        last->next = node;
        node->prev = last;
    }
}

/* Takes node out of the list that starts at *list or, when it is not there, out of its parent's children; an assert
   fails when it is in neither. node's own links stay as they are.
   note: where node was the first of either list, the prev of the node behind it goes on pointing to node. */
void __cdecl cutscene_DetachNode(hal_node **list, hal_node *node)
{
    hal_node *cur;
    hal_node *parent;

    if (*list == node) {
        *list = node->next;
        return;
    }
    for (cur = *list; cur != NULL; cur = cur->next) {
        if (cur == node) {
            if (node->prev != NULL) {
                node->prev->next = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            }
            return;
        }
    }

    parent = node->parent;
    if (parent == NULL) {
        _assert("parent", CUTSCENE_C_FILE, 2019);
    }
    if (parent->child == node) {
        parent->child = node->next;
        return;
    }
    for (cur = parent->child; cur != NULL; cur = cur->next) {
        if (cur == node) {
            if (node->prev != NULL) {
                node->prev->next = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            }
            return;
        }
    }
    _assert("FALSE", CUTSCENE_C_FILE, 2037);
}

/* Runs the events from cut_event_index on, up to the first one whose Frame is past frame, and counts cut_event_index
   on. camera is the camera in use; the result is the one to use from now on, another one after a CUT_EVENT_CAMERA. t is
   the time as a part of the cutscene's length, which a turn of the wings starts at. silent leaves the speech and the
   sound effects of CUT_EVENT_PLAY_SFX out, but not the songs or the sound of a shot. */
uchar __cdecl cutscene_RunEvents(cutscene_data *cuts, uint frame, uchar camera, float t, bool silent)
{
    hal_vec3 down = {0.0f, 1.0f, 0.0f};
    hal_rgba color = {255, 255, 255, 128};
    uchar new_camera = camera;
    uint i;

    /* note: only the size of the table is tested here, so a call after the one that ran the last event goes on to the
       entries behind it */
    while (cut_event_index < CUT_MAX_EVENTS && cuts->Events[cut_event_index].Frame <= frame) {
        cutscene_event *ev = &cuts->Events[cut_event_index];

        switch (ev->Type) {
        case CUT_EVENT_SPEECH:
            /* 0x2 is one of the two bits that have the music and the effects lowered before the clip starts */
            if (!silent)
                SpeechQueueLine(ev->Args[0], (uchar)(ev->Args[1] != 0 ? ev->Args[1] : MAX_VOLUME), 0.0f,
                                SPEECH_SUBTITLE | 0x2);
            break;

        case CUT_EVENT_CAMERA:
            new_camera = (uchar)ev->Args[0];
            cut_blank_frames = CUTSCENE_BLANK_FRAMES;
            break;

        case CUT_EVENT_PLAY_SFX:
            if (!silent) {
                ev->Args[3] &= CUT_SLOT_MASK;
                cut_sfx_handles[ev->Args[3]] =
                    sndFXStart(cut_sfx_ids[ev->Args[0]], (uchar)(ev->Args[1] == 0 ? MAX_VOLUME : ev->Args[1]),
                               (uchar)(ev->Args[2] == 0 ? SND_PAN_CENTER : ev->Args[2]));
            }
            break;

        case CUT_EVENT_EXPLOSION: {
            float size = ev->Args[1] == 0 ? 1.0f : (float)ev->Args[1] / 500.0f;

            switch (ev->Args[2]) {
            case CUT_EXPLOSION_NORMAL:
                explosions_CreateExplosion(&cut_objs[ev->Args[0]].WorldPos, size);
                weapons_CreateExplosionLight(&cut_objs[ev->Args[0]].WorldPos);
                break;

            case CUT_EXPLOSION_ION:
                sfx_jens_CreateIonEffect(&cut_objs[ev->Args[0]].WorldPos, NODE_NIL, size, false);
                break;

            case CUT_EXPLOSION_SHOCKS:
                sfx_holger_CreateShock(SHOCK_SMALL, &cut_objs[ev->Args[0]].WorldPos, &down, &color, 0.5f, size, 1.5f,
                                       0.7f);
                size *= 0.9f;
                sfx_holger_CreateShock(SHOCK_SMALL, &cut_objs[ev->Args[0]].WorldPos, &down, &color, 0.5f, size, 1.5f,
                                       1.4f);
                size *= 0.9f;
                sfx_holger_CreateShock(SHOCK_SMALL, &cut_objs[ev->Args[0]].WorldPos, &down, &color, 0.5f, size, 1.5f,
                                       2.1f);
                break;

            case CUT_EXPLOSION_DEBRIS:
                for (i = 0; i < 8; i++) {
                    hal_vec3 pos;
                    hal_vec3 vel;
                    float debris_size;
                    float rate;

                    sfx_holger_GetRandomDir(&pos, &vel, 1.0f, 15, 75, i * 45);
                    sfx_holger_ScaleRandom(&vel, 0.3f, 0.8f);
                    debris_size = ((float)(rand() & 0x7f) - 64.0f) / 256.0f + 0.7f;
                    rate = ((float)(rand() & 0x7f) - 64.0f) / 12.8f + 14.0f;
                    sfx_holger_CreateDebris(&cut_objs[ev->Args[0]].WorldPos, &vel, rate, debris_size, 0.8f);
                }
                break;

            case CUT_EXPLOSION_WATER:
                sfx_jens_CreateWaterColumn(&cut_objs[ev->Args[0]].WorldPos, size / 10.0f, size, size / 10.0f, size,
                                           1.0f);
                break;
            }
            break;
        }

        case CUT_EVENT_HIDE:
            cut_objs[ev->Args[0]].Hidden = 1;
            /* note: the index is tested only after it was used */
            if (ev->Args[0] < cuts->NumObjects)
                cutscene_DeleteEmitter((uchar)ev->Args[0]);
            break;

        case CUT_EVENT_SHOW:
            cut_objs[ev->Args[0]].Hidden = 0;
            break;

        case CUT_EVENT_PLAY_SONG:
            ev->Args[2] &= CUT_SLOT_MASK;
            /* a slot that has a song keeps it */
            if (cut_song_handles[ev->Args[2]] == -1) {
                uint song = cut_songs[ev->Args[0]].Song;
                uint group = cutscene_GetGroup(song);
                int handle = sndSeqPlay((ushort)group, (ushort)song, audio_GetSongData(song), NULL);

                if (handle != -1) {
                    cut_song_handles[ev->Args[2]] = handle;
                    sndSeqVolume((uchar)(ev->Args[1] == 0 ? MAX_VOLUME : ev->Args[1]), (ushort)cut_song_fade,
                                 cut_song_handles[ev->Args[2]], SND_SEQVOL_CONTINUE);
                    cut_song_volume = (uchar)(ev->Args[1] == 0 ? MAX_VOLUME : ev->Args[1]);
                }
            }
            break;

        case CUT_EVENT_STOP_SONG:
            ev->Args[0] &= CUT_SLOT_MASK;
            if (cut_song_handles[ev->Args[0]] != -1) {
                sndSeqVolume(0, (ushort)cut_song_fade, cut_song_handles[ev->Args[0]], SND_SEQVOL_STOP);
                cut_song_handles[ev->Args[0]] = -1;
            }
            break;

        case CUT_EVENT_FIRE:
            if (ev->Args[1] < NUM_WEAPON_TYPES) {
                /* the groups of points the shots start from, two points of each */
                char *point_names[4] = {"a", "b", "a_b", "c_d"};
                hal_vec3 scale = {1.0f, 1.0f, 1.0f};
                obj_common launch;
                float speed;

                if (cut_objs[ev->Args[0]].Instance == NULL)
                    break;
                speed = ev->Args[2] != 0 ? (float)ev->Args[2] / 10.0f : 2.5f;
                if (ev->Args[1] == WEAPON_TORPEDO) {
                    /* one shot, from a little below the object's origin */
                    obj_common_SetFromMatrix(&launch, &cut_objs[ev->Args[0]].WorldMatrix);
                    launch.vel.x = 0.0f;
                    launch.vel.y = 0.0f;
                    launch.vel.z = 0.0f;
                    launch.pos.x += 0.0f;
                    launch.pos.y += 0.1f;
                    launch.pos.z += 0.0f;
                    weapons_Fire(ev->Args[1], NODE_NIL, &launch, &scale, 1, speed, 1.0f);
                } else {
                    if (game_level == CUTSCENE_LOGOS) {
                        scale.x *= 2.0f;
                        scale.y *= 2.0f;
                        scale.z *= 2.0f;
                    }
                    for (i = 0; i < 8; i++) {
                        if (cutscene_HasPoint(cut_objs[ev->Args[0]].Instance, point_names[i >> 1], i & 1) &&
                            object_GetPoint(cut_objs[ev->Args[0]].Instance, point_names[i >> 1], i & 1, &launch, NULL,
                                            0)) {
                            launch.vel.x = 0.0f;
                            launch.vel.y = 0.0f;
                            launch.vel.z = 0.0f;
                            /* an AT-AT shoots downwards */
                            if (cut_objs[ev->Args[0]].Type == CUT_TYPE_ATAT) {
                                launch.dir.y = 0.5f;
                                hal_vec_Normalize(&launch.dir);
                            }
                            weapons_Fire(ev->Args[1], NODE_NIL, &launch, &scale, 1, speed, 1.0f);
                        }
                    }
                }
                if (ev->Args[3] != 0)
                    sndFXStart((ushort)ev->Args[3], MAX_VOLUME, SND_PAN_CENTER);
            }
            break;

        case CUT_EVENT_SONG_FADE:
            cut_song_fade = ev->Args[0];
            break;

        case CUT_EVENT_FINISH:
            cut_finished = 1;
            break;

        case CUT_EVENT_ROTATE_WINGS:
            /* without a duration it is a starting position, which cutscene_SetWingRotations applies if Frame is 0 */
            if (ev->Args[2] != 0)
                cutscene_StartWingRotation((ushort)ev->Args[0], (float)ev->Args[1], t,
                                           (float)(frame + ev->Args[2]) / (cuts->FrameRate * cuts->Duration));
            break;

        case CUT_EVENT_STOP_SFX:
            if (cut_sfx_handles[ev->Args[0]] != -1) {
                sndFXKeyOff(cut_sfx_handles[ev->Args[0]]);
                cut_sfx_handles[ev->Args[0]] = -1;
            }
            break;

        case CUT_EVENT_ANIM_RATE:
            cut_objs[ev->Args[0]].AnimRate = (float)ev->Args[1] / 10.0f;
            break;

        case CUT_EVENT_MUSIC_VOLUME:
            sndVolume((uchar)ev->Args[0], (ushort)ev->Args[1], SND_MUSIC_VOLGROUPS);
            break;

        case CUT_EVENT_EFFECT:
            cutscene_TriggerEffect(ev);
            break;

        case CUT_EVENT_EMITTER:
            cutscene_CreateEmitter((uchar)ev->Args[0], (uchar)ev->Args[1], NULL, NULL);
            break;

        case CUT_EVENT_VIEW_DISTS:
            world_SetViewDists((float)ev->Args[0], (float)ev->Args[1]);
            break;

        case CUT_EVENT_LINEAR_TRACKS:
            cut_linear_tracks = (ushort)ev->Args[0];
            break;

        case CUT_EVENT_DELETE_SHOTS:
            /* an index into group_ids: one of the two groups that laser shots and missiles join */
            cutscene_DeleteNodeObjects(3);
            break;

        case CUT_EVENT_DESTROY_MODELS:
            cut_destroy_models = (ushort)ev->Args[0];
            break;

        case CUT_EVENT_SHOW_YWING:
            cut_show_ywing = ev->Args[0] != 0;
            break;
        }

        cut_event_index++;
        if (cut_event_index == cuts->NumEvents)
            break;
    }
    return new_camera;
}

/* Returns the sound group that song belongs to, by cut_songs. A song that is not in the table fails the assert. */
uint __cdecl cutscene_GetGroup(uint song)
{
    ushort group = 0xffff;
    ushort i;

    for (i = 0; i < CUT_NUM_SONGS; i++) {
        if (cut_songs[i].Song == song) {
            group = cut_songs[i].Group;
            break;
        }
    }
    if (group == 0xffff)
        _assert("group != 0xffff", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\cutscene.c", 2395);
    return group;
}

/* Pushes the sound groups and loads the songs of the CUT_EVENT_PLAY_SONG events of cuts, a group once and a song once
   for each index into cut_songs, and sets the volumes of the effects and the music. Which of them an event before it has
   taken care of is marked in the upper half of an event's Args[0], which is cleared before and after. */
void __cdecl cutscene_LoadSongs(cutscene_data *cuts)
{
    uint i;
    uint j;

    cut_num_loaded_songs = 0;
    cut_num_song_groups = cut_num_loaded_songs;
    for (i = 0; i < cuts->NumEvents; i++) {
        if (cuts->Events[i].Type == CUT_EVENT_PLAY_SONG)
            cuts->Events[i].Args[0] &= CUT_SONG_INDEX_MASK;
    }

    for (i = 0; i < cuts->NumEvents; i++) {
        cutscene_event *ev = &cuts->Events[i];

        if (ev->Type == CUT_EVENT_PLAY_SONG) {
            uint song;

            if ((ev->Args[0] & CUT_SONG_GROUP_LOADED) != CUT_SONG_GROUP_LOADED) {
                uint group;

                song = cut_songs[ev->Args[0] & CUT_SONG_INDEX_MASK].Song;
                group = cutscene_GetGroup(song);
                audio_PushGroup(group);
                cut_num_song_groups++;
                for (j = i + 1; j < cuts->NumEvents; j++) {
                    if (cuts->Events[j].Type == CUT_EVENT_PLAY_SONG) {
                        uint other_song = cut_songs[cuts->Events[j].Args[0] & CUT_SONG_INDEX_MASK].Song;
                        uint other_group = cutscene_GetGroup(other_song);

                        if (other_group == group)
                            cuts->Events[j].Args[0] |= CUT_SONG_GROUP_LOADED;
                    }
                }
            }
            if ((ev->Args[0] & CUT_SONG_LOADED) != CUT_SONG_LOADED) {
                song = cut_songs[ev->Args[0] & CUT_SONG_INDEX_MASK].Song;
                audio_LoadSong(game_thread_id, song);
                cut_loaded_songs[cut_num_loaded_songs] = song;
                cut_num_loaded_songs++;
                for (j = i + 1; j < cuts->NumEvents; j++) {
                    if (cuts->Events[j].Type == CUT_EVENT_PLAY_SONG &&
                        (cuts->Events[j].Args[0] & CUT_SONG_INDEX_MASK) == (ev->Args[0] & CUT_SONG_INDEX_MASK))
                        cuts->Events[j].Args[0] |= CUT_SONG_LOADED;
                }
            }
        }
    }

    sndVolume(123, 250, SND_FX_VOLGROUPS);
    sndVolume(MAX_VOLUME, 250, SND_MUSIC_VOLGROUPS);
    for (i = 0; i < cuts->NumEvents; i++) {
        if (cuts->Events[i].Type == CUT_EVENT_PLAY_SONG)
            cuts->Events[i].Args[0] &= CUT_SONG_INDEX_MASK;
    }
}

/* Sets WorldMatrix and WorldPos of every object from the matrices of its instance's root node and of all the nodes above
   that one. An object without a model gets the identity and the origin. An instance's root lies less than
   CUT_MAX_NODE_DEPTH nodes deep. */
void __cdecl cutscene_UpdateWorldMatrices(cutscene_data *cuts)
{
    short id;

    for (id = 0; id < cuts->NumObjects; id++) {
        if ((cuts->Objects[id].Parent & CUT_OBJ_MODEL) == 0) {
            cut_objs[id].WorldPos.x = 0.0f;
            cut_objs[id].WorldPos.y = 0.0f;
            cut_objs[id].WorldPos.z = 0.0f;
            hal_mtx_SetIdentity(&cut_objs[id].WorldMatrix);
        } else {
            hal_matrix *chain[CUT_MAX_NODE_DEPTH];
            hal_node *node;
            short i = 0;
            short j;

            node = &cut_objs[id].Instance->parts[0];
            for (;;) {
                chain[i] = &node->matrix;
                if (node->parent == NULL)
                    break;
                node = node->parent;
                i++;
                if (i >= CUT_MAX_NODE_DEPTH)
                    _assert("i < 8", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\cutscene.c", 2528);
            }

            hal_mtx_SetIdentity(&cut_objs[id].WorldMatrix);
            for (j = i; j >= 0; j--) {
                hal_matrix world = cut_objs[id].WorldMatrix;

                hal_mtx_Multiply(&world, chain[j], &cut_objs[id].WorldMatrix);
            }
            cut_objs[id].WorldPos.x = cut_objs[id].WorldMatrix.pos[0];
            cut_objs[id].WorldPos.y = cut_objs[id].WorldMatrix.pos[1];
            cut_objs[id].WorldPos.z = cut_objs[id].WorldMatrix.pos[2];
        }
    }
}

/* Sorts the events of cuts by their Frame, the earliest first. Events of one frame can change their order. */
void __cdecl cutscene_SortEvents(cutscene_data *cuts)
{
    cutscene_event tmp;
    ushort i;
    ushort j;

    if (cuts->NumEvents > 1) {
        for (i = 0; i < cuts->NumEvents; i++) {
            for (j = (ushort)(i + 1); j < cuts->NumEvents; j++) {
                cutscene_event *a = &cuts->Events[i];
                cutscene_event *b = &cuts->Events[j];

                if (a->Frame > b->Frame) {
                    gsys_memcpy(&tmp, a, sizeof(cutscene_event));
                    gsys_memcpy(a, b, sizeof(cutscene_event));
                    gsys_memcpy(b, &tmp, sizeof(cutscene_event));
                }
            }
        }
    }
}

/* Makes the program ready for cutscene id: saves game_boot_config, restarts the HAL with a picture that leaves a border
   above and below (none for CUTSCENE_LOGOS) and the sound with the cutscenes' voices, registers the data resources, and
   sets up the message objects, the sound files, the text, the subtitles and the two layer pools. It fills view but for
   its nodes and its matrix. kind is not used. Nothing is tested for failure. cutscene_ExitSceneForMission takes the
   configuration, the resources and the text back. */
void __cdecl cutscene_InitSceneForMission(hal_view *view, uchar id, uchar kind)
{
    gsys_memcpy(&cut_saved_config, &game_boot_config, sizeof(boot_config));

    /* note: both are set again below before anything reads them */
    cut_screen_width = 640;
    cut_view_height = 340;

    cut_letterbox = (ushort)((float)game_boot_config.display.height * 70.0f / 480.0f);
    if (id == CUTSCENE_LOGOS)
        cut_letterbox = 0;
    cut_screen_width = game_boot_config.display.width;
    cut_view_height = (ushort)(game_boot_config.display.height - cut_letterbox * 2);
    cut_screen_height = (ushort)(cut_view_height + cut_letterbox * 2);
    game_boot_config.display.width = cut_screen_width;
    game_boot_config.display.height = cut_view_height;
    game_boot_config.hal.border_top = cut_letterbox;
    game_boot_config.hal.border_bottom = cut_letterbox;
    game_boot_config.sound.voices = 18;
    game_boot_config.sound.music = 16;
    game_boot_config.sound.sfx = 6;
    boot_ResetHALAndSound(&game_boot_config.display, &game_boot_config.hal, &game_boot_config.sound);

    game_resource_file = gsys_RegisterResource("data");
    gsys_RegisterResource("data2");
    FUN_00488860(2);
    message_InitNodes();
    message_InitObjects();
    group_AllocIds();
    audio_LoadSndFiles();
    TextResource_LoadText("game_TXT");
    Subtitles_Init();
    Subtitles_SetPosition(0, -4);

    view->lights = NULL;
    view->front_layers = NULL;
    view->back_layers = NULL;
    view->width = cut_screen_width;
    view->height = cut_view_height;
    view->center_x = cut_screen_width / 2;
    view->center_y = cut_view_height / 2;
    view->fov = GAME_FOV;
    view->near_clip = 0.1171875f;
    view->far_clip = 93.75f;
    hal_SetDitherMode(1);
    cut_overlay_pool = layer_util_CreatePool(4);
    cut_layer_pool = layer_util_CreatePool(4);
}

/* Frees the text, unregisters all resource files and puts back the game_boot_config that cutscene_InitSceneForMission
   saved. It does not restart the HAL or the sound with it. */
void __cdecl cutscene_ExitSceneForMission(void)
{
    TextResource_Free();
    gsys_UnregisterResource(game_resource_file);
    gsys_UnregisterResource(-1);
    gsys_memcpy(&game_boot_config, &cut_saved_config, sizeof(boot_config));
}

/* Starts the sound of each object that has CUT_TYPE_SOUND, at the object's place and at rest, and sets the object's
   Volume, which cutscene_UpdateSounds takes as the sound's greatest volume; a type without a sound here gets Volume 0.
   Then adds the listener at the camera. */
void __cdecl cutscene_StartSounds(cutscene_data *cuts, hal_matrix *camera)
{
    hal_vec3 vel = {0.0f, 0.0f, 0.0f};
    hal_vec3 pos;
    hal_vec3 heading;
    hal_vec3 up;
    uint i;

    for (i = 0; i < cuts->NumObjects; i++) {
        if (cut_objs[i].Flags & CUT_TYPE_SOUND) {
            cut_objs[i].Volume = 0;
            switch (cut_objs[i].Type) {
            case CUT_TYPE_AWING:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.3f, CUT_EMITTER_FLAGS,
                              FX_AWING_ENGINE, 120, 0);
                cut_objs[i].Volume = 90;
                break;

            case CUT_TYPE_SNOWSPEEDER:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.0f, CUT_EMITTER_FLAGS,
                              FX_SPEEDER_ENGINE, 120, 0);
                cut_objs[i].Volume = 90;
                break;

            case CUT_TYPE_VWING:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.3f, CUT_EMITTER_FLAGS,
                              FX_VWING_ENGINE, 120, 0);
                cut_objs[i].Volume = 100;
                break;

            case CUT_TYPE_XWING:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.5f, CUT_EMITTER_FLAGS,
                              FX_XWING_ENGINE, 120, 0);
                cut_objs[i].Volume = 100;
                break;

            case CUT_TYPE_YWING:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.3f, CUT_EMITTER_FLAGS,
                              FX_YWING_ENGINE, 120, 0);
                cut_objs[i].Volume = 100;
                break;

            case CUT_TYPE_FALCON:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 12.0f, 0.6f, CUT_EMITTER_FLAGS,
                              FX_FALCON_ENGINE, 120, 0);
                cut_objs[i].Volume = 120;
                break;

            case CUT_TYPE_KOELSCH:
                sndAddEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.7f, CUT_EMITTER_FLAGS,
                              FX_NABOO_ENGINE, 90, 0);
                cut_objs[i].Volume = 110;
                break;

            case CUT_TYPE_TIE_FIGHTER:
            case CUT_TYPE_TIE_BOMBER:
            case CUT_TYPE_TIE_INTER:
            case CUT_TYPE_TIE_D:
                sndAddEmitterEx(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 21.0f, 0.6f, CUT_EMITTER_FLAGS,
                                FX_TIE_ENGINE, 1, MAX_VOLUME, 40);
                cut_objs[i].Volume = MAX_VOLUME;
                break;

            case CUT_TYPE_SHUTTLE:
            case CUT_TYPE_HEAVY_SHUTTLE:
            case CUT_TYPE_RAPTOR:
                sndAddEmitterEx(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 10.0f, 0.4f, CUT_EMITTER_FLAGS,
                                FX_SHUTTLE_ENGINE, 1, 90, 40);
                cut_objs[i].Volume = 120;
                break;

            /* note: never reached, CUT_TypeData gives the World Devastator no CUT_TYPE_SOUND */
            case CUT_TYPE_WRLD_DVSTR:
                sndAddEmitterEx(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &vel.x, 34.0f, 0.8f, CUT_EMITTER_FLAGS,
                                FX_WDEV_ENGINE, 1, MAX_VOLUME, 80);
                cut_objs[i].Volume = MAX_VOLUME;
                break;
            }
        }
    }

    pos.x = camera->pos[0];
    pos.y = camera->pos[1];
    pos.z = camera->pos[2];
    heading.x = camera->rot[2];
    heading.y = camera->rot[5];
    heading.z = camera->rot[8];
    up.x = -camera->rot[1];
    up.y = -camera->rot[4];
    up.z = -camera->rot[7];
    /* note: the heading goes in as the motion too, where cutscene_UpdateSounds passes the camera's velocity */
    sndAddListener(&cut_listener, &pos.x, &heading.x, &heading.x, &up.x, 2.0f, 2.0f, LISTENER_SOUND_SPEED, 1,
                   MAX_VOLUME);
    cut_listener_pos.x = pos.x;
    cut_listener_pos.y = pos.y;
    cut_listener_pos.z = pos.z;
}

/* Moves the listener to the camera and the sound of each object that has CUT_TYPE_SOUND to the object, each with its
   velocity since the last call, and plays a hidden object's sound at volume 0. dt is the time since the last call in
   seconds; the listener's velocity is 0 when dt is not above 0.
   note: PrevPos is still 0 at the first call, which gives each object the velocity of a way from the origin. */
void __cdecl cutscene_UpdateSounds(cutscene_data *cuts, hal_matrix *camera, float dt)
{
    hal_vec3 pos;
    hal_vec3 vel;
    hal_vec3 heading;
    hal_vec3 up;
    float speed;
    ushort i;

    pos.x = camera->pos[0];
    pos.y = camera->pos[1];
    pos.z = camera->pos[2];
    if (dt > 0.0f) {
        vel.x = (pos.x - cut_listener_pos.x) / dt;
        vel.y = (pos.y - cut_listener_pos.y) / dt;
        vel.z = (pos.z - cut_listener_pos.z) / dt;
    } else {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
    }
    cut_listener_pos.x = pos.x;
    cut_listener_pos.y = pos.y;
    cut_listener_pos.z = pos.z;

    /* a camera faster than sound is slowed to two thirds of the speed of sound */
    speed = hal_vec_Length(&vel);
    if (speed > LISTENER_SOUND_SPEED) {
        vel.x *= LISTENER_SOUND_SPEED / (speed * 1.5f);
        vel.y *= LISTENER_SOUND_SPEED / (speed * 1.5f);
        vel.z *= LISTENER_SOUND_SPEED / (speed * 1.5f);
    }
    heading.x = camera->rot[2];
    heading.y = camera->rot[5];
    heading.z = camera->rot[8];
    up.x = -camera->rot[1];
    up.y = -camera->rot[4];
    up.z = -camera->rot[7];
    sndUpdateListener(&cut_listener, &pos.x, &vel.x, &heading.x, &up.x, MAX_VOLUME);

    for (i = 0; i < cuts->NumObjects; i++) {
        if (cut_objs[i].Flags & CUT_TYPE_SOUND) {
            float volume = (float)(cut_objs[i].Hidden == 1 ? 0 : cut_objs[i].Volume);
            hal_vec3 obj_vel;

            obj_vel.x = cut_objs[i].WorldPos.x - cut_objs[i].PrevPos.x;
            obj_vel.y = cut_objs[i].WorldPos.y - cut_objs[i].PrevPos.y;
            obj_vel.z = cut_objs[i].WorldPos.z - cut_objs[i].PrevPos.z;
            if (dt > 0.0f) {
                obj_vel.x *= 1.0f / dt;
                obj_vel.y *= 1.0f / dt;
                obj_vel.z *= 1.0f / dt;
            }
            sndUpdateEmitter(&cut_objs[i].Sound, &cut_objs[i].WorldPos.x, &obj_vel.x, (uchar)volume);
            cut_objs[i].PrevPos = cut_objs[i].WorldPos;
        }
    }
}

/* Frees all entries of cut_wing_rots and puts the wings into their starting positions (cutscene_SetWingRotations). */
void __cdecl cutscene_ResetWingRotations(void)
{
    ushort i;

    for (i = 0; i < CUT_NUM_WING_ROTS; i++) {
        cut_wing_rots[i].Active = 0;
        cut_wing_rots[i].Angle = 0.0f;
    }
    cutscene_SetWingRotations();
}

/* Takes a free entry of cut_wing_rots for a turn of the wings of object obj, an index into cut_objs, to angle - 180
   degrees. start and end are times as parts of the cutscene's length. Nothing happens when no entry is free. */
void __cdecl cutscene_StartWingRotation(ushort obj, float angle, float start, float end)
{
    ushort i;

    for (i = 0; i < CUT_NUM_WING_ROTS; i++) {
        if (cut_wing_rots[i].Active == 0) {
            cutscene_wing_rot *rot = &cut_wing_rots[i];

            rot->Obj = obj;
            rot->Active = 1;
            rot->StartTime = start;
            rot->EndTime = end;
            rot->Target = angle - 180.0f;
            break;
        }
    }
}

/* Turns the wings of the X-wings and the two kinds of shuttles to the angles that the CUT_EVENT_ROTATE_WINGS events at
   frame 0 without a duration give. note: the angle is taken as it is, where cutscene_StartWingRotation takes 180 off. */
void __cdecl cutscene_SetWingRotations(void)
{
    ushort i;

    for (i = 0; i < cut_data->NumEvents; i++) {
        if (cut_data->Events[i].Type == CUT_EVENT_ROTATE_WINGS && cut_data->Events[i].Frame == 0 &&
            cut_data->Events[i].Args[2] == 0) {
            ushort obj = (ushort)cut_data->Events[i].Args[0];

            switch (cut_objs[obj].Type) {
            case CUT_TYPE_XWING:
            case CUT_TYPE_SHUTTLE:
            case CUT_TYPE_HEAVY_SHUTTLE: {
                float angle = (float)cut_data->Events[i].Args[1];
                hob_tnode *tnode_a;
                hob_tnode *tnode_b;
                hal_node *wing_a = object_FindTNode(cut_objs[obj].Instance, "wngrot_a", &tnode_a);
                hal_node *wing_b = object_FindTNode(cut_objs[obj].Instance, "wngrot_b", &tnode_b);

                cutscene_ApplyWingRotation(wing_a, wing_b, tnode_a, tnode_b, angle);
                break;
            }
            }
        }
    }
}

/* Turns the wings of each object in cut_wing_rots to their angle at t, eased between the rotation's start
   and end; all three are times as parts of the cutscene's length, 0 to 1. Before StartTime the wings stay
   at Angle; past EndTime they are set to Target, which becomes Angle, and the rotation ends. A rotation of
   an object without such wings ends at once. */
void __cdecl cutscene_UpdateWingRotations(float t)
{
    ushort i;
    ushort type;
    cutscene_wing_rot *rot;
    float fraction;
    float angle;
    hal_node *wing_a;
    hal_node *wing_b;
    hob_tnode *tnode_a;
    hob_tnode *tnode_b;

    for (i = 0; i < 16; i++) {
        if (cut_wing_rots[i].Active) {
            rot = &cut_wing_rots[i];
            type = cut_objs[rot->Obj].Type;
            fraction = (t - rot->StartTime) / (rot->EndTime - rot->StartTime);
            if (fraction > 1.0f) {
                fraction = 1.0f;
                rot->Active = 0;
                rot->Angle = rot->Target;
            } else if (fraction < 0.0f) {
                fraction = 0.0f;
            }
            fraction = math_utility_EaseInOut(fraction);
            switch (type) {
            case CUT_TYPE_XWING:
            case CUT_TYPE_SHUTTLE:
            case CUT_TYPE_HEAVY_SHUTTLE:
                angle = (rot->Target - rot->Angle) * fraction + rot->Angle;
                wing_a = object_FindTNode(cut_objs[rot->Obj].Instance, "wngrot_a", &tnode_a);
                wing_b = object_FindTNode(cut_objs[rot->Obj].Instance, "wngrot_b", &tnode_b);
                cutscene_ApplyWingRotation(wing_a, wing_b, tnode_a, tnode_b, angle);
                break;
            default:
                rot->Active = 0;
                break;
            }
        }
    }
}

/* Sets the matrices of two wing nodes from their template nodes, with a turn about Z in between: by
   angle degrees for wing_a and by -angle for wing_b. Nothing happens when either wing is NULL; the
   template nodes are not read then. */
void __cdecl cutscene_ApplyWingRotation(hal_node *wing_a, hal_node *wing_b, hob_tnode *tnode_a,
                                        hob_tnode *tnode_b, float angle)
{
    ushort i;
    hal_matrix *matrix;
    hob_tnode *tnode;

    if (wing_a != NULL && wing_b != NULL) {
        for (i = 0; i < 2; i++) {
            matrix = i == 0 ? &wing_a->matrix : &wing_b->matrix;
            tnode = i == 0 ? tnode_a : tnode_b;
            hal_mtx_SetIdentity(matrix);
            if (tnode->flags & HOB_TNODE_PIVOT) {
                hal_mtx_Translate(matrix, -tnode->pivot.x, -tnode->pivot.y, -tnode->pivot.z);
            }
            if (tnode->flags & HOB_TNODE_SCALE) {
                hal_mtx_Scale(matrix, tnode->scale.x, tnode->scale.y, tnode->scale.z);
            }
            if (tnode->flags & HOB_TNODE_ROTATION) {
                hal_mtx_RotateQuat(matrix, &tnode->rot);
            }
            hal_mtx_RotateZ(matrix, i == 0 ? angle : -angle);
            if ((tnode->flags & HOB_TNODE_OFFSET) && (tnode->flags & HOB_TNODE_PIVOT)) {
                hal_mtx_Translate(matrix, tnode->offset.x + tnode->pivot.x,
                                  tnode->offset.y + tnode->pivot.y, tnode->offset.z + tnode->pivot.z);
            } else if ((tnode->flags & HOB_TNODE_OFFSET) && !(tnode->flags & HOB_TNODE_PIVOT)) {
                hal_mtx_Translate(matrix, tnode->offset.x, tnode->offset.y, tnode->offset.z);
            } else if (tnode->flags & HOB_TNODE_PIVOT) {
                hal_mtx_Translate(matrix, tnode->pivot.x, tnode->pivot.y, tnode->pivot.z);
            }
        }
    }
}

/* Returns whether the first point group called name in the instance's model has more than index points;
   false when there is no such group. The model has to have a list of point groups: it is not tested. */
bool __cdecl cutscene_HasPoint(object_inst *inst, char *name, int index)
{
    hob_point_group *group;
    int i;

    group = inst->obj->points;
    while (group->name[0] != '\0') {
        for (i = 0; i < 6; i++) {
            if (group->name[i] != name[i] || name[i] == '\0') {
                break;
            }
        }
        /* note: with six equal characters i is 6 here, and name[6] is compared with the group's part */
        if (group->name[i] == name[i] && name[i] == '\0') {
            return index < group->count;
        }
        /* the next group lies behind this one's points */
        group = (hob_point_group *)&group->points[group->count];
    }
    return false;
}

/* Deletes every object of the group group_ids[node]. */
void __cdecl cutscene_DeleteNodeObjects(int node)
{
    ushort id;
    message_iter iter;

    while (true) {
        id = message_GetFirstObject(group_ids[node], &iter);
        if (id == NODE_NIL) {
            break;
        }
        message_DeleteObject(id);
    }
}

/* While cut_destroy_models is set, tells whether the model called name has a destroyed model to be shown
   in its place: five turrets have one by their name and, on Kile II, any other model by its variant, if
   that is DESTROYED_MODEL_BLD_A, _BLD_B, _BLD_C or _FUEL_TANK.
   Copies the destroyed model's name to dst_name, unless that is NULL. When there is one and pos is not
   NULL, a particle emitter of kind 5 starts at pos too, but for the buildings only with every second
   one. */
bool __cdecl cutscene_GetDestroyedModel(char *name, char *dst_name, hal_vec3 *pos, uchar variant)
{
    bool replaced;
    bool building;
    bool emit;
    hal_vec3 dir;

    replaced = false;
    building = false;
    if (cut_destroy_models != 0) {
        if (strcmp("i_gtu_hi", name) == 0) {
            if (dst_name != NULL) {
                strcpy(dst_name, "i_gtu_hi_dst");
            }
            replaced = true;
        }
        if (strcmp("i_mtu_hi", name) == 0) {
            if (dst_name != NULL) {
                strcpy(dst_name, "i_gtu_hi_dst");
            }
            replaced = true;
        }
        if (strcmp("megaturret", name) == 0) {
            if (dst_name != NULL) {
                strcpy(dst_name, "megaturdst");
            }
            replaced = true;
        }
        if (strcmp("r_tur_hi", name) == 0) {
            if (dst_name != NULL) {
                strcpy(dst_name, "r_tur_dst");
            }
            replaced = true;
        }
        if (strcmp("b_ttu_hi", name) == 0) {
            if (dst_name != NULL) {
                strcpy(dst_name, "b_ttu_dst");
            }
            replaced = true;
        }
        if (current_game.Level == LEVEL_KILE && !replaced) {
            switch (variant) {
            case DESTROYED_MODEL_BLD_A:
                if (dst_name != NULL) {
                    strcpy(dst_name, "bld_a_dst");
                }
                building = true;
                replaced = true;
                break;
            case DESTROYED_MODEL_BLD_B:
                if (dst_name != NULL) {
                    strcpy(dst_name, "bld_b_dst");
                }
                building = true;
                replaced = true;
                break;
            case DESTROYED_MODEL_BLD_C:
                if (dst_name != NULL) {
                    strcpy(dst_name, "bld_c_dst");
                }
                building = true;
                replaced = true;
                break;
            case DESTROYED_MODEL_FUEL_TANK:
                if (dst_name != NULL) {
                    strcpy(dst_name, "fueltnk_dst");
                }
                building = true;
                replaced = true;
                break;
            }
        }
    }

    emit = true;
    if (building) {
        cut_destroy_count++;
        if (cut_destroy_count & 1) {
            emit = false;
        }
    }
    if (replaced && pos != NULL && emit) {
        dir.x = 0.3f;
        dir.y = 1.0f;
        dir.z = 0.2f;
        sfx_holger_ScaleRandom(&dir, 0.8f, 1.5f);
        cutscene_CreateEmitter(0, 5, pos, &dir);
    }
    return replaced;
}

/* Loads the model "cut_ywng" and creates its instance cut_ywng for the two cut scenes that have it, the
   one after Gerrard V and the one before Kile II; for any other, cut_ywng is NULL. */
void __cdecl cutscene_LoadYwing(uchar id, uchar kind)
{
    cut_ywng = NULL;
    if ((id == LEVEL_GERRARD_V && kind == CUTSCENE_EXTRO) || (id == LEVEL_KILE && kind == CUTSCENE_INTRO)) {
        object_LoadHMTAndHOB("frontend/cut_ywng/cut_ywng", NULL, 1, HAL_MESH_NO_FOG);
        cut_ywng = object_CreateInstance("cut_ywng");
    }
}

/* Places cut_ywng, if there is one, at a fixed offset from the camera, turned as the camera is and swaying
   slowly with cut_time: by up to 4 degrees about Z and 1.5 degrees about X. */
void __cdecl cutscene_UpdateYwing(hal_vec3 *camera_pos, hal_quat *rotation)
{
    hal_matrix *matrix;
    float sway;

    if (cut_ywng != NULL) {
        matrix = &cut_ywng->parts[0].matrix;
        hal_mtx_SetScale(matrix, 0.1f, 0.1f, 0.1f);
        sway = (float)(sin(cut_time * 1.2f) * 4.0);
        hal_mtx_RotateZ(matrix, sway);
        sway = (float)(sin(cut_time * 2.0f) * 1.5);
        hal_mtx_RotateX(matrix, sway);
        hal_mtx_Translate(matrix, 0.0f, 0.089999996f, 0.49f);
        hal_mtx_RotateQuat(matrix, rotation);
        hal_mtx_Translate(matrix, camera_pos->x, camera_pos->y, camera_pos->z);
    }
}

/* Starts the scripted effect ev->Args[0], 0 to 9; any other number, and 2, does nothing. Effects 0, 1, 3
   and 4 are about a building found by its model's name, and leave out what belongs to one that is not
   there: 0 starts explosions over b_fac_hi, and 1 does 10000 of damage to it, 3 to b_pwrtran_hi and 4 to
   b_20sb_hi, each with shock waves. 1 goes on with 3, and 3 with 4. 5 to 7 are blasts, 5 at a fixed
   place and 6 and 7 at object 36 of the scene; 8 and 9 start a missile launcher at a fixed place, for 6
   and 20 seconds. */
void __cdecl cutscene_TriggerEffect(cutscene_event *ev)
{
    hal_rgba color;
    DAMAGE_MSG damage;
    ray_hit hit;
    ushort id;
    message_obj *obj;
    GENERIC_OBJECT_VARS *generic;
    cutscene_effect blasts;
    cutscene_effect effect;
    hal_vec3 pos;
    hal_vec3 point;
    hal_vec3 unused;
    hal_vec3 dir;
    ushort i;
    float life;
    float size;
    float rate;

    color.r = 0xff;
    color.g = 0xff;
    color.b = 0xff;
    color.a = 0x80;
    damage.ShotID = NODE_NIL;
    damage.ShooterID = NODE_NIL;
    damage.Weapon = 7;
    damage.Damage = 10000;
    damage.Hit = &hit;
    hit.t = 0.0f;
    hit.dist = 2.0f;
    hit.volume = 10.0f;
    hit.part_name = NULL;
    hit.normal.x = 0.0f;
    hit.normal.y = 1.0f;
    hit.normal.z = 0.0f;

    switch (ev->Args[0]) {
    case 0:
        obj = cutscene_FindNodeObject("b_fac_hi", GROUP_HIT_TARGETS, NULL);
        if (obj != NULL) {
            generic = obj->data;
            blasts.Type = CUT_EFFECT_EXPLOSIONS;
            blasts.Size = (float)(sqrt(generic->inst->obj->bound_radius2) / 4.0);
            blasts.SizeSpread = 6.0f;
            blasts.Pos.x = generic->common.pos.x;
            /* note: a height, but it takes the scale along x */
            blasts.Pos.y = generic->common.pos.y - blasts.Size / 2.0f * generic->l3dParam->scaling.x;
            blasts.Pos.z = generic->common.pos.z;
            blasts.Life = 6.0f;
            blasts.State = 3;
            blasts.Spread.x = 4.0f;
            blasts.Spread.y = 5.0f;
            blasts.Spread.z = 4.0f;
            cutscene_AddEffect(&blasts);
        }
        break;

    case 1:
        obj = cutscene_FindNodeObject("b_fac_hi", GROUP_HIT_TARGETS, &id);
        if (obj != NULL) {
            hit.pos = obj->common->pos;
            hit.pos.y -= 3.0f;
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            sfx_holger_CreateShock(SHOCK_EXPLOSION, &hit.pos, &hit.normal, &color, 0.5f, 12.0f, 0.75f, 0.25f);
            message_Send(id, MSG_DAMAGE, &damage);
        }
        /* fall through */

    case 3:
        obj = cutscene_FindNodeObject("b_pwrtran_hi", GROUP_HIT_TARGETS, &id);
        if (obj != NULL) {
            hit.pos = obj->common->pos;
            hit.pos.y -= 6.0f;
            hit.part_name = "cb_trns8";
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            for (i = 0; i < 12; i++) {
                sfx_holger_GetRandomDir(&point, &dir, 1.5f, 120, 0, 0);
                point.x = hit.pos.x + point.x;
                point.y = hit.pos.y + point.y;
                point.z = hit.pos.z + point.z;
                sfx_holger_ScaleRandom(&dir, 2.0f, 4.0f);
                life = (float)((fabs(RANDOM_SPREAD(0.2f)) + 0.6f) * 1.5);
                size = (float)((fabs(RANDOM_SPREAD(0.5f)) + 1.0) * 3.0 + 6.0);
                rate = (float)(fabs(RANDOM_SPREAD(5.0f)) + 12.0);
                sfx_holger_CreateDebris(&point, &dir, rate, size, life);
            }
            message_Send(id, MSG_DAMAGE, &damage);
        }
        /* fall through */

    case 4:
        obj = cutscene_FindNodeObject("b_20sb_hi", GROUP_HIT_TARGETS, &id);
        if (obj != NULL) {
            hit.pos = obj->common->pos;
            hit.pos.y -= 7.0f;
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            sfx_holger_CreateShock(SHOCK_SMALL, &hit.pos, &hit.normal, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            sfx_holger_CreateShock(SHOCK_EXPLOSION, &hit.pos, &hit.normal, &color, 0.5f, 8.0f, 0.75f, 0.35f);
            message_Send(id, MSG_DAMAGE, &damage);

            dir.x = 0.0f;
            dir.y = 1.0f;
            dir.z = 0.0f;
            point.x = -3.2f;
            point.y = 4.0f;
            point.z = -1.2f;
            point.x = hit.pos.x + point.x;
            point.y = hit.pos.y + point.y;
            point.z = hit.pos.z + point.z;
            cutscene_CreateEmitter(0, 4, &point, &dir);
            point.x = 2.5f;
            point.y = 4.0f;
            point.z = -0.8f;
            point.x = hit.pos.x + point.x;
            point.y = hit.pos.y + point.y;
            point.z = hit.pos.z + point.z;
            cutscene_CreateEmitter(0, 4, &point, &dir);
            point.x = -1.0f;
            point.y = 4.0f;
            point.z = 1.2f;
            point.x = hit.pos.x + point.x;
            point.y = hit.pos.y + point.y;
            point.z = hit.pos.z + point.z;
            cutscene_CreateEmitter(0, 4, &point, &dir);
            point.x = 2.8f;
            point.y = 4.0f;
            point.z = 1.7f;
            point.x = hit.pos.x + point.x;
            point.y = hit.pos.y + point.y;
            point.z = hit.pos.z + point.z;
            cutscene_CreateEmitter(0, 4, &point, &dir);
        }
        break;

    case 5:
        pos.x = 191.93f;
        pos.y = 4.04f;
        pos.z = 152.96f;
        pos.x *= 0.25f;
        pos.y *= 0.25f;
        pos.z *= 0.25f;
        for (i = 0; i < 12; i++) {
            sfx_holger_GetRandomDir(&unused, &dir, 2.0f, 25, 96, -2);
            sfx_holger_ScaleRandom(&dir, 2.0f, 8.0f);
            life = RANDOM_SPREAD(0.2f) + 0.6f;
            size = RANDOM_SPREAD(0.25f) + 1.25f;
            rate = RANDOM_SPREAD(8.0f) + 11.0f;
            sfx_holger_CreateDebris(&pos, &dir, rate, size, life);
        }
        /* note: dir is still the velocity of the last piece of debris, but the waves do not stand across its way:
           sfx_holger_CreateShock turns such a down vector away from it */
        sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, &dir, &color, 0.7f, 0.84000003f, 1.0f, 0.55f);
        sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, &dir, &color, 0.5f, 1.26f, 1.0f, 0.5f);
        sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, &dir, &color, 0.3f, 1.6800001f, 1.0f, 0.45f);
        effect.Type = CUT_EFFECT_DEBRIS;
        effect.Pos.x = pos.x;
        effect.Pos.y = pos.y;
        effect.Pos.z = pos.z;
        effect.Life = 3.0f;
        cutscene_AddEffect(&effect);
        effect.Type = CUT_EFFECT_EXPLOSIONS;
        effect.Size = 1.7f;
        effect.SizeSpread = 0.8f;
        effect.Spread.x = 0.4f;
        effect.Spread.y = 0.4f;
        effect.Spread.z = 0.4f;
        effect.Life = 1.5f;
        effect.State = 1;
        cutscene_AddEffect(&effect);
        break;

    case 6:
        pos.x = cut_objs[36].WorldPos.x - 1.25f;
        pos.y = cut_objs[36].WorldPos.y;
        pos.z = cut_objs[36].WorldPos.z + 0.5f;
        effect.Pos.x = pos.x;
        effect.Pos.y = pos.y;
        effect.Pos.z = pos.z;
        effect.Life = 3.5f;
        effect.Spread.x = 0.0f;
        effect.Type = CUT_EFFECT_BLASTS;
        cutscene_AddEffect(&effect);
        effect.Type = CUT_EFFECT_EXPLOSIONS;
        effect.Size = 5.0f;
        effect.SizeSpread = 2.0f;
        effect.Spread.x = 9.0f;
        effect.Spread.y = 0.01f;
        effect.Spread.z = 4.5f;
        effect.Life = 2.5f;
        effect.State = 2;
        cutscene_AddEffect(&effect);
        effect.Life = 2.0f;
        effect.State = 1;
        effect.Spread.x *= 0.7077f;
        effect.Spread.y *= 0.7077f;
        effect.Spread.z *= 0.7077f;
        cutscene_AddEffect(&effect);
        dir.x = 1.0f;
        dir.y = 0.1f;
        dir.z = 0.1f;
        hal_vec_Normalize(&dir);
        sfx_holger_CreateShock(SHOCK_SMALL, &pos, &dir, &color, 0.5f, 22.0f, 1.5f, 1.2f);
        sfx_holger_CreateShock(SHOCK_SMALL, &pos, &dir, &color, 0.5f, 21.0f, 1.5f, 2.4f);
        sfx_holger_CreateShock(SHOCK_SMALL, &pos, &dir, &color, 0.5f, 20.0f, 1.5f, 3.6f);
        sfx_holger_CreateShock(SHOCK_SMALL, &pos, &dir, &color, 0.5f, 19.0f, 1.5f, 4.8f);
        break;

    case 7:
        pos.x = cut_objs[36].WorldPos.x - 1.25f;
        pos.y = cut_objs[36].WorldPos.y;
        pos.z = cut_objs[36].WorldPos.z + 0.5f;
        pos.y += 2.9f;
        sfx_jens_CreateFlash(&pos, NODE_NIL, 10.0f, 20.0f, 1.0f, 3.0f, 2.0f, 0.45f, 0.5f, 0.2f);
        pos.y -= 2.9f;
        color.r = 0x8c;
        color.g = 0x1e;
        color.b = 0x1e;
        color.a = 0x40;
        dir.x = 1.0f;
        dir.y = 0.1f;
        dir.z = 0.1f;
        sfx_holger_CreateShock(SHOCK_BIG, &pos, &dir, &color, 0.5f, 6.0f, 6.5f, 1.5f);
        sfx_holger_CreateShock(SHOCK_BIG, &pos, &dir, &color, 0.5f, 5.0f, 5.0f, 1.0f);
        break;

    case 8:
        effect.Life = 6.0f;
        effect.Timer = 0.0f;
        effect.Pos.x = 82.5f;
        effect.Pos.y = -1.6f;
        effect.Pos.z = 77.5f;
        effect.Spread.x = 1.6f;
        effect.Spread.y = 0.3f;
        effect.Spread.z = 1.6f;
        effect.Type = CUT_EFFECT_LAUNCHER;
        cutscene_AddEffect(&effect);
        break;

    case 9:
        effect.Life = 20.0f;
        effect.Timer = 0.0f;
        effect.Pos.x = 144.3f;
        effect.Pos.y = -12.5f;
        effect.Pos.z = 73.0f;
        effect.Spread.x = 1.6f;
        effect.Spread.y = 0.8f;
        effect.Spread.z = 1.6f;
        effect.Type = CUT_EFFECT_LAUNCHER;
        cutscene_AddEffect(&effect);
        break;
    }
}

/* Returns the first object of the group group_ids[node] whose instance is of the model called name, and
   stores its id in *id, unless id is NULL. Returns NULL, and stores nothing, when there is none. */
message_obj *__cdecl cutscene_FindNodeObject(char *name, int node, ushort *id)
{
    ushort obj_id;
    message_iter iter;
    message_obj *obj;
    object_inst *inst;

    obj_id = message_GetFirstObject(group_ids[node], &iter);
    while (obj_id != NODE_NIL) {
        obj = message_GetObject(obj_id);
        if (obj != NULL) {
            inst = obj->inst;
            if (inst != NULL && strcmp(name, inst->obj->name) == 0) {
                if (id != NULL) {
                    *id = obj_id;
                }
                return obj;
            }
        }
        obj_id = message_GetNextObject(&iter);
    }
    return NULL;
}

/* Marks every slot of cut_effects as free. The model of a missile that still flies is not freed. */
void __cdecl cutscene_ClearEffects(void)
{
    uint i;

    for (i = 0; i < 64; i++) {
        cut_effects[i].Type = CUT_EFFECT_NONE;
    }
}

/* Copies effect into the first free slot of cut_effects; it is dropped when all 64 are taken. */
void __cdecl cutscene_AddEffect(cutscene_effect *effect)
{
    uint i;

    for (i = 0; i < 64; i++) {
        if (cut_effects[i].Type == CUT_EFFECT_NONE) {
            gsys_memcpy(&cut_effects[i], effect, sizeof(cutscene_effect));
            break;
        }
    }
}

/* Runs the effects of cut_effects for a time step of dt seconds; one whose Life has run out frees its slot.
   The missiles in flight are put at the head of view->nodes. */
void __cdecl cutscene_UpdateEffects(hal_view *view, float dt)
{
    uint i;
    uint j;
    cutscene_effect *effect;
    cutscene_effect missile;
    hal_vec3 vel;
    hal_vec3 pos;
    hal_vec3 dir;
    hal_vec3 blast;
    hal_vec3 up;
    hal_rgba color;
    float fade;
    float life;
    float size;
    float rate;
    ushort fx;
    int count;

    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    for (i = 0; i < 64; i++) {
        effect = &cut_effects[i];
        if (effect->Type != CUT_EFFECT_NONE) {
            effect->Life -= dt;
            if (effect->Life < 0.0f) {
                effect->Life = 0.0f;
                effect->Type = CUT_EFFECT_NONE;
            }
        }

        switch (effect->Type) {
        case CUT_EFFECT_EXPLOSIONS:
            /* the original does this in each frame, however short, so that there were too many at a high rate */
            for (count = frame_time_Count(dt); count > 0; count--) {
                if (rand() % effect->State == 0) {
                    blast.x = RANDOM_SPREAD(effect->Spread.x) + effect->Pos.x;
                    blast.y = RANDOM_SPREAD(effect->Spread.y) + effect->Pos.y;
                    blast.z = RANDOM_SPREAD(effect->Spread.z) + effect->Pos.z;
                    explosions_CreateExplosion(&blast, RANDOM_SPREAD(effect->SizeSpread) + effect->Size);
                }
            }
            break;

        case CUT_EFFECT_DEBRIS:
            /* up to three pieces in each 1/30 second, in the original in each frame; they get smaller in the last
               second */
            count = 3 * frame_time_Count(dt);
            for (j = 0; j < (uint)count; j++) {
                if (rand() & 1) {
                    fade = effect->Life > 1.0f ? 1.0f : effect->Life;
                    sfx_holger_GetRandomDir(&pos, &dir, 2.0f, 35, 96, -2);
                    sfx_holger_ScaleRandom(&dir, 2.0f, 8.0f);
                    life = RANDOM_SPREAD(0.2f) + 0.6f;
                    size = (RANDOM_SPREAD(0.25f) + 1.25f) * fade;
                    rate = RANDOM_SPREAD(5.0f) + 14.0f;
                    sfx_holger_CreateDebris(&effect->Pos, &dir, rate, size, life);
                }
            }
            break;

        case CUT_EFFECT_BLASTS:
            /* a shock wave with eight explosions around it each time 0.075 seconds have passed, up to 15
               units from Pos along z */
            effect->Spread.x += dt;
            if (effect->Spread.x > 0.075f) {
                color.r = 0xff;
                color.g = 0xff;
                color.b = 0xff;
                color.a = 0x80;
                pos.x = effect->Pos.x;
                pos.y = effect->Pos.y;
                pos.z = RANDOM_SPREAD(0.5f) * 30.0f + effect->Pos.z;
                math_utility_EaseInOut(effect->Life / 3.5f); /* note: the result is not used */
                dir.x = 0.0f;
                dir.y = 1.0f;
                dir.z = 0.0f;
                sfx_holger_CreateShock(SHOCK_EXPLOSION, &pos, &dir, &color, 0.5f, 3.0f, 1.0f, 0.35f);
                for (j = 0; j < 8; j++) {
                    blast.x = RANDOM_SPREAD(1.5f) + pos.x;
                    blast.y = pos.y;
                    blast.z = RANDOM_SPREAD(2.5f) + pos.z;
                    explosions_CreateExplosion(&blast, RANDOM_SPREAD(2.25f) + 4.0f);
                }
                effect->Spread.x = 0.0f;
            }
            break;

        case CUT_EFFECT_MISSILE:
            /* it rises to Pos from 1.5 units below, faster and faster, in 1 / 1.1 seconds */
            switch (effect->State) {
            case CUT_MISSILE_START:
                effect->Inst = object_CreateInstance("i_missile");
                effect->Timer = 0.0f;
                effect->State = CUT_MISSILE_FLYING;
                pos.x = effect->Pos.x;
                pos.y = effect->Pos.y + 1.5f;
                pos.z = effect->Pos.z;
                if (!(rand() & 1)) {
                    fx = rand() & 1 ? FX_GTURRET_MISSILE : 0x35;
                    sndAddEmitter(NULL, &pos.x, &vel.x, 24.0f, 0.2f, 0, fx, 85, 0);
                }
                /* fall through */

            case CUT_MISSILE_FLYING:
                effect->Timer = dt * 1.1f + effect->Timer;
                pos.x = effect->Pos.x;
                pos.y = (float)(sin((1.0f - effect->Timer) * HALF_PI) * 1.5 + effect->Pos.y);
                pos.z = effect->Pos.z;
                if (effect->Timer > 1.0f) {
                    up.x = 0.0f;
                    up.y = -1.0f;
                    up.z = 0.0f;
                    cutscene_CreateEmitter(0, 6, &effect->Pos, &up);
                    if (!(rand() & 1)) {
                        sndAddEmitter(NULL, &pos.x, &vel.x, 24.0f, 0.2f, 0, FX_IMPACT, 120, 0);
                    }
                    effect->Timer = 0.0f;
                    effect->State = CUT_MISSILE_DONE;
                } else {
                    hal_mtx_SetScale(&effect->Inst->parts[0].matrix, 0.1f, 0.1f, 0.1f);
                    hal_mtx_RotateX(&effect->Inst->parts[0].matrix, 90.0f);
                    hal_mtx_Translate(&effect->Inst->parts[0].matrix, pos.x, pos.y, pos.z);
                    effect->Inst->parts[0].next = view->nodes;
                    if (effect->Inst->parts[0].next != NULL) {
                        effect->Inst->parts[0].next->prev = &effect->Inst->parts[0];
                    }
                    effect->Inst->parts[0].prev = NULL;
                    view->nodes = &effect->Inst->parts[0];
                }
                break;

            case CUT_MISSILE_DONE:
                effect->Timer += 1.0f;
                if (effect->Timer > 3.0f) {
                    object_FreeInstance(effect->Inst);
                    effect->Life = 0.0f;
                }
                break;
            }
            break;

        case CUT_EFFECT_LAUNCHER:
            /* a missile each time 0.3 seconds have passed */
            effect->Timer += dt;
            if (effect->Timer > 0.3f) {
                missile.Pos.x = RANDOM_SPREAD(effect->Spread.x) + effect->Pos.x;
                missile.Pos.y = RANDOM_SPREAD(effect->Spread.y) + effect->Pos.y;
                missile.Pos.z = RANDOM_SPREAD(effect->Spread.z) + effect->Pos.z;
                missile.State = CUT_MISSILE_START;
                missile.Life = 99.0f;
                missile.Timer = 0.0f;
                missile.Type = CUT_EFFECT_MISSILE;
                cutscene_AddEffect(&missile);
                effect->Timer = 0.0f;
            }
            break;
        }
    }
}

/* Allocates the three color tables of fire_colors and fills them. In each, the odd entries are a ramp that
   gets darker: grey with an alpha that falls too, green, and orange. The even entries are transparent
   black, but in the third table a blue with an alpha of 0xc8. A second call allocates new tables and does not free
   the old ones. */
void __cdecl cutscene_CreateFireColors(void)
{
    signed char i;
    signed char j;
    uchar r;
    uchar g;
    uchar b;
    uchar a;

    for (i = 0; i < FIRE_COLOR_TABLES; i++) {
        fire_colors[i] = gsys_malloc(FIRE_COLORS * sizeof(hal_rgba), 0x100);
        if (fire_colors[i] == NULL)
            _assert("fire_colors[i]", CUTSCENE_C_FILE, 3647);
        for (j = 0; j < FIRE_COLORS; j++) {
            r = g = b = 0;
            a = 0xff;
            if (j & 1) {
                switch (i) {
                case 0:
                    r = g = b = a = (uchar)(0xff - j * 7);
                    break;
                case 1:
                    g = (uchar)(0xff - j * 7);
                    break;
                case 2:
                    r = (uchar)(0xff - j * 7);
                    g = r / 3;
                    break;
                }
            } else {
                switch (i) {
                case 0:
                    r = g = b = a = 0;
                    break;
                case 1:
                    r = g = b = a = 0;
                    break;
                case 2:
                    b = a = 0xc8;
                    r = g = 0x50;
                    break;
                }
            }
            fire_colors[i][j].r = r;
            fire_colors[i][j].g = g;
            fire_colors[i][j].b = b;
            fire_colors[i][j].a = a;
        }
    }
}

/* Creates a particle emitter. With pos and dir it stands at pos; where either is NULL, it takes its place and
   direction from the world matrix of cut_objs[id], which must have an Instance. The particles of kinds 0 to 5
   fly against the direction, kinds 0, 1 and 3 with a drift upwards; those of kind 6, a fire in one of the
   fire_colors at random, start upwards whatever the direction is. Kind 6 needs the tables of
   cutscene_CreateFireColors, which cutscene_SetupLevel makes for the ending alone. Any other kind leaves the
   description as particle_InitDesc made it. With pos NULL and a kind other than 6 the emitter becomes the
   object's own: it replaces the one the object had, and cutscene_UpdateEmitters moves it. */
void __cdecl cutscene_CreateEmitter(uchar id, uchar kind, hal_vec3 *pos, hal_vec3 *dir)
{
    obj_common common;
    particle_desc desc;
    ushort emitter;

    if (pos != NULL && dir != NULL) {
        common.pos.x = pos->x;
        common.pos.y = pos->y;
        common.pos.z = pos->z;
        common.dir.x = dir->x;
        common.dir.y = dir->y;
        common.dir.z = dir->z;
        common.down.x = 0.0f;
        common.down.y = 1.0f;
        common.down.z = 0.0f;
        common.vel.x = 0.0f;
        common.vel.y = 0.0f;
        common.vel.z = 0.0f;
    } else {
        if (cut_objs[id].Instance == NULL)
            _assert("cut_objs[id].Instance != NULL", CUTSCENE_C_FILE, 3702);
        obj_common_SetFromMatrix(&common, &cut_objs[id].WorldMatrix);
    }
    particle_InitDesc(&desc, &common, 0);

    /* start_size and end_size are in 1/256, frame_rate in 1/256 of a frame a second */
    switch (kind) {
    case 0:
        desc.frames = particle_mats + 12;
        desc.num_frames = 2;
        desc.colors = particle_colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.start_size = 12;
        desc.end_size = 85;
        desc.field_0x58 = 1.0f;
        desc.flags |= PARTICLE_RANDOM_FLIP;
        desc.spread_dir = 15;
        desc.spread_side = 15;
        desc.radius = 0.01f;
        desc.drag = 0.95f;
        desc.rate = 20.0f;
        desc.rate_decay = desc.rate / 8.0f;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.y -= 0.1f;
        break;

    case 1: /* as kind 0, but faster and with more of the drift */
        desc.frames = particle_mats + 12;
        desc.num_frames = 2;
        desc.colors = particle_colors;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.start_size = 12;
        desc.end_size = 85;
        desc.field_0x58 = 1.0f;
        desc.flags |= PARTICLE_RANDOM_FLIP;
        desc.spread_dir = 15;
        desc.spread_side = 15;
        desc.radius = 0.01f;
        desc.drag = 0.95f;
        desc.rate = 20.0f;
        desc.rate_decay = desc.rate / 8.0f;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.y = (float)(desc.velocity.y - 0.2);
        desc.velocity.x *= 3.5f;
        desc.velocity.y *= 3.5f;
        desc.velocity.z *= 3.5f;
        break;

    case 2: /* small explosions: the first frames at a fixed rate, under a color ramp */
        desc.frames = explosions_explo_tex;
        desc.num_frames = 11;
        desc.frame_rate = 30 * 256;
        desc.colors = particle_colors + PARTICLE_RAMP_COLORS;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.flags |= PARTICLE_RANDOM_FLIP | PARTICLE_ANIM_ONCE;
        desc.start_size = 64;
        desc.end_size = 85;
        desc.field_0x58 = 1.0f;
        desc.velocity.x = 0.0f;
        desc.velocity.y = 0.0f;
        desc.velocity.z = 0.0f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.radius = 0.0f;
        desc.drag = 0.8f;
        desc.mesh_flags |= EFFECT_MESH_FORMAT;
        desc.rate = 8.0f;
        desc.life = 1.0f;
        desc.count = 100;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.x *= 1.75f;
        desc.velocity.y *= 1.75f;
        desc.velocity.z *= 1.75f;
        break;

    case 4: /* as kind 2, but 11 times as large at the start and 33 times at the end */
        desc.frames = explosions_explo_tex;
        desc.num_frames = 11;
        desc.frame_rate = 30 * 256;
        desc.colors = particle_colors + PARTICLE_RAMP_COLORS;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.flags |= PARTICLE_RANDOM_FLIP | PARTICLE_ANIM_ONCE;
        desc.start_size = 704;
        desc.end_size = 2816;
        desc.field_0x58 = 1.0f;
        desc.velocity.x = 0.0f;
        desc.velocity.y = 0.0f;
        desc.velocity.z = 0.0f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.radius = 0.0f;
        desc.drag = 0.8f;
        desc.mesh_flags |= EFFECT_MESH_FORMAT;
        desc.rate = 8.0f;
        desc.life = 1.0f;
        desc.count = 100;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.x *= 1.75f;
        desc.velocity.y *= 1.75f;
        desc.velocity.z *= 1.75f;
        break;

    case 5: /* a little smaller than kind 4, fewer a second and faster */
        desc.frames = explosions_explo_tex;
        desc.num_frames = 11;
        desc.frame_rate = 30 * 256;
        desc.colors = particle_colors + PARTICLE_RAMP_COLORS;
        desc.num_colors = PARTICLE_RAMP_COLORS;
        desc.flags |= PARTICLE_RANDOM_FLIP | PARTICLE_ANIM_ONCE;
        desc.start_size = 560;
        desc.end_size = 2240;
        desc.field_0x58 = 1.0f;
        desc.velocity.x = 0.0f;
        desc.velocity.y = 0.0f;
        desc.velocity.z = 0.0f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.radius = 0.0f;
        desc.drag = 0.8f;
        desc.mesh_flags |= EFFECT_MESH_FORMAT;
        desc.rate = 5.0f;
        desc.life = 1.0f;
        desc.count = 150;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.x *= 2.25f;
        desc.velocity.y *= 2.25f;
        desc.velocity.z *= 2.25f;
        break;

    case 3: /* small explosions with all the frames and no color ramp */
        desc.frames = explosions_explo_tex;
        desc.num_frames = EXPLOSION_FRAMES;
        desc.frame_rate = 0;
        desc.colors = NULL;
        desc.num_colors = 0;
        desc.flags |= PARTICLE_RANDOM_FLIP;
        desc.start_size = 64;
        desc.end_size = 85;
        desc.field_0x58 = 1.0f;
        desc.velocity.x = 0.0f;
        desc.velocity.y = 0.0f;
        desc.velocity.z = 0.0f;
        desc.spread_dir = 0;
        desc.spread_side = 0;
        desc.radius = 0.0f;
        desc.drag = 0.8f;
        desc.mesh_flags |= EFFECT_MESH_FORMAT;
        desc.rate = 8.0f;
        desc.life = 1.0f;
        desc.count = 100;
        desc.velocity.x = -common.dir.x;
        desc.velocity.y = -common.dir.y;
        desc.velocity.z = -common.dir.z;
        desc.velocity.y = (float)(desc.velocity.y - 0.2);
        desc.velocity.x *= 1.5f;
        desc.velocity.y *= 1.5f;
        desc.velocity.z *= 1.5f;
        break;

    case 6:
        desc.frames = particle_mats + 16;
        desc.num_frames = 1;
        desc.frame_rate = 0;
        desc.colors = fire_colors[rand() % FIRE_COLOR_TABLES];
        desc.num_colors = FIRE_COLORS;
        desc.flags |= PARTICLE_RANDOM_FLIP;
        desc.start_size = 30;
        desc.end_size = 1;
        desc.field_0x58 = 1.0f;
        desc.drag = 0.0f;
        desc.mesh_flags |= EFFECT_MESH_FORMAT;
        desc.rate = 80.0f;
        desc.life = 3.0f;
        desc.count = 30;
        desc.velocity.x = 0.0f;
        desc.velocity.y = -0.25f;
        desc.velocity.z = 0.0f;
        desc.dir.x = 1.2f;
        desc.dir.y = 0.0f;
        desc.dir.z = 0.0f;
        desc.side.x = 0.0f;
        desc.side.y = 0.0f;
        desc.side.z = 1.2f;
        desc.spread_dir = 28;
        desc.spread_side = 28;
        desc.radius = 0.02f;
        /* the one force of every fire: it stops the rise after a second, then the particles sink */
        cut_fire_force.accel.x = 0.0f;
        cut_fire_force.accel.y = 0.25f;
        cut_fire_force.accel.z = 0.0f;
        cut_fire_force.positional = 0;
        emitter = particle_CreateEmitter(&desc);
        particle_AddAttachment(emitter, &cut_fire_force);
        return;
    }

    if (pos == NULL) {
        if (cut_objs[id].ParticleGen != NODE_NIL)
            cutscene_DeleteEmitter(id);
        emitter = particle_CreateEmitter(&desc);
        cut_objs[id].ParticleGen = message_CreateWatchGroup(NODE_NIL, emitter);
    } else {
        particle_CreateEmitter(&desc);
    }
}

/* Moves the emitter of each object that has one to the point (0, -0.1, -0.4) of the object's own space. An
   object whose emitter is gone gives up its watch group. dt is not used. */
void __cdecl cutscene_UpdateEmitters(cutscene_data *cuts, float dt)
{
    uint i;
    ushort group;
    ushort emitter;
    hal_vec3 offset;
    hal_vec3 pos;

    for (i = 0; i < cuts->NumObjects; i++) {
        group = cut_objs[i].ParticleGen;
        if (group != NODE_NIL) {
            emitter = message_GetWatchedObject(group);
            if (emitter != NODE_NIL) {
                offset.x = 0.0f;
                offset.y = -0.1f;
                offset.z = -0.4f;
                hal_mtx_TransformPoint(&cut_objs[i].WorldMatrix, &offset, &pos);
                particle_SetEmitterPos(emitter, &pos);
            } else {
                message_FreeGroup(group);
                cut_objs[i].ParticleGen = NODE_NIL;
            }
        }
    }
}

/* Deletes the emitter of cut_objs[id], where it still exists, and the object's watch group. Does nothing for an
   object without one. */
void __cdecl cutscene_DeleteEmitter(uchar id)
{
    ushort group;
    ushort emitter;

    group = cut_objs[id].ParticleGen;
    if (group != NODE_NIL) {
        emitter = message_GetWatchedObject(cut_objs[id].ParticleGen);
        if (emitter != NODE_NIL)
            particle_DeleteEmitter(emitter);
        message_FreeGroup(group);
        cut_objs[id].ParticleGen = NODE_NIL;
    }
}

/* Goes through the events of a cutscene before its objects are created, and changes the record in place.
   An event CUT_EVENT_PLAYER_CRAFT gives the object Args[0] the model of craft; for the Falcon it is the
   object Args[1] where that is not 0, and CUT_NO_CRAFT_OBJECT there ends the whole pass, so that the events
   behind it stay as they are. Another craft than the nine changes no name. The last
   CUT_EVENT_DESTROY_MODELS sets cut_destroy_models from the start. In the ending without a medal the events
   that show the medal hide it, and so does each that would speak. */
void __cdecl cutscene_ProcessActions(cutscene_data *cuts, uchar craft)
{
    uint i;
    uint obj;

    for (i = 0; i < cuts->NumEvents; i++) {
        if (cuts->Events[i].Type == CUT_EVENT_DESTROY_MODELS)
            cut_destroy_models = (ushort)cuts->Events[i].Args[0];

        if (cutscene_is_ending && cut_medal_rank == MEDAL_NONE) {
            if (cuts->Events[i].Type == CUT_EVENT_SHOW && cuts->Events[i].Args[0] == CUT_MEDAL_OBJECT)
                cuts->Events[i].Type = CUT_EVENT_HIDE;
            if (cuts->Events[i].Type == CUT_EVENT_SPEECH) {
                cuts->Events[i].Type = CUT_EVENT_HIDE;
                cuts->Events[i].Args[0] = CUT_MEDAL_OBJECT;
            }
        }

        if (cuts->Events[i].Type == CUT_EVENT_PLAYER_CRAFT) {
            obj = cuts->Events[i].Args[0];
            if (cuts->Events[i].Args[1] != 0 && craft == CRAFT_FALCON) {
                obj = cuts->Events[i].Args[1];
                if (obj == CUT_NO_CRAFT_OBJECT)
                    break;
            }
            switch (craft) {
            case CRAFT_XWING:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/xwing");
                break;
            case CRAFT_YWING:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/ywing");
                break;
            case CRAFT_AWING:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/awing");
                break;
            case CRAFT_VWING:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/vwing");
                break;
            case CRAFT_SPEEDER:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/snowspeeder");
                break;
            case CRAFT_FALCON:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/falcon");
                break;
            case CRAFT_TIE_INTER:
                strcpy(cuts->Objects[obj].Name, "tie_inter");
                break;
            case CRAFT_T16:
                strcpy(cuts->Objects[obj].Name, "pl_crafts/t16");
                break;
            case CRAFT_NABOO:
                strcpy(cuts->Objects[obj].Name, "koelsch");
                break;
            }
        }
    }
}

/* Sets up the frame of cutscene 19, the one with the logos, and returns the speed to play it at: 2 before
   frame 80 and from 121 to 769, else 1, with a ramp from 1 to 2 over frames 110 to 120. "nin_pc" is shown
   before frame 95, "factor" and "f5" from frame 996 on. The clear color goes from white to black over frames
   745 to 775. The three backdrops have to be loaded. */
float __cdecl cutscene_UpdateLogos(uint frame)
{
    layer *l;
    float fade;
    float speed;
    /* not in the original: the width of a screen of 4 to 3 of this height, for which the pictures' sizes below are meant */
    float width = cut_screen_width * (4.0f / 3.0f) / hal_aspect;

    l = cutscene_GetBackdropLayer(cut_factor);
    l->scale_x = width * 0.34f / 240.0f;
    l->scale_y = cut_screen_height * 0.48f / 240.0f;
    l->x = -256.0f * l->scale_x;
    l->y = -48.0f * l->scale_y + 5.0f;
    l->flags |= 0x2400000 | LAYER_TRANSLUCENT;
    layer_util_SetLayerVisible(cut_layer_pool, l, frame > 995);

    l = cutscene_GetBackdropLayer(cut_f5);
    l->scale_x = width * 0.38f / 240.0f;
    l->scale_y = cut_screen_height * 0.47f / 240.0f;
    l->x = -96.0f * l->scale_x;
    l->y = -128.0f * l->scale_y;
    l->flags |= 0x2400000 | LAYER_TRANSLUCENT;
    layer_util_SetLayerVisible(cut_layer_pool, l, frame > 995);

    l = cutscene_GetBackdropLayer(cut_nin_pc);
    l->scale_x = width * 0.476f / 240.0f;
    l->scale_y = cut_screen_height * 0.578f / 240.0f;
    l->x = -192.0f * l->scale_x;
    l->y = -64.0f * l->scale_y;
    l->flags |= 0x2400000;
    layer_util_SetLayerVisible(cut_layer_pool, l, frame < 95);

    if (frame >= 745 && frame <= 775) {
        fade = (frame - 745.0f) / 30.0f;
        fade = math_utility_EaseInOut(1.0f - fade) * 255.0f;
        world_clear_color.r = (uchar)(int)fade;
        world_clear_color.g = (uchar)(int)fade;
        world_clear_color.b = (uchar)(int)fade;
    }
    if (frame > 300 && frame < 320)
        world_SetViewDists(19.75f, 19.75f);
    cut_blank_frames = 0; /* no black frames at a cut */

    speed = 1.0f;
    if (frame < 80)
        speed = 2.0f;
    if (frame >= 110 && frame <= 120)
        speed = (frame - 110.0f) / 10.0f + 1.0f;
    if (frame > 120 && frame < 770)
        speed = 2.0f;

    if ((current_game.Flags & GAME_FLAG_HIGH_RES) == 0) {
        if (frame >= 780 && frame <= 995) {
            game_loop_hal_flags_on |= 0x11;
            game_loop_hal_flags_off &= ~0x11u;
        } else {
            game_loop_hal_flags_on &= ~0x11u;
            game_loop_hal_flags_off |= 0x11;
        }
    }
    return speed;
}

/* Sets up the frame of the ending: its backdrop "big_cor", which has to be loaded, and the medal,
   cut_objs[CUT_MEDAL_OBJECT]. With a medal, the backdrop fades out from frame 170 on and is hidden
   from 200 on, while the medal's tint, in the color of its rank, fades in over frames 170 to 200; it fades out
   again over 390 to 420, and from 171 to 419 a reflection moves over the medal. Without a medal, the backdrop
   stays until frame 419. dt is not used. */
void __cdecl cutscene_UpdateEnding(uint frame, float dt)
{
    layer *l;
    float fade;
    hal_vec3 eye;

    l = cutscene_GetBackdropLayer(cut_big_cor);
    /* the width of a screen of 4 to 3 of this height; the original has cut_screen_width alone */
    l->scale_x = cut_screen_width * (4.0f / 3.0f) / hal_aspect * 0.8f / 240.0f;
    l->scale_y = cut_screen_height * 1.0f / 240.0f;
    l->x = -64.0f * l->scale_x + 4.0f;
    l->y = -64.0f * l->scale_y + 5.0f;
    l->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    layer_util_SetLayerVisible(cut_layer_pool, l, frame < (cut_medal_rank != MEDAL_NONE ? 200u : 420u));
    l->r = 0xff;
    l->g = 0xff;
    l->b = 0xff;
    cut_medal_color.r = 0xff;
    cut_medal_color.g = 0xff;
    cut_medal_color.b = 0xff;

    /* fade is the backdrop's alpha; the medal's is the rest */
    fade = 1.0f;
    cut_medal_scale = 1.34f;
    if (frame >= 170 && frame <= 200)
        fade = (float)(1.0 - (frame - 170.0) / 30.0);
    if (frame >= 390 && frame <= 420)
        fade = (float)((frame - 390.0) / 30.0);
    cut_medal_color.a = (uchar)(int)((1.0f - fade) * 255.0f);
    l->a = (uchar)(int)(cut_medal_rank != MEDAL_NONE ? fade * 255.0f : 255.0f);

    if (cut_medal_rank > MEDAL_NONE) {
        /* outside the two fades the medal keeps its last tint */
        if ((frame >= 170 && frame <= 200) || (frame >= 390 && frame <= 420)) {
            /* 1.7 is the largest value in cut_rank_colors */
            cut_medal_color.r = (uchar)(int)(cut_rank_colors[cut_medal_rank - 1].x * 255.0f / 1.7f);
            cut_medal_color.g = (uchar)(int)(cut_rank_colors[cut_medal_rank - 1].y * 255.0f / 1.7f);
            cut_medal_color.b = (uchar)(int)(cut_rank_colors[cut_medal_rank - 1].z * 255.0f / 1.7f);
            object_TintInstance(&cut_objs[CUT_MEDAL_OBJECT].SimpleInstance->inst, &cut_medal_color);
        }
        if (frame >= 171 && frame <= 419) {
            eye.x = (float)(cos(cut_time * 30.0f * 1.1f * PI / 180.0f) * 50.0);
            eye.y = (float)(sin(cut_time * 30.0f * 1.2f * PI / 180.0f) * 50.0);
            eye.z = (float)(sin(cut_time * 30.0f * 1.3f * PI / 180.0f) * 10.0);
            cutscene_SetEnvMapCoords(&cut_objs[CUT_MEDAL_OBJECT].SimpleInstance->mesh,
                                     &cut_objs[CUT_MEDAL_OBJECT].WorldMatrix, &eye, 0.9f);
        }
    }
    cut_skip_list1_head = frame < 420; /* cutscene_DrawFrame leaves out the first node of its second list */
}

/* Counts a frame in game_frame_count and returns the time in seconds by which the cutscene advances: the last
   frame's, rounded to the nearest multiple of the display period where that is known, which hal_GetFrameStats
   never says; 1/60 where the result is 0. */
float __cdecl cutscene_GetFrameTime(void)
{
    hal_frame_stats stats;
    float dt;
    float rem;

    hal_GetFrameStats(&stats);
    dt = stats.frame_time;
    game_frame_count++;
    rem = (float)fmod(dt, stats.display_period);
    if (rem > 0.0f)
        dt = rem / stats.display_period < 0.5f ? dt - rem : dt + stats.display_period - rem;
    if (dt <= 0.0f)
        dt = 1.0f / 60.0f;
    frame_time_Begin(dt); /* not in the original */
    return dt;
}

/* Sets the texture coordinates of the textured faces in the mesh's first group from the direction eye to
   vertex, mirrored about the vertex's normal; matrix turns the normals and transforms the vertices first. The
   mirrored direction's x and z, 1 to -1, give 0 to 2 times scale textures. cut_envmap_normals and
   cut_envmap_tags keep turned normals, for this call only. */
void __cdecl cutscene_SetEnvMapCoords(hal_mesh *mesh, hal_matrix *matrix, hal_vec3 *eye, float scale)
{
    hal_quad *face;
    hal_vec3s *normal;
    hal_vec3s *vertex;
    ushort *normal_idx;
    ushort *vertex_idx;
    short *uv;
    hal_vec3 *n;
    hal_vec3 vec;
    hal_vec3 ray;
    float dot;
    int faces_left;
    int corner;
    int i;

    for (i = 0; i < ENVMAP_CACHE_SIZE; i++)
        cut_envmap_tags[i] = 0xffff;

    face = mesh->list.face->faces;
    normal = mesh->normals;
    for (faces_left = mesh->list.face->face_num; faces_left > 0; faces_left--) {
        normal_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_NORMALS) >> 4));
        vertex_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_VERTICES) >> 16));
        uv = (short *)((uint *)face + (face->mode & HAL_FACE_MODE_UV));
        if ((face->flags & HAL_FACE_TEXTURED) != 0) {
            for (corner = ((face->flags & HAL_FACE_QUAD) != 0) + 2; corner >= 0; corner--) {
                i = *normal_idx;
                normal_idx++;
                n = &cut_envmap_normals[i & (ENVMAP_CACHE_SIZE - 1)];
                if (cut_envmap_tags[i & (ENVMAP_CACHE_SIZE - 1)] != i) {
                    cut_envmap_tags[i & (ENVMAP_CACHE_SIZE - 1)] = (ushort)i;
                    normal = (hal_vec3s *)mesh->normals + i;
                    vec.x = normal->x;
                    vec.y = normal->y;
                    vec.z = normal->z;
                    hal_mtx_TransformVector(matrix, &vec, n);
                    hal_vec_Normalize(n);
                }

                vertex = (hal_vec3s *)mesh->vertices + *vertex_idx;
                vertex_idx++;
                vec.x = vertex->x / VERTEX_SCALE;
                vec.y = vertex->y / VERTEX_SCALE;
                vec.z = vertex->z / VERTEX_SCALE;
                hal_mtx_TransformPoint(matrix, &vec, &ray);
                ray.x -= eye->x;
                ray.y -= eye->y;
                ray.z -= eye->z;
                hal_vec_Normalize(&ray);

                dot = (n->x * ray.x + n->y * ray.y + n->z * ray.z) * 2.0f;
                ray.x -= dot * n->x;
                ray.y -= dot * n->y;
                ray.z -= dot * n->z;
                uv[0] = (short)((1.0f - ray.x) * scale * TEXCOORD_ONE);
                uv[1] = (short)((1.0f - ray.z) * scale * TEXCOORD_ONE);
                uv += 2;
            }
        }
        face = (hal_quad *)((char *)face + ((face->mode & HAL_FACE_MODE_SIZE) >> 22));
    }
}

/* Loads the image resource 'backdrop/<name>', cuts it into tiles and makes a material of each and a layer
   that shows them; with alpha a pixel's value is its alpha too. The image is freed: b->Image is NULL. The
   same as backdrop_Load, but for the flags of the allocations and a letter counter of this module. */
backdrop *__cdecl cutscene_LoadBackdrop(char *name, ushort tile_width, ushort tile_height, bool alpha)
{
    backdrop *b;
    layer *l;
    hal_material_desc mat_desc;
    hal_tex_info tex_info;
    char mat_name[8];
    char tex_name[8];
    char path[64];
    uchar *pixels;
    uchar *tile;
    int num_colors;
    int tile_size;
    uint offset;
    uint i;
    uint y;

    b = gsys_malloc(sizeof(backdrop), 0x100);
    if (b == NULL)
        _assert("b", CUTSCENE_C_FILE, 4444);
    memset(b, 0, sizeof(backdrop));
    sprintf(path, "backdrop/%s", name);
    b->Image = data_LoadResource(path);
    if (b->Image == NULL)
        _assert("b->Image", CUTSCENE_C_FILE, 4449);
    b->Flags = 0;
    b->TileWidth = tile_width;
    b->TileHeight = tile_height;
    b->Letter = cut_next_letter;
    cut_next_letter++;

    num_colors = 256;
    b->NibblesPerPixel = 2;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_PAL4) {
        b->NibblesPerPixel = 1;
        num_colors = 16;
    }
    /* note: a HAL_FORMAT_GREY4 image keeps the 2 nibbles of an 8-bit one */
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB16)
        b->NibblesPerPixel = 4;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB32)
        b->NibblesPerPixel = 8;
    b->NumTiles = (b->Image->width + b->TileWidth - 1) / b->TileWidth;
    b->NumTiles *= (b->Image->height + b->TileHeight - 1) / b->TileHeight;

    b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0x100);
    if (b->MaterialIDs == NULL)
        _assert("b->MaterialIDs", CUTSCENE_C_FILE, 4469);
    for (i = 0; i < b->NumTiles; i++)
        b->MaterialIDs[i] = HAL_MATERR;
    b->Layer = l = gsys_malloc(sizeof(layer), 0x100);
    if (b->Layer == NULL)
        _assert("b->Layer", CUTSCENE_C_FILE, 4472);
    memset(b->Layer, 0, sizeof(layer));
    b->Layer->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0x100);
    if (b->Layer->map == NULL)
        _assert("b->Layer->map", CUTSCENE_C_FILE, 4475);

    strcpy(mat_name, "P____");
    strcpy(tex_name, "Q_____");
    mat_name[1] = b->Letter + 'A';
    tex_name[1] = b->Letter + 'A';
    memset(&mat_desc, 0, sizeof(mat_desc));
    memset(&tex_info, 0, sizeof(tex_info));
    strcpy(mat_desc.name, mat_name);
    tex_info.name = tex_name;
    tex_info.width = b->TileWidth;
    tex_info.height = b->TileHeight;
    tex_info.level = 1;
    tex_info.format = b->Image->format | (alpha ? HAL_FORMAT_VALUE_ALPHA : 0);
    tex_info.data[8] = b->Image->data; /* the palette, where the format has one */
    tile_size = b->TileWidth * b->TileHeight * b->NibblesPerPixel / 2;
    tex_info.data[0] = gsys_malloc(tile_size, 0x100);
    if (tex_info.data[0] == NULL)
        _assert("tex_info.data[0]", CUTSCENE_C_FILE, 4495);

    pixels = b->Image->data + ((b->Image->format & HAL_FORMAT_ALPHA) ? 4 : 3) * num_colors;
    if ((b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_GREY4
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_GREY8
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB16
        || (b->Image->format & HAL_FORMAT_KIND) == HAL_FORMAT_RGB32)
        pixels = b->Image->data;

    for (i = 0; i < b->NumTiles; i++) {
        sprintf(mat_desc.name + 2, "%03ld", i);
        sprintf(tex_info.name + 2, "%03ld", i);
        /* note: the tiles in a row are counted without a last partial one here, and with it in NumTiles */
        offset = i % (b->Image->width / b->TileWidth) * b->TileWidth;
        offset += i / (b->Image->width / b->TileWidth) * b->TileHeight * b->Image->width;
        offset *= b->NibblesPerPixel;
        offset /= 2;
        for (y = 0; y < b->TileHeight; y++) {
            tile = tex_info.data[0];
            gsys_memcpy(tile + y * b->TileWidth * b->NibblesPerPixel / 2,
                        pixels + (offset + y * b->Image->width * b->NibblesPerPixel / 2),
                        b->TileWidth * b->NibblesPerPixel / 2);
        }
        l->map[i] = hal_CreateMaterial(&mat_desc, &tex_info, true);
        b->MaterialIDs[i] = l->map[i];
        if (b->MaterialIDs[i] == HAL_MATERR)
            _assert("b->MaterialIDs[i] != HAL_MATERR", CUTSCENE_C_FILE, 4518);
    }
    gsys_free(tex_info.data[0]);

    l->width = b->Image->width / b->TileWidth;
    l->height = b->Image->height / b->TileHeight;
    l->scale_x = 1.0f;
    l->scale_y = 1.0f;
    l->r = 0xff;
    l->g = 0xff;
    l->b = 0xff;
    l->a = 0xff;
    gsys_free(b->Image);
    b->Image = NULL;
    return b;
}

/* Returns the layer of a backdrop. */
layer *__cdecl cutscene_GetBackdropLayer(backdrop *b)
{
    return b->Layer;
}

/* Starts the fade to black: creates cut_fade_box, whose layer covers the view and is transparent at first, and
   shows it in pool. cutscene_UpdateFade then raises its alpha by speed * 30 a second. Does nothing while a fade
   is running. */
void __cdecl cutscene_StartFade(layer_pool *pool, hal_view *view, float speed)
{
    layer *l;

    if (cut_fade_box == NULL) {
        cut_fade_hold = 0;
        cut_fade_speed = speed * 30.0f;
        cut_fade_box = cutscene_CreateBox(64, 16);
        l = cutscene_GetBackdropLayer(cut_fade_box);
        l->scale_x = view->width / 64.0f;
        l->scale_y = view->height / 16.0f;
        l->x = -(view->width / 2.0f);
        l->y = -(view->height / 2.0f);
        l->depth = -100.0f;
        l->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
        layer_util_AddLayer(pool, l, 0);
        layer_util_SetLayerVisible(pool, l, true);
    }
}

/* Creates a box of xsize x ysize pixels, multiples of 64 and of 16, whose layer repeats one white tile of
   64x16. The layer's color and alpha are left at 0. */
backdrop *__cdecl cutscene_CreateBox(short xsize, short ysize)
{
    hal_material_desc mat_desc = {
        .flags = HAL_MATERIAL_TEXTURED,
        .tex_id = 0,
        .ambient = 1.0f,
        .diffuse = 1.0f,
        .specular = 0.0f,
        .spec_exponent = 0,
        .name = "P____",
    };
    hal_tex_info tex_info = {
        .name = cut_box_tex_name,
        .width = 0,
        .height = 0,
        .level = 1,
        .alpha_shift = 0,
        .format = HAL_FORMAT_RGB16,
    };
    backdrop *b;
    layer *l;
    uint tile_size;
    uint i;

    if ((xsize & 63) != 0 || (ysize & 15) != 0)
        _assert("(xsize&63) == ZERO && (ysize&15)==ZERO", CUTSCENE_C_FILE, 4557);

    b = gsys_malloc(sizeof(backdrop), 0x100);
    if (b == NULL)
        _assert("b", CUTSCENE_C_FILE, 4561);
    memset(b, 0, sizeof(backdrop));
    b->TileWidth = 64;
    b->TileHeight = 16;
    b->NibblesPerPixel = 4;
    b->NumTiles = (xsize + b->TileWidth - 1) / b->TileWidth;
    b->NumTiles *= (ysize + b->TileHeight - 1) / b->TileHeight;
    b->MaterialIDs = gsys_malloc(b->NumTiles * sizeof(ushort), 0x100);
    if (b->MaterialIDs == NULL)
        _assert("b->MaterialIDs", CUTSCENE_C_FILE, 4570);
    b->Layer = gsys_malloc(sizeof(layer), 0x100);
    l = b->Layer;
    if (l == NULL)
        _assert("l", CUTSCENE_C_FILE, 4574);
    memset(l, 0, sizeof(layer));
    l->map = gsys_malloc(b->NumTiles * sizeof(ushort), 0x100);
    if (l->map == NULL)
        _assert("l->map", CUTSCENE_C_FILE, 4577);

    tile_size = b->TileWidth * b->TileHeight * b->NibblesPerPixel / 2;
    tex_info.width = b->TileWidth;
    tex_info.height = b->TileHeight;
    tex_info.data[0] = gsys_malloc(tile_size, 0x100);
    if (tex_info.data[0] == NULL)
        _assert("tex_info.data[0]", CUTSCENE_C_FILE, 4584);
    memset(tex_info.data[0], 0xff, tile_size);
    tex_info.name[1] = cut_next_letter + 'A';
    mat_desc.name[1] = cut_next_letter + 'A';
    b->MaterialIDs[0] = hal_CreateMaterial(&mat_desc, &tex_info, true);
    l->map[0] = b->MaterialIDs[0];
    if (b->MaterialIDs[0] == HAL_MATERR)
        _assert("b->MaterialIDs[0] != HAL_MATERR", CUTSCENE_C_FILE, 4589);
    gsys_free(tex_info.data[0]);

    l->width = xsize / b->TileWidth;
    l->height = ysize / b->TileHeight;
    l->scale_x = l->scale_y = 1.0f;
    for (i = 1; i < b->NumTiles; i++) {
        l->map[i] = l->map[0];
        b->MaterialIDs[i] = HAL_MATERR;
    }
    b->Letter = cut_next_letter;
    cut_next_letter++;
    return b;
}

/* Returns whether cutscene_StartFade has started a fade that cutscene_EndFade has not ended. */
bool __cdecl cutscene_IsFading(void)
{
    return cut_fade_box != NULL;
}

/* Raises the alpha of a running fade for dt seconds. Returns true from the seventh call on that finds the fade
   finished, and false before that or without a fade. pool and view are not used. */
bool __cdecl cutscene_UpdateFade(layer_pool *pool, hal_view *view, float dt)
{
    float alpha;

    if (cut_fade_box != NULL) {
        alpha = cut_fade_box->Layer->a + cut_fade_speed * dt;
        if (alpha > 255.0f) {
            cut_fade_box->Layer->a = 0xff;
            cut_fade_hold++;
            if (cut_fade_hold >= CUT_FADE_HOLD_FRAMES)
                return true;
        } else {
            cut_fade_box->Layer->a = (uchar)(int)alpha;
        }
    }
    return false;
}

/* Ends a fade, where one is running: takes its layer out of pool. view is not used. */
void __cdecl cutscene_EndFade(layer_pool *pool, hal_view *view)
{
    if (cut_fade_box != NULL) {
        layer_util_RemoveLayer(pool, cut_fade_box->Layer);
        /* note: the box, its layer and its material are not freed */
        cut_fade_box = NULL;
    }
}

/* Returns how much a running fade leaves of the picture, from 1 at its start to 0; 1 without a fade. */
float __cdecl cutscene_GetFadeFactor(void)
{
    return cut_fade_box != NULL ? 1.0f - cut_fade_box->Layer->a / 255.0f : 1.0f;
}

/* Returns the model that stands for a level object of the base type in a cutscene, for an object whose record
   names none; NULL for a type that has no such model. */
char *__cdecl cutscene_GetObjectModelName(uchar type)
{
    switch (type) {
    case L3D_TYPE_STATIC:
    case L3D_TYPE_GENERIC_DESTROYABLE:
    case L3D_TYPE_YACHT:
    case L3D_TYPE_TRAIN_PILLAR:
    case L3D_TYPE_LANDING_PLATFORM:
    case L3D_TYPE_POWER_GENERATOR:
    case 0x4b:
        return NULL;
    case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
        return "b_ttu_hi";
    case L3D_TYPE_RADAR_DISH:
        return "b_lrsp";
    case L3D_TYPE_CONVOY_TRANSPORT:
        return "reb_transport";
    case L3D_TYPE_CONVOY_COMBAT:
        return "r_combat";
    case L3D_TYPE_GTURRET_MEGA:
        return "megaturret";
    case L3D_TYPE_GTURRET_SINGLE_LASER:
        return "r_tur_hi";
    case L3D_TYPE_GTURRET_TWIN_LASER:
        return "i_gtu_hi";
    default:
        return NULL;
    }
}
