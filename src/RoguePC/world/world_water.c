#include "rs3d_decls.h"

/* world_water.c: the level's water, for levels whose record "player_StartPosition" gives a water level. The
   waves are computed once a frame for four tiles only, in two banks used in turn; every tile under water
   shows one of the four, chosen by whether its x and z are odd or even, and a tile at the shore mixes their
   heights and colors with its own ground. The animation of terrain textures is here too, but this build
   leaves it turned off: its table stays empty. */

#ifndef HMP_WATER
#define HMP_WATER 0x8
#endif
#ifndef HMP_SHORE
#define HMP_SHORE 0x10
#endif
#ifndef GRID_TILE_MASK
#define GRID_TILE_MASK 0x1fff
#endif
#ifndef GRID_WATER
#define GRID_WATER 0x2000 /* the cell's tile is water or shore */
#endif
#ifndef GRID_FIXED_LOD1
#define GRID_FIXED_LOD1 0x4000
#endif
#ifndef GRID_FIXED_LOD2
#define GRID_FIXED_LOD2 0x8000
#endif
#ifndef TILE_WATER
#define TILE_WATER 0x40
#endif
#ifndef TCACHE_REDIRECT
#define TCACHE_REDIRECT 0x8000 /* the low bits are the index of another entry, whose material counts */
#endif
#ifndef NONE
#define NONE 0xffff
#endif
#ifndef TILE_VERTICES
#define TILE_VERTICES 25
#endif
#ifndef NUM_TEX_ANIMS
#define NUM_TEX_ANIMS 16
#endif
#ifndef MAX_FRAME_CHANGES
#define MAX_FRAME_CHANGES 4
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef WAVE_STEP
#define WAVE_STEP (PI / 4.0f)
#endif

/* Sets the level's water up from the record "player_StartPosition"; without that record, or with a
   WaterLevel of 0 in it, it only clears water_enabled. Heights grow downwards: a tile of the height
   map whose heights are all water_level or more lies under water and becomes water, another with one
   of water_level or more becomes shore, and either sets water_enabled. A water tile's min_height
   and max_height become water_level less and plus the wave amplitude, a shore tile's max_height the
   sum. The cells of such tiles are marked with GRID_WATER and lose their fixed detail levels, and the
   two height buffers get room for every shore cell. */
void __cdecl world_water_Init(struct world_hmap *hmap, int tile_count)
{
    l3d_pl_param *start_pos;
    hmp_tile *tile;
    int i;
    int n;

    water_enabled = 0;
    start_pos = l3d_Find("player_StartPosition");
    if (start_pos == NULL || start_pos->WaterLevel == 0) {
        return;
    }
    water_level = 127 - start_pos->WaterLevel;
    water_wave_amplitude = (float)start_pos->WaveAmplitude;
    water_wave_height = water_wave_amplitude * hmap->height_scale / 256.0f;
    water_wave_speed_x = start_pos->WaveSpeedX;
    water_wave_speed_z = start_pos->WaveSpeedZ;

    for (i = 0, tile = hmap->tiles; i < tile_count; i++, tile++) {
        if (tile->min_height >= water_level) {
            tile->flags |= HMP_WATER;
            tile->min_height = (sbyte)(int)(water_level - water_wave_amplitude);
            tile->max_height = (sbyte)(int)(water_level + water_wave_amplitude);
            water_enabled = 1;
        } else if (tile->max_height >= water_level) {
            tile->flags |= HMP_SHORE;
            tile->max_height = (sbyte)(int)(water_level + water_wave_amplitude);
            water_enabled = 1;
        }
    }

    /* n counts the shore cells */
    tile = hmap->tiles;
    n = 0;
    for (i = n; i < hmap->width * hmap->height; i++) {
        if ((tile[hmap->grid[i] & GRID_TILE_MASK].flags & (HMP_WATER | HMP_SHORE)) != 0) {
            hmap->grid[i] |= GRID_WATER;
            hmap->grid[i] &= (ushort)~(GRID_FIXED_LOD1 | GRID_FIXED_LOD2);
            if ((tile[hmap->grid[i] & GRID_TILE_MASK].flags & HMP_SHORE) != 0) {
                n++;
            }
        }
    }
    if (n > 0) {
        hmap_buffer_t[0] = gsys_malloc(n * TILE_VERTICES, 0);
        if (hmap_buffer_t[0] == NULL) {
            _assert("hmap_buffer_t[0] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world_water.c", 159);
        }
        hmap_buffer_t[1] = gsys_malloc(n * TILE_VERTICES, 0);
        if (hmap_buffer_t[1] == NULL) {
            _assert("hmap_buffer_t[1] != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\world\\world_water.c", 161);
        }
    }

    /* a height map of its own for the waves: 4x4 cells that repeat the four water tiles, which
       stand in the middle, so that each has neighbours on all sides */
    gsys_memcpy(&water_hmap, hmap, sizeof(water_hmap));
    water_hmap.grid = water_grid;
    water_hmap.width = water_hmap.height = 4;
    water_hmap.tiles = water_wave_tiles[0];
    water_hmap.omap = NULL;
    for (n = 0; n < 4; n++) {
        water_tiles[n].x = (short)(n % 2 + 1);
        water_tiles[n].z = (short)(n / 2 + 1);
        water_tiles[n].patch.lods[0] = 0;
        water_tiles[n].cnorm[0] = water_tiles[n].cnorm[1] = water_tiles[n].cnorm[2] =
            water_tiles[n].cnorm[3] = water_tiles[n].cnorm[4] = 0;
        water_tiles[n].flags = 0;
        water_tiles[n].node = NONE;
    }
    for (n = 0; n < 4; n++) {
        for (i = 0; i < 4; i++) {
            water_grid[i + n * 4] = (i + 1) % 2 + (n + 1) % 2 * 2;
        }
    }
    water_wave_phase_x = water_wave_phase_z = 0.0f;
    water_bank = 0;
    water_tile_count = 0;
}

/* Advances the waves by dt: switches to the other bank of water_wave_tiles, writes the heights of
   the four water tiles into it, and gives each water tile its heights, normals and vertex colours.
   It also empties the bank's height buffer, which world_water_SetTileHeights fills. Does nothing
   on a level without water. */
void __cdecl world_water_Update(float dt)
{
    sbyte *row_a;
    float phase;
    sbyte *row_b;
    float wave;
    int col;
    int i;

    if (!water_enabled) {
        return;
    }
    water_tile_count = 0;
    water_bank = !water_bank;
    water_wave_phase_x = PI * water_wave_speed_x * dt + water_wave_phase_x;
    water_wave_phase_z = PI * water_wave_speed_z * dt + water_wave_phase_z;

    for (col = 0, phase = water_wave_phase_x; col < 8; col++, phase += WAVE_STEP) {
        water_wave_sin[col] = (float)sin(phase);
    }

    /* one wave spans two tiles, and the edge vertices of a pair are the same: the last column of
       one tile is the first of the other */
    row_a = water_wave_tiles[water_bank][0].heights;
    row_b = water_wave_tiles[water_bank][1].heights;
    for (i = 0, phase = water_wave_phase_z; i < 5; i++, phase += WAVE_STEP) {
        wave = (float)(sin(phase) * water_wave_amplitude);
        row_a[0] = row_b[4] = (sbyte)(int)(water_wave_sin[0] * wave + water_level);
        row_a[1] = (sbyte)(int)(water_wave_sin[1] * wave + water_level);
        row_a[2] = (sbyte)(int)(water_wave_sin[2] * wave + water_level);
        row_a[3] = (sbyte)(int)(water_wave_sin[3] * wave + water_level);
        row_a[4] = row_b[0] = (sbyte)(int)(water_wave_sin[4] * wave + water_level);
        row_b[1] = (sbyte)(int)(water_wave_sin[5] * wave + water_level);
        row_b[2] = (sbyte)(int)(water_wave_sin[6] * wave + water_level);
        row_b[3] = (sbyte)(int)(water_wave_sin[7] * wave + water_level);
        row_a += 5;
        row_b += 5;
    }

    /* the other pair starts with the row the first one ended with */
    row_a = water_wave_tiles[water_bank][2].heights;
    row_b = water_wave_tiles[water_bank][3].heights;
    for (i = 0, phase -= WAVE_STEP; i < 5; i++, phase += WAVE_STEP) {
        wave = (float)(sin(phase) * water_wave_amplitude);
        row_a[0] = row_b[4] = (sbyte)(int)(water_wave_sin[0] * wave + water_level);
        row_a[1] = (sbyte)(int)(water_wave_sin[1] * wave + water_level);
        row_a[2] = (sbyte)(int)(water_wave_sin[2] * wave + water_level);
        row_a[3] = (sbyte)(int)(water_wave_sin[3] * wave + water_level);
        row_a[4] = row_b[0] = (sbyte)(int)(water_wave_sin[4] * wave + water_level);
        row_b[1] = (sbyte)(int)(water_wave_sin[5] * wave + water_level);
        row_b[2] = (sbyte)(int)(water_wave_sin[6] * wave + water_level);
        row_b[3] = (sbyte)(int)(water_wave_sin[7] * wave + water_level);
        row_a += 5;
        row_b += 5;
    }

    water_hmap.tiles = water_wave_tiles[water_bank];
    for (i = 0; i < 4; i++) {
        water_tiles[i].patch.heights = water_wave_tiles[water_bank][i].heights;
        tile_light_CalcCornerNormals(&water_tiles[i], &water_hmap);
        tile_light_CalcMidNormals(&water_tiles[i], &water_hmap);
        tile_light_CalcFineNormals(&water_tiles[i], &water_hmap);
        tile_light_LightTile(&water_tiles[i]);
        water_tiles[i].colors[0].a = 1;
    }
}

/* Points a tile at the 25 heights to draw it with. A water tile takes the heights of the water tile
   its x and z parity picks, and that tile's five normal slots. Any other tile gets the next row of
   the bank's height buffer, with the height map's own height where that is less than water_level and
   the wave's elsewhere. The buffer has a row for each shore cell, and nothing here checks its end. */
void __cdecl world_water_SetTileHeights(tile_cache_tile *tile)
{
    int wave_tile;
    sbyte *wave_heights;
    sbyte *own_heights;
    int i;
    sbyte *heights;

    if ((tile->flags & TILE_WATER) != 0) {
        wave_tile = (tile->x & 1) + (tile->z & 1) * 2;
        tile->patch.heights = water_wave_tiles[water_bank][wave_tile].heights;
        tile->cnorm[0] = water_tiles[wave_tile].cnorm[0];
        tile->cnorm[1] = water_tiles[wave_tile].cnorm[1];
        tile->cnorm[2] = water_tiles[wave_tile].cnorm[2];
        tile->cnorm[3] = water_tiles[wave_tile].cnorm[3];
        tile->cnorm[4] = water_tiles[wave_tile].cnorm[4];
    } else {
        heights = hmap_buffer_t[water_bank] + water_tile_count * 5 * 5;
        own_heights =
            world_hmap.tiles[world_hmap.grid[tile->x + tile->z * world_hmap.width] & GRID_TILE_MASK].heights;
        wave_heights = water_wave_tiles[water_bank][(tile->x & 1) + (tile->z & 1) * 2].heights;
        for (i = 0; i < TILE_VERTICES; i++) {
            heights[i] = own_heights[i] >= water_level ? wave_heights[i] : own_heights[i];
        }
        tile->patch.heights = heights;
        water_tile_count++;
        if (water_tile_count > water_tile_peak) {
            water_tile_peak = water_tile_count;
        }
    }
}

/* Returns the 25 vertex colours to draw a tile with: for a water tile those of the water tile its x
   and z parity picks, for any other tile its own, after copying the water's colour into each vertex
   whose height in the height map is water_level or more. */
hal_rgba * __cdecl world_water_GetTileColors(tile_cache_tile *tile)
{
    sbyte *heights;
    hal_rgba *water_colors;
    int i;

    water_colors = water_tiles[(tile->x & 1) + (tile->z & 1) * 2].colors;
    if ((tile->flags & TILE_WATER) != 0) {
        return water_colors;
    }
    heights = world_hmap.tiles[world_hmap.grid[tile->x + tile->z * world_hmap.width] & GRID_TILE_MASK].heights;
    for (i = 0; i < TILE_VERTICES; i++) {
        if (heights[i] >= water_level) {
            tile->colors[i] = water_colors[i];
        }
    }
    tile->colors[0].a = 1;
    return tile->colors;
}

/* Empties the table of animated terrain textures and returns: this build has the animations turned
   off. The rest would read them from the texture cache behind its first tex_count entries. Each is
   a header of six words (the entry to animate at 0, the number of frames at 2, the frames per second
   at 4) and an entry of two words for each frame; a first word of 0xffff ends the list. */
void __cdecl world_water_InitTexAnims(uint tex_count)
{
    float phase;
    ushort *src;
    int i;
    int frame;
    uint tex;

    phase = 0.0f;
    water_tex_anim_count = 0;
    /* note: nothing below runs; the program has its code all the same */
    return;

    for (i = 0; i < NUM_TEX_ANIMS; i++) {
        water_tex_anim_order[i] = (byte)i;
    }
    for (i = 0, tex = tex_count + 3, src = &world_hmap.tcache[tex_count * 2];
         i < NUM_TEX_ANIMS && src[0] != NONE; i++) {
        water_tex_anims[i].src = src;
        water_tex_anims[i].phase = phase;
        water_tex_anims[i].rate = src[4] > 0 ? (float)src[4] : 2.0f;
        if (water_tex_anims[i].rate > 8.0f) {
            water_tex_anims[i].rate = 8.0f;
        }
        water_tex_anims[i].base_tex = (ushort)tex;
        water_tex_anims[i].num_frames = src[2];
        water_tex_anims[i].tcache = src[0];
        world_hmap.tcache[src[0] * 2] = (ushort)(tex | TCACHE_REDIRECT);
        for (frame = 0; frame < src[2]; frame++) {
            src[6 + (frame * 2 | 1)] = NONE;
        }
        tex += frame + 3;
        src += 6 + frame * 2;
        phase += 1.0f / 15.0f;
    }
    water_tex_anim_count = i;
}

/* Advances the animated terrain textures by dt and redirects the texture cache entries of at most
   four of them to their new frame, of those whose entry has bit 0x4000 set; the store clears that
   bit. The changed ones are then meant to go to the end of water_tex_anim_order, so that the others
   come first the next time. With water_tex_anim_count 0, as world_water_InitTexAnims leaves it, it does
   nothing. */
void __cdecl world_water_AnimateTextures(float dt)
{
    int i;
    ushort entry;
    int j;
    int index;
    int num_changed;
    byte changed[MAX_FRAME_CHANGES];
    water_tex_anim *anim;

    num_changed = 0;
    for (i = 0; i < water_tex_anim_count; i++) {
        anim = &water_tex_anims[water_tex_anim_order[i]];
        anim->phase = anim->rate * dt + anim->phase;
        entry = (ushort)(((int)anim->phase % anim->num_frames + anim->base_tex) | TCACHE_REDIRECT);
        if (num_changed < MAX_FRAME_CHANGES && (world_hmap.tcache[anim->tcache * 2] & 0x4000) != 0 &&
            (world_hmap.tcache[anim->tcache * 2] & ~0x4000) != entry) {
            changed[num_changed++] = (byte)i;
            world_hmap.tcache[anim->tcache * 2] = entry;
        }
    }
    /* note: the positions in changed are from before the first move, and each move shifts what
       stands behind it down by one, so that from the second on the wrong animation can move */
    for (i = 0; i < num_changed; i++) {
        index = water_tex_anim_order[changed[i]];
        for (j = changed[i]; j < water_tex_anim_count - 1; j++) {
            water_tex_anim_order[j] = water_tex_anim_order[j + 1];
        }
        water_tex_anim_order[j] = (byte)index;
    }
}

/* Returns the number of frames of an animated terrain texture and sets *frames to its frames' texture
   cache entries, two words each. For an index outside the table it returns 0 and leaves *frames
   alone. */
uint __cdecl world_water_GetTexAnimFrames(int anim, ushort **frames)
{
    if (anim < 0 || anim >= water_tex_anim_count) {
        return 0;
    }
    *frames = water_tex_anims[anim].src + 6;
    return water_tex_anims[anim].num_frames;
}
