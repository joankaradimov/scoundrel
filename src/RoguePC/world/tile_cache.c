#include "rs3d_decls.h"

/* tile_cache.c: the pool of terrain tiles prepared for drawing, each with its vertex colors, its normals and
   its place in the object map. A tile that two frames in a row have not used goes to the end of the reuse
   list, from whose front tiles are taken for new cells. A cell outside the height map gets a copy of the
   nearest edge cell's tile. The pool is allocated as a level or a cut scene loads its world, but not for
   level 10, which draws no terrain. */

/* No tile, no map node, no texture: the end of every list of indices. */
#define NONE 0xffff

/* The first tiles of the pool are the heads of its lists: the tiles used in this frame, in the last and
   in the one before, then the first and the last of the reuse list. */
#define LIST_USED 0
#define LIST_OLDEST 2
#define LIST_REUSE 3
#define LIST_REUSE_END 4
#define NUM_LISTS 5

/* An object-map entry with this bit is the map node of a cached tile. */
#define OMAP_TILE 0x8000

/* A map node's kind says what its obj is: a cached tile, a dynamic light (1), a light of the height map (2) or a
   level record that waits for its object to be created (3); nodes of the last kind are linked on l3d.c's own grid. */
#define MAP_NODE_TILE 0

/* A cell of the height map's grid is its tile's number under three flags: two fix the level of detail the cell is
   drawn at (2 is the coarsest), the third, 0x2000, marks a cell with water. */
#define GRID_TILE_MASK 0x1fff
#define GRID_FIXED_LOD2 0x8000
#define GRID_FIXED_LOD1 0x4000

/* hmp_tile.flags: the whole tile lies under water, or the water's edge crosses it. */
#define HMP_WATER 8
#define HMP_SHORE 0x10

/* world_hmap.tcache: the low bits are the index of another entry, whose material counts. */
#define TCACHE_REDIRECT 0x8000

/* tile_cache_tile.flags. The two low bits say which of its normals a tile lacks: 0 none, 1 all but the 3x3 grid's,
   2 all but the corners', 3 all. */
#define TILE_NO_NORMALS 3
#define TILE_FIXED_LOD2 4
#define TILE_FIXED_LOD1 8
#define TILE_OUTSIDE 0x20
#define TILE_WATER 0x40
#define TILE_SHORE 0x80

/* The nearest cell of a map side with size cells. */
#define CLAMP_CELL(value, size) ((value) < 0 ? 0 : ((value) >= (size) ? (size) - 1 : (value)))

/* Allocates the tile cache (count tiles, the list heads among them), the normals of the tiles' points, in
   blocks of five with a stack of the free blocks, and the two buffers of dynamically lit vertex colours. */
void __cdecl tile_cache_Init(int count)
{
    tile_cache_tile *tile;
    int i;
    int j;

    cached_tiles_pool = gsys_malloc(count * sizeof(tile_cache_tile), 0);
    if (cached_tiles_pool == NULL) {
        _assert("cached_tiles_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\tile_cache.c", 82);
    }
    cached_tiles_num = count;
    for (i = 0; i < count; i++) {
        cached_tiles_pool[i].index = (ushort)i;
    }

    for (i = NUM_LISTS; i < count; i++) {
        tile = &cached_tiles_pool[i];
        tile->prev = (ushort)(i - 1);
        tile->next = (ushort)(i + 1);
        tile->node = NONE;
        tile->copy_prev = NONE;
        tile->copy_next = NONE;
        tile->copy_src = NONE;
        tile->patch.colors = tile->colors;
        tile->patch.color_shift = 0;
        tile->patch.flags = 0;
        tile->patch.size = 5;
        tile->patch.step = 0x80;
        for (j = 0; j < 25; j++) {
            tile->colors[j].a = 0xff;
        }
        tile->cnorm[0] = tile->cnorm[1] = tile->cnorm[2] = tile->cnorm[3] = tile->cnorm[4] = 0;
    }
    cached_tiles_pool[NUM_LISTS].prev = LIST_REUSE;
    cached_tiles_pool[count - 1].next = LIST_REUSE_END;

    for (i = 0; i < LIST_REUSE; i++) {
        tile = &cached_tiles_pool[i];
        tile->next = NONE;
        tile->prev = NONE;
        tile->copy_prev = NONE;
        tile->copy_next = NONE;
        tile->copy_src = NONE;
    }
    tile = &cached_tiles_pool[LIST_REUSE];
    tile->next = NUM_LISTS;
    tile->prev = NONE;
    tile->copy_prev = NONE;
    tile->copy_next = NONE;
    tile->copy_src = NONE;
    tile = &cached_tiles_pool[LIST_REUSE_END];
    tile->prev = (ushort)(count - 1);
    tile->next = NONE;
    tile->copy_prev = NONE;
    tile->copy_next = NONE;
    tile->copy_src = NONE;

    /* the normals come in blocks of five; normal 0 is no block's */
    cnorm_free_size = count * 2;
    cnorm_pool = gsys_malloc((cnorm_free_size * 5 + 1) * sizeof(D3DVECTOR), 0);
    if (cnorm_pool == NULL) {
        _assert("cnorm_pool != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\tile_cache.c", 142);
    }
    cnorm_free = gsys_malloc(cnorm_free_size * sizeof(ushort), 0);
    if (cnorm_free == NULL) {
        _assert("cnorm_free != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\tile_cache.c", 144);
    }
    for (i = 0; i < cnorm_free_size; i++) {
        cnorm_free[i] = (ushort)(i * 5 + 1);
    }
    cnorm_free_count = (ushort)cnorm_free_size;

    tile_dcol_num = count / 10;
    tile_dcol_bufs[0] = gsys_malloc(tile_dcol_num * sizeof(hal_rgba) * 25 * 2, 0);
    if (tile_dcol_bufs[0] == NULL) {
        _assert("tile_dcol_bufs[0] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\tile_cache.c", 153);
    }
    tile_dcol_bufs[1] = tile_dcol_bufs[0] + tile_dcol_num * 25;
}

/* Frees the tile cache's buffers. */
void __cdecl tile_cache_Exit(void)
{
    gsys_free(cached_tiles_pool);
    gsys_free(cnorm_pool);
    gsys_free(cnorm_free);
    gsys_free(tile_dcol_bufs[0]);
}

/* Does nothing; called with 0x1000 when a level is set up and with 24000 when a cutscene is loaded, but not for
   number 10 of either. */
void __cdecl FUN_004cf997(int unused)
{
    (void)unused;
}

/* Does nothing; called when a cutscene begins or ends. */
void __cdecl FUN_004cf99c(void)
{
}

/* Does nothing; called right before tile_cache_Exit when a level is unloaded. */
void __cdecl FUN_004cf9a1(void)
{
}

/* Returns the cache tile of height-map cell (x, z), or of a cell outside the map. With use_cached a tile
   already in the object map is returned as it is. Otherwise the first tile of the reuse list that no
   outside copy hangs on is taken out of the map and given to the cell; it stays on the reuse list until
   tile_cache_TouchTile moves it to the tiles in use, so it has to be touched before another is asked for.
   Returns NULL when no tile or no map node is free. */
tile_cache_tile * __cdecl tile_cache_GetTile(int x, int z, int use_cached)
{
    tile_cache_tile *tile;
    hmp_tile *hmp;
    int cell;
    ushort n;

    if (x < 0 || x >= world_hmap.width || z < 0 || z >= world_hmap.height) {
        return tile_cache_GetOutsideTile(x, z);
    }

    cell = x + z * world_hmap.width;
    n = world_hmap.omap[cell];
    if (n != NONE && (n & OMAP_TILE) != 0 && use_cached != 0) {
        return map_nodes_pool[n & ~OMAP_TILE].obj;
    }
    /* note: never true, the mask leaves 13 bits: a cell of 0xffff gives 0x1fff */
    if ((world_hmap.grid[cell] & GRID_TILE_MASK) == 0xffff) {
        return NULL;
    }

    tile = &cached_tiles_pool[cached_tiles_pool[LIST_REUSE].next];
    while (tile->copy_next != NONE && tile->copy_src == NONE) {
        tile = &cached_tiles_pool[tile->next];
    }
    if (tile->index == LIST_REUSE_END || map_nodes_free == NONE) {
        return NULL;
    }

    if (tile->node != NONE) {
        if ((tile->flags & TILE_OUTSIDE) != 0) {
            /* a copy leaves its edge tile's chain; the map node is the edge tile's */
            n = tile->copy_prev;
            if (n != NONE) {
                cached_tiles_pool[n].copy_next = tile->copy_next;
            }
            n = tile->copy_next;
            if (n != NONE) {
                cached_tiles_pool[n].copy_prev = tile->copy_prev;
            }
            for (n = 0; n < 5; n++) {
                tile->cnorm[n] = 0;
            }
            n = 0;
        } else {
            /* unlink the map node from its cell and give it back */
            n = tile->node;
            if (map_nodes_pool[n].prev != NONE) {
                map_nodes_pool[map_nodes_pool[n].prev].next = map_nodes_pool[n].next;
            } else {
                world_hmap.omap[tile->x + tile->z * world_hmap.width] = map_nodes_pool[n].next;
            }
            if (map_nodes_pool[n].next != NONE) {
                map_nodes_pool[map_nodes_pool[n].next].prev = map_nodes_pool[n].prev;
            }
            map_nodes_pool[map_nodes_free].prev = n;
            map_nodes_pool[n].next = map_nodes_free;
            map_nodes_free = n;

            if ((tile->flags & TILE_WATER) == 0) {
                /* note: reads cnorm[5], which is flags, before it tests the index */
                for (n = 0; tile->cnorm[n] != 0 && n < 5; n++) {
                    cnorm_free[cnorm_free_count] = tile->cnorm[n];
                    cnorm_free_count++;
                    tile->cnorm[n] = 0;
                }
            } else {
                /* a water tile's normals are those of water_tiles */
                for (n = 0; n < 5; n++) {
                    tile->cnorm[n] = 0;
                }
            }
        }
        tile->node = NONE;
    }

    tile->x = (short)x;
    tile->z = (short)z;
    hmp = &world_hmap.tiles[world_hmap.grid[cell] & GRID_TILE_MASK];
    tile->mid_height = ((float)hmp->min_height + (float)(hmp->max_height - hmp->min_height) / 2.0f)
                       * world_hmap.height_scale / 256.0f / 2.0f;
    tile->flags = TILE_NO_NORMALS;
    return tile;
}

/* Returns the cache tile of a cell (x, z) outside the height map: a copy of the nearest edge cell's tile.
   An edge cell with no cached tile gets one first. Then the edge tile's copy chain is searched for this
   cell, and a cell without a copy takes a new tile, linked in at the head of the chain. Returns NULL
   when tile_cache_GetTile has no tile for the edge cell or for the copy. */
tile_cache_tile * __cdecl tile_cache_GetOutsideTile(int x, int z)
{
    tile_cache_tile *tile;
    tile_cache_tile *edge;
    int edge_x;
    int edge_z;
    int cell;
    ushort entry;
    ushort copy;

    if (x < 0) {
        edge_x = 0;
        edge_z = CLAMP_CELL(z, world_hmap.height);
    } else if (x >= world_hmap.width) {
        edge_x = world_hmap.width - 1;
        edge_z = CLAMP_CELL(z, world_hmap.height);
    } else if (z < 0) {
        edge_x = CLAMP_CELL(x, world_hmap.width);
        edge_z = 0;
    } else {
        edge_x = CLAMP_CELL(x, world_hmap.width);
        edge_z = world_hmap.height - 1;
    }

    cell = edge_x + edge_z * world_hmap.width;
    entry = world_hmap.omap[cell];
    if (entry != NONE && (entry & OMAP_TILE) != 0) {
        tile = map_nodes_pool[entry & ~OMAP_TILE].obj;
        edge = tile;
        for (copy = tile->copy_next; copy != NONE; copy = tile->copy_next) {
            tile = &cached_tiles_pool[copy];
            if (tile->x == x && tile->z == z) {
                break;
            }
        }
        if (copy == NONE) {
            tile_cache_TouchTile(edge, 1.0f);
            tile = tile_cache_GetTile(edge_x, edge_z, 0);
            if (tile == NULL) {
                return NULL;
            }
            tile->x = (short)x;
            tile->z = (short)z;
            tile->flags |= TILE_OUTSIDE;
            tile->copy_next = edge->copy_next;
            if (tile->copy_next != NONE) {
                cached_tiles_pool[edge->copy_next].copy_prev = tile->index;
            }
            tile->copy_src = edge->index;
            tile->copy_prev = tile->copy_src;
            edge->copy_next = tile->index;
        }
        return tile;
    }

    edge = tile_cache_GetTile(edge_x, edge_z, 1);
    if (edge == NULL) {
        return NULL;
    }
    tile_cache_TouchTile(edge, 1.0f);
    return tile_cache_GetOutsideTile(x, z);
}

/* Marks a cache tile used in this frame: moves it to the front of the first list and, when it is not in
   the map yet, links a map node for it at the head of its cell's objects and takes over the cell's
   terrain data; an outside copy shares its edge tile's node and touches that tile too. Then looks up
   the tile's material. With a priority below 0.5 it does nothing, below 0.8 nothing for the first tile of
   the reuse list; every caller passes 1.0. */
void __cdecl tile_cache_TouchTile(tile_cache_tile *tile, float priority)
{
    tile_cache_tile *src;
    hmp_tile *hmp;
    int cell;
    ushort n;
    ushort link;

    if (priority < 0.8f && (tile->prev == LIST_REUSE || priority < 0.5f)) {
        return;
    }

    if (tile->node != NONE) {
        if (tile->next != NONE) {
            cached_tiles_pool[tile->next].prev = tile->prev;
        }
        cached_tiles_pool[tile->prev].next = tile->next;
        tile->next = cached_tiles_pool[LIST_USED].next;
        if (tile->next != NONE) {
            cached_tiles_pool[tile->next].prev = tile->index;
        }
        tile->prev = LIST_USED;
        cached_tiles_pool[LIST_USED].next = tile->index;
        if ((tile->flags & TILE_OUTSIDE) != 0) {
            tile_cache_TouchTile(&cached_tiles_pool[tile->copy_src], 1.0f);
        }
    } else {
        cell = tile->x + tile->z * world_hmap.width;
        n = map_nodes_free;

        /* a tile without a node is on the reuse list, which ends in a sentinel: next is a tile */
        cached_tiles_pool[tile->next].prev = tile->prev;
        cached_tiles_pool[tile->prev].next = tile->next;
        tile->next = cached_tiles_pool[LIST_USED].next;
        if (tile->next != NONE) {
            cached_tiles_pool[tile->next].prev = tile->index;
        }
        tile->prev = LIST_USED;
        cached_tiles_pool[LIST_USED].next = tile->index;

        if ((tile->flags & TILE_OUTSIDE) != 0) {
            src = &cached_tiles_pool[tile->copy_src];
            cell = src->x + src->z * world_hmap.width;
            tile->node = src->node;
            tile_cache_TouchTile(src, 1.0f);
        } else {
            tile->copy_src = NONE;
            tile->copy_next = NONE;
            tile->copy_prev = NONE;

            /* take the node off the free list */
            link = map_nodes_pool[n].next;
            if (link != NONE) {
                map_nodes_pool[link].prev = map_nodes_pool[n].prev;
            }
            link = map_nodes_pool[n].prev;
            if (link != NONE) {
                map_nodes_pool[link].next = map_nodes_pool[n].next;
            } else {
                map_nodes_free = map_nodes_pool[n].next;
            }

            /* and put it at the head of the cell's */
            map_nodes_pool[n].next = world_hmap.omap[cell];
            if (map_nodes_pool[n].next != NONE) {
                map_nodes_pool[world_hmap.omap[cell]].prev = n;
            }
            map_nodes_pool[n].prev = NONE;
            map_nodes_pool[n].kind = MAP_NODE_TILE;
            map_nodes_pool[n].cell = (ushort)cell;
            world_hmap.omap[cell] = n | OMAP_TILE;
            map_nodes_pool[n].obj = tile;
            tile->node = n;
        }

        hmp = &world_hmap.tiles[world_hmap.grid[cell] & GRID_TILE_MASK];
        if ((world_hmap.grid[cell] & GRID_FIXED_LOD2) != 0) {
            tile->flags |= TILE_FIXED_LOD2;
        }
        if ((world_hmap.grid[cell] & GRID_FIXED_LOD1) != 0) {
            tile->flags |= TILE_FIXED_LOD1;
        }
        if ((hmp->flags & HMP_WATER) != 0) {
            tile->flags |= TILE_WATER;
        }
        if ((hmp->flags & HMP_SHORE) != 0) {
            tile->flags |= TILE_SHORE;
        }
        tile->patch.lods[0] = tile->patch.lods[1] = tile->patch.lods[2] = tile->patch.lods[3] =
            tile->patch.lods[4] = 0;
        tile->patch.blends[0] = tile->patch.blends[1] = tile->patch.blends[2] = tile->patch.blends[3] =
            tile->patch.blends[4] = 0;
        tile->patch.heights = hmp->heights;
        tile->colors[0].a = 1;
        tile->patch.mat_id = 0;
        tile->tcache_index = hmp->tcache_index;
    }

    /* tcache holds two words a texture, the texture or a reference to another entry, and the material */
    if (tile->tcache_index != NONE) {
        n = (ushort)(tile->tcache_index << 1);
        if ((world_hmap.tcache[n] & TCACHE_REDIRECT) != 0) {
            n = (ushort)((world_hmap.tcache[n] & ~TCACHE_REDIRECT) << 1);
        }
        tile->patch.mat_id = world_hmap.tcache[n | 1];
    }
}

/* Ages the tile cache by one frame: the tiles of the oldest list go to the end of the reuse list, the
   two newer lists move one on, and the list of this frame's tiles is left empty. */
void __cdecl tile_cache_AgeTiles(void)
{
    int list;
    ushort index;

    index = cached_tiles_pool[LIST_OLDEST].next;
    if (index != NONE) {
        cached_tiles_pool[index].prev = cached_tiles_pool[LIST_REUSE_END].prev;
        cached_tiles_pool[cached_tiles_pool[LIST_REUSE_END].prev].next = index;
        while (cached_tiles_pool[index].next != NONE) {
            index = cached_tiles_pool[index].next;
        }
        cached_tiles_pool[index].next = LIST_REUSE_END;
        cached_tiles_pool[LIST_REUSE_END].prev = index;
    }
    for (list = LIST_OLDEST; list > LIST_USED; list--) {
        cached_tiles_pool[list].next = cached_tiles_pool[list - 1].next;
        if (cached_tiles_pool[list].next != NONE) {
            cached_tiles_pool[cached_tiles_pool[list].next].prev = (ushort)list;
        }
    }
    cached_tiles_pool[LIST_USED].next = NONE;
}
