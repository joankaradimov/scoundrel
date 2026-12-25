#include "rs3d_decls.h"

/* sky.c: the sky, an object that the world's handler creates and passes its draw message on to. It draws the
   level's sky model, a dome in eight slices of which only those in view are linked, around the camera,
   continues it downwards (on every level but 10) with quads that fade to world_clear_color, and adds the
   suns of level 0 and the first bonus level, the moons of levels 1 and 5, or the scrolling cloud layers of
   level 10. It also gives the draw message two clear rectangles for the screen on one side of the horizon. */

/* The size the sky's model is drawn at, and how far from the sky's center its suns and moons stand. */
#ifndef SKY_SCALE
#define SKY_SCALE 18.0f
#endif

/* The dome is cut into eight slices around the vertical axis. The records of 0 to 7 hold the slices'
   faces, those of 8 to 15 the quads that go on from their lower edge. */
#ifndef SKY_NUM_SLICES
#define SKY_NUM_SLICES 8
#endif
#ifndef SKY_NUM_PIES
#define SKY_NUM_PIES 16
#endif
#ifndef SKY_SLICE_ANGLE
#define SKY_SLICE_ANGLE 0.7853982f /* 45 degrees */
#endif
#ifndef SKY_MAX_HORIZON_QUADS
#define SKY_MAX_HORIZON_QUADS 30
#endif
/* A vertex whose y is less than this far from the greatest one in the model's quads lies on the
   model's lower edge. */
#ifndef SKY_EDGE_TOLERANCE
#define SKY_EDGE_TOLERANCE 10
#endif

#ifndef CLOUD_NUM_PARTS
#define CLOUD_NUM_PARTS 50
#endif
#ifndef CLOUD_NUM_LAYERS
#define CLOUD_NUM_LAYERS 4
#endif
#ifndef CLOUD_NUM_PICTURES
#define CLOUD_NUM_PICTURES 7
#endif
/* Every picture has two quads, the second one in another color, for the last layer. */
#ifndef CLOUD_NUM_QUADS
#define CLOUD_NUM_QUADS 14
#endif
#ifndef CLOUD_GRID_SIZE
#define CLOUD_GRID_SIZE 4
#endif
#ifndef CLOUD_NUM_TILES
#define CLOUD_NUM_TILES 16
#endif
#ifndef CLOUD_TILE_SIZE
#define CLOUD_TILE_SIZE 30.0f
#endif
/* A tile whose picture sky_DrawClouds has yet to roll. */
#ifndef CLOUD_TILE_NEW
#define CLOUD_TILE_NEW 0xff
#endif

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif

#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16
#endif
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif

#ifndef HAL_MESH_INSTANCE
#define HAL_MESH_INSTANCE 0x4
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8 /* compile into the mesh's own list */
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
#ifndef HAL_MESH_FIXED_DEPTH
#define HAL_MESH_FIXED_DEPTH 0x80000 /* all of it is drawn at one depth */
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22 /* an index into hal_dither_modes; 0 takes the mode of the game */
#endif
/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif
/* What the meshes of the suns, the moons and the clouds have in common */
#ifndef SKY_BACKDROP_FORMAT
#define SKY_BACKDROP_FORMAT (HAL_MESH_NO_FOG | HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_NO_DEPTH_TEST)
#endif
/* The dome's meshes; each level adds bits of its own. */
#ifndef SKY_DOME_FORMAT
#define SKY_DOME_FORMAT                                                                        \
    (HAL_MESH_CACHE | HAL_MESH_NO_FOG | HAL_MESH_NO_DEPTH_TEST | HAL_MESH_FIXED_DEPTH | HAL_MESH_UNLIT | 0x200000)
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
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif

/* A face's mode holds the size of its record and where in it the vertex indexes start, in dwords. */
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef FACE_BYTES
#define FACE_BYTES(face) (((face)->mode & HAL_FACE_MODE_SIZE) >> 22)
#endif
#ifndef FACE_VERTS
#define FACE_VERTS(face) ((ushort *)((uchar *)(face) + (((face)->mode & HAL_FACE_MODE_VERTICES) >> 16)))
#endif
#ifndef NEXT_FACE
#define NEXT_FACE(face) ((sky_horizon_face *)((uchar *)(face) + FACE_BYTES(face)))
#endif

/* 1.0 in a texture coordinate */
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000
#endif

#ifndef HALF_DEG_TO_RAD
#define HALF_DEG_TO_RAD 0.008726646f
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10 /* game_level */
#endif
#ifndef LEVEL_JADE_MOON
#define LEVEL_JADE_MOON 5
#endif

/* The message handler of the sky. MSG_NEW allocates its record, loads the level's sky model and makes
   the suns, the moon or the clouds of the five levels that have some; MSG_DELETE frees the instances
   and the clouds, but not the record; MSG_DRAW places the sky around the camera of the first viewport,
   links it into the first list of param, a DRAW_MSG, and has sky_AddHorizonRects add to its clear
   rectangles. Other messages do nothing. Always returns 1. */
int __cdecl sky_Handler(message_obj *obj, ushort msg, void *param)
{
    char name[40];
    obj_common cam_frame;
    obj_common moon_frame;
    hal_vec3 center;
    sky_vars *sv;
    DRAW_MSG *draw;
    camera *cam;
    hal_node *node;
    int i;

    sv = obj->data;
    switch (msg) {
    case MSG_NEW:
        sv = gsys_malloc(sizeof(sky_vars), 0);
        obj->data = sv;
        if (sv == NULL) {
            _assert("sv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 818);
        }

        /* The level's letter in the sky's file name; some levels share another's sky. */
        i = current_game.Level;
        if (cutscene_playing && i == 19) {
            i = 0;
        }
        if (cutscene_playing && cutscene_is_ending) {
            i = LEVEL_SILVER_BONUS;
        }
        switch (i) {
        case 9:
            i = 8;
            break;
        case LEVEL_BRONZE_BONUS:
            i = 0;
            break;
        case LEVEL_SILVER_BONUS:
            i = 5;
            break;
        }
        sprintf(name, "level/sky_%c", i < 10 ? i + '0' : i + ('a' - 10));
        object_LoadHMTAndHOB(name, NULL, 0, 0);
        sv->inst = object_CreateInstance("sky");
        if (sv->inst == NULL) {
            _assert("sv->inst != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 843);
        }
        sky_BuildHorizon(sv);

        if (cutscene_playing && cutscene_is_ending) {
            sv->y_offset = 7.0f;
            sv->y_divisor = 1.5f;
        } else {
            /* note: scaled up and down again by the same number */
            sv->y_offset = params_GetSkyYOffset() * SKY_SCALE / SKY_SCALE;
            sv->y_divisor = params_GetSkyYDivisor() * SKY_SCALE / SKY_SCALE;
        }
        sv->field_0x0 = 0;
        sv->num_moons = 0;
        sv->clouds = NULL;

        switch (game_level) {
        case LEVEL_TALORAAN:
            sky_CreateClouds(sv);
            break;
        case LEVEL_JADE_MOON:
            object_LoadHMTAndHOB("gnrc_stuff/jade_moon", NULL, 0, 0);
            sv->moons[0] = object_CreateInstance("jade_moon");
            if (sv->moons[0] == NULL) {
                _assert("sv->moons[0] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 878);
            }
            sky_PlaceMoon(&sv->moon_pos[0], 2.0f, 0.0f, 0.0f, 13.0f);
            sv->moon_scale[0] = 2.0f;
            object_SetMeshFormat(sv->moons[0], NULL, (1 << HAL_MESH_DITHER_SHIFT) | SKY_BACKDROP_FORMAT, 0);
            sv->num_moons = 1;
            break;
        case 0:
        case LEVEL_BRONZE_BONUS:
            object_LoadHMTAndHOB("gnrc_stuff/tat_sun", NULL, 0, 0);
            sv->moons[0] = object_CreateInstance("tat_sun");
            if (sv->moons[0] == NULL) {
                _assert("sv->moons[0] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 889);
            }
            sky_PlaceMoon(&sv->moon_pos[0], 1.8f, 0.0f, 0.0f, 0.0f);
            sv->moon_scale[0] = 1.4f;
            object_SetMeshFormat(sv->moons[0], NULL, EFFECT_MESH_FORMAT | SKY_BACKDROP_FORMAT, 0);
            sv->moons[1] = object_CreateInstance("tat_sun2");
            if (sv->moons[1] == NULL) {
                _assert("sv->moons[1] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 895);
            }
            sky_PlaceMoon(&sv->moon_pos[1], 1.8f, -10.0f, 15.0f, 0.0f);
            sv->moon_scale[1] = 1.5f;
            object_SetMeshFormat(sv->moons[1], NULL, EFFECT_MESH_FORMAT | SKY_BACKDROP_FORMAT, 0);
            sv->num_moons = 2;
            break;
        case 1:
            object_LoadHMTAndHOB("gnrc_stuff/bark_moon", NULL, 0, 0);
            sv->moons[0] = object_CreateInstance("moon");
            if (sv->moons[0] == NULL) {
                _assert("sv->moons[0] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 905);
            }
            sky_PlaceMoon(&sv->moon_pos[0], 1.8f, 5.0f, 30.0f, 0.0f);
            sv->moon_scale[0] = 1.0f;
            object_SetMeshFormat(sv->moons[0], NULL, SKY_BACKDROP_FORMAT, 0);
            sv->num_moons = 1;
            break;
        }

        sv->light_dir = world_hmap.lights[0]->dir;
        sv->field_0xd90 = 0;
        break;

    case MSG_DELETE:
        for (i = 0; i < sv->num_moons; i++) {
            object_FreeInstance(sv->moons[i]);
        }
        object_FreeInstance(sv->inst);
        if (sv->clouds != NULL) {
            gsys_free(sv->clouds->c_mat);
            gsys_free(sv->clouds);
        }
        break;

    case MSG_DRAW:
        draw = param;
        cam = viewports[0].cam;
        obj_common_SetFromMatrix(&cam_frame, &cam->matrix);
        if (sv->inst == NULL) {
            break;
        }

        sv->scale = SKY_SCALE;
        for (i = 0; i < SKY_NUM_PIES; i++) {
            sv->pie_meshes[i].fixed_depth = draw->view->far_clip - 0.2f;
        }

        center.x = cam_frame.pos.x;
        center.y = cam_frame.pos.y / sv->y_divisor + sv->y_offset;
        center.z = cam_frame.pos.z;

        for (i = 0; i < sv->num_moons; i++) {
            node = sv->moons[i]->parts;
            moon_frame.pos.x = center.x + sv->moon_pos[i].x;
            moon_frame.pos.y = center.y + sv->moon_pos[i].y;
            moon_frame.pos.z = center.z + sv->moon_pos[i].z;
            moon_frame.dir.x = -(moon_frame.pos.x - cam_frame.pos.x);
            moon_frame.dir.y = -(moon_frame.pos.y - cam_frame.pos.y);
            moon_frame.dir.z = -(moon_frame.pos.z - cam_frame.pos.z);
            if (game_level == 0) {
                moon_frame.down = cam_frame.down;
            } else {
                moon_frame.down.x = 0.0f;
                moon_frame.down.y = 1.0f;
                moon_frame.down.z = 0.0f;
            }
            obj_common_Orthonormalize(&moon_frame);
            obj_common_MakeMatrix(&node->matrix, &moon_frame, sv->moon_scale[i]);

            node->next = *draw->lists[0];
            if (node->next != NULL) {
                node->next->prev = node;
            }
            *draw->lists[0] = node;
            node->prev = NULL;
        }

        if (sv->clouds != NULL) {
            sky_DrawClouds(draw->lists[0], draw->view, sv, &cam_frame, &center);
        }

        node = sv->inst->parts;
        hal_mtx_SetScale(&node->matrix, sv->scale, sv->scale, sv->scale);
        hal_mtx_Translate(&node->matrix, center.x, center.y, center.z);
        sky_LinkPieMeshes(&cam_frame, sv);
        sky_AddHorizonRects(draw, sv, &cam_frame);

        node->next = *draw->lists[0];
        if (node->next != NULL) {
            node->next->prev = node;
        }
        *draw->lists[0] = node;
        node->prev = NULL;
        break;
    }
    return 1;
}

/* Allocates sv->clouds and fills it: the materials of "gnrc_stuff/tl_clouds", the parts and meshes
   sky_DrawClouds links into the view, a quad for each of the seven pictures in each of two colors,
   and the four layers, with every tile still to be rolled. */
void __cdecl sky_CreateClouds(sky_vars *sv)
{
    sky_clouds *cv;
    sky_cloud_layer *layer;
    hal_quad *quad;
    hal_rgba *color;
    int layer_idx;
    int i;

    cv = gsys_malloc(sizeof(sky_clouds), 0);
    sv->clouds = cv;
    if (cv == NULL) {
        _assert("cv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 120);
    }
    cv->c_mat = hal_helper_LoadMaterialList("gnrc_stuff/tl_clouds", NULL, NULL, 0, 0);
    if (cv->c_mat == NULL) {
        _assert("cv->c_mat != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 122);
    }

    for (i = 0; i < CLOUD_NUM_PARTS; i++) {
        cv->parts[i].child = NULL;
        cv->parts[i].parent = NULL;
        cv->parts[i].prev = NULL;
        cv->parts[i].next = NULL;
        cv->parts[i].meshes = &cv->meshes[i];
        cv->parts[i].field_0x14 = 0;
        cv->meshes[i].prev = NULL;
        cv->meshes[i].next = NULL;
        cv->meshes[i].instance_of = NULL;
        cv->meshes[i].format = HAL_MESH_INSTANCE;
        cv->meshes[i].fixed_depth = 0.0f;
        cv->meshes[i].lights = NULL;
        cv->meshes[i].vertex_num = 4;
        cv->meshes[i].num_normals = 0;
        cv->meshes[i].list.face = NULL;
        cv->meshes[i].vertices = sky_cloud_vertices;
        cv->meshes[i].normals = NULL;
        hal_InitMesh(&cv->meshes[i]);
        cv->field_0x2548[i] = 0xff;
        cv->field_0x257a[i] = (uchar)i;
    }

    for (i = 0, quad = cv->quads; i < CLOUD_NUM_QUADS; i++, quad++) {
        cv->meshes[i].prev = NULL; /* note: the mesh of a part again, where the quad's looks meant */
        cv->quad_meshes[i].next = NULL;
        cv->quad_meshes[i].instance_of = NULL;
        cv->quad_meshes[i].format =
            (2 << HAL_MESH_DITHER_SHIFT) | 0x2000000 | HAL_MESH_UNLIT | SKY_BACKDROP_FORMAT | HAL_MESH_CACHE;
        cv->quad_meshes[i].fixed_depth = 0.0f;
        cv->quad_meshes[i].lights = NULL;
        cv->quad_meshes[i].vertex_num = 4;
        cv->quad_meshes[i].num_normals = 0;
        cv->quad_meshes[i].list.face = &cv->quad_lists[i];
        cv->quad_meshes[i].vertices = sky_cloud_vertices;
        cv->quad_meshes[i].normals = NULL;
        hal_InitMesh(&cv->quad_meshes[i]);
        cv->quad_lists[i].prev = NULL;
        cv->quad_lists[i].next = NULL;
        cv->quad_lists[i].faces = &cv->quads[i];
        cv->quad_lists[i].face_num = 1;

        cv->quads[i].flags = HAL_FACE_TEXTURED | HAL_FACE_QUAD;
        cv->quads[i].mode = 0xa0c9005;
        cv->quads[i].material = 0;
        quad->flags |= HAL_FACE_DOUBLE_SIDED | HAL_FACE_TRANSPARENT;
        quad->material = (uint)cv->c_mat[i % CLOUD_NUM_PICTURES] << 16;
        quad->verts[0] = 0;
        quad->verts[3] = 1;
        quad->verts[2] = 2;
        quad->verts[1] = 3;
        quad->uv[0] = 0;
        quad->uv[1] = 0;
        quad->uv[6] = HAL_UV_ONE;
        quad->uv[7] = 0;
        quad->uv[4] = HAL_UV_ONE;
        quad->uv[5] = HAL_UV_ONE;
        quad->uv[2] = 0;
        quad->uv[3] = HAL_UV_ONE;
        color = &quad->color;
        if (i < CLOUD_NUM_PICTURES) {
            color->r = 0xc3;
            color->g = 0xa3;
            color->b = 0x77;
        } else {
            color->r = 0xb6;
            color->g = 0x8c;
            color->b = 0x57;
        }
        color->a = 0xff;
    }

    for (layer_idx = 0; layer_idx < CLOUD_NUM_LAYERS; layer_idx++) {
        layer = &cv->layers[layer_idx];
        layer->y_offset = layer_idx == 0 ? 5.0f : layer_idx == 1 ? -5.0f : layer_idx == 2 ? 15.0f : -15.0f;
        layer->parallax = layer_idx == 0 || layer_idx == 1 ? 1.0f : 0.5f;
        layer->scroll_z = 0.0f;
        layer->scroll_x = 0.0f;
        layer->last_z = 0.0f;
        layer->last_x = 0.0f;
        for (i = 0; i < CLOUD_NUM_TILES; i++) {
            layer->tiles[i] = CLOUD_TILE_NEW;
        }
    }
    cv->field_0x25ac = 49;
}

/* Scrolls the four cloud layers of sv->clouds, which must exist, by how far center has moved since
   the last call (in the first, since 0) times the layer's parallax, and links their tiles that view
   can see into list, 50 at most for all layers together. A layer is a grid of 4 x 4 tiles around
   center; a tile that scrolls in gets a random picture. Each layer is also tilted about the camera: by its
   full angle where the camera looks level, by less the more it looks up or down. */
void __cdecl sky_DrawClouds(hal_node **list, hal_view *view, sky_vars *sv, obj_common *cam, hal_vec3 *center)
{
    sky_clouds *clouds;
    sky_cloud_layer *layer;
    hal_node *part;
    hal_matrix tilt_mtx;
    hal_quat tilt_rot;
    hal_vec3 tilt_axis;
    hal_vec3 flat_dir;
    hal_vec3 tile_pos;
    float abs_dir_y;
    float tilt;
    float off_x;
    float off_z;
    int num_parts;
    int layer_idx;
    int i;
    int j;

    clouds = sv->clouds;
    num_parts = 0;
    for (layer_idx = 0; layer_idx < CLOUD_NUM_LAYERS; layer_idx++) {
        layer = &clouds->layers[layer_idx];
        tile_pos.y = center->y + layer->y_offset;

        layer->scroll_x += center->x * layer->parallax - layer->last_x;
        if (layer->scroll_x < 0.0f) {
            layer->scroll_x = (float)(CLOUD_TILE_SIZE - fmod(-layer->scroll_x, CLOUD_TILE_SIZE));
            for (j = 0; j < CLOUD_GRID_SIZE; j++) {
                for (i = CLOUD_GRID_SIZE - 1; i > 0; i--) {
                    layer->tiles[j * CLOUD_GRID_SIZE + i] = layer->tiles[j * CLOUD_GRID_SIZE + i - 1];
                }
                layer->tiles[j * CLOUD_GRID_SIZE] = CLOUD_TILE_NEW;
            }
        } else if (layer->scroll_x > CLOUD_TILE_SIZE) {
            layer->scroll_x = (float)fmod(layer->scroll_x, CLOUD_TILE_SIZE);
            for (j = 0; j < CLOUD_GRID_SIZE; j++) {
                for (i = 1; i < CLOUD_GRID_SIZE; i++) {
                    layer->tiles[j * CLOUD_GRID_SIZE + i - 1] = layer->tiles[j * CLOUD_GRID_SIZE + i];
                }
                layer->tiles[j * CLOUD_GRID_SIZE + i - 1] = CLOUD_TILE_NEW;
            }
        }
        layer->last_x = center->x * layer->parallax;

        layer->scroll_z += center->z * layer->parallax - layer->last_z;
        if (layer->scroll_z < 0.0f) {
            layer->scroll_z = (float)(CLOUD_TILE_SIZE - fmod(-layer->scroll_z, CLOUD_TILE_SIZE));
            for (j = CLOUD_GRID_SIZE - 1; j > 0; j--) {
                for (i = 0; i < CLOUD_GRID_SIZE; i++) {
                    layer->tiles[j * CLOUD_GRID_SIZE + i] = layer->tiles[(j - 1) * CLOUD_GRID_SIZE + i];
                }
            }
            for (i = 0; i < CLOUD_GRID_SIZE; i++) {
                layer->tiles[i] = CLOUD_TILE_NEW;
            }
        } else if (layer->scroll_z > CLOUD_TILE_SIZE) {
            layer->scroll_z = (float)fmod(layer->scroll_z, CLOUD_TILE_SIZE);
            for (j = 1; j < CLOUD_GRID_SIZE; j++) {
                for (i = 0; i < CLOUD_GRID_SIZE; i++) {
                    layer->tiles[(j - 1) * CLOUD_GRID_SIZE + i] = layer->tiles[j * CLOUD_GRID_SIZE + i];
                }
            }
            for (i = 0; i < CLOUD_GRID_SIZE; i++) {
                layer->tiles[(CLOUD_GRID_SIZE - 1) * CLOUD_GRID_SIZE + i] = CLOUD_TILE_NEW;
            }
        }
        layer->last_z = center->z * layer->parallax;

        /* tilt goes from 1 where the camera looks level to 0 where it looks straight up or down. */
        abs_dir_y = (float)fabs(cam->dir.y);
        if (abs_dir_y < 0.999f) {
            tilt = 1.0f - hal_Asin(abs_dir_y) * 0.63661975f;
            tilt = (float)((1.0 - sin((0.5f - tilt) * 3.1415927f)) * 0.5);
            flat_dir.x = cam->dir.x;
            flat_dir.y = 0.0f;
            flat_dir.z = cam->dir.z;
            hal_vec_Normalize(&flat_dir);
            tilt_axis.x = flat_dir.z;
            tilt_axis.y = 0.0f;
            tilt_axis.z = -flat_dir.x;
            hal_quat_SetAxisAngle(&tilt_rot, &tilt_axis, sky_cloud_tilts[layer_idx] * tilt);
            hal_mtx_SetRotateQuat(&tilt_rot, &tilt_mtx);
            hal_mtx_Translate(&tilt_mtx, cam->pos.x, cam->pos.y, cam->pos.z);
        } else {
            tilt = 0.0f;
        }

        for (off_z = -CLOUD_TILE_SIZE, i = 0; i < CLOUD_NUM_TILES && num_parts < CLOUD_NUM_PARTS;
             off_z += CLOUD_TILE_SIZE) {
            for (off_x = -CLOUD_TILE_SIZE, j = 0; j < CLOUD_GRID_SIZE; off_x += CLOUD_TILE_SIZE, i++, j++) {
                if (layer->tiles[i] == CLOUD_TILE_NEW) {
                    layer->tiles[i] = (uchar)(rand() % CLOUD_NUM_PICTURES);
                }
                tile_pos.x = center->x - layer->scroll_x + off_x;
                tile_pos.z = center->z - layer->scroll_z + off_z;
                if (hal_IsSphereVisible(view, NULL, &tile_pos, CLOUD_TILE_SIZE, NULL)) {
                    part = &clouds->parts[num_parts];
                    clouds->meshes[num_parts].instance_of =
                        &clouds->quad_meshes[layer_idx > 2 ? layer->tiles[i] + CLOUD_NUM_PICTURES : layer->tiles[i]];
                    hal_mtx_SetScale(&part->matrix, CLOUD_TILE_SIZE, 1.0f, CLOUD_TILE_SIZE);
                    hal_mtx_Translate(&part->matrix, tile_pos.x, tile_pos.y, tile_pos.z);
                    if (tilt != 0.0f) {
                        hal_mtx_Translate(&part->matrix, -cam->pos.x, -cam->pos.y, -cam->pos.z);
                        hal_mtx_Multiply(&tilt_mtx, &part->matrix, &part->matrix);
                    }
                    part->next = *list;
                    if (part->next != NULL) {
                        part->next->prev = part;
                    }
                    part->prev = NULL;
                    *list = part;
                    num_parts++;
                    if (num_parts >= CLOUD_NUM_PARTS) {
                        break;
                    }
                }
            }
        }
    }
}

/* Sorts the faces of the loaded "sky" model into eight slices around the vertical axis and builds
   sv's meshes from them, two for each slice: one with the slice's faces, which are put into the
   model's own face memory again in the order of the slices, and one with a new quad for each of its
   four-cornered faces that touches the model's lower edge. The new quad goes on downward from that
   edge by the level's horizon y offset and is colored from the level's horizon color at the edge to
   world_clear_color. There are 30 such quads at most, and none on level 10. */
void __cdecl sky_BuildHorizon(sky_vars *sv)
{
    ushort *pie_faces[SKY_NUM_PIES]; /* the faces of each mesh, as offsets into the model's */
    ushort pie_num[SKY_NUM_PIES];
    hob_object *sky_obj;
    hal_prim_group *group;
    hal_vec3s *verts;
    hal_vec3s *vert;
    sky_horizon_face *face;
    ushort *idx;
    uchar *nf;
    uint pie_format;
    uint horizon_format;
    uint horizon_color;
    ushort offset;
    short mid_x;
    short mid_z;
    int max_x;
    int max_y;
    int y_offset;
    int num_horizon;
    int sector;
    int corner;
    int i;
    int j;

    max_y = -20000;
    max_x = -20000;
    pie_format = params_GetHorizonFormat0() | SKY_DOME_FORMAT;
    horizon_format = params_GetHorizonFormat1() | SKY_DOME_FORMAT;
    params_GetHorizonColor(&horizon_color);
    sky_obj = object_FindObject("sky");
    group = sky_obj->root->meshes->list.face;
    verts = sky_obj->root->meshes->vertices;
    hal_FindMaterial("sky_horizon"); /* note: nothing uses the material it finds */

    for (i = 0; i < SKY_NUM_PIES; i++) {
        pie_faces[i] = gsys_malloc(group->face_num * sizeof(ushort), 0);
        if (pie_faces[i] == NULL) {
            _assert("pie_faces[i] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 386);
        }
        pie_num[i] = 0;
    }

    /* y grows downward: the greatest one is the lower edge's. */
    for (i = 0, offset = 0, face = group->faces; (uint)i < group->face_num; i++) {
        idx = FACE_VERTS(face);
        if (face->flags & HAL_FACE_QUAD) {
            for (j = 0; j < 4; j++) {
                if (max_y < verts[idx[j]].y) {
                    max_y = verts[idx[j]].y;
                }
                if (max_x < verts[idx[j]].x) {
                    max_x = verts[idx[j]].x;
                }
            }
        }
        face = NEXT_FACE(face);
    }
    sv->horizon_y = (float)max_y / 256.0f;
    sv->horizon_radius = (float)max_x / 256.0f;

    for (i = 0, num_horizon = 0, offset = 0, face = group->faces; (uint)i < group->face_num; i++) {
        idx = FACE_VERTS(face);
        mid_x = (short)(verts[idx[0]].x + (verts[idx[1]].x + verts[idx[2]].x - 2 * verts[idx[0]].x) / 2);
        mid_z = (short)(verts[idx[0]].z + (verts[idx[1]].z + verts[idx[2]].z - 2 * verts[idx[0]].z) / 2);
        sector = (int)(hal_Atan2(mid_x, mid_z) / SKY_SLICE_ANGLE) & (SKY_NUM_SLICES - 1);
        pie_faces[sector][pie_num[sector]] = offset;
        pie_num[sector]++;
        if ((face->flags & HAL_FACE_QUAD) && num_horizon < SKY_MAX_HORIZON_QUADS) {
            for (corner = 0; corner < 4; corner++) {
                if (FUN_0059f320(max_y - verts[idx[corner]].y) < SKY_EDGE_TOLERANCE) {
                    pie_faces[sector + SKY_NUM_SLICES][pie_num[sector + SKY_NUM_SLICES]] = offset;
                    pie_num[sector + SKY_NUM_SLICES]++;
                    num_horizon++;
                    break;
                }
            }
        }
        offset = (ushort)(offset + FACE_BYTES(face));
        face = NEXT_FACE(face);
    }

    nf = gsys_malloc(offset, 0);
    if (nf == NULL) {
        _assert("nf != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\sky.c", 447);
    }
    gsys_memcpy(nf, group->faces, offset);
    y_offset = params_GetHorizonYOffset();

    for (i = 0, num_horizon = 0, face = group->faces; i < SKY_NUM_PIES; i++) {
        gsys_memcpy(&sv->pie_meshes[i], sky_obj->root->meshes, sizeof(hal_mesh));
        sv->pie_meshes[i].next = NULL;
        sv->pie_meshes[i].prev = NULL;
        sv->pie_meshes[i].format = i < SKY_NUM_SLICES ? pie_format : horizon_format;
        sv->pie_meshes[i].fixed_depth = 1.0f;
        sv->pie_meshes[i].list.face = &sv->pie_lists[i];
        hal_InitMesh(&sv->pie_meshes[i]);
        sv->pie_lists[i].next = NULL;
        sv->pie_lists[i].prev = NULL;
        sv->pie_lists[i].faces = face;
        sv->pie_lists[i].face_num = pie_num[i];

        if (i < SKY_NUM_SLICES) {
            for (j = 0; j < pie_num[i]; j++) {
                gsys_memcpy(face, nf + pie_faces[i][j], FACE_BYTES((sky_horizon_face *)(nf + pie_faces[i][j])));
                face = NEXT_FACE(face);
            }
        } else if (game_level != LEVEL_TALORAAN) {
            sv->pie_lists[i].faces = &sv->horizon_faces[num_horizon];
            sv->pie_lists[i].face_num = pie_num[i];
            vert = &sv->horizon_vertices[num_horizon * 4];
            sv->pie_meshes[i].vertices = vert;
            for (j = 0; j < pie_num[i]; j++, num_horizon++) {
                face = (sky_horizon_face *)(nf + pie_faces[i][j]);
                idx = FACE_VERTS(face);

                face = &sv->horizon_faces[num_horizon];
                face->flags = HAL_FACE_QUAD | HAL_FACE_VERTEX_COLORS;
                face->mode = 0x90c5000;
                face->material = 0;
                face->flags |= HAL_FACE_DOUBLE_SIDED;
                /* note: reads the byte after the three of the color too */
                face->colors[0] = *(uint *)&world_clear_color;
                face->colors[1] = *(uint *)&world_clear_color;
                face->colors[2] = horizon_color;
                face->colors[3] = horizon_color;
                face->verts[0] = (ushort)(j * 4 + 3);
                face->verts[1] = (ushort)(j * 4 + 2);
                face->verts[2] = (ushort)(j * 4 + 1);
                face->verts[3] = (ushort)(j * 4);

                for (corner = 0; corner < 4; corner++) {
                    if (FUN_0059f320(max_y - verts[idx[corner]].y) < SKY_EDGE_TOLERANCE) {
                        vert[3] = verts[idx[corner]];
                        vert[0] = vert[3];
                        /* note: for the last corner this reads past the face's four indexes */
                        vert[2] = verts[idx[corner + 1]];
                        vert[1] = vert[2];
                        vert[2].y += (short)y_offset;
                        vert[3].y += (short)y_offset;
                        break;
                    }
                }
                vert += 4;
            }
            sv->pie_meshes[i].vertex_num = j * 4;
        } else {
            sv->pie_lists[i].faces = &sv->horizon_faces[num_horizon];
            sv->pie_lists[i].face_num = 0;
            vert = &sv->horizon_vertices[num_horizon * 4];
            sv->pie_meshes[i].vertices = vert;
        }
    }

    gsys_free(nf);
    for (i = 0; i < SKY_NUM_PIES; i++) {
        gsys_free(pie_faces[i]);
    }
}

/* Chains the dome's meshes that can be in view and hangs the chain on the sky's node: the slice cam
   looks at and two to each side of it, or all eight where cam looks steeply up or down or the screen is
   wider than 4 to 3. Each slice's mesh is followed by the one with the quads at its lower edge. */
void __cdecl sky_LinkPieMeshes(obj_common *cam, sky_vars *sv)
{
    hal_mesh *meshes;
    float yaw;
    int first_slice;
    int last_slice;
    int slice;

    meshes = sv->pie_meshes;
    /* the second test is not in the original: a wide screen, held at an angle, shows more than the five slices */
    if (fabs(cam->dir.y) > 0.7f || hal_aspect > 1.34f) {
        first_slice = 0;
        last_slice = 7;
    } else {
        yaw = hal_Atan2(cam->dir.x, cam->dir.z);
        first_slice = ((int)(yaw / SKY_SLICE_ANGLE) & 7) - 2;
        last_slice = first_slice + 4;
    }

    for (slice = first_slice; slice <= last_slice; slice++) {
        meshes[slice & 7].prev = slice == first_slice ? NULL : &meshes[((slice - 1) & 7) + SKY_NUM_SLICES];
        meshes[slice & 7].next = &meshes[(slice & 7) + SKY_NUM_SLICES];
        meshes[(slice & 7) + SKY_NUM_SLICES].prev = &meshes[slice & 7];
        meshes[(slice & 7) + SKY_NUM_SLICES].next = slice == last_slice ? NULL : &meshes[(slice + 1) & 7];
    }
    sv->inst->parts[0].meshes = &sv->pie_meshes[first_slice & 7];
}

/* Writes to pos where a sun or moon stands, relative to the sky's center: SKY_SCALE away, against the
   horizontal direction of the level's first light and rising by 1 / height_div for each unit of
   horizontal distance; then turned by pitch, roll and yaw, in degrees and in that order. */
void __cdecl sky_PlaceMoon(hal_vec3 *pos, float height_div, float pitch, float yaw, float roll)
{
    hal_vec3 *light_dir;
    hal_matrix mtx;
    hal_vec3 dir;

    light_dir = &world_hmap.lights[0]->dir;
    dir.x = -light_dir->x;
    dir.z = -light_dir->z;
    if (dir.x == 0.0f && dir.x == 0.0f) { /* note: tests x twice; the second looks meant for z */
        dir.x = 1.0f;
    }
    dir.y = (float)(-sqrt(dir.x * dir.x + dir.z * dir.z) / height_div); /* y grows downward */
    hal_vec_Normalize(&dir);
    hal_mtx_SetScale(&mtx, SKY_SCALE, SKY_SCALE, SKY_SCALE);
    hal_mtx_RotateX(&mtx, pitch);
    hal_mtx_RotateZ(&mtx, roll);
    hal_mtx_RotateY(&mtx, yaw);
    hal_mtx_TransformVector(&mtx, &dir, pos);
}

/* Adds two rectangles to the draw message's clear rectangles, which need room for them: together they
   cover the screen on one side of the horizon, up to a margin past it. The horizon is the lower edge
   of the sky's dome, taken at three points: straight ahead of cam and 25 degrees to either side. Adds
   nothing where cam looks steeply up or down. The sky's node has to be in place already. */
void __cdecl sky_AddHorizonRects(DRAW_MSG *draw, sky_vars *sv, obj_common *cam)
{
    hal_vec3 screen_pts[3];
    hal_matrix rot_mtx;
    hal_vec3 horizon_pt;
    hal_vec3 world_pt;
    hal_vec3 view_pt;
    hal_rect *rect;
    double fov_cos;
    double abs_yy;
    float edge_dist;
    float flat_len;
    float half_fov;
    float zoom;
    int margin_h;
    int margin_w;
    int limit;
    int view_top;
    int view_bottom;
    int mid_x;
    int mid_y;
    int left_y;
    int right_y;
    int top_x;
    int bottom_x;
    int pt;

    margin_h = params_GetScreenHeight() / 30;
    margin_w = params_GetScreenWidth() / 20;

    edge_dist = (float)(sqrt(sv->horizon_radius * sv->horizon_radius + sv->horizon_y * sv->horizon_y) * sv->scale);
    horizon_pt.x = cam->dir.x;
    horizon_pt.y = 0.0f;
    horizon_pt.z = cam->dir.z;
    flat_len = (float)sqrt(horizon_pt.x * horizon_pt.x + horizon_pt.z * horizon_pt.z);
    if (flat_len < 0.5f) {
        return;
    }
    horizon_pt.x /= flat_len;
    horizon_pt.y = sv->horizon_y / sv->horizon_radius / flat_len;
    horizon_pt.z /= flat_len;
    hal_vec_Normalize(&horizon_pt);
    horizon_pt.x *= edge_dist;
    horizon_pt.y *= edge_dist;
    horizon_pt.z *= edge_dist;

    half_fov = draw->view->fov * HALF_DEG_TO_RAD;
    fov_cos = cos(half_fov);
    zoom = (float)(fov_cos / sin(half_fov));
    for (pt = 0; pt < 3; pt++) {
        hal_mtx_SetRotateY(&rot_mtx, pt == 0 ? -25.0f : pt == 2 ? 25.0f : 0.0f);
        hal_mtx_Translate(&rot_mtx, sv->inst->parts[0].matrix.pos[0], sv->inst->parts[0].matrix.pos[1],
                          sv->inst->parts[0].matrix.pos[2]);
        hal_mtx_TransformPoint(&rot_mtx, &horizon_pt, &world_pt);
        hal_mtx_TransformPoint(&draw->view->matrix, &world_pt, &view_pt);
        screen_pts[pt].x = view_pt.x * zoom / view_pt.z / hal_GetViewAspect(draw->view); /* * 0.75f in the original */
        screen_pts[pt].y = view_pt.y * zoom / view_pt.z;
        screen_pts[pt].z = view_pt.z;
    }

    rect = &draw->clear_rects->rects[draw->clear_rects->num];
    mid_x = (int)((float)(draw->view->width / 2) + (float)(draw->view->width / 2) * screen_pts[1].x);
    mid_y = (int)((float)(draw->view->height / 2) + (float)(draw->view->height / 2) * screen_pts[1].y);

    abs_yy = fabs(draw->view->matrix.rot[4]);
    if (fabs(draw->view->matrix.rot[3]) < abs_yy) {
        /* The horizon is taken to run from the left of the screen to its right: a rectangle on each side
           of mid_x.
           note: rot[3], world x in the view's y, tells the view's roll only where it looks along z. */
        if (mid_x & 3) {
            mid_x = (mid_x + 4) & 0xfffc;
        }
        left_y = (int)((float)mid_y - (float)mid_x * ((screen_pts[1].y - screen_pts[0].y) /
                                                      (screen_pts[1].x - screen_pts[0].x)));
        right_y = (int)((float)mid_y + (float)(draw->view->width - mid_x) *
                                           ((screen_pts[2].y - screen_pts[1].y) / (screen_pts[2].x - screen_pts[1].x)));
        view_top = draw->view->center_y - draw->view->height / 2;
        view_bottom = draw->view->center_y + draw->view->height / 2;

        if (screen_pts[0].x < screen_pts[2].x) {
            /* the point at -25 degrees is the left one: from the horizon to the bottom of the view */
            mid_y -= margin_h;
            if (mid_y < view_top) {
                mid_y = view_top;
            } else if (mid_y >= view_bottom) {
                mid_y = view_bottom - 1;
            }
            right_y -= margin_h;
            if (right_y < view_top) {
                right_y = view_top;
            } else if (right_y >= view_bottom) {
                right_y = view_bottom - 1;
            }
            left_y -= margin_h;
            if (left_y < view_top) {
                left_y = view_top;
            } else if (left_y >= view_bottom) {
                left_y = view_bottom - 1;
            }
            limit = view_bottom - draw->view->height / 10;
            if (left_y > limit) {
                left_y = limit;
            }
            if (right_y > limit) {
                right_y = limit;
            }
            rect[0].x0 = (ushort)mid_x;
            rect[0].x1 = (ushort)(draw->view->width - 1);
            rect[0].y0 = (ushort)(right_y < mid_y ? right_y : mid_y);
            rect[0].y1 = (ushort)(view_bottom - 1);
            rect[1].x0 = 0;
            rect[1].x1 = (ushort)(mid_x - 1);
            rect[1].y0 = (ushort)(left_y < mid_y ? left_y : mid_y);
            rect[1].y1 = (ushort)(view_bottom - 1);
        } else {
            /* the point at -25 degrees is not the left one: from the top of the view to the horizon */
            mid_y += margin_h;
            if (mid_y < view_top) {
                mid_y = view_top;
            } else if (mid_y >= view_bottom) {
                mid_y = view_bottom - 1;
            }
            right_y += margin_h;
            if (right_y < view_top) {
                right_y = view_top;
            } else if (right_y >= view_bottom) {
                right_y = view_bottom - 1;
            }
            left_y += margin_h;
            if (left_y < view_top) {
                left_y = view_top;
            } else if (left_y >= view_bottom) {
                left_y = view_bottom - 1;
            }
            limit = view_top + draw->view->height / 10;
            if (left_y < limit) {
                left_y = limit;
            }
            if (right_y < limit) {
                right_y = limit;
            }
            rect[0].x0 = (ushort)mid_x;
            rect[0].x1 = (ushort)(draw->view->width - 1);
            rect[0].y0 = (ushort)view_top;
            rect[0].y1 = (ushort)(right_y > mid_y ? right_y : mid_y);
            rect[1].x0 = 0;
            rect[1].x1 = (ushort)(mid_x - 1);
            rect[1].y0 = (ushort)view_top;
            rect[1].y1 = (ushort)(left_y > mid_y ? left_y : mid_y);
        }
        draw->clear_rects->num += 2;
    } else {
        /* The horizon is taken to run from the top of the screen to its bottom: a rectangle above mid_y
           and one below it. */
        top_x = (int)((float)mid_x - (float)mid_y * ((screen_pts[1].x - screen_pts[0].x) /
                                                     (screen_pts[1].y - screen_pts[0].y)));
        bottom_x = (int)((float)mid_x + (float)(draw->view->height - mid_y) *
                                            ((screen_pts[2].x - screen_pts[1].x) / (screen_pts[2].y - screen_pts[1].y)));

        if (screen_pts[0].y < screen_pts[2].y) {
            /* from the left of the screen to the horizon */
            mid_x += margin_h; /* note: the other two x take margin_w */
            if (mid_x < 0) {
                mid_x = 0;
            } else if (mid_x >= draw->view->width) {
                mid_x = draw->view->width - 1;
            }
            top_x += margin_w;
            if (top_x < 0) {
                top_x = 0;
            } else if (top_x >= draw->view->width) {
                top_x = draw->view->width - 1;
            }
            bottom_x += margin_w;
            if (bottom_x < 0) {
                bottom_x = 0;
            } else if (bottom_x >= draw->view->width) {
                bottom_x = draw->view->width - 1;
            }
            if (mid_x & 3) {
                mid_x = (mid_x + 4) & 0xfffc;
            }
            if (top_x & 3) {
                top_x = (top_x + 4) & 0xfffc;
            }
            if (bottom_x & 3) {
                bottom_x = (bottom_x + 4) & 0xfffc;
            }
            rect[0].x0 = 0;
            rect[0].x1 = (ushort)((top_x > mid_x ? top_x : mid_x) - 1);
            rect[0].y0 = 0;
            rect[0].y1 = (ushort)mid_y;
            rect[1].x0 = 0;
            rect[1].x1 = (ushort)((bottom_x > mid_x ? bottom_x : mid_x) - 1);
            rect[1].y0 = (ushort)(mid_y + 1);
            rect[1].y1 = (ushort)(draw->view->height - 1);
        } else {
            /* from the horizon to the right of the screen */
            mid_x -= margin_h; /* note: the other two x take margin_w */
            if (mid_x < 0) {
                mid_x = 0;
            } else if (mid_x >= draw->view->width) {
                mid_x = draw->view->width - 1;
            }
            top_x -= margin_w;
            if (top_x < 0) {
                top_x = 0;
            } else if (top_x >= draw->view->width) {
                top_x = draw->view->width - 1;
            }
            bottom_x -= margin_w;
            if (bottom_x < 0) {
                bottom_x = 0;
            } else if (bottom_x >= draw->view->width) {
                bottom_x = draw->view->width - 1;
            }
            mid_x &= 0xfffc;
            top_x &= 0xfffc;
            bottom_x &= 0xfffc;
            rect[0].x0 = (ushort)(top_x < mid_x ? top_x : mid_x);
            rect[0].x1 = (ushort)(draw->view->width - 1);
            rect[0].y0 = 0;
            rect[0].y1 = (ushort)mid_y;
            rect[1].x0 = (ushort)(bottom_x < mid_x ? bottom_x : mid_x);
            rect[1].x1 = (ushort)(draw->view->width - 1);
            rect[1].y0 = (ushort)(mid_y + 1);
            rect[1].y1 = (ushort)(draw->view->height - 1);
        }
        draw->clear_rects->num += 2;
    }
}
