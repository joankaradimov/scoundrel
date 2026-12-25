#include "rs3d_decls.h"

/* bitmap_clear: fills a whole bitmap with one colour: a palette index for a palettised bitmap, else red,
   green, blue and alpha from the low byte up, packed into the bitmap's format. */

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Fills the whole bitmap with one colour. */
void __cdecl bitmap_clear(bitmap *bitmap, uint color)
{
    byte pixel[20];
    int pixel_count;
    byte *dst;

    if (bitmap->pitch <= 0) {
        return;
    }
    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        /* note: pitch is already in bytes (the blits step rows by it), so for more than one byte a
           pixel this size is too large */
        memory_fill(bitmap->data, (byte)color,
                    bitmap->pitch * bitmap->height * bitmap->bytes_per_pixel);
    } else {
        dst = bitmap->data;
        pixel_count = bitmap->width * bitmap->height;
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);
        bitmap_fill_pixels(dst, bitmap, pixel_count, pixel);
    }
}
