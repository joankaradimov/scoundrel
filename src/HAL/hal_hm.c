#include "rs3d_decls.h"

/* hal_hm: the grid of one patch of terrain, built for the height-map drawing of both back ends. The patch's
   heights and colours are sampled at its level of detail, and every second point is blended toward the mean
   of its neighbours by the level's fraction, so that it can pass into the next coarser level without a jump;
   an edge that meets a coarser patch is brought onto that patch's line. The buffers, allocated when the back
   end starts, hold one patch at a time: hal_hm_heights, hal_hm_colors and the points made from them,
   hal_hm_points, with hal_hm_dim points a row. */

/* The points the buffers have room for: 9 rows of 9. The tile cache's patches have 5 rows of 5 at most. */
#define PATCH_POINTS 81

/* Builds one height-map patch's grid at its own detail level: samples its heights, bytes in
   sixteenths of a unit, at a stride of 1 << shifts[0] into hal_hm_heights and the colours of the same
   points into hal_hm_colors, then blends the odd points of the four edges and of the interior toward
   the mean of their neighbours. An edge of another detail level than the patch's, which has to be the
   next coarser one, gets its odd points on that mean outright; its fraction then blends the three
   points between every fourth one and the next toward the line between those two. Where color_shift is
   above shifts[0] no colours are sampled, and the blends work on those the last patch left. size is the heights
   per row; colors has ((size - 1) >> color_shift) + 1 per row. shifts and fracs hold the patch's own
   detail level and fraction first, then those of the first column, the last column, the first row and
   the last row. */
void __fastcall hal_hm_BuildGrid(sbyte *heights, hal_rgba *colors, byte *shifts, float *fracs,
                                 byte color_shift, ushort size)
{
    float *hp;
    hal_color *cp;
    hal_rgba *src;
    float frac;
    float keep;
    ushort stride;
    int start;
    int offset;
    ushort color_dim;
    ushort dim2;
    ushort dim3;
    ushort row;
    ushort col;
    ushort src_row;
    ushort src_col;
    ushort i;

    hal_hm_shift = *shifts;
    hal_hm_dim = ((size - 1) >> *shifts) + 1;

    stride = 1 << *shifts;
    hp = hal_hm_heights;
    src_row = 0;
    for (row = 0; row < hal_hm_dim; row++) {
        src_col = 0;
        for (col = 0; col < hal_hm_dim; col++) {
            *hp++ = heights[src_row * size + src_col] * 0.0625f;
            src_col += stride;
        }
        src_row += stride;
    }

    /* note: a patch finer than its colours leaves the last patch's in hal_hm_colors */
    if (color_shift <= *shifts) {
        color_dim = ((size - 1) >> color_shift) + 1;
        stride = 1 << (*shifts - color_shift);
        cp = hal_hm_colors;
        src_row = 0;
        for (row = 0; row < hal_hm_dim; row++) {
            src_col = 0;
            for (col = 0; col < hal_hm_dim; col++) {
                src = &colors[color_dim * src_row + src_col];
                cp->r = src->r;
                cp->g = src->g;
                cp->b = src->b;
                cp->a = src->a;
                cp++;
                src_col += stride;
            }
            src_row += stride;
        }
    }

    /* the first row */
    if (*shifts == shifts[3]) {
        if (fracs[3] != 0.0f) {
            frac = fracs[3];
            keep = 1.0f - frac;
            hp = hal_hm_heights + 1;
            cp = hal_hm_colors + 1;
            for (i = 1; i < hal_hm_dim; i += 2) {
                *hp = keep * *hp + (hp[-1] + hp[1]) * 0.5f * frac;
                cp->r = keep * cp->r + (cp[-1].r + cp[1].r) * frac * 0.5f;
                cp->g = keep * cp->g + (cp[-1].g + cp[1].g) * frac * 0.5f;
                cp->b = keep * cp->b + (cp[-1].b + cp[1].b) * frac * 0.5f;
                cp->a = keep * cp->a + (cp[-1].a + cp[1].a) * frac * 0.5f;
                hp += 2;
                cp += 2;
            }
        }
    } else {
        hp = hal_hm_heights + 1;
        cp = hal_hm_colors + 1;
        for (i = 1; i < hal_hm_dim; i += 2) {
            *hp = (hp[-1] + hp[1]) * 0.5f;
            cp->r = (cp[-1].r + cp[1].r) * 0.5f;
            cp->g = (cp[-1].g + cp[1].g) * 0.5f;
            cp->b = (cp[-1].b + cp[1].b) * 0.5f;
            cp->a = (cp[-1].a + cp[1].a) * 0.5f;
            hp += 2;
            cp += 2;
        }
        if (fracs[3] != 0.0f) {
            frac = fracs[3];
            keep = 1.0f - frac;
            for (i = 1; i < hal_hm_dim; i += 4) {
                hp = hal_hm_heights + i;
                cp = hal_hm_colors + i;
                *hp = keep * *hp + (hp[-1] * 0.75f + hp[3] * 0.25f) * frac;
                cp->r = keep * cp->r + (cp[-1].r * 0.75f + cp[3].r * 0.25f) * frac;
                cp->g = keep * cp->g + (cp[-1].g * 0.75f + cp[3].g * 0.25f) * frac;
                cp->b = keep * cp->b + (cp[-1].b * 0.75f + cp[3].b * 0.25f) * frac;
                cp->a = keep * cp->a + (cp[-1].a * 0.75f + cp[3].a * 0.25f) * frac;
                hp[1] = keep * hp[1] + (hp[-1] + hp[3]) * 0.5f * frac;
                cp[1].r = keep * cp[1].r + (cp[-1].r + cp[3].r) * frac * 0.5f;
                cp[1].g = keep * cp[1].g + (cp[-1].g + cp[3].g) * frac * 0.5f;
                cp[1].b = keep * cp[1].b + (cp[-1].b + cp[3].b) * frac * 0.5f;
                cp[1].a = keep * cp[1].a + (cp[-1].a + cp[3].a) * frac * 0.5f;
                hp[2] = keep * hp[2] + (hp[-1] * 0.25f + hp[3] * 0.75f) * frac;
                cp[2].r = keep * cp[2].r + (cp[-1].r * 0.25f + cp[3].r * 0.75f) * frac;
                cp[2].g = keep * cp[2].g + (cp[-1].g * 0.25f + cp[3].g * 0.75f) * frac;
                cp[2].b = keep * cp[2].b + (cp[-1].b * 0.25f + cp[3].b * 0.75f) * frac;
                cp[2].a = keep * cp[2].a + (cp[-1].a * 0.25f + cp[3].a * 0.75f) * frac;
            }
        }
    }

    /* the last row */
    if (*shifts == shifts[4]) {
        if (fracs[4] != 0.0f) {
            frac = fracs[4];
            keep = 1.0f - frac;
            start = (hal_hm_dim - 1) * hal_hm_dim;
            hp = hal_hm_heights + start + 1;
            cp = hal_hm_colors + start + 1;
            for (i = 1; i < hal_hm_dim; i += 2) {
                *hp = keep * *hp + (hp[-1] + hp[1]) * 0.5f * frac;
                cp->r = keep * cp->r + (cp[-1].r + cp[1].r) * frac * 0.5f;
                cp->g = keep * cp->g + (cp[-1].g + cp[1].g) * frac * 0.5f;
                cp->b = keep * cp->b + (cp[-1].b + cp[1].b) * frac * 0.5f;
                cp->a = keep * cp->a + (cp[-1].a + cp[1].a) * frac * 0.5f;
                hp += 2;
                cp += 2;
            }
        }
    } else {
        start = (hal_hm_dim - 1) * hal_hm_dim;
        hp = hal_hm_heights + start + 1;
        cp = hal_hm_colors + start + 1;
        for (i = 1; i < hal_hm_dim; i += 2) {
            *hp = (hp[-1] + hp[1]) * 0.5f;
            cp->r = (cp[-1].r + cp[1].r) * 0.5f;
            cp->g = (cp[-1].g + cp[1].g) * 0.5f;
            cp->b = (cp[-1].b + cp[1].b) * 0.5f;
            cp->a = (cp[-1].a + cp[1].a) * 0.5f;
            hp += 2;
            cp += 2;
        }
        if (fracs[4] != 0.0f) {
            frac = fracs[4];
            keep = 1.0f - frac;
            for (i = 1; i < hal_hm_dim; i += 4) {
                hp = hal_hm_heights + start + i;
                cp = hal_hm_colors + start + i;
                *hp = keep * *hp + (hp[-1] * 0.75f + hp[3] * 0.25f) * frac;
                cp->r = keep * cp->r + (cp[-1].r * 0.75f + cp[3].r * 0.25f) * frac;
                cp->g = keep * cp->g + (cp[-1].g * 0.75f + cp[3].g * 0.25f) * frac;
                cp->b = keep * cp->b + (cp[-1].b * 0.75f + cp[3].b * 0.25f) * frac;
                cp->a = keep * cp->a + (cp[-1].a * 0.75f + cp[3].a * 0.25f) * frac;
                hp[1] = keep * hp[1] + (hp[-1] + hp[3]) * 0.5f * frac;
                cp[1].r = keep * cp[1].r + (cp[-1].r + cp[3].r) * frac * 0.5f;
                cp[1].g = keep * cp[1].g + (cp[-1].g + cp[3].g) * frac * 0.5f;
                cp[1].b = keep * cp[1].b + (cp[-1].b + cp[3].b) * frac * 0.5f;
                cp[1].a = keep * cp[1].a + (cp[-1].a + cp[3].a) * frac * 0.5f;
                hp[2] = keep * hp[2] + (hp[-1] * 0.25f + hp[3] * 0.75f) * frac;
                cp[2].r = keep * cp[2].r + (cp[-1].r * 0.25f + cp[3].r * 0.75f) * frac;
                cp[2].g = keep * cp[2].g + (cp[-1].g * 0.25f + cp[3].g * 0.75f) * frac;
                cp[2].b = keep * cp[2].b + (cp[-1].b * 0.25f + cp[3].b * 0.75f) * frac;
                cp[2].a = keep * cp[2].a + (cp[-1].a * 0.25f + cp[3].a * 0.75f) * frac;
            }
        }
    }

    /* the first column */
    if (*shifts == shifts[1]) {
        if (fracs[1] != 0.0f) {
            frac = fracs[1];
            keep = 1.0f - frac;
            hp = hal_hm_heights + hal_hm_dim;
            cp = hal_hm_colors + hal_hm_dim;
            for (i = 1; i < hal_hm_dim; i += 2) {
                *hp = keep * *hp + (hp[-hal_hm_dim] + hp[hal_hm_dim]) * 0.5f * frac;
                hp += hal_hm_dim * 2;
                cp->r = keep * cp->r + (cp[-hal_hm_dim].r + cp[hal_hm_dim].r) * frac * 0.5f;
                cp->g = keep * cp->g + (cp[-hal_hm_dim].g + cp[hal_hm_dim].g) * frac * 0.5f;
                cp->b = keep * cp->b + (cp[-hal_hm_dim].b + cp[hal_hm_dim].b) * frac * 0.5f;
                cp->a = keep * cp->a + (cp[-hal_hm_dim].a + cp[hal_hm_dim].a) * frac * 0.5f;
                cp += hal_hm_dim * 2;
            }
        }
    } else {
        hp = hal_hm_heights + hal_hm_dim;
        cp = hal_hm_colors + hal_hm_dim;
        for (i = 1; i < hal_hm_dim; i += 2) {
            *hp = (hp[-hal_hm_dim] + hp[hal_hm_dim]) * 0.5f;
            hp += hal_hm_dim * 2;
            cp->r = (cp[-hal_hm_dim].r + cp[hal_hm_dim].r) * 0.5f;
            cp->g = (cp[-hal_hm_dim].g + cp[hal_hm_dim].g) * 0.5f;
            cp->b = (cp[-hal_hm_dim].b + cp[hal_hm_dim].b) * 0.5f;
            cp->a = (cp[-hal_hm_dim].a + cp[hal_hm_dim].a) * 0.5f;
            cp += hal_hm_dim * 2;
        }
        if (fracs[1] != 0.0f) {
            frac = fracs[1];
            keep = 1.0f - frac;
            dim2 = hal_hm_dim * 2;
            dim3 = hal_hm_dim * 3;
            for (i = 1; i < hal_hm_dim; i += 4) {
                hp = hal_hm_heights + i * hal_hm_dim;
                cp = hal_hm_colors + i * hal_hm_dim;
                *hp = keep * *hp + (hp[-hal_hm_dim] * 0.75f + hp[dim3] * 0.25f) * frac;
                cp->r = keep * cp->r + (cp[-hal_hm_dim].r * 0.75f + cp[dim3].r * 0.25f) * frac;
                cp->g = keep * cp->g + (cp[-hal_hm_dim].g * 0.75f + cp[dim3].g * 0.25f) * frac;
                cp->b = keep * cp->b + (cp[-hal_hm_dim].b * 0.75f + cp[dim3].b * 0.25f) * frac;
                cp->a = keep * cp->a + (cp[-hal_hm_dim].a * 0.75f + cp[dim3].a * 0.25f) * frac;
                hp[hal_hm_dim] = keep * hp[hal_hm_dim] + (hp[-hal_hm_dim] + hp[dim3]) * 0.5f * frac;
                cp[hal_hm_dim].r = keep * cp[hal_hm_dim].r + (cp[-hal_hm_dim].r + cp[dim3].r) * frac * 0.5f;
                cp[hal_hm_dim].g = keep * cp[hal_hm_dim].g + (cp[-hal_hm_dim].g + cp[dim3].g) * frac * 0.5f;
                cp[hal_hm_dim].b = keep * cp[hal_hm_dim].b + (cp[-hal_hm_dim].b + cp[dim3].b) * frac * 0.5f;
                cp[hal_hm_dim].a = keep * cp[hal_hm_dim].a + (cp[-hal_hm_dim].a + cp[dim3].a) * frac * 0.5f;
                hp[dim2] = keep * hp[dim2] + (hp[-hal_hm_dim] * 0.25f + hp[dim3] * 0.75f) * frac;
                cp[dim2].r = keep * cp[dim2].r + (cp[-hal_hm_dim].r * 0.25f + cp[dim3].r * 0.75f) * frac;
                cp[dim2].g = keep * cp[dim2].g + (cp[-hal_hm_dim].g * 0.25f + cp[dim3].g * 0.75f) * frac;
                cp[dim2].b = keep * cp[dim2].b + (cp[-hal_hm_dim].b * 0.25f + cp[dim3].b * 0.75f) * frac;
                cp[dim2].a = keep * cp[dim2].a + (cp[-hal_hm_dim].a * 0.25f + cp[dim3].a * 0.75f) * frac;
            }
        }
    }

    /* the last column */
    if (*shifts == shifts[2]) {
        if (fracs[2] != 0.0f) {
            frac = fracs[2];
            keep = 1.0f - frac;
            start = hal_hm_dim - 1;
            hp = hal_hm_heights + start + hal_hm_dim;
            cp = hal_hm_colors + start + hal_hm_dim;
            for (i = 1; i < hal_hm_dim; i += 2) {
                *hp = keep * *hp + (hp[-hal_hm_dim] + hp[hal_hm_dim]) * 0.5f * frac;
                hp += hal_hm_dim * 2;
                cp->r = keep * cp->r + (cp[-hal_hm_dim].r + cp[hal_hm_dim].r) * frac * 0.5f;
                cp->g = keep * cp->g + (cp[-hal_hm_dim].g + cp[hal_hm_dim].g) * frac * 0.5f;
                cp->b = keep * cp->b + (cp[-hal_hm_dim].b + cp[hal_hm_dim].b) * frac * 0.5f;
                cp->a = keep * cp->a + (cp[-hal_hm_dim].a + cp[hal_hm_dim].a) * frac * 0.5f;
                cp += hal_hm_dim * 2;
            }
        }
    } else {
        start = hal_hm_dim - 1;
        hp = hal_hm_heights + start + hal_hm_dim;
        cp = hal_hm_colors + start + hal_hm_dim;
        for (i = 1; i < hal_hm_dim; i += 2) {
            *hp = (hp[-hal_hm_dim] + hp[hal_hm_dim]) * 0.5f;
            hp += hal_hm_dim * 2;
            cp->r = (cp[-hal_hm_dim].r + cp[hal_hm_dim].r) * 0.5f;
            cp->g = (cp[-hal_hm_dim].g + cp[hal_hm_dim].g) * 0.5f;
            cp->b = (cp[-hal_hm_dim].b + cp[hal_hm_dim].b) * 0.5f;
            cp->a = (cp[-hal_hm_dim].a + cp[hal_hm_dim].a) * 0.5f;
            cp += hal_hm_dim * 2;
        }
        if (fracs[2] != 0.0f) {
            frac = fracs[2];
            keep = 1.0f - frac;
            dim2 = hal_hm_dim * 2;
            dim3 = hal_hm_dim * 3;
            for (i = 1; i < hal_hm_dim; i += 4) {
                hp = hal_hm_heights + i * hal_hm_dim + start;
                cp = hal_hm_colors + i * hal_hm_dim + start;
                *hp = keep * *hp + (hp[-hal_hm_dim] * 0.75f + hp[dim3] * 0.25f) * frac;
                cp->r = keep * cp->r + (cp[-hal_hm_dim].r * 0.75f + cp[dim3].r * 0.25f) * frac;
                cp->g = keep * cp->g + (cp[-hal_hm_dim].g * 0.75f + cp[dim3].g * 0.25f) * frac;
                cp->b = keep * cp->b + (cp[-hal_hm_dim].b * 0.75f + cp[dim3].b * 0.25f) * frac;
                cp->a = keep * cp->a + (cp[-hal_hm_dim].a * 0.75f + cp[dim3].a * 0.25f) * frac;
                hp[hal_hm_dim] = keep * hp[hal_hm_dim] + (hp[-hal_hm_dim] + hp[dim3]) * 0.5f * frac;
                cp[hal_hm_dim].r = keep * cp[hal_hm_dim].r + (cp[-hal_hm_dim].r + cp[dim3].r) * frac * 0.5f;
                cp[hal_hm_dim].g = keep * cp[hal_hm_dim].g + (cp[-hal_hm_dim].g + cp[dim3].g) * frac * 0.5f;
                cp[hal_hm_dim].b = keep * cp[hal_hm_dim].b + (cp[-hal_hm_dim].b + cp[dim3].b) * frac * 0.5f;
                cp[hal_hm_dim].a = keep * cp[hal_hm_dim].a + (cp[-hal_hm_dim].a + cp[dim3].a) * frac * 0.5f;
                hp[dim2] = keep * hp[dim2] + (hp[-hal_hm_dim] * 0.25f + hp[dim3] * 0.75f) * frac;
                cp[dim2].r = keep * cp[dim2].r + (cp[-hal_hm_dim].r * 0.25f + cp[dim3].r * 0.75f) * frac;
                cp[dim2].g = keep * cp[dim2].g + (cp[-hal_hm_dim].g * 0.25f + cp[dim3].g * 0.75f) * frac;
                cp[dim2].b = keep * cp[dim2].b + (cp[-hal_hm_dim].b * 0.25f + cp[dim3].b * 0.75f) * frac;
                cp[dim2].a = keep * cp[dim2].a + (cp[-hal_hm_dim].a * 0.25f + cp[dim3].a * 0.75f) * frac;
            }
        }
    }

    /* the interior: a point on an odd column lies between its row's neighbours, one on an odd row
       between its column's, one on both between two diagonal ones */
    if (*fracs != 0.0f && hal_hm_dim > 2) {
        frac = *fracs;
        keep = 1.0f - frac;
        for (row = 1; row < hal_hm_dim - 1; row++) {
            start = hal_hm_dim * row + 1;
            hp = hal_hm_heights + start;
            cp = hal_hm_colors + start;
            for (col = 1; col < hal_hm_dim - 1; col++) {
                offset = col & 1;
                if (row & 1) {
                    offset += hal_hm_dim;
                }
                if (offset != 0) {
                    *hp = keep * *hp + (hp[-offset] + hp[offset]) * 0.5f * frac;
                    cp->r = keep * cp->r + (cp[-offset].r + cp[offset].r) * frac * 0.5f;
                    cp->g = keep * cp->g + (cp[-offset].g + cp[offset].g) * frac * 0.5f;
                    cp->b = keep * cp->b + (cp[-offset].b + cp[offset].b) * frac * 0.5f;
                    cp->a = keep * cp->a + (cp[-offset].a + cp[offset].a) * frac * 0.5f;
                }
                hp++;
                cp++;
            }
        }
    }
}

/* Fills hal_hm_points with the patch's grid of world points: x and z run from the origin in steps
   of step << hal_hm_shift, in 1/256 units, and y is the origin plus the point's height. Returns the
   number of points. */
uint __cdecl hal_hm_BuildPoints(short step, float x, float y, float z)
{
    float *src;
    hal_vec3 *dst;
    float spacing;
    float px;
    int rows;
    int steps;
    int cols;

    spacing = (uint)(step << hal_hm_shift) * 0.00390625f;
    src = hal_hm_heights;
    dst = hal_hm_points;
    rows = hal_hm_dim;
    steps = rows - 1;
    do {
        px = x;
        cols = steps;
        do {
            dst->x = px;
            dst->z = z;
            dst->y = y + *src;
            dst++;
            src++;
            px += spacing;
            cols--;
        } while (cols != 0);
        /* the row's last point */
        dst->x = px;
        dst->z = z;
        dst->y = y + *src;
        dst++;
        src++;
        z += spacing;
        rows--;
    } while (rows != 0);
    return hal_hm_dim * hal_hm_dim;
}

/* Allocates the patch's heights, colours and points. */
bool __cdecl hal_hm_Init(void)
{
    hal_hm_heights = gsys_malloc(PATCH_POINTS * sizeof(float), 0x80);
    if (hal_hm_heights != NULL) {
        hal_hm_colors = gsys_malloc(PATCH_POINTS * sizeof(hal_color), 0x80);
        if (hal_hm_colors != NULL) {
            hal_hm_points = gsys_malloc(PATCH_POINTS * sizeof(hal_vec3), 0x80);
            if (hal_hm_points != NULL) {
                return true;
            }
            gsys_free(hal_hm_colors);
        }
        gsys_free(hal_hm_heights);
    }
    return false;
}

/* Frees the patch's heights, colours and points. */
void __cdecl hal_hm_Exit(void)
{
    gsys_free(hal_hm_points);
    gsys_free(hal_hm_colors);
    gsys_free(hal_hm_heights);
}
