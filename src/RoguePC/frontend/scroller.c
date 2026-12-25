#include "rs3d_decls.h"

/* scroller.c: the opening crawl, shown before the levels 0, 5, 10 and 15 once the craft has been chosen: the
   logo flies away, the text runs off into the distance and vanishes in fog, the camera moves down to a
   planet, and craft fly by, the player's own first. The text is real geometry: a mesh (scroller_row) for
   each row and a quad (scroller_letter) for each letter, with the materials of a font. Two layer pools, one
   behind the text and the craft and one in front of them, hold the planet's picture and the fade that the
   end of the fly-by or an accept button starts. */

#define SCROLLER_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\scroller.c"

/* current_game.Craft */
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

#ifndef SCREEN_WIDTH
#define SCREEN_WIDTH 640
#endif
#ifndef SCREEN_LEFT
#define SCREEN_LEFT (-320)
#endif

/* scroller_objs, and which of them is which */
#ifndef SCROLLER_MAX_OBJ
#define SCROLLER_MAX_OBJ 2
#endif
#ifndef SCROLLER_OBJ_BACKGROUND
#define SCROLLER_OBJ_BACKGROUND 0
#endif
#ifndef SCROLLER_OBJ_LOGO
#define SCROLLER_OBJ_LOGO 1
#endif

/* The room for one crawl in fly_obj_names and fly_obj_files. */
#ifndef FLY_MAX_OBJS
#define FLY_MAX_OBJS 4
#endif

/* The room for the vertices of a row of the text, four for each letter; a row must not fill it. */
#ifndef SCROLLER_NUM_TEMP_VERTS
#define SCROLLER_NUM_TEMP_VERTS 512
#endif

#ifndef SCROLLER_NUM_LAYERS
#define SCROLLER_NUM_LAYERS 8
#endif
#ifndef SCROLLER_FONT
#define SCROLLER_FONT 3
#endif

/* The width of a row of the text: a wider one is broken at a space. */
#ifndef SCROLLER_ROW_WIDTH
#define SCROLLER_ROW_WIDTH 8.7f
#endif

/* The states of scroller_Run. */
#ifndef SCROLLER_START
#define SCROLLER_START 0
#endif
#ifndef SCROLLER_LOGO
#define SCROLLER_LOGO 1
#endif
#ifndef SCROLLER_TEXT
#define SCROLLER_TEXT 2
#endif
#ifndef SCROLLER_PAN
#define SCROLLER_PAN 3
#endif
#ifndef SCROLLER_FLYBY
#define SCROLLER_FLYBY 4
#endif

#ifndef BUTTONS_ACCEPT
#define BUTTONS_ACCEPT 0x9000
#endif

#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 2
#endif
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif

/* hal_quad.flags */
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

/* The far edge of a letter in its texture: 63/64 of the texture's size, which is 0x1000. */
#ifndef LETTER_UV_END
#define LETTER_UV_END 0xfc0
#endif

/* MusyX */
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
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef LISTENER_SOUND_SPEED
#define LISTENER_SOUND_SPEED 50.0f
#endif

#ifndef FLY_SOUND_FLAGS
#define FLY_SOUND_FLAGS \
    (SND_EMITTER_CONTINOUS | SND_EMITTER_RESTARTABLE | SND_EMITTER_PAUSABLE | SND_EMITTER_DOPPLERFX)
#endif

#ifndef SOUND_GROUP_SCROLLER
#define SOUND_GROUP_SCROLLER 2
#endif
#ifndef SONG_TITLE
#define SONG_TITLE 2 /* a name of song_names; the song of the opening text */
#endif

/* Puts a node at the head of the nodes scroller_view draws. */
#define ADD_NODE(node)                          \
    do {                                        \
        (node)->next = scroller_view.nodes;     \
        if (scroller_view.nodes != NULL) {      \
            (node)->next->prev = (node);        \
        }                                       \
        (node)->prev = NULL;                    \
        scroller_view.nodes = (node);           \
    } while (0)
#ifndef FX_AWING_ENGINE
#define FX_AWING_ENGINE 0xf
#endif
#ifndef FX_XWING_ENGINE
#define FX_XWING_ENGINE 0xe
#endif
#ifndef FX_SPEEDER_ENGINE
#define FX_SPEEDER_ENGINE 0x13
#endif
#ifndef FX_VWING_ENGINE
#define FX_VWING_ENGINE 0x12
#endif
#ifndef FX_YWING_ENGINE
#define FX_YWING_ENGINE 0x11
#endif
#ifndef FX_TIE_ENGINE
#define FX_TIE_ENGINE 0x7
#endif
#ifndef FX_FALCON_ENGINE
#define FX_FALCON_ENGINE 0x2e
#endif
#ifndef FX_NABOO_ENGINE
#define FX_NABOO_ENGINE 0x6f
#endif

/* Not in the original. The sky behind the text is a flat piece that is as wide as the view of a 4 to 3 screen. These are more
   of it, for both sides of a wide screen. */
#define SCROLLER_MAX_SIDE_SKIES 4
static object_inst *scroller_side_skies[SCROLLER_MAX_SIDE_SKIES];
static int scroller_num_side_skies;

/* Not in the original. Puts as many pieces beside the sky as the screen's width needs. */
static void scroller_AddSideSkies(void)
{
    scroller_obj *sky = &scroller_objs[SCROLLER_OBJ_BACKGROUND];
    hal_vec3 *min = &sky->Inst->obj->bound_min;
    hal_vec3 *max = &sky->Inst->obj->bound_max;
    float *rot = sky->Inst->parts[0].matrix.rot;
    float width = (float)(fabs(rot[0]) * (max->x - min->x) + fabs(rot[1]) * (max->y - min->y)
                          + fabs(rot[2]) * (max->z - min->z));
    object_inst *inst;
    int i;

    scroller_num_side_skies = 0;
    for (i = 0; i < SCROLLER_MAX_SIDE_SKIES && hal_aspect > (4.0f / 3.0f) * (i / 2 * 2 + 1.001f); i++) {
        inst = object_CreateInstance(select_craft_GetModelName(sky->Name));
        inst->parts[0].matrix = sky->Inst->parts[0].matrix;
        hal_mtx_Translate(&inst->parts[0].matrix, (i & 1 ? -width : width) * (i / 2 + 1), 0.0f, 0.0f);
        scroller_side_skies[i] = inst;
        scroller_num_side_skies++;
    }
}

/* Not in the original. Makes the planet's picture as wide as the view, where that is wider than the 640 pixels it is made
   for, and keeps its shape. */
static void scroller_WidenPlanet(layer *planet_layer)
{
    float view_width = scroller_view.width / hal_layer_scale_x;

    if (view_width > 640.0f) {
        planet_layer->x = -view_width / 2.0f;
        planet_layer->scale_x = planet_layer->scale_y = view_width / 640.0f;
    }
}

/* Shows the opening crawl number crawl, 0 to 3, from the logo to the end of the fly-by, and returns
   when it has faded out: the logo flies away, the text scrolls and vanishes in the fog, the camera
   moves down while the planet's picture moves up, and the crawl's craft fly by.
   The end of the fly-by starts the fade, and so do the accept buttons of the controller player at any
   time before it. At the end silences every sound, frees the models' instances, the text, the layer
   pools and the level, and marks cutscene crawl + 1 as seen. The planet's picture, the tables of
   object_Init and tex_anim_Init, the reflection map and the craft's effects are not freed here. */
void __cdecl scroller_Run(uchar player, uchar crawl)
{
    hal_node text_node;
    char name[32];
    backdrop *planet;
    layer *planet_layer;
    scroller_obj *logo;
    hal_matrix *mtx;
    hal_vec3 cam_pos;
    float text_height;
    float text_y;
    float scroll_speed;
    float fog_density;
    float fog_start;
    float logo_z;
    float time;
    float camera_y;
    float pan;
    float planet_y;
    float flyby_time;
    float dt;
    float scale;
    float t;
    int frames_since_logo;
    bool show_logo;
    bool flyby_sound;
    bool flyby_done;
    bool skip;
    uchar state;
    uchar i;

    scroller_Init();
    sprintf(name, "planet_%d", crawl);
    planet = backdrop_LoadJpeg(name, HAL_FORMAT_RGB16, 64, 32, 0, game_thread_id);
    if (planet == NULL) {
        _assert("planet", SCROLLER_C_FILE, 189);
    }
    backdrop_SetPos(planet, SCREEN_LEFT, 150);
    planet_layer = backdrop_GetLayer(planet);
    scroller_WidenPlanet(planet_layer); /* not in the original */
    layer_util_AddLayer(scroller_back_pool, planet_layer, 10);
    object_Init();
    object_LoadHMTAndHOB("frontend/starwars/starwars", NULL, 0, 0);
    scroller_SelectPostCrawlCraft(crawl);
    scroller_LoadModels(crawl);
    tex_anim_Init(4);
    craft_fx_LoadReflectionMap("frontend/ref_TM");
    text_height = scroller_BuildText(crawl, &text_node);

    text_y = -5.0f;
    scroll_speed = text_height / 28.8f * 1.05f;
    fog_density = 1.1f;
    fog_start = 15.0f;
    show_logo = true;
    logo_z = 10.6f;
    frames_since_logo = 0;
    time = 0.0f;
    camera_y = 0.0f;
    pan = 0.0f;
    flyby_time = 0.0f;
    flyby_sound = false;
    state = SCROLLER_START;
    scroller_InitSound(crawl);

    for (;;) {
        dt = main_frontend_GetFrameTime();
        time += dt;
        gsys_ReadInput();
        buttons_Poll();
        flyby_done = false;
        FUN_00573d40();
        hal_BeginFrame();

        /* the first view: the object "starwars", with the back pool's layers */
        scroller_view.nodes = NULL;
        scroller_view.front_layers = layer_util_LinkVisibleLayers(scroller_back_pool);
        scroller_SetCamera(camera_y);
        scroller_UpdateSound(dt, camera_y, crawl);
        ADD_NODE(&scroller_objs[SCROLLER_OBJ_BACKGROUND].Inst->parts[0]);
        for (i = 0; i < scroller_num_side_skies; i++) { /* not in the original */
            ADD_NODE(&scroller_side_skies[i]->parts[0]);
        }
        hal_EnableClear(true);
        hal_DrawView(&scroller_view);
        hal_FlushLists();

        /* the second view, over the first: the logo, the text and the craft */
        scroller_view.nodes = NULL;
        scroller_view.front_layers = layer_util_LinkVisibleLayers(scroller_front_pool);
        switch (state) {
        case SCROLLER_START:
            /* The text is drawn in this first frame, then not until the logo is far away. */
            hal_mtx_SetTranslate(&text_node.matrix, 0.6f, text_y, 4.2f);
            hal_mtx_RotateX(&text_node.matrix, -72.0f);
            hal_mtx_Translate(&text_node.matrix, 0.0f, -0.12f, 0.0f);
            ADD_NODE(&text_node);
            state = SCROLLER_LOGO;
            /* fall through */
        case SCROLLER_LOGO:
            logo_z += dt * 10.0f;
            if (logo_z > 140.0f) {
                fog_start = 15.0f;
                fog_density = 1.5f;
                show_logo = false;
                state = SCROLLER_TEXT;
            }
            if (logo_z > 90.0f) {
                text_y -= dt * scroll_speed / 1.65f;
                goto draw_text;
            }
            break;
        case SCROLLER_TEXT:
            text_y -= dt * scroll_speed / 1.65f;
            if (time > 82.5f) {
                fog_density += dt / 2.0f;
                if (fog_density >= 2.5f) {
                    state = SCROLLER_PAN;
                    break;
                }
            }
        draw_text:
            hal_mtx_SetTranslate(&text_node.matrix, 0.2f, text_y, 4.2f);
            hal_mtx_RotateX(&text_node.matrix, -72.0f);
            hal_mtx_Translate(&text_node.matrix, 0.0f, -0.12f, 0.0f);
            ADD_NODE(&text_node);
            break;
        case SCROLLER_PAN:
            pan += dt / 4.0f;
            if (pan > 1.0f) {
                pan = 1.0f;
            }
            camera_y = math_utility_EaseInOut(pan) * 5.0f;
            planet_y = 150.0f - (camera_y > 2.1f ? (camera_y - 2.1f) * 128.0f / 2.9f : 0.0f);
            backdrop_SetPos(planet, SCREEN_LEFT, (short)planet_y);
            scroller_WidenPlanet(backdrop_GetLayer(planet)); /* not in the original */
            if (pan == 1.0f) {
                fog_density = 1.5f;
                fog_start = 20.0f;
                scroller_UncacheText(&text_node);
                state = SCROLLER_FLYBY;
            }
            break;
        case SCROLLER_FLYBY:
            flyby_time += dt;
            if (flyby_time > 0.3f && !flyby_sound) {
                sndFXStart(37, 115, SND_PAN_CENTER);
                flyby_sound = true;
            }
            for (i = 0; i < fly_obj_counts[crawl]; i++) {
                scale = 0.0125f;
                mtx = &fly_objs[i].Inst->parts[0].matrix;
                fly_objs[i].Progress += dt / 7.0f;
                if (fly_objs[i].Progress > 0.98f) {
                    flyby_done = true;
                }
                t = fly_objs[i].Progress;
                t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
                hal_mtx_SetScale(mtx, scale, scale, scale);
                math_utility_PlaceOnSpline(&fly_objs[i].Route, &fly_objs[i].RouteOffset, &fly_objs[i].Pos,
                                           &fly_objs[i].Rot, 4.0f, scale, t);
                hal_mtx_RotateZ(mtx, fly_objs[i].Rot.z);
                hal_mtx_RotateX(mtx, fly_objs[i].Rot.x);
                hal_mtx_RotateY(mtx, fly_objs[i].Rot.y);
                fly_objs[i].Pos.x += 0.625f;
                fly_objs[i].Pos.y += 1.375f;
                hal_mtx_Translate(mtx, fly_objs[i].Pos.x, fly_objs[i].Pos.y, fly_objs[i].Pos.z);
                object_DrawInstance(&scroller_view, fly_objs[i].Inst, &fly_objs[i].Pos,
                                    fly_objs[i].Inst->obj->radius * scale);
                cam_pos.x = 0.0f;
                cam_pos.y = camera_y;
                cam_pos.z = 0.0f;
                craft_fx_Update(fly_objs[i].CraftFX, &cam_pos, 6.0f);
            }
            break;
        }

        if (show_logo == true) {
            mtx = &scroller_objs[SCROLLER_OBJ_LOGO].Inst->parts[0].matrix;
            logo = &scroller_objs[SCROLLER_OBJ_LOGO];
            logo->Pos.z = logo_z;
            hal_mtx_SetScale(mtx, logo->Scale.x * 0.2f, logo->Scale.y * 0.2f, logo->Scale.z * 0.2f);
            hal_mtx_RotateX(mtx, logo->Rot.x);
            hal_mtx_RotateY(mtx, logo->Rot.y);
            hal_mtx_RotateZ(mtx, logo->Rot.z);
            hal_mtx_Translate(mtx, logo->Pos.x, logo->Pos.y, logo->Pos.z * 0.2f);
            ADD_NODE(&scroller_objs[SCROLLER_OBJ_LOGO].Inst->parts[0]);
        } else {
            /* The logo's model goes a few frames after it was last drawn; the planet appears later. */
            frames_since_logo++;
            if (frames_since_logo == 4) {
                object_FreeInstance(scroller_objs[SCROLLER_OBJ_LOGO].Inst);
                scroller_objs[SCROLLER_OBJ_LOGO].Inst = NULL;
            }
            if (frames_since_logo == 8) {
                planet_layer = backdrop_GetLayer(planet);
                layer_util_SetLayerVisible(scroller_back_pool, planet_layer, true);
            }
        }
        hal_SetFog(0, 0, 0, fog_start, fog_density);
        hal_EnableClear(false);
        hal_DrawView(&scroller_view);
        hal_EndFrame();
        hal_RenderFrame();
        CheckSnapKey();

        skip = load_save_GetCutsceneSeen((uchar)(crawl + 1));
        skip = true; /* note: so a crawl never seen before can be skipped too */
        skip = skip && (buttons_GetPressed(player) & BUTTONS_ACCEPT) != 0;
        if (backdrop_UpdateFade(scroller_front_pool, &scroller_view, dt)) {
            break;
        }
        if ((skip || flyby_done) && !backdrop_IsFading()) {
            sndSeqVolume(0, 300, scroller_seq_id, SND_SEQVOL_STOP);
            sndVolume(0, 300, SND_FX_VOLGROUPS);
            backdrop_StartFade(scroller_front_pool, &scroller_view, 16.0f);
        }
    }

    sndSilence();
    while (!sndIsIdle()) {
    }
    hal_WaitIdle();
    backdrop_EndFade(scroller_front_pool, &scroller_view);
    backdrop_Release(planet);
    scroller_ExitSound(crawl);
    scroller_FreeModels(crawl);
    scroller_FreeText(&text_node);
    scroller_Exit();
    load_save_SetCutsceneSeen((uchar)(crawl + 1));
}

/* Sets up scroller_view but for its nodes and its matrix, black fog, the two layer pools, the text's
   font and the level "frontend/starwars", which has the places of the objects and the craft's
   routes. scroller_Exit frees the pools and the level. */
void __cdecl scroller_Init(void)
{
    scroller_view.lights = NULL;
    scroller_view.front_layers = NULL;
    scroller_view.back_layers = NULL;
    scroller_view.width = game_boot_config.display.width; /* always 640 by 300 in the original */
    scroller_view.height = game_boot_config.display.height;
    scroller_view.center_x = scroller_view.width / 2;
    scroller_view.center_y = scroller_view.height / 2;
    scroller_view.fov = 45.0f;
    scroller_view.near_clip = 0.1171875f;
    scroller_view.far_clip = 78.125f;
    hal_SetDitherMode(0);
    hal_SetFogColor(0, 0, 0);
    hal_EnableFog(true);
    scroller_back_pool = layer_util_CreatePool(SCROLLER_NUM_LAYERS);
    scroller_front_pool = layer_util_CreatePool(SCROLLER_NUM_LAYERS);
    fonts_LoadFont(scroller_back_pool, SCROLLER_FONT, 1, 16);
    scroller_level = l3d_LoadDatFile("frontend/starwars");
    if (scroller_level == NULL) {
        _assert("scroller_level != NULL", SCROLLER_C_FILE, 478);
    }
}

/* Frees the level and the two layer pools of scroller_Init and marks the text's font as not loaded,
   which frees none of the font's memory. The fog stays on. */
void __cdecl scroller_Exit(void)
{
    gsys_free(scroller_level);
    fonts_UnloadFont(SCROLLER_FONT);
    gsys_free(scroller_front_pool);
    gsys_free(scroller_back_pool);
}

/* Places the camera, scroller_camera, at (0, y, 0), the lower the larger y is, sets scroller_view's
   matrix to its inverse and returns the camera's matrix, whose x and y axes are scaled by 0.625. */
hal_matrix *__cdecl scroller_SetCamera(float y)
{
    hal_mtx_SetScale(&scroller_camera, 0.625f, 0.625f, 1.0f);
    hal_mtx_Translate(&scroller_camera, 0.0f, y, 0.0f);
    hal_mtx_Invert(&scroller_view.matrix, &scroller_camera);
    return &scroller_camera;
}

/* Builds the text of crawl under node, which is cleared first and needs nothing on entry: a mesh, a
   scroller_row, for each row and a quad, a scroller_letter of Letters, for each letter. Returns the
   text's height. scroller_FreeText frees it all.
   A row ends at a line feed, or at the first space beyond a width of 7.7; one that turns out too wide,
   unless it is centered, is laid out again up to the space before. A '*' centers its row; '{' makes
   the letters after it in the row larger and '}' smaller, and either starts the row's width over. The
   other rows are spread to the full width at their spaces, but for those a line feed or the text's end
   closes.
   A row can have 16 spaces, which nothing checks, and 127 letters. */
float __cdecl scroller_BuildText(uchar crawl, hal_node *node)
{
    hal_vec3 temp_verts[SCROLLER_NUM_TEMP_VERTS];
    byte space_verts[16];
    scroller_row *trow;
    uchar *text;
    uchar *src;
    uchar *row_start;
    uchar *wrap_at;
    float letter_width;
    float letter_height;
    float row_width;
    float shift;
    float x;
    float y;
    uint vert_index;
    int letter_index;
    int first_letter;
    ushort num_letters;
    ushort solid_mat;
    ushort alpha_mat;
    ushort mat;
    ushort i;
    ushort v;
    uchar num_spaces;
    bool centered;
    uchar last_char;
    uchar c;

    text = (uchar *)TextResource_GetText(crawl_text_ids[crawl]);
    num_letters = 0;
    for (i = 0; i < strlen((char *)text); i++) {
        if (text[i] != '\n' && text[i] != '*') {
            num_letters++;
        }
    }
    Letters = gsys_malloc(num_letters * sizeof(scroller_letter), 0);
    if (Letters == NULL) {
        _assert("Letters", SCROLLER_C_FILE, 568);
    }

    src = text;
    y = 0.0f;
    wrap_at = NULL;
    letter_index = 0;
    memset(node, 0, sizeof(hal_node));
    do {
        trow = gsys_malloc(sizeof(scroller_row), 0);
        if (trow == NULL) {
            _assert("trow", SCROLLER_C_FILE, 581);
        }
    restart_row:
        trow->Verts = NULL;
        memset(&trow->Mesh, 0, sizeof(hal_mesh));
        trow->Mesh.format =
            HAL_MESH_FLOAT_VERTICES | HAL_MESH_CACHE | HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_NO_DEPTH_TEST;
        x = 0.0f;
        num_spaces = 0;
        vert_index = 0;
        centered = false;
        letter_width = 1.0f;
        letter_height = 1.0f;
        row_start = src;
        first_letter = letter_index;
        for (;;) {
            last_char = '\0';
            c = *src;
            src++;
            if (c == '\n' || c == '\0' || wrap_at == src || (x > 7.7f && c == ' ')) {
                break;
            }
            switch (c) {
            case ' ':
                /* note: a byte, so a space behind more than 63 letters gets a wrong vertex. */
                space_verts[num_spaces] = (byte)vert_index;
                num_spaces++;
                x += 0.28f;
                break;
            case '*':
                centered = true;
                break;
            case '{':
                letter_width = 1.2f;
                letter_height = 1.8f;
                x = letter_width / 2.0f - 0.5f;
                break;
            case '}':
                letter_width = 1.0f / 1.15f;
                letter_height = 1.0f / 1.3f;
                x = letter_width / 2.0f - 0.5f;
                break;
            default:
                last_char = c;
                alpha_mat = fonts_GetAlphaMaterial(SCROLLER_FONT, c);
                solid_mat = fonts_GetSolidMaterial(SCROLLER_FONT, c);
                mat = alpha_mat == HAL_MATERR ? solid_mat : alpha_mat;
                scroller_InitLetter(&Letters[letter_index], mat, x, y, letter_width, letter_height,
                                    &temp_verts[vert_index], (ushort)vert_index, &scroller_crawl_color);
                vert_index += 4;
                if (vert_index >= SCROLLER_NUM_TEMP_VERTS) {
                    _assert("vert_index < SCROLLER_NUM_TEMP_VERTS", SCROLLER_C_FILE, 687);
                }
                scroller_AddLetter(trow, &Letters[letter_index]);
                x += (float)fonts_GetCharWidth(SCROLLER_FONT, c) / 64.0f * letter_width;
                letter_index++;
                break;
            }
        }

        wrap_at = NULL;
        if (vert_index != 0) {
            trow->Mesh.vertices = gsys_malloc(vert_index * sizeof(hal_vec3), 0);
            trow->Verts = trow->Mesh.vertices;
            if (trow->Verts == NULL) {
                _assert("trow->Verts", SCROLLER_C_FILE, 608);
            }
            gsys_memcpy(trow->Verts, temp_verts, vert_index * sizeof(hal_vec3));
        }
        trow->Mesh.vertex_num = vert_index;
        hal_InitMesh(&trow->Mesh);
        if (vert_index != 0) {
            /* note: last_char is always 0 here, the loop clears it for each character, so the last
               letter's width is not the one that is added. */
            row_width = trow->Verts[vert_index - 4].x +
                        (float)fonts_GetCharWidth(SCROLLER_FONT, last_char) / 64.0f * letter_width;
            if (centered) {
                shift = (SCROLLER_ROW_WIDTH - row_width) / 2.0f;
                for (i = 0; i < vert_index; i++) {
                    trow->Verts[i].x += shift;
                }
            } else {
                shift = num_spaces != 0 ? (SCROLLER_ROW_WIDTH - row_width) / (float)num_spaces
                                        : (SCROLLER_ROW_WIDTH - row_width) / 2.0f;
                if (shift < -0.1f) {
                    /* Too wide: back to the space before the character that ended the row. */
                    gsys_free(trow->Verts);
                    wrap_at = src - 2;
                    while (*wrap_at != ' ') {
                        wrap_at--;
                    }
                    wrap_at++;
                    src = row_start;
                    letter_index = first_letter;
                    goto restart_row;
                }
                if (c != '\n' && c != '\0') {
                    for (i = 0; i < num_spaces; i++) {
                        for (v = space_verts[i]; v < vert_index; v++) {
                            trow->Verts[v].x += shift;
                        }
                    }
                }
            }
            for (i = 0; i < vert_index; i++) {
                trow->Verts[i].x -= SCROLLER_ROW_WIDTH / 2.0f;
            }
        }
        scroller_AddRow(node, trow);
        y += 1.2f;
    } while (c != '\0');

    node->field_0x14 = 0;
    hal_mtx_SetIdentity(&node->matrix);
    return y;
}

/* Makes letter a list of one quad of the given material and color, and writes the quad's corners to
   verts[0] to verts[3]: width by height around (x, y), in the plane z = 0. first_vert is the number
   verts[0] will have among the vertices of the letter's mesh. */
void __cdecl scroller_InitLetter(scroller_letter *letter, ushort material, float x, float y, float width,
                                 float height, hal_vec3 *verts, ushort first_vert, hal_rgba *color)
{
    hal_quad *quad = &letter->Quad;
    int vert;
    int row;
    int col;

    letter->Group.next = letter->Group.prev = NULL;
    letter->Group.faces = quad;
    letter->Group.face_num = 1;
    quad->flags = HAL_FACE_TEXTURED | HAL_FACE_QUAD;
    quad->mode = 0xa0c9005;
    quad->material = 0;
    quad->flags |= HAL_FACE_TRANSPARENT | HAL_FACE_DOUBLE_SIDED;
    quad->material = (uint)material << 16;
    quad->verts[0] = first_vert;
    quad->verts[1] = (ushort)(first_vert + 1);
    quad->verts[2] = (ushort)(first_vert + 3);
    quad->verts[3] = (ushort)(first_vert + 2);
    quad->uv[0] = quad->uv[1] = quad->uv[3] = quad->uv[6] = 0;
    quad->uv[2] = quad->uv[4] = quad->uv[5] = quad->uv[7] = LETTER_UV_END;
    quad->color = *color;

    vert = 0;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            verts[vert].x = ((float)col + -0.5f) * width + x;
            verts[vert].y = ((float)row + -0.5f) * height + y;
            verts[vert].z = 0.0f;
            vert++;
        }
    }
}

/* Uncaches the mesh of every row under node; the text itself stays. */
void __cdecl scroller_UncacheText(hal_node *node)
{
    hal_mesh *mesh;

    for (mesh = node->meshes; mesh != NULL; mesh = mesh->next) {
        hal_Uncache(mesh);
    }
}

/* Frees the text scroller_BuildText built under node: each row's vertices, the rows and Letters.
   node's list of meshes is left as it was, pointing at freed memory. */
void __cdecl scroller_FreeText(hal_node *node)
{
    hal_mesh *mesh;
    scroller_row *row;

    mesh = node->meshes;
    while (mesh != NULL) {
        row = (scroller_row *)mesh; /* scroller_AddRow linked it by its first member */
        mesh = mesh->next;
        if (row->Verts != NULL) {
            gsys_free(row->Verts);
        }
        gsys_free(row);
    }
    gsys_free(Letters);
}

/* Appends letter to the list of faces of row's mesh. letter's own next has to be NULL. */
void __cdecl scroller_AddLetter(scroller_row *row, scroller_letter *letter)
{
    hal_prim_group *tail;

    if (row->Mesh.list.face == NULL) {
        row->Mesh.list.face = &letter->Group;
    } else {
        tail = row->Mesh.list.face;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = &letter->Group;
        letter->Group.prev = tail;
    }
}

/* Appends row's mesh to node's list of meshes. The mesh's own next has to be NULL. */
void __cdecl scroller_AddRow(hal_node *node, scroller_row *row)
{
    hal_mesh *tail;

    if (node->meshes == NULL) {
        node->meshes = &row->Mesh;
    } else {
        tail = node->meshes;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = &row->Mesh;
        row->Mesh.prev = tail;
    }
}

/* Starts the crawl's song, with a reverb, adds a sound emitter at the place of each craft that flies
   by, and the listener at the camera. The first letter of a craft's name picks its sound and its
   volume, fly_objs[].Volume, which scroller_UpdateSound applies; a name with another first letter
   gets neither. The first craft without a name ends the emitters. */
void __cdecl scroller_InitSound(uchar crawl)
{
    hal_matrix *cam;
    hal_vec3 *pos;
    float emitter_vel[3];
    float cam_pos[3];
    float cam_dir[3];
    float cam_up[3];
    uchar i;

    cam = NULL;
    emitter_vel[0] = 0.0f;
    emitter_vel[1] = 0.0f;
    emitter_vel[2] = 0.0f;
    audio_PushGroup(SOUND_GROUP_SCROLLER);
    audio_LoadSong(game_thread_id, SONG_TITLE);
    sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    sndVolume(120, 50, SND_MUSIC_VOLGROUPS);
    scroller_reverb.buf_size = 160;
    scroller_reverb.ref_num = 1;
    scroller_reverb.ref_off[0] = 160;
    scroller_reverb.ref_vol[0] = 120;
    scroller_reverb.fb_vol = 50;
    scroller_reverb.filter = 1;
    scroller_reverb.filter_coef[0] = 1310;
    scroller_reverb.filter_coef[1] = 3932;
    scroller_reverb.filter_coef[2] = 6553;
    scroller_reverb.filter_coef[3] = 2048;
    sndActivateReverb(&scroller_reverb);
    scroller_seq_id = sndSeqPlay(SOUND_GROUP_SCROLLER, SONG_TITLE, audio_GetSongData(SONG_TITLE), NULL);

    for (i = 0; i < fly_obj_counts[crawl]; i++) {
        pos = &fly_objs[i].Pos;
        /* note: the camera is set for each craft, and for a crawl without any cam would stay NULL. */
        cam = scroller_SetCamera(0.0f);
        if (fly_obj_names[crawl][i] == NULL) {
            break;
        }
        switch ((uchar)fly_obj_names[crawl][i][0]) {
        case 'a':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.3f, FLY_SOUND_FLAGS, FX_AWING_ENGINE, 0, 0);
            fly_objs[i].Volume = 120;
            break;
        case 'x':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.5f, FLY_SOUND_FLAGS, FX_XWING_ENGINE, 0, 0);
            fly_objs[i].Volume = 120;
            break;
        case 's':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.0f, FLY_SOUND_FLAGS, FX_SPEEDER_ENGINE, 120, 0);
            fly_objs[i].Volume = 90;
            break;
        case 'v':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.3f, FLY_SOUND_FLAGS, FX_VWING_ENGINE, 120, 0);
            fly_objs[i].Volume = 100;
            break;
        case 'y':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.3f, FLY_SOUND_FLAGS, FX_YWING_ENGINE, 120, 0);
            fly_objs[i].Volume = 100;
            break;
        case 't':
            sndAddEmitterEx(&fly_objs[i].Sound, &pos->x, emitter_vel, 21.0f, 0.6f, FLY_SOUND_FLAGS, FX_TIE_ENGINE, 1,
                            MAX_VOLUME, 40);
            fly_objs[i].Volume = MAX_VOLUME;
            break;
        case 'f':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 12.0f, 0.6f, FLY_SOUND_FLAGS, FX_FALCON_ENGINE, 120, 0);
            fly_objs[i].Volume = 120;
            break;
        case 'k':
            sndAddEmitter(&fly_objs[i].Sound, &pos->x, emitter_vel, 10.0f, 0.7f, FLY_SOUND_FLAGS, FX_NABOO_ENGINE, 90, 0);
            fly_objs[i].Volume = 110;
            break;
        }
    }

    cam_pos[0] = cam->pos[0];
    cam_pos[1] = cam->pos[1];
    cam_pos[2] = cam->pos[2];
    cam_dir[0] = cam->rot[2];
    cam_dir[1] = cam->rot[5];
    cam_dir[2] = cam->rot[8];
    cam_up[0] = -cam->rot[1];
    cam_up[1] = -cam->rot[4];
    cam_up[2] = -cam->rot[7];
    /* note: the heading is passed as the direction too, where scroller_UpdateSound passes the velocity */
    sndAddListener(&scroller_listener, cam_pos, cam_dir, cam_dir, cam_up, 2.0f, 2.0f,
                   LISTENER_SOUND_SPEED, 0, MAX_VOLUME);
}

/* Moves the sounds on by a frame of dt: the listener with the camera, which it places at y, and
   the emitter of each craft that flies by to the craft's place, at its volume times fly_fade. That is
   0 while y is 0 and then rises to 1 in five units of dt. */
void __cdecl scroller_UpdateSound(float dt, float y, uchar crawl)
{
    hal_matrix *cam;
    float cam_pos[3];
    float cam_vel[3];
    float cam_dir[3];
    float cam_up[3];
    float emitter_vel[3];
    ushort i;

    fly_fade = y == 0.0f ? 0.0f : dt / 5.0f + fly_fade;
    if (fly_fade >= 1.0f) {
        fly_fade = 1.0f;
    }

    cam = scroller_SetCamera(y);
    cam_pos[0] = cam->pos[0];
    cam_pos[1] = cam->pos[1];
    cam_pos[2] = cam->pos[2];
    if (dt > 0.0f) {
        cam_vel[0] = (cam_pos[0] - listener_prev_pos.x) / dt;
        cam_vel[1] = (cam_pos[1] - listener_prev_pos.y) / dt;
        cam_vel[2] = (cam_pos[2] - listener_prev_pos.z) / dt;
    } else {
        cam_vel[0] = cam_vel[1] = cam_vel[2] = 0.0f;
    }
    listener_prev_pos.x = cam_pos[0];
    listener_prev_pos.y = cam_pos[1];
    listener_prev_pos.z = cam_pos[2];
    cam_dir[0] = cam->rot[2];
    cam_dir[1] = cam->rot[5];
    cam_dir[2] = cam->rot[8];
    cam_up[0] = -cam->rot[1];
    cam_up[1] = -cam->rot[4];
    cam_up[2] = -cam->rot[7];
    sndUpdateListener(&scroller_listener, cam_pos, cam_vel, cam_dir, cam_up, MAX_VOLUME);

    for (i = 0; i < fly_obj_counts[crawl]; i++) {
        /* note: the way of one frame, not divided by dt as the listener's is */
        emitter_vel[0] = fly_objs[i].Pos.x - fly_objs[i].PrevPos.x;
        emitter_vel[1] = fly_objs[i].Pos.y - fly_objs[i].PrevPos.y;
        emitter_vel[2] = fly_objs[i].Pos.z - fly_objs[i].PrevPos.z;
        fly_objs[i].PrevPos = fly_objs[i].Pos;
        sndUpdateEmitter(&fly_objs[i].Sound, &fly_objs[i].Pos.x, emitter_vel,
                         (uchar)((float)fly_objs[i].Volume * fly_fade));
    }
}

/* Turns off the reverb scroller_InitSound switched on. crawl is not used. */
void __cdecl scroller_ExitSound(uchar crawl)
{
    (void)crawl;
    sndDeactivateReverb();
}

/* Creates the models of the crawl and puts them in their places, which scroller_level gives: the two
   of scroller_objs, the logo in the text's color, and the craft that fly by, each a little further
   behind on one of three routes. The files of scroller_objs have to be loaded; those of the craft
   are loaded here. */
void __cdecl scroller_LoadModels(uchar crawl)
{
    float color[3];
    char route_name[64];
    l3d_object *g;
    l3d_spline *sp;
    scroller_obj *obj;
    hal_mesh *meshes;
    hal_matrix *mtx;
    ushort i;

    i = 0;
    scroller_objs[i].Name = "+starwars";
    i++;
    scroller_objs[i].Name = "-starwars_logo";
    i++;
    if (i != SCROLLER_MAX_OBJ) {
        _assert("i == SCROLLER_MAX_OBJ", SCROLLER_C_FILE, 992);
    }
    for (i = 0; i < SCROLLER_MAX_OBJ; i++) {
        scroller_objs[i].Inst = object_CreateInstance(select_craft_GetModelName(scroller_objs[i].Name));
        if (scroller_objs[i].Inst == NULL) {
            _assert("scroller_objs[i].Inst != NULL", SCROLLER_C_FILE, 997);
        }
        if (i == SCROLLER_OBJ_LOGO) {
            color[0] = (float)scroller_crawl_color.r / 256.0f;
            color[1] = (float)scroller_crawl_color.g / 256.0f;
            color[2] = (float)scroller_crawl_color.b / 256.0f;
            meshes = scroller_objs[i].Inst->obj->root->meshes;
            object_ScaleFaceColors(meshes, color);
        }
        scroller_objs[i].LevelNode = l3d_FindInDat(scroller_level, scroller_objs[i].Name + 1);
        g = scroller_objs[i].LevelNode;
        if (g == NULL) {
            _assert("g != NULL", SCROLLER_C_FILE, 1013);
        }
        scroller_objs[i].Pos = g->position;
        scroller_objs[i].Rot = g->rotation;
        scroller_objs[i].Scale = g->scaling;
        mtx = &scroller_objs[i].Inst->parts[0].matrix;
        obj = &scroller_objs[i];
        hal_mtx_SetScale(mtx, obj->Scale.x, obj->Scale.y, obj->Scale.z);
        hal_mtx_RotateX(mtx, obj->Rot.x);
        hal_mtx_RotateY(mtx, obj->Rot.y);
        hal_mtx_RotateZ(mtx, obj->Rot.z);
        hal_mtx_Translate(mtx, obj->Pos.x, obj->Pos.y, obj->Pos.z);
    }
    scroller_AddSideSkies(); /* not in the original */
    object_SetMeshFormat(scroller_objs[SCROLLER_OBJ_BACKGROUND].Inst, NULL,
                         HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);
    object_SetMeshFormat(scroller_objs[SCROLLER_OBJ_LOGO].Inst, NULL,
                         HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);

    for (i = 0; i < FLY_MAX_OBJS; i++) {
        if (fly_obj_files[crawl][i] == NULL) {
            break;
        }
        object_LoadHMTAndHOB(fly_obj_files[crawl][i], NULL, 1, HAL_MESH_NO_FOG);
    }
    for (i = 0; i < fly_obj_counts[crawl]; i++) {
        fly_objs[i].Inst = object_CreateInstance(fly_obj_names[crawl][i]);
        fly_objs[i].Inst->lod_dists = fly_obj_lod_dists;
        fly_objs[i].Progress = (float)i * -0.05f;
        fly_objs[i].CraftFX = craft_fx_Create(fly_objs[i].Inst);
        if (fly_objs[i].CraftFX == NULL) {
            _assert("fly_objs[i].CraftFX", SCROLLER_C_FILE, 1050);
        }
        sprintf(route_name, "route_%d", i % 3);
        sp = l3d_FindSplineInDat(scroller_level, &fly_objs[i].Route, route_name);
        if (sp == NULL) {
            _assert("sp", SCROLLER_C_FILE, 1055);
        }
        fly_objs[i].RouteOffset = sp->Pos;
        math_utility_PlaceOnSplineUpright(&fly_objs[i].Route, &fly_objs[i].RouteOffset, &fly_objs[i].Pos,
                                          &fly_objs[i].Rot, 0.0f);
        fly_objs[i].PrevPos.x = 0.0f;
        fly_objs[i].PrevPos.y = 0.0f;
        fly_objs[i].PrevPos.z = 0.0f;
    }
}

/* Frees the instances scroller_LoadModels created, the logo's only if scroller_Run has not yet. The
   craft's effects, fly_objs[].CraftFX, are not freed. */
void __cdecl scroller_FreeModels(uchar crawl)
{
    uchar i;

    for (i = 0; i < SCROLLER_MAX_OBJ; i++) {
        if (scroller_objs[i].Inst != NULL) {
            object_FreeInstance(scroller_objs[i].Inst);
        }
    }
    for (i = 0; i < scroller_num_side_skies; i++) { /* not in the original */
        object_FreeInstance(scroller_side_skies[i]);
    }
    for (i = 0; i < fly_obj_counts[crawl]; i++) {
        object_FreeInstance(fly_objs[i].Inst);
    }
}

/* Makes the player's craft, current_game.Craft, the first that flies by after the crawl, and adds its
   model's file to the crawl's files unless it is there or they are full. Does nothing for a craft
   above 8. Both tables keep the change. */
void __cdecl scroller_SelectPostCrawlCraft(uchar crawl)
{
    char *file;
    char *name;
    uchar i;

    switch (current_game.Craft) {
    case CRAFT_XWING:
        file = "pl_crafts/xwing";
        name = "xwing";
        break;
    case CRAFT_YWING:
        file = "pl_crafts/ywing";
        name = "ywing";
        break;
    case CRAFT_AWING:
        file = "pl_crafts/awing";
        name = "awing";
        break;
    case CRAFT_VWING:
        file = "pl_crafts/vwing";
        name = "vwing";
        break;
    case CRAFT_SPEEDER:
        file = "pl_crafts/snowspeeder";
        name = "snowspeeder";
        break;
    case CRAFT_FALCON:
        file = "pl_crafts/falcon";
        name = "falcon";
        break;
    case CRAFT_TIE_INTER:
        file = "imp_stuff/tieinter";
        name = "tie_inter";
        break;
    case CRAFT_T16:
        file = "pl_crafts/t16";
        name = "t16";
        break;
    case CRAFT_NABOO:
        file = "koelsch";
        name = "koelsch";
        break;
    default:
        return;
    }
    fly_obj_names[crawl][0] = name;
    for (i = 0; i < FLY_MAX_OBJS; i++) {
        if (fly_obj_files[crawl][i] == NULL) {
            fly_obj_files[crawl][i] = file;
            break;
        }
        if (strcmp(fly_obj_files[crawl][i], file) == 0) {
            break;
        }
    }
}
