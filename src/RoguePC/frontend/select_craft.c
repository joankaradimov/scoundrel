#include "rs3d_decls.h"

/* select_craft.c: the hangar, the screen in which the player chooses the craft for a level. The camera moves
   round a closed route from one craft to the next (hangar_pos), with a side trip from the Falcon to the TIE
   interceptor; the planet of the level stands outside, the craft's name and secondary weapon change with the
   one in view, and a button starts its spoken description. The hangar runs as a state machine in
   hangar_state: the camera's way in, resting, moving, and the launch of the chosen craft, which an accept
   button cuts short. main_frontend_SelectCraft sets it up, runs it frame by frame and gets the craft or a
   cancel. */

/* Bits of game_state.Cheats[0]: the car (pl_crafts/rmobil) in the V-wing's place. */
#ifndef CHEAT_CAR
#define CHEAT_CAR 0x2
#endif

/* The craft, as in game_state.Craft and hangar_slot_craft. */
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
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif

/* The eight craft are the hangar's objects 1 to 8; 0 is no slot. */
#ifndef HANGAR_NUM_SLOTS
#define HANGAR_NUM_SLOTS 8
#endif
#ifndef HANGAR_SLOT_NONE
#define HANGAR_SLOT_NONE 0
#endif
#ifndef HANGAR_SLOT_VWING
#define HANGAR_SLOT_VWING 5
#endif

#ifndef HANGAR_MAX_OBJ
#define HANGAR_MAX_OBJ 48
#endif
#ifndef HANGAR_OBJS_ROOM
#define HANGAR_OBJS_ROOM 56
#endif
#ifndef HANGAR_NUM_CAMROUTES
#define HANGAR_NUM_CAMROUTES 6
#endif
#ifndef HANGAR_NUM_CAMSTARTS
#define HANGAR_NUM_CAMSTARTS 8
#endif
#ifndef HANGAR_NUM_CAMWATCHES
#define HANGAR_NUM_CAMWATCHES 9
#endif
#ifndef HANGAR_NUM_LIGHTS
#define HANGAR_NUM_LIGHTS 1
#endif
#ifndef HANGAR_NUM_LAYERS
#define HANGAR_NUM_LAYERS 8
#endif
#ifndef HANGAR_INIT
#define HANGAR_INIT 0
#endif

/* hangar_obj.Flags, in their order: one of the craft, which have sound; placed once by
   select_craft_InitHangar and not moved; drawn in the first pass, behind the rest; drawn without the
   test whether it can be seen; that test looks at the box's edges alone; a ground shadow; the ground
   shadow of a droid or a pilot, of another material; the shadow's size times 2.5; craft_fx effects;
   sways in the air; drawn in the first pass by its id, over the background, and left out of the loops;
   the shadow's size times 0.35. */
#ifndef HANGAR_OBJ_CRAFT
#define HANGAR_OBJ_CRAFT 0x1
#endif
#ifndef HANGAR_OBJ_STATIC
#define HANGAR_OBJ_STATIC 0x2
#endif
#ifndef HANGAR_OBJ_BACKGROUND
#define HANGAR_OBJ_BACKGROUND 0x4
#endif
#ifndef HANGAR_OBJ_ALWAYS_DRAWN
#define HANGAR_OBJ_ALWAYS_DRAWN 0x8
#endif
#ifndef HANGAR_OBJ_TEST_EDGES
#define HANGAR_OBJ_TEST_EDGES 0x10
#endif
#ifndef HANGAR_OBJ_SHADOW
#define HANGAR_OBJ_SHADOW 0x40
#endif
#ifndef HANGAR_OBJ_SHADOW_FIGURE
#define HANGAR_OBJ_SHADOW_FIGURE 0x80
#endif
#ifndef HANGAR_OBJ_LARGE_SHADOW
#define HANGAR_OBJ_LARGE_SHADOW 0x100
#endif
#ifndef HANGAR_OBJ_CRAFT_FX
#define HANGAR_OBJ_CRAFT_FX 0x200
#endif
#ifndef HANGAR_OBJ_SWAYS
#define HANGAR_OBJ_SWAYS 0x400
#endif
#ifndef HANGAR_OBJ_DRAWN_BY_ID
#define HANGAR_OBJ_DRAWN_BY_ID 0x800
#endif
#ifndef HANGAR_OBJ_SMALL_SHADOW
#define HANGAR_OBJ_SMALL_SHADOW 0x1000
#endif

#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef LIGHT_AMBIENT
#define LIGHT_AMBIENT 0x0
#endif

/* The flags of MusyX's sndAddEmitter, spelled as in its header. */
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

#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif

/* The hangar's song group, its song, and the song of the launch. */
#ifndef SOUND_GROUP_HANGAR
#define SOUND_GROUP_HANGAR 3
#endif
#ifndef SONG_HANGAR1
#define SONG_HANGAR1 3 /* a name of song_names */
#endif
#ifndef SONG_HANGAR2
#define SONG_HANGAR2 4 /* a name of song_names; the launch */
#endif

#ifndef CRAFT_SOUND_VOLUME
#define CRAFT_SOUND_VOLUME 90
#endif
#ifndef CRAFT_SOUND_FLAGS
#define CRAFT_SOUND_FLAGS \
    (SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX)
#endif
#ifndef FONTS_FORMAT_CENTER
#define FONTS_FORMAT_CENTER 0x2
#endif

/* Text strings: the first of the craft's names, in the order of the craft; "press spacebar for craft
   description or Esc to cancel"; the screen's title. */
#ifndef TEXT_CRAFT_NAMES
#define TEXT_CRAFT_NAMES 24
#endif
#ifndef TEXT_PRESS_CRAFT_PC
#define TEXT_PRESS_CRAFT_PC 53
#endif
#ifndef TEXT_SELECT_CRAFT
#define TEXT_SELECT_CRAFT 56
#endif

#ifndef SCREEN_WIDTH
#define SCREEN_WIDTH 640
#endif

/* the x of a text as wide as the screen */
#ifndef SCREEN_LEFT
#define SCREEN_LEFT (-320)
#endif

/* an index into current_game.Volumes */
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif

/* what select_craft_RunHangarFrame returns besides a craft */
#ifndef HANGAR_RUNNING
#define HANGAR_RUNNING 0xffffff
#endif
#ifndef HANGAR_CANCELLED
#define HANGAR_CANCELLED 0xfffffe
#endif

/* heights in the hangar, where y grows downwards */
#ifndef HANGAR_HOVER_HEIGHT
#define HANGAR_HOVER_HEIGHT 26.0f
#endif
#ifndef HANGAR_SHADOW_Y
#define HANGAR_SHADOW_Y 29.35f
#endif

/* the pad button that leaves a menu */
#ifndef BUTTON_CANCEL
#define BUTTON_CANCEL 0x4000
#endif

/* Puts node at the head of view's node list. */
#ifndef HANGAR_LINK_NODE
#define HANGAR_LINK_NODE(view, node)           \
    do {                                       \
        (node)->next = (view).nodes;           \
        if ((view).nodes != NULL) {            \
            (node)->next->prev = (node);       \
        }                                      \
        (node)->prev = NULL;                   \
        (view).nodes = (node);                 \
    } while (0)
#endif

/* hangar_state */
#ifndef HANGAR_ARRIVE
#define HANGAR_ARRIVE 1
#endif
#ifndef HANGAR_MOVE
#define HANGAR_MOVE 2
#endif
#ifndef HANGAR_IDLE
#define HANGAR_IDLE 3
#endif
#ifndef HANGAR_VISIT_TIE
#define HANGAR_VISIT_TIE 4
#endif
#ifndef HANGAR_LIFT_OFF
#define HANGAR_LIFT_OFF 5
#endif
#ifndef HANGAR_TURN_OUT
#define HANGAR_TURN_OUT 6
#endif
#ifndef HANGAR_FLY_OUT
#define HANGAR_FLY_OUT 7
#endif
#ifndef HANGAR_DONE
#define HANGAR_DONE 8
#endif

/* the crafts' places: slots 1 to 8 index hangar_objs, positions 0 to 7 the camera's stops */
#ifndef HANGAR_NUM_POS
#define HANGAR_NUM_POS 8
#endif
#ifndef HANGAR_LAST_CIRCLE_POS
#define HANGAR_LAST_CIRCLE_POS 6
#endif
#ifndef HANGAR_TIE_POS
#define HANGAR_TIE_POS 7
#endif
#ifndef HANGAR_TIE_SLOT
#define HANGAR_TIE_SLOT 7
#endif

/* hangar_camroutes: 0 and 1 are the camera's circle, 2 and 3 a craft's way out by the level's side */
#ifndef HANGAR_ROUTE_EYE
#define HANGAR_ROUTE_EYE 0
#endif
#ifndef HANGAR_ROUTE_LOOK
#define HANGAR_ROUTE_LOOK 1
#endif
#ifndef HANGAR_ROUTE_EXIT
#define HANGAR_ROUTE_EXIT 2
#endif
#ifndef HANGAR_ROUTE_TIE_EYE
#define HANGAR_ROUTE_TIE_EYE 4
#endif
#ifndef HANGAR_ROUTE_TIE_LOOK
#define HANGAR_ROUTE_TIE_LOOK 5
#endif

/* buttons_GetPressed */
#ifndef BUTTONS_ACCEPT
#define BUTTONS_ACCEPT 0x9000
#endif
#ifndef BUTTONS_LEFT
#define BUTTONS_LEFT 0x800200
#endif
#ifndef BUTTONS_RIGHT
#define BUTTONS_RIGHT 0x400100
#endif
#ifndef BUTTONS_UP
#define BUTTONS_UP 0x200800
#endif
#ifndef BUTTONS_DOWN
#define BUTTONS_DOWN 0x100400
#endif

/* sounds, music and texts */
#ifndef FX_HANGAR_MOVE
#define FX_HANGAR_MOVE 0x17
#endif
#ifndef FX_HANGAR_ACCEPT
#define FX_HANGAR_ACCEPT 0x18
#endif
#ifndef FX_HANGAR_REFUSE
#define FX_HANGAR_REFUSE 0x19
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif

/* how far apart two values are */
#ifndef DISTANCE
#define DISTANCE(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))
#endif

/* the types of shadow: the index of an image in pl_crafts/shadows_TM and of its material in
   shadows_materials */
#ifndef SHADOW_TYPE_FALCON
#define SHADOW_TYPE_FALCON 5
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12 /* what the marks on the ground are created with */
#endif
#ifndef SHADOW_TYPES
#define SHADOW_TYPES 14
#endif

#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1
#endif
#ifndef HAL_MESH_DYNAMIC
#define HAL_MESH_DYNAMIC 0x20
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif

/* texture coordinates, 4.12 fixed point: the middle and the far edge of the image */
#ifndef HAL_UV_HALF
#define HAL_UV_HALF 0x800
#endif
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000
#endif

#ifndef SPEECH_BUTTONS
#define SPEECH_BUTTONS 0xf /* the buttons that ask for a craft's description */
#endif

#ifndef NUM_WEAPON_TEXTS
#define NUM_WEAPON_TEXTS 4
#endif

/* the secondary weapons */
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
#ifndef WEAPON_NONE
#define WEAPON_NONE 0xff
#endif

/* game_state.Options: the upgrades of three of them */
#ifndef OPTION_MISSILE_UPGRADE
#define OPTION_MISSILE_UPGRADE 0x800
#endif
#ifndef OPTION_TORPEDO_UPGRADE
#define OPTION_TORPEDO_UPGRADE 0x2000
#endif
#ifndef OPTION_BOMB_UPGRADE
#define OPTION_BOMB_UPGRADE 0x10000
#endif

/* the word put before the name of what was upgraded */
#ifndef TEXT_UPGRADE_WORD
#define TEXT_UPGRADE_WORD 75
#endif

/* hob_tnode.flags: which parts of the transform the node has */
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
#ifndef FX_AWING_ENGINE
#define FX_AWING_ENGINE 0xf
#endif
#ifndef FX_SPEEDER_ENGINE
#define FX_SPEEDER_ENGINE 0x13
#endif
#ifndef FX_VWING_ENGINE
#define FX_VWING_ENGINE 0x12
#endif
#ifndef FX_XWING_ENGINE
#define FX_XWING_ENGINE 0xe
#endif
#ifndef FX_YWING_ENGINE
#define FX_YWING_ENGINE 0x11
#endif
#ifndef FX_FALCON_ENGINE
#define FX_FALCON_ENGINE 0x2e
#endif
#ifndef FX_NABOO_ENGINE
#define FX_NABOO_ENGINE 0x6f
#endif

/* Copies name from its second character up to the first NUL, '#' or '*' into model_name_buf and
   returns that buffer: the model's name in an object's name such as "+xwing" or "-r2d2*1". name has
   to have a first character. The next call overwrites the buffer, and nothing checks its 32 bytes. */
char *__cdecl select_craft_GetModelName(char *name)
{
    int n;
    int i;

    n = 0;
    for (i = 1; name[i] != '\0' && name[i] != '#' && name[i] != '*'; i++) {
        model_name_buf[n] = name[i];
        n++;
    }
    model_name_buf[n] = '\0';
    return model_name_buf;
}

/* Sets up the hangar screen, for player's buttons and with craft in view: loads the speech, the level
   "frontend/hangar" and the models, places the hangar's objects with their routes, shadows, sounds and
   craft effects, starts the song and prints the texts. craft has to be one that hangar_slot_craft
   holds; craft_mask has a bit for each craft that may be launched, and is only kept here. level gives
   the planet outside, its size and side, whether the Falcon and the TIE interceptor can be chosen, and
   the secondary weapon's text; without a planet's name the planet, the last object, is left out of
   hangar_num_objs. */
void __cdecl select_craft_InitHangar(uchar player, uchar craft, uint craft_mask, uchar level)
{
    l3d_object *loc;
    l3d_spline *s;
    uint i;
    l3d_object *g;
    char name[128];
    uint master;
    char last_char;
    l3d_spline *route;

    if ((current_game.Cheats[0] & CHEAT_CAR) != 0) {
        hangar_slot_shadow_mat[HANGAR_SLOT_VWING] = 11;
        /* note: the size is never set back, so each visit with the cheat halves it again. */
        hangar_shadow_size[1].x /= 2.0f;
    }
    hangar_speech_cut = false;
    for (i = 0; i < HANGAR_NUM_SLOTS; i++) {
        hangar_speech_said[i] = false;
    }
    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    hangar_speech = NULL;
    hangar_player = player;
    hangar_craft_mask = craft_mask;
    aim = HANGAR_SLOT_NONE;
    hangar_active_slot = HANGAR_SLOT_NONE;
    /* note: without effect, aim is 0 already and the loop below finds the TIE's slot. */
    if (craft == CRAFT_TIE_INTER) {
        aim = HANGAR_SLOT_NONE;
    }
    for (i = 0; i < HANGAR_NUM_SLOTS; i++) {
        if (hangar_slot_craft[i + 1] == craft) {
            aim = (uchar)(i + 1);
            break;
        }
    }
    if (aim == HANGAR_SLOT_NONE) {
        _assert("aim", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 452);
    }
    for (i = 0; i < HANGAR_NUM_SLOTS; i++) {
        if (hangar_pos_slot[i] == aim) {
            hangar_cur_pos = (uchar)i;
            hangar_pos = (uchar)i;
            break;
        }
    }
    hangar_falcon_unlocked = (main_frontend_GetUnlockedCraftMask(level) & (1 << CRAFT_FALCON)) != 0;
    hangar_tie_unlocked = (main_frontend_GetUnlockedCraftMask(level) & (1 << CRAFT_TIE_INTER)) != 0;
    hangar_show_koelsch = true;
    game_frame_count = 0;
    hangar_clock = 0.0f;
    hangar_prompt_alpha = 1.0f;

    hangar_view.lights = NULL;
    hangar_view.front_layers = NULL;
    hangar_view.back_layers = NULL;
    hangar_view.width = game_boot_config.display.width; /* always 640 by 340 in the original */
    hangar_view.height = game_boot_config.display.height;
    hangar_view.center_x = hangar_view.width / 2;
    hangar_view.center_y = hangar_view.height / 2;
    hangar_view.fov = 45.0f;
    hangar_view.near_clip = 0.1171875f;
    hangar_view.far_clip = 93.75f;
    hal_mtx_SetIdentity(&hangar_view.matrix);
    hal_SetDitherMode(1);
    FUN_00573d40();
    hangar_layer_pool = layer_util_CreatePool(HANGAR_NUM_LAYERS);

    /* note: the lights are set up, but hangar_view.lights stays NULL. */
    for (i = 0; i < HANGAR_NUM_LIGHTS; i++) {
        hangar_lights[i].prev = i > 0 ? &hangar_lights[i - 1] : NULL;
        hangar_lights[i].next = i < HANGAR_NUM_LIGHTS - 1 ? &hangar_lights[i + 1] : NULL;
        hangar_lights[i].type = LIGHT_AMBIENT;
        hangar_lights[i].pos.x = 0.0f;
        hangar_lights[i].pos.y = 0.0f;
        hangar_lights[i].pos.z = 0.0f;
        hangar_lights[i].dir.x = 0.0f;
        hangar_lights[i].dir.y = 0.0f;
        hangar_lights[i].dir.z = 0.0f;
        hangar_lights[i].color[0] = 0.0f;
        hangar_lights[i].color[1] = 0.0f;
        hangar_lights[i].color[2] = 0.0f;
        hangar_lights[i].radius = 0.0f;
        hangar_lights[i].angle = 0.0f;
    }
    hangar_lights[0].type = LIGHT_AMBIENT;
    hangar_lights[0].color[0] = 3.9f;
    hangar_lights[0].color[1] = 3.5f;
    hangar_lights[0].color[2] = 3.1f;

    hangar_level = l3d_LoadDatFile("frontend/hangar");
    if (hangar_level == NULL) {
        _assert("hangar_level != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 529);
    }
    object_count = 0;
    hangar_objs = gsys_malloc(HANGAR_OBJS_ROOM * sizeof(hangar_obj), 0);
    if (hangar_objs == NULL) {
        _assert("hangar_objs", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 534);
    }
    hangar_num_objs = HANGAR_MAX_OBJ;

    select_craft_AddObject(&hangar_pc_id, "+hangar_pc",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_ALWAYS_DRAWN);
    select_craft_AddObject(&hangar_dummy_id, "+snowspeeder",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_xwing_id, "+xwing",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_dummy_id, "+awing",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_dummy_id, "+ywing",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_dummy_id, "+vwing",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_dummy_id, "+falcon", HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | 0x20);
    select_craft_AddObject(&hangar_tie_inter_id, "+tie_inter", HANGAR_OBJ_CRAFT | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_koelsch_id, "+koelsch",
                           HANGAR_OBJ_CRAFT | HANGAR_OBJ_CRAFT_FX | HANGAR_OBJ_SWAYS | 0x20);
    select_craft_AddObject(&hangar_dummy_id, "-r2d2*1", HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_LARGE_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-r2d2*2", HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_LARGE_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*1",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*2",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*3",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*4",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*5",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*6",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-gt_rprun*7",
                           HANGAR_OBJ_SHADOW_FIGURE | HANGAR_OBJ_SMALL_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-platform#1", HANGAR_OBJ_STATIC | HANGAR_OBJ_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-platform#2", HANGAR_OBJ_STATIC | HANGAR_OBJ_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-platform#3", HANGAR_OBJ_STATIC | HANGAR_OBJ_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-platform#4", HANGAR_OBJ_STATIC | HANGAR_OBJ_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-platform#6", HANGAR_OBJ_STATIC | HANGAR_OBJ_SHADOW);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#1", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#2", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#3", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#4", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#5", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-redbox#6", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-container#1", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-container#2", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-container#3", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_dummy_id, "-container#4", HANGAR_OBJ_STATIC);
    select_craft_AddObject(&hangar_roof_id, "-roof", 0);
    select_craft_AddObject(&hangar_dummy_id, "-floor_fl",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-floor_fr",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-floor_bl",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-floor_br",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-ceiling",
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-int_ceiling", HANGAR_OBJ_STATIC | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-int_front", HANGAR_OBJ_STATIC | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-int_west", HANGAR_OBJ_STATIC | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-int_east", HANGAR_OBJ_STATIC | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_dummy_id, "-int_south", HANGAR_OBJ_STATIC | HANGAR_OBJ_TEST_EDGES);
    select_craft_AddObject(&hangar_transport1_id, "-transport*1", HANGAR_OBJ_DRAWN_BY_ID | 0x20);
    select_craft_AddObject(&hangar_transport2_id, "-transport*2", HANGAR_OBJ_DRAWN_BY_ID | 0x20);
    select_craft_AddObject(&hangar_stars_id, "-stars", HANGAR_OBJ_STATIC | HANGAR_OBJ_BACKGROUND | 0x20);
    select_craft_AddObject(&hangar_planet_id, hangar_level_names[level],
                           HANGAR_OBJ_STATIC | HANGAR_OBJ_DRAWN_BY_ID | 0x20);
    if (object_count != HANGAR_MAX_OBJ) {
        _assert("object_count == HANGAR_MAX_OBJ",
                "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 595);
    }

    tex_anim_Init(16);
    craft_fx_LoadReflectionMap("frontend/ref_TM");
    select_craft_LoadShadows();
    object_Init();
    object_LoadHMTAndHOB("frontend/hangar/hangar", NULL, 0, 0);
    object_LoadHMTAndHOB("pl_crafts/snowspeeder", NULL, 0, 0);
    object_LoadHMTAndHOB("pl_crafts/falcon", NULL, 0, 0);
    object_LoadHMTAndHOB((current_game.Cheats[0] & CHEAT_CAR) != 0 ? "pl_crafts/rmobil" : "pl_crafts/vwing",
                         NULL, 0, 0);
    object_LoadHMTAndHOB("pl_crafts/xwing", NULL, 0, 0);
    object_LoadHMTAndHOB("pl_crafts/ywing", NULL, 0, 0);
    object_LoadHMTAndHOB("imp_stuff/tieinter", NULL, 0, 0);
    if (hangar_show_koelsch) {
        object_LoadHMTAndHOB("koelsch", NULL, 0, 0);
    }
    object_LoadHMTAndHOB("pl_crafts/awing", NULL, 0, 0);
    if (strlen(hangar_level_names[level]) != 0) {
        sprintf(name, "frontend/%s/%s", hangar_level_names[level] + 1, hangar_level_names[level] + 1);
        object_LoadHMTAndHOB(name, NULL, 0, 0);
    } else {
        hangar_num_objs--;
    }
    object_LoadHMTAndHOB("reb_stuff/r_pilot", NULL, 0, 0);
    hangar_pilot_anim = tex_anim_Load("rp_run", "reb_stuff/r_pilot_anm");
    tex_anim_Start(hangar_pilot_anim, 12.0f, 0);

    master = 0;
    for (i = 0; i < hangar_num_objs; i++) {
        last_char = hangar_objs[i].Name[strlen(hangar_objs[i].Name) - 1];
        if (last_char >= '2' && last_char <= '9') {
            hangar_objs[i].IsCopy = 1;
            hangar_objs[i].MasterId = (uchar)master;
        } else if (last_char == '1') {
            master = i;
        }
        hangar_objs[i].Inst = object_CreateInstance(
            i == hangar_koelsch_id && !hangar_show_koelsch ? "xwing" : select_craft_GetModelName(hangar_objs[i].Name));
        if (hangar_objs[i].Inst == NULL) {
            _assert("hangar_objs[i].Inst != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 654);
        }
        hangar_objs[i].Inst->lod_dists = &hangar_lod_dist;

        hangar_objs[i].LevelNode =
            l3d_FindInDat(hangar_level, i == hangar_planet_id ? "planet" : hangar_objs[i].Name + 1);
        g = hangar_objs[i].LevelNode;
        if (g == NULL) {
            _assert("g != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 661);
        }
        hangar_objs[i].Pos = g->position;
        hangar_objs[i].Rot = g->rotation;
        hangar_objs[i].Scale = g->scaling.x;
        hangar_objs[i].Vel.x = 0.0f;
        hangar_objs[i].Vel.y = 0.0f;
        hangar_objs[i].Vel.z = 0.0f;
        if (i == hangar_planet_id) {
            hangar_objs[i].Pos.x = (float)(hangar_level_side[level] != 0 ? 18 : -18);
            hangar_objs[i].Pos.y = 22.0f;
            hangar_objs[i].Pos.z = 55.0f;
            hangar_objs[i].Scale = hangar_level_planet_scale[level];
        }
        hangar_objs[i].MovesBack = 0;

        sprintf(name, "%s_route", hangar_objs[i].Name + 1);
        route = l3d_FindSplineInDat(hangar_level, &hangar_objs[i].Route, name);
        if (route != NULL) {
            if ((current_game.Cheats[0] & CHEAT_CAR) != 0 && i == HANGAR_SLOT_VWING) {
                route->Pos.y += 0.9f;
            }
            g->position = route->Pos;
            math_utility_PlaceOnSplineUpright(&hangar_objs[i].Route, &g->position, &hangar_objs[i].Pos,
                                              &hangar_objs[i].Rot, 0.0f);
        }
        /* The hangar's routes have two floats here, the RouteTime at which the route ends and how far the
           object banks in its turns, where a mission's have a counter and what to add to it. */
        hangar_objs[i].RouteDuration = route != NULL ? *(float *)&route->EndReached_ModCount : 0.0f;
        hangar_objs[i].RouteBank = route != NULL ? *(float *)&route->EndReached_ModAmount : 1.0f;
        hangar_objs[i].RouteTime = 0.0f;

        if ((hangar_objs[i].Flags & HANGAR_OBJ_BACKGROUND) != 0) {
            object_SetMeshFormat(hangar_objs[i].Inst, NULL, HAL_MESH_NO_DEPTH_TEST, 0);
        }
        if ((hangar_objs[i].Flags & HANGAR_OBJ_STATIC) != 0) {
            hal_mtx_SetScale(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Scale, hangar_objs[i].Scale,
                             hangar_objs[i].Scale);
            hal_mtx_RotateX(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.x);
            hal_mtx_RotateY(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.y);
            hal_mtx_RotateZ(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.z);
            hal_mtx_Translate(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Pos.x, hangar_objs[i].Pos.y,
                              hangar_objs[i].Pos.z);
        }
        if ((hangar_objs[i].Flags & (HANGAR_OBJ_SHADOW | HANGAR_OBJ_SHADOW_FIGURE)) != 0) {
            select_craft_InitShadow(&hangar_objs[i].Shadow,
                                    shadows_materials[(hangar_objs[i].Flags & HANGAR_OBJ_SHADOW_FIGURE) != 0 ? 10 : 11],
                                    hangar_shadow_color);
        }
    }
    object_SetMeshFormat(hangar_objs[hangar_transport1_id].Inst, NULL,
                         HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);
    object_SetMeshFormat(hangar_objs[hangar_transport2_id].Inst, NULL,
                         HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);
    if (hangar_num_objs == HANGAR_MAX_OBJ) {
        object_SetMeshFormat(hangar_objs[hangar_planet_id].Inst, NULL,
                             HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);
    }

    for (i = 0; i < HANGAR_NUM_CAMROUTES; i++) {
        sprintf(name, "camroute_%ld", i);
        s = l3d_FindSplineInDat(hangar_level, &hangar_camroutes[i].Route, name);
        if (s == NULL) {
            _assert("s", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 722);
        }
        hangar_camroutes[i].Pos = &s->Pos;
        math_utility_PlaceOnSplineStart(&hangar_camroutes[i].Route, hangar_camroutes[i].Pos,
                                        &hangar_camroutes[i].Start);
        hangar_camroutes[i].EndReached_ModCount = s->EndReached_ModCount;
        hangar_camroutes[i].EndReached_ModAmount = s->EndReached_ModAmount;
    }
    for (i = 0; i < HANGAR_NUM_CAMWATCHES; i++) {
        if (i < HANGAR_NUM_CAMSTARTS) {
            sprintf(name, "camstart_%ld", i);
            loc = l3d_FindInDat(hangar_level, name);
            if (loc == NULL) {
                _assert("loc", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 738);
            }
            hangar_camstart[i] = loc->position;
        }
        if (i < HANGAR_NUM_CAMWATCHES) {
            sprintf(name, "camwatch_%ld", i);
            loc = l3d_FindInDat(hangar_level, name);
            if (loc == NULL) {
                _assert("loc", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 745);
            }
            hangar_camwatch[i] = loc->position;
        }
    }

    audio_PushGroup(SOUND_GROUP_HANGAR);
    audio_LoadSong(game_thread_id, SONG_HANGAR1);
    audio_LoadSong(game_thread_id, SONG_HANGAR2);
    hangar_seq = sndSeqPlay(SOUND_GROUP_HANGAR, SONG_HANGAR1, audio_GetSongData(SONG_HANGAR1), NULL);
    sndVolume(122, 250, SND_FX_VOLGROUPS);
    sndVolume(122, 6500, SND_MUSIC_VOLGROUPS);
    hangar_fx_voice = sndFXStart(21, 80, SND_PAN_CENTER);
    for (i = 1; i <= HANGAR_NUM_SLOTS; i++) {
        switch (hangar_slot_craft[i]) {
        case CRAFT_AWING:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_AWING_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_SPEEDER:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_SPEEDER_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_VWING:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_VWING_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_XWING:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_XWING_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_YWING:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_YWING_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_FALCON:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_FALCON_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_NABOO:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, FX_NABOO_ENGINE, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        case CRAFT_TIE_INTER:
            sndAddEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x, &hangar_objs[i].Vel.x, 10.0f, 0.7f,
                          CRAFT_SOUND_FLAGS, 7, CRAFT_SOUND_VOLUME, 0);
            hangar_objs[i].Volume = CRAFT_SOUND_VOLUME;
            break;
        default:
            hangar_objs[i].Sound.flags = 0;
            break;
        }
        hangar_objs[i].PitchBend = 256;
    }
    hangar_listener_added = false;
    hangar_state = HANGAR_INIT;
    select_craft_UpdateHangar(level);

    for (i = 1; i <= HANGAR_NUM_SLOTS; i++) {
        if ((hangar_objs[i].Flags & HANGAR_OBJ_CRAFT_FX) != 0) {
            hangar_objs[i].CraftFX = craft_fx_Create(hangar_objs[i].Inst);
        }
        select_craft_InitShadow(&hangar_objs[i].Shadow, shadows_materials[hangar_slot_shadow_mat[i]],
                                hangar_shadow_color);
        hangar_shadow_y[i - 1] = 0.0f;
    }

    fonts_LoadFX(false);
    fonts_LoadFont(hangar_layer_pool, 0, 3, 128);
    fonts_LoadFont(hangar_layer_pool, 2, 3, 128);
    fonts_AddLayersToPool(0, 10);
    fonts_AddLayersToPool(2, 10);
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
    fonts_SetLayerColor(0, 0, hangar_title_color);
    fonts_SetLayerColor(0, 1, hangar_text_color);
    fonts_SetLayerColor(0, 2, hangar_text_color);
    fonts_Print(0, TextResource_GetText(TEXT_SELECT_CRAFT), 0, SCREEN_LEFT, -163);
    hangar_name_fade =
        fonts_CreateFade(0, TextResource_GetText(hangar_slot_craft[aim] + TEXT_CRAFT_NAMES), 16, 1, SCREEN_LEFT, 117);
    fonts_SetLayerColor(2, 0, hangar_text_color);
    fonts_Print(2, TextResource_GetText(TEXT_PRESS_CRAFT_PC), 0, SCREEN_LEFT, -130);
    select_craft_CreateWeaponText(level, hangar_slot_craft[aim]);
}

/* Registers a hangar object: gives it the next index, which goes into *id, and stores its name, which
   is kept by address, and its flags. hangar_objs has room for HANGAR_OBJS_ROOM of them; nothing
   checks that here. */
void __cdecl select_craft_AddObject(ushort *id, char *name, ushort flags)
{
    *id = object_count;
    hangar_objs[object_count].Name = name;
    hangar_objs[object_count].Flags = flags;
    object_count++;
}

/* Runs one frame of the hangar screen: input, text fades, the speech queue, the hangar's own
   update, and two views drawn one over the other, the first with the shadows and the background.
   Cancelling starts a fade-out. Returns HANGAR_RUNNING until a fade-out is over, and then
   hangar_result: HANGAR_CANCELLED or the chosen craft. */
int __cdecl select_craft_RunHangarFrame(uchar level)
{
    int i;

    hangar_dt = main_frontend_GetFrameTime();
    gsys_ReadInput();
    buttons_Poll();
    hangar_clock += hangar_dt * 30.0f;
    FUN_00573d40();
    hal_BeginFrame();

    fonts_UpdateFade(hangar_name_fade, hangar_text_opacity, hangar_dt);
    fonts_SetLayerAlpha(0, 0, (uchar)(int)(hangar_text_opacity * 255.0f));
    fonts_SetLayerAlpha(2, 0, (uchar)(int)(hangar_prompt_alpha * hangar_text_opacity * 255.0f));

    if (hangar_speech != NULL && queue_Update(hangar_speech, hangar_dt) == true) {
        hangar_speech = NULL;
        if (hangar_pos_slot[hangar_pos] != hangar_speech_slot) {
            hangar_speech_delay = hangar_speech_cut ? 5.0f : 3.0f;
            hangar_speech_cut = false;
        }
    }

    tex_anim_Update(hangar_dt);
    select_craft_UpdateWeaponText(level, hangar_pos_craft[hangar_pos], hangar_dt);
    select_craft_UpdateHangar(level);

    /* the first view: shadows, transports, the planet and the background objects */
    hangar_view.nodes = NULL;
    hangar_view.front_layers = NULL;
    select_craft_UpdateShadows();
    select_craft_DrawObject(hangar_transport1_id);
    select_craft_DrawObject(hangar_transport2_id);
    if (hangar_num_objs == HANGAR_MAX_OBJ) {
        select_craft_DrawObject(hangar_planet_id);
    }
    hal_EnableClear(true);
    hal_EnableColorClear(false);
    hal_EnableDepthClear(true);
    for (i = 0; i < hangar_num_objs; i++) {
        if ((hangar_objs[i].Flags & HANGAR_OBJ_DRAWN_BY_ID) == 0 &&
            (hangar_objs[i].Flags & HANGAR_OBJ_BACKGROUND) != 0) {
            select_craft_DrawObject((ushort)i);
        }
    }
    hal_DrawView(&hangar_view);
    hal_FlushLists();

    /* the second view, over it: all other objects, then the layers, which are the texts and a fade that runs */
    hal_EnableClear(false);
    hangar_view.nodes = NULL;
    hangar_view.front_layers = layer_util_LinkVisibleLayers(hangar_layer_pool);
    select_craft_UpdateObjects();
    for (i = 0; i < hangar_num_objs; i++) {
        if ((hangar_objs[i].Flags & HANGAR_OBJ_DRAWN_BY_ID) == 0 &&
            (hangar_objs[i].Flags & HANGAR_OBJ_STATIC) != 0 &&
            (hangar_objs[i].Flags & HANGAR_OBJ_BACKGROUND) == 0) {
            select_craft_DrawObject((ushort)i);
        }
    }
    hal_DrawView(&hangar_view);
    hal_EndFrame();
    hal_RenderFrame();

    if ((buttons_GetPressed(hangar_player) & BUTTON_CANCEL) != 0 && !backdrop_IsFading()) {
        sndVolume(0, 400, SND_MUSIC_VOLGROUPS);
        sndVolume(0, 400, SND_FX_VOLGROUPS);
        hangar_result = HANGAR_CANCELLED;
        if (hangar_speech != NULL) {
            queue_Stop(hangar_speech);
        }
        backdrop_StartFade(hangar_layer_pool, &hangar_view, 24.0f);
    }
    if (backdrop_UpdateFade(hangar_layer_pool, &hangar_view, hangar_dt)) {
        return hangar_result;
    }
    return HANGAR_RUNNING;
}

/* Links the instance of hangar object id into the hangar view's node list if its box can be seen or
   its flags ask for no test, and records in InRenderList whether it did. */
void __cdecl select_craft_DrawObject(ushort id)
{
    if ((hangar_objs[id].Flags & HANGAR_OBJ_ALWAYS_DRAWN) != 0 ||
        math_utility_IsBoxVisible(&hangar_view, &hangar_objs[id].Inst->parts[0].matrix,
                                  &hangar_objs[id].Inst->obj->bound_min,
                                  &hangar_objs[id].Inst->obj->bound_max,
                                  (hangar_objs[id].Flags & HANGAR_OBJ_TEST_EDGES) ==
                                      HANGAR_OBJ_TEST_EDGES,
                                  hangar_objs[id].Name)) {
        HANGAR_LINK_NODE(hangar_view, &hangar_objs[id].Inst->parts[0]);
        hangar_objs[id].InRenderList = 1;
    } else {
        hangar_objs[id].InRenderList = 0;
    }
}

/* Ends the hangar screen: silences all sound and waits until the sound system is idle, waits for
   the renderer, removes the fade's backdrop and frees the speech package. The hangar's objects are
   not freed here. */
void __cdecl select_craft_ExitHangar(void)
{
    int i;

    sndSilence();
    while (!sndIsIdle()) {
    }
    hal_WaitIdle();
    backdrop_EndFade(hangar_layer_pool, &hangar_view);
    for (i = 1; i <= HANGAR_NUM_SLOTS; i++) {
        /* note: the loop over the eight craft has no body */
    }
    SpeechFreePackage();
}

/* Places the shadows of the hangar on its floor and links those that can be seen into the hangar
   view's node list: first those of the eight craft, whose alpha follows the craft's height, without
   the TIE interceptor's and the Koelsch craft's while hangar_tie_unlocked or hangar_show_koelsch is
   off, then those of the other objects that have one. */
void __cdecl select_craft_UpdateShadows(void)
{
    uchar i;
    uchar slot;
    hal_node *shadow;
    hal_vec3 pos;
    float scale_x;
    float scale_z;
    float depth;

    for (i = 0; i < HANGAR_NUM_SLOTS; i++) {
        slot = hangar_shadow_slot[i];
        shadow = &hangar_objs[slot].Shadow.Node;
        pos = hangar_objs[slot].Pos;
        if (hangar_shadow_y[i] != pos.y) {
            select_craft_SetShadowAlpha(&hangar_objs[slot].Shadow.Group,
                                        (int)((pos.y - HANGAR_HOVER_HEIGHT) /
                                                  (HANGAR_SHADOW_Y - HANGAR_HOVER_HEIGHT) * 128.0f +
                                              130.0f));
            hangar_shadow_y[i] = pos.y;
        }
        scale_x = hangar_shadow_size[i].x;
        scale_z = hangar_shadow_size[i].z;
        pos.y = HANGAR_SHADOW_Y;
        hal_mtx_SetScale(&shadow->matrix, scale_x, 1.0f, scale_z);
        hal_mtx_RotateZ(&shadow->matrix, -hangar_objs[slot].Rot.z);
        hal_mtx_RotateY(&shadow->matrix, hangar_objs[slot].Rot.y + 180.0f);
        hal_mtx_Translate(&shadow->matrix, pos.x, pos.y, pos.z);
        if (hal_IsSphereVisible(&hangar_view, NULL, &pos, scale_x > scale_z ? scale_x : scale_z,
                                &depth)) {
            if (hangar_slot_craft[slot] == CRAFT_TIE_INTER && !hangar_tie_unlocked) {
                continue;
            }
            if (hangar_slot_craft[slot] == CRAFT_NABOO && !hangar_show_koelsch) {
                continue;
            }
            HANGAR_LINK_NODE(hangar_view, shadow);
        }
    }

    for (i = 0; i < hangar_num_objs; i++) {
        if ((hangar_objs[i].Flags & (HANGAR_OBJ_SHADOW | HANGAR_OBJ_SHADOW_FIGURE)) != 0) {
            pos = hangar_objs[i].Pos;
            scale_x = (float)fabs(hangar_objs[i].Inst->obj->bound_max.x -
                                  hangar_objs[i].Inst->obj->bound_min.x);
            scale_z = (float)fabs(hangar_objs[i].Inst->obj->bound_max.z -
                                  hangar_objs[i].Inst->obj->bound_min.z);
            shadow = &hangar_objs[i].Shadow.Node;
            if ((hangar_objs[i].Flags & HANGAR_OBJ_LARGE_SHADOW) != 0) {
                scale_x *= 2.5f;
                scale_z *= 2.5f;
            }
            if ((hangar_objs[i].Flags & HANGAR_OBJ_SMALL_SHADOW) != 0) {
                scale_x *= 0.35f;
                scale_z *= 0.35f;
            }
            hal_mtx_SetScale(&shadow->matrix, scale_x, 1.0f, scale_z);
            hal_mtx_RotateX(&shadow->matrix, hangar_objs[i].Rot.x);
            hal_mtx_RotateY(&shadow->matrix, hangar_objs[i].Rot.y);
            hal_mtx_RotateZ(&shadow->matrix, hangar_objs[i].Rot.z);
            hal_mtx_Translate(&shadow->matrix, pos.x, HANGAR_SHADOW_Y, pos.z);
            /* note: the box of the object itself, though the matrix already scales by its size */
            if (math_utility_IsBoxVisible(&hangar_view, &shadow->matrix,
                                          &hangar_objs[i].Inst->obj->bound_min,
                                          &hangar_objs[i].Inst->obj->bound_max, false, NULL)) {
                HANGAR_LINK_NODE(hangar_view, shadow);
            }
        }
    }
}

/* Moves the hangar on by hangar_dt: reads the player's buttons and runs the state in hangar_state (the
   camera's way in, its circle from craft to craft, the side trip to the TIE interceptor, the chosen
   craft's launch), then works out the camera's matrix, moves the sound listener with it and switches the
   mesh format of the craft the camera rests at. level picks the route on which the chosen craft leaves.
   When the launch ends, or an accept button cuts it short, hangar_result gets the craft and a fade
   starts, unless one is running, as after the player cancelled; this function does not wait for the
   fade. */
void __cdecl select_craft_UpdateHangar(uchar level)
{
    float dist = 0.0f;
    float delta = 0.0f;
    float step = 0.0f;
    hal_vec3 route_rot;
    hal_vec3 route_pos;
    float target_speed;
    float t;
    float old_yaw;
    float turn;
    bool first_frame;
    bool going_back;
    ushort i;
    hal_vec3 look;
    hal_vec3 dir;
    hal_matrix unturn;
    hal_matrix cam;
    hal_node *wing;
    float eye_dist;
    float look_dist;
    ushort moving;
    ushort resting;

    route_rot.x = 0.0f;
    route_rot.y = 0.0f;
    route_rot.z = 0.0f;

    if (hangar_state == HANGAR_MOVE) {
        if (DISTANCE(hangar_pos_eye_t[hangar_pos], hangar_eye_t) < 0.0002f
            && DISTANCE(hangar_pos_look_t[hangar_pos], hangar_look_t) < 0.0002f) {
            hangar_state = HANGAR_IDLE;
            hangar_cur_pos = hangar_pos;
            aim = hangar_pos_slot[hangar_cur_pos];
            hangar_craft_height = hangar_objs[aim].LevelNode->position.y;
        }

        /* the circle is closed: the way across its start is taken where it is shorter */
        delta = hangar_pos_eye_t[hangar_pos] - hangar_eye_t;
        dist = DISTANCE(hangar_eye_t, hangar_pos_eye_t[hangar_pos]);
        if (dist > 0.5f) {
            delta = -delta;
            dist = 1.0f - dist;
        }
        target_speed = dist + 0.005f;
        if (target_speed > 0.13f) {
            target_speed = 0.13f;
        }
        target_speed *= delta < 0.0f ? -1.0f : 1.0f;
        /* the original changes the speed by a whole step in each frame, however short that is; so below */
        step = DISTANCE(target_speed, hangar_eye_speed) > 0.004f
                   ? 0.004f * frame_time_Frames(hangar_dt)
                   : DISTANCE(target_speed, hangar_eye_speed) * frame_time_Share(0.5f, hangar_dt);
        if (hangar_eye_speed < target_speed) {
            hangar_eye_speed += step;
        }
        if (hangar_eye_speed > target_speed) {
            hangar_eye_speed -= step;
        }
        if (DISTANCE(hangar_pos_eye_t[hangar_pos], hangar_eye_t) < 0.0002f) {
            hangar_eye_speed = 0.0f;
        }

        delta = hangar_pos_look_t[hangar_pos] - hangar_look_t;
        dist = DISTANCE(hangar_look_t, hangar_pos_look_t[hangar_pos]);
        if (dist > 0.5f) {
            delta = -delta;
            dist = 1.0f - dist;
        }
        target_speed = dist + 0.005f;
        if (target_speed > 0.17f) {
            target_speed = 0.17f;
        }
        target_speed *= delta < 0.0f ? -1.0f : 1.0f;
        step = DISTANCE(target_speed, hangar_look_speed) > 0.007f
                   ? 0.007f * frame_time_Frames(hangar_dt)
                   : DISTANCE(target_speed, hangar_look_speed) * frame_time_Share(0.5f, hangar_dt);
        if (hangar_look_speed < target_speed) {
            hangar_look_speed += step;
        }
        if (hangar_look_speed > target_speed) {
            hangar_look_speed -= step;
        }
        if (DISTANCE(hangar_pos_look_t[hangar_pos], hangar_look_t) < 0.0002f) {
            hangar_look_speed = 0.0f;
        }
    }

    select_craft_UpdateSpeech();

    first_frame = false;
    switch (hangar_state) {
    case HANGAR_INIT:
        hangar_eye_t = 0.0f;
        hangar_state = HANGAR_ARRIVE;
        first_frame = true;
        hangar_fx_speed = 3.0f;
        hangar_craft_height = hangar_objs[aim].LevelNode->position.y;
        hangar_launch_requested = false;
        hangar_sway = 0.5f;
        hangar_speech_delay = 0.0f;
        hangar_speech_slot = 0;
        hangar_text_opacity = 0.0f;
        hangar_eye_route = HANGAR_ROUTE_EYE;
        hangar_look_route = HANGAR_ROUTE_LOOK;
        /* fall through */

    case HANGAR_ARRIVE:
        /* until the camera has arrived, hangar_eye_t is the time of the way in, not of the circle */
        hangar_eye_t += hangar_dt / 3.0f;
        for (i = 0; i < HANGAR_NUM_POS; i++) {
            if (hangar_pos_slot[i] == aim) {
                break;
            }
        }
        if (hangar_eye_t >= 1.0f) {
            hangar_pos = (uchar)i;
            hangar_cur_pos = hangar_pos;
            hangar_eye_t = hangar_pos_eye_t[i];
            hangar_look_t = hangar_pos_look_t[i];
            hangar_text_opacity = 1.0f;
            hangar_state = HANGAR_IDLE;
        } else {
            hangar_text_opacity = math_utility_EaseInOut(hangar_eye_t);
            hal_GetSplinePoint(&hangar_camroutes[hangar_look_route].Route, &hangar_look, hangar_pos_look_t[i]);
            hangar_look.x += hangar_camroutes[hangar_look_route].Pos->x;
            hangar_look.y += hangar_camroutes[hangar_look_route].Pos->y;
            hangar_look.z += hangar_camroutes[hangar_look_route].Pos->z;
            hal_GetSplinePoint(&hangar_camroutes[hangar_eye_route].Route, &hangar_eye, hangar_pos_eye_t[i]);
            hangar_eye.x += hangar_camroutes[hangar_eye_route].Pos->x;
            hangar_eye.y += hangar_camroutes[hangar_eye_route].Pos->y;
            hangar_eye.z += hangar_camroutes[hangar_eye_route].Pos->z;
            if (hangar_state != HANGAR_IDLE) {
                math_utility_LerpVec(&hangar_eye, &hangar_camstart[aim - 1], &hangar_eye,
                                     math_utility_EaseInOut(hangar_eye_t));
            }
        }
        break;

    case HANGAR_MOVE:
        hangar_eye_t += hangar_eye_speed * hangar_dt;
        hangar_look_t += hangar_look_speed * hangar_dt;
        if (hangar_eye_t < 0.0f) {
            hangar_eye_t += 1.0f;
        }
        if (hangar_eye_t >= 1.0f) {
            hangar_eye_t -= 1.0f;
        }
        if (hangar_look_t < 0.0f) {
            hangar_look_t += 1.0f;
        }
        if (hangar_look_t >= 1.0f) {
            hangar_look_t -= 1.0f;
        }
        hal_GetSplinePoint(&hangar_camroutes[hangar_look_route].Route, &hangar_look, hangar_look_t);
        hangar_look.x += hangar_camroutes[hangar_look_route].Pos->x;
        hangar_look.y += hangar_camroutes[hangar_look_route].Pos->y;
        hangar_look.z += hangar_camroutes[hangar_look_route].Pos->z;
        hal_GetSplinePoint(&hangar_camroutes[hangar_eye_route].Route, &hangar_eye, hangar_eye_t);
        hangar_eye.x += hangar_camroutes[hangar_eye_route].Pos->x;
        hangar_eye.y += hangar_camroutes[hangar_eye_route].Pos->y;
        hangar_eye.z += hangar_camroutes[hangar_eye_route].Pos->z;
        /* fall through */

    case HANGAR_IDLE:
        hangar_prompt_alpha += hangar_dt * (hangar_slot_craft[aim] == CRAFT_NABOO ? -1.0f : 1.0f);
        if (hangar_prompt_alpha > 1.0f) {
            hangar_prompt_alpha = 1.0f;
        }
        if (hangar_prompt_alpha < 0.0f) {
            hangar_prompt_alpha = 0.0f;
        }

        if (hangar_state == HANGAR_IDLE && hangar_launch_requested) {
            goto launch;
        }
        if (!hangar_launch_requested && (buttons_GetPressed(hangar_player) & BUTTONS_ACCEPT) != 0) {
            if ((hangar_craft_mask & (1u << hangar_pos_craft[hangar_pos])) == 0) {
                sndFXStart(FX_HANGAR_REFUSE, 95, SND_PAN_CENTER);
            } else if (hangar_state == HANGAR_IDLE) {
                sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
launch:
                select_craft_StartCameraMove(&hangar_eye, &hangar_look);
                hangar_launch_t = 0.0f;
                object_SetMeshFormat(hangar_objs[hangar_xwing_id].Inst, NULL, 0x10000000, 0x20000000);
                hangar_state = HANGAR_LIFT_OFF;
                if (hangar_speech != NULL) {
                    queue_Stop(hangar_speech);
                }
                hangar_crossfade.seqId = hangar_seq;
                hangar_crossfade.arrfile = audio_GetSongData(SONG_HANGAR2);
                sndSeqCrossFade(&hangar_crossfade, &hangar_launch_seq);
                if (current_game.Volumes[0] > 110) {
                    sndFXKeyOff(hangar_fx_voice);
                }
                for (i = 1; i <= HANGAR_NUM_SLOTS; i++) {
                    if (hangar_objs[i].Sound.flags != 0 && i != aim) {
                        sndRemoveEmitter(&hangar_objs[i].Sound);
                    }
                }
            } else {
                /* the camera is still moving: the launch waits until it rests */
                sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                hangar_launch_requested = true;
            }
        }
        if (hangar_launch_requested) {
            break;
        }

        /* note: after a launch that did not have to wait the direction buttons are still read, and left or
           right pressed in the same frame sets hangar_state back to HANGAR_MOVE, up at the Falcon to
           HANGAR_VISIT_TIE; at the TIE interceptor, whose launch comes here too, left makes hangar_pos 8,
           past the end of its tables */
        if ((buttons_GetPressed(hangar_player) & BUTTONS_LEFT) != 0) {
            do {
                hangar_pos = hangar_pos == HANGAR_LAST_CIRCLE_POS ? 0 : hangar_pos + 1;
            } while ((hangar_pos_craft[hangar_pos] == CRAFT_FALCON && !hangar_falcon_unlocked)
                     || (hangar_pos_craft[hangar_pos] == CRAFT_NABOO && !hangar_show_koelsch));
        } else if ((buttons_GetPressed(hangar_player) & BUTTONS_RIGHT) != 0) {
            do {
                hangar_pos = hangar_pos == 0 ? HANGAR_LAST_CIRCLE_POS : hangar_pos - 1;
            } while ((hangar_pos_craft[hangar_pos] == CRAFT_FALCON && !hangar_falcon_unlocked)
                     || (hangar_pos_craft[hangar_pos] == CRAFT_NABOO && !hangar_show_koelsch));
        } else {
            if ((buttons_GetPressed(hangar_player) & BUTTONS_UP) != 0
                && hangar_pos_craft[hangar_cur_pos] == CRAFT_FALCON && hangar_tie_unlocked) {
                hangar_saved_eye = hangar_eye;
                hangar_saved_look = hangar_look;
                hangar_saved_pos = hangar_cur_pos;
                hal_GetSplinePoint(&hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Route, &hangar_tie_eye, 0.0f);
                hangar_tie_eye.x += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->x;
                hangar_tie_eye.y += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->y;
                hangar_tie_eye.z += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->z;
                hal_GetSplinePoint(&hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Route, &hangar_tie_look, 0.0f);
                hangar_tie_look.x += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->x;
                hangar_tie_look.y += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->y;
                hangar_tie_look.z += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->z;
                sndFXStart(FX_HANGAR_MOVE, 100, SND_PAN_CENTER);
                hangar_pos = HANGAR_TIE_POS;
                hangar_cur_pos = hangar_pos;
                hangar_tie_t = 0.0f;
                hangar_tie_dir = 1.0f;
                select_craft_StartCameraMove(&hangar_eye, &hangar_look);
                if (hangar_speech != NULL) {
                    hangar_speech_slot = hangar_pos_slot[6];
                    queue_Stop(hangar_speech);
                }
                hangar_speech_delay = 9.0f;
                hangar_state = HANGAR_VISIT_TIE;
            }
            break;
        }
        sndFXStart(FX_HANGAR_MOVE, 100, SND_PAN_CENTER);
move_on:
        hangar_state = HANGAR_MOVE;
        hangar_speech_delay = 0.0f;
        fonts_SetFadeText(hangar_name_fade, TextResource_GetText(hangar_pos_craft[hangar_pos] + TEXT_CRAFT_NAMES));
        break;

    case HANGAR_VISIT_TIE:
        going_back = hangar_tie_dir < 0.0f && hangar_tie_t == 0.0f;
        if (select_craft_MoveCamera(going_back ? &hangar_saved_eye : &hangar_tie_eye,
                                    going_back ? &hangar_saved_look : &hangar_tie_look, hangar_dt * 3.5f)) {
            t = math_utility_EaseInOut(hangar_tie_t);
            hal_GetSplinePoint(&hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Route, &hangar_tie_eye, t);
            hangar_tie_eye.x += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->x;
            hangar_tie_eye.y += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->y;
            hangar_tie_eye.z += hangar_camroutes[HANGAR_ROUTE_TIE_EYE].Pos->z;
            hal_GetSplinePoint(&hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Route, &hangar_tie_look, t);
            hangar_tie_look.x += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->x;
            hangar_tie_look.y += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->y;
            hangar_tie_look.z += hangar_camroutes[HANGAR_ROUTE_TIE_LOOK].Pos->z;
            if (hangar_tie_dir > 0.0f) {
                if (hangar_tie_t < 1.0f) {
                    hangar_tie_t += hangar_dt / 5.0f;
                    if (hangar_tie_t > 1.0f) {
                        hangar_tie_t = 1.0f;
                        fonts_SetFadeText(hangar_name_fade, TextResource_GetText(TEXT_CRAFT_NAMES + CRAFT_TIE_INTER));
                        aim = HANGAR_TIE_SLOT;
                        hangar_craft_height = hangar_objs[aim].LevelNode->position.y;
                        hangar_speech_delay = 4.0f;
                    }
                } else if ((buttons_GetPressed(hangar_player) & BUTTONS_ACCEPT) != 0) {
                    sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                    goto launch;
                } else if ((buttons_GetPressed(hangar_player) & BUTTONS_DOWN) != 0) {
                    sndFXStart(FX_HANGAR_MOVE, 100, SND_PAN_CENTER);
                    hangar_tie_dir = -1.0f;
                }
            } else {
                if (hangar_tie_t == 0.0f) {
                    hangar_pos = hangar_saved_pos;
                    hangar_cur_pos = hangar_pos;
                    goto move_on;
                }
                hangar_tie_t -= hangar_dt / 5.0f;
                if (hangar_tie_t < 0.0f) {
                    hangar_tie_t = 0.0f;
                    select_craft_StartCameraMove(&hangar_eye, &hangar_look);
                }
            }
        }
        break;

    case HANGAR_LIFT_OFF:
        if ((buttons_GetPressed(hangar_player) & BUTTONS_ACCEPT) != 0) {
cut_short:
            if (!backdrop_IsFading()) {
                hangar_result = hangar_slot_craft[aim];
                backdrop_StartFade(hangar_layer_pool, &hangar_view, 24.0f);
                sndSeqVolume(0, 350, hangar_launch_seq, SND_SEQVOL_STOP);
                sndVolume(0, 350, SND_FX_VOLGROUPS);
                hangar_state = HANGAR_DONE;
                break;
            }
        }
        /* note: an accept button pressed during a fade in the two later states comes here too and runs a
           frame of this one */
        if (hangar_text_opacity > 0.0f) {
            hangar_text_opacity -= hangar_dt * 200.0f / 255.0f;
            if (hangar_text_opacity <= 0.0f) {
                hangar_text_opacity = 0.0f;
            }
        }
        if (hangar_slot_craft[aim] == CRAFT_TIE_INTER) {
            t = hangar_objs[aim].RouteTime / hangar_objs[aim].RouteDuration;
            math_utility_LerpVec(&hangar_watch_pos, &hangar_camwatch[aim - 1], &hangar_camwatch[8],
                                 math_utility_EaseInOut(t));
        } else {
            hangar_watch_pos = hangar_camwatch[aim - 1];
        }
        select_craft_MoveCamera(&hangar_watch_pos, &hangar_objs[aim].Pos, hangar_dt);
        hangar_launch_t += hangar_dt / 3.4953814f;
        if (hangar_launch_t > 1.0f) {
            hangar_launch_t = 1.0f;
        }
        if (hangar_objs[aim].LevelNode->position.y != HANGAR_HOVER_HEIGHT) {
            hangar_objs[aim].LevelNode->position.y =
                math_utility_EaseInOut(1.0f - hangar_launch_t) * (hangar_craft_height - HANGAR_HOVER_HEIGHT)
                + HANGAR_HOVER_HEIGHT;
            hangar_objs[aim].PitchBend = (ushort)(hangar_launch_t * 12032.0f + 256.0f);
        }
        if (hangar_objs[aim].RouteTime < hangar_objs[aim].RouteDuration) {
            if (hangar_objs[aim].LevelNode->position.y < 26.5f) {
                hangar_objs[aim].RouteTime += hangar_dt * 4.5f;
            }
            t = hangar_objs[aim].RouteTime / hangar_objs[aim].RouteDuration;
            t = t > 1.0f ? 1.0f : math_utility_EaseInOut(t);
            math_utility_PlaceOnSpline(&hangar_objs[aim].Route, &hangar_objs[aim].LevelNode->position,
                                       &hangar_objs[aim].Pos, &hangar_objs[aim].Rot,
                                       hangar_objs[aim].RouteBank, hangar_objs[aim].Scale, t);
            if (t == 1.0f) {
                hangar_launch_t = 0.0f;
                i = hangar_level_side[level] + HANGAR_ROUTE_EXIT;
                hangar_objs[aim].Route = hangar_camroutes[i].Route;
                hangar_objs[aim].LevelNode->position = *hangar_camroutes[i].Pos;
                hangar_blend_pos = hangar_objs[aim].Pos;
                hangar_blend_rot = hangar_objs[aim].Rot;
                if (hangar_blend_rot.y < -180.0f) {
                    hangar_blend_rot.y += 360.0f;
                }
                if (hangar_blend_rot.y > 180.0f) {
                    hangar_blend_rot.y -= 360.0f;
                }
                hangar_state = HANGAR_TURN_OUT;
            }
        }
        break;

    case HANGAR_TURN_OUT:
        if ((buttons_GetPressed(hangar_player) & BUTTONS_ACCEPT) != 0) {
            goto cut_short;
        }
        hangar_launch_t += hangar_dt * hangar_slot_turn_rate[aim - 1];
        if (hangar_launch_t > 1.0f) {
            hangar_launch_t = 1.0f;
        }
        math_utility_PlaceOnSplineUpright(&hangar_objs[aim].Route, &hangar_objs[aim].LevelNode->position,
                                          &route_pos, &route_rot, 0.0f);
        math_utility_LerpVec(&hangar_objs[aim].Pos, &hangar_blend_pos, &route_pos,
                             math_utility_EaseInOut(hangar_launch_t));
        math_utility_LerpVec(&hangar_objs[aim].Rot, &hangar_blend_rot, &route_rot,
                             math_utility_EaseInOut(hangar_launch_t));
        if (hangar_launch_t == 1.0f) {
            hangar_launch_t = 0.0f;
            hangar_state = HANGAR_FLY_OUT;
        }
        hangar_look = hangar_objs[aim].Pos;
        break;

    case HANGAR_FLY_OUT:
        if ((buttons_GetPressed(hangar_player) & BUTTONS_ACCEPT) != 0) {
            goto cut_short;
        }
        hangar_launch_t += hangar_dt / 4.2129f;
        if (hangar_launch_t > 1.0f) {
            hangar_launch_t = 1.0f;
        }
        if (hangar_launch_t > 0.95f && !backdrop_IsFading()) {
            hangar_result = hangar_slot_craft[aim];
            backdrop_StartFade(hangar_layer_pool, &hangar_view, 24.0f);
            sndSeqVolume(0, 400, hangar_launch_seq, SND_SEQVOL_STOP);
            sndVolume(0, 400, SND_FX_VOLGROUPS);
        }
        if (hangar_sway < 3.0f) {
            hangar_sway += hangar_dt / 3.0f;
        }
        hangar_fx_speed = 8.0f;
        hangar_eye.x = hangar_watch_pos.x;
        hangar_eye.y = math_utility_EaseInOut(hangar_launch_t) + hangar_watch_pos.y;
        hangar_eye.z = math_utility_EaseInOut(hangar_launch_t) + hangar_watch_pos.z;
        hangar_look = hangar_objs[aim].Pos;
        /* the first half of the ease, stretched to 0 to 1: the craft only speeds up */
        math_utility_PlaceOnSpline(&hangar_objs[aim].Route, &hangar_objs[aim].LevelNode->position,
                                   &hangar_objs[aim].Pos, &hangar_objs[aim].Rot,
                                   hangar_objs[aim].RouteBank, hangar_objs[aim].Scale,
                                   math_utility_EaseInOut(hangar_launch_t / 2.0f) * 2.0f);
        break;

    case HANGAR_DONE:
        break;

    default:
        _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_craft.c", 1576);
    }

    /* the camera's heading, from the direction in the ground plane */
    old_yaw = hangar_cam_yaw;
    look.x = hangar_look.x - hangar_eye.x;
    look.y = hangar_look.y - hangar_eye.y;
    look.z = hangar_look.z - hangar_eye.z;
    dir = look;
    dir.y = 0.0f;
    hal_vec_Normalize(&dir);
    if (dir.x < 0.0f && dir.z < 0.0f) {
        hangar_cam_yaw = (float)(fabs(hal_Asin(-dir.x) * DEG_PER_RAD) - 180.0);
    }
    if (dir.x >= 0.0f && dir.z < 0.0f) {
        hangar_cam_yaw = (float)(-fabs(hal_Asin(dir.x) * DEG_PER_RAD) - 180.0);
    }
    if (dir.x < 0.0f && dir.z >= 0.0f) {
        hangar_cam_yaw = (float)-fabs(hal_Asin(-dir.x) * DEG_PER_RAD);
    }
    if (dir.x >= 0.0f && dir.z >= 0.0f) {
        hangar_cam_yaw = (float)fabs(hal_Asin(dir.x) * DEG_PER_RAD);
    }
    if (hangar_cam_yaw < 0.0f) {
        hangar_cam_yaw += 360.0f;
    }

    /* its pitch, from the direction with the heading taken out */
    hal_mtx_SetRotateY(&unturn, -hangar_cam_yaw);
    hal_mtx_TransformPoint(&unturn, &look, &dir);
    dir.x = 0.0f;
    hal_vec_Normalize(&dir);
    if (dir.y < 0.0f && dir.z < 0.0f) {
        hangar_cam_pitch = (float)(fabs(hal_Asin(-dir.z) * DEG_PER_RAD) - 270.0);
    }
    if (dir.y >= 0.0f && dir.z < 0.0f) {
        hangar_cam_pitch = (float)(-fabs(hal_Asin(-dir.z) * DEG_PER_RAD) - 90.0);
    }
    if (dir.y < 0.0f && dir.z >= 0.0f) {
        hangar_cam_pitch = (float)(-fabs(hal_Asin(dir.z) * DEG_PER_RAD) - 270.0);
    }
    if (dir.y >= 0.0f && dir.z >= 0.0f) {
        hangar_cam_pitch = (float)(fabs(hal_Asin(dir.z) * DEG_PER_RAD) - 90.0);
    }

    /* it banks into the turn, and the roll dies away */
    turn = hangar_cam_yaw - old_yaw;
    if (turn > 180.0f) {
        turn -= 360.0f;
    }
    if (turn < -180.0f) {
        turn += 360.0f;
    }
    /* the original adds the last roll to turn * 0.5f here, and takes 337.5f / 360.0f of the sum below */
    turn = hangar_state == HANGAR_ARRIVE ? 0.0f : math_utility_Bank(hangar_cam_roll, turn * 0.5f);
    hangar_cam_roll = first_frame ? 0.0f : turn;

    hal_mtx_SetIdentity(&cam);
    hal_mtx_RotateZ(&cam, hangar_cam_roll);
    hal_mtx_RotateX(&cam, hangar_cam_pitch);
    hal_mtx_RotateY(&cam, hangar_cam_yaw);
    hangar_cam_pos.x = (float)(hangar_eye.x + sin(hangar_clock / 21.0f) * 0.11f);
    hangar_cam_pos.y = hangar_eye.y;
    hangar_cam_pos.z = (float)(hangar_eye.z + sin(hangar_clock / 27.0f) * 0.09f);
    hal_mtx_Translate(&cam, hangar_cam_pos.x, hangar_cam_pos.y, hangar_cam_pos.z);

    hangar_listener_pos = hangar_cam_pos;
    hangar_listener_dir.x = cam.rot[2];
    hangar_listener_dir.y = cam.rot[5];
    hangar_listener_dir.z = cam.rot[8];
    hangar_listener_up.x = -cam.rot[1];
    hangar_listener_up.y = -cam.rot[4];
    hangar_listener_up.z = -cam.rot[7];
    if (!hangar_listener_added) {
        sndAddListener(&hangar_listener, &hangar_listener_pos.x, &hangar_listener_dir.x, &hangar_listener_dir.x,
                       &hangar_listener_up.x, 2.0f, 2.0f, 200.0f, 0, MAX_VOLUME);
        hangar_listener_added = true;
    }
    sndUpdateListener(&hangar_listener, &hangar_listener_pos.x, &hangar_listener_dir.x, &hangar_listener_dir.x,
                      &hangar_listener_up.x, MAX_VOLUME);
    hal_mtx_Invert(&hangar_view.matrix, &cam);

    /* note: nothing uses these four: the program still loads moving and resting before the two calls at
       the end, whose function takes nothing */
    eye_dist = DISTANCE(hangar_eye_t, hangar_pos_eye_t[hangar_pos]);
    look_dist = DISTANCE(hangar_look_t, hangar_pos_look_t[hangar_pos]);
    moving = 0;
    resting = moving;
    if (hangar_eye_speed == 0.0f && hangar_look_speed == 0.0f && hangar_state == HANGAR_IDLE) {
        resting |= 1;
        if (hangar_active_slot != aim) {
            if (hangar_slot_craft[aim] != CRAFT_XWING) {
                object_SetMeshFormat(hangar_objs[aim].Inst, NULL, 0x20000000, 0x10000000);
                object_UncacheInstance(hangar_objs[aim].Inst);
                hangar_active_slot = aim;
            } else {
                /* note: hangar_active_slot is not set here, so this is done again in every frame, and nothing
                   below undoes it for the X-wing */
                wing = object_FindTNode(hangar_objs[hangar_xwing_id].Inst, "wngrot_a", NULL);
                object_SetMeshFormat(NULL, wing->meshes->instance_of, 0x20000000, 0x10000000);
                wing = object_FindTNode(hangar_objs[hangar_xwing_id].Inst, "wngrot_b", NULL);
                object_SetMeshFormat(NULL, wing->meshes->instance_of, 0x20000000, 0x10000000);
                object_UncacheInstance(hangar_objs[hangar_xwing_id].Inst);
            }
        }
    } else {
        moving |= 1;
        if (hangar_active_slot != HANGAR_SLOT_NONE) {
            if (hangar_slot_craft[hangar_active_slot] != CRAFT_XWING) {
                object_SetMeshFormat(hangar_objs[hangar_active_slot].Inst, NULL, 0x10000000, 0x20000000);
                object_UncacheInstance(hangar_objs[hangar_active_slot].Inst);
                hangar_active_slot = HANGAR_SLOT_NONE;
            } else {
                wing = object_FindTNode(hangar_objs[hangar_xwing_id].Inst, "wngrot_a", NULL);
                object_SetMeshFormat(NULL, wing->meshes->instance_of, 0x10000000, 0x20000000);
                wing = object_FindTNode(hangar_objs[hangar_xwing_id].Inst, "wngrot_b", NULL);
                object_SetMeshFormat(NULL, wing->meshes->instance_of, 0x10000000, 0x20000000);
                object_UncacheInstance(hangar_objs[hangar_xwing_id].Inst);
                hangar_active_slot = HANGAR_SLOT_NONE;
            }
        }
    }

    (void)eye_dist;
    (void)look_dist;
    (void)moving;
    (void)resting;
    FUN_00573d40();
    FUN_00573d40();
}

/* Per frame, for each hangar object that is not static: moves it, builds its matrix again, updates a
   craft's effects and sound emitter, and hands the object to select_craft_DrawObject unless it is
   drawn apart or is a craft that is not to be shown. An object with a route goes along it round after
   round, the roof goes to and fro, and the two transports cross and start again. A craft is not
   moved here, at most it sways in place: select_craft_UpdateHangar flies the chosen one out. */
void __cdecl select_craft_UpdateObjects(void)
{
    uint i;
    float t;
    float sway;
    ushort pitch_bend;
    uint voice;

    for (i = 0; i < hangar_num_objs; i++) {
        if ((hangar_objs[i].Flags & HANGAR_OBJ_STATIC) != 0) {
            continue;
        }
        hangar_objs[i].PrevPos = hangar_objs[i].Pos;
        hal_mtx_SetScale(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Scale,
                         hangar_objs[i].Scale, hangar_objs[i].Scale);
        if (hangar_objs[i].RouteDuration > 0.0f) {
            if ((hangar_objs[i].Flags & HANGAR_OBJ_CRAFT) == 0) {
                t = hangar_objs[i].RouteTime / hangar_objs[i].RouteDuration;
                hangar_objs[i].RouteTime += hangar_dt;
                if (t >= 1.0f) {
                    hangar_objs[i].RouteTime -= hangar_objs[i].RouteDuration;
                    t = hangar_objs[i].RouteTime / hangar_objs[i].RouteDuration;
                    math_utility_PlaceOnSplineUpright(&hangar_objs[i].Route,
                                                      &hangar_objs[i].LevelNode->position,
                                                      &hangar_objs[i].Pos, &hangar_objs[i].Rot, t);
                }
                math_utility_PlaceOnSpline(&hangar_objs[i].Route,
                                           &hangar_objs[i].LevelNode->position,
                                           &hangar_objs[i].Pos, &hangar_objs[i].Rot,
                                           hangar_objs[i].RouteBank,
                                           hangar_objs[i].Scale, t);
            } else {
                sway = i == aim ? hangar_sway : 0.5f;
                if ((hangar_objs[i].Flags & HANGAR_OBJ_SWAYS) != 0) {
                    hal_mtx_RotateZ(&hangar_objs[i].Inst->parts[0].matrix,
                                    (float)(sin(hangar_clock / 9.0f) * sway));
                    hal_mtx_RotateX(&hangar_objs[i].Inst->parts[0].matrix,
                                    (float)(sin(hangar_clock / 11.0f) * sway));
                }
            }
            hal_mtx_RotateZ(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.z);
            hal_mtx_RotateX(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.x);
            hal_mtx_RotateY(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.y);
        } else {
            if (i == hangar_roof_id) {
                hangar_objs[i].Pos.x =
                    (hangar_objs[i].MovesBack == 0 ? hangar_dt : -hangar_dt) * 2.0f +
                    hangar_objs[i].Pos.x;
                if ((hangar_objs[i].Pos.x < -14.0f && hangar_objs[i].MovesBack != 0) ||
                    (hangar_objs[i].Pos.x > 14.0f && hangar_objs[i].MovesBack == 0)) {
                    hangar_objs[i].MovesBack = (ushort)~hangar_objs[i].MovesBack;
                }
            } else if (i == hangar_transport1_id || i == hangar_transport2_id) {
                hangar_objs[i].Pos.x -= hangar_dt / 1.2717f;
                if (hangar_objs[i].Pos.x < -50.0f) {
                    hangar_objs[i].Pos.x = 50.0f;
                }
            }
            hal_mtx_RotateX(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.x);
            hal_mtx_RotateY(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.y);
            hal_mtx_RotateZ(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Rot.z);
        }
        hal_mtx_Translate(&hangar_objs[i].Inst->parts[0].matrix, hangar_objs[i].Pos.x,
                          hangar_objs[i].Pos.y, hangar_objs[i].Pos.z);

        if ((hangar_objs[i].Flags & HANGAR_OBJ_CRAFT) != 0) {
            if ((hangar_objs[i].Flags & HANGAR_OBJ_CRAFT_FX) != 0) {
                craft_fx_Update(hangar_objs[i].CraftFX, &hangar_cam_pos,
                                i == aim ? hangar_fx_speed : 3.0f);
            }
            if (hangar_objs[i].Sound.flags != 0) {
                pitch_bend = hangar_objs[i].PitchBend;
                voice = sndEmitterVoiceID(&hangar_objs[i].Sound);
                sndFXPitchBend(voice, pitch_bend);
                hangar_objs[i].Vel.x = hangar_objs[i].Pos.x - hangar_objs[i].PrevPos.x;
                hangar_objs[i].Vel.y = hangar_objs[i].Pos.y - hangar_objs[i].PrevPos.y;
                hangar_objs[i].Vel.z = hangar_objs[i].Pos.z - hangar_objs[i].PrevPos.z;
                sndUpdateEmitter(&hangar_objs[i].Sound, &hangar_objs[i].Pos.x,
                                 &hangar_objs[i].Vel.x, hangar_objs[i].Volume);
            }
        }

        if ((i == hangar_tie_inter_id && !hangar_tie_unlocked) ||
            (i == hangar_koelsch_id && !hangar_show_koelsch) ||
            (hangar_objs[i].Flags & HANGAR_OBJ_DRAWN_BY_ID) != 0) {
            continue;
        }
        select_craft_DrawObject((ushort)i);
    }
}

/* Creates the 14 shadow materials from the images of the resource pl_crafts/shadows_TM and stores
   their ids in shadows_materials, whatever ids it held. The resource is a run of images, each
   behind its size in bytes and padded to a multiple of 4. */
void __cdecl select_craft_LoadShadows(void)
{
    shadow_image *images;
    shadow_image *image;
    hal_material_desc desc;
    int i;
    int j;

    images = data_LoadResource("pl_crafts/shadows_TM");
    for (i = 0; i < SHADOW_TYPES; i++) {
        image = images;
        for (j = 0; j < i; j++) {
            image = (shadow_image *)(((int)image + image->size + 7) & ~3);
        }
        hal_helper_RelocateTexInfo(&image->tex, (int)&image->tex);
        image->tex.format |= HAL_FORMAT_VALUE_ALPHA;
        /* note: the original never sets desc.name, though hal_CreateMaterial asserts that it is at most 16
           characters long; the other members that function sets itself */
        desc.name[0] = '\0';
        desc.flags = HAL_MATERIAL_TEXTURED;
        shadows_materials[i] = hal_CreateMaterial(&desc, &image->tex, true);
    }
    gsys_free(images);
}

/* Builds a hangar object's ground shadow in s: a node with one mesh, a grid of 3 by 3 vertices in
   the plane y = 0 from -0.5 to 0.5, and four black quads of the given material, whose alpha is
   color[3] (the rest of color is not used). The node's matrix is left to the caller. */
void __cdecl select_craft_InitShadow(hangar_shadow *s, ushort material, uchar *color)
{
    hal_quad *quad;
    hal_rgba *quad_color;
    hal_vec3 *vert;
    int row;
    int col;

    s->Node.next = s->Node.prev = s->Node.parent = s->Node.child = NULL;
    s->Node.meshes = &s->Mesh;
    s->Node.field_0x14 = 0;
    s->Mesh.next = s->Mesh.prev = NULL;
    s->Mesh.instance_of = NULL;
    /* 0x2000000: 1 in the field 0xe000000 */
    s->Mesh.format = 0x2000000 | (2 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_NO_DEPTH_TEST |
                     HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_DYNAMIC | HAL_MESH_FLOAT_VERTICES;
    s->Mesh.fixed_depth = 0.0f;
    s->Mesh.lights = NULL;
    s->Mesh.vertex_num = 9;
    s->Mesh.num_normals = 0;
    s->Mesh.list.face = &s->Group;
    s->Mesh.vertices = s->Verts;
    s->Mesh.normals = NULL;
    hal_InitMesh(&s->Mesh);
    s->Group.next = s->Group.prev = NULL;
    s->Group.faces = s->Quads;
    s->Group.face_num = 4;

    gsys_memcpy(s->Quads, hangar_shadow_quads, sizeof(s->Quads));
    s->Quads[0].material = s->Quads[1].material = s->Quads[2].material = s->Quads[3].material =
        (uint)material << 16;
    if (material == shadows_materials[SHADOW_TYPE_FALCON] ||
        material == shadows_materials[SHADOW_TYPE_MARK]) {
        /* these two images show the whole width of a shadow; the template mirrors the image of one
           half about the middle */
        s->Quads[0].uv[4] = s->Quads[0].uv[6] = s->Quads[1].uv[0] = s->Quads[1].uv[2] =
            s->Quads[2].uv[4] = s->Quads[2].uv[6] = s->Quads[3].uv[0] = s->Quads[3].uv[2] = HAL_UV_HALF;
        s->Quads[1].uv[4] = s->Quads[1].uv[6] = s->Quads[3].uv[4] = s->Quads[3].uv[6] = HAL_UV_ONE;
    }

    quad = s->Quads;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            quad_color = &quad->color;
            quad_color->r = 0;
            quad_color->g = 0;
            quad_color->b = 0;
            quad_color->a = color[3];
            quad++;
        }
    }

    vert = s->Mesh.vertices;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            vert->x = (float)(col - 1) * 0.5f;
            vert->y = 0.0f;
            vert->z = (float)(row - 1) * 0.5f;
            vert++;
        }
    }
}

/* Sets the alpha of each of the group's faces, which have to be hal_quads, to the low byte of
   alpha. */
void __cdecl select_craft_SetShadowAlpha(hal_prim_group *group, int alpha)
{
    hal_quad *face;
    uint i;

    face = group->faces;
    for (i = 0; i < group->face_num; i++) {
        face->color.a = (uchar)alpha;
        face++;
    }
}

/* Per frame: when one of SPEECH_BUTTONS is newly pressed, starts the spoken description of the craft at
   hangar_pos if nothing is playing and no craft takes off yet. A description of another craft that is
   playing is told to stop, and the new one then takes another press; one of the same craft plays on.
   Note: no description starts without a press. The code below waits for hangar_speech_delay to lie
   between 5 and 6, but nothing counts it up: other functions only set it to 0, 3, 4, 5 or 9. */
void __cdecl select_craft_UpdateSpeech(void)
{
    ushort pressed_slot;
    ushort slot;

    if ((buttons_GetPressed(hangar_player) & SPEECH_BUTTONS) != 0) {
        pressed_slot = hangar_pos_slot[hangar_pos];
        hangar_speech_said[pressed_slot - 1] = false;
        if (hangar_speech == NULL) {
            hangar_speech_delay = 5.01f;
        } else if (pressed_slot != hangar_speech_slot) {
            queue_Stop(hangar_speech);
            hangar_speech_cut = true;
        }
    }
    if (hangar_state < HANGAR_LIFT_OFF && hangar_speech_delay > 5.0f && hangar_speech_delay < 6.0f) {
        slot = hangar_pos_slot[hangar_pos];
        if (hangar_speech == NULL && !hangar_speech_said[slot - 1]) {
            hangar_speech = queue_Create(hangar_slot_speech[slot - 1], 0.7f, 120);
            hangar_speech_said[slot - 1] = true;
            hangar_speech_delay = 6.0f;
            hangar_speech_slot = (uchar)slot;
        }
    }
}

/* Starts a camera move for select_craft_MoveCamera from the given eye and look-at point. */
void __cdecl select_craft_StartCameraMove(hal_vec3 *eye, hal_vec3 *target)
{
    hangar_eye_move_t = hangar_look_move_t = 0.0f;
    hangar_eye_from = *eye;
    hangar_look_from = *target;
}

/* Moves the camera on by dt, from where select_craft_StartCameraMove started it towards eye and
   target: hangar_eye arrives after 7.5 units of dt and hangar_look after 5, each eased in and out.
   Returns true when both have arrived. */
bool __cdecl select_craft_MoveCamera(hal_vec3 *eye, hal_vec3 *target, float dt)
{
    if (hangar_eye_move_t < 1.0f) {
        hangar_eye_move_t = dt / 7.5f + hangar_eye_move_t;
        if (hangar_eye_move_t > 1.0f) {
            hangar_eye_move_t = 1.0f;
        }
    }
    if (hangar_look_move_t < 1.0f) {
        hangar_look_move_t = dt / 5.0f + hangar_look_move_t;
        if (hangar_look_move_t >= 1.0f) {
            hangar_look_move_t = 1.0f;
        }
    }
    math_utility_LerpVec(&hangar_eye, &hangar_eye_from, eye,
                         math_utility_EaseInOut(hangar_eye_move_t));
    math_utility_LerpVec(&hangar_look, &hangar_look_from, target,
                         math_utility_EaseInOut(hangar_look_move_t));
    return hangar_look_move_t >= 1.0f && hangar_eye_move_t >= 1.0f;
}

/* Creates the hangar's secondary-weapon line, a cross-fading text on layers 1 and 2 of font 2, with
   the text for craft on level, and colors both layers. */
void __cdecl select_craft_CreateWeaponText(uchar level, uchar craft)
{
    hangar_weapon_fade =
        fonts_CreateFade(2, select_craft_GetWeaponText(level, craft), 16, 1, SCREEN_LEFT,
                         151);
    fonts_SetLayerColor(2, 1, hangar_text_color);
    fonts_SetLayerColor(2, 2, hangar_text_color);
    hangar_weapon_craft = craft;
}

/* Per frame: starts the cross-fade to the new text when craft is not the one the secondary-weapon
   line shows, and advances the line's fade by dt. A change of level alone changes nothing. */
void __cdecl select_craft_UpdateWeaponText(uchar level, uchar craft, float dt)
{
    if (craft != hangar_weapon_craft) {
        fonts_SetFadeText(hangar_weapon_fade, select_craft_GetWeaponText(level, craft));
        hangar_weapon_craft = craft;
    }
    fonts_UpdateFade(hangar_weapon_fade, hangar_text_opacity, dt);
}

/* Returns the line that names the secondary weapon craft starts level with, or says that it has none.
   The word for an upgrade goes before the name of missiles, homing ones too, of bombs and of torpedoes,
   but not homing ones, when the player has their upgrade. The line lies in one of four buffers used in
   turn, so it is overwritten by the fourth call after this one. */
char *__cdecl select_craft_GetWeaponText(uchar level, uchar craft)
{
    /* the text id of each weapon's name; there is no weapon 0 */
    ushort text_ids[10] = {0, 78, 80, 81, 82, 83, 79, 84, 85, 86};
    bool upgraded = false;
    uchar buf = hangar_weapon_text_idx;
    uchar weapon;
    char *label;
    char *upgrade;
    char *name;

    weapon = main_frontend_GetCraftWeapon(level, craft, hangar_player);
    if (weapon != WEAPON_NONE) {
        if ((weapon == SCND_MISSILE || weapon == SCND_HOMING_MISSILE) &&
            (current_game.Options[0] & OPTION_MISSILE_UPGRADE) != 0) {
            upgraded = true;
        }
        if (weapon == SCND_BOMB && (current_game.Options[0] & OPTION_BOMB_UPGRADE) != 0) {
            upgraded = true;
        }
        if (weapon == SCND_TORPEDO && (current_game.Options[0] & OPTION_TORPEDO_UPGRADE) != 0) {
            upgraded = true;
        }
        weapon = (uchar)text_ids[weapon];
        upgrade = upgraded ? TextResource_GetText(TEXT_UPGRADE_WORD) : "";
        name = TextResource_GetText(weapon);
        label = TextResource_GetText(73);
        sprintf(hangar_weapon_text[buf], "%s%s%s", label, upgrade, name);
    } else {
        name = TextResource_GetText(87);
        label = TextResource_GetText(73);
        sprintf(hangar_weapon_text[buf], "%s%s", label, name);
    }
    hangar_weapon_text_idx = (uchar)((hangar_weapon_text_idx + 1) % NUM_WEAPON_TEXTS);
    return hangar_weapon_text[buf];
}

/* Turns a craft's two wings by angle degrees about z, wing_a by angle and wing_b by -angle: builds
   each node's matrix again from its template transform (tmpl_a, tmpl_b) with the turn after the
   template's own rotation. Does nothing when either wing is NULL. */
void __cdecl select_craft_SetWingAngle(hal_node *wing_a, hal_node *wing_b, hob_tnode *tmpl_a,
                                       hob_tnode *tmpl_b, float angle)
{
    ushort side;
    hal_matrix *mtx;
    hob_tnode *tmpl;

    if (wing_a == NULL || wing_b == NULL) {
        return;
    }
    for (side = 0; side < 2; side++) {
        mtx = side == 0 ? &wing_a->matrix : &wing_b->matrix;
        tmpl = side == 0 ? tmpl_a : tmpl_b;
        hal_mtx_SetIdentity(mtx);
        if ((tmpl->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, -tmpl->pivot.x, -tmpl->pivot.y, -tmpl->pivot.z);
        }
        if ((tmpl->flags & HOB_TNODE_SCALE) != 0) {
            hal_mtx_Scale(mtx, tmpl->scale.x, tmpl->scale.y, tmpl->scale.z);
        }
        if ((tmpl->flags & HOB_TNODE_ROTATION) != 0) {
            hal_mtx_RotateQuat(mtx, &tmpl->rot);
        }
        hal_mtx_RotateZ(mtx, side == 0 ? angle : -angle);
        if ((tmpl->flags & HOB_TNODE_OFFSET) != 0 && (tmpl->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tmpl->offset.x + tmpl->pivot.x,
                              tmpl->offset.y + tmpl->pivot.y, tmpl->offset.z + tmpl->pivot.z);
        } else if ((tmpl->flags & HOB_TNODE_OFFSET) != 0 && (tmpl->flags & HOB_TNODE_PIVOT) == 0) {
            hal_mtx_Translate(mtx, tmpl->offset.x, tmpl->offset.y, tmpl->offset.z);
        } else if ((tmpl->flags & HOB_TNODE_PIVOT) != 0) {
            hal_mtx_Translate(mtx, tmpl->pivot.x, tmpl->pivot.y, tmpl->pivot.z);
        }
    }
}
