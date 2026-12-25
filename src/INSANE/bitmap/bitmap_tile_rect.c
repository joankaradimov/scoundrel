#include "rs3d_decls.h"

/* bitmap_tile_rect: fills a rectangle of an 8-bit bitmap with a repeated pattern, taken from another bitmap
   or from rows in memory. Only the second form is used: the gui's palette draws the colours outside its
   range with a pattern of 2 x 2 pixels. */

/* Fills a rectangle of an 8-bit bitmap with a region of another bitmap repeated in both directions: one call to
   bitmap_draw_line_pixels8 per row, with the source row cycling back every src_height rows. Nothing in this image
   calls it. */
void __cdecl bitmap_tile_rect(bitmap *dst_bitmap, bitmap_clip_rect *clip, int x, int y, int width, int height,
                              bitmap *src_bitmap, int src_x, int src_y, int src_width, int src_height)
{
    byte *src_row;      /* the source row drawn next */
    int wrap_count;     /* rows left to draw before the source starts over at its first row */
    int rows_left;      /* rows of the rectangle left to draw */
    byte *src_origin;   /* the region's first row */

    /* note: the source's rows are stepped by its width, which is a row's length in bytes only for 1-byte pixels
       (bitmap_create sets pitch = width * pixel_size); bitmap_draw_line_pixels8 draws 1-byte pixels and steps the
       destination's rows by its width too */
    src_row = src_bitmap->data + src_y * src_bitmap->width + src_x;
    wrap_count = src_height;
    rows_left = height;
    src_origin = src_row;
    while (rows_left--) {
        bitmap_draw_line_pixels8(dst_bitmap, clip, x, y, x + width - 1, y, src_width, src_row);
        if (--wrap_count == 0) {
            src_row = src_origin;
            wrap_count = src_height;
        } else {
            src_row += src_bitmap->width;
        }
        y++;
    }
}

/* Fills a rectangle of an 8-bit bitmap with a run of source rows repeated in both directions, taking the first row's
   address and the source pitch instead of a bitmap record; the pitch is also the length each row repeats at. */
void __cdecl bitmap_tile_rect_rows(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, int height,
                                   byte *src_row, int src_pitch, int src_height)
{
    int wrap_count;     /* rows left to draw before the source starts over at its first row */
    int rows_left;      /* rows of the rectangle left to draw */
    byte *src_origin;   /* the first source row */

    wrap_count = src_height;
    rows_left = height;
    src_origin = src_row;
    while (rows_left--) {
        bitmap_draw_line_pixels8(bitmap, clip, x, y, x + width - 1, y, src_pitch, src_row);
        if (--wrap_count == 0) {
            src_row = src_origin;
            wrap_count = src_height;
        } else {
            src_row += src_pitch;
        }
        y++;
    }
}
