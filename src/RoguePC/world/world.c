#include "rs3d_decls.h"

/* world.c: the world of a level: its loading (height map, level data, reflection map, water, clear color and
   fog) and the drawing of its terrain, for the game loop and the cut scenes. Its object finds in each frame
   the cells of the height map that the camera's view volume covers, takes a cached tile for each, chooses
   its level of detail by the distance and links the tiles from far to near, in a far and a near mesh; then
   it has the sky drawn. The view distance follows the camera's height (its y in the world, whatever the
   ground below it). Coordinates in tiles are world units from the map's origin, divided by TILE_SIZE. */

#ifndef PI
#define PI 3.1415927f
#endif

/* The width of a height-map tile: in world units, and in the units of the tile patches' positions,
   1/256 of a world unit each. */
#ifndef TILE_SIZE
#define TILE_SIZE 2.0f
#endif
#ifndef PATCH_UNITS_PER_TILE
#define PATCH_UNITS_PER_TILE 512.0f
#endif

/* world_hmap.grid: a cell's tile number and the flags above it */
#ifndef GRID_TILE_MASK
#define GRID_TILE_MASK 0x1fff
#endif
#ifndef GRID_FIXED_LOD1
#define GRID_FIXED_LOD1 0x4000
#endif
#ifndef GRID_FIXED_LOD2
#define GRID_FIXED_LOD2 0x8000
#endif

/* hmp_tile.flags: set together with the grid flag of the same name of a cell that shows the tile */
#ifndef HMP_FIXED_LOD2
#define HMP_FIXED_LOD2 0x1
#endif
#ifndef HMP_FIXED_LOD1
#define HMP_FIXED_LOD1 0x2
#endif

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif

#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif

/* game_loop_flags: the game stands still, as in a pause: GameLoop_Run counts no time and leaves most
   updates out */
#ifndef GAME_LOOP_FREEZE_GAME
#define GAME_LOOP_FREEZE_GAME 0x1 /* game_loop_flags: the objects are not updated */
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef HAL_MESH_HEIGHTMAP
#define HAL_MESH_HEIGHTMAP 0x80000000
#endif

/* The corners of the view volume: the camera and the four corners of its far plane. */
#ifndef VOLUME_CORNERS
#define VOLUME_CORNERS 5
#endif

/* What both height bounds of a scanned cell hold where they are no heights: the volume does not
   reach the cell, the terrain there is above or below the volume, or tile_cache_GetTile had no tile for it. */
#ifndef SCAN_OUTSIDE
#define SCAN_OUTSIDE (-128)
#endif
#ifndef SCAN_MISSED
#define SCAN_MISSED 127
#endif
#ifndef SCAN_NO_TILE
#define SCAN_NO_TILE 126
#endif
#ifndef CUTSCENE_LOGOS
#define CUTSCENE_LOGOS 19 /* the special cutscene with the logos, as an id and in game_level */
#endif

/* hmp_tile.flags: the first two go with the grid's fixed levels of detail */
#ifndef HMP_WATER
#define HMP_WATER 0x8
#endif
#ifndef HMP_SHORE
#define HMP_SHORE 0x10
#endif

#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif

/* The end of a node list, and an entry of a table that names nothing. */
#ifndef NONE
#define NONE 0xffff
#endif

/* tile_cache_tile.flags */
#ifndef TILE_FIXED_LOD2
#define TILE_FIXED_LOD2 4
#endif
#ifndef TILE_FIXED_LOD1
#define TILE_FIXED_LOD1 8
#endif
#ifndef TILE_WATER
#define TILE_WATER 0x40
#endif
#ifndef TILE_SHORE
#define TILE_SHORE 0x80
#endif

/* hmp_light.type */
#ifndef HMP_LIGHT_DIRECTIONAL
#define HMP_LIGHT_DIRECTIONAL 0
#endif
#ifndef HMP_LIGHT_POINT
#define HMP_LIGHT_POINT 1
#endif

/* hal_light.type */
#ifndef LIGHT_AMBIENT
#define LIGHT_AMBIENT 0
#endif
#ifndef LIGHT_DIRECTIONAL
#define LIGHT_DIRECTIONAL 1
#endif

/* current_game.Options: world_SetTileLods colors the corners of the tiles with a fixed level of detail. */
#ifndef OPTION_SHOW_FIXED_LODS
#define OPTION_SHOW_FIXED_LODS 0x10000000
#endif

/* The points along a tile's side; a tile has their square. */
#ifndef TILE_SIDE_POINTS
#define TILE_SIDE_POINTS 5
#endif

/* A tile whose inner points differ from their neighbours by less than this in sum gets the fixed level of detail 2. */
#ifndef FLAT_TILE_ROUGHNESS
#define FLAT_TILE_ROUGHNESS 20
#endif

/* The entries of world_lights and world_hmap.lights. */
#ifndef MAX_WORLD_LIGHTS
#define MAX_WORLD_LIGHTS 4
#endif

/* world_BlendTileEdges: the sides on which a tile's neighbours have the fixed level of detail 2 ... */
#ifndef EDGE_LEFT_LOD2
#define EDGE_LEFT_LOD2 0x1
#endif
#ifndef EDGE_RIGHT_LOD2
#define EDGE_RIGHT_LOD2 0x2
#endif
#ifndef EDGE_TOP_LOD2
#define EDGE_TOP_LOD2 0x4
#endif
#ifndef EDGE_BOTTOM_LOD2
#define EDGE_BOTTOM_LOD2 0x8
#endif

/* ... and those on which they have either fixed level; left and right are along x, top and bottom along z */
#ifndef EDGE_LEFT_FIXED
#define EDGE_LEFT_FIXED 0x10
#endif
#ifndef EDGE_RIGHT_FIXED
#define EDGE_RIGHT_FIXED 0x20
#endif
#ifndef EDGE_TOP_FIXED
#define EDGE_TOP_FIXED 0x40
#endif
#ifndef EDGE_BOTTOM_FIXED
#define EDGE_BOTTOM_FIXED 0x80
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10 /* game_level */
#endif
#ifndef GAME_FLAG_HIGH_RES
#define GAME_FLAG_HIGH_RES 0x1 /* the high resolution, which takes the expansion pak; the menu text's name */
#endif

/* Fixes the level of detail 2, the coarsest, for the height-map cells the world rectangle x0..x1 by
   z0..z1 touches, cut off at the map's edges: marks the cells, and the tiles they show, which other
   cells may show too. A cell marked for the level 1 as well is drawn in that one. */
void __cdecl world_FixLod2Area(float x0, float x1, float z0, float z1)
{
    int first_x;
    int last_x;
    int first_z;
    int last_z;
    int x;
    int z;

    first_x = (int)((x0 - world_hmap.min_x) / TILE_SIZE);
    if (first_x < 0) {
        first_x = 0;
    }
    last_x = (int)((x1 - world_hmap.min_x) / TILE_SIZE);
    if (last_x >= world_hmap.width) {
        last_x = world_hmap.width - 1;
    }
    first_z = (int)((z0 - world_hmap.min_z) / TILE_SIZE);
    if (first_z < 0) {
        first_z = 0;
    }
    last_z = (int)((z1 - world_hmap.min_z) / TILE_SIZE);
    if (last_z >= world_hmap.height) {
        last_z = world_hmap.height - 1;
    }

    for (z = first_z; z <= last_z; z++) {
        for (x = first_x; x <= last_x; x++) {
            world_hmap.grid[x + z * world_hmap.width] |= GRID_FIXED_LOD2;
            world_hmap.tiles[world_hmap.grid[x + z * world_hmap.width] & GRID_TILE_MASK].flags |= HMP_FIXED_LOD2;
        }
    }
}

/* As world_FixLod2Area for the level of detail 1, the middle one. */
void __cdecl world_FixLod1Area(float x0, float x1, float z0, float z1)
{
    int first_x;
    int last_x;
    int first_z;
    int last_z;
    int x;
    int z;

    first_x = (int)((x0 - world_hmap.min_x) / TILE_SIZE);
    if (first_x < 0) {
        first_x = 0;
    }
    last_x = (int)((x1 - world_hmap.min_x) / TILE_SIZE);
    if (last_x >= world_hmap.width) {
        last_x = world_hmap.width - 1;
    }
    first_z = (int)((z0 - world_hmap.min_z) / TILE_SIZE);
    if (first_z < 0) {
        first_z = 0;
    }
    last_z = (int)((z1 - world_hmap.min_z) / TILE_SIZE);
    if (last_z >= world_hmap.height) {
        last_z = world_hmap.height - 1;
    }

    for (z = first_z; z <= last_z; z++) {
        for (x = first_x; x <= last_x; x++) {
            world_hmap.grid[x + z * world_hmap.width] |= GRID_FIXED_LOD1;
            world_hmap.tiles[world_hmap.grid[x + z * world_hmap.width] & GRID_TILE_MASK].flags |= HMP_FIXED_LOD1;
        }
    }
}

/* The message handler of the world. MSG_NEW allocates its record, sets up the terrain's part with its
   two meshes and creates the sky. MSG_DRAW, whose param is a DRAW_MSG, finds the visible terrain, sets
   the view's draw distance and the fog, links the terrain's part into the second list of param when
   there is any (level 10 has none), and passes the message on to the sky, except in the cut scene of
   level 19. Other messages do nothing. Always returns 1. */
int __cdecl world_Handler(message_obj *obj, ushort msg, void *param)
{
    world_vars *wv;
    DRAW_MSG *draw;
    hal_hmtile *tiles;
    hal_vec3 origin; /* set by world_BuildVisibleTiles, and read only where that gave tiles */
    hal_vec3 dir;
    float dot;
    bool check_dir;

    wv = obj->data;
    switch (msg) {
    case MSG_NEW:
        wv = gsys_malloc(sizeof(world_vars), 0);
        obj->data = wv;
        if (wv == NULL) {
            _assert("wv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 1928);
        }

        /* the far tiles' mesh, then the near ones' */
        wv->mesh0.next = &wv->mesh1;
        wv->mesh0.instance_of = NULL;
        wv->mesh0.prev = NULL;
        wv->mesh0.format = params_GetTerrainFormat() | HAL_MESH_HEIGHTMAP | HAL_MESH_NO_DEPTH_TEST;
        wv->mesh0.lights = NULL;
        wv->mesh0.num_normals = 0;
        wv->mesh0.vertex_num = 0;
        wv->mesh0.list.tile = NULL;
        wv->mesh0.normals = NULL;
        wv->mesh0.vertices = NULL;
        hal_InitMesh(&wv->mesh0);

        wv->mesh1.next = NULL;
        wv->mesh1.prev = &wv->mesh0;
        wv->mesh1.instance_of = NULL;
        wv->mesh1.format = params_GetTerrainFormat2() | HAL_MESH_HEIGHTMAP | HAL_MESH_NO_DEPTH_TEST;
        wv->mesh1.lights = NULL;
        wv->mesh1.num_normals = 0;
        wv->mesh1.vertex_num = 0;
        wv->mesh1.list.tile = NULL;
        wv->mesh1.normals = NULL;
        wv->mesh1.vertices = NULL;
        hal_InitMesh(&wv->mesh1);

        wv->part.child = NULL;
        wv->part.parent = NULL;
        wv->part.prev = NULL;
        wv->part.next = NULL;
        wv->part.meshes = &wv->mesh0;
        wv->part.field_0x14 = 0;
        hal_mtx_SetIdentity(&wv->part.matrix);
        hal_mtx_Scale(&wv->part.matrix, 1.0f, world_hmap.height_scale / 16.0f, 1.0f);
        wv->frame_count = 0;
        wv->sky_id = message_CreateObject(sky_Handler, NULL, OBJ_UMEM_OWN, 100);
        break;

    case MSG_DRAW:
        draw = param;
        wv->mesh1.list.tile = NULL;
        if (game_level == LEVEL_TALORAAN) {
            world_view_dist = 22.0f;
            tiles = NULL;
        } else {
            tiles = world_BuildVisibleTiles(&origin, &wv->mesh1.list.tile, draw->view->fov);
        }
        world_UpdateViewDist(draw->view);
        hal_SetFog(world_clear_color.r, world_clear_color.g, world_clear_color.b,
                   draw->view->far_clip * world_fog_start_frac,
                   32.0f / (draw->view->far_clip - draw->view->far_clip * world_fog_start_frac));
        hal_EnableFog(true);

        /* Has the camera turned since the last frame? */
        if (cutscene_playing == true) {
            check_dir = false;
        } else {
            wv->frame_count++;
            check_dir = wv->frame_count > 4 && (current_game.Flags & GAME_FLAG_HIGH_RES) == 0
                        && (game_loop_flags & GAME_LOOP_FREEZE_GAME) == 0 && !game_loop_free_camera;
        }
        if (check_dir == true) {
            dir.x = viewports[0].cam->matrix.rot[2];
            dir.y = viewports[0].cam->matrix.rot[5];
            dir.z = viewports[0].cam->matrix.rot[8];
            hal_vec_Normalize(&dir);
            dot = hal_vec_Dot(&dir, &wv->view_dir);
            if (dot >= 0.9999f) {
                game_loop_hal_flags_on |= 0x11;
                game_loop_hal_flags_off &= ~0x11;
                wv->mesh0.format = (wv->mesh0.format & ~0x30000000) | 0x30000000;
                /* note: the first mesh's format, not the second's own */
                wv->mesh1.format = (wv->mesh0.format & ~0x30000000) | 0x30000000;
            } else {
                game_loop_hal_flags_off |= 0x11;
                game_loop_hal_flags_on &= ~0x11;
                wv->mesh0.format &= ~0x30000000;
                wv->mesh1.format &= ~0x30000000;
            }
            if (!cutscene_playing && (game_loop_hal_flags_on & 1) == 0 && !towcable_IsFree()) {
                game_loop_hal_flags_on |= 0x11;
                game_loop_hal_flags_off &= ~0x11;
            }
        }
        wv->view_dir.x = viewports[0].cam->matrix.rot[2];
        wv->view_dir.y = viewports[0].cam->matrix.rot[5];
        wv->view_dir.z = viewports[0].cam->matrix.rot[8];
        hal_vec_Normalize(&wv->view_dir);

        if (tiles != NULL) {
            wv->mesh0.list.tile = tiles;
            hal_mtx_SetScale(&wv->part.matrix, 1.0f, world_hmap.height_scale / 16.0f, 1.0f);
            hal_mtx_Translate(&wv->part.matrix, origin.x, origin.y, origin.z);
            wv->part.next = *draw->lists[1];
            if (wv->part.next != NULL) {
                wv->part.next->prev = &wv->part;
            }
            *draw->lists[1] = &wv->part;
            wv->part.prev = NULL;
        }

        if (cutscene_playing != true || game_level != CUTSCENE_LOGOS) {
            message_Send(wv->sky_id, MSG_DRAW, draw);
        }
        /* note: the program loads game_loop_hal_flags_on into ECX before the first of these calls and
           game_loop_hal_flags_off before the second; the function reads no argument */
        FUN_00573d40();
        FUN_00573d40();
        break;
    }
    return 1;
}

/* Finds the terrain the first viewport's camera sees with a field of view of fov degrees, widened by 4:
   builds the view volume in tile coordinates, scans it over the map's cells and takes a cache tile for
   each visible one. Sets origin to the point the tiles' positions count from: the camera's x and z cut
   to a multiple of TILE_SIZE, and the height map's own y. Returns the first of the
   tiles, the farthest, linked from far to near, with the near part of the chain cut off and handed back
   through faces as world_SetTileLods does; or NULL, and faces as it was, when nothing is visible. */
hal_hmtile * __cdecl world_BuildVisibleTiles(hal_vec3 *origin, hal_hmtile **faces, float fov)
{
    hal_matrix *cam_mtx;
    hal_matrix tile_mtx;
    hal_vec3 corner;
    world_sorted_tile *sorted;
    hal_hmtile *tiles;
    double sine;
    double cosine;
    float t;

    cam_mtx = &viewports[0].cam->matrix;
    world_AgeTileCache();
    tile_dcol_left = tile_dcol_num;
    tile_dcol_pool = tile_dcol_bufs[game_frame_count & 1];

    world_view_volume[0].x = (cam_mtx->pos[0] - world_hmap.origin_x) / TILE_SIZE;
    world_view_volume[0].y = (cam_mtx->pos[1] - world_hmap.origin_y) / TILE_SIZE;
    world_view_volume[0].z = (cam_mtx->pos[2] - world_hmap.origin_z) / TILE_SIZE;

    /* a corner of the far plane, as seen from the camera */
    fov += 4.0f;
    corner.x = -4.0f * world_view_scale;
    corner.y = -3.0f;
    t = fov / 2.0f * PI / 180.0f;
    sine = sin(t);
    cosine = cos(t);
    t = (float)(sine / cosine);
    corner.z = 3.0f / t;
    t = (float)sin((90.0f - fov / 2.0f) * PI / 180.0f);
    world_view_corner_dist = world_view_dist * world_view_scale / t;
    hal_vec_Normalize(&corner);
    corner.x *= world_view_corner_dist;
    corner.y *= world_view_corner_dist;
    corner.z *= world_view_corner_dist;
    /* not in the original: as far to the sides as this screen shows, and as far ahead as on one of 4 to 3. Beyond 6 to 1
       the volume could be larger than the world_scan arrays */
    corner.x *= (hal_aspect < 6.0f ? hal_aspect : 6.0f) / (4.0f / 3.0f);

    memcpy(&tile_mtx, cam_mtx, sizeof(hal_matrix));
    tile_mtx.pos[0] = world_view_volume[0].x;
    tile_mtx.pos[1] = world_view_volume[0].y;
    tile_mtx.pos[2] = world_view_volume[0].z;
    hal_mtx_TransformPoint(&tile_mtx, &corner, &world_view_volume[1]);
    corner.x = -corner.x;
    hal_mtx_TransformPoint(&tile_mtx, &corner, &world_view_volume[2]);
    corner.y = -corner.y;
    hal_mtx_TransformPoint(&tile_mtx, &corner, &world_view_volume[3]);
    corner.x = -corner.x;
    hal_mtx_TransformPoint(&tile_mtx, &corner, &world_view_volume[4]);

    origin->x = (int)(world_hmap.origin_x / TILE_SIZE + world_view_volume[0].x) * TILE_SIZE;
    origin->z = (int)(world_hmap.origin_z / TILE_SIZE + world_view_volume[0].z) * TILE_SIZE;
    origin->y = world_hmap.origin_y;

    world_ScanViewVolume(world_view_volume);
    sorted = world_CollectVisibleTiles(world_view_volume, origin);
    if (sorted != NULL) {
        world_SetTileLods(sorted, faces);
        tiles = &sorted->tile->patch;
    } else {
        tiles = NULL;
    }
    return tiles;
}

/* Ages the tile cache by one frame. */
void __cdecl world_AgeTileCache(void)
{
    tile_cache_AgeTiles();
}

/* Scans the view volume over the height map's cells. volume holds its five corners in tile
   coordinates, the camera first. Sets world_scan_x0, world_scan_z0, world_scan_width and
   world_scan_height to the cells around it, which may lie outside the map, and for each of them the two
   height bounds, SCAN_OUTSIDE where no side of the volume covers the cell. */
void __cdecl world_ScanViewVolume(hal_vec3 *volume)
{
    hal_vec3 corners[VOLUME_CORNERS];
    float height_scale;
    float min_x;
    float max_x;
    float min_z;
    float max_z;
    int x;
    int z;
    int i;

    /* from tile coordinates to the height map's height bytes */
    height_scale = 512.0f / world_hmap.height_scale;

    min_x = max_x = volume[0].x;
    min_z = max_z = volume[0].z;
    for (i = 1; i < VOLUME_CORNERS; i++) {
        if (volume[i].x < min_x) {
            min_x = volume[i].x;
        } else if (volume[i].x > max_x) {
            max_x = volume[i].x;
        }
        if (volume[i].z < min_z) {
            min_z = volume[i].z;
        } else if (volume[i].z > max_z) {
            max_z = volume[i].z;
        }
    }

    /* rounded outwards; width and height hold the coordinates one behind the last cell until below */
    world_scan_x0 = min_x < 0.0f ? (int)min_x - 1 : (int)min_x;
    world_scan_width = max_x >= 0.0f ? (int)max_x + 1 : (int)max_x;
    world_scan_z0 = min_z < 0.0f ? (int)min_z - 1 : (int)min_z;
    world_scan_height = max_z >= 0.0f ? (int)max_z + 1 : (int)max_z;

    for (i = 0; i < VOLUME_CORNERS; i++) {
        corners[i].x = volume[i].x - world_scan_x0;
        corners[i].y = volume[i].y;
        corners[i].z = volume[i].z - world_scan_z0;
    }
    world_scan_width -= world_scan_x0;
    world_scan_height -= world_scan_z0;

    for (z = 0; z < world_scan_height; z++) {
        for (x = 0; x < world_scan_width; x++) {
            world_scan_min_height[z][x] = SCAN_OUTSIDE;
            world_scan_max_height[z][x] = SCAN_OUTSIDE;
        }
    }

    /* the four sides, then the far plane's two halves */
    world_ScanTriangle(&corners[0], &corners[1], &corners[2], height_scale);
    world_ScanTriangle(&corners[0], &corners[2], &corners[3], height_scale);
    world_ScanTriangle(&corners[0], &corners[3], &corners[4], height_scale);
    world_ScanTriangle(&corners[0], &corners[4], &corners[1], height_scale);
    world_ScanTriangle(&corners[1], &corners[4], &corners[3], height_scale);
    world_ScanTriangle(&corners[3], &corners[2], &corners[1], height_scale);
    i = 0;
}

/* Scans the triangle a, b, c, in tile coordinates from the scanned cells' first corner, over the cells
   and writes the height of its plane at one corner of each cell, times scale and kept within a signed
   byte, to world_scan_min_height when the y of the normal (b - a) x (c - a) is above 0, else to
   world_scan_max_height. Does nothing with a triangle that stands nearly upright and covers little
   ground. */
void __cdecl world_ScanTriangle(hal_vec3 *a, hal_vec3 *b, hal_vec3 *c, float scale)
{
    hal_vec3 ab;
    hal_vec3 ac;
    hal_vec3 normal;
    hal_vec3 *tmp;
    float area;
    float d;
    float y;
    int xa;
    int xb;
    int z_end;
    int x_end;
    int row;
    int x;
    int z;

    /* a becomes the corner with the smallest z; the order around the triangle stays */
    while (a->z > b->z || a->z > c->z) {
        tmp = a;
        a = b;
        b = c;
        c = tmp;
    }

    ab.x = b->x - a->x;
    ab.y = b->y - a->y;
    ab.z = b->z - a->z;
    ac.x = c->x - a->x;
    ac.y = c->y - a->y;
    ac.z = c->z - a->z;
    hal_vec_Cross(&normal, &ab, &ac);
    hal_vec_Normalize(&normal);
    if (normal.y < 0.2 && normal.y > -0.2) {
        area = ab.z * ac.x - ab.x * ac.z;
        area = area < 0.0f ? -area : area;
        if (area < 10.0f && area > -10.0f) {
            return;
        }
    }
    d = -a->x * normal.x + -a->y * normal.y + -a->z * normal.z;

    /* each row's first and last cell; xa and xb are the rows the two sides reach */
    if (b->z > c->z) {
        if (b->z - a->z == 0.0f || c->z - a->z == 0.0f
            || (b->x - a->x) / (b->z - a->z) - (c->x - a->x) / (c->z - a->z) < 0.0f) {
            xa = world_ScanMinEdge(a, b, 0);
            xb = world_ScanMaxEdge(c, b, world_ScanMaxEdge(a, c, 0));
        } else {
            xa = world_ScanMinEdge(c, b, world_ScanMinEdge(a, c, 0));
            xb = world_ScanMaxEdge(a, b, 0);
        }
    } else {
        if (c->z - a->z == 0.0f || b->z - a->z == 0.0f
            || (c->x - a->x) / (c->z - a->z) - (b->x - a->x) / (b->z - a->z) < 0.0f) {
            xa = world_ScanMinEdge(a, c, 0);
            xb = world_ScanMaxEdge(b, c, world_ScanMaxEdge(a, b, 0));
        } else {
            xa = world_ScanMinEdge(b, c, world_ScanMinEdge(a, b, 0));
            xb = world_ScanMaxEdge(a, c, 0);
        }
    }
    if (xa != xb) {
        _assert("xa == xb", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 422);
    }

    z_end = (int)a->z + xa;
    if (normal.y > 0.0f) {
        for (z = (int)a->z, row = 0; z <= z_end; z++, row++) {
            for (x = world_scan_min_x[row], x_end = world_scan_max_x[row]; x <= x_end; x++) {
                y = -d / normal.y;
                if (normal.x > 0.0f) {
                    y -= (x + 1) * normal.x / normal.y;
                } else {
                    y -= x * normal.x / normal.y;
                }
                if (normal.z > 0.0f) {
                    y -= (z + 1) * normal.z / normal.y;
                } else {
                    y -= z * normal.z / normal.y;
                }
                y = (float)(int)(y * scale);
                y = y > 127.0f ? 127.0f : (y < -128.0f ? -128.0f : y);
                world_scan_min_height[z][x] = (char)(int)y;
            }
        }
    } else {
        for (z = (int)a->z, row = 0; z <= z_end; z++, row++) {
            for (x = world_scan_min_x[row], x_end = world_scan_max_x[row]; x <= x_end; x++) {
                y = -d / normal.y;
                if (normal.x > 0.0f) {
                    y -= (x + 1) * normal.x / normal.y;
                } else {
                    y -= x * normal.x / normal.y;
                }
                if (normal.z > 0.0f) {
                    y -= (z + 1) * normal.z / normal.y;
                } else {
                    y -= z * normal.z / normal.y;
                }
                y = (float)(int)(y * scale);
                y = y > 127.0f ? 127.0f : (y < -128.0f ? -128.0f : y);
                world_scan_max_height[z][x] = (char)(int)y;
            }
        }
    }
}

/* Writes the smallest cell x the edge from..to has in each row of cells it crosses to
   world_scan_min_x, from entry row on, and returns the entry of its last row. In the first row an x
   that is there already, from the edge before, stays when it is smaller, unless row is 0 or the edge
   leans towards smaller x. An edge that does not go towards greater z writes nothing and returns row. */
int __cdecl world_ScanMinEdge(hal_vec3 *from, hal_vec3 *to, int row)
{
    float slope;
    int z;
    int z_end;

    if (to->z > from->z) {
        z = (int)from->z;
        z_end = (int)to->z;
        slope = (to->x - from->x) / (to->z - from->z);
        if (slope < 0.0f) {
            for (; z < z_end; z++) {
                world_scan_min_x[row] = (short)(int)((z + 1 - from->z) * slope + from->x);
                row++;
            }
            world_scan_min_x[row] = (short)(int)to->x;
        } else {
            if (row == 0 || world_scan_min_x[row] > from->x) {
                world_scan_min_x[row] = (short)(int)from->x;
            }
            for (z++; z <= z_end; z++) {
                row++;
                world_scan_min_x[row] = (short)(int)((z - from->z) * slope + from->x);
            }
        }
    }
    return row;
}

/* As world_ScanMinEdge for the greatest x of each row and world_scan_max_x: in the first row a greater x
   that is there already stays, unless row is 0 or the edge does not lean towards smaller x. */
int __cdecl world_ScanMaxEdge(hal_vec3 *from, hal_vec3 *to, int row)
{
    float slope;
    int z;
    int z_end;

    if (to->z > from->z) {
        z = (int)from->z;
        z_end = (int)to->z;
        slope = (to->x - from->x) / (to->z - from->z);
        if (slope < 0.0f) {
            if (row == 0 || world_scan_max_x[row] < from->x) {
                world_scan_max_x[row] = (short)(int)from->x;
            }
            for (z++; z <= z_end; z++) {
                row++;
                world_scan_max_x[row] = (short)(int)((z - from->z) * slope + from->x);
            }
        } else {
            for (; z < z_end; z++) {
                world_scan_max_x[row] = (short)(int)((z + 1 - from->z) * slope + from->x);
                row++;
            }
            world_scan_max_x[row] = (short)(int)to->x;
        }
    }
    return row;
}

/* Takes a cache tile for each scanned cell whose terrain lies between the view volume's height bounds,
   and places it relative to origin. Cells outside the map are tested with the terrain of the nearest
   cell at its edge. Returns the tiles' entries as a list from the farthest from view_tile, the camera
   in tile coordinates, over next to the nearest, or NULL when there are none; world_scan_tiles gets
   each cell's entry, or NULL, until sorted_pool runs out. The entries are those of sorted_pool, used again in each call. */
world_sorted_tile * __cdecl world_CollectVisibleTiles(hal_vec3 *view_tile, hal_vec3 *origin)
{
    int scan_width;
    int scan_height;
    ushort *cell;
    hmp_tile *hmp;
    hal_hmtile *patch;
    world_sorted_tile *entry;
    world_sorted_tile *cursor;
    world_sorted_tile *head;
    float dx;
    float dz;
    int used;
    bool clamp;
    int x;
    int z;

    scan_width = world_scan_width;
    scan_height = world_scan_height;
    cell = &world_hmap.grid[world_scan_x0 + world_scan_z0 * world_hmap.width];
    dz = world_scan_z0 - view_tile->z + 0.5f;
    cursor = NULL;
    head = cursor;
    used = 0;

    /* clamp: scanned cells may be outside the map, and cell stays at its edge for those that are */
    clamp = false;
    if (world_scan_x0 < 0) {
        cell = world_hmap.grid;
        clamp = true;
    } else if (world_scan_x0 >= world_hmap.width) {
        cell = &world_hmap.grid[world_hmap.width - 1];
        clamp = true;
    } else {
        cell = &world_hmap.grid[world_scan_x0];
    }
    if (world_scan_z0 >= world_hmap.height) {
        cell += world_hmap.width * (world_hmap.height - 1);
        clamp = true;
    } else if (world_scan_z0 < 0) {
        clamp = true;
    } else {
        cell += world_hmap.width * world_scan_z0;
    }
    if (world_scan_x0 + world_scan_width >= world_hmap.width) {
        clamp = true;
    }
    if (world_scan_z0 + world_scan_height >= world_hmap.height) {
        clamp = true;
    }

    for (z = 0; z < scan_height; z++, dz += 1.0f) {
        dx = world_scan_x0 - view_tile->x + 0.5f;
        for (x = 0; x < scan_width; x++, dx += 1.0f) {
            if (world_scan_max_height[z][x] != SCAN_OUTSIDE || world_scan_min_height[z][x] != SCAN_OUTSIDE) {
                hmp = &world_hmap.tiles[*cell & GRID_TILE_MASK];
                if (hmp->min_height > world_scan_max_height[z][x] || hmp->max_height < world_scan_min_height[z][x]) {
                    world_scan_min_height[z][x] = SCAN_MISSED;
                    world_scan_max_height[z][x] = SCAN_MISSED;
                    world_scan_tiles[z][x] = NULL;
                } else {
                    entry = &sorted_pool[used];
                    used++;
                    if (used >= sorted_pool_num) {
                        /* note: the pool's last entry is never used; the rest of the row, and of each later
                           row from its first visible cell on, keeps what world_scan_tiles had, and without
                           clamp the next rows' cell is off by it */
                        break;
                    }
                    entry->tile = tile_cache_GetTile(x + world_scan_x0, z + world_scan_z0, 1);
                    if (entry->tile != NULL) {
                        entry->dist2 = dx * dx + dz * dz;
                        entry->x = x;
                        entry->z = z;
                        tile_cache_TouchTile(entry->tile, 1.0f);
                    }
                    if (entry->tile == NULL) {
                        used--;
                        world_scan_min_height[z][x] = SCAN_NO_TILE;
                        world_scan_max_height[z][x] = SCAN_NO_TILE;
                        world_scan_tiles[z][x] = NULL;
                    } else {
                        world_scan_tiles[z][x] = entry;
                        patch = &entry->tile->patch;
                        patch->x = (short)(int)(((x + world_scan_x0) * TILE_SIZE + world_hmap.min_x - origin->x)
                                                * PATCH_UNITS_PER_TILE / TILE_SIZE);
                        patch->z = (short)(int)(((z + world_scan_z0) * TILE_SIZE + world_hmap.min_z - origin->z)
                                                * PATCH_UNITS_PER_TILE / TILE_SIZE);
                        patch->y = 0;
                        patch->lods[0] = 0;

                        /* into the list, searched from the entry before */
                        if (cursor == NULL) {
                            head = entry;
                            cursor = head;
                            entry->next = NULL;
                            entry->prev = NULL;
                        } else if (entry->dist2 > cursor->dist2) {
                            while (cursor->prev != NULL && entry->dist2 > cursor->prev->dist2) {
                                cursor = cursor->prev;
                            }
                            entry->prev = cursor->prev;
                            if (entry->prev != NULL) {
                                entry->prev->next = entry;
                            } else {
                                head = entry;
                            }
                            entry->next = cursor;
                            cursor->prev = entry;
                        } else {
                            while (cursor->next != NULL && entry->dist2 < cursor->next->dist2) {
                                cursor = cursor->next;
                            }
                            entry->next = cursor->next;
                            if (entry->next != NULL) {
                                entry->next->prev = entry;
                            }
                            entry->prev = cursor;
                            cursor->next = entry;
                        }
                        cursor = entry;
                    }
                }
            } else {
                world_scan_tiles[z][x] = NULL;
            }

            if (!clamp) {
                cell++;
            } else if (x + world_scan_x0 >= 0 && x + world_scan_x0 + 1 < world_hmap.width) {
                cell++;
            }
        }

        /* the first cell of the next row */
        if (!clamp) {
            cell += world_hmap.width - scan_width;
        } else {
            if (world_scan_x0 < 0) {
                cell = world_hmap.grid;
            } else if (world_scan_x0 >= world_hmap.width) {
                cell = &world_hmap.grid[world_hmap.width - 1];
            } else {
                cell = &world_hmap.grid[world_scan_x0];
            }
            if (world_scan_z0 + z + 1 >= world_hmap.height) {
                cell += world_hmap.width * (world_hmap.height - 1);
            } else if (world_scan_z0 + z >= 0) {
                cell += world_hmap.width * (world_scan_z0 + z + 1);
            }
        }
    }
    return head;
}

/* Gives each tile of the list, which goes from the farthest to the nearest, its level of detail (2 the coarsest, 0 the
   finest) and blend factor by the squared distances in world_lod_dists, or the level its flags fix, sets its heights
   where it has water, updates its colors, and links the tiles' patches in the list's order. The first tile nearer than
   world_split_dist2 ends the chain with itself: the patches behind it become a chain of their own, whose first is
   stored in *near_faces; without such a tile, or with none behind it, *near_faces is left alone. Then a tile of level 0
   beside one of level 2 is raised to level 1, and tiles side by side get the same level and blend on their common edge.
   Returns the sum over the tiles of 1, 2 or 3 by their distance, 0 for an empty list. */
int __cdecl world_SetTileLods(world_sorted_tile *sorted, hal_hmtile **near_faces)
{
    hal_hmtile *near_list;
    world_sorted_tile *lod0_prev;
    world_sorted_tile *lod1_first;
    world_sorted_tile *cursor;
    world_sorted_tile *beside;
    hal_hmtile *patch;
    hal_hmtile *other;
    int band;
    int count;
    int lod;
    float blend;
    ushort flags;
    int x, z;

    near_list = NULL;
    if (sorted == NULL) {
        return 0;
    }

    band = 0;
    lod0_prev = NULL;
    lod1_first = sorted;
    while (sorted->dist2 < world_lod_dists[band + 1]) {
        band++;
    }

    count = 0;
    for (cursor = sorted;; cursor = cursor->next) {
        patch = &cursor->tile->patch;
        flags = cursor->tile->flags;
        while (cursor->dist2 < world_lod_dists[band + 1]) {
            band++;
            if (band == 3) {
                lod0_prev = cursor->prev;
            } else if (band == 1) {
                lod1_first = cursor; /* note: nothing reads it */
            }
        }

        switch (band) {
        case 0:
            count++;
            lod = 2;
            blend = 0.0f;
            break;
        case 1:
            count += 2;
            lod = 1;
            blend = (cursor->dist2 - world_lod_dists[band + 1]) / (world_lod_dists[band] - world_lod_dists[band + 1]);
            break;
        case 2:
            count += 2;
            lod = 1;
            blend = 0.0f;
            break;
        case 3:
            count += 3;
            lod = 0;
            blend = (cursor->dist2 - world_lod_dists[band + 1]) / (world_lod_dists[band] - world_lod_dists[band + 1]);
            break;
        default:
            count += 3;
            lod = 0;
            blend = 0.0f;
            break;
        }

        if ((flags & TILE_FIXED_LOD1) != 0) {
            lod = 1;
            blend = 0.0f;
            if ((current_game.Options[0] & OPTION_SHOW_FIXED_LODS) != 0) {
                cursor->tile->colors[24].b = 0;
                cursor->tile->colors[24].g = 0;
                cursor->tile->colors[20].b = 0;
                cursor->tile->colors[20].r = 0;
                cursor->tile->colors[4].b = 0;
                cursor->tile->colors[4].r = 0;
                cursor->tile->colors[0].b = 0;
                cursor->tile->colors[0].g = 0;
            }
        } else if ((flags & TILE_FIXED_LOD2) != 0) {
            lod = 2; /* note: blend keeps the distance's value, which level 2 does not use */
            if ((current_game.Options[0] & OPTION_SHOW_FIXED_LODS) != 0) {
                cursor->tile->colors[0].b = 0xff;
                cursor->tile->colors[0].g = 0xff;
                cursor->tile->colors[0].r = 0xff;
                cursor->tile->colors[4].b = 0;
                cursor->tile->colors[4].g = 0;
                cursor->tile->colors[4].r = 0;
                cursor->tile->colors[20].r = 0xff;
                cursor->tile->colors[20].g = 0xff;
                cursor->tile->colors[20].b = 0;
                cursor->tile->colors[24].r = 0xff;
                cursor->tile->colors[24].g = 0;
                cursor->tile->colors[24].b = 0xff;
            }
        }

        /* 0 is the tile's inside, 1 and 2 its edges towards x - 1 and x + 1, 3 and 4 those towards z - 1 and z + 1 */
        if (lod == 2) {
            patch->lods[0] = patch->lods[1] = patch->lods[2] = patch->lods[3] = patch->lods[4] = 2;
            patch->blends[0] = patch->blends[1] = patch->blends[2] = patch->blends[3] = patch->blends[4] = 0;
        } else {
            patch->lods[0] = patch->lods[1] = patch->lods[2] = patch->lods[3] = patch->lods[4] = (uchar)lod;
            patch->blends[4] = (ushort)(int)(blend * 65535.0f);
            patch->blends[3] = patch->blends[4];
            patch->blends[2] = patch->blends[3];
            patch->blends[1] = patch->blends[2];
            patch->blends[0] = patch->blends[1];
        }

        if ((cursor->tile->flags & (TILE_WATER | TILE_SHORE)) != 0) {
            world_water_SetTileHeights(cursor->tile);
        }
        tile_light_UpdateTileColors(cursor->tile);

        if (cursor->next == NULL) {
            cursor->tile->patch.next = NULL;
            break;
        }
        cursor->next->tile->patch.prev = &cursor->tile->patch;
        cursor->tile->patch.next = &cursor->next->tile->patch;
        if (near_list == NULL && cursor->dist2 < world_split_dist2) {
            cursor->next->tile->patch.prev = NULL;
            cursor->tile->patch.next = NULL;
            near_list = &cursor->next->tile->patch;
            *near_faces = &cursor->next->tile->patch;
        }
    }

    /* from the nearest tile back to the first one in the bands of level 0 */
    for (; cursor != lod0_prev; cursor = cursor->prev) {
        patch = &cursor->tile->patch;
        if (patch->lods[0] != 0) {
            continue;
        }
        x = cursor->x;
        z = cursor->z;
        if ((z > 0 && (beside = world_scan_tiles[z - 1][x]) != NULL && beside->tile->patch.lods[0] == 2) ||
            (z < world_scan_height - 1 && (beside = world_scan_tiles[z + 1][x]) != NULL &&
             beside->tile->patch.lods[0] == 2) ||
            (x > 0 && (beside = world_scan_tiles[z][x - 1]) != NULL && beside->tile->patch.lods[0] == 2) ||
            (x < world_scan_width - 1 && (beside = world_scan_tiles[z][x + 1]) != NULL &&
             beside->tile->patch.lods[0] == 2)) {
            patch->lods[0] = patch->lods[1] = patch->lods[2] = patch->lods[3] = patch->lods[4] = 1;
            patch->blends[0] = patch->blends[1] = patch->blends[2] = patch->blends[3] = patch->blends[4] = 0;
        }
    }

    /* a common edge takes the values of the tile with the coarser level, of the one at z - 1 or x - 1 where they are
       equal */
    for (cursor = sorted; cursor != NULL; cursor = cursor->next) {
        patch = &cursor->tile->patch;
        x = cursor->x;
        z = cursor->z;
        if (z > 0) {
            beside = world_scan_tiles[z - 1][x];
            if (beside != NULL) {
                other = &beside->tile->patch;
                if (other->lods[0] < patch->lods[0]) {
                    other->lods[4] = patch->lods[3];
                    other->blends[4] = patch->blends[3];
                } else {
                    patch->lods[3] = other->lods[4];
                    patch->blends[3] = other->blends[4];
                }
            }
        }
        if (x > 0) {
            beside = world_scan_tiles[z][x - 1];
            if (beside != NULL) {
                other = &beside->tile->patch;
                if (other->lods[0] < patch->lods[0]) {
                    other->lods[2] = patch->lods[1];
                    other->blends[2] = patch->blends[1];
                } else {
                    patch->lods[1] = other->lods[2];
                    patch->blends[1] = other->blends[2];
                }
            }
        }
    }

    patch = &sorted->tile->patch;
    patch->prev = NULL;
    (void)lod1_first;
    return count;
}

/* Makes the heights of the height map's tiles with a fixed level of detail fit the points that level draws: of a tile
   of level 1 the points between its 3 by 3 samples, of one of level 2 all but its four corners become interpolated
   heights. The points inside a tile always do, those on a side only where in every cell with the tile the neighbour
   there has a fixed level too (for a tile of level 2, that one), or lies outside the map. The side towards z + 1 is
   another matter: a tile of level 1 needs neighbours of level 2 there, and one of level 2 always gets it. Water and
   shore tiles are left alone. */
void __cdecl world_BlendTileEdges(void)
{
    uchar *codes;
    int code;
    ushort *cell;
    hmp_tile *tile;
    sbyte *heights;
    int x, z;
    int i;
    int base;
    int delta;

    codes = gsys_malloc(world_map->tile_count, 0);
    if (codes == NULL) {
        _assert("codes != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 2116);
    }
    memset(codes, 0xff, world_map->tile_count);

    cell = world_hmap.grid;
    for (z = 0; z < world_hmap.height; z++) {
        for (x = 0; x < world_hmap.width; x++, cell++) {
            code = codes[*cell & GRID_TILE_MASK];
            if (x > 0) {
                if ((world_hmap.grid[x + z * world_hmap.width - 1] & (GRID_FIXED_LOD1 | GRID_FIXED_LOD2)) == 0) {
                    code &= ~EDGE_LEFT_FIXED;
                }
                if ((world_hmap.grid[x + z * world_hmap.width - 1] & GRID_FIXED_LOD2) == 0) {
                    code &= ~EDGE_LEFT_LOD2;
                }
            }
            if (x < world_hmap.width - 1) {
                if ((world_hmap.grid[x + z * world_hmap.width + 1] & (GRID_FIXED_LOD1 | GRID_FIXED_LOD2)) == 0) {
                    code &= ~EDGE_RIGHT_FIXED;
                }
                if ((world_hmap.grid[x + z * world_hmap.width + 1] & GRID_FIXED_LOD2) == 0) {
                    code &= ~EDGE_RIGHT_LOD2;
                }
            }
            if (z > 0) {
                if ((world_hmap.grid[x + (z - 1) * world_hmap.width] & (GRID_FIXED_LOD1 | GRID_FIXED_LOD2)) == 0) {
                    code &= ~EDGE_TOP_FIXED;
                }
                if ((world_hmap.grid[x + (z - 1) * world_hmap.width] & GRID_FIXED_LOD2) == 0) {
                    code &= ~EDGE_TOP_LOD2;
                }
            }
            if (z < world_hmap.height - 1) {
                if ((world_hmap.grid[x + (z + 1) * world_hmap.width] & (GRID_FIXED_LOD1 | GRID_FIXED_LOD2)) == 0) {
                    code &= ~EDGE_BOTTOM_FIXED;
                }
                if ((world_hmap.grid[x + (z + 1) * world_hmap.width] & GRID_FIXED_LOD2) == 0) {
                    /* note: not EDGE_BOTTOM_LOD2, which so stays set for every tile, while EDGE_BOTTOM_FIXED is
                       lost to a neighbour of level 1 too */
                    code &= ~EDGE_BOTTOM_FIXED;
                }
            }
            codes[*cell & GRID_TILE_MASK] = (uchar)code;
        }
    }

    tile = world_hmap.tiles;
    for (i = 0; i < world_map->tile_count; i++, tile++) {
        code = codes[i];
        if ((tile->flags & (HMP_WATER | HMP_SHORE)) != 0) {
            continue;
        }
        heights = tile->heights;
        if ((tile->flags & HMP_FIXED_LOD1) != 0) {
            if ((code & EDGE_TOP_FIXED) != 0) {
                heights[1] = (sbyte)(heights[0] + (heights[2] - heights[0]) / 2);
                heights[3] = (sbyte)(heights[2] + (heights[4] - heights[2]) / 2);
            }
            if ((code & EDGE_LEFT_FIXED) != 0) {
                heights[5] = (sbyte)(heights[0] + (heights[10] - heights[0]) / 2);
                heights[15] = (sbyte)(heights[10] + (heights[20] - heights[10]) / 2);
            }
            if ((code & EDGE_RIGHT_FIXED) != 0) {
                heights[9] = (sbyte)(heights[4] + (heights[14] - heights[4]) / 2);
                heights[19] = (sbyte)(heights[14] + (heights[24] - heights[14]) / 2);
            }
            if ((code & EDGE_BOTTOM_FIXED) != 0) {
                heights[21] = (sbyte)(heights[20] + (heights[22] - heights[20]) / 2);
                heights[23] = (sbyte)(heights[22] + (heights[24] - heights[22]) / 2);
            }
            heights[6] = (sbyte)(heights[0] + (heights[12] - heights[0]) / 2);
            heights[7] = (sbyte)(heights[2] + (heights[12] - heights[2]) / 2);
            heights[8] = (sbyte)(heights[2] + (heights[14] - heights[2]) / 2);
            heights[11] = (sbyte)(heights[10] + (heights[12] - heights[10]) / 2);
            heights[13] = (sbyte)(heights[12] + (heights[14] - heights[12]) / 2);
            heights[16] = (sbyte)(heights[10] + (heights[22] - heights[10]) / 2);
            heights[17] = (sbyte)(heights[12] + (heights[22] - heights[12]) / 2);
            heights[18] = (sbyte)(heights[12] + (heights[24] - heights[12]) / 2);
        } else if ((tile->flags & HMP_FIXED_LOD2) != 0) {
            if ((code & EDGE_TOP_LOD2) != 0) {
                base = heights[0];
                delta = heights[4] - base;
                heights[1] = (sbyte)(base + delta / 4);
                heights[2] = (sbyte)(base + delta * 2 / 4);
                heights[3] = (sbyte)(base + delta * 3 / 4);
            }
            if ((code & EDGE_RIGHT_LOD2) != 0) {
                base = heights[4];
                delta = heights[24] - base;
                heights[9] = (sbyte)(base + delta / 4);
                heights[14] = (sbyte)(base + delta * 2 / 4);
                heights[19] = (sbyte)(base + delta * 3 / 4);
            }
            if ((code & EDGE_LEFT_LOD2) != 0) {
                base = heights[0];
                delta = heights[20] - base;
                heights[5] = (sbyte)(base + delta / 4);
                heights[10] = (sbyte)(base + delta * 2 / 4);
                heights[15] = (sbyte)(base + delta * 3 / 4);
            }
            if ((code & EDGE_BOTTOM_LOD2) != 0) {
                base = heights[20];
                delta = heights[24] - base;
                heights[21] = (sbyte)(base + delta / 4);
                heights[22] = (sbyte)(base + delta * 2 / 4);
                heights[23] = (sbyte)(base + delta * 3 / 4);
            }

            /* the diagonal between the two triangles, then the points on either side of it */
            base = heights[0];
            delta = heights[24] - base;
            heights[6] = (sbyte)(base + delta / 4);
            heights[12] = (sbyte)(base + delta * 2 / 4);
            heights[18] = (sbyte)(base + delta * 3 / 4);

            base = heights[6];
            delta = (heights[24] - heights[4]) / 4 + heights[4] - base;
            heights[7] = (sbyte)(base + delta / 3);
            heights[8] = (sbyte)(base + delta * 2 / 3);

            heights[13] = (sbyte)(heights[12] + ((heights[24] - heights[4]) / 2 + heights[4] - heights[12]) / 2);

            base = (heights[20] - heights[0]) * 3 / 4 + heights[0];
            delta = heights[18] - base;
            heights[16] = (sbyte)(base + delta / 3);
            heights[17] = (sbyte)(base + delta * 2 / 3);

            base = (heights[20] - heights[0]) / 2 + heights[0];
            heights[11] = (sbyte)(base + (heights[12] - base) / 2);
        }
    }
    gsys_free(codes);
}

/* Loads the world of level game_level from the resources "level/lv_<c>/...", c being 0 to 9 and then a, b and so on:
   the height map, the level's data, its reflection map and its water, and sets the clear color, the fog and the view
   distances to their start values. num_tiles is the least size of the tile cache and of the list of visible tiles;
   level 10 gets neither. */
void __cdecl world_LoadLevel(int num_tiles)
{
    char ref_name[40];

    /* not in the original, where a cutscene had room for 400 to 700 tiles and a mission for 2048. A tile that was seen stays
       taken for three frames, so a camera that moves fast needs several times what one picture shows, and without room the
       ground had holes. A wider screen shows more tiles at the sides. Beyond 6553 the numbers of the normals would not fit */
    if (num_tiles < 2048) {
        num_tiles = 2048;
    }
    if (hal_aspect > 4.0f / 3.0f) {
        num_tiles = (int)(num_tiles * hal_aspect / (4.0f / 3.0f));
    }
    if (num_tiles > 6144) {
        num_tiles = 6144;
    }

    sorted_pool_num = (ushort)num_tiles;
    sprintf(world_level_name, "level/lv_%c", game_level < LEVEL_TALORAAN ? game_level + '0' : game_level + ('a' - 10));
    world_map = NULL;
    if (game_level != LEVEL_TALORAAN) {
        tile_cache_Init(num_tiles);
        sorted_pool = gsys_malloc(num_tiles * sizeof(world_sorted_tile), 0);
        if (sorted_pool == NULL) {
            _assert("sorted_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 2282);
        }
    }
    world_LoadLevelHmp(false, world_level_name, world_level_name);
    l3d_LoadDatFile(world_level_name);
    sprintf(ref_name, "%s/ref_TM", world_level_name);
    craft_fx_LoadReflectionMap(ref_name);
    world_water_Init(&world_hmap, world_map->tile_count);

    world_fog_start_frac = 0.9f;
    if (game_level == 2) {
        world_fog_start_frac = 0.3f;
    }
    world_fog_unread = 5.0f;
    params_GetClearColor(&world_clear_color);
    hal_SetClearColor(world_clear_color.r, world_clear_color.g, world_clear_color.b);
    hal_EnableFog(true);

    world_view_dist_cam_y_hi = 16.0f;
    world_view_dist_cam_y_lo = 24.0f;
    world_view_dist = world_view_dist_cam_y_hi;
    world_view_cam_y_hi = game_level == 12 ? -2.0f : 2.0f;
    world_view_cam_y_lo = game_level == 12 ? -20.0f : -8.0f;
    world_view_scale = 1.0f;
    world_lod_dists = world_lod_dists_default;
    if (!cutscene_playing && game_level != LEVEL_SILVER_BONUS) {
        world_BlendTileEdges();
    }
    game_loop_hal_flags_off = 0;
    game_loop_hal_flags_on = game_loop_hal_flags_off;
}

/* Loads the height map "<level>/hmp" into world_map and sets world_hmap up from it: the grid, the tiles (a nearly
   flat one gets the fixed level of detail 2, and so does each cell whose tile has it), the extents, an empty object
   map, the texture cache from "<level>_TEX" with the textures of "<level>_TEXT", and the lights. Of the directional
   lights only the first counts; the point lights are linked into the object map, whose nodes are allocated here. With
   skip_lights not 0 world_lights, the list of lights for objects, and the view's pointer to it stay as they are.
   unused is not read. Always returns 1. */
int __cdecl world_LoadLevelHmp(int skip_lights, char *level, char *unused)
{
    char res_name[40];
    uint length;
    int resource;
    int num_tiles;
    int roughness;
    int row, col;
    int i;
    int pass;
    int num_lights;
    int num_links;
    hal_vec3 color;

    (void)unused;

    sprintf(res_name, "%s/hmp", level);
    length = gsys_GetResourceLength(game_resource_file, res_name);
    world_map = gsys_malloc(length, 0);
    if (world_map == NULL) {
        _assert("world_map != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 1588);
    }
    resource = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, resource, 0, length, world_map);
    gsys_UnloadResource(game_thread_id, resource);

    /* the file holds offsets from its start */
    world_map->tiles = (hmp_tile *)((uint)world_map->tiles + (uint)world_map);
    world_map->lights = (hmp_lights *)((uint)world_map->lights + (uint)world_map);
    world_hmap.grid = (ushort *)(world_map + 1);
    world_hmap.tiles = world_map->tiles;

    num_tiles = world_map->tile_count;
    for (i = 0; i < num_tiles; i++) {
        roughness = 0;
        for (row = 1; row < TILE_SIDE_POINTS - 1; row++) {
            for (col = 1; col < TILE_SIDE_POINTS - 1; col++) {
                roughness += FUN_0059f320(world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col] -
                                          world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col - 1]);
                roughness += FUN_0059f320(world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col] -
                                          world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col + 1]);
                roughness += FUN_0059f320(world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col] -
                                          world_hmap.tiles[i].heights[(row - 1) * TILE_SIDE_POINTS + col]);
                roughness += FUN_0059f320(world_hmap.tiles[i].heights[row * TILE_SIDE_POINTS + col] -
                                          world_hmap.tiles[i].heights[(row + 1) * TILE_SIDE_POINTS + col]);
            }
        }
        if (roughness < FLAT_TILE_ROUGHNESS) {
            world_hmap.tiles[i].flags |= HMP_FIXED_LOD2;
        }
    }

    /* a cell is 2.0 on a side */
    world_hmap.min_x = world_map->origin_x;
    world_hmap.max_x = (float)world_map->width * 2.0f + world_hmap.min_x;
    world_hmap.min_z = world_map->origin_z;
    world_hmap.max_z = (float)world_map->height * 2.0f + world_hmap.min_z;
    world_hmap.size_x = (float)world_map->width * 2.0f;
    world_hmap.size_z = (float)world_map->height * 2.0f;
    world_hmap.width = world_map->width;
    world_hmap.height = world_map->height;
    world_hmap.height_scale = world_map->height_scale * 256.0f;
    world_hmap.origin_x = world_hmap.min_x;
    world_hmap.origin_y = world_map->origin_y;
    world_hmap.origin_z = world_hmap.min_z;

    world_hmap.omap = gsys_malloc(world_hmap.width * world_hmap.height * sizeof(ushort), 0);
    if (world_hmap.omap == NULL) {
        _assert("world_hmap.omap != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 1760);
    }
    for (i = 0; i < world_hmap.width * world_hmap.height; i++) {
        world_hmap.omap[i] = NONE;
    }
    for (i = 0; i < world_hmap.width * world_hmap.height; i++) {
        if ((world_hmap.tiles[world_hmap.grid[i] & GRID_TILE_MASK].flags & HMP_FIXED_LOD2) != 0) {
            world_hmap.grid[i] |= GRID_FIXED_LOD2;
        }
    }

    sprintf(res_name, "%s_TEX", level);
    length = gsys_GetResourceLength(game_resource_file, res_name);
    world_hmap.tcache = gsys_malloc(length, 0);
    if (world_hmap.tcache == NULL) {
        _assert("world_hmap.tcache != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 1780);
    }
    resource = gsys_LoadResource(game_thread_id, NULL, game_resource_file, res_name, 0);
    gsys_GetData(game_thread_id, NULL, resource, 0, length, world_hmap.tcache);
    gsys_UnloadResource(game_thread_id, resource);
    /* an entry is two words, the texture and its material */
    for (i = 0; i < world_map->texture_count; i++) {
        world_hmap.tcache[(i << 1) | 1] = NONE;
    }
    world_water_InitTexAnims(world_map->texture_count);
    sprintf(res_name, "%s_TEXT", level);
    world_pc_LoadTextures(&world_hmap, world_map->texture_count, res_name);

    /* the first pass takes the directional light and counts the nodes the point lights need, the second links them */
    num_lights = 0;
    num_links = 0;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < world_map->lights->count; i++) {
            if (world_map->lights->lights[i].type == HMP_LIGHT_DIRECTIONAL) {
                if (world_map->lights->lights[i].skip && 0) { /* note: the test is switched off */
                    continue;
                }
                if (num_lights >= 1 || pass != 0) {
                    continue;
                }
                hal_vec_Normalize(&world_map->lights->lights[i].dir);
                if (world_map->lights->lights[i].flip) { /* note: turns the color negative, not the direction round */
                    world_map->lights->lights[i].color[0] = -world_map->lights->lights[i].color[0];
                    world_map->lights->lights[i].color[1] = -world_map->lights->lights[i].color[1];
                    world_map->lights->lights[i].color[2] = -world_map->lights->lights[i].color[2];
                }
                if (skip_lights == 0) {
                    world_lights[num_lights].next = NULL;
                    if (num_lights == 0) {
                        world_lights[num_lights].prev = NULL;
                    } else {
                        world_lights[num_lights].prev = &world_lights[num_lights - 1];
                        world_lights[num_lights - 1].next = &world_lights[num_lights];
                    }
                    world_lights[num_lights].type = LIGHT_DIRECTIONAL;
                    world_lights[num_lights].dir.x = world_map->lights->lights[i].dir.x;
                    world_lights[num_lights].dir.y = world_map->lights->lights[i].dir.y;
                    world_lights[num_lights].dir.z = world_map->lights->lights[i].dir.z;
                    color.x = world_map->lights->lights[i].color[0] / 255.0f;
                    color.y = world_map->lights->lights[i].color[1] / 255.0f;
                    color.z = world_map->lights->lights[i].color[2] / 255.0f;
                    hal_vec_Normalize(&color);
                    world_lights[num_lights].color[0] = color.x;
                    world_lights[num_lights].color[1] = color.y;
                    world_lights[num_lights].color[2] = color.z;
                }
                world_hmap.lights[num_lights] = &world_map->lights->lights[i];
                num_lights++;
            } else if (world_map->lights->lights[i].type == HMP_LIGHT_POINT) {
                if (world_map->lights->lights[i].flip && pass == 1) {
                    world_map->lights->lights[i].color[0] = -world_map->lights->lights[i].color[0];
                    world_map->lights->lights[i].color[1] = -world_map->lights->lights[i].color[1];
                    world_map->lights->lights[i].color[2] = -world_map->lights->lights[i].color[2];
                }
                if (pass == 0) {
                    num_links += tile_light_LinkHmpLight(&world_map->lights->lights[i], false);
                } else {
                    tile_light_LinkHmpLight(&world_map->lights->lights[i], true);
                }
            }
        }
        if (pass == 0) {
            world_InitMapNodes(num_links + sorted_pool_num + params_GetExtraMapNodes());
            if (num_links == 0) {
                break;
            }
        }
    }
    if (num_lights < MAX_WORLD_LIGHTS) {
        world_hmap.lights[num_lights] = NULL;
    }

    world_hmap.ambient[0] = (float)world_map->lights->ambient[0];
    world_hmap.ambient[1] = (float)world_map->lights->ambient[1];
    world_hmap.ambient[2] = (float)world_map->lights->ambient[2];
    world_object_light[0] = (float)world_map->lights->object_light[0] / 255.0f;
    world_object_light[1] = (float)world_map->lights->object_light[1] / 255.0f;
    world_object_light[2] = (float)world_map->lights->object_light[2] / 255.0f;

    if (skip_lights == 0) {
        if (num_lights < MAX_WORLD_LIGHTS) {
            world_lights[num_lights].next = NULL;
            if (num_lights == 0) {
                world_lights[num_lights].prev = NULL;
            } else {
                world_lights[num_lights].prev = &world_lights[num_lights - 1];
                world_lights[num_lights - 1].next = &world_lights[num_lights];
            }
            world_lights[num_lights].type = LIGHT_AMBIENT;
            world_lights[num_lights].color[0] = 0.5f;
            world_lights[num_lights].color[1] = 0.5f;
            world_lights[num_lights].color[2] = 0.5f;
            num_lights++;
        }
        if (num_lights > 0) {
            viewports[0].view.lights = world_lights;
        }
    }
    return 1;
}

/* Allocates the count nodes of the object map and links them all into the free list. */
void __cdecl world_InitMapNodes(int count)
{
    int i;

    map_nodes_pool = gsys_malloc(count * sizeof(world_map_node), 0);
    if (map_nodes_pool == NULL) {
        _assert("map_nodes_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world.c", 189);
    }
    for (i = 0; i < count; i++) {
        map_nodes_pool[i].prev = (ushort)(i - 1);
        map_nodes_pool[i].next = (ushort)(i + 1);
        map_nodes_pool[i].obj = NULL;
    }
    map_nodes_pool[count - 1].next = NONE;
    map_nodes_pool[0].prev = NONE;
    map_nodes_unread = NONE; /* note: nothing reads it */
    map_nodes_free = 0;
}

/* Frees the height map with its object map and texture cache, if one is loaded, and on every level but 10 the tile
   cache, the object map's nodes and the list of visible tiles. */
void __cdecl world_UnloadLevel(void)
{
    if (world_map != NULL) {
        gsys_free(world_hmap.omap);
        gsys_free(world_hmap.tcache);
        gsys_free(world_map);
        world_map = NULL;
    }
    if (game_level != LEVEL_TALORAAN) { /* note: world_LoadLevelHmp allocates the nodes on level 10 too */
        FUN_004cf9a1();
        tile_cache_Exit();
        world_ExitMapNodes();
        gsys_free(sorted_pool);
    }
}

/* Frees the nodes of the object map. */
void __cdecl world_ExitMapNodes(void)
{
    gsys_free(map_nodes_pool);
}

/* Sets the factor that widens and lengthens the volume in which terrain is drawn; 1.0 is the normal view. */
void __cdecl world_SetViewScale(float scale)
{
    world_view_scale = scale;
}

/* Sets the terrain's view distances, in cells of the height map, for a camera whose y is world_view_cam_y_hi or more
   (dist_cam_y_hi) and for one whose y is world_view_cam_y_lo or less (dist_cam_y_lo); world_UpdateViewDist takes a
   value between them for a y between those. y points down, so the first is the distance for a camera low over the
   ground and the second the one for a camera high up. */
void __cdecl world_SetViewDists(float dist_cam_y_hi, float dist_cam_y_lo)
{
    world_view_dist_cam_y_hi = dist_cam_y_hi;
    world_view_dist_cam_y_lo = dist_cam_y_lo;
}

/* Makes dists the squared distances by which world_SetTileLods chooses the terrain's level of detail: six values, the
   last 0.0, which ends its search. The array is kept, not copied. */
void __cdecl world_SetLodDists(float *dists)
{
    world_lod_dists = dists;
}

/* Sets world_view_dist by the y of the first viewport's camera, or to 22.0 on level 10, and from it world_split_dist2,
   the squared distance at which world_SetTileLods cuts the list of tiles in two (0.0, no cut, on levels 2 and 19), and
   the view's far clip distance. */
void __cdecl world_UpdateViewDist(hal_view *view)
{
    float cam_y;

    cam_y = viewports[0].cam->matrix.pos[1];
    if (cam_y > world_view_cam_y_hi || world_view_cam_y_hi <= world_view_cam_y_lo) {
        world_view_dist = world_view_dist_cam_y_hi;
    } else if (cam_y < world_view_cam_y_lo) {
        world_view_dist = world_view_dist_cam_y_lo;
    } else {
        world_view_dist = (world_view_dist_cam_y_lo - world_view_dist_cam_y_hi) * (cam_y - world_view_cam_y_hi) /
                              (world_view_cam_y_lo - world_view_cam_y_hi) +
                          world_view_dist_cam_y_hi;
    }
    if (game_level == LEVEL_TALORAAN) {
        world_view_dist = 22.0f;
    }
    if (game_level == 2 || game_level == CUTSCENE_LOGOS) {
        world_split_dist2 = 0.0f;
    } else {
        world_split_dist2 = world_fog_start_frac * 0.7f;
        world_split_dist2 = world_split_dist2 * world_split_dist2 * world_view_dist * world_view_dist;
    }
    view->far_clip = (world_view_dist - world_view_dist / 4.0f + 1.0f) * 2.0f;
}
