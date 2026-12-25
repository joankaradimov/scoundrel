#include "rs3d_decls.h"

/* bitmap_draw_bevel_rect: INSANE's rectangle with bevelled edges, from which the gui draws the frames of its
   buttons, boxes, lists and menus; with the hilite and shadow colours exchanged it looks sunken instead of
   raised. */

/* Draws a bevelled rectangle, clipped to clip or, where that is NULL, to the bitmap: the face colour
   all over, then the hilite colour on the top row and the left column, then the shadow colour on the
   right column and the bottom row. The shadow is drawn last, so it has the corners they share. */
void __cdecl bitmap_draw_bevel_rect(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width,
                                    int height, uint hilite, uint face, uint shadow)
{
    bitmap_fill_rect(bitmap, clip, x, y, width, height, face);
    bitmap_fill_row(bitmap, clip, x, y, width, hilite);
    bitmap_fill_column(bitmap, clip, x, y, height, hilite);
    bitmap_fill_column(bitmap, clip, x + width - 1, y, height, shadow);
    bitmap_fill_row(bitmap, clip, x, y + height - 1, width, shadow);
}
