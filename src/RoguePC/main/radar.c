#include "rs3d_decls.h"

/* radar.c: the HUD's radar, a disc that shows the terrain's heights around player 0's craft, with blips for
   the objects of some groups and a pointer to the nearest objective marker whose conditions hold. Its image
   has 64 x 64 pixels for 32 x 32 cells of the height map and wraps around at its edges, so that a move of
   the craft redraws only the row and the column that come into it. The state is one radar_vars,
   radar_current, which the HUD's object in score.c creates, updates and draws: in the cockpit view on the
   cockpit's own radar, where it has one, and else on the screen. The markers are records of the level's
   data, handed over by the trigger module. */

/* No message object, and the end of a walk through a group. */
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* The program's floats of pi, a half and two pi, an eighth of a turn and half of that. */
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef HALF_PI
#define HALF_PI 1.5707964f
#endif
#ifndef TWO_PI
#define TWO_PI 6.2831855f
#endif
#ifndef EIGHTH_TURN
#define EIGHTH_TURN 0.7853982f
#endif
#ifndef SIXTEENTH_TURN
#define SIXTEENTH_TURN 0.3926991f
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292f
#endif

/* A grid cell's tile number; its top bits are flags. */
#ifndef GRID_TILE_MASK
#define GRID_TILE_MASK 0x1fff
#endif

#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif

/* hal_tex_info.format */
#ifndef HAL_FORMAT_PAL4
#define HAL_FORMAT_PAL4 0x0
#endif
#ifndef HAL_FORMAT_WRAP_V
#define HAL_FORMAT_WRAP_V 0x100
#endif
#ifndef HAL_FORMAT_WRAP_U
#define HAL_FORMAT_WRAP_U 0x200
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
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
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif

/* hal_tri.flags */
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif
#ifndef HAL_FACE_HIDDEN
#define HAL_FACE_HIDDEN 0x100 /* left out of the lists */
#endif

/* The field of a face's mode that holds its size in dwords. */
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif

/* 1.0 in a texture coordinate */
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000
#endif
#ifndef TEXCOORD_ONE
#define TEXCOORD_ONE 4096.0f
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

/* current_game.Options: the cockpit view shows the cockpit's model */
#ifndef OPTION_COCKPIT
#define OPTION_COCKPIT 0x20
#endif

#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif

/* game_loop_flags: the radar's map shows high ground light and low ground dark, not the other way round; set
   for level 10 */
#ifndef GAME_LOOP_RADAR_REVERSED
#define GAME_LOOP_RADAR_REVERSED 0x200
#endif

/* The radar's image: 64 x 64 pixels of 4 bits, the left one of a byte in its high half. It shows 32 x 32
   cells of the height map, 2 x 2 pixels each, and wraps around at its edges. */
#ifndef RADAR_IMAGE_SIZE
#define RADAR_IMAGE_SIZE 64
#endif
#ifndef RADAR_ROW_BYTES
#define RADAR_ROW_BYTES 32
#endif
#ifndef RADAR_PIXELS_MASK
#define RADAR_PIXELS_MASK 0x7ff
#endif
#ifndef RADAR_CELLS
#define RADAR_CELLS 32
#endif
#ifndef RADAR_CELL_SIZE
#define RADAR_CELL_SIZE 2.0f /* the side of a cell of the height map, in the world */
#endif
#ifndef RADAR_CELL_PIXELS
#define RADAR_CELL_PIXELS 2.0f
#endif
#ifndef RADAR_DISC_RADIUS
#define RADAR_DISC_RADIUS 0.45f /* of the disc, in widths of the image */
#endif
#ifndef RADAR_BLIP_RANGE
#define RADAR_BLIP_RANGE 28.8f /* the same in pixels */
#endif

/* The heights' 256 steps in one grey of the palette, whose first 12 colors are greys. A tile's heights grow
   downward, so radar_palette, dark to light, shows the lowest ground lightest. */
#ifndef HEIGHTS_PER_GREY
#define HEIGHTS_PER_GREY 22
#endif

/* The byte of the image for two of a tile's heights. */
#ifndef HEIGHT_PIXELS
#define HEIGHT_PIXELS(left, right)                              \
    ((uchar)(((((left) + 128) * 16 / HEIGHTS_PER_GREY) & 0xf0) | \
             ((((right) + 128) & 0xff) / HEIGHTS_PER_GREY)))
#endif

/* The color of blips that are one pixel, not 2 x 2; it is blue. */
#ifndef BLIP_COLOR_SMALL
#define BLIP_COLOR_SMALL 14
#endif
#ifndef BLIP_GROUPS_END
#define BLIP_GROUPS_END 0xff
#endif
#ifndef MAX_BLIPS
#define MAX_BLIPS 64
#endif

#ifndef MAX_MARKERS
#define MAX_MARKERS 32
#endif

/* The disc is eight triangles around its center, and the pointer has up to eight before them. */
#ifndef RADAR_NUM_SECTORS
#define RADAR_NUM_SECTORS 8
#endif

/* The vertices: the disc's corners, clockwise, the two ends of the pointer's arc and the disc's center.
   The second set of as many has the same order, with the corners of the cockpit's own radar. */
#ifndef VERT_ARC_START
#define VERT_ARC_START 8
#endif
#ifndef VERT_ARC_END
#define VERT_ARC_END 9
#endif
#ifndef VERT_CENTER
#define VERT_CENTER 10
#endif
#ifndef NUM_DISC_VERTS
#define NUM_DISC_VERTS 11
#endif

/* The vertices of the cockpit's mesh: eight corners and a center. */
#ifndef NUM_COCKPIT_VERTS
#define NUM_COCKPIT_VERTS 9
#endif

/* The distances from the player at which the pointer is gone and at which it is strongest. */
#ifndef POINTER_MIN_DIST
#define POINTER_MIN_DIST 8.0f
#endif
#ifndef POINTER_MAX_DIST
#define POINTER_MAX_DIST 20.0f
#endif

/* The packed vertices of a mesh. */
#ifndef MESH_VERTS
#define MESH_VERTS(mesh) ((hal_vec3s *)(mesh)->vertices)
#endif

/* A coordinate the part t of the way from a to b. */
#ifndef LERP_COORD
#define LERP_COORD(a, b, t) ((short)(int)((float)(a) + (float)((b) - (a)) * (t)))
#endif

#ifndef RELOCATE
#define RELOCATE(base, offset) ((void *)((char *)(base) + (int)(offset)))
#endif

/* Returns how many objects of group, an index into group_ids, radar_DrawBlips last found within
   radar_near_radius of the player, or 0 for a group that radar_blip_groups does not have. */
ushort __cdecl radar_GetGroupCount(uint group)
{
    int i;

    for (i = 0; radar_blip_groups[i] != BLIP_GROUPS_END; i += 2) {
        if (radar_blip_groups[i] == group) {
            break;
        }
    }
    if (radar_blip_groups[i] != BLIP_GROUPS_END) {
        return radar_group_counts[i >> 1];
    }
    return 0;
}

/* Allocates the radar and makes it radar_current: its image, without blips, the image's material, the
   material of the pointer and a mesh with the disc and the pointer. If the cockpit's model has a mesh
   "ckp_ra", the radar gets a second set of vertices from it, and that mesh's own faces (its first group's)
   are hidden. Stores the node to draw at part_out and, at matrix_out, the matrix the node takes outside
   the cockpit, which the caller may change. There has to be a cockpit.
   note: the center is cell (0, 0), but the image gets the map's columns 0 to 31, not -16 to 15 as
   radar_Reset would draw them; its rows are -16 to 15. */
radar_vars *__cdecl radar_Create(hal_node **part_out, hal_matrix **matrix_out)
{
    radar_vars *radar;
    hal_tri *face;
    hal_tri *cockpit_face;
    hal_prim_group *group;
    hob_snode *snode;
    hal_vec3 mid;
    hal_vec3 diff;
    hal_vec3 dir;
    hal_vec3s saved;
    float angles[RADAR_NUM_SECTORS];
    float angle;
    float dist_sq;
    float nearest_dist_sq;
    uint nearest;
    uint count;
    uint slot;
    uint v;
    uint j;
    int i;

    radar = gsys_malloc(sizeof(radar_vars), 0);
    radar_current = radar;
    radar->center_z = 0;
    radar->center_x = 0;
    for (i = 0; i < RADAR_CELLS; i++) {
        radar_RenderColumn(radar, i);
    }

    radar->material.flags = HAL_MATERIAL_TEXTURED;
    radar->material.ambient = 0.2f;
    radar->material.diffuse = 1.0f;
    radar->material.specular = 0.0f;
    radar->material.spec_exponent = 1;
    strcpy(radar->material.name, "radar_disp");
    radar->tex.data[0] = radar->pixels;
    radar->tex.data[8] = (game_loop_flags & GAME_LOOP_RADAR_REVERSED) ? radar_palette_reversed : radar_palette;
    radar->tex.level = 1;
    radar->tex.height = RADAR_IMAGE_SIZE;
    radar->tex.width = RADAR_IMAGE_SIZE;
    radar->tex.format = HAL_FORMAT_PAL4 | HAL_FORMAT_WRAP_U | HAL_FORMAT_WRAP_V;
    radar->tex.name = radar->material.name;
    radar->disp_mat = hal_CreateMaterial(&radar->material, &radar->tex, false);
    radar->rdir_mat = hal_helper_LoadMaterial("ov/ov_rdir", NULL, 0);

    radar->part.child = NULL;
    radar->part.parent = NULL;
    radar->part.prev = NULL;
    radar->part.next = NULL;
    radar->part.meshes = &radar->mesh;
    radar->part.field_0x14 = 0;

    radar->mesh.prev = NULL;
    radar->mesh.next = NULL;
    radar->mesh.instance_of = NULL;
    /* 0x2000000: 1 in the field 0xe000000 */
    radar->mesh.format = 0x2200000 | (1 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_UNLIT | HAL_MESH_NO_DEPTH_TEST |
                         HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_NO_FOG;
    radar->mesh.fixed_depth = 0.0f;
    radar->mesh.lights = NULL;
    radar->mesh.vertex_num = NUM_DISC_VERTS;
    radar->mesh.num_normals = 0;
    radar->mesh.list.face = &radar->facelist;
    radar->mesh.vertices = radar->vertices;
    radar->mesh.normals = NULL;
    hal_InitMesh(&radar->mesh);

    radar->facelist.prev = NULL;
    radar->facelist.next = NULL;
    radar->facelist.faces = radar->faces;
    radar->facelist.face_num = RADAR_NUM_SECTORS;

    /* the first eight are the pointer's, the others the disc's */
    face = radar->faces;
    for (i = 0; i < 2 * RADAR_NUM_SECTORS; i++) {
        face->flags = HAL_FACE_TEXTURED;
        face->mode = 0x90c8005; /* 9 dwords, and where the vertices, the color and the uv start */
        face->material = 0;
        face->flags |= HAL_FACE_DOUBLE_SIDED | HAL_FACE_TRANSPARENT;
        face->verts[0] = VERT_CENTER;
        face->verts[1] = (ushort)(i % RADAR_NUM_SECTORS);
        face->verts[2] = (ushort)((i + 1) % RADAR_NUM_SECTORS);
        face->uv[0] = HAL_UV_ONE / 2;
        face->uv[1] = HAL_UV_ONE;
        face->uv[2] = 0;
        face->uv[3] = 0;
        face->uv[4] = HAL_UV_ONE;
        face->uv[5] = 0;
        if (i >= RADAR_NUM_SECTORS) {
            face->material = (uint)radar->disp_mat << 16;
            face->color.r = 255;
            face->color.g = 255;
            face->color.b = 255;
            face->color.a = 210;
        } else {
            face->material = (uint)radar->rdir_mat << 16;
            face->color.r = 255;
            face->color.g = 143;
            face->color.b = 32;
            face->color.a = 255;
        }
        face++;
    }

    /* y points down: the first edge is the top one */
    for (i = 0; i < RADAR_NUM_SECTORS; i++) {
        radar->vertices[i].x = (short)(int)(sin((float)i * PI * 2.0f / 8.0f - SIXTEENTH_TURN) * 256.0);
        radar->vertices[i].y = (short)(int)(-cos((float)i * PI * 2.0f / 8.0f - SIXTEENTH_TURN) * 256.0);
        radar->vertices[i].z = 0;
    }
    radar->vertices[VERT_CENTER].x = 0;
    radar->vertices[VERT_CENTER].y = 0;
    radar->vertices[VERT_CENTER].z = 0;

    snode = cockpit_FindSNode("ckp_ra");
    if (snode != NULL) {
        radar->has_cockpit = 1;
        if (snode->fn->vertex_num != NUM_COCKPIT_VERTS) {
            _assert("snode->fn->vertex_num==9", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\radar.c", 375);
        }

        /* the center is the vertex nearest to the average of them all */
        mid.x = mid.y = mid.z = 0.0f;
        for (v = 0; v < NUM_COCKPIT_VERTS; v++) {
            mid.x += (float)MESH_VERTS(snode->fn)[v].x;
            mid.y += (float)MESH_VERTS(snode->fn)[v].y;
            mid.z += (float)MESH_VERTS(snode->fn)[v].z;
        }
        mid.x /= 9.0f;
        mid.y /= 9.0f;
        mid.z /= 9.0f;
        radar->vertices[NUM_DISC_VERTS + VERT_CENTER].x = MESH_VERTS(snode->fn)[0].x;
        radar->vertices[NUM_DISC_VERTS + VERT_CENTER].y = MESH_VERTS(snode->fn)[0].y;
        radar->vertices[NUM_DISC_VERTS + VERT_CENTER].z = MESH_VERTS(snode->fn)[0].z;
        diff.x = (float)MESH_VERTS(snode->fn)[0].x - mid.x;
        diff.y = (float)MESH_VERTS(snode->fn)[0].y - mid.y;
        diff.z = (float)MESH_VERTS(snode->fn)[0].z - mid.z;
        nearest_dist_sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        nearest = 0;
        for (v = 1; v < NUM_COCKPIT_VERTS; v++) {
            diff.x = (float)MESH_VERTS(snode->fn)[v].x - mid.x;
            diff.y = (float)MESH_VERTS(snode->fn)[v].y - mid.y;
            diff.z = (float)MESH_VERTS(snode->fn)[v].z - mid.z;
            dist_sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (dist_sq < nearest_dist_sq) {
                nearest_dist_sq = dist_sq;
                radar->vertices[NUM_DISC_VERTS + VERT_CENTER].x = MESH_VERTS(snode->fn)[v].x;
                radar->vertices[NUM_DISC_VERTS + VERT_CENTER].y = MESH_VERTS(snode->fn)[v].y;
                radar->vertices[NUM_DISC_VERTS + VERT_CENTER].z = MESH_VERTS(snode->fn)[v].z;
                nearest = v;
            }
        }

        /* the other eight, sorted by their angle from the top, clockwise */
        count = 0;
        for (v = 0; v < NUM_COCKPIT_VERTS; v++) {
            if (v != nearest) {
                dir.x = (float)(MESH_VERTS(snode->fn)[v].x - MESH_VERTS(snode->fn)[nearest].x);
                dir.y = (float)(MESH_VERTS(snode->fn)[v].y - MESH_VERTS(snode->fn)[nearest].y);
                dir.z = 0.0f;
                hal_vec_Normalize(&dir);
                angle = hal_Atan2(dir.x, -dir.y);
                for (slot = 0; slot < count; slot++) {
                    if (angles[slot] > angle) {
                        break;
                    }
                }
                for (j = count; j != slot; j--) {
                    radar->vertices[NUM_DISC_VERTS + j] = radar->vertices[NUM_DISC_VERTS + j - 1];
                    angles[j] = angles[j - 1];
                }
                radar->vertices[NUM_DISC_VERTS + slot] = MESH_VERTS(snode->fn)[v];
                angles[slot] = angle;
                count++;
            }
        }

        /* the last one, the one next to the top on its left, goes to the front, as in the first set */
        saved = radar->vertices[NUM_DISC_VERTS + count - 1];
        for (v = count - 1; v != 0; v--) {
            radar->vertices[NUM_DISC_VERTS + v] = radar->vertices[NUM_DISC_VERTS + v - 1];
        }
        radar->vertices[NUM_DISC_VERTS] = saved;

        group = snode->fn->list.face;
        cockpit_face = group->faces;
        for (v = 0; v < group->face_num; v++) {
            cockpit_face->flags |= HAL_FACE_HIDDEN;
            cockpit_face = (hal_tri *)((uchar *)cockpit_face + ((cockpit_face->mode & HAL_FACE_MODE_SIZE) >> 22));
        }
    } else {
        radar->has_cockpit = 0;
    }

    *part_out = &radar->part;
    *matrix_out = &radar->matrix;
    hal_mtx_SetScale(&radar->matrix, 0.2f, 0.2f, 0.2f);
    hal_mtx_Translate(&radar->matrix, 0.0f, -0.25f, 1.0f);
    radar->num_blips = 0;
    radar->target_marker = -1;
    radar->target_timer = 2.0f;
    return radar;
}

/* Draws one column of the height map's cells, from 16 before the radar's center row to 15 after it, into
   the image, at the place the column has modulo 32. Outside the map its edge cells are repeated.
   note: a column that starts before the map's last row never gets to it: the row before is drawn in its
   place and past it. */
void __cdecl radar_RenderColumn(radar_vars *radar, int column)
{
    int z = radar->center_z - RADAR_CELLS / 2;
    int end_z = z + RADAR_CELLS;
    int last_z = world_hmap.height - 1;
    uchar *image = radar->pixels + (column & (RADAR_CELLS - 1));
    uchar *dst;
    ushort *cell;
    hmp_tile *tiles;
    hmp_tile *tile;

    cell = column < 0 ? world_hmap.grid
                      : (column >= world_hmap.width ? &world_hmap.grid[world_hmap.width - 1]
                                                    : &world_hmap.grid[column]);
    if (z > 0) {
        if (z <= last_z) {
            cell += z * world_hmap.width;
        } else {
            cell += last_z * world_hmap.width;
        }
    }
    tiles = world_hmap.tiles;
    while (z < end_z) {
        tile = &tiles[*cell & GRID_TILE_MASK];
        dst = image + (z & (RADAR_CELLS - 1)) * (2 * RADAR_ROW_BYTES);
        dst[0] = HEIGHT_PIXELS(tile->heights[0], tile->heights[2]);
        dst[RADAR_ROW_BYTES] = HEIGHT_PIXELS(tile->heights[10], tile->heights[12]);
        z++;
        if (z > 0 && z < last_z) {
            cell += world_hmap.width;
        }
    }
}

/* Returns 1 if radar_Create found the mesh "ckp_ra" in the cockpit's model, else 0. */
uchar __cdecl radar_HasCockpit(radar_vars *radar)
{
    return radar->has_cockpit;
}

/* Brings the radar up to date for player 0's craft: takes the blips out of the image, moves the map by
   at most one row and one column of cells toward the craft's cell, places the disc in the cockpit's
   radar or, outside the cockpit view, without the cockpit's model or where that has no radar, by the
   radar's own matrix, turns it to the craft's heading, points to the objective, draws the blips and loads
   the image into its texture. It does not draw the disc: the caller puts the node of radar_Create into a
   list.
   note: toward lower x and z the row or column drawn is the outermost one the image has already, not the
   one that comes in, so that edge is one cell late. The disc's radius of 14.4 cells does not reach it. */
void __cdecl radar_Update(radar_vars *radar)
{
    radar_vars *rv = radar;
    obj_common *common;
    int cell_x;
    int cell_z;
    float flat_len;
    float visible;

    common = add_craft_GetPlayerCommon(0);
    radar_RestoreBlips(rv);
    cell_x = (int)(common->pos.x / RADAR_CELL_SIZE);
    cell_z = (int)(common->pos.z / RADAR_CELL_SIZE);
    if (cell_x != rv->center_x || cell_z != rv->center_z) {
        if (cell_z < rv->center_z) {
            radar_RenderRow(rv, rv->center_z - RADAR_CELLS / 2);
            rv->center_z--;
        } else if (cell_z > rv->center_z) {
            radar_RenderRow(rv, rv->center_z + RADAR_CELLS / 2);
            rv->center_z++;
        }
        if (cell_x < rv->center_x) {
            radar_RenderColumn(rv, rv->center_x - RADAR_CELLS / 2);
            rv->center_x--;
        } else if (cell_x > rv->center_x) {
            radar_RenderColumn(rv, rv->center_x + RADAR_CELLS / 2);
            rv->center_x++;
        }
    }

    /* note: 0 for a craft that flies straight up or down, and the divisions below are by it */
    flat_len = (float)sqrt(common->dir.x * common->dir.x + common->dir.z * common->dir.z);
    if (viewports[0].cam->mode != CAMERA_MODE_COCKPIT || (current_game.Options[0] & OPTION_COCKPIT) == 0 ||
        rv->has_cockpit == 0) {
        rv->mesh.vertices = rv->vertices;
        rv->part.matrix = rv->matrix;
        visible = hud_alpha;
    } else {
        cockpit_GetMatrix(&rv->part.matrix);
        rv->mesh.vertices = &rv->vertices[NUM_DISC_VERTS];
        if ((current_game.Options[0] & OPTION_COCKPIT) != 0 && (players[0].craft.flags & PLAYER_CRAFT_HIDDEN) == 0 &&
            cockpit_GetTiltTime() == 0.0f && (!weapons2_IsGroundAimActive() || weapons2_GetAmmo() == 0)) {
            visible = 1.0f;
        } else {
            visible = 0.0f;
        }
    }

    radar_MapTerrain(rv, &common->pos, common->dir.x / flat_len, common->dir.z / flat_len, visible);
    radar_UpdateTarget(rv, &common->pos, &common->dir, visible);
    radar_DrawPointer(rv, &common->pos, common->dir.x / flat_len, common->dir.z / flat_len);
    radar_DrawBlips(rv, &common->pos);
    hal_ReplaceMaterial(rv->disp_mat, &rv->material, &rv->tex, false);
}

/* Draws one row of the height map's cells, from 16 before the radar's center column to 15 after it, into
   the image, at the place the row has modulo 32. Outside the map its edge cells are repeated.
   note: a row that starts before the map's last column never gets to it: the column before is drawn in
   its place and past it. */
void __cdecl radar_RenderRow(radar_vars *radar, int row)
{
    int x = radar->center_x - RADAR_CELLS / 2;
    int end_x = x + RADAR_CELLS;
    int last_x = world_hmap.width - 1;
    uchar *image = radar->pixels + (row & (RADAR_CELLS - 1)) * 2 * RADAR_IMAGE_SIZE / 2;
    uchar *dst;
    ushort *cell;
    hmp_tile *tiles;
    hmp_tile *tile;

    cell = row < 0 ? world_hmap.grid
                   : (row >= world_hmap.height ? &world_hmap.grid[(world_hmap.height - 1) * world_hmap.width]
                                               : &world_hmap.grid[row * world_hmap.width]);
    if (x > 0) {
        if (x <= last_x) {
            cell += x;
        } else {
            cell += last_x;
        }
    }
    tiles = world_hmap.tiles;
    while (x < end_x) {
        tile = &tiles[*cell & GRID_TILE_MASK];
        dst = image + (x & (RADAR_CELLS - 1));
        dst[0] = HEIGHT_PIXELS(tile->heights[0], tile->heights[2]);
        dst[RADAR_ROW_BYTES] = HEIGHT_PIXELS(tile->heights[10], tile->heights[12]);
        x++;
        if (x > 0 && x < last_x) {
            cell++;
        }
    }
}

/* Lays the image over the disc's eight faces so that pos is at the disc's center and the heading (dir_x,
   dir_z), a unit vector, at its top. pos is taken to lie in the radar's center cell; while radar_Update is
   still moving the map toward it, only its place within its own cell counts. visible, from 0.0 to 1.0,
   scales the disc's alpha. */
void __cdecl radar_MapTerrain(radar_vars *radar, hal_vec3 *pos, float dir_x, float dir_z, float visible)
{
    hal_tri *face = &radar->faces[RADAR_NUM_SECTORS];
    float offset;
    float sine;
    float cosine;
    ushort u;
    ushort v;
    ushort edge_u;
    ushort edge_v;
    int i;

    offset = pos->x / RADAR_CELL_SIZE;
    offset = (offset - (float)(int)offset) * RADAR_CELL_PIXELS;
    u = (ushort)(int)(offset * TEXCOORD_ONE / 64.0f);
    u += (ushort)(radar->center_x % RADAR_CELLS * HAL_UV_ONE / RADAR_CELLS);
    u &= HAL_UV_ONE - 1;
    u += HAL_UV_ONE;
    offset = pos->z / RADAR_CELL_SIZE;
    offset = (offset - (float)(int)offset) * RADAR_CELL_PIXELS;
    v = (ushort)(int)(offset * TEXCOORD_ONE / 64.0f);
    v += (ushort)(radar->center_z % RADAR_CELLS * HAL_UV_ONE / RADAR_CELLS);
    v &= HAL_UV_ONE - 1;
    v += HAL_UV_ONE;

    sine = (float)sin(-SIXTEENTH_TURN);
    cosine = (float)cos(-SIXTEENTH_TURN);
    edge_u = (ushort)(int)((float)u + (sine * dir_z + cosine * dir_x) * RADAR_DISC_RADIUS * TEXCOORD_ONE);
    edge_v = (ushort)(int)((float)v - -(cosine * dir_z - sine * dir_x) * RADAR_DISC_RADIUS * TEXCOORD_ONE);
    for (i = 0; i < RADAR_NUM_SECTORS; i++) {
        face->uv[0] = (short)u;
        face->uv[1] = (short)v;
        face->uv[2] = (short)edge_u;
        face->uv[3] = (short)edge_v;
        sine = (float)sin((float)(i + 1) * PI * 2.0f / 8.0f - SIXTEENTH_TURN);
        cosine = (float)cos((float)(i + 1) * PI * 2.0f / 8.0f - SIXTEENTH_TURN);
        edge_u = (ushort)(int)((float)u + (sine * dir_z + cosine * dir_x) * RADAR_DISC_RADIUS * TEXCOORD_ONE);
        face->uv[4] = (short)edge_u;
        edge_v = (ushort)(int)((float)v - -(cosine * dir_z - sine * dir_x) * RADAR_DISC_RADIUS * TEXCOORD_ONE);
        face->uv[5] = (short)edge_v;
        face->color.a = (uchar)(int)(210.0f * visible);
        face++;
    }
}

/* Puts back what the blips cover in the image, the last blip first, and forgets them. */
void __cdecl radar_RestoreBlips(radar_vars *radar)
{
    int i;
    ushort pixel;

    for (i = radar->num_blips - 1; i >= 0; i--) {
        pixel = radar->blips[i].pixel;
        radar->pixels[pixel] = radar->blips[i].saved[0];
        radar->pixels[(pixel + 1) & RADAR_PIXELS_MASK] = radar->blips[i].saved[1];
        radar->pixels[(pixel + RADAR_ROW_BYTES) & RADAR_PIXELS_MASK] = radar->blips[i].saved[2];
        radar->pixels[(pixel + RADAR_ROW_BYTES + 1) & RADAR_PIXELS_MASK] = radar->blips[i].saved[3];
    }
    radar->num_blips = 0;
}

/* Draws a blip of 2 x 2 pixels into the image for each object of the groups in radar_blip_groups that is
   less than about 28.8 from pos in x and in z, in the group's color; of the blue ones only the first
   pixel is drawn. Keeps what they cover for radar_RestoreBlips, which has to have run since the last
   call. Counts each group's objects within radar_near_radius of pos for radar_GetGroupCount.
   note: there are 64 blips at most. The object of the 64th is not counted, and the groups after its own
   keep the counts of an earlier call. */
void __cdecl radar_DrawBlips(radar_vars *radar, hal_vec3 *pos)
{
    message_iter iter;
    message_obj *obj;
    obj_common *common;
    int min_x;
    int max_x;
    int min_z;
    int max_z;
    int x;
    int z;
    int near_count;
    int blip;
    int i;
    ushort obj_id;
    ushort pixel;
    uchar color;

    min_x = (int)(pos->x / RADAR_CELL_SIZE * RADAR_CELL_PIXELS - RADAR_BLIP_RANGE);
    max_x = (int)(pos->x / RADAR_CELL_SIZE * RADAR_CELL_PIXELS + RADAR_BLIP_RANGE);
    min_z = (int)(pos->z / RADAR_CELL_SIZE * RADAR_CELL_PIXELS - RADAR_BLIP_RANGE);
    max_z = (int)(pos->z / RADAR_CELL_SIZE * RADAR_CELL_PIXELS + RADAR_BLIP_RANGE);
    blip = 0;
    for (i = 0; radar_blip_groups[i] != BLIP_GROUPS_END && blip < MAX_BLIPS; i += 2) {
        color = radar_blip_groups[i + 1];
        obj_id = message_GetFirstObject(group_ids[radar_blip_groups[i]], &iter);
        for (near_count = 0; obj_id != NODE_NIL; obj_id = message_GetNextObject(&iter)) {
            obj = message_GetObject(obj_id);
            if (obj == NULL) {
                continue;
            }
            common = obj->common;
            if (common == NULL) {
                continue;
            }
            x = (int)(common->pos.x / RADAR_CELL_SIZE * RADAR_CELL_PIXELS - 1.0f);
            z = (int)(common->pos.z / RADAR_CELL_SIZE * RADAR_CELL_PIXELS - 1.0f);
            if (x > min_x && x < max_x && z > min_z && z < max_z) {
                pixel = (ushort)((x & (RADAR_IMAGE_SIZE - 1)) / 2 +
                                 (z & (RADAR_IMAGE_SIZE - 1)) * RADAR_IMAGE_SIZE / 2);
                radar->blips[blip].pixel = pixel;
                radar->blips[blip].saved[0] = radar->pixels[pixel];
                radar->blips[blip].saved[1] = radar->pixels[(pixel + 1) & RADAR_PIXELS_MASK];
                radar->blips[blip].saved[2] = radar->pixels[(pixel + RADAR_ROW_BYTES) & RADAR_PIXELS_MASK];
                radar->blips[blip].saved[3] = radar->pixels[(pixel + RADAR_ROW_BYTES + 1) & RADAR_PIXELS_MASK];
                if (color == BLIP_COLOR_SMALL) {
                    if (x & 1) {
                        radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf0) | color);
                    } else {
                        radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf) | (color << 4));
                    }
                } else if (x & 1) {
                    /* note: at the image's right edge the second column falls on the next row's start */
                    radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf0) | color);
                    pixel = (pixel + 1) & RADAR_PIXELS_MASK;
                    radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf) | (color << 4));
                    pixel = (pixel + RADAR_ROW_BYTES - 1) & RADAR_PIXELS_MASK;
                    radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf0) | color);
                    pixel = (pixel + 1) & RADAR_PIXELS_MASK;
                    radar->pixels[pixel] = (uchar)((radar->pixels[pixel] & 0xf) | (color << 4));
                } else {
                    radar->pixels[pixel] = (uchar)(color | (color << 4));
                    radar->pixels[(pixel + RADAR_ROW_BYTES) & RADAR_PIXELS_MASK] = (uchar)(color | (color << 4));
                }
                blip++;
                if (blip >= MAX_BLIPS) {
                    break;
                }
                if ((common->pos.x - pos->x) * (common->pos.x - pos->x) +
                        (common->pos.z - pos->z) * (common->pos.z - pos->z) <
                    radar_near_radius * radar_near_radius) {
                    near_count++;
                }
            }
        }
        radar_group_counts[i >> 1] = (ushort)near_count;
    }
    radar->num_blips = (ushort)blip;
}

/* Chooses the objective to point to and sets the pointer for it. A marker counts while its flag and
   counter conditions hold; one with a target moves to where the target is. The radar takes the nearest of
   them and restarts target_timer when that is another than before. The pointer is an arc around the marker's direction, 15 degrees to
   either side at a distance of 20 or more and up to 160 near 8, while its strength falls from visible to
   0.0; there is none at 8 or nearer and without a marker. dir is not used. */
void __cdecl radar_UpdateTarget(radar_vars *radar, hal_vec3 *pos, hal_vec3 *dir, float visible)
{
    l3d_radar_marker *marker;
    l3d_object *target;
    obj_common *common;
    float dx;
    float dz;
    float dist;
    float nearest_dist_sq; /* set together with nearest, and read only once nearest is 0 or more */
    int nearest;
    int i;
    bool active;

    nearest = -1;
    for (i = 0; i < radar_num_markers; i++) {
        active = true;
        marker = radar_markers[i];
        if (marker->ValidateFlag > 0 && game_flags[marker->ValidateFlag] == 0) {
            active = false;
        }
        if (marker->ValidateCounter > 0 && game_counters[marker->ValidateCounter] < marker->ValidateCount) {
            active = false;
        }
        if (marker->InvalidateFlag > 0 && game_flags[marker->InvalidateFlag] != 0) {
            active = false;
        }
        if (marker->InvalidateCounter > 0 && game_counters[marker->InvalidateCounter] >= marker->InvalidateCount) {
            active = false;
        }
        if (active) {
            if (marker->Target != NULL) {
                target = marker->Target;
                if (target->ID != NODE_NIL) {
                    common = message_GetCommon(target->ID);
                    if (common != NULL) {
                        marker->position = common->pos;
                    } else {
                        marker->position = target->position;
                    }
                } else {
                    marker->position = target->position;
                }
            }
            dx = marker->position.x - pos->x;
            dz = marker->position.z - pos->z;
            dist = dx * dx + dz * dz; /* squared */
            if (nearest < 0 || dist < nearest_dist_sq) {
                nearest = i;
                nearest_dist_sq = dist;
            }
        } else if (i == radar->target_marker) {
            radar->target_marker = -1;
        }
    }

    if (radar->target_marker >= 0 && nearest != radar->target_marker) {
        dx = radar_markers[radar->target_marker]->position.x - pos->x;
        dz = radar_markers[radar->target_marker]->position.z - pos->z;
        dist = dx * dx + dz * dz;
        /* note: 1.25 squared. It looks meant to keep the marker unless another is clearly nearer, but it
           makes the marker's own distance the longer one, so that any nearer marker replaces it */
        dist *= 1.5625f;
        if (nearest >= 0 && dist > nearest_dist_sq) {
            radar->target_marker = (short)nearest;
            radar->target_timer = 0.0f;
        }
    } else if (radar->target_marker < 0) {
        /* note: without an active marker nearest is -1, and the timer restarts at every call */
        radar->target_marker = (short)nearest;
        radar->target_timer = 0.0f;
    }

    if (radar->target_marker < 0) {
        radar->pointer_strength = 0.0f;
    } else {
        dx = radar_markers[radar->target_marker]->position.x - pos->x;
        dz = radar_markers[radar->target_marker]->position.z - pos->z;
        dist = (float)sqrt(dx * dx + dz * dz);
        if (dist > POINTER_MIN_DIST) {
            if (dist > POINTER_MAX_DIST) {
                dist = POINTER_MAX_DIST;
            }
            /* from here on 1.0 at the least distance, 0.0 at the greatest */
            dist = 1.0f - (dist - POINTER_MIN_DIST) / (POINTER_MAX_DIST - POINTER_MIN_DIST);
            radar->pointer_angle = hal_Atan2(dx, dz) * DEG_PER_RAD;
            radar->pointer_width = 145.0f * dist + 15.0f;
            radar->pointer_strength = (1.0f - dist) * visible;
        } else {
            radar->pointer_strength = 0.0f;
        }
    }
}

/* Builds the pointer's faces before the disc's in the face list, for the heading (dir_x, dir_z), a unit
   vector: an arc from pointer_width degrees before pointer_angle to as many after it, in up to eight
   triangles, one for each side of the disc it touches (a ninth is left off). While target_timer is below 1.0 its color
   swings three times from orange to a pale tint and back, and it fades in over the first third. Without
   strength there is only the disc. The vertices are the set the radar's mesh has now. pos is not used. */
void __cdecl radar_DrawPointer(radar_vars *radar, hal_vec3 *pos, float dir_x, float dir_z)
{
    hal_tri *face = &radar->faces[RADAR_NUM_SECTORS - 1];
    hal_vec3s *verts;
    hal_rgba color;
    float blend;
    float heading;
    float start;
    float end;
    float len;
    float covered;
    float frac;
    int side;
    int num_faces;

    num_faces = 0;
    verts = radar->mesh.vertices;
    if (radar->pointer_strength > 0.0f) {
        if (radar->target_timer < 1.0f) {
            blend = (float)((sin(radar->target_timer * 3.0f * 2.0f * PI - HALF_PI) + 1.0) / 2.0);
            color.r = (uchar)(int)(0.0f * blend + 255.0f);
            color.g = (uchar)(int)(77.0f * blend + 143.0f);
            color.b = (uchar)(int)(188.0f * blend + 32.0f);
            blend = radar->target_timer / 0.33333334f;
            if (blend < 1.0f) {
                color.a = (uchar)(int)(255.0f * blend);
            } else {
                color.a = 255;
            }
        } else {
            color.r = 255;
            color.g = 143;
            color.b = 32;
            color.a = 255;
        }
        color.a = (uchar)(int)((float)color.a * radar->pointer_strength);

        /* both ends in radians from the heading, then in sides of the disc */
        heading = dir_z > 0.0f ? hal_Asin(dir_x) : PI - hal_Asin(dir_x);
        start = (float)fmod((radar->pointer_angle - radar->pointer_width) * DEG_TO_RAD + 2.0f * TWO_PI - heading,
                            TWO_PI);
        end = (float)fmod((radar->pointer_angle + radar->pointer_width) * DEG_TO_RAD + 2.0f * TWO_PI - heading,
                          TWO_PI);
        if (end < start) {
            end += TWO_PI;
        }
        start /= EIGHTH_TURN;
        end /= EIGHTH_TURN;
        covered = 0.0f;
        len = end - start;
        while (start < end) {
            /* side 0 reaches from half a side before the top to half a side after it */
            frac = start + 0.5f;
            frac -= (float)(int)frac;
            side = (int)(start + 0.5f) % RADAR_NUM_SECTORS;
            face->verts[1] = (ushort)side;
            face->verts[2] = (ushort)((side + 1) % RADAR_NUM_SECTORS);
            if (num_faces == 0) {
                verts[VERT_ARC_START].x = LERP_COORD(verts[side].x, verts[(side + 1) % RADAR_NUM_SECTORS].x, frac);
                verts[VERT_ARC_START].y = LERP_COORD(verts[side].y, verts[(side + 1) % RADAR_NUM_SECTORS].y, frac);
                verts[VERT_ARC_START].z = LERP_COORD(verts[side].z, verts[(side + 1) % RADAR_NUM_SECTORS].z, frac);
                face->verts[1] = VERT_ARC_START;
            }
            face->uv[2] = (short)(int)(covered / len * TEXCOORD_ONE);
            covered += 1.0f - frac;
            if (covered > len) {
                covered = len;
            }
            face->uv[4] = (short)(int)(covered / len * TEXCOORD_ONE);
            start += 1.0f - frac;
            if (start > end) {
                frac = end + 0.5f;
                frac -= (float)(int)frac;
                verts[VERT_ARC_END].x = LERP_COORD(verts[side].x, verts[(side + 1) % RADAR_NUM_SECTORS].x, frac);
                verts[VERT_ARC_END].y = LERP_COORD(verts[side].y, verts[(side + 1) % RADAR_NUM_SECTORS].y, frac);
                verts[VERT_ARC_END].z = LERP_COORD(verts[side].z, verts[(side + 1) % RADAR_NUM_SECTORS].z, frac);
                face->verts[2] = VERT_ARC_END;
                start = end;
            }
            face->color = color;
            face--;
            num_faces++;
            if (num_faces >= RADAR_NUM_SECTORS) {
                break;
            }
        }
    }
    radar->facelist.faces = face + 1;
    radar->facelist.face_num = (uint)(num_faces + RADAR_NUM_SECTORS);
}

/* Adds dt, in seconds, to target_timer, which starts at 0.0 with a new marker, while it is below 1.0. */
void __cdecl radar_UpdateTargetTimer(radar_vars *radar, float dt)
{
    radar_vars *rv = radar;

    if (rv->target_timer < 1.0f) {
        rv->target_timer += 1.0f * dt;
    }
}

/* Puts the center of radar_current, which there has to be, on the cell of player 0's craft at once, draws
   the whole map again without blips, loads it into the texture and gives up the chosen marker. */
void __cdecl radar_Reset(void)
{
    radar_vars *radar = radar_current;
    obj_common *common;
    int i;

    common = add_craft_GetPlayerPos(0);
    radar->center_x = (short)(int)(common->pos.x / RADAR_CELL_SIZE);
    radar->center_z = (short)(int)(common->pos.z / RADAR_CELL_SIZE);
    for (i = -RADAR_CELLS / 2; i < RADAR_CELLS / 2; i++) {
        radar_RenderColumn(radar, radar->center_x + i);
    }
    radar->num_blips = 0;
    hal_ReplaceMaterial(radar->disp_mat, &radar->material, &radar->tex, false);
    radar->target_marker = -1;
    radar->target_timer = 0.0f;
}

/* Forgets all objective markers. */
void __cdecl radar_ClearMarkers(void)
{
    radar_num_markers = 0;
}

/* Adds an objective marker, an l3d_radar_marker of the level's data that is kept, not copied; does nothing
   when there are 32. Its Target is still the offset of a name from the record here and becomes the record
   of that name, or NULL when there is none or the name starts with '-'. */
void __cdecl radar_AddMarker(void *marker)
{
    l3d_radar_marker *record = marker;
    l3d_object *target;
    char *name;

    if (radar_num_markers < MAX_MARKERS) {
        radar_markers[radar_num_markers] = record;
        radar_num_markers++;
        if (record->Target != NULL) {
            name = RELOCATE(record, record->Target);
            if (*name != '-') {
                target = l3d_Find(name);
                if (target != NULL) {
                    record->Target = target;
                    return;
                }
            }
            record->Target = NULL;
        }
    }
}
