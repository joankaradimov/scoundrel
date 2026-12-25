#include "rs3d_decls.h"

/* palette_find_color: a search for the palette entry nearest to a colour, by the squared differences of red,
   green and blue weighted 3, 5 and 2. Nothing calls it: palette_find_color_wrapper, which has the same six
   parameters, calls swe_GraphicFindColor instead, its own only caller, so without a colour table
   (swe_graphic_color_table) the two would call each other without end. */

/* Passes its six arguments unchanged to a find-colour function and returns its result. */
int __cdecl palette_find_color_wrapper(uint *palette, int first, int count, int r, int g, int b)
{
    /* note: as linked, this call goes to swe_GraphicFindColor, which is also this function's only caller
       (from its branch for no swe_graphic_color_table), so that branch recurses without end; the nearest-colour
       search with the same six parameters, palette_find_color below, is never called. */
    return swe_GraphicFindColor(palette, first, count, r, g, b);
}

/* Returns the index of the palette entry nearest to (r, g, b) among count entries from first; nothing calls it. */
int __cdecl palette_find_color(hal_rgba *palette, int first, int count, int r, int g, int b)
{
    int best_dist;
    int best;
    hal_rgba *entry;
    int i;
    int dr;
    int dg;
    int db;
    int dist;

    best_dist = 10000000;
    best = 0;
    entry = palette + first;
    for (i = 0; i < count; i++) {
        dr = r - entry->r;
        dg = g - entry->g;
        db = b - entry->b;
        /* the squared channel differences, weighted 3, 5 and 2, multiplied in the code's order */
        dist = dr * dr * 3 + dg * 5 * dg + db * db * 2;
        if (dist < best_dist) {
            best = i;
            best_dist = dist;
        }
        entry++;
    }
    return best + first;
}
