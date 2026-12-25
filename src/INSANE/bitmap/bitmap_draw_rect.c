#include "rs3d_decls.h"

/* bitmap_draw_rect: draws the outline of a rectangle, one pixel wide, into a bitmap. */

/* Draws the one-pixel outline of a width x height rectangle whose top left corner is (x, y), clipped
   to clip, or to the whole bitmap when clip is NULL. */
void __cdecl bitmap_draw_rect(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color)
{
    bitmap_fill_row(bitmap, clip, x, y, width, color);
    bitmap_fill_column(bitmap, clip, x, y, height, color);
    bitmap_fill_column(bitmap, clip, x + width - 1, y, height, color);
    bitmap_fill_row(bitmap, clip, x, y + height - 1, width, color);
}
