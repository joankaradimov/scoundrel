#include "rs3d_decls.h"

/* tile_light.c: the lighting of the terrain. It computes a tile's vertex normals only as finely as its level
   of detail needs them, lights the vertices with the ambient color, the sun and the level's point lights,
   and keeps the result in the cached tile. On top of that come the dynamic lights of shots and explosions,
   objects with a handler of their own here that link themselves into the object map's cells they reach;
   their colors are added anew in each frame, in the buffer that tile_dcol_pool points to. */

/* No tile, no map node: the end of every list of indices. */
#ifndef NONE
#define NONE 0xffff
#endif

/* cached_tiles_pool: the heads of the list of reusable tiles, its first and its last. */
#ifndef LIST_REUSE
#define LIST_REUSE 3
#endif
#ifndef LIST_REUSE_END
#define LIST_REUSE_END 4
#endif

/* An object-map entry with this bit is the map node of a cached tile. */
#ifndef OMAP_TILE
#define OMAP_TILE 0x8000
#endif

/* world_map_node.kind: a node that holds a light of the level's hmp file. */
#ifndef MAP_NODE_HMP_LIGHT
#define MAP_NODE_HMP_LIGHT 2
#endif

/* A grid cell's tile number; its top bits are flags. */
#ifndef GRID_TILE_MASK
#define GRID_TILE_MASK 0x1fff
#endif

/* tile_cache_tile.flags: the two low bits say how many of the tile's normals are still to compute: 3 all,
   2 all but the corners', 1 only the fine grid's, 0 none. */
#ifndef TILE_NO_NORMALS
#define TILE_NO_NORMALS 0x3
#endif
#ifndef TILE_CORNER_NORMALS
#define TILE_CORNER_NORMALS 0x2
#endif
#ifndef TILE_MID_NORMALS
#define TILE_MID_NORMALS 0x1
#endif
#ifndef TILE_WATER
#define TILE_WATER 0x40
#endif

/* world_map_node.kind */
#ifndef MAP_NODE_TILE
#define MAP_NODE_TILE 0
#endif
#ifndef MAP_NODE_DLIGHT
#define MAP_NODE_DLIGHT 1
#endif

/* tile_cache_tile.flags: the two low bits hold the finest level of detail whose normals the tile has: 0 all of them,
   1 the 3x3 grid, 2 the corners, 3 none */
#ifndef TILE_OUTSIDE
#define TILE_OUTSIDE 0x20
#endif
#ifndef TILE_SHORE
#define TILE_SHORE 0x80
#endif

/* messages */
#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DLIGHT_SET
#define MSG_DLIGHT_SET 0x1000
#endif

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_SMALL_SIZE
#define OBJ_UMEM_SMALL_SIZE 128
#endif

/* group_ids: the dynamic lights */
#ifndef GROUP_DLIGHTS
#define GROUP_DLIGHTS 27
#endif

/* DLIGHT_MSG.Flags: what the message sets */
#ifndef DLIGHT_SET_POS
#define DLIGHT_SET_POS 0x1
#endif
#ifndef DLIGHT_SET_COLOR
#define DLIGHT_SET_COLOR 0x2
#endif

/* DLIGHT_VARS.Flags: the light has to be linked into the object map again */
#ifndef DLIGHT_MOVED
#define DLIGHT_MOVED 0x1
#endif

/* DLIGHT_MSG.Flags and DLIGHT_VARS.Flags: the color steps through a ramp; the object is deleted at the ramp's end */
#ifndef DLIGHT_RAMP
#define DLIGHT_RAMP 0x100
#endif
#ifndef DLIGHT_RAMP_ONCE
#define DLIGHT_RAMP_ONCE 0x200
#endif

#ifndef DLIGHT_MAX_NODES
#define DLIGHT_MAX_NODES 64
#endif

/* The blocks of five normals a tile can have, tile_cache_tile.cnorm. */
#define NUM_NORMAL_BLOCKS 5

/* The most lights one tile is lit with. */
#define MAX_TILE_LIGHTS 9

/* The 5x5 heights of the tile in a grid cell of hmap. */
#define CELL_HEIGHTS(cell) (hmap->tiles[hmap->grid[cell] & GRID_TILE_MASK].heights)

/* Stores the unit normal of a vertex from the heights of its four neighbours. */
#define CALC_NORMAL(normal, prev_x, next_x, prev_z, next_z) \
    do { \
        nx = (float)((prev_x) - (next_x)); \
        nz = (float)((prev_z) - (next_z)); \
        len = (float)sqrt(nx * nx + ny * ny + nz * nz); \
        (normal).field_0x0.x = nx / len; \
        (normal).field_0x4.y = ny / len; \
        (normal).field_0x8.z = nz / len; \
    } while (0)

/* Lights one vertex of the tile, offset_x and offset_z of a cell from the tile's origin. */
#define LIGHT_VERTEX(vertex, normal, offset_x, offset_z) \
    tile_light_LightVertex(&tile->colors[vertex], normal, lights, tileX + (offset_x), \
                           (float)heights[vertex] * heightScale, tileZ + (offset_z))

/* Computes the normals of a tile's four corner vertices, normals 0 to 3 of its block 0, and marks them done.
   The differences reach into the neighbouring tiles of hmap; at the map's border the tile stands in for the
   neighbour it lacks. A tile without the block takes a free one; where none is free and tile_light_FreeNormals fails, the tile
   stays as it is. */
void __cdecl tile_light_CalcCornerNormals(tile_cache_tile *tile, struct world_hmap *hmap)
{
    D3DVECTOR *normals;
    sbyte *heights;
    sbyte *prevX;
    sbyte *nextX;
    sbyte *prevZ;
    sbyte *nextZ;
    float nx;
    float ny;
    float nz;
    float len;
    int cell;

    cell = tile->x + tile->z * hmap->width;
    heights = CELL_HEIGHTS(cell);
    ny = 256.0f / hmap->height_scale;

    if (tile->cnorm[0] == 0) {
        if (cnorm_free_count == 0 && !tile_light_FreeNormals()) {
            return;
        }
        cnorm_free_count--;
        tile->cnorm[0] = cnorm_free[cnorm_free_count];
    }
    normals = &cnorm_pool[tile->cnorm[0]];

    prevX = tile->x > 0 ? CELL_HEIGHTS(cell - 1) : CELL_HEIGHTS(cell);
    nextX = tile->x < hmap->width - 1 ? CELL_HEIGHTS(cell + 1) : CELL_HEIGHTS(cell);
    prevZ = tile->z > 0 ? CELL_HEIGHTS(cell - hmap->width) : CELL_HEIGHTS(cell);
    nextZ = tile->z < hmap->height - 1 ? CELL_HEIGHTS(cell + hmap->width) : CELL_HEIGHTS(cell);

    CALC_NORMAL(normals[0], prevX[3], heights[1], prevZ[15], heights[5]);
    CALC_NORMAL(normals[1], heights[3], nextX[1], prevZ[19], heights[9]);
    CALC_NORMAL(normals[2], prevX[23], heights[21], heights[15], nextZ[5]);
    CALC_NORMAL(normals[3], heights[23], nextX[21], heights[19], nextZ[9]);

    tile->flags = (tile->flags & ~TILE_NO_NORMALS) | TILE_CORNER_NORMALS;
}

/* Takes the normal blocks of reusable tiles back, from the front of the reuse list, until at least ten are
   free. It passes over water tiles and tiles that outside copies hang on; a tile that loses its blocks is
   marked to have all its normals computed again. Returns 1 when ten are free and 0 when the list ends
   first, whatever it freed on the way. */
int __cdecl tile_light_FreeNormals(void)
{
    tile_cache_tile *tile;
    int i;

    for (tile = &cached_tiles_pool[cached_tiles_pool[LIST_REUSE].next]; cnorm_free_count < 10;
         tile = &cached_tiles_pool[tile->next]) {
        if (tile->index == LIST_REUSE_END) {
            return 0;
        }
        if ((tile->copy_next == NONE || tile->copy_src != NONE) && !(tile->flags & TILE_WATER) &&
            tile->cnorm[0] != 0) {
            /* note: the block is read before the index is tested, so a tile with all five has cnorm[5], its
               flags, read too */
            for (i = 0; tile->cnorm[i] != 0 && i < NUM_NORMAL_BLOCKS; i++) {
                cnorm_free[cnorm_free_count] = tile->cnorm[i];
                cnorm_free_count++;
                tile->cnorm[i] = 0;
            }
            tile->flags |= TILE_NO_NORMALS;
        }
    }
    return 1;
}

/* Computes the five normals that make a tile's corners a 3x3 grid, the middles of its edges and its center,
   into its block 1, and marks them done. It treats the neighbours, the border and a missing block as
   tile_light_CalcCornerNormals does. */
void __cdecl tile_light_CalcMidNormals(tile_cache_tile *tile, struct world_hmap *hmap)
{
    D3DVECTOR *normals;
    sbyte *heights;
    sbyte *prevX;
    sbyte *nextX;
    sbyte *prevZ;
    sbyte *nextZ;
    float nx;
    float ny;
    float nz;
    float len;
    int cell;

    cell = tile->x + tile->z * hmap->width;
    heights = CELL_HEIGHTS(cell);
    ny = 256.0f / hmap->height_scale;

    if (tile->cnorm[1] == 0) {
        if (cnorm_free_count == 0 && !tile_light_FreeNormals()) {
            return;
        }
        cnorm_free_count--;
        tile->cnorm[1] = cnorm_free[cnorm_free_count];
    }
    normals = &cnorm_pool[tile->cnorm[1]];

    /* the one height of each neighbour that is needed */
    prevX = tile->x > 0 ? &CELL_HEIGHTS(cell - 1)[13] : &CELL_HEIGHTS(cell)[13];
    nextX = tile->x < hmap->width - 1 ? &CELL_HEIGHTS(cell + 1)[11] : &CELL_HEIGHTS(cell)[11];
    prevZ = tile->z > 0 ? &CELL_HEIGHTS(cell - hmap->width)[17] : &CELL_HEIGHTS(cell)[17];
    nextZ = tile->z < hmap->height - 1 ? &CELL_HEIGHTS(cell + hmap->width)[7] : &CELL_HEIGHTS(cell)[7];

    CALC_NORMAL(normals[0], heights[1], heights[3], *prevZ, heights[7]);
    CALC_NORMAL(normals[1], *prevX, heights[11], heights[5], heights[15]);
    CALC_NORMAL(normals[2], heights[11], heights[13], heights[7], heights[17]);
    CALC_NORMAL(normals[3], heights[13], *nextX, heights[9], heights[19]);
    CALC_NORMAL(normals[4], heights[21], heights[23], heights[17], *nextZ);

    tile->flags = (tile->flags & ~TILE_NO_NORMALS) | TILE_MID_NORMALS;
}

/* Computes the sixteen normals that complete a tile's 5x5 grid and marks all its normals done. Fifteen go
   into its blocks 2 to 4, vertex 23's into the last place of block 0, which the tile must have already. It
   treats the neighbours and the border as tile_light_CalcCornerNormals does. A tile without the three
   blocks takes free ones; where fewer than three are free and tile_light_FreeNormals fails, nothing more
   is done. */
void __cdecl tile_light_CalcFineNormals(tile_cache_tile *tile, struct world_hmap *hmap)
{
    D3DVECTOR *normals;
    sbyte *heights;
    sbyte *prevX;
    sbyte *nextX;
    sbyte *prevZ;
    sbyte *nextZ;
    float nx;
    float ny;
    float nz;
    float len;
    int cell;
    int col;

    cell = tile->x + tile->z * hmap->width;
    heights = CELL_HEIGHTS(cell);
    ny = 256.0f / hmap->height_scale;

    if (tile->cnorm[2] == 0) {
        if (cnorm_free_count < 3 && !tile_light_FreeNormals()) {
            return;
        }
        cnorm_free_count--;
        tile->cnorm[2] = cnorm_free[cnorm_free_count];
        cnorm_free_count--;
        tile->cnorm[3] = cnorm_free[cnorm_free_count];
        cnorm_free_count--;
        tile->cnorm[4] = cnorm_free[cnorm_free_count];
    }

    prevX = tile->x > 0 ? CELL_HEIGHTS(cell - 1) : CELL_HEIGHTS(cell);
    nextX = tile->x < hmap->width - 1 ? CELL_HEIGHTS(cell + 1) : CELL_HEIGHTS(cell);
    prevZ = tile->z > 0 ? CELL_HEIGHTS(cell - hmap->width) : CELL_HEIGHTS(cell);
    nextZ = tile->z < hmap->height - 1 ? CELL_HEIGHTS(cell + hmap->width) : CELL_HEIGHTS(cell);

    /* the second row, vertices 5 to 9 */
    normals = &cnorm_pool[tile->cnorm[2]];
    CALC_NORMAL(normals[0], prevX[8], heights[6], heights[0], heights[10]);
    for (col = 1; col < 4; col++) {
        CALC_NORMAL(normals[col], heights[col + 4], heights[col + 6], heights[col], heights[col + 10]);
    }
    CALC_NORMAL(normals[4], heights[8], nextX[6], heights[4], heights[14]);

    /* the fourth row, vertices 15 to 19 */
    normals = &cnorm_pool[tile->cnorm[3]];
    CALC_NORMAL(normals[0], prevX[18], heights[16], heights[10], heights[20]);
    for (col = 1; col < 4; col++) {
        CALC_NORMAL(normals[col], heights[col + 14], heights[col + 16], heights[col + 10], heights[col + 20]);
    }
    CALC_NORMAL(normals[4], heights[18], nextX[16], heights[14], heights[24]);

    /* the second and the fourth vertex of the other rows: 1, 3, 11, 13, 21 and 23 */
    normals = &cnorm_pool[tile->cnorm[4]];
    CALC_NORMAL(normals[0], heights[0], heights[2], prevZ[16], heights[6]);
    CALC_NORMAL(normals[1], heights[2], heights[4], prevZ[18], heights[8]);
    CALC_NORMAL(normals[2], heights[10], heights[12], heights[6], heights[16]);
    CALC_NORMAL(normals[3], heights[12], heights[14], heights[8], heights[18]);
    CALC_NORMAL(normals[4], heights[20], heights[22], heights[16], nextZ[6]);
    normals = &cnorm_pool[tile->cnorm[0]];
    CALC_NORMAL(normals[4], heights[22], heights[24], heights[18], nextZ[8]);

    tile->flags = tile->flags & ~TILE_NO_NORMALS;
}

/* Lights the vertex colors of a tile that its level of detail, lods[0], draws: the 4 corners, the 3x3 grid
   at level 1, all 25 vertices at level 0. The normals have to be there. Besides the sun it uses up to nine
   lights of the level's hmp file, those linked to the world map's cell at the tile's x and z. */
void __cdecl tile_light_LightTile(tile_cache_tile *tile)
{
    hmp_light *lights[MAX_TILE_LIGHTS + 1];
    D3DVECTOR *normals;
    sbyte *heights;
    float heightScale;
    float tileX;
    float tileZ;
    uint node;
    int lightCount;

    lightCount = 0;
    if (world_hmap.omap != NULL) {
        node = world_hmap.omap[tile->x + tile->z * world_hmap.width];
        if (node != NONE) {
            /* note: the cell's first node is passed over without a look at its kind; it is the tile's own where
               the cell has a cached tile */
            for (node = map_nodes_pool[node & ~OMAP_TILE].next; node != NONE; node = map_nodes_pool[node].next) {
                if (map_nodes_pool[node].kind == MAP_NODE_HMP_LIGHT) {
                    lights[lightCount] = map_nodes_pool[node].obj;
                    lightCount++;
                }
                if (lightCount >= MAX_TILE_LIGHTS) {
                    break;
                }
            }
        }
    }
    lights[lightCount] = NULL;

    heights = tile->patch.heights;
    tileX = (float)tile->x;
    tileZ = (float)tile->z;
    heightScale = world_hmap.height_scale / 256.0f / 2.0f;

    normals = &cnorm_pool[tile->cnorm[0]];
    LIGHT_VERTEX(0, normals++, 0.0f, 0.0f);
    LIGHT_VERTEX(4, normals++, 1.0f, 0.0f);
    LIGHT_VERTEX(20, normals++, 0.0f, 1.0f);
    LIGHT_VERTEX(24, normals, 1.0f, 1.0f);

    if (tile->patch.lods[0] < 2) {
        normals = &cnorm_pool[tile->cnorm[1]];
        LIGHT_VERTEX(2, normals++, 0.5f, 0.0f);
        LIGHT_VERTEX(10, normals++, 0.0f, 0.5f);
        LIGHT_VERTEX(12, normals++, 0.5f, 0.5f);
        LIGHT_VERTEX(14, normals++, 1.0f, 0.5f);
        LIGHT_VERTEX(22, normals, 0.5f, 1.0f);

        if (tile->patch.lods[0] == 0) {
            normals = &cnorm_pool[tile->cnorm[2]];
            LIGHT_VERTEX(5, normals++, 0.0f, 0.25f);
            LIGHT_VERTEX(6, normals++, 0.25f, 0.25f);
            LIGHT_VERTEX(7, normals++, 0.5f, 0.25f);
            LIGHT_VERTEX(8, normals++, 0.75f, 0.25f);
            LIGHT_VERTEX(9, normals, 1.0f, 0.25f);

            normals = &cnorm_pool[tile->cnorm[3]];
            LIGHT_VERTEX(15, normals++, 0.0f, 0.75f);
            LIGHT_VERTEX(16, normals++, 0.25f, 0.75f);
            LIGHT_VERTEX(17, normals++, 0.5f, 0.75f);
            LIGHT_VERTEX(18, normals++, 0.75f, 0.75f);
            LIGHT_VERTEX(19, normals, 1.0f, 0.75f);

            normals = &cnorm_pool[tile->cnorm[4]];
            LIGHT_VERTEX(1, normals++, 0.25f, 0.0f);
            LIGHT_VERTEX(3, normals++, 0.75f, 0.0f);
            LIGHT_VERTEX(11, normals++, 0.25f, 0.5f);
            LIGHT_VERTEX(13, normals++, 0.75f, 0.5f);
            LIGHT_VERTEX(21, normals, 0.25f, 1.0f);

            normals = &cnorm_pool[tile->cnorm[0]];
            LIGHT_VERTEX(23, normals + 4, 0.75f, 1.0f);
        }
    }
}

/* a color component held to 0..255 */
#define CLAMP_COLOR(c) ((c) >= 256.0f ? 255.0f : (c) < 0.0f ? 0.0f : (c))

/* Writes the r, g and b of a terrain vertex: the height map's ambient color, the sun's (world_hmap.lights[0]) by the
   angle between its direction and the normal, and what each light of the NULL-terminated list adds. A square light
   falls off with the greater of the distances in x and z, whatever the height and the normal; the others with the
   distance, by the angle to the normal. x, y and z are in cells of the height map, as the lights' positions are. */
void __cdecl tile_light_LightVertex(hal_rgba *color, D3DVECTOR *normal, hmp_light **lights, float x, float y, float z)
{
    hmp_light *sun;
    hmp_light *light;           /* a point light: its dir is its position */
    float c0, c1, c2;
    float dot;
    float d;
    float distSq;
    float radius;
    float scale;
    float absDx, absDz;

    sun = world_hmap.lights[0];
    dot = normal->field_0x0.x * sun->dir.x + normal->field_0x4.y * sun->dir.y + normal->field_0x8.z * sun->dir.z;
    if (dot > 0.0f) {
        c0 = sun->color[0] * dot + world_hmap.ambient[0];
        c1 = sun->color[1] * dot + world_hmap.ambient[1];
        c2 = sun->color[2] * dot + world_hmap.ambient[2];
    } else {
        c0 = world_hmap.ambient[0];
        c1 = world_hmap.ambient[1];
        c2 = world_hmap.ambient[2];
    }

    while ((light = *lights++) != NULL) {
        if (light->square) {
            absDx = x - light->dir.x;
            if (absDx < 0.0f)
                absDx = -absDx;
            absDz = z - light->dir.z;
            if (absDz < 0.0f)
                absDz = -absDz;
            radius = light->radius;
            if (!(absDx < radius && absDz < radius))
                continue;
            if (absDx > absDz)
                scale = (float)sqrt(1.0f - absDx / light->radius);
            else
                scale = (float)sqrt(1.0f - absDz / light->radius);
            c0 = light->color[0] * scale + c0;
            c1 = light->color[1] * scale + c1;
            c2 = light->color[2] * scale + c2;
        } else {
            d = x - light->dir.x;
            dot = normal->field_0x0.x * d;
            distSq = d * d;
            d = y - light->dir.y;
            dot = normal->field_0x4.y * d + dot;
            distSq = d * d + distSq;
            d = z - light->dir.z;
            dot = normal->field_0x8.z * d + dot;
            distSq = d * d + distSq;
            if (dot > 0.01f) {
                radius = light->radius;
                if (radius * radius > distSq) {
                    if (distSq < 0.0001f) {
                        c0 += light->color[0];
                        c1 += light->color[1];
                        c2 += light->color[2];
                    } else {
                        scale = (float)((1.0 / sqrt(distSq) - 1.0f / radius) * dot);
                        c0 = light->color[0] * scale + c0;
                        c1 = light->color[1] * scale + c1;
                        c2 = light->color[2] * scale + c2;
                    }
                }
            }
        }
    }

    color->r = (uchar)(int)CLAMP_COLOR(c0);
    color->g = (uchar)(int)CLAMP_COLOR(c1);
    color->b = (uchar)(int)CLAMP_COLOR(c2);
}

/* Counts the cells of the height map that a point light of the level reaches (all in its bounding square where the
   light is square), and with link not 0 also puts a node of the light into the object map's list of each: before the
   first node of another such light, or at the list's end. Returns the count; where the free list runs out it returns at
   once, the cell without a node counted too. The light comes with its position (in dir) and radius in world units
   relative to the map's origin; a linking call leaves them in cells, as tile_light_LightVertex reads them, and a
   counting call sets them back. */
int __cdecl tile_light_LinkHmpLight(hmp_light *light, int link)
{
    int count;
    float radiusSq;
    float heightScale;
    int row, rowMax;
    int col, colMax;
    int cell;
    hmp_tile *tile;
    float dx, dy, dz;
    float distSq;
    uint node;
    uint next, prev;
    uint insertAt;

    count = 0;
    light->dir.x /= 2.0f;
    light->dir.y /= 2.0f;
    light->dir.z /= 2.0f;
    light->radius /= 2.0f;
    radiusSq = light->radius * light->radius;
    heightScale = world_hmap.height_scale / 256.0f / 2.0f;

    row = (int)(light->dir.z - light->radius);
    if (row < 0)
        row = 0;
    rowMax = (int)(light->dir.z + light->radius);
    if (rowMax >= world_hmap.height)
        rowMax = world_hmap.height - 1;
    colMax = (int)(light->dir.x + light->radius);
    if (colMax >= world_hmap.width)
        colMax = world_hmap.width - 1;

    for (; row <= rowMax; row++) {
        col = (int)(light->dir.x - light->radius);
        if (col < 0)
            col = 0;
        cell = col + row * world_hmap.width;
        for (; col <= colMax; col++) {
            tile = &world_hmap.tiles[world_hmap.grid[cell] & GRID_TILE_MASK];
            /* note: in the light's own row this is the distance to its border at row + 1, not 0, and dx likewise in its
               column, so a small light can miss the very cell it is in */
            dz = light->dir.z - (float)row;
            if (dz > 0.0f)
                dz -= 1.0f;
            dx = light->dir.x - (float)col;
            if (dx > 0.0f)
                dx -= 1.0f;
            dy = (float)tile->min_height * heightScale - light->dir.y;
            if (dy < 0.0f) {
                dy = light->dir.y - (float)tile->max_height * heightScale;
                if (dy < 0.0f)
                    dy = 0.0f;
            }
            distSq = dx * dx + dy * dy + dz * dz;
            if (light->square || distSq < radiusSq) {
                count++;
                if (!link)
                    continue; /* note: cell stays behind here, so the rest of the row is tested with the heights of
                                 cells further left, and the count can differ from the linking call's */

                node = map_nodes_free;
                if (node == NONE)
                    return count;
                next = map_nodes_pool[node].next;
                if (next != NONE)
                    map_nodes_pool[next].prev = map_nodes_pool[node].prev;
                prev = map_nodes_pool[node].prev;
                if (prev != NONE)
                    map_nodes_pool[prev].next = map_nodes_pool[node].next;
                else
                    map_nodes_free = map_nodes_pool[node].next;

                insertAt = world_hmap.omap[cell];
                if (insertAt != NONE) {
                    insertAt &= ~OMAP_TILE;
                    while (map_nodes_pool[insertAt].kind != MAP_NODE_HMP_LIGHT) {
                        if (map_nodes_pool[insertAt].next == NONE) {
                            map_nodes_pool[insertAt].next = (ushort)node;
                            map_nodes_pool[node].prev = (ushort)insertAt;
                            insertAt = NONE;
                            map_nodes_pool[node].next = (ushort)insertAt;
                            break;
                        }
                        insertAt = map_nodes_pool[insertAt].next;
                    }
                    if (insertAt != NONE) {
                        map_nodes_pool[node].prev = map_nodes_pool[insertAt].prev;
                        if (map_nodes_pool[node].prev != NONE)
                            map_nodes_pool[map_nodes_pool[insertAt].prev].next = (ushort)node;
                        else
                            world_hmap.omap[cell] = (ushort)node;
                        map_nodes_pool[node].next = (ushort)insertAt;
                        map_nodes_pool[insertAt].prev = (ushort)node;
                    }
                } else {
                    map_nodes_pool[node].prev = NONE;
                    map_nodes_pool[node].next = NONE;
                    world_hmap.omap[cell] = (ushort)node;
                }
                map_nodes_pool[node].kind = MAP_NODE_HMP_LIGHT;
                map_nodes_pool[node].cell = (ushort)cell;
                map_nodes_pool[node].obj = light;
            }
            cell++;
        }
    }

    if (!link) {
        light->dir.x *= 2.0f;
        light->dir.y *= 2.0f;
        light->dir.z *= 2.0f;
        light->radius *= 2.0f;
    }
    return count;
}

/* Gives a tile outside the map the colors to draw with: a water tile those of the water, any other the colors of the
   tile it is a copy of (copy_src). Where that one is no water tile and still lacks some of its normals, it first gets
   those its level of detail needs and is lit again. */
void __cdecl tile_light_SetTileColors(tile_cache_tile *draw)
{
    tile_cache_tile *tile;

    if (draw->flags & TILE_WATER) {
        draw->patch.colors = world_water_GetTileColors(draw);
    } else {
        tile = &cached_tiles_pool[draw->copy_src];
        if (!(tile->flags & TILE_WATER) && (tile->flags & TILE_NO_NORMALS) > 0) {
            if (tile->patch.lods[0] <= 2 && (tile->flags & TILE_NO_NORMALS) == TILE_NO_NORMALS)
                tile_light_CalcCornerNormals(tile, &world_hmap);
            if (tile->patch.lods[0] <= 1 && (tile->flags & TILE_NO_NORMALS) == TILE_CORNER_NORMALS)
                tile_light_CalcMidNormals(tile, &world_hmap);
            if (tile->patch.lods[0] == 0)
                tile_light_CalcFineNormals(tile, &world_hmap);
            tile_light_LightTile(tile);
        }
        draw->patch.colors = tile->colors;
    }
}

/* Gives a tile the colors to draw with this frame. A tile outside the map gets them from tile_light_SetTileColors, and
   no dynamic lights. Of the others, one that is no water and lacks normals its level of detail needs gets them and is
   lit first. The colors are the tile's own, a water tile's those of the water, and a shore tile's its own with the
   water's written over some. Where dynamic lights are linked to the tile's cell, the first eight of them
   are added, in one of the frame's buffers of 25 colors; with no buffer left the tile draws with its own colors,
   without these lights. */
void __cdecl tile_light_UpdateTileColors(tile_cache_tile *tile)
{
    hal_rgba *base;
    hal_rgba *colors;
    uint node;
    DLIGHT_VARS *lights[10];
    int lightCount;
    sbyte *heights;
    float x, z;
    float heightScale;
    D3DVECTOR *normals;

    if (tile->flags & TILE_OUTSIDE) {
        tile_light_SetTileColors(tile);
        return;
    }

    if (!(tile->flags & TILE_WATER) && tile->patch.lods[0] < (tile->flags & TILE_NO_NORMALS)) {
        if (tile->patch.lods[0] <= 2 && (tile->flags & TILE_NO_NORMALS) == TILE_NO_NORMALS)
            tile_light_CalcCornerNormals(tile, &world_hmap);
        if (tile->patch.lods[0] <= 1 && (tile->flags & TILE_NO_NORMALS) == TILE_CORNER_NORMALS)
            tile_light_CalcMidNormals(tile, &world_hmap);
        if (tile->patch.lods[0] == 0)
            tile_light_CalcFineNormals(tile, &world_hmap);
        tile_light_LightTile(tile);
        tile->colors[0].a = 1;
    }

    base = tile->colors;
    if (tile->flags & (TILE_WATER | TILE_SHORE))
        base = world_water_GetTileColors(tile);

    /* the lights' nodes follow the tile's own */
    node = map_nodes_pool[tile->node].next;
    if (node == NONE || map_nodes_pool[node].kind != MAP_NODE_DLIGHT) {
        tile->patch.colors = base;
        return;
    }
    if (tile_dcol_left <= 0) {
        tile->patch.colors = tile->colors; /* note: not base, so a water tile loses the water's colors here */
        return;
    }
    tile_dcol_left--;
    colors = &tile_dcol_pool[tile_dcol_left * 25];
    tile->patch.colors = colors;

    lightCount = 0;
    do {
        lights[lightCount] = map_nodes_pool[node].obj;
        lightCount++;
        node = map_nodes_pool[node].next;
    } while (node != NONE && map_nodes_pool[node].kind == MAP_NODE_DLIGHT && lightCount < 8);
    lights[lightCount] = NULL;

    heights = tile->patch.heights;
    x = (float)tile->x;
    z = (float)tile->z;
    heightScale = world_hmap.height_scale / 256.0f / 2.0f;

    /* the corners */
    normals = &cnorm_pool[tile->cnorm[0]];
    tile_light_AddVertexLights(&colors[0], &normals[0], lights, &base[0], x + 0.0f, heights[0] * heightScale, z + 0.0f);
    tile_light_AddVertexLights(&colors[4], &normals[1], lights, &base[4], x + 1.0f, heights[4] * heightScale, z + 0.0f);
    tile_light_AddVertexLights(&colors[20], &normals[2], lights, &base[20], x + 0.0f, heights[20] * heightScale, z + 1.0f);
    tile_light_AddVertexLights(&colors[24], &normals[3], lights, &base[24], x + 1.0f, heights[24] * heightScale, z + 1.0f);
    if (tile->patch.lods[0] >= 2)
        return;

    /* the rest of the 3x3 grid */
    normals = &cnorm_pool[tile->cnorm[1]];
    tile_light_AddVertexLights(&colors[2], &normals[0], lights, &base[2], x + 0.5f, heights[2] * heightScale, z + 0.0f);
    tile_light_AddVertexLights(&colors[10], &normals[1], lights, &base[10], x + 0.0f, heights[10] * heightScale, z + 0.5f);
    tile_light_AddVertexLights(&colors[12], &normals[2], lights, &base[12], x + 0.5f, heights[12] * heightScale, z + 0.5f);
    tile_light_AddVertexLights(&colors[14], &normals[3], lights, &base[14], x + 1.0f, heights[14] * heightScale, z + 0.5f);
    tile_light_AddVertexLights(&colors[22], &normals[4], lights, &base[22], x + 0.5f, heights[22] * heightScale, z + 1.0f);
    if (tile->patch.lods[0] != 0)
        return;

    /* the rest of the 5x5 grid: its second row, its fourth, and what is left of the others */
    normals = &cnorm_pool[tile->cnorm[2]];
    tile_light_AddVertexLights(&colors[5], &normals[0], lights, &base[5], x + 0.0f, heights[5] * heightScale, z + 0.25f);
    tile_light_AddVertexLights(&colors[6], &normals[1], lights, &base[6], x + 0.25f, heights[6] * heightScale, z + 0.25f);
    tile_light_AddVertexLights(&colors[7], &normals[2], lights, &base[7], x + 0.5f, heights[7] * heightScale, z + 0.25f);
    tile_light_AddVertexLights(&colors[8], &normals[3], lights, &base[8], x + 0.75f, heights[8] * heightScale, z + 0.25f);
    tile_light_AddVertexLights(&colors[9], &normals[4], lights, &base[9], x + 1.0f, heights[9] * heightScale, z + 0.25f);
    normals = &cnorm_pool[tile->cnorm[3]];
    tile_light_AddVertexLights(&colors[15], &normals[0], lights, &base[15], x + 0.0f, heights[15] * heightScale, z + 0.75f);
    tile_light_AddVertexLights(&colors[16], &normals[1], lights, &base[16], x + 0.25f, heights[16] * heightScale, z + 0.75f);
    tile_light_AddVertexLights(&colors[17], &normals[2], lights, &base[17], x + 0.5f, heights[17] * heightScale, z + 0.75f);
    tile_light_AddVertexLights(&colors[18], &normals[3], lights, &base[18], x + 0.75f, heights[18] * heightScale, z + 0.75f);
    tile_light_AddVertexLights(&colors[19], &normals[4], lights, &base[19], x + 1.0f, heights[19] * heightScale, z + 0.75f);
    normals = &cnorm_pool[tile->cnorm[4]];
    tile_light_AddVertexLights(&colors[1], &normals[0], lights, &base[1], x + 0.25f, heights[1] * heightScale, z + 0.0f);
    tile_light_AddVertexLights(&colors[3], &normals[1], lights, &base[3], x + 0.75f, heights[3] * heightScale, z + 0.0f);
    tile_light_AddVertexLights(&colors[11], &normals[2], lights, &base[11], x + 0.25f, heights[11] * heightScale, z + 0.5f);
    tile_light_AddVertexLights(&colors[13], &normals[3], lights, &base[13], x + 0.75f, heights[13] * heightScale, z + 0.5f);
    tile_light_AddVertexLights(&colors[21], &normals[4], lights, &base[21], x + 0.25f, heights[21] * heightScale, z + 1.0f);
    /* the 25th normal is the fifth of the corners' block */
    normals = &cnorm_pool[tile->cnorm[0]];
    tile_light_AddVertexLights(&colors[23], &normals[4], lights, &base[23], x + 0.75f, heights[23] * heightScale, z + 1.0f);
}

/* Writes to color the r, g and b of base plus what each light of the NULL-terminated list adds to the vertex: as
   tile_light_LightVertex adds them, but without square lights. x, y and z are in cells of the height map. */
void __cdecl tile_light_AddVertexLights(hal_rgba *color, D3DVECTOR *normal, DLIGHT_VARS **lights, hal_rgba *base, float x, float y, float z)
{
    DLIGHT_VARS *light;
    float c0, c1, c2;
    float dot;
    float d;
    float distSq;
    float radius;
    float scale;

    c0 = (float)base->r;
    c1 = (float)base->g;
    c2 = (float)base->b;

    while ((light = *lights++) != NULL) {
        d = x - light->Pos[0];
        dot = normal->field_0x0.x * d;
        distSq = d * d;
        d = y - light->Pos[1];
        dot = normal->field_0x4.y * d + dot;
        distSq = d * d + distSq;
        d = z - light->Pos[2];
        dot = normal->field_0x8.z * d + dot;
        distSq = d * d + distSq;
        if (dot > 0.01f) {
            radius = light->Radius;
            if (radius * radius > distSq) {
                if (distSq < 0.0001f) {
                    c0 += light->Color[0];
                    c1 += light->Color[1];
                    c2 += light->Color[2];
                } else {
                    scale = (float)((1.0 / sqrt(distSq) - 1.0f / radius) * dot);
                    c0 = light->Color[0] * scale + c0;
                    c1 = light->Color[1] * scale + c1;
                    c2 = light->Color[2] * scale + c2;
                }
            }
        }
    }

    color->r = (uchar)(int)CLAMP_COLOR(c0);
    color->g = (uchar)(int)CLAMP_COLOR(c1);
    color->b = (uchar)(int)CLAMP_COLOR(c2);
}

/* The handler of a dynamic light's object; returns 1.
   MSG_NEW: data is a DLIGHT_MSG, whose position, radius and color the light takes (the flags for these are set in
   it), or NULL.
   MSG_DLIGHT_SET: data is a DLIGHT_MSG, or NULL for nothing; its flags choose what the light takes from it.
   MSG_UPDATE: data points to the seconds since the last one. The color goes on through its ramp, over and over or once,
   the object being deleted at its end; a light that got a position is linked into the object map again.
   MSG_DELETE: takes the light out of the object map. */
int __cdecl tile_light_DLightHandler(message_obj *obj, ushort msg, void *data)
{
    DLIGHT_VARS *dlight;
    DLIGHT_MSG *set;
    float *dt;
    int i;
    uint node;
    uint prev, next;

    dlight = obj->data;
    switch (msg) {
    case MSG_NEW:
        if ((obj->flags & OBJ_UMEM_SMALL) && !(sizeof(DLIGHT_VARS) <= OBJ_UMEM_SMALL_SIZE))
            _assert("sizeof(DLIGHT_VARS) <= OBJ_UMEM_SMALL_SIZE", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\tile_light.c", 1207);
        message_JoinGroup(group_ids[GROUP_DLIGHTS], obj);
        dlight->Flags = 0;
        dlight->Nodes[0] = NONE;
        dlight->Type = 1;
        dlight->Square = 0;
        set = data;
        if (set != NULL) {
            set->Flags |= DLIGHT_SET_POS | DLIGHT_SET_COLOR;
            tile_light_DLightHandler(obj, MSG_DLIGHT_SET, set);
        } else {
            dlight->Flags = 0x10000;
        }
        break;

    case MSG_DLIGHT_SET:
        set = data;
        if (set != NULL) {
            if (set->Flags & DLIGHT_SET_POS) {
                dlight->Pos[0] = (set->Pos[0] - world_hmap.origin_x) / 2.0f;
                dlight->Pos[1] = (set->Pos[1] - world_hmap.origin_y) / 2.0f;
                dlight->Pos[2] = (set->Pos[2] - world_hmap.origin_z) / 2.0f;
                dlight->Radius = set->Radius / 2.0f;
                dlight->Flags |= DLIGHT_MOVED;
            }
            if (set->Flags & DLIGHT_SET_COLOR) {
                if (set->Flags & DLIGHT_RAMP) {
                    dlight->Ramp = set->Color.ramp;
                    dlight->RampStart = set->RampStart;
                    dlight->RampEnd = set->RampEnd;
                    dlight->RampRate = set->RampRate;
                    dlight->RampPos = (float)dlight->RampStart;
                    dlight->Color[0] = (float)dlight->Ramp[dlight->RampStart].r;
                    dlight->Color[1] = (float)dlight->Ramp[dlight->RampStart].g;
                    dlight->Color[2] = (float)dlight->Ramp[dlight->RampStart].b;
                    dlight->Flags |= set->Flags & (DLIGHT_RAMP | DLIGHT_RAMP_ONCE);
                } else {
                    /* note: a ramp the light has stays on, and the next update writes its color over this one */
                    dlight->Color[0] = (float)set->Color.rgba.r;
                    dlight->Color[1] = (float)set->Color.rgba.g;
                    dlight->Color[2] = (float)set->Color.rgba.b;
                }
            }
        }
        break;

    case MSG_DELETE:
        for (i = 0; i < DLIGHT_MAX_NODES; i++) {
            node = dlight->Nodes[i];
            if (node == NONE)
                break;
            prev = map_nodes_pool[node].prev;
            next = map_nodes_pool[node].next;
            if (next != NONE)
                map_nodes_pool[next].prev = (ushort)prev;
            if (prev != NONE)
                map_nodes_pool[prev].next = (ushort)next;
            else
                world_hmap.omap[map_nodes_pool[node].cell] = (ushort)next;
            map_nodes_pool[node].next = map_nodes_free;
            next = map_nodes_free;
            if (next != NONE)
                map_nodes_pool[next].prev = (ushort)node;
            map_nodes_free = (ushort)node;
        }
        /* note: no test for an empty free list, whose NONE indexes far past the pool */
        map_nodes_pool[map_nodes_free].prev = NONE;
        break;

    case MSG_UPDATE:
        dt = data;
        if (dlight->Flags & DLIGHT_RAMP) {
            dlight->RampPos = *dt * dlight->RampRate + dlight->RampPos;
            i = (int)dlight->RampPos;
            if (i >= dlight->RampEnd) {
                if (dlight->Flags & DLIGHT_RAMP_ONCE) {
                    message_DeleteObject(obj->id);
                    return 1;
                }
                dlight->RampPos = dlight->RampPos - (float)i + (float)dlight->RampStart;
                i = (int)dlight->RampPos;
            }
            dlight->Color[0] = (float)dlight->Ramp[i].r;
            dlight->Color[1] = (float)dlight->Ramp[i].g;
            dlight->Color[2] = (float)dlight->Ramp[i].b;
        }
        if (dlight->Flags & DLIGHT_MOVED) {
            dlight->Flags &= ~DLIGHT_MOVED;
            for (i = 0; i < DLIGHT_MAX_NODES; i++) {
                node = dlight->Nodes[i];
                if (node == NONE)
                    break;
                prev = map_nodes_pool[node].prev;
                next = map_nodes_pool[node].next;
                if (next != NONE)
                    map_nodes_pool[next].prev = (ushort)prev;
                if (prev != NONE)
                    map_nodes_pool[prev].next = (ushort)next;
                else
                    world_hmap.omap[map_nodes_pool[node].cell] = (ushort)next;
                map_nodes_pool[node].next = map_nodes_free;
                next = map_nodes_free;
                if (next != NONE)
                    map_nodes_pool[next].prev = (ushort)node;
                map_nodes_free = (ushort)node;
            }
            /* note: no test for an empty free list here either */
            map_nodes_pool[map_nodes_free].prev = NONE;
            tile_light_LinkLight(dlight, dlight->Nodes);
        }
        break;
    }
    return 1;
}

/* Puts a node of a dynamic light into the object map's list of each cell of the height map the light reaches, behind
   the cached tile's node and before all others, and writes the nodes' indexes to nodes. NONE ends them, but for a light
   that takes all DLIGHT_MAX_NODES: it is linked no further. An empty free list ends the linking too. */
void __cdecl tile_light_LinkLight(DLIGHT_VARS *dlight, ushort *nodes)
{
    float cx, cy, cz;
    float radius, radiusSq;
    float heightScale;
    int row, rowMax;
    int col, colMin, colMax;
    int cell;
    ushort *grid;
    ushort *omap;
    int cols;
    int rowSkip;
    int nodesLeft;
    float dzSq;
    float d;
    float distSq;
    world_map_node *node;
    uint insertAt;

    cx = dlight->Pos[0];
    cy = dlight->Pos[1];
    cz = dlight->Pos[2];
    radius = dlight->Radius;
    heightScale = world_hmap.height_scale / 256.0f / 2.0f;

    row = (int)(cz - radius);
    if (row < 0)
        row = 0;
    rowMax = (int)(cz + radius);
    if (rowMax >= world_hmap.height)
        rowMax = world_hmap.height - 1;
    colMax = (int)(cx + radius);
    if (colMax >= world_hmap.width)
        colMax = world_hmap.width - 1;
    colMin = (int)(cx - radius);
    if (colMin < 0)
        colMin = 0;

    cell = colMin + row * world_hmap.width;
    grid = &world_hmap.grid[colMin + row * world_hmap.width];
    omap = &world_hmap.omap[colMin + row * world_hmap.width];
    cols = colMax - colMin;
    cx -= (float)colMin;
    rowSkip = world_hmap.width - cols - 1;
    radiusSq = radius * radius;
    nodesLeft = DLIGHT_MAX_NODES;

    for (; row <= rowMax; row++) {
        /* note: in the light's own row this is the distance to the nearer border, not 0, and so below in its column: a
           light of a radius under 0.7 cells, as those of shots are, misses its own cell when it is in the middle */
        d = cz - (float)row;
        if (d > 0.5f)
            d -= 1.0f;
        dzSq = d * d;
        for (col = 0; col <= cols; col++) {
            d = cx - (float)col;
            if (d > 0.5f)
                d -= 1.0f;
            distSq = d * d + dzSq;
            if (distSq < radiusSq) {
                d = (float)world_hmap.tiles[*grid & GRID_TILE_MASK].min_height * heightScale - cy;
                if (d < 0.0f) {
                    d = cy - (float)world_hmap.tiles[*grid & GRID_TILE_MASK].max_height * heightScale;
                    if (d < 0.0f)
                        d = 0.0f;
                }
                if (d * d + distSq < radiusSq) {
                    if (map_nodes_free == NONE) {
                        *nodes++ = NONE;
                        return;
                    }
                    node = &map_nodes_pool[map_nodes_free];
                    *nodes++ = map_nodes_free;

                    insertAt = *omap;
                    if (insertAt != NONE) {
                        insertAt &= ~OMAP_TILE;
                        while (map_nodes_pool[insertAt].kind == MAP_NODE_TILE) {
                            if (map_nodes_pool[insertAt].next == NONE) {
                                map_nodes_pool[insertAt].next = map_nodes_free;
                                map_nodes_free = node->next;
                                node->prev = (ushort)insertAt;
                                insertAt = NONE;
                                node->next = (ushort)insertAt;
                                break;
                            }
                            insertAt = map_nodes_pool[insertAt].next;
                        }
                        if (insertAt != NONE) {
                            node->prev = map_nodes_pool[insertAt].prev;
                            if (node->prev != NONE)
                                map_nodes_pool[map_nodes_pool[insertAt].prev].next = map_nodes_free;
                            else
                                *omap = map_nodes_free;
                            map_nodes_pool[insertAt].prev = map_nodes_free;
                            map_nodes_free = node->next;
                            node->next = (ushort)insertAt;
                        }
                    } else {
                        *omap = map_nodes_free;
                        map_nodes_free = node->next;
                        node->prev = NONE;
                        node->next = NONE;
                    }
                    node->kind = MAP_NODE_DLIGHT;
                    node->cell = (ushort)cell;
                    node->obj = dlight;

                    nodesLeft--;
                    if (nodesLeft == 0) {
                        if (map_nodes_free != NONE)
                            map_nodes_pool[map_nodes_free].prev = NONE;
                        return;
                    }
                }
            }
            grid++;
            omap++;
            cell++;
        }
        grid += rowSkip;
        omap += rowSkip;
        cell += rowSkip;
    }

    *nodes++ = NONE;
    if (map_nodes_free != NONE)
        map_nodes_pool[map_nodes_free].prev = NONE;
}
