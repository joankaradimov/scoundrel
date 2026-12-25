#include "rs3d_decls.h"

/* bitmap_fill_rect: fills a rectangle of a bitmap with one colour, clipped and without blending; the windows
   and controls of the gui, the text and Sweet's objects paint their boxes with it. */

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Fills a width x height rectangle of a bitmap with one colour, clipped to the given rectangle or
   to the whole bitmap when it is NULL. */
void __cdecl bitmap_fill_rect(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width,
                              int height, uint color)
{
    byte pixel[20];
    int rows_left;
    byte *row;

    if (clip == NULL) {
        if (y < 0) {
            height += y;
            y = 0;
        }
        if (y + height > (int)bitmap->height) {
            height = bitmap->height - y;
        }
        if (x < 0) {
            width += x;
            x = 0;
        }
        if (x + width > (int)bitmap->width) {
            width = bitmap->width - x;
        }
    } else {
        if (y < clip->y) {
            height += y - clip->y;
            y = clip->y;
        }
        if (y + height > clip->y + clip->height) {
            height = clip->y + clip->height - y;
        }
        if (x < clip->x) {
            width += x - clip->x;
            x = clip->x;
        }
        if (x + width > clip->x + clip->width) {
            width = clip->x + clip->width - x;
        }
    }
    if (width <= 0 || height <= 0) {
        return;
    }

    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        pixel[0] = (byte)color;
    } else {
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);
    }
    row = bitmap->data + bitmap->pitch * y + x * bitmap->bytes_per_pixel;
    for (rows_left = height; rows_left > 0; rows_left--) {
        bitmap_fill_pixels(row, bitmap, width, pixel);
        row += bitmap->pitch;
    }
}
