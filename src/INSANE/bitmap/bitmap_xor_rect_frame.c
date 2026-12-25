#include "rs3d_decls.h"

/* bitmap_xor_rect_frame: the outline of a rectangle in exclusive-or, which the gui's text editor
   (gui_edit_draw) draws as its cursor where that stands outside the text. */

/* Exclusive-ors color into the four edges of a width-by-height rectangle: the top and bottom rows inset by one column, the full left and right columns. */
void __cdecl bitmap_xor_rect_frame(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color)
{
    /* note: the width is tested and the height never is: at a height of 0 or less the rows are drawn all the same,
       the bottom one above the top, and the columns get that height as it is. bitmap_xor_vline clips it and never
       tests the count it is left with, as its own comment says: at an x it keeps, a count left below 0 runs its
       loop, which stops only at zero, on past the bitmap, and given a clip rectangle every height below 0 is left
       below 0 */
    if (width > 2) {
        bitmap_xor_hline(bitmap, clip, x + 1, y, width - 2, color);
    }
    /* note: the left column is drawn at every width, 0 or less included */
    bitmap_xor_vline(bitmap, clip, x, y, height, color);
    if (width > 0) {
        /* note: at a width of 1 this is the left column again, and the second exclusive-or undoes the first */
        bitmap_xor_vline(bitmap, clip, x + width - 1, y, height, color);
    }
    if (width > 2) {
        /* note: at a height of 1 this is the top row again, and the second exclusive-or undoes the first */
        bitmap_xor_hline(bitmap, clip, x + 1, y + height - 1, width - 2, color);
    }
}
