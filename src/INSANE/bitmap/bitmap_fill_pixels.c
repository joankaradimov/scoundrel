#include "rs3d_decls.h"

/* bitmap_fill_pixels: repeats one pixel value, already in the bitmap's format, along a run of pixels; the
   fills of rows and rectangles end here, that of a whole bitmap where it has no palette, and the Blocky16
   decoder's fill of its reference frames. */

/* Writes count copies of the pixel value at pixel to dst, in the bitmap's bytes per pixel (1..4).
   A value whose bytes are all the same is a plain fill. */
void __cdecl bitmap_fill_pixels(void *dst, bitmap *bitmap, int count, byte *pixel)
{
    switch (bitmap->bytes_per_pixel) {
    case 1:
        memory_fill(dst, pixel[0], count);
        break;

    case 2:
        if (pixel[0] == pixel[1]) {
            memory_fill(dst, pixel[0], count * 2);
        } else {
            ushort *out = dst;

            while (count-- != 0) {
                *out++ = *(ushort *)pixel;
            }
        }
        break;

    case 3:
        if (pixel[0] == pixel[1] && pixel[2] == pixel[1]) {
            memory_fill(dst, pixel[0], count * 3);
        } else {
            byte *out = dst;

            while (count-- != 0) {
                *out++ = pixel[0];
                *out++ = pixel[1];
                *out++ = pixel[2];
            }
        }
        break;

    case 4:
        if (pixel[0] == pixel[1] && pixel[2] == pixel[1] && pixel[3] == pixel[1]) {
            memory_fill(dst, pixel[0], count * 4);
        } else {
            uint *out = dst;

            while (count-- != 0) {
                *out++ = *(uint *)pixel;
            }
        }
        break;
    }
}
