#include "rs3d_decls.h"

/* hmap: the questions the game asks of the terrain in world_hmap: the height and the ground normal under a
   point, where a ray meets the ground, and whether there is liquid at a point. The map is a grid of
   world_hmap.width by world_hmap.height tiles of 2.0 world units; the low 13 bits of a world_hmap.grid word
   name a record of world_hmap.tiles. A tile is 4 x 4 cells of 0.5 world units with 5 x 5 height samples
   (hmp_tile.heights, row by row), and neighbouring tiles share the samples of their common edge. A sample
   times world_hmap.height_scale / 256, plus world_hmap.origin_y, is the ground's y in the world. Both grow
   downwards: the greater sample is the lower ground. */

#define GRID_TILE_MASK 0x1fff
#define HMP_WATER 8
#define HMP_SHORE 0x10

/* The ground's y at (x, z) on the triangle under the point; hit, when given, gets the point (pos) and a unit
   vector into the ground (normal), which leans from the vertical with half the triangle's slope, and nothing
   else. Where the point's tile is outside the grid the result and pos.y are 0.0, and normal is (0, 1, 0).
   note: the vector would be the triangle's normal if a cell were 1.0 wide: the height differences are over one
   cell, 0.5, and stand beside a y of 1.0. hmap_GetHeightSmooth takes them over two cells, 1.0. */
float __cdecl hmap_GetHeight(float x, float z, void *reserved, ray_hit *hit)
{
    float fx;           /* x from min_x, folded; then in cells; then the fraction within the cell */
    float fz;
    int cell_x;         /* the cell column on the map */
    int cell_z;
    int sub_x;          /* the cell's column within its tile, 0..3 */
    int sub_z;
    int tile_x;         /* the tile's column on the map */
    int tile_z;
    hmp_tile *tile;
    float step;         /* the world height of one height step */
    int h_base;         /* the height at the triangle's right-angle corner */
    int dh_x;           /* the height steps from that corner along x and z */
    int dh_z;
    float y;
    float len;

    /* note: the offset from min_x is compared with max_x, which world_LoadLevelHmp sets to min_x plus the map's
       extent (its width in tiles times 2.0), not with the extent; and either fold is modulo 2.0, one tile's
       width, not the map's */
    if ((fx = x - world_hmap.min_x) < 0.0f)
        fx = fx - (int)(fx / 2.0f) * 2.0f + 2.0f;
    else if (fx >= world_hmap.max_x)
        fx -= (int)(fx / 2.0f) * 2.0f;
    cell_x = (int)(fx /= 0.5f);
    fx -= cell_x;
    sub_x = cell_x % 4;
    tile_x = cell_x / 4;

    if ((fz = z - world_hmap.min_z) < 0.0f)
        fz = fz - (int)(fz / 2.0f) * 2.0f + 2.0f;
    else if (fz >= world_hmap.max_z)
        fz -= (int)(fz / 2.0f) * 2.0f;
    cell_z = (int)(fz /= 0.5f);
    fz -= cell_z;
    sub_z = cell_z % 4;
    tile_z = cell_z / 4;

    if (tile_x < 0 || tile_x >= world_hmap.width || tile_z < 0 || tile_z >= world_hmap.height) {
        if (hit != NULL) {
            hit->pos.x = x;
            hit->pos.y = 0.0f;
            hit->pos.z = z;
            hit->normal.x = 0.0f;
            hit->normal.y = 1.0f;
            hit->normal.z = 0.0f;
        }
        return 0.0f;
    }

    tile = &world_hmap.tiles[world_hmap.grid[tile_x + tile_z * world_hmap.width] & GRID_TILE_MASK];
    step = world_hmap.height_scale / 256.0f;
    if (fx - fz >= 0.0f) {
        /* the triangle (sub_x, sub_z), (sub_x + 1, sub_z), (sub_x + 1, sub_z + 1) */
        dh_x = tile->heights[sub_z * 5 + sub_x] - (h_base = tile->heights[sub_z * 5 + sub_x + 1]);
        dh_z = tile->heights[(sub_z + 1) * 5 + sub_x + 1] - h_base;
        y = (1.0f - fx) * dh_x;
        y += dh_z * fz;
        y += h_base;
        if (hit != NULL) {
            hit->normal.x = dh_x * step;
            hit->normal.y = 1.0f;
            hit->normal.z = -dh_z * step;
        }
    } else {
        /* the triangle (sub_x, sub_z), (sub_x, sub_z + 1), (sub_x + 1, sub_z + 1) */
        dh_x = tile->heights[(sub_z + 1) * 5 + sub_x + 1] - (h_base = tile->heights[(sub_z + 1) * 5 + sub_x]);
        dh_z = tile->heights[sub_z * 5 + sub_x] - h_base;
        y = dh_x * fx;
        y += (1.0f - fz) * dh_z;
        y += h_base;
        if (hit != NULL) {
            hit->normal.x = -dh_x * step;
            hit->normal.y = 1.0f;
            hit->normal.z = dh_z * step;
        }
    }
    /* note: one expression in the code, y = (y *= step) + world_hmap.origin_y: the product is stored to y and
       the sum over it */
    y *= step;
    y += world_hmap.origin_y;
    if (hit != NULL) {
        len = (float)sqrt(hit->normal.x * hit->normal.x + 1.0f + hit->normal.z * hit->normal.z);
        hit->normal.x /= len;
        hit->normal.y /= len;
        hit->normal.z /= len;
        hit->pos.x = x;
        hit->pos.y = y;
        hit->pos.z = z;
    }
    return y;
}

/* hmap_GetHeight with a smoothed normal: the height at (x, z), and in hit->normal the normal
   interpolated over the triangle from its three corners' normals, then renormalised. */
float __cdecl hmap_GetHeightSmooth(float x, float z, void *reserved, ray_hit *hit)
{
    float ny;           /* the normals' y, in height steps: 256 / height_scale */
    float step;         /* the world height of one height step */
    float fx;           /* as in hmap_GetHeight */
    float fz;
    int cell_x;
    int cell_z;
    int sub_x;
    int sub_z;
    int tile_x;
    int tile_z;
    hmp_tile *tile;
    hmp_tile *side_tile; /* the tile beside this one, where a sample lies past this tile's edge */
    sbyte h[4][4];      /* the heights around the cell: h[1 + j][1 + i] at (sub_x + i, sub_z + j) */
    float nx;           /* a corner normal, before it is normalised */
    float nz;
    float len;
    hal_vec3 n00;       /* the unit normal at the corner (sub_x, sub_z) */
    hal_vec3 n11;       /* at (sub_x + 1, sub_z + 1) */
    hal_vec3 n_corner;  /* at the triangle's third corner */
    int dh_x;
    int dh_z;
    float y;

    ny = 256.0f / world_hmap.height_scale;

    /* note: folds as hmap_GetHeight does (the offset from min_x against max_x, modulo one tile) */
    if ((fx = x - world_hmap.min_x) < 0.0f)
        fx = fx - (int)(fx / 2.0f) * 2.0f + 2.0f;
    else if (fx >= world_hmap.max_x)
        fx -= (int)(fx / 2.0f) * 2.0f;
    cell_x = (int)(fx /= 0.5f);
    fx -= cell_x;
    sub_x = cell_x % 4;
    tile_x = cell_x / 4;

    if ((fz = z - world_hmap.min_z) < 0.0f)
        fz = fz - (int)(fz / 2.0f) * 2.0f + 2.0f;
    else if (fz >= world_hmap.max_z)
        fz -= (int)(fz / 2.0f) * 2.0f;
    cell_z = (int)(fz /= 0.5f);
    fz -= cell_z;
    sub_z = cell_z % 4;
    tile_z = cell_z / 4;

    if (tile_x < 0 || tile_x >= world_hmap.width || tile_z < 0 || tile_z >= world_hmap.height) {
        if (hit != NULL) {
            hit->pos.x = x;
            hit->pos.y = 0.0f;
            hit->pos.z = z;
            hit->normal.x = 0.0f;
            hit->normal.y = 1.0f;
            hit->normal.z = 0.0f;
        }
        return 0.0f;
    }

    tile = &world_hmap.tiles[world_hmap.grid[tile_x + tile_z * world_hmap.width] & GRID_TILE_MASK];
    step = world_hmap.height_scale / 256.0f;
    h[1][1] = tile->heights[sub_z * 5 + sub_x];
    h[1][2] = tile->heights[sub_z * 5 + sub_x + 1];
    h[2][1] = tile->heights[(sub_z + 1) * 5 + sub_x];
    h[2][2] = tile->heights[(sub_z + 1) * 5 + sub_x + 1];

    /* note: a sample before the tile's first column (and row, below) is read from column 2 of the tile before,
       where the sample one cell before this tile's column 0 is that tile's column 3; past the last, the next
       tile's column 1 is the right one */
    if (sub_x == 0) {
        side_tile = (tile_x <= 0)
            ? tile
            : &world_hmap.tiles[world_hmap.grid[tile_x - 1 + tile_z * world_hmap.width] & GRID_TILE_MASK];
        h[1][0] = side_tile->heights[sub_z * 5 + 2];
        h[2][0] = side_tile->heights[(sub_z + 1) * 5 + 2];
    } else {
        h[1][0] = tile->heights[sub_z * 5 + sub_x - 1];
        h[2][0] = tile->heights[(sub_z + 1) * 5 + sub_x - 1];
    }
    if (sub_x == 3) {
        side_tile = (tile_x >= world_hmap.width - 1)
            ? tile
            : &world_hmap.tiles[world_hmap.grid[tile_x + 1 + tile_z * world_hmap.width] & GRID_TILE_MASK];
        h[1][3] = side_tile->heights[sub_z * 5 + 1];
        h[2][3] = side_tile->heights[(sub_z + 1) * 5 + 1];
    } else {
        h[1][3] = tile->heights[sub_z * 5 + sub_x + 2];
        h[2][3] = tile->heights[(sub_z + 1) * 5 + sub_x + 2];
    }
    if (sub_z == 0) {
        side_tile = (tile_z <= 0)
            ? tile
            : &world_hmap.tiles[world_hmap.grid[tile_x + (tile_z - 1) * world_hmap.width] & GRID_TILE_MASK];
        h[0][1] = side_tile->heights[2 * 5 + sub_x];
        h[0][2] = side_tile->heights[2 * 5 + sub_x + 1];
    } else {
        h[0][1] = tile->heights[(sub_z - 1) * 5 + sub_x];
        h[0][2] = tile->heights[(sub_z - 1) * 5 + sub_x + 1];
    }
    if (sub_z == 3) {
        side_tile = (tile_z >= world_hmap.height - 1)
            ? tile
            : &world_hmap.tiles[world_hmap.grid[tile_x + (tile_z + 1) * world_hmap.width] & GRID_TILE_MASK];
        h[3][1] = side_tile->heights[1 * 5 + sub_x];
        h[3][2] = side_tile->heights[1 * 5 + sub_x + 1];
    } else {
        h[3][1] = tile->heights[(sub_z + 2) * 5 + sub_x];
        h[3][2] = tile->heights[(sub_z + 2) * 5 + sub_x + 1];
    }

    /* the normal at (sub_x, sub_z), from the heights on either side of it */
    nx = (float)(h[1][0] - h[1][2]);
    nz = (float)(h[0][1] - h[2][1]);
    len = (float)sqrt(nx * nx + ny * ny + nz * nz);
    n00.x = nx / len;
    n00.y = ny / len;
    n00.z = nz / len;
    /* the normal at (sub_x + 1, sub_z + 1) */
    nx = (float)(h[2][1] - h[2][3]);
    nz = (float)(h[1][2] - h[3][2]);
    len = (float)sqrt(nx * nx + ny * ny + nz * nz);
    n11.x = nx / len;
    n11.y = ny / len;
    n11.z = nz / len;

    if (fx - fz >= 0.0f) {
        /* the triangle (sub_x, sub_z), (sub_x + 1, sub_z), (sub_x + 1, sub_z + 1) */
        dh_x = h[1][1] - h[1][2];
        dh_z = h[2][2] - h[1][2];
        y = (1.0f - fx) * dh_x;
        y += dh_z * fz;
        y += h[1][2];
        if (hit != NULL) {
            /* the normal at (sub_x + 1, sub_z) */
            nx = (float)(h[1][1] - h[1][3]);
            nz = (float)(h[0][2] - h[2][2]);
            len = (float)sqrt(nx * nx + ny * ny + nz * nz);
            n_corner.x = nx / len;
            n_corner.y = ny / len;
            n_corner.z = nz / len;
            hit->normal.x = (n00.x - n_corner.x) * (1.0f - fx) + n_corner.x + (n11.x - n_corner.x) * fz;
            hit->normal.y = (n00.y - n_corner.y) * (1.0f - fx) + n_corner.y + (n11.y - n_corner.y) * fz;
            hit->normal.z = (n00.z - n_corner.z) * (1.0f - fx) + n_corner.z + (n11.z - n_corner.z) * fz;
            len = (float)(1.0 / sqrt(hit->normal.x * hit->normal.x + hit->normal.y * hit->normal.y
                                     + hit->normal.z * hit->normal.z));
            hit->normal.x *= len;
            hit->normal.y *= len;
            hit->normal.z *= len;
        }
    } else {
        /* the triangle (sub_x, sub_z), (sub_x, sub_z + 1), (sub_x + 1, sub_z + 1) */
        dh_x = h[2][2] - h[2][1];
        dh_z = h[1][1] - h[2][1];
        y = dh_x * fx;
        y += (1.0f - fz) * dh_z;
        y += h[2][1];
        if (hit != NULL) {
            /* the normal at (sub_x, sub_z + 1) */
            nx = (float)(h[2][0] - h[2][2]);
            nz = (float)(h[1][1] - h[3][1]);
            len = (float)sqrt(nx * nx + ny * ny + nz * nz);
            n_corner.x = nx / len;
            n_corner.y = ny / len;
            n_corner.z = nz / len;
            hit->normal.x = (n11.x - n_corner.x) * fx + n_corner.x + (n00.x - n_corner.x) * (1.0f - fz);
            hit->normal.y = (n11.y - n_corner.y) * fx + n_corner.y + (n00.y - n_corner.y) * (1.0f - fz);
            hit->normal.z = (n11.z - n_corner.z) * fx + n_corner.z + (n00.z - n_corner.z) * (1.0f - fz);
            len = (float)(1.0 / sqrt(hit->normal.x * hit->normal.x + hit->normal.y * hit->normal.y
                                     + hit->normal.z * hit->normal.z));
            hit->normal.x *= len;
            hit->normal.y *= len;
            hit->normal.z *= len;
        }
    }
    /* note: one expression in the code, y = (y *= step) + world_hmap.origin_y, as in hmap_GetHeight */
    y *= step;
    y += world_hmap.origin_y;
    if (hit != NULL) {
        hit->pos.x = x;
        hit->pos.y = y;
        hit->pos.z = z;
    }
    return y;
}

/* Casts the ray from origin along ray over the heightmap, tile by tile; returns 1 when it meets the
   ground from above and 0 when it does not. On a hit, hit, when given, gets the ground point there and
   hmap_GetHeight's vector (pos and normal), the fraction of the ray (t) and the distance (dist); its volume and
   part_name are left alone.
   note: a vertical ray, with an x and a z of 0, is tested against no tile and always returns 1, with t 0. */
int __cdecl hmap_CastRay(hal_vec3 *origin, hal_vec3 *ray, void *reserved, ray_hit *hit)
{
    float t;            /* the fraction of the ray walked */
    float pos_x;        /* the ray's start in tiles (x, z) and in height steps (y), moved along as it is walked */
    float pos_y;
    float pos_z;
    float dir_x;        /* what is left of the ray, in the same units */
    float dir_y;
    float dir_z;
    int clamp;          /* the ray starts or ends outside the grid */
    ushort *grid_word;  /* the grid word of the tile the ray is in, or outside the grid of one at its edge */
    float next_x;       /* the distance to the tile's next x edge along dir_x */
    float next_z;
    float tx;           /* the fraction of what is left of the ray to the next x edge; then a tile's crossing */
    float tz;
    hmp_tile *tile;

    t = 0.0f;
    if ((pos_x = (origin->x - world_hmap.min_x) / 2.0f) == 0.0f)
        pos_x = 0.1f;
    if ((pos_z = (origin->z - world_hmap.min_z) / 2.0f) == 0.0f)
        pos_z = 0.1f;
    pos_y = (origin->y - world_hmap.origin_y) / world_hmap.height_scale * 256.0f;
    dir_x = ray->x / 2.0f;
    dir_z = ray->z / 2.0f;
    dir_y = ray->y / world_hmap.height_scale * 256.0f;
    clamp = 0;

    if (pos_x < 0.0f) {
        grid_word = world_hmap.grid;
        clamp = 1;
    } else if (pos_x >= world_hmap.width) {
        grid_word = world_hmap.grid + world_hmap.width - 1;
        clamp = 1;
    } else if (dir_x < 0.0f && pos_x - (int)pos_x == 0.0f)
        grid_word = world_hmap.grid + (int)pos_x - 1;
    else
        grid_word = world_hmap.grid + (int)pos_x;
    if (pos_z >= world_hmap.height) {
        grid_word += world_hmap.width * (world_hmap.height - 1);
        clamp = 1;
    } else if (pos_z < 0.0f)
        clamp = 1;
    else if (dir_z < 0.0f && pos_z - (int)pos_z == 0.0f)
        grid_word += world_hmap.width * ((int)pos_z - 1);
    else
        grid_word += world_hmap.width * (int)pos_z;
    if (pos_x + dir_x >= world_hmap.width || pos_x + dir_x < 0.0f)
        clamp = 1;
    if (pos_z + dir_z >= world_hmap.height || pos_z + dir_z < 0.0f)
        clamp = 1;

    while (1) {
        /* note: before the grid (pos_x < 0) and toward greater x, the distance is 1 - (int)pos_x - pos_x, which is not
           the distance to the next edge */
        if (pos_x < 0.0f)
            next_x = (dir_x < 0.0f) ? -1.0f - (pos_x - (int)pos_x) : 1.0f - (int)pos_x - pos_x;
        else {
            next_x = (dir_x < 0.0f) ? (int)pos_x - pos_x : (int)pos_x + 1 - pos_x;
            if (next_x == 0.0f)
                next_x = -1.0f;
        }
        if (pos_z < 0.0f)
            next_z = (dir_z < 0.0f) ? -1.0f - (pos_z - (int)pos_z) : 1.0f - (int)pos_z - pos_z;
        else {
            next_z = (dir_z < 0.0f) ? (int)pos_z - pos_z : (int)pos_z + 1 - pos_z;
            if (next_z == 0.0f)
                next_z = -1.0f;
        }
        tx = (dir_x != 0.0f) ? next_x / dir_x : 1.0f;
        tz = (dir_z != 0.0f) ? next_z / dir_z : 1.0f;

        if (tx >= 1.0 && tz >= 1.0f) {
            /* the ray ends in this tile */
            if (dir_x != 0.0f || dir_z != 0.0f) {
                tile = &world_hmap.tiles[*grid_word & GRID_TILE_MASK];
                if (tile->min_height < pos_y || tile->min_height < pos_y + dir_y) {
                    if ((tx = hmap_IntersectTile(
                             (pos_x < 0.0f ? 1.0f + pos_x - (int)pos_x : pos_x - (int)pos_x) * 4.0f,
                             pos_y,
                             (pos_z < 0.0f ? 1.0f + pos_z - (int)pos_z : pos_z - (int)pos_z) * 4.0f,
                             dir_x * 4.0f, dir_y, dir_z * 4.0f, tile)) >= 1.0f)
                        t = 1.0f;
                    else
                        t = tx - tx * t + t;
                } else
                    t = 1.0f;
            }
            break;
        }

        /* note: a clamped ray moves its grid word only at an edge inside the grid, one above 0 and below the
           grid's width (or height); so toward lower x it still gets from tile 1 to tile 0 */
        if (tx < tz) {
            /* the ray leaves the tile through its x edge first */
            tile = &world_hmap.tiles[*grid_word & GRID_TILE_MASK];
            if (tile->min_height < pos_y || tile->min_height < dir_y * tx + pos_y) {
                if ((tz = hmap_IntersectTile(
                         (pos_x < 0.0f ? 1.0f + pos_x - (int)pos_x : pos_x - (int)pos_x) * 4.0f,
                         pos_y,
                         (pos_z < 0.0f ? 1.0f + pos_z - (int)pos_z : pos_z - (int)pos_z) * 4.0f,
                         next_x * 4.0f, dir_y * tx, dir_z * tx * 4.0f, tile)) < 1.0f) {
                    t = tx * tz * (1.0f - t) + t;
                    break;
                }
            }
            t = (1.0f - t) * tx + t;
            pos_z += dir_z * tx;
            dir_z -= dir_z * tx;
            pos_y += dir_y * tx;
            dir_y -= dir_y * tx;
            pos_x += next_x;
            dir_x -= next_x;
            if (!clamp || ((int)pos_x > 0 && (int)pos_x < world_hmap.width))
                grid_word += (dir_x >= 0.0f) ? 1 : -1;
        } else {
            /* through its z edge first */
            tile = &world_hmap.tiles[*grid_word & GRID_TILE_MASK];
            if (tile->min_height < pos_y || tile->min_height < dir_y * tz + pos_y) {
                if ((tx = hmap_IntersectTile(
                         (pos_x < 0.0f ? 1.0f + pos_x - (int)pos_x : pos_x - (int)pos_x) * 4.0f,
                         pos_y,
                         (pos_z < 0.0f ? 1.0f + pos_z - (int)pos_z : pos_z - (int)pos_z) * 4.0f,
                         dir_x * tz * 4.0f, dir_y * tz, next_z * 4.0f, tile)) < 1.0f) {
                    t = tz * tx * (1.0f - t) + t;
                    break;
                }
            }
            t = (1.0f - t) * tz + t;
            pos_x += dir_x * tz;
            dir_x -= dir_x * tz;
            pos_y += dir_y * tz;
            dir_y -= dir_y * tz;
            pos_z += next_z;
            dir_z -= next_z;
            if (!clamp || ((int)pos_z > 0 && (int)pos_z < world_hmap.height))
                grid_word += (dir_z >= 0.0f) ? world_hmap.width : -world_hmap.width;
        }
    }

    if (t < 1.0f) {
        if (hit != NULL) {
            hmap_GetHeight(ray->x * t + origin->x, ray->z * t + origin->z, reserved, hit);
            hit->dist = (float)(sqrt(ray->x * ray->x + ray->y * ray->y + ray->z * ray->z) * t);
            hit->t = t;
        }
        return 1;
    }
    return 0;
}

/* The smallest fraction of the ray (x, y, z) + (dx, dy, dz), in the tile's cells and height steps,
   at which it goes down through the plane of one of the tile's height triangles inside that triangle's cell, or
   1.0 when it does so nowhere. */
float __cdecl hmap_IntersectTile(float x, float y, float z, float dx, float dy, float dz, hmp_tile *tile)
{
    float best;         /* the smallest crossing so far */
    int sub_x;
    int sub_z;
    float slope_x;      /* the triangle's height steps along x and z, as a plane's coefficients */
    float slope_z;
    float num;          /* how far the triangle's plane lies below the ray's start: y grows downwards */
    float denom;        /* how far the ray comes down against that plane over its whole length */
    float t;

    if (x + dx < -0.001f)
        x += 4.0f;
    if (z + dz < -0.001f)
        z += 4.0f;
    best = 1.0f;
    /* note: the two planes of a cell are those of its split along the diagonal from (sub_x, sub_z + 1) to
       (sub_x + 1, sub_z), where hmap_GetHeight splits a cell from (sub_x, sub_z) to (sub_x + 1, sub_z + 1); and a
       crossing of either plane is taken wherever it lies in the cell, not only in that plane's half */
    for (sub_z = 0; sub_z < 4; sub_z++) {
        for (sub_x = 0; sub_x < 4; sub_x++) {
            /* the triangle with its corner at (sub_x + 1, sub_z + 1) */
            slope_x = (tile->heights[(sub_z + 1) * 5 + sub_x]
                       - tile->heights[(sub_z + 1) * 5 + sub_x + 1]) * 1.0f;
            slope_z = (tile->heights[sub_z * 5 + sub_x + 1]
                       - tile->heights[(sub_z + 1) * 5 + sub_x + 1]) * 1.0f;
            num = (sub_x + 1.0f - x) * slope_x + (tile->heights[(sub_z + 1) * 5 + sub_x + 1] - y)
                  + (sub_z + 1.0f - z) * slope_z;
            denom = slope_x * dx + dy + slope_z * dz;
            if (num >= 0.0f && num < denom && (t = num / denom) < best
                && (int)(dx * t + x) == sub_x && (int)(dz * t + z) == sub_z)
                best = t;
            /* the triangle with its corner at (sub_x, sub_z) */
            slope_x = (tile->heights[sub_z * 5 + sub_x] - tile->heights[sub_z * 5 + sub_x + 1]) * 1.0f;
            slope_z = (tile->heights[sub_z * 5 + sub_x] - tile->heights[(sub_z + 1) * 5 + sub_x]) * 1.0f;
            num = (sub_x - x) * slope_x + (tile->heights[sub_z * 5 + sub_x] - y) + (sub_z - z) * slope_z;
            denom = slope_x * dx + dy + slope_z * dz;
            if (num >= 0.0f && num < denom && (t = num / denom) < best
                && (int)(dx * t + x) == sub_x && (int)(dz * t + z) == sub_z)
                best = t;
        }
    }
    return best;
}

/* 1 when there is liquid at (x, z), else 0: the tile there is HMP_WATER, or it is HMP_SHORE and the
   height sample at the least x and z of the cell is water_level or more, which is ground at the water's level or
   under it, since heights grow downwards. */
int __cdecl hmap_IsLiquid(float x, float z, void *reserved)
{
    float fx;           /* as in hmap_GetHeight */
    float fz;
    int cell_x;
    int cell_z;
    int sub_x;
    int sub_z;
    int tile_x;
    int tile_z;
    hmp_tile *tile;

    /* note: folds as hmap_GetHeight does (the offset from min_x against max_x, modulo one tile) */
    if ((fx = x - world_hmap.min_x) < 0.0f)
        fx = fx - (int)(fx / 2.0f) * 2.0f + 2.0f;
    else if (fx >= world_hmap.max_x)
        fx -= (int)(fx / 2.0f) * 2.0f;
    cell_x = (int)(fx /= 0.5f);
    fx -= cell_x;               /* the cell fraction, which nothing reads */
    sub_x = cell_x % 4;
    tile_x = cell_x / 4;

    if ((fz = z - world_hmap.min_z) < 0.0f)
        fz = fz - (int)(fz / 2.0f) * 2.0f + 2.0f;
    else if (fz >= world_hmap.max_z)
        fz -= (int)(fz / 2.0f) * 2.0f;
    cell_z = (int)(fz /= 0.5f);
    fz -= cell_z;
    sub_z = cell_z % 4;
    tile_z = cell_z / 4;

    /* note: no check of the tile against the grid's bounds, which hmap_GetHeight makes */
    tile = &world_hmap.tiles[world_hmap.grid[tile_x + tile_z * world_hmap.width] & GRID_TILE_MASK];
    if ((tile->flags & HMP_WATER) != 0
        || ((tile->flags & HMP_SHORE) != 0 && tile->heights[sub_z * 5 + sub_x] >= water_level))
        return 1;
    return 0;
}
