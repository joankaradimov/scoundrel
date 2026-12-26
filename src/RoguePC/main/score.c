#include "rs3d_decls.h"

/* score.c: the HUD of a level and the pause menu, both run by one message object, score_hud_obj, whose
   score_vars hold their state. The HUD shows the craft's shield and health as the color of its picture, the
   secondary weapon with its ammunition, the lives after a start, and the radar of radar.c; in a cockpit that
   has the gauges for it the same things are drawn on their faces. The object also covers the view with a
   color, which the game loop asks for at the end of a level. It still gets its updates while the game is
   paused, and so the menu can run then: resuming, ending the level, options, volumes and the objectives,
   which it also reads out. */

/* messages of score_HudHandler */
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif
#ifndef MSG_HUD_START_WIPE
#define MSG_HUD_START_WIPE 5 /* data: the speed, a float; other objects give the number other meanings */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12
#endif

#ifndef GROUP_HUD
#define GROUP_HUD 11 /* an index into group_ids */
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_MESH_DITHER_MASK
#define HAL_MESH_DITHER_MASK 0x1c00000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif
#ifndef HAL_FACE_HIDDEN
#define HAL_FACE_HIDDEN 0x100 /* left out of the lists */
#endif
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000 /* 1.0 in a texture coordinate */
#endif

#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2 /* drawn in the layer's r, g, b and a */
#endif
#ifndef LAYER_TILE_OFFSETS
#define LAYER_TILE_OFFSETS 0x10 /* each tile at its own offset and in its texture's size */
#endif
#ifndef HUD_LAYER_FLAGS
#define HUD_LAYER_FLAGS (0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT)
#endif

/* Puts l at the head of the front layers of view. */
#ifndef PUSH_FRONT_LAYER
#define PUSH_FRONT_LAYER(view, l) \
    do { \
        (l)->next = (view)->front_layers; \
        if ((l)->next != NULL) { \
            (l)->next->prev = (l); \
        } \
        (l)->prev = NULL; \
        (view)->front_layers = (l); \
    } while (0)
#endif

/* score_InitSprite's flags */
#ifndef SPRITE_KEEP_SCALE
#define SPRITE_KEEP_SCALE 0x1 /* scale is not multiplied for the screen's size; here nothing looks at it any more */
#endif
#ifndef SPRITE_KEEP_POSITION
#define SPRITE_KEEP_POSITION 0x2 /* x and y are not */
#endif

/* score_vars.layers and .colors */
#ifndef HUD_WIPE
#define HUD_WIPE 0
#endif
#ifndef HUD_LIVES
#define HUD_LIVES 1
#endif
#ifndef HUD_CRAFT
#define HUD_CRAFT 2
#endif
#ifndef HUD_CRAFT_LARGER
#define HUD_CRAFT_LARGER 3 /* the same picture, 1.05 times the size */
#endif
#ifndef HUD_AMMO
#define HUD_AMMO 4
#endif
#ifndef HUD_WEAPON
#define HUD_WEAPON 5
#endif
#ifndef HUD_WEAPON_LEVEL
#define HUD_WEAPON_LEVEL 6
#endif
#ifndef HUD_RADAR
#define HUD_RADAR 7
#endif
#ifndef HUD_PLAYER_ID
#define HUD_PLAYER_ID 8
#endif
#ifndef NUM_HUD_LAYERS
#define NUM_HUD_LAYERS 9
#endif

/* score_vars.gauges: the faces in the cockpit that show the same as the layers */
#ifndef GAUGE_WEAPON
#define GAUGE_WEAPON 0
#endif
#ifndef GAUGE_AMMO_TENS
#define GAUGE_AMMO_TENS 1
#endif
#ifndef GAUGE_AMMO_ONES
#define GAUGE_AMMO_ONES 2
#endif
#ifndef GAUGE_AMMO_SINGLE
#define GAUGE_AMMO_SINGLE 3 /* the one digit of a number below 10 */
#endif
#ifndef GAUGE_LIVES
#define GAUGE_LIVES 4
#endif
#ifndef GAUGE_CRAFT
#define GAUGE_CRAFT 5
#endif
#ifndef GAUGE_WEAPON_LEVEL
#define GAUGE_WEAPON_LEVEL 6
#endif

#ifndef NUM_RADAR_TILES
#define NUM_RADAR_TILES 4
#endif
#ifndef MAX_AMMO_SHOWN
#define MAX_AMMO_SHOWN 99
#endif
#ifndef HUD_FADE_TIME
#define HUD_FADE_TIME 0.5f
#endif

/* The steps of score_vars.lives_time, the display of the lives. It counts 256ths of a second, and
   from LIVES_SHOWN on twice as fast. */
#ifndef LIVES_FADE_IN
#define LIVES_FADE_IN 0x100
#endif
#ifndef LIVES_SHOWN
#define LIVES_SHOWN 0x180
#endif
#ifndef LIVES_FADE_OUT
#define LIVES_FADE_OUT 0x680
#endif
#ifndef LIVES_FADED
#define LIVES_FADED 0x780
#endif
#ifndef LIVES_DONE
#define LIVES_DONE 0xffff /* stopped, and the layer is not drawn */
#endif

#ifndef GAME_LOOP_OVERLAYS_OFF
#define GAME_LOOP_OVERLAYS_OFF 0x80 /* game_loop_flags: the overlays are switched off: the HUD fades out */
#endif
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100 /* game_loop_flags: the HUD fades out */
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif

/* game_progress.scnd_type */
#ifndef SCND_ION_CANNON
#define SCND_ION_CANNON 1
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
#ifndef SCND_NONE
#define SCND_NONE 0xff
#endif

/* game_state.Options */
#ifndef OPTION_COCKPIT
#define OPTION_COCKPIT 0x20
#endif
#ifndef OPTION_MISSILE_UPGRADE
#define OPTION_MISSILE_UPGRADE 0x800
#endif
#ifndef OPTION_TORPEDO_UPGRADE
#define OPTION_TORPEDO_UPGRADE 0x2000
#endif
#ifndef OPTION_HOMING_TORPEDO
#define OPTION_HOMING_TORPEDO 0x4000
#endif
#ifndef OPTION_HOMING_CLUSTER_MISSILE
#define OPTION_HOMING_CLUSTER_MISSILE 0x8000
#endif
#ifndef OPTION_BOMB_UPGRADE
#define OPTION_BOMB_UPGRADE 0x10000
#endif

/* score_vars.missile_id, the index into score_missile_names */
#ifndef OVERLAY_NAME_MISSILE
#define OVERLAY_NAME_MISSILE 0
#endif
#ifndef OVERLAY_NAME_CLUSTER
#define OVERLAY_NAME_CLUSTER 1
#endif
#ifndef OVERLAY_NAME_TORPEDO
#define OVERLAY_NAME_TORPEDO 2
#endif
#ifndef OVERLAY_NAME_BOMB
#define OVERLAY_NAME_BOMB 3
#endif

/* score_vars.pause_state */
#ifndef PAUSE_MENU_CLOSED
#define PAUSE_MENU_CLOSED 0
#endif
#ifndef PAUSE_MENU_FADE_IN
#define PAUSE_MENU_FADE_IN 1
#endif
#ifndef PAUSE_MENU_FADE_OUT
#define PAUSE_MENU_FADE_OUT 2
#endif
#ifndef PAUSE_MENU_OPEN
#define PAUSE_MENU_OPEN 3
#endif

#ifndef LOW_HEALTH
#define LOW_HEALTH 0.25f
#endif
#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif

#ifndef PI
#define PI 3.1415927f
#endif

/* message.c: flags of message_CreateObject; no slot, data is left to the handler */
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif

/* hal_quad_flat.mode, in dwords: 6 long, verts at 3, color at 5 */
#ifndef PAUSE_QUAD_MODE
#define PAUSE_QUAD_MODE 0x60c5140
#endif

/* layer.flags */
#ifndef LAYER_POINT_SAMPLED
#define LAYER_POINT_SAMPLED 0x20
#endif

/* bits of buttons_GetCurrent */
#ifndef BUTTON_CANCEL
#define BUTTON_CANCEL 0x4000
#endif
#ifndef BUTTON_ACCEPT
#define BUTTON_ACCEPT 0x8000
#endif

/* what score_IsMenuPressed can be asked for */
#ifndef PAUSE_INPUT_UP
#define PAUSE_INPUT_UP 0
#endif
#ifndef PAUSE_INPUT_DOWN
#define PAUSE_INPUT_DOWN 1
#endif
#ifndef PAUSE_INPUT_LEFT
#define PAUSE_INPUT_LEFT 2
#endif
#ifndef PAUSE_INPUT_RIGHT
#define PAUSE_INPUT_RIGHT 3
#endif
#ifndef PAUSE_INPUT_CANCEL
#define PAUSE_INPUT_CANCEL 4
#endif
#ifndef PAUSE_INPUT_ACCEPT
#define PAUSE_INPUT_ACCEPT 6
#endif

/* score_menu_item.flags */
#ifndef PAUSE_ITEM_SELECTABLE
#define PAUSE_ITEM_SELECTABLE 0x1
#endif

/* a switch: arg is the number of a bit of game_loop_flags, of the player's options, of the game's flags */
#ifndef PAUSE_ITEM_LOOP_FLAG
#define PAUSE_ITEM_LOOP_FLAG 0x2
#endif
#ifndef PAUSE_ITEM_OPTION
#define PAUSE_ITEM_OPTION 0x4
#endif
#ifndef PAUSE_ITEM_GAME_FLAG
#define PAUSE_ITEM_GAME_FLAG 0x8
#endif
#ifndef PAUSE_ITEM_SWITCH
#define PAUSE_ITEM_SWITCH (PAUSE_ITEM_LOOP_FLAG | PAUSE_ITEM_OPTION | PAUSE_ITEM_GAME_FLAG)
#endif

/* text_id is the number of one of the level's objectives */
#ifndef PAUSE_ITEM_OBJECTIVE
#define PAUSE_ITEM_OBJECTIVE 0x10
#endif

/* opens page arg */
#ifndef PAUSE_ITEM_PAGE
#define PAUSE_ITEM_PAGE 0x20
#endif
#ifndef PAUSE_ITEM_RESUME
#define PAUSE_ITEM_RESUME 0x40
#endif

/* ends the level with OUTCOME_NONE */
#ifndef PAUSE_ITEM_LEAVE_LEVEL
#define PAUSE_ITEM_LEAVE_LEVEL 0x80
#endif

/* a switch that reads "on" while its bit is clear */
#ifndef PAUSE_ITEM_INVERTED
#define PAUSE_ITEM_INVERTED 0x100
#endif

/* left and right change volume arg */
#ifndef PAUSE_ITEM_VOLUME
#define PAUSE_ITEM_VOLUME 0x200
#endif

/* the two texts at the ends of a volume's bar */
#ifndef PAUSE_ITEM_BAR_ENDS
#define PAUSE_ITEM_BAR_ENDS 0x400
#endif

/* the bar of volume text_id where arg is 0, else the shade behind it */
#ifndef PAUSE_ITEM_BAR
#define PAUSE_ITEM_BAR 0x800
#endif

/* no text: moves what follows down by text_id half lines, up where that is negative */
#ifndef PAUSE_ITEM_SPACE
#define PAUSE_ITEM_SPACE 0x1000
#endif
#ifndef PAUSE_ITEM_DARK
#define PAUSE_ITEM_DARK 0x4000
#endif
#ifndef PAUSE_ITEM_WHITE
#define PAUSE_ITEM_WHITE 0x8000
#endif

/* the bits that say how an item is colored; nothing in these functions tests 0x2000 */
#ifndef PAUSE_ITEM_COLOR_MASK
#define PAUSE_ITEM_COLOR_MASK 0xe000
#endif

/* ends the level with OUTCOME_QUIT */
#ifndef PAUSE_ITEM_QUIT
#define PAUSE_ITEM_QUIT 0x10000
#endif

/* the whole of flags in the entry behind a page's last item */
#ifndef PAUSE_ITEM_END
#define PAUSE_ITEM_END 0xffff
#endif

/* the items of a page; page 5, like any other number, has those of the last */
#ifndef PAUSE_PAGE_ITEMS
#define PAUSE_PAGE_ITEMS(page)                \
    ((page) == 0   ? score_pause_page0        \
     : (page) == 1 ? score_pause_page1        \
     : (page) == 2 ? score_pause_page2        \
     : (page) == 3 ? score_pause_page3        \
                   : score_pause_page4)
#endif
#ifndef PAUSE_PAGE_MAIN
#define PAUSE_PAGE_MAIN 0
#endif

/* the item of score_pause_page2 that switches the subtitles */
#ifndef PAUSE_SUBTITLES_ITEM
#define PAUSE_SUBTITLES_ITEM 17
#endif

/* text strings of the game */
#ifndef GAME_TEXT_ON
#define GAME_TEXT_ON 44
#endif
#ifndef GAME_TEXT_OFF
#define GAME_TEXT_OFF 45
#endif

/* the two answers of a page that asks back; they stand side by side */
#ifndef GAME_TEXT_LEFT_ANSWER
#define GAME_TEXT_LEFT_ANSWER 49
#endif
#ifndef GAME_TEXT_RIGHT_ANSWER
#define GAME_TEXT_RIGHT_ANSWER 50
#endif
#ifndef GAME_TEXT_BAR_LEFT
#define GAME_TEXT_BAR_LEFT 54
#endif
#ifndef GAME_TEXT_BAR_RIGHT
#define GAME_TEXT_BAR_RIGHT 55
#endif

#ifndef PAUSE_FADE_TIME
#define PAUSE_FADE_TIME 1.0f
#endif

/* what an item's text can have, and the most glyphs of its layer */
#ifndef PAUSE_MAX_TEXT
#define PAUSE_MAX_TEXT 80
#endif

/* once a line of an objective's text goes past this column, it is broken at the last space */
#ifndef PAUSE_WRAP_COLUMN
#define PAUSE_WRAP_COLUMN 27
#endif
#ifndef PAUSE_BAR_WIDTH
#define PAUSE_BAR_WIDTH 100
#endif

/* the bar's texture is taken to be so wide */
#ifndef PAUSE_BAR_TILE_WIDTH
#define PAUSE_BAR_TILE_WIDTH 16.0f
#endif

/* frames from a change of a setting until it is saved, counted on the main page only */
#ifndef PAUSE_SAVE_DELAY
#define PAUSE_SAVE_DELAY 3
#endif
#ifndef PAUSE_REPEAT_TIME
#define PAUSE_REPEAT_TIME 0.5f
#endif

/* the menu's own volume group: the pause turns the music and the effects down */
#ifndef PAUSE_VOLGROUP
#define PAUSE_VOLGROUP 10
#endif
#ifndef PAUSE_FX_VOLUME
#define PAUSE_FX_VOLUME 95
#endif

#ifndef NUM_OBJECTIVES
#define NUM_OBJECTIVES 4
#endif

/* score_vars.speaking_objective, and an objective without a clip in score_objective_speech */
#ifndef OBJECTIVE_NONE
#define OBJECTIVE_NONE 0xff
#endif

/* the clip that number 0 in score_objective_speech stands for */
#ifndef SPEECH_OBJECTIVES
#define SPEECH_OBJECTIVES 704
#endif

/* seconds on the main page before the objectives are read out */
#ifndef OBJECTIVE_SPEECH_DELAY
#define OBJECTIVE_SPEECH_DELAY 8.0f
#endif

/* and before they are read out again */
#ifndef OBJECTIVE_REPEAT_DELAY
#define OBJECTIVE_REPEAT_DELAY 1000.0f
#endif
#ifndef SPEECH_WHILE_PAUSED
#define SPEECH_WHILE_PAUSED 0x0080
#endif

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
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 64
#endif
#ifndef FX_HANGAR_MOVE
#define FX_HANGAR_MOVE 0x17
#endif
#ifndef FX_HANGAR_ACCEPT
#define FX_HANGAR_ACCEPT 0x18
#endif

/* current_game.Options */
#ifndef OPTION_OVERLAYS
#define OPTION_OVERLAYS 0x10
#endif

/* current_game.Flags, and the numbers of two of its bits */
#ifndef GAME_FLAG_SPEECH_SILENT
#define GAME_FLAG_SPEECH_SILENT 0x8
#endif
#ifndef GAME_FLAG_BIT_NO_SUBTITLES
#define GAME_FLAG_BIT_NO_SUBTITLES 4
#endif
#ifndef GAME_FLAG_BIT_MONO
#define GAME_FLAG_BIT_MONO 7
#endif

/* game_loop_flags: game time stands still, and only the HUD's group gets MSG_UPDATE */
#ifndef GAME_LOOP_FREEZE_GAME
#define GAME_LOOP_FREEZE_GAME 0x1
#endif

/* game_loop_pending */
#ifndef GAME_LOOP_REQUEST_EXIT
#define GAME_LOOP_REQUEST_EXIT 0x1
#endif
#ifndef GAME_LOOP_REQUEST_END_PAUSE
#define GAME_LOOP_REQUEST_END_PAUSE 0x20
#endif

/* current_progress.outcome */
#ifndef OUTCOME_NONE
#define OUTCOME_NONE 0
#endif
#ifndef OUTCOME_QUIT
#define OUTCOME_QUIT 6
#endif

/* Looks for the numbered variant of an image: replaces the first letter of the last path part of
   name with the digit variant and returns 1 if there is such a resource. Otherwise the letter is
   put back and the result is 0. Unless src is NULL, it is copied to name first. */
int __cdecl score_TryResourceVariant(char *name, char *src, int variant)
{
    int i;
    char *last_part;
    char saved;

    if (src != NULL) {
        strcpy(name, src);
    }

    last_part = name;
    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] == '/') {
            last_part = &name[i + 1];
        }
    }

    saved = *last_part;
    *last_part = (char)(variant + '0');
    if (gsys_ProbeResource(game_resource_file, name) != 1) {
        *last_part = saved;
        return 0;
    }
    return 1;
}

/* Puts a gauge's own quad in the place of the one face of a cockpit mesh, which must have four
   vertices. The quad takes the mesh's corners in the order least x and y, greatest x and least y,
   greatest x and y, least x and greatest y, and shows a whole texture. It stays hidden until
   score_SetFaceMaterial gives it a material; with translucent set it is drawn as a transparent
   face. */
void __cdecl score_InitGaugeFace(score_gauge *gauge, hob_snode *snode, uchar translucent)
{
    hal_vec3s *verts;
    uint i;
    uint best;

    if (snode->fn->vertex_num != 4) {
        _assert("snode->fn->vertex_num==4", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\score.c", 491);
    }
    snode->fn->format &= ~HAL_MESH_CACHE;
    snode->fn->format |= HAL_MESH_NO_DEPTH_WRITE;

    gauge->face.flags = HAL_FACE_QUAD | HAL_FACE_TEXTURED;
    gauge->face.mode = 0xa0c9005;
    gauge->face.material = 0;

    verts = snode->fn->vertices;
    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    gauge->face.verts[0] = (ushort)best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    gauge->face.verts[1] = (ushort)best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    gauge->face.verts[2] = (ushort)best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    gauge->face.verts[3] = (ushort)best;

    gauge->face.uv[0] = 0;
    gauge->face.uv[1] = 0;
    gauge->face.uv[2] = HAL_UV_ONE;
    gauge->face.uv[3] = 0;
    gauge->face.uv[4] = HAL_UV_ONE;
    gauge->face.uv[5] = HAL_UV_ONE;
    gauge->face.uv[6] = 0;
    gauge->face.uv[7] = HAL_UV_ONE;

    gauge->face.flags |= HAL_FACE_HIDDEN | HAL_FACE_DOUBLE_SIDED;
    if (translucent) {
        gauge->face.flags |= HAL_FACE_TRANSPARENT;
    }

    if (snode->fn->list.face->face_num != 1) {
        _assert("snode->fn->list.face->face_num==1", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\score.c", 554);
    }
    snode->fn->list.face->faces = &gauge->face;
}

/* Shows a gauge's face with the material and the color, or, where mat_id is HAL_MATERR, hides it;
   color is not read then. */
void __cdecl score_SetFaceMaterial(score_gauge *gauge, ushort mat_id, hal_rgba *color)
{
    if (mat_id != HAL_MATERR) {
        gauge->face.material = (uint)mat_id << 16;
        gauge->face.flags &= ~HAL_FACE_HIDDEN;
        gauge->face.color = *color;
    } else {
        gauge->face.flags |= HAL_FACE_HIDDEN;
    }
}

/* The message handler of the HUD's object. MSG_NEW allocates the variables, loads the pictures and
   sets up the layers, the radar, the logo and the cockpit's gauges; MSG_DELETE frees the logo's
   instance and the radar; MSG_RESTART takes the number of lives and starts to show it;
   MSG_HUD_START_WIPE starts a wipe in score_wipe_color, whose alpha tells the direction: with 0 the
   color covers the screen and leaves it to the right, otherwise it comes in from the right and
   stays. MSG_UPDATE and MSG_DRAW move everything on and draw it. Returns 1. */
int __cdecl score_HudHandler(message_obj *obj, ushort msg, void *data)
{
    score_vars *sv = obj->data;
    char name[20];
    hob_snode *snode;
    hal_matrix *radar_mtx;
    hal_node *part;
    DRAW_MSG *draw;
    float *dt;
    short step;
    bool radar_in_cockpit;
    int has_variant;
    int ammo;
    int i;
    int draw_index;
    float wipe_frac;
    float unused_y; /* these three are not in the original */
    float fit;
    float half_fov_tan;

    switch (msg) {
    case MSG_NEW:
        sv = gsys_malloc(sizeof(score_vars), 0);
        obj->data = sv;
        if (sv == NULL) {
            _assert("sv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\score.c", 600);
        }

        score_InitSprite(sv, HUD_WIPE, &sv->wp_mat, NULL, 0, 0, 2.0f, 0);
        sv->layers[HUD_WIPE].flags |= HUD_LAYER_FLAGS;
        score_wipe_color.r = score_wipe_color.g = score_wipe_color.b = score_wipe_color.a = 0;
        sv->wipe_timer = 0.0f;
        sv->wipe_speed = 0.0f;

        has_variant = score_TryResourceVariant(name, "ov/radar", hud_variant);
        hal_helper_LoadMaterialList(name, NULL, sv->radar_mats, 0, 0);
        if (has_variant) {
            score_InitSprite(sv, HUD_RADAR, sv->radar_mats, sv->radar_offsets, 166, -221, 1.0f, SPRITE_KEEP_SCALE);
            sv->layers[HUD_RADAR].height = NUM_RADAR_TILES;
        } else {
            score_InitSprite(sv, HUD_RADAR, sv->radar_mats, NULL, 166, -221, 1.0f, 0);
        }
        for (i = 0; i < NUM_RADAR_TILES; i++) {
            sv->radar_offsets[i].x = 0;
            sv->radar_offsets[i].y = (short)(i * 32);
        }
        sv->layers[HUD_RADAR].flags |= HUD_LAYER_FLAGS;
        sv->colors[HUD_RADAR].r = 190;
        sv->colors[HUD_RADAR].g = 5;
        sv->colors[HUD_RADAR].b = 0;

        score_InitSprite(sv, HUD_PLAYER_ID, &sv->player_id_mat, NULL, 228, -157, 2.0f, 0);
        sv->player_id_mat = hal_helper_LoadMaterial("ov/ov_player_id", NULL, 0);
        sv->layers[HUD_PLAYER_ID].flags |= HUD_LAYER_FLAGS;
        sv->colors[HUD_PLAYER_ID].r = 31;
        sv->colors[HUD_PLAYER_ID].g = 165;
        sv->colors[HUD_PLAYER_ID].b = 12;

        sv->radar = radar_Create(&sv->radar_part, &radar_mtx);
        /* The original has the scale 0.13, 0.13, 0.2 and the place 0.55, -0.372, 0.9, which puts the radar's middle into the
           ring of HUD_RADAR on a screen of 4 to 3. This keeps it there where params_PlaceOverlay puts the ring: as far
           from the right and the upper edge as there. */
        fit = hal_aspect < 4.0f / 3.0f ? hal_aspect / (4.0f / 3.0f) : 1.0f;
        half_fov_tan = 0.6370703f; /* of half the 65 degrees that camera_Init gives the view */
        hal_mtx_SetScale(radar_mtx, 0.13f * fit, 0.13f * fit, 0.2f * fit);
        hal_mtx_Translate(radar_mtx, 0.55f * fit + 0.9f * half_fov_tan * (hal_aspect - 4.0f / 3.0f * fit),
                          -0.372f * fit - 0.9f * half_fov_tan * (1.0f - fit), 0.9f);

        strcpy(name, score_craft_overlays[add_craft_GetPlayerCraft(0)]);
        has_variant = score_TryResourceVariant(name, NULL, hud_variant);
        sv->craft_mat = hal_helper_LoadMaterial(name, NULL, 0);
        score_InitSprite(sv, HUD_CRAFT, &sv->craft_mat, NULL, -280, -200, 1.0f,
                         has_variant ? SPRITE_KEEP_SCALE : 0);
        sv->layers[HUD_CRAFT].flags |= HUD_LAYER_FLAGS;
        score_InitSprite(sv, HUD_CRAFT_LARGER, &sv->craft_mat, NULL, -282, -202, 1.05f,
                         has_variant ? SPRITE_KEEP_SCALE : 0);
        sv->layers[HUD_CRAFT_LARGER].flags |= HUD_LAYER_FLAGS;

        has_variant = score_TryResourceVariant(name, "ov/ov_font", hud_variant);
        /* note: the limit of 1000 strips is not that of font_mats, which holds 16 */
        hal_helper_LoadMaterialStrips(name, "o_fn", 20, sv->font_mats, 1000, 0);
        score_InitSprite(sv, HUD_LIVES, sv->font_mats, NULL, -256, -180, 1.0f, SPRITE_KEEP_SCALE);
        sv->layers[HUD_LIVES].flags |= HUD_LAYER_FLAGS;
        sv->colors[HUD_LIVES].a = 100;

        score_InitSprite(sv, HUD_AMMO, sv->ammo_mats, sv->ammo_offsets, -254, 162 - (has_variant != 0), 1.0f,
                         SPRITE_KEEP_SCALE);
        sv->layers[HUD_AMMO].flags |= HUD_LAYER_FLAGS;
        sv->ammo_offsets[0].x = 0;
        sv->ammo_offsets[1].x = 16;
        sv->ammo_offsets[1].y = 0;
        sv->ammo_offsets[0].y = 0;

        score_InitSprite(sv, HUD_WEAPON, &sv->missile_mat, NULL, -280, 140, 1.0f, 0);
        score_SetMissileOverlay(sv);
        sprintf(name, "ov/ov_2_%s", score_missile_names[sv->missile_id]);
        /* where there is a variant, the original sets the scale to 1 */
        score_TryResourceVariant(name, NULL, hud_variant);
        sv->missile_mat = hal_helper_LoadMaterial(name, NULL, 0);
        sv->layers[HUD_WEAPON].flags |= HUD_LAYER_FLAGS;
        sv->colors[HUD_WEAPON] = score_missile_colors[sv->missile_level];

        score_InitSprite(sv, HUD_WEAPON_LEVEL, &sv->level_mat, NULL, -280, 140, 1.0f, 0);
        sprintf(name, "ov/ov_2_lv%c", sv->missile_level + '1');
        score_TryResourceVariant(name, NULL, hud_variant); /* as above */
        sv->level_mat = hal_helper_LoadMaterial(name, NULL, 0);
        sv->layers[HUD_WEAPON_LEVEL].flags |= HUD_LAYER_FLAGS;
        sv->colors[HUD_WEAPON_LEVEL] = score_missile_level_colors[sv->missile_level];

        sv->lives_time = 0;
        sv->pulse_phase = 0.0f;
        sv->field_0x244 = 1.0f;

        snode = cockpit_FindSNode("ckp_sy");
        if (snode != NULL) {
            score_InitGaugeFace(&sv->gauges[GAUGE_WEAPON], snode, true);
            snode = cockpit_FindSNode("ckp_kr");
            if (snode != NULL) {
                score_InitGaugeFace(&sv->gauges[GAUGE_WEAPON_LEVEL], snode, true);
                /* the other five are taken to be there as well */
                score_InitGaugeFace(&sv->gauges[GAUGE_AMMO_TENS], cockpit_FindSNode("ckp_n0"), true);
                score_InitGaugeFace(&sv->gauges[GAUGE_AMMO_ONES], cockpit_FindSNode("ckp_n1"), true);
                score_InitGaugeFace(&sv->gauges[GAUGE_AMMO_SINGLE], cockpit_FindSNode("ckp_n3"), true);
                score_InitGaugeFace(&sv->gauges[GAUGE_LIVES], cockpit_FindSNode("ckp_li"), true);
                score_InitGaugeFace(&sv->gauges[GAUGE_CRAFT], cockpit_FindSNode("ckp_sh"), true);
                sv->has_cockpit = 1;
            }
            /* note: with "ckp_sy" but no "ckp_kr", has_cockpit is not set at all, and the block is not
               cleared */
        } else {
            sv->has_cockpit = 0;
        }

        /* note: this stands under an if (1); its else loads "gnrc_stuff/r_logo" instead, with halved
           textures and the format bits 0x30440000, and creates "r_logo_ref" from that */
        object_LoadHMTAndHOB("gnrc_stuff/r_logo_ref", NULL, 0, 0);
        sv->logo = object_CreateInstance("r_logo_ref");
        object_SetMeshFormat(sv->logo, NULL, 0x30000000 | (1 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_NO_DEPTH_TEST,
                             HAL_MESH_UNLIT | HAL_MESH_CACHE);
        if (current_game.Flags & GAME_FLAG_HIGH_RES) {
            object_SetMeshFormat(sv->logo, NULL,
                                 0x10000000 | (1 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_NO_DEPTH_WRITE,
                                 0x30000000 | HAL_MESH_DITHER_MASK);
        }
        sv->logo_wnd = object_FindSNode(sv->logo, "wnd_a");

        sv->pause_state = PAUSE_MENU_CLOSED;
        sv->wb_mat = hal_helper_LoadMaterial("ov/ov_wb", NULL, 0);
        sv->wp_mat = hal_helper_LoadMaterial("ov/ov_wp", NULL, 0);
        hud_alpha = 1.0f;
        message_JoinGroup(group_ids[GROUP_HUD], obj);
        sv->player = 0;
        break;

    case MSG_RESTART:
        sv->layers[HUD_LIVES].map = sv->font_mats + current_progress.lives[0];
        sv->lives_time = 0;
        sv->pulse_phase = 0.0f;
        sv->hit_flash = 0.0f;
        sv->last_health = 0.0f;
        break;

    case MSG_HUD_START_WIPE:
        sv->wipe_timer = 1.0f;
        sv->wipe_speed = *(float *)data;
        sv->field_0xf63 = (uchar)(rand() & 1);
        break;

    case MSG_DELETE:
        object_FreeInstance(sv->logo);
        gsys_free(sv->radar);
        break;

    case MSG_UPDATE:
        dt = data;
        step = (short)frame_time_Whole(256.0f, *dt); /* the original: (int)(*dt * 256), so 1 for 1.8 at 143 frames a second */

        if ((game_loop_flags & GAME_LOOP_OVERLAYS_OFF) | (game_loop_flags & GAME_LOOP_NO_HUD)) {
            hud_alpha -= *dt / HUD_FADE_TIME;
            if (hud_alpha < 0.0f) {
                hud_alpha = 0.0f;
            }
        } else {
            hud_alpha += *dt / HUD_FADE_TIME;
            if (hud_alpha > 1.0f) {
                hud_alpha = 1.0f;
            }
        }

        if (sv->lives_time < LIVES_DONE) {
            sv->lives_time += step;
            if (sv->lives_time < LIVES_FADE_IN) {
                sv->colors[HUD_LIVES].a = 0;
            } else if (sv->lives_time < LIVES_SHOWN) {
                sv->colors[HUD_LIVES].a =
                    (uchar)((sv->lives_time - LIVES_FADE_IN) * 255 / (LIVES_SHOWN - LIVES_FADE_IN));
            } else {
                /* note: the step is added a second time */
                sv->lives_time += step;
                if (sv->lives_time < LIVES_FADE_OUT) {
                    sv->colors[HUD_LIVES].a = 255;
                } else if (sv->lives_time < LIVES_FADED) {
                    sv->colors[HUD_LIVES].a =
                        (uchar)((LIVES_FADED - sv->lives_time) * 255 / (LIVES_FADED - LIVES_FADE_OUT));
                } else {
                    sv->colors[HUD_LIVES].a = 0;
                    sv->lives_time = LIVES_DONE;
                }
            }
        }

        score_UpdateHealthColors(sv, *dt);
        score_UpdatePauseMenu(sv, *dt);

        ammo = weapons2_GetAmmo();
        if (ammo > MAX_AMMO_SHOWN) {
            ammo = MAX_AMMO_SHOWN;
        }
        sv->ammo_mats[0] = sv->font_mats[ammo / 10];
        sv->ammo_mats[1] = sv->font_mats[ammo % 10];
        sv->layers[HUD_AMMO].map = ammo >= 10 ? &sv->ammo_mats[0] : &sv->ammo_mats[1];
        sv->layers[HUD_AMMO].width = (ushort)(ammo >= 10 ? 2 : 1);
        /* the original has params_GetScreenWidth() * x / 640 */
        sv->layers[HUD_AMMO].x = sv->layers[HUD_AMMO].width == 1 ? -254.0f : -262.0f;
        unused_y = 0.0f;
        params_PlaceOverlay(&sv->layers[HUD_AMMO].x, &unused_y);

        radar_UpdateTargetTimer(sv->radar, *dt);

        if (sv->wipe_timer > 0.0f) {
            sv->wipe_timer -= sv->wipe_speed * *dt;
            if (sv->wipe_timer <= 0.0f) {
                /* a wipe that has covered the screen stays on it */
                sv->wipe_timer = score_wipe_color.a != 0 ? 0.001f : 0.0f;
            }
        }
        break;

    case MSG_DRAW:
        draw = data;
        radar_in_cockpit = false;
        radar_Update(sv->radar);
        if (viewports[0].cam->mode == CAMERA_MODE_COCKPIT && (current_game.Options[0] & OPTION_COCKPIT) != 0
            && radar_HasCockpit(sv->radar)) {
            part = sv->radar_part;
            part->next = *draw->lists[2];
            if (part->next != NULL) {
                part->next->prev = part;
            }
            part->prev = NULL;
            *draw->lists[2] = part;
            radar_in_cockpit = true;
        }

        if (((game_loop_flags & GAME_LOOP_OVERLAYS_OFF) | (game_loop_flags & GAME_LOOP_NO_HUD)) == 0
            || hud_alpha > 0.0f || viewports[0].cam->mode == CAMERA_MODE_COCKPIT) {
            if (!radar_in_cockpit) {
                part = sv->radar_part;
                part->next = *draw->lists[3];
                if (part->next != NULL) {
                    part->next->prev = part;
                }
                part->prev = NULL;
                *draw->lists[3] = part;
            }

            for (i = NUM_HUD_LAYERS - 1; i >= 0; i--) {
                /* the layer to draw, or -1 */
                switch (i) {
                case HUD_LIVES:
                    draw_index = !radar_in_cockpit && sv->lives_time < LIVES_DONE ? i : -1;
                    break;
                case HUD_AMMO:
                case HUD_WEAPON:
                case HUD_WEAPON_LEVEL:
                    draw_index = (add_craft_GetPlayerCraft(0) == CRAFT_XWING
                                  && current_progress.scnd_type[0] == SCND_ION_CANNON)
                                         || add_craft_GetPlayerCraft(0) == CRAFT_SPEEDER
                                         || current_progress.scnd_type[0] == SCND_NONE || radar_in_cockpit
                                     ? -1
                                     : i;
                    break;
                case HUD_CRAFT:
                case HUD_CRAFT_LARGER:
                case HUD_RADAR:
                case HUD_PLAYER_ID:
                    draw_index = !radar_in_cockpit ? i : -1;
                    break;
                case HUD_WIPE:
                    draw_index = -1;
                    break;
                default:
                    draw_index = i;
                    break;
                }

                if (draw_index >= 0) {
                    sv->layers[i].r = sv->colors[i].r;
                    sv->layers[i].g = sv->colors[i].g;
                    sv->layers[i].b = sv->colors[i].b;
                    sv->layers[i].a = (uchar)(int)(sv->colors[i].a * hud_alpha);
                    PUSH_FRONT_LAYER(draw->view, &sv->layers[draw_index]);
                }

                if (sv->has_cockpit && viewports[0].cam->mode == CAMERA_MODE_COCKPIT) {
                    switch (i) {
                    case HUD_WEAPON:
                        if (add_craft_GetPlayerCraft(0) != CRAFT_SPEEDER
                            && current_progress.scnd_type[0] != SCND_NONE) {
                            score_SetFaceMaterial(&sv->gauges[GAUGE_WEAPON], sv->layers[i].map[0], &sv->colors[i]);
                        } else {
                            score_SetFaceMaterial(&sv->gauges[GAUGE_WEAPON], HAL_MATERR, &sv->colors[i]);
                        }
                        break;
                    case HUD_AMMO:
                        if (add_craft_GetPlayerCraft(0) != CRAFT_SPEEDER
                            && current_progress.scnd_type[0] != SCND_NONE) {
                            if (sv->layers[i].width > 1) {
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_TENS], sv->layers[i].map[0],
                                                      &sv->colors[i]);
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_ONES], sv->layers[i].map[1],
                                                      &sv->colors[i]);
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_SINGLE], HAL_MATERR, &sv->colors[i]);
                            } else {
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_TENS], HAL_MATERR, &sv->colors[i]);
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_ONES], HAL_MATERR, &sv->colors[i]);
                                score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_SINGLE], sv->layers[i].map[0],
                                                      &sv->colors[i]);
                            }
                        } else {
                            score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_TENS], HAL_MATERR, &sv->colors[i]);
                            score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_ONES], HAL_MATERR, &sv->colors[i]);
                            score_SetFaceMaterial(&sv->gauges[GAUGE_AMMO_SINGLE], HAL_MATERR, &sv->colors[i]);
                        }
                        break;
                    case HUD_WEAPON_LEVEL:
                        if (add_craft_GetPlayerCraft(0) != CRAFT_SPEEDER
                            && current_progress.scnd_type[0] != SCND_NONE) {
                            score_SetFaceMaterial(&sv->gauges[GAUGE_WEAPON_LEVEL], sv->layers[i].map[0],
                                                  &sv->colors[i]);
                        } else {
                            score_SetFaceMaterial(&sv->gauges[GAUGE_WEAPON_LEVEL], HAL_MATERR, &sv->colors[i]);
                        }
                        break;
                    case HUD_LIVES:
                        score_SetFaceMaterial(&sv->gauges[GAUGE_LIVES], sv->layers[i].map[0], &sv->colors[i]);
                        break;
                    case HUD_CRAFT:
                        score_SetFaceMaterial(&sv->gauges[GAUGE_CRAFT], sv->layers[i].map[0], &sv->colors[i]);
                        break;
                    }
                }
            }
        }

        if (sv->pause_state != PAUSE_MENU_CLOSED) {
            score_DrawPauseMenu(draw, sv);
        }

        if (sv->wipe_timer > 0.0f) {
            *(hal_rgba *)&sv->layers[HUD_WIPE].r = score_wipe_color;
            sv->layers[HUD_WIPE].a = 255;
            /* note: this x is replaced below before anything reads it */
            sv->layers[HUD_WIPE].x = (float)(-draw->view->width / 2);
            sv->layers[HUD_WIPE].y = (float)(-draw->view->height / 2);
            wipe_frac = score_wipe_color.a == 0 ? sv->wipe_timer : 1.0f - sv->wipe_timer;
            sv->layers[HUD_WIPE].x = draw->view->width / 2 - draw->view->width * wipe_frac;
            if (sv->layers[HUD_WIPE].x <= -draw->view->width / 2 + 1) {
                sv->layers[HUD_WIPE].map = &sv->wb_mat;
            } else {
                sv->layers[HUD_WIPE].map = &sv->wp_mat;
            }
            sv->layers[HUD_WIPE].scale_x = draw->view->width / 14.0f;
            sv->layers[HUD_WIPE].scale_y = draw->view->height / 5.0f;
            PUSH_FRONT_LAYER(draw->view, &sv->layers[HUD_WIPE]);
        }
        break;
    }
    return 1;
}

/* Sets up the HUD's layer index: one tile with the material at map, which offsets, unless it is
   NULL, places. x and y are taken from the middle of a screen of 640 by 480 and, like scale,
   converted to the size of the real one, x and y but for SPRITE_KEEP_POSITION. The layer's color
   in sv->colors becomes white. */
void __cdecl score_InitSprite(score_vars *sv, int index, ushort *map, layer_pos *offsets, short x, short y,
                              float scale, uint flags)
{
    uint layer_flags = 0;
    layer *l = &sv->layers[index];
    /* the original's are the width / 640 and the height / 480, for the place too */
    float screen_scale_x;
    float screen_scale_y;

    params_GetOverlayScale(&screen_scale_x, &screen_scale_y);
    l->next = l->prev = NULL;
    l->width = l->height = 1;
    l->map = map;
    l->offsets = offsets;
    if (offsets != NULL) {
        layer_flags |= LAYER_TILE_OFFSETS;
    }
    l->flags = layer_flags;
    l->x = x;
    l->y = y;
    l->depth = 0.0f;
    /* with SPRITE_KEEP_SCALE the original leaves the scale as it is, and the picture gets small on a large screen */
    l->scale_x = scale * screen_scale_x;
    l->scale_y = scale * screen_scale_y;
    if ((flags & SPRITE_KEEP_POSITION) == 0) {
        params_PlaceOverlay(&l->x, &l->y);
    }
    sv->colors[index].r = sv->colors[index].g = sv->colors[index].b = sv->colors[index].a = 255;
}

/* Sets the colors of the craft's two pictures from the player's shield and health, blended between
   two rows of score_health_ramp. From LOW_HEALTH up, while there is a shield, both go from blue to
   green as it falls; without one, the smaller picture goes from green over yellow and orange to red as
   the health falls to LOW_HEALTH, and the larger one, a step behind, only to orange. Below LOW_HEALTH,
   shield or not, the smaller goes from orange to red once more, the larger from yellow to orange, and
   the smaller picture's alpha pulses, faster with less health. A fall of the health, which behind a
   shield counts only below LOW_HEALTH, has the smaller picture turn white and fade out, and come back,
   twice in the next second. dt is in seconds. */
void __cdecl score_UpdateHealthColors(score_vars *sv, float dt)
{
    float health;
    float frac;
    hal_rgba (*ramp)[2];

    health = score_GetHealthFraction(sv->player);
    if (health < LOW_HEALTH) {
        /* note: just above LOW_HEALTH the smaller picture has reached red; here it starts from orange
           again, and the larger, then orange, from yellow */
        frac = (LOW_HEALTH - health) / LOW_HEALTH;
        ramp = &score_health_ramp[3];
    } else if (players[sv->player].craft.shield > 0.0f) {
        frac = 1.0f - players[sv->player].craft.shield / 1.0f;
        ramp = &score_health_ramp[0];
        sv->last_health = health;
    } else {
        frac = (1.0f - health) * 4.0f;
        ramp = &score_health_ramp[(int)frac + 1];
        frac -= (int)frac;
    }

    if (sv->last_health > health) {
        sv->hit_flash = 1.0f;
    }
    sv->last_health = health;

    sv->colors[HUD_CRAFT].r = (uchar)(int)(ramp[0][0].r + (ramp[1][0].r - ramp[0][0].r) * frac);
    sv->colors[HUD_CRAFT].g = (uchar)(int)(ramp[0][0].g + (ramp[1][0].g - ramp[0][0].g) * frac);
    sv->colors[HUD_CRAFT].b = (uchar)(int)(ramp[0][0].b + (ramp[1][0].b - ramp[0][0].b) * frac);
    sv->colors[HUD_CRAFT].a = 185;
    sv->colors[HUD_CRAFT_LARGER].r = (uchar)(int)(ramp[0][1].r + (ramp[1][1].r - ramp[0][1].r) * frac);
    sv->colors[HUD_CRAFT_LARGER].g = (uchar)(int)(ramp[0][1].g + (ramp[1][1].g - ramp[0][1].g) * frac);
    sv->colors[HUD_CRAFT_LARGER].b = (uchar)(int)(ramp[0][1].b + (ramp[1][1].b - ramp[0][1].b) * frac);
    sv->colors[HUD_CRAFT_LARGER].a = 92;

    if (health < LOW_HEALTH) {
        sv->colors[HUD_CRAFT].a =
            (uchar)(int)(sv->colors[HUD_CRAFT].a * ((cos(sv->pulse_phase * 3.1415927f * 2.0f) + 1.0) / 2.0));
        /* one to three pulses a second */
        frac = 2.0f * frac + 1.0f;
        sv->pulse_phase += frac * dt;
    }

    if (sv->hit_flash > 0.0f) {
        /* the part of white */
        frac = (float)((sin(sv->hit_flash * 2.0f * 3.1415927f * 2.0f - 1.5707964f) + 1.0) / 2.0);
        sv->colors[HUD_CRAFT].r =
            (uchar)(int)(sv->colors[HUD_CRAFT].r + (255 - sv->colors[HUD_CRAFT].r) * frac);
        sv->colors[HUD_CRAFT].g =
            (uchar)(int)(sv->colors[HUD_CRAFT].g + (255 - sv->colors[HUD_CRAFT].g) * frac);
        sv->colors[HUD_CRAFT].b =
            (uchar)(int)(sv->colors[HUD_CRAFT].b + (255 - sv->colors[HUD_CRAFT].b) * frac);
        sv->colors[HUD_CRAFT].a =
            (uchar)(int)(sv->colors[HUD_CRAFT].a
                         * ((cos(sv->hit_flash * 2.0f * 3.1415927f * 2.0f) + 1.0) / 2.0));
        sv->hit_flash -= 1.0f * dt;
        if (sv->hit_flash < 0.0f) {
            sv->hit_flash = 0.0f;
        }
    }
}

/* Sets missile_id and missile_level, the picture and the upgrade level (0 to 2) that the HUD shows
   for the secondary weapon, from its type and the upgrades among the options. The ion cannon, the
   tow cable and no weapon get those of the plain missile. */
void __cdecl score_SetMissileOverlay(score_vars *sv)
{
    uchar id;
    uchar level;

    switch (current_progress.scnd_type[0]) {
    case SCND_MISSILE:
        id = OVERLAY_NAME_MISSILE;
        level = (current_game.Options[0] & OPTION_MISSILE_UPGRADE) != 0 ? 1 : 0;
        break;
    case SCND_HOMING_MISSILE:
        id = OVERLAY_NAME_MISSILE;
        level = 2;
        break;
    case SCND_CLUSTER_MISSILE:
        id = OVERLAY_NAME_CLUSTER;
        level = (current_game.Options[0] & OPTION_HOMING_CLUSTER_MISSILE) != 0 ? 1 : 0;
        break;
    case SCND_HOMING_CLUSTER_MISSILE:
        id = OVERLAY_NAME_CLUSTER;
        level = 2;
        break;
    case SCND_TORPEDO:
        id = OVERLAY_NAME_TORPEDO;
        level = (current_game.Options[0] & OPTION_TORPEDO_UPGRADE) != 0  ? 1
                : (current_game.Options[0] & OPTION_HOMING_TORPEDO) != 0 ? 2
                                                                         : 0;
        break;
    case SCND_HOMING_TORPEDO:
        id = OVERLAY_NAME_TORPEDO;
        level = 2;
        break;
    case SCND_BOMB:
        id = OVERLAY_NAME_BOMB;
        level = (current_game.Options[0] & OPTION_BOMB_UPGRADE) != 0 ? 1 : 0;
        break;
    default:
        id = OVERLAY_NAME_MISSILE;
        level = 0;
        break;
    }
    sv->missile_id = id;
    sv->missile_level = level;
}

/* Tells whether an input of the pause menu, one of PAUSE_INPUT_, is active now, however long it has
   been. Up and down are the player's pitch axis and controls, left and right the turn axis alone,
   cancel BUTTON_CANCEL of the current joystick, the keyboard or the mouse, whatever the player,
   accept BUTTON_ACCEPT of the same or the player's main fire control. False for any other number, 5
   too, for which score_UpdatePauseMenu asks. */
bool __cdecl score_IsMenuPressed(int player, int action)
{
    int pressed = 0;
    uint buttons = buttons_GetCurrent(0);
    int stick;

    switch (action) {
    case PAUSE_INPUT_UP:
        stick = axis_values[player][AXISFN_PITCH] > 0.2f;
        pressed = controller_IsPressed(player, KEYFN_UP) | stick;
        break;
    case PAUSE_INPUT_DOWN:
        stick = axis_values[player][AXISFN_PITCH] < -0.2f;
        pressed = controller_IsPressed(player, KEYFN_DOWN) | stick;
        break;
    case PAUSE_INPUT_LEFT:
        pressed = axis_values[player][AXISFN_TURN] < -0.2f;
        break;
    case PAUSE_INPUT_RIGHT:
        pressed = axis_values[player][AXISFN_TURN] > 0.2f;
        break;
    case PAUSE_INPUT_CANCEL:
        pressed = (buttons & BUTTON_CANCEL) != 0;
        break;
    case PAUSE_INPUT_ACCEPT:
        pressed = controller_IsPressed(player, KEYFN_FIRE_MAIN) || (buttons & BUTTON_ACCEPT) != 0;
        break;
    }
    return pressed != 0;
}

/* Runs the pause menu for a frame of dt seconds. While it is closed, it opens once the game loop is
   paused, and does nothing before. It fades in, then takes the player's input: moves the selection,
   changes pages, switches, volumes, resumes, or ends the level. On the main page it also reads out the
   objectives that are neither complete nor hidden. Once it has faded out it asks the game loop to end
   the pause. While the free camera is on, an open menu takes no input. */
void __cdecl score_UpdatePauseMenu(score_vars *sv, float dt)
{
    score_menu_item *page;
    score_menu_item *item;
    int sel_count;
    int i;
    float volume;
    float step;
    bool volume_changed;

    if (sv->pause_state == PAUSE_MENU_CLOSED) {
        if (game_loop_state != GAME_LOOP_PAUSED) {
            return;
        }
        sv->pause_state = PAUSE_MENU_FADE_IN;
        sv->pause_fade = 0.0f;
        sv->logo_light_angle = 0.0f;
        sv->pause_sel = 0;
        sv->pause_page = PAUSE_PAGE_MAIN;
        sv->select_held = true;
        sv->save_countdown = 0;
        sv->pause_pulse = 0.0f;
        sv->logo_time = 0.0f;
        sv->repeat_timer = 0.0f;
        sv->field_0xd60 = 0.0f;

        /* the dark square that covers the view */
        sv->pause_node.child = NULL;
        sv->pause_node.parent = NULL;
        sv->pause_node.prev = NULL;
        sv->pause_node.next = NULL;
        sv->pause_node.meshes = &sv->pause_mesh;
        sv->pause_node.field_0x14 = 0;
        hal_mtx_SetTranslate(&sv->pause_node.matrix, 0.0f, 0.0f, 1.0f);

        sv->pause_mesh.prev = NULL;
        sv->pause_mesh.next = NULL;
        sv->pause_mesh.instance_of = NULL;
        sv->pause_mesh.format = (9 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_UNLIT | HAL_MESH_NO_DEPTH_TEST
                                | HAL_MESH_NO_DEPTH_WRITE;
        sv->pause_mesh.fixed_depth = 0.0f;
        sv->pause_mesh.lights = NULL;
        sv->pause_mesh.vertex_num = 4;
        sv->pause_mesh.num_normals = 0;
        sv->pause_mesh.list.face = &sv->pause_group;
        sv->pause_mesh.vertices = sv->pause_verts;
        sv->pause_mesh.normals = NULL;
        hal_InitMesh(&sv->pause_mesh);

        sv->pause_group.prev = NULL;
        sv->pause_group.next = NULL;
        sv->pause_group.faces = &sv->pause_quad;
        sv->pause_group.face_num = 1;

        sv->pause_quad.flags = HAL_FACE_QUAD;
        sv->pause_quad.mode = PAUSE_QUAD_MODE;
        sv->pause_quad.material = 0;
        sv->pause_quad.flags |= HAL_FACE_TRANSPARENT;
        sv->pause_quad.verts[0] = 3;
        sv->pause_quad.verts[1] = 2;
        sv->pause_quad.verts[2] = 1;
        sv->pause_quad.verts[3] = 0;
        sv->pause_quad.color.r = 0;
        sv->pause_quad.color.g = 0;
        sv->pause_quad.color.b = 0;
        sv->pause_quad.color.a = 0;

        /* 1.0 is 256 */
        sv->pause_verts[0].x = sv->pause_verts[0].y = sv->pause_verts[1].y = sv->pause_verts[3].x = -256;
        sv->pause_verts[1].x = sv->pause_verts[2].x = sv->pause_verts[2].y = sv->pause_verts[3].y = 256;
        /* not in the original, whose square ends before the sides of a wide screen */
        if (hal_aspect > 4.0f / 3.0f) {
            sv->pause_verts[1].x = sv->pause_verts[2].x = (short)(int)(hal_aspect * 256.0f);
            sv->pause_verts[0].x = sv->pause_verts[3].x = -sv->pause_verts[1].x;
        }
        sv->pause_verts[0].z = sv->pause_verts[1].z = sv->pause_verts[2].z = sv->pause_verts[3].z = 0;

        sndFXAssignVolGroup2FXId(FX_HANGAR_ACCEPT, PAUSE_VOLGROUP);
        sndFXAssignVolGroup2FXId(FX_HANGAR_MOVE, PAUSE_VOLGROUP);
        sndVolume(MAX_VOLUME, 0, PAUSE_VOLGROUP);

        sv->speech_timer = OBJECTIVE_SPEECH_DELAY;
        sv->speech_objective = 0;
        for (i = 0; i < 3; i++) {
            sv->saved_locked_buttons[i] = locked_buttons[i];
            locked_buttons[i] = 0;
        }
        if ((current_game.Flags & GAME_FLAG_HIGH_RES) == 0) {
            game_loop_hal_flags_on = (game_loop_hal_flags_on & ~0x11u) | 0x4;
            game_loop_hal_flags_off = (game_loop_hal_flags_off | 0x1 | 0x10) & ~0x4u;
        } else {
            game_loop_hal_flags_on |= 0xc;
            /* note: sets every other bit; most likely meant to clear these two, as the branch above does */
            game_loop_hal_flags_off |= ~0xcu;
        }
    }

    sv->logo_light_angle += dt / 4.0f * PI;

    if (sv->pause_state == PAUSE_MENU_FADE_IN) {
        sv->pause_fade += dt / PAUSE_FADE_TIME;
        if (sv->pause_fade >= 1.0f) {
            sv->pause_state = PAUSE_MENU_OPEN;
            sv->pause_fade = 1.0f;
        }
    } else if (sv->pause_state == PAUSE_MENU_FADE_OUT) {
        sv->pause_fade -= dt / PAUSE_FADE_TIME;
        if (sv->pause_fade <= 0.0f) {
            sv->pause_state = PAUSE_MENU_CLOSED;
            game_loop_pending |= GAME_LOOP_REQUEST_END_PAUSE;
            sndFXAssignVolGroup2FXId(FX_HANGAR_ACCEPT, SND_FX_VOLGROUPS);
            sndFXAssignVolGroup2FXId(FX_HANGAR_MOVE, SND_FX_VOLGROUPS);
            for (i = 0; i < 3; i++) {
                locked_buttons[i] = sv->saved_locked_buttons[i];
            }
            if ((current_game.Flags & GAME_FLAG_HIGH_RES) == 0) {
                game_loop_hal_flags_on &= ~0x15u;
                game_loop_hal_flags_off |= 0x15;
            } else {
                game_loop_hal_flags_on &= ~0xcu;
                game_loop_hal_flags_off |= 0xc;
            }
            CopySettingsFromGame();
        }
        /* The HUD comes back during the second half, if it was the pause that took it away. */
        if (game_loop_pause_set_bit8 != 0 && (game_loop_flags & GAME_LOOP_NO_HUD) != 0
            && sv->pause_fade < 0.5f) {
            game_loop_flags &= ~GAME_LOOP_NO_HUD;
        }
    } else if (sv->pause_state == PAUSE_MENU_OPEN) {
        item = PAUSE_PAGE_ITEMS(sv->pause_page);
        page = item;

        if (sv->pause_page == PAUSE_PAGE_MAIN && sv->save_countdown > 0) {
            sv->save_countdown--;
            if (sv->save_countdown == 0) {
                load_save_SaveSettings();
            }
        }

        /* find the selected item, and count those that can be selected */
        sel_count = 0;
        for (i = 0; page[i].flags != PAUSE_ITEM_END; i++) {
            if (page[i].flags & PAUSE_ITEM_SELECTABLE) {
                if (sel_count++ == sv->pause_sel) {
                    item = &page[i];
                }
            }
        }

        if ((current_game.Flags & GAME_FLAG_SPEECH_SILENT) == 0 && sv->pause_page == PAUSE_PAGE_MAIN
            && SpeechGetPlayingText(NULL) < 0) {
            sv->speech_timer -= dt;
            if (sv->speech_timer <= 0.0f) {
                if (score_objective_speech[game_level][sv->speech_objective] != OBJECTIVE_NONE
                    && (current_progress.objectives_hidden & (1 << sv->speech_objective)) == 0
                    && (current_progress.objectives_complete & (1 << sv->speech_objective)) == 0) {
                    SpeechQueueLineFirst(score_objective_speech[game_level][sv->speech_objective]
                                             + SPEECH_OBJECTIVES,
                                         115, 0.0f, SPEECH_WHILE_PAUSED);
                    sv->speaking_objective = sv->speech_objective;
                    sv->speech_objective = (byte)((sv->speech_objective + 1) % NUM_OBJECTIVES);
                    sv->speech_timer = sv->speech_objective == 0 ? OBJECTIVE_REPEAT_DELAY : 0.5f;
                } else {
                    sv->speech_objective = (byte)((sv->speech_objective + 1) % NUM_OBJECTIVES);
                    sv->speech_timer = sv->speech_objective == 0 ? OBJECTIVE_REPEAT_DELAY : 0.1f;
                    sv->speaking_objective = OBJECTIVE_NONE;
                }
            } else {
                sv->speaking_objective = OBJECTIVE_NONE;
            }
        }

        sv->pause_pulse += dt * 1.0f;
        sv->logo_time += dt * 0.75f;
        sv->repeat_timer -= dt;
        sv->field_0xd60 -= dt;

        if (game_loop_free_camera) {
            game_loop_hal_flags_on &= ~0x1du;
            game_loop_hal_flags_off |= 0x1d;
            if (free_camera_game_running) {
                game_loop_flags &= ~GAME_LOOP_FREEZE_GAME;
            } else {
                game_loop_flags |= GAME_LOOP_FREEZE_GAME;
            }
            return;
        }

        if (score_IsMenuPressed(sv->player, PAUSE_INPUT_CANCEL) && sv->pause_page != PAUSE_PAGE_MAIN
            && !sv->select_held) {
            sv->select_held = true;
            sv->pause_page = PAUSE_PAGE_MAIN;
            sv->pause_sel = 0;
            sel_count = 1;
            sv->speech_timer = OBJECTIVE_SPEECH_DELAY;
            sv->speech_objective = 0;
        } else if (score_IsMenuPressed(sv->player, PAUSE_INPUT_ACCEPT)
                   || score_IsMenuPressed(sv->player, 5)) { /* note: never true */
            if (!sv->select_held) {
                sv->select_held = true;
                if (item->flags & PAUSE_ITEM_PAGE) {
                    /* Select the new page's item that leads back to this one, or, where none does, its last. */
                    page = PAUSE_PAGE_ITEMS(item->arg);
                    sel_count = 0;
                    for (i = 0; page[i].flags != PAUSE_ITEM_END; i++) {
                        if (page[i].flags & PAUSE_ITEM_SELECTABLE) {
                            sel_count++;
                            if ((page[i].flags & PAUSE_ITEM_PAGE) && page[i].arg == sv->pause_page) {
                                break;
                            }
                        }
                    }
                    sv->pause_page = (byte)item->arg;
                    sv->pause_sel = (short)(sel_count - 1);
                    sv->speech_timer = OBJECTIVE_SPEECH_DELAY;
                    sv->speech_objective = 0;
                } else if (item->flags & PAUSE_ITEM_LEAVE_LEVEL) {
                    current_progress.outcome = OUTCOME_NONE;
                    game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
                    CopySettingsFromGame();
                } else if (item->flags & PAUSE_ITEM_QUIT) {
                    current_progress.outcome = OUTCOME_QUIT;
                    game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
                    CopySettingsFromGame();
                } else if (item->flags & PAUSE_ITEM_OPTION) {
                    current_game.Options[sv->player] ^= 1 << item->arg;
                    sv->save_countdown = PAUSE_SAVE_DELAY;
                } else if (item->flags & PAUSE_ITEM_GAME_FLAG) {
                    current_game.Flags ^= 1 << item->arg;
                    sv->save_countdown = PAUSE_SAVE_DELAY;
                    if (item->arg == GAME_FLAG_BIT_MONO) {
                        load_save_ApplyAudioSettings();
                    }
                } else if (item->flags & PAUSE_ITEM_LOOP_FLAG) {
                    game_loop_flags ^= 1 << item->arg;
                    sv->save_countdown = PAUSE_SAVE_DELAY;
                } else if (item->flags & PAUSE_ITEM_RESUME) {
                    sv->pause_state = PAUSE_MENU_FADE_OUT;
                }
                sndFXStart(FX_HANGAR_ACCEPT, PAUSE_FX_VOLUME, SND_PAN_CENTER);
            }
        } else {
            sv->select_held = false;
        }

        /* note: from here on item is still the one that was selected when the frame began, also where the
           page has just changed */
        if (item->flags & PAUSE_ITEM_VOLUME) {
            volume_changed = false;
            volume = item->arg == MUSIC_VOLUME     ? (float)current_game.Volumes[MUSIC_VOLUME]
                     : item->arg == EFFECTS_VOLUME ? (float)current_game.Volumes[EFFECTS_VOLUME]
                                                   : (float)current_game.Volumes[VOICE_VOLUME];
            step = dt * 32.0f;
            if (step < 1.0f) {
                /* 1 in 1/30 second; in the original in each frame, however short */
                step = (float)frame_time_Count(dt);
            }
            if (score_IsMenuPressed(sv->player, PAUSE_INPUT_LEFT)) {
                volume -= step;
                if (volume < 0.0f) {
                    volume = 0.0f;
                }
                volume_changed = true;
            } else if (score_IsMenuPressed(sv->player, PAUSE_INPUT_RIGHT)) {
                volume += step;
                if (volume > (float)MAX_VOLUME) {
                    volume = (float)MAX_VOLUME;
                }
                volume_changed = true;
            }
            if (volume_changed) {
                if (item->arg == MUSIC_VOLUME) {
                    current_game.Volumes[MUSIC_VOLUME] = (uchar)(int)volume;
                } else if (item->arg == EFFECTS_VOLUME) {
                    current_game.Volumes[EFFECTS_VOLUME] = (uchar)(int)volume;
                } else {
                    current_game.Volumes[VOICE_VOLUME] = (uchar)(int)volume;
                }
                sv->save_countdown = PAUSE_SAVE_DELAY;
                load_save_ApplyAudioSettings();
            }
        }

        /* the two answers stand side by side, so left and right move between them too */
        if (score_IsMenuPressed(sv->player, PAUSE_INPUT_UP)
            || (item->text_id == GAME_TEXT_RIGHT_ANSWER
                && score_IsMenuPressed(sv->player, PAUSE_INPUT_LEFT))) {
            if (sv->repeat_timer <= 0.0f) {
                sv->repeat_timer = PAUSE_REPEAT_TIME;
                sv->pause_pulse = 0.25f;
                sv->pause_sel--;
                if (sv->pause_sel < 0) {
                    sv->pause_sel = (short)(sel_count - 1);
                }
                sndFXStart(FX_HANGAR_MOVE, PAUSE_FX_VOLUME, SND_PAN_CENTER);
            }
        } else if (score_IsMenuPressed(sv->player, PAUSE_INPUT_DOWN)
                   || (item->text_id == GAME_TEXT_LEFT_ANSWER
                       && score_IsMenuPressed(sv->player, PAUSE_INPUT_RIGHT))) {
            if (sv->repeat_timer <= 0.0f) {
                sv->repeat_timer = PAUSE_REPEAT_TIME;
                sv->pause_pulse = 0.25f;
                sv->pause_sel++;
                if (sv->pause_sel >= sel_count) {
                    sv->pause_sel = 0;
                }
                sndFXStart(FX_HANGAR_MOVE, PAUSE_FX_VOLUME, SND_PAN_CENTER);
            }
        } else {
            sv->repeat_timer = 0.0f;
        }

        if (current_game.Options[sv->player] & OPTION_OVERLAYS) {
            game_loop_flags &= ~GAME_LOOP_OVERLAYS_OFF;
        } else {
            game_loop_flags |= GAME_LOOP_OVERLAYS_OFF;
        }
        if (game_loop_state != GAME_LOOP_PAUSED) {
            sv->pause_state = PAUSE_MENU_FADE_OUT;
        }
    }
}

/* Links the pause menu into the view of draw: its texts, only while it is fully open, a dark square over
   the view, and the turning logo. Does nothing while the free camera is on. It takes the lights out of the view
   whenever it draws the logo.

   Each item of the page that has something to show gets a layer of its own. Its text is laid out with a
   few letters more, some of them on a new line: the glyph behind the text gives its width, the one
   behind that the y of the next line, and then they are cut off again by the layer's width, the number
   of its glyphs. */
void __cdecl score_DrawPauseMenu(DRAW_MSG *draw, score_vars *sv)
{
    char buf[PAUSE_MAX_TEXT];
    score_menu_item *item;
    layer *text_layer;
    hal_node *logo_node;
    obj_common cam_common;
    hal_vec3 vec;
    char *left;
    char *right;
    int value = 0; /* a switch, a volume, a distance to move by, or an index into buf */
    int wrap = PAUSE_WRAP_COLUMN;
    int line_height = 0;
    int bar_width = 0;
    int switch_width = 0; /* of the wider one of "on" and "off" */
    int block_end = 0;    /* on the main page, where the objectives end; what follows is placed apart */
    int selectable;
    int max_width;
    int line;
    int col;
    int i;
    int y;
    float fade;
    float logo_scale;
    float spin_angle;
    bool turned;
    float scale_x; /* these three are not in the original */
    float scale_y;
    int view_height;

    if (game_loop_free_camera) {
        return;
    }

    /* The original places the texts on the screen's own pixels, and so they get small on a large screen. Here they are
       placed on a screen of 640x480, or of another height, and brought to the size of the real one at the end. */
    params_GetTextScale(&scale_x, &scale_y);
    view_height = (int)(draw->view->height / scale_y);

    /* without a speech volume the subtitles cannot be switched */
    if (current_game.Volumes[VOICE_VOLUME] == 0) {
        score_pause_page2[PAUSE_SUBTITLES_ITEM].flags =
            (score_pause_page2[PAUSE_SUBTITLES_ITEM].flags & ~(PAUSE_ITEM_COLOR_MASK | PAUSE_ITEM_SELECTABLE))
            | PAUSE_ITEM_DARK;
    } else {
        score_pause_page2[PAUSE_SUBTITLES_ITEM].flags =
            (score_pause_page2[PAUSE_SUBTITLES_ITEM].flags & ~PAUSE_ITEM_COLOR_MASK) | PAUSE_ITEM_DARK
            | PAUSE_ITEM_SELECTABLE;
    }

    /* Lay out the texts, one below the other from y = 0 on. */
    item = PAUSE_PAGE_ITEMS(sv->pause_page);
    y = 0;
    max_width = 0;
    selectable = 0;
    for (line = 0; item->flags != PAUSE_ITEM_END; line++, item++) {
        text_layer = &sv->pause_layers[line];
        text_layer->prev = line == 0 ? NULL : &sv->pause_layers[line - 1];
        text_layer->next = &sv->pause_layers[line + 1];
        text_layer->height = 1;
        text_layer->width = 1;
        text_layer->map = line == 0 ? sv->pause_map : &text_layer->prev->map[text_layer->prev->width];
        text_layer->offsets =
            line == 0 ? sv->pause_offsets : &text_layer->prev->offsets[text_layer->prev->width];
        text_layer->flags = LAYER_POINT_SAMPLED | LAYER_TILE_OFFSETS | LAYER_COLORED;
        text_layer->depth = draw->view->near_clip;
        text_layer->scale_y = 1.0f;
        text_layer->scale_x = 1.0f;
        text_layer->r = 225;
        text_layer->g = 175;
        text_layer->b = 0;
        text_layer->a = 255;

        if (line_height == 0) {
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, "A\nA", 0, 0);
            line_height = text_layer->offsets[text_layer->width - 1].y;
        }
        if (switch_width == 0) {
            sprintf(buf, "%sA", TextResource_GetText(GAME_TEXT_ON));
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            switch_width = text_layer->offsets[text_layer->width - 1].x;
            sprintf(buf, "%sA", TextResource_GetText(GAME_TEXT_OFF));
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            if (switch_width < text_layer->offsets[text_layer->width - 1].x) {
                switch_width = text_layer->offsets[text_layer->width - 1].x;
            }
        }
        if (bar_width == 0) {
            bar_width = PAUSE_BAR_WIDTH;
        }

        if (item->flags & PAUSE_ITEM_DARK) {
            text_layer->r = 160;
            text_layer->g = 125;
            text_layer->b = 0;
        }
        if (item->flags & PAUSE_ITEM_WHITE) {
            text_layer->r = 255;
            text_layer->g = 255;
            text_layer->b = 255;
        }
        if (item->flags & PAUSE_ITEM_SELECTABLE) {
            if (sv->pause_sel == selectable) {
                text_layer->r =
                    (uchar)(int)(text_layer->r + sin(sv->pause_pulse * PI * 2.0f) * 40.0);
                text_layer->g =
                    (uchar)(int)(text_layer->g + sin(sv->pause_pulse * PI * 2.0f) * 40.0);
            }
            selectable++;
        }

        if (item->flags & PAUSE_ITEM_OBJECTIVE) {
            if (score_objective_texts[game_level][item->text_id] == 0
                || (current_progress.objectives_hidden & (1 << item->text_id)) != 0) {
                line--;
                continue;
            }
            if (sv->speaking_objective == item->text_id) {
                text_layer->r = (uchar)(int)(cos(sv->pause_pulse * PI * 2.0f) * 30.0 + 160.0);
                text_layer->g = (uchar)(int)(cos(sv->pause_pulse * PI * 2.0f) * 30.0 + 125.0);
            }
            sprintf(buf, "# %s", TextResource_GetText(score_objective_texts[game_level][item->text_id]));

            /* Break the lines: a space becomes a newline and three spaces. */
            for (i = 2, col = 0; buf[i] != '\0'; i++, col++) {
                if (col > wrap) {
                    for (col = i; col > 0; col--) {
                        if (buf[col] == ' ') {
                            for (value = col; buf[value] != '\0'; value++) {
                            }
                            /* note: the end of the string is moved too, but nothing checks that buf has the
                               room */
                            for (; value > col; value--) {
                                buf[value + 3] = buf[value];
                            }
                            buf[col] = '\n';
                            col++;
                            buf[col] = ' ';
                            col++;
                            buf[col] = ' ';
                            col++;
                            buf[col] = ' ';
                            i += 3;
                            col = i - col;
                            break;
                        }
                    }
                }
            }
            buf[i] = 'A';
            i++;
            buf[i] = '\n';
            i++;
            buf[i] = 'A';
            i++;
            buf[i] = '\0';
            i++;
            if (current_progress.objectives_complete & (1 << item->text_id)) {
                buf[0] = '$';
                text_layer->r = 70;
                text_layer->g = 225;
                text_layer->b = 70;
            }
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            text_layer->y = (float)y;
            text_layer->width -= 2;
            for (i = 0; i <= text_layer->width; i++) {
                if (max_width < text_layer->offsets[i].x) {
                    max_width = text_layer->offsets[i].x;
                }
            }
            block_end = y + text_layer->offsets[text_layer->width + 1].y;
            y += line_height / 3;
        } else if (item->flags & PAUSE_ITEM_SPACE) {
            y += item->text_id * line_height / 2;
            line--;
            continue;
        } else if (item->flags & PAUSE_ITEM_SWITCH) {
            if (item->flags & PAUSE_ITEM_OPTION) {
                value = current_game.Options[sv->player] & (1 << item->arg);
            } else if (item->flags & PAUSE_ITEM_GAME_FLAG) {
                value = current_game.Flags & (1 << item->arg);
            } else if (item->flags & PAUSE_ITEM_LOOP_FLAG) {
                value = game_loop_flags & (1 << item->arg);
            } else {
                value = 1;
            }
            if (item->flags & PAUSE_ITEM_INVERTED) {
                value = value == 0;
            }
            if ((item->flags & PAUSE_ITEM_GAME_FLAG) && item->arg == GAME_FLAG_BIT_NO_SUBTITLES
                && current_game.Volumes[VOICE_VOLUME] == 0) {
                value = 0;
            }
            /* first the name alone, for the width, then with its state on a line of its own, which the
               second pass brings up beside the name */
            sprintf(buf, "%s  A", TextResource_GetText(item->text_id));
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            if (max_width < text_layer->offsets[text_layer->width - 1].x + switch_width) {
                max_width = text_layer->offsets[text_layer->width - 1].x + switch_width;
            }
            right = TextResource_GetText(value != 0 ? GAME_TEXT_ON : GAME_TEXT_OFF);
            left = TextResource_GetText(item->text_id);
            sprintf(buf, "%s\n%sAAA", left, right);
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            text_layer->y = (float)y;
            text_layer->width -= 2;
        } else if (item->flags & PAUSE_ITEM_BAR_ENDS) {
            right = TextResource_GetText(GAME_TEXT_BAR_RIGHT);
            left = TextResource_GetText(GAME_TEXT_BAR_LEFT);
            sprintf(buf, "%sAA\nA%sAA", left, right);
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            text_layer->y = (float)y;
            text_layer->width -= 2;
            /* the bar goes on the same line */
            y -= text_layer->offsets[text_layer->width + 1].y;
        } else if (item->flags & PAUSE_ITEM_BAR) {
            /* a single glyph, which becomes the bar's texture */
            sprintf(buf, "O\nAA");
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            text_layer->map[0] = sv->wb_mat;
            text_layer->y = (float)y;
            if (item->arg == 0) {
                value = item->text_id == MUSIC_VOLUME     ? current_game.Volumes[MUSIC_VOLUME]
                        : item->text_id == EFFECTS_VOLUME ? current_game.Volumes[EFFECTS_VOLUME]
                                                          : current_game.Volumes[VOICE_VOLUME];
                text_layer->a = 255;
                text_layer->scale_x = (float)bar_width / PAUSE_BAR_TILE_WIDTH / (float)MAX_VOLUME * (float)value;
                if (text_layer->scale_x < 0.01f) {
                    text_layer->scale_x = 1.0f;
                    text_layer->a = 0;
                }
                text_layer->scale_y = 0.8f;
                text_layer->flags |= LAYER_TRANSLUCENT;
                text_layer->x = (float)(-bar_width / 2);
                text_layer->y += 1.0f;
                /* its shade goes on the same line */
                y -= text_layer->offsets[text_layer->width - 1].y;
            } else {
                text_layer->scale_x = ((float)bar_width + 2.0f) / PAUSE_BAR_TILE_WIDTH;
                text_layer->scale_y = 1.0f;
                text_layer->b = 0;
                text_layer->g = 0;
                text_layer->r = 0;
                text_layer->a = 127;
                text_layer->flags |= LAYER_TRANSLUCENT;
                text_layer->x = (float)(-(bar_width + 2) / 2);
            }
            text_layer->width -= 2;
        } else {
            sprintf(buf, "%sA\nA", TextResource_GetText(item->text_id));
            fonts_LayoutText(subtitles_font, text_layer, PAUSE_MAX_TEXT, buf, 0, 0);
            text_layer->width -= 2;
            if (item->text_id == GAME_TEXT_LEFT_ANSWER) {
                text_layer->x = -50.0f; /* params_GetScreenWidth() * -50 / 640 in the original */
            } else if (item->text_id == GAME_TEXT_RIGHT_ANSWER) {
                text_layer->x = (float)(50 - text_layer->offsets[text_layer->width].x); /* as above */
            } else {
                text_layer->x = (float)(-text_layer->offsets[text_layer->width].x / 2);
            }
            text_layer->y = (float)y;
        }
        y += text_layer->offsets[text_layer->width + 1].y;
    }

    if (sv->pause_page == PAUSE_PAGE_MAIN && block_end == 0) {
        block_end = (int)sv->pause_layers[1].y;
    }
    if (block_end > 0) {
        /* the objectives go into the upper half of the view, the rest into the lower */
        y -= block_end;
        value = (view_height / 2 - block_end) / 2 + view_height / 10;
        if (value < 16) {
            value = 16;
        }
        value -= view_height / 2;
    }

    /* Bring the parts of a line side by side, now that the widths are known, and place the lines. */
    item = PAUSE_PAGE_ITEMS(sv->pause_page);
    for (line = 0; item->flags != PAUSE_ITEM_END; line++, item++) {
        text_layer = &sv->pause_layers[line];
        if (item->flags & PAUSE_ITEM_SPACE) {
            line--;
            continue;
        }
        if (item->flags & PAUSE_ITEM_OBJECTIVE) {
            if (score_objective_texts[game_level][item->text_id] == 0
                || (current_progress.objectives_hidden & (1 << item->text_id)) != 0) {
                line--;
                continue;
            }
            text_layer->x = (float)(-max_width / 2);
        } else if (item->flags & PAUSE_ITEM_SWITCH) {
            /* the state, up beside the name, so that it ends at max_width */
            text_layer->width--;
            for (i = 0; i < text_layer->width; i++) {
                if (text_layer->offsets[0].y < text_layer->offsets[i].y) {
                    break;
                }
            }
            for (; i < text_layer->width; i++) {
                text_layer->offsets[i].x =
                    (short)(max_width - (text_layer->offsets[text_layer->width].x - text_layer->offsets[i].x));
                text_layer->offsets[i].y = text_layer->offsets[0].y;
            }
            text_layer->x = (float)(-max_width / 2);
        } else if (item->flags & PAUSE_ITEM_BAR_ENDS) {
            /* the second text, up beside the first with room for the bar between them */
            for (i = 0; i < text_layer->width; i++) {
                if (text_layer->offsets[0].y < text_layer->offsets[i].y) {
                    break;
                }
            }
            /* the letters that only keep a letter's room between each text and the bar */
            text_layer->map[i] = HAL_MATERR;
            text_layer->map[i - 1] = HAL_MATERR;
            text_layer->map[i - 2] = HAL_MATERR;
            text_layer->x = (float)(-bar_width / 2 - text_layer->offsets[i - 1].x);
            value = text_layer->offsets[i - 1].x + bar_width;
            for (; i < text_layer->width; i++) {
                text_layer->offsets[i].x += (short)value;
                text_layer->offsets[i].y = text_layer->offsets[0].y;
            }
        }

        if (block_end > 0 && (float)block_end > text_layer->y) {
            text_layer->y += (float)value;
        } else if (block_end > 0) {
            text_layer->y += (float)((view_height / 2 - y) / 2 - block_end);
        } else {
            text_layer->y += (float)(-y / 2);
        }

        /* not in the original */
        text_layer->x *= scale_x;
        text_layer->y *= scale_y;
        text_layer->scale_x *= scale_x;
        text_layer->scale_y *= scale_y;
        if (scale_x != 1.0f) {
            text_layer->flags &= ~LAYER_POINT_SAMPLED; /* letters of uneven pixels otherwise */
        }
    }

    if (line > 0 && sv->pause_state == PAUSE_MENU_OPEN) {
        sv->pause_layers[line - 1].next = draw->view->front_layers;
        if (sv->pause_layers[line - 1].next != NULL) {
            sv->pause_layers[line - 1].next->prev = &sv->pause_layers[line - 1];
        }
        sv->pause_layers[0].prev = NULL;
        draw->view->front_layers = sv->pause_layers;
    }

    /* The dark square stands across the view, 1.0 in front of the camera. */
    obj_common_SetFromMatrix(&cam_common, &viewports[0].cam->matrix);
    cam_common.pos.x += cam_common.dir.x;
    cam_common.pos.y += cam_common.dir.y;
    cam_common.pos.z += cam_common.dir.z;
    /* note: the copy below overwrites this matrix */
    obj_common_MakeMatrix(&sv->pause_node.matrix, &cam_common, 1.0f);
    gsys_memcpy(&sv->pause_node.matrix, &viewports[0].cam->matrix, sizeof(hal_matrix));
    hal_mtx_Translate(&sv->pause_node.matrix, sv->pause_node.matrix.rot[2], sv->pause_node.matrix.rot[5],
                      sv->pause_node.matrix.rot[8]);
    fade = sv->pause_fade / 0.5f;
    if (fade > 1.0f) {
        fade = 1.0f;
    }
    sv->pause_quad.color.a = (uchar)(int)(128.0f * fade);
    sv->pause_node.next = *draw->lists[2];
    if (sv->pause_node.next != NULL) {
        sv->pause_node.next->prev = &sv->pause_node;
    }
    sv->pause_node.prev = NULL;
    *draw->lists[2] = &sv->pause_node;

    /* The logo grows to its size of 0.18 and turns once while the menu fades in, and goes back the same
       way while it fades out. */
    logo_scale = (float)((1.0 - (cos(sv->pause_fade * PI) + 1.0) / 2.0) * 0.18f);
    spin_angle = (float)((1.0 - (cos(sv->pause_fade * PI) + 1.0) / 2.0) * 360.0);
    if (logo_scale > 0.01f) {
        score_logo_lights[1].dir.x = (float)sin(sv->logo_light_angle);
        score_logo_lights[1].dir.y = (float)cos(sv->logo_light_angle);
        score_logo_lights[1].dir.z = 0.0f;
        hal_vec_Normalize(&score_logo_lights[1].dir);

        /* while it is seen from behind it is turned round, so that it always shows the same side */
        turned = spin_angle > 90.0f && spin_angle < 270.0f;

        /* it sways a few degrees about X and Y */
        vec.x = (float)((sin(sv->logo_time * 30.0f / 39.0f) * 2.5 + sin(sv->logo_time * 30.0f / 67.0f) * 1.2f)
                        * 0.8f);
        vec.y = (float)(spin_angle
                        + (sin(sv->logo_time * 30.0f / 47.0f) * 2.5 + sin(sv->logo_time * 30.0f / 53.0f) * 1.1f)
                              * 0.8f);
        vec.z = 0.0f;
        logo_node = &sv->logo->parts[0];
        hal_mtx_SetScale(&logo_node->matrix, logo_scale, logo_scale, logo_scale);
        hal_mtx_RotateX(&logo_node->matrix, vec.x);
        hal_mtx_RotateY(&logo_node->matrix, vec.y + (turned ? 0.0f : 180.0f));
        hal_mtx_Translate(&logo_node->matrix, 0.0f, 0.0f, 1.0f);

        sv->logo->parts[0].next = *draw->lists[3];
        if (sv->logo->parts[0].next != NULL) {
            sv->logo->parts[0].next->prev = &sv->logo->parts[0];
        }
        *draw->lists[3] = &sv->logo->parts[0];
        sv->logo->parts[0].prev = NULL;

        if (sv->logo_wnd != NULL) {
            /* the reflection on its mesh "wnd_a" moves with an eye that sways about the origin */
            sv->logo_wnd->fn->lights = score_logo_lights;
            vec.x = (float)(cos(sv->logo_time * 30.0f * 1.1f * PI / 180.0f) * 0.1f);
            vec.y = (float)(sin(sv->logo_time * 30.0f * 1.3f * PI / 180.0f) * 0.1f);
            vec.z = (float)(sin(sv->logo_time * 30.0f * PI / 180.0f) * 0.1f - 0.0);
            craft_fx_SetViewCoords(sv->logo_wnd->fn, &sv->logo->parts[0].matrix, &vec);
        }
        draw->view->lights = NULL;
    }
}

/* Counts the level's objectives, the hidden ones too, into current_progress and creates the HUD's
   message object. */
void __cdecl score_CreateHud(void)
{
    int num_objectives = 0;
    int i;

    for (i = 0; i < NUM_OBJECTIVES; i++) {
        if (score_objective_texts[game_level][i] != 0) {
            num_objectives++;
        }
    }
    current_progress.num_objectives = (uchar)num_objectives;
    score_hud_obj = message_CreateObject(score_HudHandler, NULL, OBJ_UMEM_OWN, 100);
}

/* Sends the HUD its restart message and draws the radar's map again around the player. */
void __cdecl score_ResetHud(void)
{
    message_Send(score_hud_obj, MSG_RESTART, NULL);
    radar_Reset();
}

/* Starts the HUD's wipe over the whole view, which takes 1 / speed seconds. With an alpha of 0 in color
   it uncovers the view, with any other it covers it. */
void __cdecl score_StartWipe(hal_rgba *color, float speed)
{
    score_wipe_color = *color;
    message_Send(score_hud_obj, MSG_HUD_START_WIPE, &speed);
}

/* Returns the health of a player's craft as a fraction of its maximum, 0.0 when none is left. */
float __cdecl score_GetHealthFraction(int player)
{
    return players[player].craft.health > 0.0f ? players[player].craft.health / players[player].craft.max_health
                                               : 0.0f;
}
