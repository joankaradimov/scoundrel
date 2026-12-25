#include "rs3d_decls.h"

/* bitmap_stretch_blit: the fast scaling of an image: it stretches a rectangle of one bitmap to a rectangle
   of another by repeating or leaving out pixels, without averaging, a destination row at a time. The two
   bitmaps have to have the same pixel size. swe_GraphicLoadImage uses it for an image that is not of its
   graphic's size where the graphic asks for the fast way; the others are scaled with bitmap_scale_8. */

/* Stretches a rectangle of src into dst: it draws one destination row at a time with bitmap_draw_line_pixels and steps the source row by src_height over height. */
void __cdecl bitmap_stretch_blit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, int width, int height, bitmap *src, int src_x, int src_y, int src_width, int src_height)
{
    byte *src_row;   /* the source row the next destination row is drawn from */
    int src_err;     /* the vertical step's error term: src_height gained per row drawn, height spent per source row stepped */
    int rows_left;   /* destination rows still to draw */

    src_row = src->data + src_y * src->pitch + src_x * src->bytes_per_pixel;
    src_err = -height;
    rows_left = height;
    while (rows_left--) {
        bitmap_draw_line_pixels(dst, clip, x, y, x + width - 1, y, src_width, src_row);
        src_err += src_height;
        while (src_err > 0) {
            src_err -= height;
            src_row += src->pitch;
        }
        y++;
    }
}
