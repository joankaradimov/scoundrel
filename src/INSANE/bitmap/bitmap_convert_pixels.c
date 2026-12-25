#include "rs3d_decls.h"

/* bitmap_convert_pixels: the conversion of pixels between the formats a bitmap can have, which the blits and
   fills are built on. Pixels of the same format are copied, and 8-bit and 16-bit ones can go through a table
   of the caller's; all else goes through one common form, four bytes a pixel in the order red, green, blue,
   alpha: bitmap_unpack_pixels makes it from a bitmap's pixels and bitmap_pack_pixels turns it into them,
   with bitmap_convert_asm for the common 16-bit formats. Pixels are never converted to palette indexes. */

/* the most pixels converted at once where no table does it: the length of a row of bitmap_convert_rows */
#ifndef CONVERT_CHUNK
#define CONVERT_CHUNK 1280
#endif
#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Fills table with the 256 colours of an 8-bit source's palette (its own, or else the one given) in
   the destination's pixel format; -1 when the source is not 8-bit paletted, the destination is
   paletted, or there is no palette. */
int __cdecl bitmap_build_palette_table(bitmap *src, bitmap *dst, void *table, void *palette)
{
    if (src->format == BITMAP_FORMAT_PALETTE && src->bytes_per_pixel == 1 && dst->format != BITMAP_FORMAT_PALETTE) {
        uint *colors = src->desc.palette.colors ? src->desc.palette.colors : palette;

        if (colors == NULL) {
            return -1;
        }
        bitmap_pack_pixels(table, dst, 256, NULL, colors);
        return 0;
    }
    return -1;
}

/* Converts count pixels from one bitmap's pixel format to another's: a copy where the two are the
   same, a lookup where the caller has a table for an 8-bit paletted or a 16-bit source, else through
   32-bit pixels, a chunk at a time. Returns 0, or -1 for a format it cannot convert or a paletted
   source without a palette. */
int __cdecl bitmap_convert_pixels(void *src, bitmap *src_bitmap, int count, void *palette, void *dst,
                                  bitmap *dst_bitmap, void *table)
{
    int src_is_rgba32;
    int dst_is_rgba32;
    int chunk;

    if (src_bitmap->bits_per_pixel == dst_bitmap->bits_per_pixel &&
        src_bitmap->format == dst_bitmap->format &&
        ((src_bitmap->format != 1 && src_bitmap->format != 2) ||
         (src_bitmap->desc.rgb.red_shift == dst_bitmap->desc.rgb.red_shift &&
          src_bitmap->desc.rgb.green_shift == dst_bitmap->desc.rgb.green_shift &&
          src_bitmap->desc.rgb.blue_shift == dst_bitmap->desc.rgb.blue_shift))) {
        rogue_memory_Copy(dst, src, count * dst_bitmap->bytes_per_pixel);
        return 0;
    }
    if (table != NULL && src_bitmap->format == BITMAP_FORMAT_PALETTE && src_bitmap->bytes_per_pixel == 1) {
        bitmap_map_pixels8(dst, src, count, dst_bitmap->bytes_per_pixel, table);
        return 0;
    }
    if (table != NULL && src_bitmap->bytes_per_pixel == 2 && dst_bitmap->format != BITMAP_FORMAT_PALETTE) {
        bitmap_map_pixels16(dst, src, count, dst_bitmap->bytes_per_pixel, table);
        return 0;
    }

    src_is_rgba32 = src_bitmap->format == 2 && src_bitmap->bytes_per_pixel == 4 &&
                    src_bitmap->desc.rgba.red_shift == 0 && src_bitmap->desc.rgba.green_shift == 8 &&
                    src_bitmap->desc.rgba.blue_shift == 16;
    dst_is_rgba32 = dst_bitmap->format == 2 && dst_bitmap->bytes_per_pixel == 4 &&
                    dst_bitmap->desc.rgba.red_shift == 0 && dst_bitmap->desc.rgba.green_shift == 8 &&
                    dst_bitmap->desc.rgba.blue_shift == 16;

    chunk = count < CONVERT_CHUNK ? count : CONVERT_CHUNK;
    while (chunk > 0) {
        if (src_is_rgba32) {
            if (bitmap_pack_pixels(dst, dst_bitmap, chunk, palette, src) != 0) {
                return -1;
            }
        } else if (dst_is_rgba32) {
            if (bitmap_unpack_pixels(src, src_bitmap, chunk, palette, dst) != 0) {
                return -1;
            }
        } else {
            uint row;

            bitmap_convert_toggle++;
            row = bitmap_convert_toggle & 1;
            if (bitmap_unpack_pixels(src, src_bitmap, chunk, palette, bitmap_convert_rows[row]) != 0) {
                return -1;
            }
            if (bitmap_pack_pixels(dst, dst_bitmap, chunk, palette, bitmap_convert_rows[row]) != 0) {
                return -1;
            }
        }
        count -= chunk;
        src = (byte *)src + chunk * src_bitmap->bytes_per_pixel;
        dst = (byte *)dst + chunk * dst_bitmap->bytes_per_pixel;
        chunk = count < CONVERT_CHUNK ? count : CONVERT_CHUNK;
    }
    return 0;
}

/* Unpacks count pixels of the bitmap's format into four bytes each: red, green, blue, then 0xff
   (format 1, but 0 for the 16-bit layout with red in the low bits) or alpha (format 2); a paletted
   source gives the entries of its own palette, or else of the one given. Returns 0, or -1 where there
   is no palette or the format or pixel size is none it reads. */
int __cdecl bitmap_unpack_pixels(void *src, bitmap *bitmap, int count, void *palette, void *rgba)
{
    uint pixel;

    /* note: these three unpack two pixels more than count where it is 0 or 1 */
    if (bitmap->format == 1 && bitmap->bytes_per_pixel == 2) {
        if (bitmap->desc.rgb.red_shift == 10 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 0) {
            bitmap_unpack_555(rgba, src, count);
            return 0;
        }
        if (bitmap->desc.rgb.red_shift == 0 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 11) {
            /* note: leaves the fourth byte of each pixel 0, not 0xff */
            bitmap_unpack_bgr565(rgba, src, count);
            return 0;
        }
        if (bitmap->desc.rgb.red_shift == 11 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 0) {
            bitmap_unpack_565(rgba, src, count);
            return 0;
        }
    }

    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        uint *colors = bitmap->desc.palette.colors ? bitmap->desc.palette.colors : palette;

        if (colors == NULL) {
            return -1;
        }
        bitmap_map_pixels8(rgba, src, count, 4, colors);
        return 0;
    }
    if (bitmap->format == 1) {
        byte *out = rgba;
        byte red_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.red_bits];
        byte green_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.green_bits];
        byte blue_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.blue_bits];
        char red_shift = (char)bitmap->desc.rgb.red_shift;
        char green_shift = (char)bitmap->desc.rgb.green_shift;
        char blue_shift = (char)bitmap->desc.rgb.blue_shift;
        char red_loss = (char)bitmap->desc.rgb.red_loss;
        char green_loss = (char)bitmap->desc.rgb.green_loss;
        char blue_loss = (char)bitmap->desc.rgb.blue_loss;
        int pixels_left;

        if (bitmap->bytes_per_pixel == 2) {
            ushort *src16 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *src16++;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = 0xff;
            }
            return 0;
        }
        if (bitmap->bytes_per_pixel == 3) {
            byte *src24 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *(uint *)src24 & 0xffffff;
                src24 += 3;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = 0xff;
            }
            return 0;
        }
        if (bitmap->bytes_per_pixel == 4) {
            uint *src32 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *src32++;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = 0xff;
            }
            return 0;
        }
        return -1;
    }
    if (bitmap->format == 2) {
        byte *out = rgba;
        byte red_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.red_bits];
        byte green_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.green_bits];
        byte blue_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.blue_bits];
        byte alpha_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.alpha_bits];
        char red_shift = (char)bitmap->desc.rgba.red_shift;
        char green_shift = (char)bitmap->desc.rgba.green_shift;
        char blue_shift = (char)bitmap->desc.rgba.blue_shift;
        char alpha_shift = (char)bitmap->desc.rgba.alpha_shift;
        char red_loss = (char)bitmap->desc.rgba.red_loss;
        char green_loss = (char)bitmap->desc.rgba.green_loss;
        char blue_loss = (char)bitmap->desc.rgba.blue_loss;
        char alpha_loss = (char)bitmap->desc.rgba.alpha_loss;
        int pixels_left;

        if (bitmap->bytes_per_pixel == 2) {
            ushort *src16 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *src16++;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = (byte)(((pixel >> alpha_shift) << alpha_loss) & alpha_mask);
            }
            return 0;
        }
        if (bitmap->bytes_per_pixel == 3) {
            byte *src24 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *(uint *)src24 & 0xffffff;
                src24 += 3;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = (byte)(((pixel >> alpha_shift) << alpha_loss) & alpha_mask);
            }
            return 0;
        }
        if (bitmap->bytes_per_pixel == 4) {
            uint *src32 = src;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel = *src32++;
                *out++ = (byte)(((pixel >> red_shift) << red_loss) & red_mask);
                *out++ = (byte)(((pixel >> green_shift) << green_loss) & green_mask);
                *out++ = (byte)(((pixel >> blue_shift) << blue_loss) & blue_mask);
                *out++ = (byte)(((pixel >> alpha_shift) << alpha_loss) & alpha_mask);
            }
            return 0;
        }
        return -1;
    }
    return -1;
}

/* Packs count pixels of four bytes each (red, green, blue, alpha) into the bitmap's format. Returns 0,
   or -1 for a format or a pixel size it does not write, a paletted bitmap too. */
int __cdecl bitmap_pack_pixels(void *dst, bitmap *bitmap, int count, void *palette, void *rgba)
{
    union {
        uint value;
        byte bytes[4];
    } pixel;

    /* note: these three pack two pixels more than count where it is 0 or 1 */
    if (bitmap->format == 1 && bitmap->bytes_per_pixel == 2) {
        if (bitmap->desc.rgb.red_shift == 10 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 0) {
            bitmap_pack_555(dst, rgba, count);
            return 0;
        }
        if (bitmap->desc.rgb.red_shift == 0 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 11) {
            bitmap_pack_bgr565(dst, rgba, count);
            return 0;
        }
        if (bitmap->desc.rgb.red_shift == 11 && bitmap->desc.rgb.green_shift == 5 && bitmap->desc.rgb.blue_shift == 0) {
            bitmap_pack_565(dst, rgba, count);
            return 0;
        }
    }

    if (bitmap->format == 1) {
        byte *in = rgba;
        byte red_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.red_bits];
        byte green_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.green_bits];
        byte blue_mask = (byte)bitmap_bit_masks[bitmap->desc.rgb.blue_bits];
        char red_shift = (char)bitmap->desc.rgb.red_shift;
        char green_shift = (char)bitmap->desc.rgb.green_shift;
        char blue_shift = (char)bitmap->desc.rgb.blue_shift;
        char red_loss = (char)bitmap->desc.rgb.red_loss;
        char green_loss = (char)bitmap->desc.rgb.green_loss;
        char blue_loss = (char)bitmap->desc.rgb.blue_loss;
        int pixels_left;

        if (bitmap->bytes_per_pixel == 1) {
            byte *dst8 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                *dst8++ = (byte)((((in[0] & red_mask) << red_shift) >> red_loss) |
                                 (((in[1] & green_mask) << green_shift) >> green_loss) |
                                 (((in[2] & blue_mask) << blue_shift) >> blue_loss));
                in += 4;
            }
        } else if (bitmap->bytes_per_pixel == 2) {
            ushort *dst16 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                *dst16++ = (ushort)((((in[0] & red_mask) << red_shift) >> red_loss) |
                                    (((in[1] & green_mask) << green_shift) >> green_loss) |
                                    (((in[2] & blue_mask) << blue_shift) >> blue_loss));
                in += 4;
            }
        } else if (bitmap->bytes_per_pixel == 3) {
            byte *dst24 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel.value = (((uint)(in[0] & red_mask) << red_shift) >> red_loss) |
                              (((uint)(in[1] & green_mask) << green_shift) >> green_loss) |
                              (((uint)(in[2] & blue_mask) << blue_shift) >> blue_loss);
                in += 4;
                *dst24++ = pixel.bytes[0];
                *dst24++ = pixel.bytes[1];
                *dst24++ = pixel.bytes[2];
            }
        } else if (bitmap->bytes_per_pixel == 4) {
            uint *dst32 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                *dst32++ = (((uint)(in[0] & red_mask) << red_shift) >> red_loss) |
                           (((uint)(in[1] & green_mask) << green_shift) >> green_loss) |
                           (((uint)(in[2] & blue_mask) << blue_shift) >> blue_loss);
                in += 4;
            }
        } else {
            return -1;
        }
        return 0;
    }
    if (bitmap->format == 2) {
        byte *in = rgba;
        byte red_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.red_bits];
        byte green_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.green_bits];
        byte blue_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.blue_bits];
        byte alpha_mask = (byte)bitmap_bit_masks[bitmap->desc.rgba.alpha_bits];
        char red_shift = (char)bitmap->desc.rgba.red_shift;
        char green_shift = (char)bitmap->desc.rgba.green_shift;
        char blue_shift = (char)bitmap->desc.rgba.blue_shift;
        char alpha_shift = (char)bitmap->desc.rgba.alpha_shift;
        char red_loss = (char)bitmap->desc.rgba.red_loss;
        char green_loss = (char)bitmap->desc.rgba.green_loss;
        char blue_loss = (char)bitmap->desc.rgba.blue_loss;
        char alpha_loss = (char)bitmap->desc.rgba.alpha_loss;
        int pixels_left;

        if (bitmap->bytes_per_pixel == 2) {
            ushort *dst16 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                *dst16++ = (ushort)((((in[0] & red_mask) << red_shift) >> red_loss) |
                                    (((in[1] & green_mask) << green_shift) >> green_loss) |
                                    (((in[2] & blue_mask) << blue_shift) >> blue_loss) |
                                    (((in[3] & alpha_mask) << alpha_shift) >> alpha_loss));
                in += 4;
            }
        } else if (bitmap->bytes_per_pixel == 3) {
            byte *dst24 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                pixel.value = (((uint)(in[0] & red_mask) << red_shift) >> red_loss) |
                              (((uint)(in[1] & green_mask) << green_shift) >> green_loss) |
                              (((uint)(in[2] & blue_mask) << blue_shift) >> blue_loss) |
                              (((uint)(in[3] & alpha_mask) << alpha_shift) >> alpha_loss);
                in += 4;
                *dst24++ = pixel.bytes[0];
                *dst24++ = pixel.bytes[1];
                *dst24++ = pixel.bytes[2];
            }
        } else if (bitmap->bytes_per_pixel == 4) {
            uint *dst32 = dst;

            pixels_left = count;
            while (pixels_left-- != 0) {
                *dst32++ = (((uint)(in[0] & red_mask) << red_shift) >> red_loss) |
                           (((uint)(in[1] & green_mask) << green_shift) >> green_loss) |
                           (((uint)(in[2] & blue_mask) << blue_shift) >> blue_loss) |
                           (((uint)(in[3] & alpha_mask) << alpha_shift) >> alpha_loss);
                in += 4;
            }
        } else {
            return -1;
        }
        return 0;
    }
    return -1;
}
