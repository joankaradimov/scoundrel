#include "rs3d_decls.h"

/* select_level.c: the bridge, the front end's screen on which the player chooses a level. A hologram shows
   the level's picture with its name and medal; accepting the level leads to its briefing, with the craft
   that can fly it and the loadout, and accepting once more leaves the screen with the level as the result.
   main_frontend_SelectLevel runs it a frame at a time. Two state variables work side by side:
   select_level_state is the step of the choice (BRIDGE_ constants), select_level_transition what the
   hologram is doing (HOLOGRAM_ constants), which closes on the old level's picture, loads the new one and
   opens again. */

/* The four objects of the bridge, in the order of level_objs. */
#ifndef FRONT_MAX_OBJ
#define FRONT_MAX_OBJ 4
#endif
#ifndef BRIDGE_OBJ_BRIDGE
#define BRIDGE_OBJ_BRIDGE 0
#endif
#ifndef BRIDGE_OBJ_CONSOLE
#define BRIDGE_OBJ_CONSOLE 1
#endif
#ifndef BRIDGE_OBJ_STEPS
#define BRIDGE_OBJ_STEPS 2
#endif
#ifndef BRIDGE_OBJ_LIGHTS
#define BRIDGE_OBJ_LIGHTS 3
#endif

#ifndef SCREEN_WIDTH
#define SCREEN_WIDTH 640
#endif
#ifndef SCREEN_LEFT
#define SCREEN_LEFT (-320) /* the x of a text as wide as the screen */
#endif

#ifndef NUM_LEVELS
#define NUM_LEVELS 19
#endif
#ifndef NO_LEVEL
#define NO_LEVEL 0xff
#endif

/* select_level_state: set the variables up; wait half a second; choose a level; the chosen level's
   briefing; on the way out. */
#ifndef BRIDGE_INIT
#define BRIDGE_INIT 0
#endif
#ifndef BRIDGE_WAIT
#define BRIDGE_WAIT 1
#endif
#ifndef BRIDGE_SELECT
#define BRIDGE_SELECT 2
#endif
#ifndef BRIDGE_BRIEFING
#define BRIDGE_BRIEFING 3
#endif
#ifndef BRIDGE_LEAVING
#define BRIDGE_LEAVING 4
#endif

/* select_level_transition: the hologram stands, closes, waits for its new picture, opens. */
#ifndef HOLOGRAM_STEADY
#define HOLOGRAM_STEADY 0
#endif
#ifndef HOLOGRAM_CLOSING
#define HOLOGRAM_CLOSING 1
#endif
#ifndef HOLOGRAM_LOADING
#define HOLOGRAM_LOADING 2
#endif
#ifndef HOLOGRAM_OPENING
#define HOLOGRAM_OPENING 3
#endif

/* What select_level_RunBridgeFrame returns instead of a level. */
#ifndef BRIDGE_RUNNING
#define BRIDGE_RUNNING 0xffffff
#endif
#ifndef BRIDGE_CANCELLED
#define BRIDGE_CANCELLED 0xfffffe
#endif

#ifndef SPEECH_BUTTONS
#define SPEECH_BUTTONS 0xf
#endif
#ifndef BUTTON_CANCEL
#define BUTTON_CANCEL 0x4000
#endif
#ifndef BUTTONS_ACCEPT
#define BUTTONS_ACCEPT 0x9000
#endif
#ifndef BUTTONS_RIGHT
#define BUTTONS_RIGHT 0x400100
#endif
#ifndef BUTTONS_LEFT
#define BUTTONS_LEFT 0x800200
#endif

#ifndef LIGHT_AMBIENT
#define LIGHT_AMBIENT 0
#endif
#ifndef LIGHT_DIRECTIONAL
#define LIGHT_DIRECTIONAL 1
#endif
#ifndef LIGHT_POINT
#define LIGHT_POINT 2
#endif
#ifndef HAL_MESH_DYNAMIC
#define HAL_MESH_DYNAMIC 0x20
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef BACKDROP_ALPHA8
#define BACKDROP_ALPHA8 0x4
#endif
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2
#endif

#ifndef FONTS_FORMAT_LEFT
#define FONTS_FORMAT_LEFT 0x1
#endif
#ifndef FONTS_FORMAT_CENTER
#define FONTS_FORMAT_CENTER 0x2
#endif
#ifndef FONTS_FORMAT_WRAP
#define FONTS_FORMAT_WRAP 0x4
#endif

#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2 /* an index into current_game.Volumes */
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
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
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SND_ID_ERROR
#define SND_ID_ERROR 0xffffffff
#endif

/* The sound group is the one the hangar uses too, and so are three of the effects. */
#ifndef SOUND_GROUP_HANGAR
#define SOUND_GROUP_HANGAR 3
#endif
#ifndef SONG_HANGAR3
#define SONG_HANGAR3 5 /* a name of song_names; the bridge's song */
#endif
#ifndef FX_HANGAR_MOVE
#define FX_HANGAR_MOVE 0x17
#endif
#ifndef FX_HANGAR_ACCEPT
#define FX_HANGAR_ACCEPT 0x18
#endif
#ifndef FX_HANGAR_REFUSE
#define FX_HANGAR_REFUSE 0x19
#endif
#ifndef FX_BRIDGE
#define FX_BRIDGE 0x2b
#endif
#ifndef FX_HOLOGRAM
#define FX_HOLOGRAM 0x2c
#endif

/* Text strings: the first of the levels' quick briefings, in the order of the levels, and the two
   texts of select_level_prompt_fade. The levels' names are the strings from 0. */
#ifndef TEXT_QUICK_BRIEFINGS
#define TEXT_QUICK_BRIEFINGS 33
#endif
#ifndef TEXT_SELECT_PROMPT
#define TEXT_SELECT_PROMPT 57
#endif
#ifndef TEXT_BRIEFING_PROMPT
#define TEXT_BRIEFING_PROMPT 58
#endif

/* the text layers of font 0 around the level's name; the first three go with the name's current text,
   the others with the one that fades out */
#ifndef NAME_LAYER_PREV_MARK
#define NAME_LAYER_PREV_MARK 4
#endif
#ifndef NAME_LAYER_NEXT_MARK
#define NAME_LAYER_NEXT_MARK 5
#endif
#ifndef NAME_LAYER_MEDALS
#define NAME_LAYER_MEDALS 6
#endif
#ifndef NAME_LAYER_OLD_PREV_MARK
#define NAME_LAYER_OLD_PREV_MARK 7
#endif
#ifndef NAME_LAYER_OLD_NEXT_MARK
#define NAME_LAYER_OLD_NEXT_MARK 8
#endif
#ifndef NAME_LAYER_OLD_MEDALS
#define NAME_LAYER_OLD_MEDALS 9
#endif

/* the picture's opacity in the briefing and before it */
#ifndef PICTURE_ALPHA_MIN
#define PICTURE_ALPHA_MIN 0.09f
#endif
#ifndef PICTURE_ALPHA_MAX
#define PICTURE_ALPHA_MAX 0.8f
#endif

#ifndef NUM_CRAFT_TYPES
#define NUM_CRAFT_TYPES 9
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif
#ifndef NUM_BEAMS
#define NUM_BEAMS 7
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_FORMAT_GREY4
#define HAL_FORMAT_GREY4 0x4
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif

/* Sets up the bridge, the screen on which player chooses a level: loads its speech, song, model,
   fonts and pictures, and starts the song. level_mask has a bit for each level that can be chosen, and
   must have no gaps from level 0 up: only the step to the next level looks at it, not the one back.
   level_bit is the bit of the level shown first; where level_mask does not have it, that is level 0.
   An assert fails where level_bit then has none of the 19 levels' bits. */
void __cdecl select_level_InitBridge(int player, uint level_bit, uint level_mask)
{
    char jpeg_name[40];
    l3d_object *g;
    uint i;

    select_level_selectable_levels = level_mask;
    if ((level_bit & level_mask) == 0) {
        level_bit = 1;
    }
    curr_level = NO_LEVEL;
    for (i = 0; i < NUM_LEVELS; i++) {
        if ((level_bit & (1 << i)) != 0) {
            curr_level = (byte)i;
            select_level_shown_level = curr_level;
            select_level_prev_level = select_level_shown_level;
            break;
        }
    }
    if (curr_level == NO_LEVEL) {
        _assert("curr_level != 0xff", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 227);
    }
    select_level_in_briefing = 0;
    select_level_result = BRIDGE_RUNNING;
    select_level_briefing_shown = 0;
    select_level_fade_in_pending = 0;
    select_level_hologram_fade_dir = 0;
    select_level_hologram_fade = 1.0f;
    select_level_force_cancel = 0;
    select_level_speech_timer = 2.0f;
    select_level_name_alpha = 0.0f;
    select_level_name_fade_dir = 0.0f;

    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    select_level_speech = NULL;
    select_level_speech_queued = 0;
    audio_PushGroup(SOUND_GROUP_HANGAR);
    audio_LoadSong(game_thread_id, SONG_HANGAR3);
    sndVolume(116, 0, SND_MUSIC_VOLGROUPS);
    sndVolume(MAX_VOLUME, 0, SND_FX_VOLGROUPS);
    select_level_seq_id = sndSeqPlay(SOUND_GROUP_HANGAR, SONG_HANGAR3, audio_GetSongData(SONG_HANGAR3), NULL);
    select_level_bridge_voice = sndFXStart(FX_BRIDGE, 60, SND_PAN_CENTER);
    select_level_player = (uchar)player;
    game_frame_count = 0;
    select_level_hologram_time = 0.0f;
    select_level_time = select_level_hologram_time;

    level_view.lights = select_level_lights;
    level_view.front_layers = NULL;
    level_view.back_layers = NULL;
    level_view.width = game_boot_config.display.width; /* always 640 by 340 in the original */
    level_view.height = game_boot_config.display.height;
    level_view.center_x = level_view.width / 2;
    level_view.center_y = level_view.height / 2;
    level_view.fov = 45.0f;
    level_view.near_clip = 0.1171875f;
    level_view.far_clip = 97.65625f;
    hal_mtx_SetIdentity(&level_view.matrix);
    hal_EnableClear(true);
    hal_EnableDepthClear(true);
    hal_EnableColorClear(false);
    select_level_layer_pool = layer_util_CreatePool(64);

    for (i = 0; i < 4; i++) {
        select_level_lights[i].prev = i > 0 ? &select_level_lights[i - 1] : NULL;
        select_level_lights[i].next = i < 3 ? &select_level_lights[i + 1] : NULL;
        select_level_lights[i].type = LIGHT_DIRECTIONAL;
        select_level_lights[i].pos.x = 0.0f;
        select_level_lights[i].pos.y = 0.0f;
        select_level_lights[i].pos.z = 0.0f;
        select_level_lights[i].dir.x = 0.0f;
        select_level_lights[i].dir.y = 1.0f;
        select_level_lights[i].dir.z = 0.0f;
        select_level_lights[i].color[0] = 0.3f;
        select_level_lights[i].color[1] = 0.3f;
        select_level_lights[i].color[2] = 0.3f;
        select_level_lights[i].radius = 0.0f;
        select_level_lights[i].angle = 1.0f;
    }
    select_level_lights[1].type = LIGHT_AMBIENT;
    select_level_lights[1].color[0] = 0.1f;
    select_level_lights[1].color[1] = 0.1f;
    select_level_lights[1].color[2] = 0.1f;
    select_level_lights[2].type = LIGHT_POINT;
    select_level_lights[2].color[0] = 1.0f;
    select_level_lights[2].color[1] = 1.0f;
    select_level_lights[2].color[2] = 1.8f;
    select_level_lights[2].pos.x = 0.0f;
    select_level_lights[2].pos.y = -8.0f;
    select_level_lights[2].pos.z = 0.0f;
    select_level_lights[2].radius = 55.0f;
    select_level_lights[3].type = LIGHT_POINT;
    select_level_lights[3].color[0] = 0.8f;
    select_level_lights[3].color[1] = 0.8f;
    select_level_lights[3].color[2] = 0.8f;
    select_level_lights[3].pos.x = 0.0f;
    select_level_lights[3].pos.y = 0.0f;
    select_level_lights[3].pos.z = 0.0f;
    select_level_lights[3].radius = 250.0f;

    bridge_level = l3d_LoadDatFile("frontend/bridge");
    if (bridge_level == NULL) {
        _assert("bridge_level != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 302);
    }
    i = 0;
    level_objs[i].Name = "+bridge";
    i++;
    level_objs[i].Name = "-console";
    i++;
    level_objs[i].Name = "-steps";
    i++;
    level_objs[i].Name = "-lights";
    i++;
    if (i != FRONT_MAX_OBJ) {
        _assert("i == FRONT_MAX_OBJ", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 310);
    }
    object_Init();
    object_LoadHMTAndHOB("frontend/bridge/bridge", NULL, 0, 0);
    for (i = 0; i < FRONT_MAX_OBJ; i++) {
        level_objs[i].Inst = object_CreateInstance(select_craft_GetModelName(level_objs[i].Name));
        if (level_objs[i].Inst == NULL) {
            _assert("level_objs[i].Inst != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 317);
        }
        hal_mtx_SetIdentity(&level_objs[i].Inst->parts[0].matrix);
        object_SetMeshFormat(level_objs[i].Inst, NULL, 0x14800000, 0);
        level_objs[i].LevelNode = l3d_FindInDat(bridge_level, level_objs[i].Name + 1);
        g = level_objs[i].LevelNode;
        if (g == NULL) {
            _assert("g != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 325);
        }
        level_objs[i].Pos = g->position;
        level_objs[i].Rot = &g->rotation;
        level_objs[i].Scale = g->scaling.x;
    }
    object_SetMeshFormat(level_objs[BRIDGE_OBJ_BRIDGE].Inst, NULL, HAL_MESH_NO_DEPTH_TEST, 0);

    fonts_LoadFX(false);
    fonts_LoadFont(select_level_layer_pool, 0, 10, 128);
    fonts_LoadFont(select_level_layer_pool, 2, 2, 128);
    fonts_LoadFont(select_level_layer_pool, 6, 1, 512);
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
    fonts_AddLayersToPool(0, 10);
    fonts_AddLayersToPool(2, 10);
    fonts_AddLayersToPool(6, 20);
    fonts_SetLayerColor(0, 0, select_level_text_color);
    fonts_SetLayerColor(0, 1, select_level_text_color);
    fonts_SetLayerColor(0, 2, select_level_prompt_color);
    fonts_SetLayerColor(0, 3, select_level_prompt_color);
    select_level_PrintLoadout(0, 0);
    select_level_name_fade =
        fonts_CreateFade(0, TextResource_GetText(curr_level), 16, 0, SCREEN_LEFT, 117);
    select_level_prompt_fade =
        fonts_CreateFade(0, TextResource_GetText(TEXT_SELECT_PROMPT), 16, 2, SCREEN_LEFT, -163);
    fonts_SetLayerColor(2, 0, select_level_text_color);
    fonts_Print(2, TextResource_GetText(55), 0, SCREEN_LEFT, 151);
    fonts_SetLayerColor(6, 0, select_level_green_color);
    select_level_glow = fonts_CreateGlow(6, 60, 0, -212, -95, 150, 1.35f);

    sprintf(jpeg_name, "level%d", curr_level);
    select_level_picture =
        backdrop_LoadJpeg(jpeg_name, HAL_FORMAT_RGB16, 64, 20, BACKDROP_ALPHA8, game_thread_id);
    select_level_picture_layer = backdrop_GetLayer(select_level_picture);
    select_level_picture_layer->flags |= 0x9000000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    select_level_glitch_layer = &select_level_glitch_layer_data;
    select_level_glitch_layer_data = *select_level_picture_layer;
    select_level_InitBeams();
    select_level_LoadShipImages(select_level_layer_pool);
    select_level_InitNameLayers(curr_level);
    layer_util_AddLayer(select_level_layer_pool, select_level_picture_layer, 10);
    layer_util_AddLayer(select_level_layer_pool, select_level_glitch_layer, 10);
    layer_util_SetLayerVisible(select_level_layer_pool, select_level_picture_layer, true);
    layer_util_SetLayerVisible(select_level_layer_pool, select_level_glitch_layer, true);
    select_level_ShowCraftIcons(select_level_layer_pool, curr_level);
    backdrop_Init(5);
    select_level_transition = HOLOGRAM_STEADY;
    select_level_state = BRIDGE_INIT;
}

/* Runs one frame of the bridge: reads the input, advances the screen and draws it. Returns
   BRIDGE_RUNNING until the fade at the end is over, then the number of the chosen level, or
   BRIDGE_CANCELLED. */
int __cdecl select_level_RunBridgeFrame(void)
{
    int result;

    select_level_dt = main_frontend_GetFrameTime();
    gsys_ReadInput();
    buttons_Poll();
    select_level_time += select_level_dt * 30.0f;
    FUN_00573d40();
    select_level_UpdateBriefing(select_level_dt);
    select_level_HandleInput();
    select_level_UpdateHologramFade();
    select_level_UpdateSpeech(select_level_dt);
    fonts_UpdateFade(select_level_name_fade, select_level_text_opacity, select_level_dt);
    fonts_UpdateFade(select_level_prompt_fade, select_level_text_opacity, select_level_dt);
    select_level_name_alpha += select_level_name_fade_dir * select_level_dt;
    if (select_level_name_alpha > 1.0f) {
        select_level_name_alpha = 1.0f;
    }
    if (select_level_name_alpha < 0.0f) {
        select_level_name_alpha = 0.0f;
    }
    select_level_UpdateNameLayers(curr_level, select_level_prev_level, select_level_name_alpha);
    fonts_SetLayerAlpha(2, 0, (uchar)(int)(select_level_text_opacity * 255.0f));
    select_level_UpdateHologram(select_level_dt);

    /* Each node goes to the head of the list, so the bridge itself comes first and the beams last. */
    level_view.nodes = NULL;
    select_level_UpdateBeams();
    level_objs[BRIDGE_OBJ_LIGHTS].Inst->parts[0].next = level_view.nodes;
    if (level_view.nodes != NULL) {
        level_objs[BRIDGE_OBJ_LIGHTS].Inst->parts[0].next->prev = &level_objs[BRIDGE_OBJ_LIGHTS].Inst->parts[0];
    }
    level_objs[BRIDGE_OBJ_LIGHTS].Inst->parts[0].prev = NULL;
    level_view.nodes = &level_objs[BRIDGE_OBJ_LIGHTS].Inst->parts[0];

    level_objs[BRIDGE_OBJ_CONSOLE].Inst->parts[0].next = level_view.nodes;
    if (level_view.nodes != NULL) {
        level_objs[BRIDGE_OBJ_CONSOLE].Inst->parts[0].next->prev = &level_objs[BRIDGE_OBJ_CONSOLE].Inst->parts[0];
    }
    level_objs[BRIDGE_OBJ_CONSOLE].Inst->parts[0].prev = NULL;
    level_view.nodes = &level_objs[BRIDGE_OBJ_CONSOLE].Inst->parts[0];

    level_objs[BRIDGE_OBJ_STEPS].Inst->parts[0].next = level_view.nodes;
    if (level_view.nodes != NULL) {
        level_objs[BRIDGE_OBJ_STEPS].Inst->parts[0].next->prev = &level_objs[BRIDGE_OBJ_STEPS].Inst->parts[0];
    }
    level_objs[BRIDGE_OBJ_STEPS].Inst->parts[0].prev = NULL;
    level_view.nodes = &level_objs[BRIDGE_OBJ_STEPS].Inst->parts[0];

    level_objs[BRIDGE_OBJ_BRIDGE].Inst->parts[0].next = level_view.nodes;
    if (level_view.nodes != NULL) {
        level_objs[BRIDGE_OBJ_BRIDGE].Inst->parts[0].next->prev = &level_objs[BRIDGE_OBJ_BRIDGE].Inst->parts[0];
    }
    level_objs[BRIDGE_OBJ_BRIDGE].Inst->parts[0].prev = NULL;
    level_view.nodes = &level_objs[BRIDGE_OBJ_BRIDGE].Inst->parts[0];

    hal_BeginFrame();
    level_view.front_layers = layer_util_LinkVisibleLayers(select_level_layer_pool);
    hal_DrawView(&level_view);
    hal_EndFrame();
    hal_RenderFrame();
    select_level_HandleCancel();
    if (backdrop_UpdateFade(select_level_layer_pool, &level_view, select_level_dt)) {
        if (select_level_result == BRIDGE_CANCELLED) {
            result = BRIDGE_CANCELLED;
        } else {
            result = select_level_result;
        }
        return result;
    }
    return BRIDGE_RUNNING;
}

/* Leaves the bridge: silences all sound and waits until the sound system is idle, waits for the
   renderer, ends the fade and frees the speech package. */
void __cdecl select_level_ExitBridge(void)
{
    sndSilence();
    while (!sndIsIdle()) {
    }
    hal_WaitIdle();
    backdrop_EndFade(select_level_layer_pool, &level_view);
    backdrop_Exit();
    SpeechFreePackage();
}

/* Advances the bridge by select_level_dt: opens and closes the hologram around a change of level,
   answers the player's buttons and places the camera. Left and right choose a level, accept goes on to
   its briefing and from there out of the screen with the level as the result, and any of
   SPEECH_BUTTONS shows or erases the level's quick briefing. */
void __cdecl select_level_HandleInput(void)
{
    hal_matrix mtx;
    byte load_id;
    float blend;
    uint vid;

    select_level_view_angle += select_level_dt * 5.0f;
    if (select_level_view_angle >= 360.0f) {
        select_level_view_angle -= 360.0f;
    }

    switch (select_level_transition) {
    case HOLOGRAM_STEADY:
        if (select_level_shown_level != curr_level) {
            vid = sndFXStart(FX_HOLOGRAM, 81, SND_PAN_CENTER);
            sndFXPitchBend(vid, 0);
            select_level_transition_time = 0.0f;
            select_level_transition = HOLOGRAM_CLOSING;
        }
        break;
    case HOLOGRAM_CLOSING:
        select_level_transition_time += select_level_dt * 1.2717f;
        if (select_level_transition_time > 1.0f) {
            select_level_transition_time = 1.0f;
        }
        select_level_hologram_open = 1.0f - math_utility_EaseInOut(select_level_transition_time);
        if (select_level_transition_time >= 1.0f) {
            if (select_level_confirmed == 1) {
                /* note: the transition stays at HOLOGRAM_CLOSING, so this runs again each frame. */
                if (!backdrop_IsFading()) {
                    select_level_StartExit();
                }
                select_level_state = BRIDGE_LEAVING;
                select_level_result = curr_level;
            } else {
                select_level_unread_byte = 0;
                select_level_transition = HOLOGRAM_LOADING;
                select_level_shown_level = curr_level;
                if (select_level_skip_reload == 0) {
                    sprintf(select_level_picture_name, "level%d", select_level_shown_level);
                    backdrop_StartReload(select_level_picture, select_level_picture_name);
                    select_level_ShowCraftIcons(select_level_layer_pool, select_level_shown_level);
                }
            }
        }
        break;
    case HOLOGRAM_LOADING:
        if (backdrop_GetFinishedLoad(&load_id) || select_level_skip_reload != 0) {
            sndFXPitchBend(sndFXStart(FX_HOLOGRAM, 81, SND_PAN_CENTER), 0x3000);
            select_level_transition_time = 0.0f;
            select_level_skip_reload = 0;
            select_level_transition = HOLOGRAM_OPENING;
        }
        break;
    case HOLOGRAM_OPENING:
        select_level_transition_time += select_level_dt * 1.2717f;
        if (select_level_transition_time > 1.0f) {
            select_level_transition_time = 1.0f;
        }
        blend = math_utility_EaseInOut(select_level_transition_time);
        select_level_hologram_open = blend;
        /* The first time, the camera moves in and the texts appear along with the hologram. */
        if (select_level_intro == 1) {
            select_level_light_y = math_utility_EaseInOut(select_level_transition_time) * -300.0f;
            select_level_text_opacity = blend;
            select_level_view_pitch = (1.0f - blend) * -8.0f + blend * -1.6f;
            select_level_view_y = (1.0f - blend) * -6.1f + blend * -3.6f;
            select_level_view_z = (1.0f - blend) * -43.0f + blend * -36.5f;
        }
        if (select_level_transition_time == 1.0f) {
            if (select_level_intro == 1) {
                /* Takes the last light, the one that moved, off the list. */
                select_level_lights[2].next = NULL;
                object_SetMeshFormat(level_objs[BRIDGE_OBJ_STEPS].Inst, NULL, 0x20000000, 0);
                object_SetMeshFormat(level_objs[BRIDGE_OBJ_LIGHTS].Inst, NULL, 0x20000000, 0);
                object_UncacheInstance(level_objs[BRIDGE_OBJ_STEPS].Inst);
                object_UncacheInstance(level_objs[BRIDGE_OBJ_LIGHTS].Inst);
                FUN_00573d40();
                select_level_intro = 0;
            }
            select_level_transition_time = 0.0f;
            select_level_state = select_level_in_briefing == 1 ? BRIDGE_BRIEFING : BRIDGE_SELECT;
            select_level_speech_queued = 0;
            select_level_transition = HOLOGRAM_STEADY;
        }
        break;
    }

    if ((select_level_state == BRIDGE_SELECT || select_level_state == BRIDGE_BRIEFING) &&
        select_level_transition == HOLOGRAM_STEADY && select_level_hologram_fade_dir == 0 &&
        ((buttons_GetPressed(select_level_player) & SPEECH_BUTTONS) != 0 || select_level_restart_glow != 0)) {
        select_level_restart_glow = 0;
        if (select_level_briefing_shown == 0) {
            if (fonts_IsGlowIdle(select_level_glow)) {
                select_level_briefing_shown = 1;
                fonts_SetFormat(FONTS_FORMAT_LEFT | FONTS_FORMAT_WRAP, 0, 424);
                fonts_StartGlow(select_level_glow, TextResource_GetText(curr_level + TEXT_QUICK_BRIEFINGS), 8);
                fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
                select_level_hologram_fade_dir = -1;
            }
        } else {
            /* select_level_briefing_shown is cleared once the hologram has faded in again. */
            fonts_EraseGlow(select_level_glow);
            if (select_level_glow_voice != SND_ID_ERROR) {
                sndFXKeyOff(select_level_glow_voice);
                select_level_glow_voice = SND_ID_ERROR;
            }
            select_level_fade_in_pending = 1;
            select_level_speech_queued = 1;
            select_level_speech_timer = -10.0f;
        }
    }

    switch (select_level_state) {
    case BRIDGE_INIT:
        select_level_state_time = 0.0f;
        select_level_view_bob = 0.0f;
        select_level_light_y = 0.0f;
        select_level_intro = 1;
        select_level_confirmed = 0;
        select_level_hologram_open = 0.0f;
        select_level_unread_int = 0;
        select_level_text_opacity = 0.0f;
        select_level_glitch_timer = 5.0f;
        select_level_view_pitch = -8.0f;
        select_level_view_y = -6.1f;
        select_level_view_z = -43.0f;
        select_level_state = BRIDGE_WAIT;
        select_level_skip_reload = 0;
        select_level_restart_glow = 0;
        select_level_picture_alpha = 0.8f;
        /* fall through */
    case BRIDGE_WAIT:
        select_level_state_time += select_level_dt;
        if (select_level_state_time >= 0.5f) {
            select_level_state_time = 0.0f;
            select_level_state = BRIDGE_SELECT;
            select_level_transition_time = 0.0f;
            select_level_transition = HOLOGRAM_OPENING;
            vid = sndFXStart(FX_HOLOGRAM, 81, SND_PAN_CENTER);
            sndFXPitchBend(vid, 0x3000);
            select_level_name_fade_dir = 1.0f;
        }
        break;
    case BRIDGE_SELECT:
        select_level_state_time += select_level_dt;
        select_level_view_bob = select_level_state_time / 5.0f;
        if (select_level_view_bob >= 0.3f) {
            select_level_view_bob = 0.3f;
        }
        if ((buttons_GetPressed(select_level_player) & BUTTONS_LEFT) != 0) {
            select_level_prev_level = curr_level;
            if (curr_level > 0) {
                curr_level--;
            }
        } else if ((buttons_GetPressed(select_level_player) & BUTTONS_RIGHT) != 0) {
            select_level_prev_level = curr_level;
            if (((1 << (curr_level + 1)) & select_level_selectable_levels) != 0) {
                curr_level++;
            }
        } else {
            if ((buttons_GetPressed(select_level_player) & BUTTONS_ACCEPT) != 0 &&
                !fonts_IsFading(select_level_prompt_fade) && select_level_transition == HOLOGRAM_STEADY) {
                if (select_level_briefing_shown != 0) {
                    fonts_EraseGlow(select_level_glow);
                    if (select_level_glow_voice != SND_ID_ERROR) {
                        sndFXKeyOff(select_level_glow_voice);
                        select_level_glow_voice = SND_ID_ERROR;
                    }
                    select_level_briefing_shown = 0;
                    select_level_fade_in_pending = 1;
                }
                sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                fonts_SetFadeText(select_level_prompt_fade, TextResource_GetText(TEXT_BRIEFING_PROMPT));
                select_level_PrintLoadout(curr_level, 0);
                select_level_ShowCraftIcons(select_level_layer_pool, curr_level);
                select_level_name_fade_dir = -1.0f;
                select_level_state = BRIDGE_BRIEFING;
                select_level_in_briefing = 1;
            }
            break;
        }
        if (select_level_prev_level != curr_level) {
            sndFXStart(FX_HANGAR_MOVE, 100, SND_PAN_CENTER);
            fonts_SetFadeText(select_level_name_fade, TextResource_GetText(curr_level));
            if (select_level_speech != NULL) {
                queue_Stop(select_level_speech);
            }
            select_level_speech_timer = 1.0f;
            if (select_level_briefing_shown != 0) {
                fonts_EraseGlow(select_level_glow);
                if (select_level_glow_voice != SND_ID_ERROR) {
                    sndFXKeyOff(select_level_glow_voice);
                    select_level_glow_voice = SND_ID_ERROR;
                }
                select_level_briefing_shown = 0;
                select_level_fade_in_pending = 1;
                select_level_restart_glow = 1;
            }
        }
        break;
    case BRIDGE_BRIEFING:
        if ((buttons_GetPressed(select_level_player) & BUTTONS_ACCEPT) != 0 &&
            !fonts_IsFading(select_level_prompt_fade) && select_level_confirmed == 0) {
            if (select_level_briefing_shown != 0) {
                fonts_EraseGlow(select_level_glow);
                if (select_level_glow_voice != SND_ID_ERROR) {
                    sndFXKeyOff(select_level_glow_voice);
                    select_level_glow_voice = SND_ID_ERROR;
                }
                select_level_briefing_shown = 0;
                select_level_fade_in_pending = 1;
            }
            sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
            sndSeqVolume(0, 1000, select_level_seq_id, SND_SEQVOL_STOP);
            sndVolume(0, 1000, SND_FX_VOLGROUPS);
            /* No level is NO_LEVEL, so the hologram closes, and then the exit starts. */
            select_level_confirmed = 1;
            select_level_skip_reload = 1;
            select_level_shown_level = NO_LEVEL;
            select_level_state = BRIDGE_LEAVING;
        }
        break;
    case BRIDGE_LEAVING:
        break;
    default:
        _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 741);
        break;
    }

    hal_mtx_SetIdentity(&mtx);
    hal_mtx_RotateX(&mtx, select_level_view_pitch);
    hal_mtx_Translate(
        &mtx, 0.0f, select_level_view_y,
        (float)(select_level_view_z + sin(select_level_time / 10.0f) * select_level_view_bob * 0.1f + 0.2f));
    hal_mtx_RotateY(&mtx, select_level_view_angle);
    hal_mtx_Invert(&level_view.matrix, &mtx);
}

/* Places the hologram's seven light beams for this frame and puts them at the head of level_view's
   nodes: beam 0, which widens as the hologram opens, beams 1 to 3, which get a random length and tilt
   each frame, and beams 4 to 6, which grow with the hologram at three fixed places around it. */
void __cdecl select_level_UpdateBeams(void)
{
    float angles[3] = {-67.0f, 9.37f, 82.82f};
    hal_vec3 pos[3] = {{-11.31f, 3.39f, 4.71f}, {-1.47f, 3.39f, -12.15f}, {12.27f, 3.39f, 1.59f}};
    hal_vec3 y_axis = {0.0f, 1.0f, 0.0f};
    hal_vec3 to_center;
    hal_vec3 axis;
    hal_quat q;
    uchar i;

    hal_mtx_SetScale(&select_level_beams[0].Node.matrix,
                     math_utility_EaseInOut(select_level_hologram_open) * 11.0f + 1.0f, 4.0f, 8.0f);
    hal_mtx_RotateY(&select_level_beams[0].Node.matrix, select_level_view_angle);
    hal_mtx_Translate(&select_level_beams[0].Node.matrix, 0.0f, 5.8f, 0.0f);
    select_level_beams[0].TriColors[2].a = (uchar)(int)(sin(select_level_hologram_time / 8.0f) * 100.0 + 155.0);
    select_level_beams[0].Mesh.format |= HAL_MESH_DYNAMIC;
    select_level_beams[0].Node.next = level_view.nodes;
    if (select_level_beams[0].Node.next != NULL) {
        select_level_beams[0].Node.next->prev = &select_level_beams[0].Node;
    }
    select_level_beams[0].Node.prev = NULL;
    level_view.nodes = &select_level_beams[0].Node;

    for (i = 1; i < 4; i++) {
        hal_mtx_SetScale(&select_level_beams[i].Node.matrix, 0.2f,
                         (1.0f - select_level_hologram_open) * 4.0f + 2.5f + (float)(rand() & 0x1f) / 64.0f,
                         8.0f);
        hal_mtx_RotateZ(&select_level_beams[i].Node.matrix,
                        (select_level_hologram_open * 0.9f + 0.1f) * (float)((rand() & 0x7f) - 64) / 1.3f);
        hal_mtx_RotateY(&select_level_beams[i].Node.matrix, select_level_view_angle);
        hal_mtx_Translate(&select_level_beams[i].Node.matrix, 0.0f, 5.8f, 0.0f);
        select_level_beams[i].Mesh.format |= HAL_MESH_DYNAMIC;
        select_level_beams[i].Node.next = level_view.nodes;
        if (level_view.nodes != NULL) {
            select_level_beams[i].Node.next->prev = &select_level_beams[i].Node;
        }
        select_level_beams[i].Node.prev = NULL;
        level_view.nodes = &select_level_beams[i].Node;
    }

    for (i = 4; i < 7; i++) {
        hal_mtx_SetScale(&select_level_beams[i].Node.matrix, 8.0f * select_level_hologram_open + 0.1f,
                         8.0f * select_level_hologram_open + 0.1f, 8.0f * select_level_hologram_open + 0.1f);
        hal_mtx_RotateY(&select_level_beams[i].Node.matrix, angles[i - 4]);
        to_center.x = -pos[i - 4].x;
        to_center.y = -pos[i - 4].y;
        to_center.z = -pos[i - 4].z;
        hal_vec_Cross(&axis, &to_center, &y_axis);
        hal_quat_SetAxisAngleNormalized(&q, &axis, 40.0f);
        hal_mtx_RotateQuat(&select_level_beams[i].Node.matrix, &q);
        hal_mtx_Translate(&select_level_beams[i].Node.matrix, pos[i - 4].x, pos[i - 4].y, pos[i - 4].z);
        select_level_beams[i].TriColors[2].a = (uchar)(int)(sin(select_level_hologram_time / 8.0f) * 40.0 + 95.0);
        select_level_beams[i].Mesh.format |= HAL_MESH_DYNAMIC;
        select_level_beams[i].Node.next = level_view.nodes;
        if (level_view.nodes != NULL) {
            select_level_beams[i].Node.next->prev = &select_level_beams[i].Node;
        }
        select_level_beams[i].Node.prev = NULL;
        level_view.nodes = &select_level_beams[i].Node;
    }
}

/* Answers the cancel button, which counts only while a level is chosen or briefed and the hologram
   neither moves nor fades: from the briefing it goes back to the choice of a level, from there it
   starts the exit with the result BRIDGE_CANCELLED, unless one is under way.
   select_level_force_cancel would do the same in any state, without the button, but nothing sets it.
   Nothing happens while the prompt is fading. */
void __cdecl select_level_HandleCancel(void)
{
    bool cancel;

    cancel = false;
    if ((select_level_state == BRIDGE_SELECT || select_level_state == BRIDGE_BRIEFING) &&
        select_level_transition == HOLOGRAM_STEADY && select_level_hologram_fade_dir == 0 &&
        (buttons_GetPressed(select_level_player) & BUTTON_CANCEL) != 0 && select_level_force_cancel == 0) {
        cancel = true;
    }
    if ((cancel || select_level_force_cancel != 0) && !fonts_IsFading(select_level_prompt_fade)) {
        if (select_level_briefing_shown != 0) {
            fonts_EraseGlow(select_level_glow);
            if (select_level_glow_voice != SND_ID_ERROR) {
                sndFXKeyOff(select_level_glow_voice);
                select_level_glow_voice = SND_ID_ERROR;
            }
            select_level_briefing_shown = 0;
            select_level_fade_in_pending = 1;
        }
        if (select_level_in_briefing == 1) {
            fonts_SetFadeText(select_level_prompt_fade, TextResource_GetText(TEXT_SELECT_PROMPT));
            sndFXStart(FX_HANGAR_REFUSE, 95, SND_PAN_CENTER);
            select_level_state = BRIDGE_SELECT;
            select_level_name_fade_dir = 1.0f;
            select_level_in_briefing = 0;
        } else if (!backdrop_IsFading()) {
            select_level_StartExit();
            select_level_state = BRIDGE_LEAVING;
            select_level_transition = HOLOGRAM_STEADY;
            select_level_result = BRIDGE_CANCELLED;
        }
    }
}

/* Starts the way out: fades the song and the effects out over 400 ms, stops the spoken briefing if one
   is there, and starts the screen's fade, whose end select_level_RunBridgeFrame waits for. */
void __cdecl select_level_StartExit(void)
{
    sndSeqVolume(0, 400, select_level_seq_id, SND_SEQVOL_STOP);
    sndVolume(0, 400, SND_FX_VOLGROUPS);
    if (select_level_speech != NULL) {
        queue_Stop(select_level_speech);
    }
    object_SetMeshFormat(level_objs[BRIDGE_OBJ_STEPS].Inst, NULL, 0x10000000, 0);
    object_SetMeshFormat(level_objs[BRIDGE_OBJ_LIGHTS].Inst, NULL, 0x10000000, 0);
    object_UncacheInstance(level_objs[BRIDGE_OBJ_STEPS].Inst);
    object_UncacheInstance(level_objs[BRIDGE_OBJ_LIGHTS].Inst);
    FUN_00573d40();
    backdrop_StartFade(select_level_layer_pool, &level_view, 24.0f);
}

/* Moves select_level_hologram_fade by select_level_dt in the direction select_level_hologram_fade_dir
   gives: at -1 down to 0.3, at 1 up to 1. The call that finds it there clears the direction, and at 1
   select_level_briefing_shown too. A pending fade-in starts once the quick briefing's text is neither
   typed nor erased any more. */
void __cdecl select_level_UpdateHologramFade(void)
{
    if (select_level_fade_in_pending != 0 && fonts_IsGlowIdle(select_level_glow)) {
        select_level_hologram_fade_dir = 1;
        select_level_fade_in_pending = 0;
    }
    if (select_level_hologram_fade_dir == -1) {
        if (select_level_hologram_fade <= 0.3f) {
            select_level_hologram_fade = 0.3f;
            select_level_hologram_fade_dir = 0;
        } else {
            select_level_hologram_fade -= select_level_dt;
            if (select_level_hologram_fade <= 0.0f) {
                select_level_hologram_fade = 0.0f;
            }
        }
    } else if (select_level_hologram_fade_dir == 1) {
        if (select_level_hologram_fade >= 1.0f) {
            select_level_hologram_fade = 1.0f;
            select_level_hologram_fade_dir = 0;
            select_level_briefing_shown = 0;
        } else {
            select_level_hologram_fade += select_level_dt;
            if (select_level_hologram_fade >= 1.0f) {
                select_level_hologram_fade = 1.0f;
            }
        }
    }
}

#ifndef EFFECT_MESH_FORMAT
/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif
/* a beam's triangle takes 8 dwords; its vertex indices start at dword 3, its colours at dword 5 */
#ifndef BEAM_FACE_MODE
#define BEAM_FACE_MODE 0x80c5000
#endif

#ifndef FONTS_GLOW_TYPING_STARTED
#define FONTS_GLOW_TYPING_STARTED 1
#endif
#ifndef FONTS_GLOW_TYPED
#define FONTS_GLOW_TYPED 2
#endif
#ifndef FONTS_GLOW_ERASE_STARTED
#define FONTS_GLOW_ERASE_STARTED 3
#endif
#ifndef FONTS_GLOW_LINE_ERASED
#define FONTS_GLOW_LINE_ERASED 4
#endif

#ifndef FX_HOLOGRAM_GLITCH
#define FX_HOLOGRAM_GLITCH 45
#endif
#ifndef FX_GLOW_ERASE_LINE
#define FX_GLOW_ERASE_LINE 66
#endif
#ifndef FX_GLOW_TYPING
#define FX_GLOW_TYPING 67
#endif
#ifndef SPEECH_IDS_END
#define SPEECH_IDS_END 0xffff
#endif
#ifndef SPEECH_LEVEL_BRIEFINGS
#define SPEECH_LEVEL_BRIEFINGS 633 /* the clip of level 0; the other levels' follow */
#endif
#ifndef TEXT_UPGRADE_WORD
#define TEXT_UPGRADE_WORD 75 /* the word put before the name of what was upgraded */
#endif

/* game_state.Options */
#ifndef OPTION_LASER_UPGRADE
#define OPTION_LASER_UPGRADE 0x400
#endif
#ifndef OPTION_SHIELD_UPGRADE
#define OPTION_SHIELD_UPGRADE 0x20000
#endif

/* Sets up the frame's hologram, dt seconds after the last one: the pulsing colour of light 2 and the
   height of light 3; the colour, place, size and opacity of the level's picture and of its copy, which
   always shakes a little; the images of the level's craft, which show in the briefing only; and the
   opacity of the loadout text. While a glitch lasts, the copy and the craft's images are drawn larger,
   by another random amount in each frame. The picture fades to
   PICTURE_ALPHA_MIN in the briefing and back to PICTURE_ALPHA_MAX outside it. The bridge's objects are
   compiled anew each time they are drawn, except while a picture loads and on the way out. */
void __cdecl select_level_UpdateHologram(float dt)
{
    float intensity;
    float flicker;
    float base_scale;
    float scale_x;
    float scale_y;
    float picture_alpha;
    float ship_alpha;
    float text_alpha;
    float fade;
    uint i;

    select_level_picture_layer->a = 210;
    select_level_glitch_layer->a = 140;
    if (select_level_state == BRIDGE_SELECT || select_level_state == BRIDGE_BRIEFING) {
        /* a glitch lasts while the timer is below 0 */
        select_level_glitch_timer -= dt;
        if (select_level_glitch_timer < 0.0f) {
            if (select_level_glitch_timer + dt >= 0.0f) {
                sndFXStart(FX_HOLOGRAM_GLITCH, 80, SND_PAN_CENTER);
            }
            select_level_glitch_layer->a = (uchar)(rand() % 63 + 80);
            if (select_level_glitch_timer < -0.4f) {
                select_level_glitch_timer = (float)(rand() & 7) + 2.0f;
            }
        }
    }

    intensity = (float)(sin(select_level_hologram_time / 8.0f) * 0.3f + 0.6f);
    if ((select_level_transition == HOLOGRAM_CLOSING || select_level_transition == HOLOGRAM_OPENING ||
         select_level_transition == HOLOGRAM_LOADING)
        && select_level_state != BRIDGE_LEAVING) {
        intensity *= select_level_hologram_open;
    }
    select_level_lights[2].color[0] = intensity * 0.25f;
    select_level_lights[2].color[1] = intensity * 0.4f;
    select_level_lights[2].color[2] = intensity;
    select_level_lights[3].pos.y = select_level_light_y;
    if (select_level_transition != HOLOGRAM_LOADING && select_level_state != BRIDGE_LEAVING) {
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_BRIDGE].Inst, NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_CONSOLE].Inst, NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_STEPS].Inst, NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_LIGHTS].Inst, NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);
        select_level_hologram_time += dt * 30.0f;
    } else {
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_BRIDGE].Inst, NULL, 0, HAL_MESH_DYNAMIC);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_CONSOLE].Inst, NULL, 0, HAL_MESH_DYNAMIC);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_STEPS].Inst, NULL, 0, HAL_MESH_DYNAMIC);
        object_SetMeshFormat(level_objs[BRIDGE_OBJ_LIGHTS].Inst, NULL, 0, HAL_MESH_DYNAMIC);
    }

    flicker = (float)sin(select_level_time / 3.0f);
    base_scale = (math_utility_EaseInOut(select_level_hologram_open) * 0.85f + 0.15f) * 0.9f;
    select_level_picture_layer->r = (uchar)(flicker * 24.0f + 200.0f);
    select_level_picture_layer->g = (uchar)(flicker * 24.0f + 200.0f);
    select_level_picture_layer->b = (uchar)(flicker * 25.0f + 230.0f);
    scale_x = (float)(sin(select_level_time / 13.0f) * 0.03f + base_scale);
    scale_y = (float)(sin(select_level_time / 19.0f) * 0.03f + base_scale);
    select_level_picture_layer->x = -160.0f * scale_x;
    select_level_picture_layer->y = -105.0f * scale_y - 45.0f;
    select_level_picture_layer->scale_x = scale_x;
    select_level_picture_layer->scale_y = scale_y;

    if (select_level_glitch_timer < 0.0f) {
        scale_x += (float)(rand() & 15) / 100.0f;
        scale_y += (float)(rand() & 15) / 100.0f;
        flicker = (float)(rand() & 15) / 15.0f;
    }
    select_level_glitch_layer->r = (uchar)(flicker * 25.0f + 230.0f);
    select_level_glitch_layer->b = (uchar)(flicker * 24.0f + 200.0f);
    select_level_glitch_layer->g = (uchar)(flicker * 24.0f + 200.0f);
    select_level_glitch_layer->x = -160.0f * scale_x + (float)(rand() & 3);
    select_level_glitch_layer->y = -105.0f * scale_y - 45.0f + (float)(rand() & 1);
    select_level_glitch_layer->scale_x = scale_x;
    select_level_glitch_layer->scale_y = scale_y;

    if (select_level_in_briefing == 1) {
        if (select_level_picture_alpha > PICTURE_ALPHA_MIN) {
            select_level_picture_alpha -= dt;
            if (select_level_picture_alpha < PICTURE_ALPHA_MIN) {
                select_level_picture_alpha = PICTURE_ALPHA_MIN;
            }
        }
    } else if (select_level_picture_alpha < PICTURE_ALPHA_MAX) {
        select_level_picture_alpha += dt;
        if (select_level_picture_alpha > PICTURE_ALPHA_MAX) {
            select_level_picture_alpha = PICTURE_ALPHA_MAX;
        }
    }
    picture_alpha = select_level_picture_alpha;
    select_level_picture_layer->a = (uchar)((float)select_level_picture_layer->a * select_level_hologram_open
                                            * math_utility_EaseInOut(select_level_hologram_fade) * picture_alpha);
    select_level_glitch_layer->a = (uchar)((float)select_level_glitch_layer->a * select_level_hologram_open
                                           * math_utility_EaseInOut(select_level_hologram_fade) * picture_alpha);

    /* note: nothing reads this value, both branches below set another */
    ship_alpha = select_level_hologram_fade * 2.0f > 1.0f ? 1.0f : select_level_hologram_fade * 2.0f;
    if (select_level_in_briefing != 1) {
        ship_alpha = 0.0f;
    } else {
        ship_alpha = 245.0f * select_level_hologram_open * select_level_hologram_fade;
        if (select_level_glitch_timer < 0.0f) {
            ship_alpha = (float)(rand() % 63 + 80) * select_level_hologram_open;
        }
    }
    for (i = 0; i < NUM_CRAFT_TYPES; i++) {
        if (main_frontend_GetLevelCraftMask(curr_level) & ~(1 << CRAFT_NABOO) & (1 << i)) {
            /* an image is 64 pixels wide and high, and is scaled about its centre */
            ship_layers[i].a = (uchar)ship_alpha;
            ship_layers[i].scale_x = scale_x * select_level_ship_scale_x[i];
            ship_layers[i].scale_y = scale_y * select_level_ship_scale_y[i];
            ship_layers[i].x = (float)select_level_icon_pos[i].x - (ship_layers[i].scale_x * 64.0f - 64.0f) / 2.0f;
            ship_layers[i].y = (float)select_level_icon_pos[i].y - (ship_layers[i].scale_y * 64.0f - 64.0f) / 2.0f;
            layer_util_SetLayerVisible(select_level_layer_pool, &ship_layers[i], ship_alpha != 0.0f);
        }
    }

    /* the loadout text comes as the picture goes */
    text_alpha = 1.0f - (select_level_picture_alpha - PICTURE_ALPHA_MIN) * (1.0f / 0.71f);
    if (text_alpha < 0.0f) {
        text_alpha = 0.0f;
    }
    if (text_alpha > 1.0f) {
        text_alpha = 1.0f;
    }
    if (select_level_state == BRIDGE_LEAVING) {
        text_alpha *= select_level_hologram_open;
    }
    fade = (select_level_hologram_fade - 0.3f) * (1.0f / 0.7f);
    if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (fade > 1.0f) {
        fade = 1.0f;
    }
    text_alpha *= fade;
    fonts_SetLayerAlpha(2, 1, (uchar)(text_alpha * 255.0f));
}

/* Builds the hologram's seven light beams: each is a node with a mesh of one triangle, its tip at the
   origin and its base at y -2, with a colour for each corner. The first beam, the next three and the
   last three have colours of their own. The nodes' matrices are not set. */
void __cdecl select_level_InitBeams(void)
{
    select_level_beam *beam;
    hal_vec3 *verts;
    uint i;
    uint j;

    for (i = 0; i < NUM_BEAMS; i++) {
        beam = &select_level_beams[i];
        beam->Node.child = NULL;
        beam->Node.parent = NULL;
        beam->Node.prev = NULL;
        beam->Node.next = NULL;
        beam->Node.meshes = &beam->Mesh;
        beam->Node.field_0x14 = 0;
        beam->Mesh.prev = NULL;
        beam->Mesh.next = NULL;
        beam->Mesh.instance_of = NULL;
        beam->Mesh.format = EFFECT_MESH_FORMAT | HAL_MESH_CACHE | HAL_MESH_FLOAT_VERTICES;
        beam->Mesh.fixed_depth = 0.0f;
        beam->Mesh.lights = NULL;
        beam->Mesh.vertex_num = 3;
        beam->Mesh.num_normals = 0;
        beam->Mesh.list.face = &beam->Group;
        beam->Mesh.vertices = beam->Verts;
        beam->Mesh.normals = NULL;
        hal_InitMesh(&beam->Mesh);
        beam->Group.prev = NULL;
        beam->Group.next = NULL;
        beam->Group.faces = &beam->TriFlags;
        beam->Group.face_num = 1;
        beam->TriFlags = HAL_FACE_VERTEX_COLORS;
        beam->TriMode = BEAM_FACE_MODE;
        beam->TriMaterial = 0;
        beam->TriFlags |= HAL_FACE_DOUBLE_SIDED | HAL_FACE_TRANSPARENT;
        beam->TriMaterial = 0;
        for (j = 0; j < 3; j++) {
            beam->TriVerts[j] = (ushort)j;
        }
        if (i == 0) {
            beam->TriColors[0].r = 180;
            beam->TriColors[0].g = 180;
            beam->TriColors[0].b = 245;
            beam->TriColors[0].a = 0;
            beam->TriColors[1].r = 180;
            beam->TriColors[1].g = 180;
            beam->TriColors[1].b = 245;
            beam->TriColors[1].a = 0;
            beam->TriColors[2].r = 0;
            beam->TriColors[2].g = 0;
            beam->TriColors[2].b = 160;
            beam->TriColors[2].a = 0;
        } else if (i < 4) {
            beam->TriColors[0].r = 255;
            beam->TriColors[0].g = 255;
            beam->TriColors[0].b = 255;
            beam->TriColors[0].a = 0;
            beam->TriColors[1].r = 255;
            beam->TriColors[1].g = 255;
            beam->TriColors[1].b = 255;
            beam->TriColors[1].a = 0;
            beam->TriColors[2].r = 80;
            beam->TriColors[2].g = 80;
            beam->TriColors[2].b = 255;
            beam->TriColors[2].a = 200;
        } else {
            beam->TriColors[0].r = 0;
            beam->TriColors[0].g = 0;
            beam->TriColors[0].b = 55;
            beam->TriColors[0].a = 0;
            beam->TriColors[1].r = 0;
            beam->TriColors[1].g = 0;
            beam->TriColors[1].b = 55;
            beam->TriColors[1].a = 0;
            beam->TriColors[2].r = 30;
            beam->TriColors[2].g = 30;
            beam->TriColors[2].b = 225;
            beam->TriColors[2].a = 155;
        }
        verts = beam->Mesh.vertices;
        verts[0].x = 1.0f;
        verts[0].y = -2.0f;
        verts[0].z = 0.0f;
        verts[1].x = -1.0f;
        verts[1].y = -2.0f;
        verts[1].z = 0.0f;
        verts[2].x = 0.0f;
        verts[2].y = 0.0f;
        verts[2].z = 0.0f;
    }
}

/* Loads the blueprint image of every craft, makes a material of each and a layer of one tile that shows
   it, and puts the layers into pool, hidden. The last craft has no blueprint of its own and takes the
   X-wing's. */
void __cdecl select_level_LoadShipImages(layer_pool *pool)
{
    char *craft_names[NUM_CRAFT_TYPES] = {"xwing",  "ywing",       "awing", "vwing", "speeder",
                                          "falcon", "interceptor", "t16",   "xwing"};
    char res_name[32];
    hal_material_desc desc;
    hal_tex_info *tex;
    hal_helper_image *tmp;
    uint i;

    for (i = 0; i < NUM_CRAFT_TYPES; i++) {
        sprintf(res_name, "blueprints/%s", craft_names[i]);
        tmp = data_LoadResource(res_name);
        if (tmp == NULL) {
            _assert("tmp", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c", 1144);
        }
        tex = &tmp->info;
        hal_helper_RelocateTexInfo(tex, (int)tex);
        desc.flags = HAL_MATERIAL_TEXTURED;
        strcpy(desc.name, tex->name);
        tex->format = HAL_FORMAT_VALUE_ALPHA | HAL_FORMAT_GREY4;
        ShipImages[i] = hal_CreateMaterial(&desc, tex, true);
        if (ShipImages[i] == HAL_MATERR) {
            _assert("ShipImages[i] != HAL_MATERR", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\select_level.c",
                    1155);
        }
        memset(&ship_layers[i], 0, sizeof(layer));
        ship_layers[i].map = &ShipImages[i];
        ship_layers[i].height = 1;
        ship_layers[i].width = 1;
        ship_layers[i].scale_x = select_level_ship_scale_x[i];
        ship_layers[i].scale_y = select_level_ship_scale_y[i];
        ship_layers[i].flags = LAYER_COLORED | LAYER_TRANSLUCENT;
        ship_layers[i].r = 0;
        ship_layers[i].g = 0;
        ship_layers[i].b = 0;
        ship_layers[i].a = 255;
        layer_util_AddLayer(pool, &ship_layers[i], 10);
        gsys_free(tmp);
    }
}

/* Lays out the images of the craft that level can be flown with, in the arrangement for their number,
   and shows them and hides the others; the Naboo starfighter is never among them. Those the player may
   fly now are green, the rest have the colour of a locked craft. The places, cut to whole numbers, are
   kept in select_level_icon_pos: each is the corner of the unscaled image, from which
   select_level_UpdateHologram works out the scaled one's. pool has to be the one that holds the
   layers. */
void __cdecl select_level_ShowCraftIcons(layer_pool *pool, byte level)
{
    uint unlocked_mask;
    uint level_mask;
    int count;
    int pos;
    uint i;
    BYTE *color;

    unlocked_mask = main_frontend_GetUnlockedCraftMask(level) & ~(1 << CRAFT_NABOO);
    level_mask = main_frontend_GetLevelCraftMask(level) & ~(1 << CRAFT_NABOO);
    count = 0;
    for (i = 0; i < NUM_CRAFT_TYPES; i++) {
        if (level_mask & (1 << i)) {
            count++;
        }
    }
    pos = 0;
    for (i = 0; i < NUM_CRAFT_TYPES; i++) {
        if (level_mask & (1 << i)) {
            ship_layers[i].x =
                ((float)select_level_icon_layouts[count - 1][pos].x / 1.5f - 32.0f) * 640.0f / 512.0f;
            select_level_icon_pos[i].x = (short)ship_layers[i].x;
            ship_layers[i].y =
                ((float)select_level_icon_layouts[count - 1][pos].y / 1.1f - 75.0f) * 340.0f / 340.0f;
            select_level_icon_pos[i].y = (short)ship_layers[i].y;
            pos++;
        }
        color = (unlocked_mask & (1 << i)) ? select_level_green_color : select_level_craft_locked_color;
        ship_layers[i].r = color[0];
        ship_layers[i].g = color[1];
        ship_layers[i].b = color[2];
        ship_layers[i].a = color[3];
        layer_util_SetLayerVisible(pool, &ship_layers[i], (level_mask & (1 << i)) != 0);
    }
}

/* Advances the spoken briefing by dt seconds and forgets its queue when it is over. Does nothing while
   there is none. */
void __cdecl select_level_UpdateSpeech(float dt)
{
    if (select_level_speech != NULL) {
        if (queue_Update(select_level_speech, dt) == true) {
            select_level_speech = NULL;
        }
    }
}

/* Prints the two lines of the loadout into layer 1 of font 2, at y -3 where level can be flown with one
   craft only, the Naboo starfighter not counted, and at y -48 elsewhere. The word for an upgrade goes
   before text 77, the lasers', where the player has their upgrade, and before text 76, the shield's,
   where he has that one. unused is not read. */
void __cdecl select_level_PrintLoadout(byte level, int unused)
{
    char line[256];
    uint level_mask;
    int count;
    char *label;
    char *upgrade;
    char *name;
    short y;
    byte i;

    count = 0;
    level_mask = main_frontend_GetLevelCraftMask(level) & ~(1 << CRAFT_NABOO);
    for (i = 0; i < NUM_CRAFT_TYPES; i++) {
        if (level_mask & (1 << i)) {
            count++;
        }
    }

    upgrade = (current_game.Options[0] & OPTION_LASER_UPGRADE) ? TextResource_GetText(TEXT_UPGRADE_WORD) : "";
    label = TextResource_GetText(72);
    sprintf(line, "%s%s", label, upgrade);
    label = TextResource_GetText(74);
    name = TextResource_GetText(77);
    sprintf(line + strlen(line), "%s\n%s", name, label);
    upgrade = (current_game.Options[0] & OPTION_SHIELD_UPGRADE) ? TextResource_GetText(TEXT_UPGRADE_WORD) : "";
    name = TextResource_GetText(76);
    sprintf(line + strlen(line), "%s%s", upgrade, name);

    y = count != 1 ? -48 : -3;
    fonts_Print(2, line, 1, SCREEN_LEFT, y);
    fonts_SetLayerColor(2, 1, select_level_text_color);
}

/* Advances the briefing's typewriter text by dt seconds, with sounds while it is typed and erased, and
   starts the spoken briefing of curr_level where there is none: when the text begins to be typed, or
   without the text when select_level_speech_timer, which runs only while the hologram stands, has gone
   below 0 and select_level_speech_queued is not set, but not on the way out. Erasing the text ends the
   spoken briefing early. */
void __cdecl select_level_UpdateBriefing(float dt)
{
    ushort ids[2] = {0, SPEECH_IDS_END};

    switch (fonts_UpdateGlow(select_level_glow, dt)) {
    case FONTS_GLOW_TYPING_STARTED:
        if (select_level_speech == NULL) {
            ids[0] = (ushort)(curr_level + SPEECH_LEVEL_BRIEFINGS);
            select_level_speech = queue_Create(ids, 0.7f, 110);
            select_level_speech_queued = 1;
            select_level_speech_timer = -10.0f;
        }
        select_level_glow_voice = sndFXStart(FX_GLOW_TYPING, 50, SND_PAN_CENTER);
        break;
    case FONTS_GLOW_TYPED:
        sndFXKeyOff(select_level_glow_voice);
        select_level_glow_voice = SND_ID_ERROR;
        break;
    case FONTS_GLOW_ERASE_STARTED:
        if (select_level_speech != NULL) {
            queue_Stop(select_level_speech);
        }
        sndFXKeyOff(select_level_glow_voice);
        /* fall through */
    case FONTS_GLOW_LINE_ERASED:
        sndFXStart(FX_GLOW_ERASE_LINE, 85, SND_PAN_CENTER);
        break;
    }

    if (select_level_transition == HOLOGRAM_STEADY) {
        select_level_speech_timer -= dt;
        /* from -5 on, and so at -10, the timer starts nothing */
        if (select_level_speech_timer > -5.0f && select_level_speech_timer < 0.0f && !select_level_speech_queued
            && select_level_speech == NULL && select_level_state != BRIDGE_LEAVING) {
            ids[0] = (ushort)(curr_level + SPEECH_LEVEL_BRIEFINGS);
            select_level_speech = queue_Create(ids, 0.7f, 110);
            select_level_speech_queued = 1;
            select_level_speech_timer = -10.0f;
        }
    }
}

/* Prints the text layers that stand beside the level's name, for its current text and for the one that
   fades out: the marks for a previous and a next level, and two characters whose materials
   select_level_UpdateNameLayers replaces with the level's medal. All six start with alpha 0. level is
   not read. */
void __cdecl select_level_InitNameLayers(byte level)
{
    byte i;

    fonts_Print(0, "XX", NAME_LAYER_MEDALS, SCREEN_LEFT, 114);
    fonts_Print(0, "XX", NAME_LAYER_OLD_MEDALS, SCREEN_LEFT, 114);
    fonts_SetLayerScale(0, NAME_LAYER_MEDALS, 1.0f);
    fonts_SetLayerScale(0, NAME_LAYER_OLD_MEDALS, 1.0f);
    layer_util_SetLayerPriority(select_level_layer_pool, fonts_GetLayer(0, NAME_LAYER_MEDALS), 25);
    layer_util_SetLayerPriority(select_level_layer_pool, fonts_GetLayer(0, NAME_LAYER_OLD_MEDALS), 25);
    fonts_Print(0, "{", NAME_LAYER_PREV_MARK, SCREEN_LEFT, 118);
    fonts_Print(0, "{", NAME_LAYER_OLD_PREV_MARK, SCREEN_LEFT, 118);
    fonts_Print(0, "}", NAME_LAYER_NEXT_MARK, SCREEN_LEFT, 118);
    fonts_Print(0, "}", NAME_LAYER_OLD_NEXT_MARK, SCREEN_LEFT, 118);
    for (i = NAME_LAYER_PREV_MARK; i <= NAME_LAYER_OLD_MEDALS; i++) {
        fonts_SetLayerAlpha(0, i, 0);
        fonts_SetLayerColor(0, i, select_level_text_color);
        fonts_SetLayerScale(0, i, 1.0f);
    }
}

/* Places the marks and medals on both sides of the level's name, for the current text with the medal of
   level and for the one that fades out with the medal of prev_level, and gives them their name's alpha
   times alpha. A level without a medal shows none. The marks pulse; the left one is off at level 0, the
   right one where the level after level cannot be selected, and both texts' marks go by level. */
void __cdecl select_level_UpdateNameLayers(byte level, byte prev_level, float alpha)
{
    bool has_prev;
    bool has_next;
    layer *name_layer;
    layer *mark;
    layer *medals;
    short left_x;
    short right_x;
    uchar layer_alpha;

    has_prev = level > 0;
    has_next = (select_level_selectable_levels & (1 << (level + 1))) != 0;

    name_layer = fonts_GetFadeLayer(select_level_name_fade);
    left_x = (short)(name_layer->offsets[0].x - 34);
    right_x = (short)(name_layer->offsets[name_layer->width - 1].x + 28);
    mark = fonts_GetLayer(0, NAME_LAYER_PREV_MARK);
    mark->offsets[0].x = (short)(left_x + 2);
    mark = fonts_GetLayer(0, NAME_LAYER_NEXT_MARK);
    mark->offsets[0].x = (short)(right_x - 2);
    medals = fonts_GetLayer(0, NAME_LAYER_MEDALS);
    /* the character that shows a medal is the medal's number plus 1 */
    medals->map[0] = medals->map[1] =
        current_progress.level_medals[level] != 0
            ? fonts_GetAlphaMaterial(0, (char)(current_progress.level_medals[level] + 1))
            : HAL_MATERR;
    medals->offsets[0].x = (short)(left_x - 2);
    medals->offsets[1].x = (short)(right_x - 7);
    layer_alpha = (uchar)((float)(name_layer->a > 254 ? 254 : name_layer->a) * alpha);
    fonts_SetLayerAlpha(0, NAME_LAYER_MEDALS, layer_alpha);
    layer_util_SetLayerVisible(select_level_layer_pool, medals, medals->map[0] != HAL_MATERR);
    fonts_SetLayerAlpha(0, NAME_LAYER_PREV_MARK,
                        (uchar)(has_prev ? (sin(select_level_time / 9.0f) * 0.5 + 0.5) * layer_alpha : 0.0));
    fonts_SetLayerAlpha(0, NAME_LAYER_NEXT_MARK,
                        (uchar)(has_next ? (sin(select_level_time / 9.0f) * 0.5 + 0.5) * layer_alpha : 0.0));

    name_layer = fonts_GetFadeOldLayer(select_level_name_fade);
    left_x = (short)(name_layer->offsets[0].x - 34);
    right_x = (short)(name_layer->offsets[name_layer->width - 1].x + 28);
    mark = fonts_GetLayer(0, NAME_LAYER_OLD_PREV_MARK);
    mark->offsets[0].x = (short)(left_x + 2);
    mark = fonts_GetLayer(0, NAME_LAYER_OLD_NEXT_MARK);
    mark->offsets[0].x = (short)(right_x - 2);
    medals = fonts_GetLayer(0, NAME_LAYER_OLD_MEDALS);
    medals->map[0] = medals->map[1] =
        current_progress.level_medals[prev_level] != 0
            ? fonts_GetAlphaMaterial(0, (char)(current_progress.level_medals[prev_level] + 1))
            : HAL_MATERR;
    medals->offsets[0].x = (short)(left_x - 2);
    medals->offsets[1].x = (short)(right_x - 7);
    layer_alpha = (uchar)((float)(name_layer->a > 254 ? 254 : name_layer->a) * alpha);
    fonts_SetLayerAlpha(0, NAME_LAYER_OLD_MEDALS, layer_alpha);
    layer_util_SetLayerVisible(select_level_layer_pool, medals, medals->map[0] != HAL_MATERR);
    fonts_SetLayerAlpha(0, NAME_LAYER_OLD_PREV_MARK,
                        (uchar)(has_prev ? (sin(select_level_time / 9.0f) * 0.5 + 0.5) * layer_alpha : 0.0));
    fonts_SetLayerAlpha(0, NAME_LAYER_OLD_NEXT_MARK,
                        (uchar)(has_next ? (sin(select_level_time / 9.0f) * 0.5 + 0.5) * layer_alpha : 0.0));
}
