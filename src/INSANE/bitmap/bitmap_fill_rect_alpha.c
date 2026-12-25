#include "rs3d_decls.h"

/* bitmap_fill_rect_alpha: fills a rectangle of a bitmap with one colour blended over what is there; Sweet
   draws the see-through backgrounds and borders of its objects with it. The products of colour and alpha
   come from bitmap_blend_table. A palettised bitmap cannot be blended and is filled with the solid colour. */

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Fills a width x height rectangle of a bitmap with one colour blended over what is there, through
   the 256x256 multiply table: alpha runs from 0 to 0xff, which leaves none of what is there. An 8-bit
   bitmap is filled opaque instead. */
void __cdecl bitmap_fill_rect_alpha(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width,
                                    int height, uint color, int alpha)
{
    byte pixel[20];
    byte *row;
    int rows_left;

    if (clip == NULL) {
        if (y < 0) {
            height += y;
            y = 0;
        }
        /* note: compared unsigned, unlike in bitmap_fill_rect: a rectangle that ends above the bitmap or
           left of it gets the bitmap's whole height or width here, not none */
        if ((uint)(y + height) > bitmap->height)
            height = bitmap->height - y;
        if (x < 0) {
            width += x;
            x = 0;
        }
        if ((uint)(x + width) > bitmap->width)
            width = bitmap->width - x;
    } else {
        if (y < clip->y) {
            height += y - clip->y;
            y = clip->y;
        }
        if (y + height > clip->y + clip->height)
            height = clip->y + clip->height - y;
        if (x < clip->x) {
            width += x - clip->x;
            x = clip->x;
        }
        if (x + width > clip->x + clip->width)
            width = clip->x + clip->width - x;
    }
    if (width <= 0 || height <= 0)
        return;

    if (bitmap->format == BITMAP_FORMAT_PALETTE)
        pixel[0] = (byte)color;
    else
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);

    row = bitmap->data + bitmap->pitch * y + x * bitmap->bytes_per_pixel;
    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        for (rows_left = height; rows_left > 0; rows_left--) {
            bitmap_fill_pixels(row, bitmap, width, pixel);
            row += bitmap->pitch;
        }
    } else {
        int red = color & 0xff;
        int green = (color >> 8) & 0xff;
        int blue = (color >> 16) & 0xff;
        byte *color_scale = bitmap_blend_table[alpha];
        byte *dst_scale = bitmap_blend_table[0xff - alpha];
        /* the bitmap's own pixels are R, G, B, A bytes: blend in place, without the row buffer */
        int is_rgba = bitmap->format == 2 && bitmap->bytes_per_pixel == 4 && bitmap->desc.rgba.red_shift == 0 &&
                      bitmap->desc.rgba.green_shift == 8 && bitmap->desc.rgba.blue_shift == 16;
        byte *row_pixels = bitmap_fill_rect_alpha_row;
        byte *at;
        int cols_left;

        red = color_scale[red];
        green = color_scale[green];
        blue = color_scale[blue];
        for (rows_left = height; rows_left > 0; rows_left--) {
            if (is_rgba)
                row_pixels = row;
            else if (bitmap_unpack_pixels(row, bitmap, width, NULL, row_pixels) != 0)
                return;

            at = row_pixels;
            for (cols_left = width; cols_left > 0; cols_left--) {
                *at = (byte)(red + dst_scale[*at]);
                at++;
                *at = (byte)(green + dst_scale[*at]);
                at++;
                *at = (byte)(blue + dst_scale[*at]);
                at += 2;
            }

            if (!is_rgba && bitmap_pack_pixels(row, bitmap, width, NULL, row_pixels) != 0)
                return;
            row += bitmap->pitch;
        }
    }
}
