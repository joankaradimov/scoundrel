#include "rs3d_decls.h"

/* bitmap_blit: the copy of one bitmap into another, clipped, without blending: rows are copied as they are
   where the pixel formats are the same and converted where they differ, for an 8-bit source through a table
   of the destination's colours. bitmap_blit_table also takes a table of the caller's, as the Blocky16
   decoder and Sweet's animations have one for their 16-bit frames. */

/* Copies bitmap src into dst at (x, y), clipped to a rectangle of dst (all of dst when clip is NULL),
   as bitmap_blit_table does without a conversion table of the caller's. palette is for an 8-bit src
   that has none of its own. */
void __cdecl bitmap_blit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette)
{
    bitmap_blit_table(dst, clip, x, y, src, palette, NULL);
}

/* Blits src into dst at (x, y), clipped to a rectangle of dst (all of dst when clip is NULL): the
   rectangle is copied whole when the two formats match and converted row by row otherwise, with the
   caller's conversion table, with one built here for an 8-bit source when table is NULL, or without
   a table for any other source. A row that cannot be converted ends the blit. */
void __cdecl bitmap_blit_table(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src,
                               void *palette, void *table)
{
    byte palette_table[1024];
    bitmap_clip_rect clip_rect;
    int skip;
    int width;
    int height;
    int src_x;
    int src_y;
    int rows_left;
    byte *src_row;
    byte *dst_row;

    if (clip == NULL) {
        clip = &clip_rect;
        clip_rect.x = 0;
        clip_rect.y = 0;
        clip_rect.width = dst->width;
        clip_rect.height = dst->height;
    }

    src_x = 0;
    src_y = 0;
    width = src->width;
    height = src->height;

    skip = clip->x - x;
    if (skip > 0) {
        src_x += skip;
        width -= skip;
        x += skip;
    }
    skip = clip->y - y;
    if (skip > 0) {
        src_y += skip;
        height -= skip;
        y += skip;
    }
    if (x + width > clip->x + clip->width) {
        width = clip->x + clip->width - x;
    }
    if (y + height > clip->y + clip->height) {
        height = clip->y + clip->height - y;
    }
    if (width <= 0 || height <= 0) {
        return;
    }

    x *= dst->bytes_per_pixel;
    src_x *= src->bytes_per_pixel;
    dst_row = dst->data + dst->pitch * y + x;
    src_row = src->data + src->pitch * src_y + src_x;

    /* the shifts are compared only for formats 1 and 2 */
    if (src->bits_per_pixel == dst->bits_per_pixel && src->format == dst->format
        && ((src->format != 1 && src->format != 2)
            || (src->desc.rgb.red_shift == dst->desc.rgb.red_shift
                && src->desc.rgb.green_shift == dst->desc.rgb.green_shift
                && src->desc.rgb.blue_shift == dst->desc.rgb.blue_shift))) {
        memory_copy_rect(dst_row, src_row, 0, 0, 0, 0, width * dst->bytes_per_pixel, height,
                         dst->pitch, src->pitch);
        return;
    }

    if (table == NULL && src->bytes_per_pixel == 1) {
        /* note: the result is not tested: without any palette the table is used as it is, unset */
        bitmap_build_palette_table(src, dst, palette_table, palette);
        table = palette_table;
    }
    rows_left = height;
    while (rows_left-- != 0) {
        if (bitmap_convert_pixels(src_row, src, width, palette, dst_row, dst, table) != 0) {
            break;
        }
        dst_row += dst->pitch;
        src_row += src->pitch;
    }
}
