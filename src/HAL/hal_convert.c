#include "rs3d_decls.h"

/* hal_convert: the converters that turn a texture's image into the pixel layout the graphics card wants, for
   the Direct3D and the Glide back end, which pick one by the image's format and the card's. A 4-bit or 8-bit
   "value" image has one brightness a pixel, which goes to red, green and blue alike in a packed pixel; the
   other sources are palette indices, ARGB1555, RGB and RGBA. The alpha comes from the image, its palette, a
   separate map (hal_alpha_src, which may be smaller than the image) or a colour key, whose pixels become
   transparent. hal_invert_alpha has most of them complement it, for a Direct3D device that can only blend
   the other way round. The source may be smaller than the destination; some converters then fill the rest by
   repeating each row's last pixel and the last row. */

/* Sets the flag the converters read to decide whether to complement the alpha they write. */
void __fastcall hal_SetInvertAlpha(byte invert)
{
    hal_invert_alpha = invert;
}

/* Returns a new width x height map of one alpha byte a pixel, made from a smaller 8-bit map (4-bit
   with bit 0 of flags) by repeating each of its pixels 1 << shift times in each direction. The
   caller frees the map. */
uchar * __fastcall hal_ExpandAlphaMap(uchar *src, ushort width, ushort height, uint shift, uint flags)
{
    uint w = width;
    uint h = height;
    uchar *map;
    uchar *dst;
    uint scale;
    uint x;
    uint y;
    uint i;
    byte a;

    map = gsys_malloc(h * w, 0);
    dst = map;
    scale = 1 << shift;
    if (flags & 1) {
        for (y = 0; y < h; y += scale) {
            for (x = 0; x < w; x += scale * 2) {
                a = *src >> 4;
                a |= a << 4;
                memset(dst, a, scale);
                dst += scale;
                a = *src++ & 0xf;
                a |= a << 4;
                memset(dst, a, scale);
                dst += scale;
            }
            for (i = scale - 1; i != 0; i--) {
                memcpy(dst, dst - w, w);
                dst += w;
            }
        }
    } else {
        for (y = 0; y < h; y += scale) {
            for (x = 0; x < w; x += scale) {
                a = *src++;
                memset(dst, a, scale);
                dst += scale;
            }
            for (i = scale - 1; i != 0; i--) {
                memcpy(dst, dst - w, w);
                dst += w;
            }
        }
    }
    return map;
}

/* Expands a 4-bit image to one byte a pixel, each nibble replicated into both halves of its byte. With
   a colour key the byte's high nibble is an alpha instead: 0 where the pixel is the key, 0xf
   elsewhere. Without one, bit 2 of flags has every second pixel's byte complemented when
   hal_invert_alpha is set. Bit 3 of flags with a colour key or bit 2 selects two bytes a pixel, the
   value and an alpha: 0 for the key and 0xff elsewhere, or, with bit 2, the value again,
   complemented when hal_invert_alpha is set. Returns the destination past the rows it wrote. */
void * __fastcall hal_Expand4BitTo8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags)
{
    ushort row_width = (src_width + 1) & 0xfffe;
    byte *dst = dest;
    uint x;
    uint y;
    byte value;
    byte key;

    if (flags & 8) {
        if (colorkey != NULL) {
            key = colorkey->r >> 4;
            for (y = 0; y < src_height; y++) {
                for (x = 0; x < row_width; x += 2) {
                    value = *src >> 4;
                    *dst++ = value << 4 | value;
                    *dst++ = value != key ? 0xff : 0;
                    value = *src++ & 0xf;
                    *dst++ = value << 4 | value;
                    *dst++ = value != key ? 0xff : 0;
                }
                dst += (dest_width - row_width) * 2;
            }
        } else if (flags & 4) {
            for (y = 0; y < src_height; y++) {
                for (x = 0; x < row_width; x += 2) {
                    value = *src >> 4;
                    *dst++ = value << 4 | value;
                    value = value << 4 | value;
                    *dst++ = hal_invert_alpha ? 0xff - value : value;
                    value = *src++ & 0xf;
                    *dst++ = value << 4 | value;
                    value = value << 4 | value;
                    *dst++ = hal_invert_alpha ? 0xff - value : value;
                }
                dst += (dest_width - row_width) * 2;
            }
        } else {
            /* no colour key and no bit 2: there is no alpha to write, so one byte a pixel */
            for (y = 0; y < src_height; y++) {
                for (x = 0; x < row_width; x += 2) {
                    value = *src >> 4;
                    *dst++ = value << 4 | value;
                    value = *src++ & 0xf;
                    *dst++ = value << 4 | value;
                }
                dst += dest_width - row_width;
            }
        }
    } else if (colorkey != NULL) {
        key = colorkey->r >> 4;
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                value = *src >> 4;
                *dst++ = (value != key ? 0xf0 : 0) | value;
                value = *src++ & 0xf;
                *dst++ = (value != key ? 0xf0 : 0) | value;
            }
            dst += dest_width - row_width;
        }
    } else if (flags & 4) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                value = *src >> 4;
                *dst++ = value << 4 | value;
                value = *src++ & 0xf;
                value = value << 4 | value;
                *dst++ = hal_invert_alpha ? 0xff - value : value;
            }
            dst += dest_width - row_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                value = *src >> 4;
                *dst++ = value << 4 | value;
                value = *src++ & 0xf;
                *dst++ = value << 4 | value;
            }
            dst += dest_width - row_width;
        }
    }
    return dst;
}

/* Expands a 4-bit value image and a separate alpha map to a value byte and an alpha byte a pixel.
   Returns the destination past the rows it wrote. */
void * __fastcall hal_Expand4BitToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src)
{
    ushort row_width;
    byte *dst = dest;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;
    byte value;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    row_width = (src_width + 1) & 0xfffe;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x += 2) {
            value = *src >> 4;
            *dst++ = value << 4 | value;
            *dst++ = *alpha++;
            value = *src++ & 0xf;
            *dst++ = value << 4 | value;
            *dst++ = *alpha++;
        }
        dst += (dest_width - row_width) * 2;
    }
    gsys_free(amap);
    return dst;
}

/* Packs a 4-bit value image and a separate alpha map into one 16-bit word a pixel: the value goes to
   r, g and b, each channel narrowed to its width and moved to its shift. Returns the destination
   past the rows it wrote. */
void * __fastcall hal_Expand4BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height,
        byte r_shift, byte r_bits, byte g_shift, byte g_bits,
        byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags,
        hal_alpha_src *alpha_src)
{
    ushort row_width;
    ushort *dst = dest;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;
    byte value;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    row_width = (src_width + 1) & 0xfffe;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x += 2) {
            value = *src >> 4;
            value |= value << 4;
            *dst++ = (ushort)(((uint)*alpha++ >> (8 - a_bits)) << a_shift
                    | ((uint)value >> (8 - b_bits)) << b_shift
                    | ((uint)value >> (8 - g_bits)) << g_shift
                    | ((uint)value >> (8 - r_bits)) << r_shift);
            value = *src++ & 0xf;
            value |= value << 4;
            *dst++ = (ushort)(((uint)*alpha++ >> (8 - a_bits)) << a_shift
                    | ((uint)value >> (8 - b_bits)) << b_shift
                    | ((uint)value >> (8 - g_bits)) << g_shift
                    | ((uint)value >> (8 - r_bits)) << r_shift);
        }
        dst += dest_width - row_width;
    }
    gsys_free(amap);
    return dst;
}

/* Packs a 4-bit value image and a separate alpha map into one 32-bit word a pixel: the value goes to
   r, g and b, each channel narrowed to its width and moved to its shift. Returns the destination
   past the rows it wrote. */
void * __fastcall hal_Expand4BitToPacked32(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height,
        byte r_shift, byte r_bits, byte g_shift, byte g_bits,
        byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags,
        hal_alpha_src *alpha_src)
{
    ushort row_width;
    uint *dst = dest;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;
    byte value;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    row_width = (src_width + 1) & 0xfffe;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x += 2) {
            value = *src >> 4;
            value |= value << 4;
            *dst++ = ((uint)*alpha++ >> (8 - a_bits)) << a_shift
                    | ((uint)value >> (8 - b_bits)) << b_shift
                    | ((uint)value >> (8 - g_bits)) << g_shift
                    | ((uint)value >> (8 - r_bits)) << r_shift;
            value = *src++ & 0xf;
            value |= value << 4;
            *dst++ = ((uint)*alpha++ >> (8 - a_bits)) << a_shift
                    | ((uint)value >> (8 - b_bits)) << b_shift
                    | ((uint)value >> (8 - g_bits)) << g_shift
                    | ((uint)value >> (8 - r_bits)) << r_shift;
        }
        dst += dest_width - row_width;
    }
    gsys_free(amap);
    return dst;
}

/* Writes a 4-bit value image to a 4-bit destination: the packed nibbles as they are, or, with a
   colour key, one byte a pixel whose high nibble is 0 where the pixel is the key and 0xf
   elsewhere, or, with bit 2 of flags, one byte a pixel with every second one complemented when
   hal_invert_alpha is set; only that form pads the surface with its last pixels and its last row.
   Returns the destination past the rows it wrote. */
void * __fastcall hal_Expand4BitTo4Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags)
{
    ushort row_width = (src_width + 1) & 0xfffe;
    byte *dst = dest;
    byte *last_row;
    uint x;
    uint y;
    byte value;
    byte key;
    byte pad;

    if (colorkey != NULL) {
        key = colorkey->r >> 4;
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                value = *src >> 4;
                *dst++ = (value != key ? 0xf0 : 0) | value;
                value = *src++ & 0xf;
                *dst++ = (value != key ? 0xf0 : 0) | value;
            }
            dst += dest_width - row_width;
        }
    } else if (flags & 4) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                value = *src >> 4;
                *dst++ = value << 4 | value;
                value = *src++ & 0xf;
                value = value << 4 | value;
                *dst++ = hal_invert_alpha ? 0xff - value : value;
            }
            pad = dst[-1];
            if (x < dest_width) {
                memset(dst, pad, dest_width - x);
                dst += dest_width - x;
            }
        }
        last_row = dst - dest_width;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width);
            dst += dest_width;
        }
    } else {
        /* note: the rows follow each other, dest_width is not used */
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                *dst++ = *src++;
            }
        }
    }
    return dst;
}

/* Writes an 8-bit value image to a 4-bit destination, keeping each value's high nibble: two pixels a
   byte, or, with a colour key, one byte a pixel whose high nibble is 0 where the pixel is the key
   and 0xf elsewhere, or, with bit 2 of flags, one byte a pixel with every second one complemented
   when hal_invert_alpha is set. Returns the destination past the rows it wrote. */
void * __fastcall hal_Convert8BitTo4Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags)
{
    byte *dst = dest;
    uint x;
    uint y;
    byte value;
    byte key;

    if (colorkey != NULL) {
        key = colorkey->r >> 4;
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x += 2) {
                value = *src++ >> 4;
                *dst++ = (value != key ? 0xf0 : 0) | value;
                value = *src++ >> 4;
                *dst++ = (value != key ? 0xf0 : 0) | value;
            }
            dst += dest_width - src_width;
        }
    } else if (flags & 4) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x += 2) {
                value = *src++ >> 4;
                *dst++ = value << 4 | value;
                value = *src++ >> 4;
                /* note: complemented, the low nibble is always 0xf */
                *dst++ = (hal_invert_alpha ? 0xff - (value << 4) : value << 4) | value;
            }
            dst += dest_width - src_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x += 2) {
                *dst++ = src[0] >> 4 | (src[1] & 0xf0);
                src += 2;
            }
            dst += (dest_width - src_width) >> 1;
        }
    }
    return dst;
}

/* Expands 4-bit palette indices to one byte a pixel, or, with a colour key, to an index byte and an
   alpha byte, 0 where the index's palette entry is the key and 0xff elsewhere. Returns the
   destination past the rows it wrote. */
void * __fastcall hal_ExpandIndex4To8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgb *palette, hal_rgba *colorkey)
{
    ushort row_width = (src_width + 1) & 0xfffe;
    byte *dst = dest;
    hal_rgb *entry;
    uint x;
    uint y;
    byte index;

    if (colorkey == NULL) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                *dst++ = *src >> 4;
                *dst++ = *src++ & 0xf;
            }
            dst += dest_width - row_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                index = *src >> 4;
                *dst++ = index;
                entry = &palette[index];
                *dst++ = entry->r == colorkey->r && entry->g == colorkey->g && entry->b == colorkey->b
                        ? 0 : 0xff;
                index = *src++ & 0xf;
                *dst++ = index;
                entry = &palette[index];
                *dst++ = entry->r == colorkey->r && entry->g == colorkey->g && entry->b == colorkey->b
                        ? 0 : 0xff;
            }
            dst += (dest_width - row_width) * 2;
        }
    }
    return dst;
}

/* Copies 4-bit palette indices to a 4-bit destination, exchanging the two pixels of each byte when
   asked; the palette is not used. Returns the destination past the rows it wrote. */
void * __fastcall hal_ExpandIndex4ToIndex4(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgb *palette, byte swap_nibbles)
{
    ushort row_width = (src_width + 1) & 0xfffe;
    byte *dst = dest;
    uint x;
    uint y;

    if (swap_nibbles) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                *dst++ = *src >> 4 | *src << 4;
                src++;
            }
            dst += (dest_width - row_width) >> 1;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < row_width; x += 2) {
                *dst++ = *src++;
            }
            dst += (dest_width - row_width) >> 1;
        }
    }
    return dst;
}

/* Expands 4-bit palette indices to an index byte and an alpha byte a pixel, the alpha the palette
   entry's, complemented when hal_invert_alpha is set, then pads the surface with each row's last
   pixel and with the last row. Returns the destination past the surface. */
void * __fastcall hal_ExpandIndex4ToIndexAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *palette, uint flags)
{
    ushort row_width = (src_width + 1) & 0xfffe;
    byte *dst = dest;
    byte *last_row;
    uint x;
    uint y;
    byte index;
    byte pad_index;
    byte pad_alpha;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x += 2) {
            index = *src >> 4;
            *dst++ = index;
            *dst++ = hal_invert_alpha ? 0xff - palette[index].a : palette[index].a;
            index = *src++ & 0xf;
            *dst++ = index;
            *dst++ = hal_invert_alpha ? 0xff - palette[index].a : palette[index].a;
        }
        pad_index = dst[-2];
        pad_alpha = dst[-1];
        for (; x < dest_width; x++) {
            *dst++ = pad_index;
            *dst++ = pad_alpha;
        }
    }
    last_row = dst - dest_width * 2;
    for (; y < dest_height; y++) {
        memcpy(dst, last_row, dest_width * 2);
        dst += dest_width * 2;
    }
    return dst;
}

/* Writes 8-bit palette indices as an index byte and an alpha byte a pixel, the alpha the palette
   entry's, complemented when hal_invert_alpha is set, then pads the surface with each row's last
   pixel and with the last row. Returns the destination past the surface. */
void * __fastcall hal_ConvertIndex8ToIndexAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *palette, uint flags)
{
    byte *dst = dest;
    byte *last_row;
    uint x;
    uint y;
    byte pad_index;
    byte pad_alpha;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            *dst++ = *src;
            *dst++ = hal_invert_alpha ? 0xff - palette[*src].a : palette[*src].a;
            src++;
        }
        pad_index = src[-1];
        pad_alpha = dst[-1];
        for (; x < dest_width; x++) {
            *dst++ = pad_index;
            *dst++ = pad_alpha;
        }
    }
    last_row = dst - dest_width * 2;
    for (; y < dest_height; y++) {
        memcpy(dst, last_row, dest_width * 2);
        dst += dest_width * 2;
    }
    return dst;
}

/* Copies 8-bit palette indices one byte a pixel, or, with a colour key, writes an index byte and an
   alpha byte, 0 where the index's palette entry is the key and 0xff elsewhere; then pads the
   surface with each row's last pixel and with the last row. Returns the destination past the
   surface. */
void * __fastcall hal_ConvertIndex8To8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgb *palette, hal_rgba *colorkey)
{
    byte *dst = dest;
    byte *last_row;
    hal_rgb *entry;
    uint x;
    uint y;
    byte index;
    byte pad;

    if (colorkey == NULL) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                *dst++ = *src++;
            }
            pad = src[-1];
            if (x < dest_width) {
                memset(dst, pad, dest_width - x);
                dst += dest_width - x;
            }
        }
        last_row = dst - dest_width;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width);
            dst += dest_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                index = *src++;
                *dst++ = index;
                entry = &palette[index];
                *dst++ = entry->r == colorkey->r && entry->g == colorkey->g && entry->b == colorkey->b
                        ? 0 : 0xff;
            }
            /* note: index is not set where src_width is 0 */
            pad = dst[-1];
            for (; x < dest_width; x++) {
                *dst++ = index;
                *dst++ = pad;
            }
        }
        last_row = dst - dest_width * 2;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width * 2);
            dst += dest_width * 2;
        }
    }
    return dst;
}

/* Exchanges the two nibbles of each pixel, a 4-bit value above a 4-bit alpha in the source, the alpha
   above in the destination and complemented when hal_invert_alpha is set, then pads the surface
   with each row's last pixel and with the last row. Returns the destination past the surface. */
void * __fastcall hal_Convert4BitAlphaToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags)
{
    byte *dst = dest;
    byte *last_row;
    uint x;
    uint y;
    byte pixel;
    byte pad;

    if (hal_invert_alpha) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                pixel = *src++ ^ 0xf;
                *dst++ = pixel >> 4 | pixel << 4;
            }
            pad = dst[-1];
            if (x < dest_width) {
                memset(dst, pad, dest_width - x);
                dst += dest_width - x;
            }
        }
        last_row = dst - dest_width;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width);
            dst += dest_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                pixel = *src++;
                *dst++ = pixel >> 4 | pixel << 4;
            }
            pad = dst[-1];
            if (x < dest_width) {
                memset(dst, pad, dest_width - x);
                dst += dest_width - x;
            }
        }
        last_row = dst - dest_width;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width);
            dst += dest_width;
        }
    }
    return dst;
}

/* Packs each pixel's value byte and alpha byte into one byte, the alpha's high nibble, complemented
   when hal_invert_alpha is set, above the value's. Returns the destination past the rows it wrote. */
void * __fastcall hal_Convert8BitAlphaToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags)
{
    byte *dst = dest;
    uint x;
    uint y;
    byte value;
    byte alpha;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            value = *src++;
            alpha = *src++;
            if (hal_invert_alpha) {
                alpha = 0xff - alpha;
            }
            *dst++ = (alpha & 0xf0) | value >> 4;
        }
        dst += dest_width - src_width;
    }
    return dst;
}

/* Expands each pixel, a 4-bit value above a 4-bit alpha, to a value byte and an alpha byte, the nibbles
   replicated and the alpha complemented when hal_invert_alpha is set. Returns the destination past
   the rows it wrote. */
void * __fastcall hal_Convert4BitAlphaToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags)
{
    byte *dst = dest;
    uint x;
    uint y;
    byte value;
    byte alpha;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            value = *src >> 4;
            alpha = *src++ & 0xf;
            *dst++ = value << 4 | value;
            *dst++ = hal_invert_alpha ? 0xff - (alpha << 4 | alpha) : alpha << 4 | alpha;
        }
        dst += (dest_width - src_width) * 2;
    }
    return dst;
}

/* Copies an 8-bit value image one byte a pixel, or, with a colour key, writes each value and an alpha
   byte, 0 where the value is the key's first byte and 0xff elsewhere, or, with bit 2 of flags,
   writes each value twice and pads the surface with each row's last pixel and with the last row.
   Returns the destination past the rows it wrote. */
void * __fastcall hal_Convert8BitTo8Bit(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, hal_rgba *colorkey, uint flags)
{
    byte *dst = dest;
    byte *last_row;
    uint x;
    uint y;
    byte value;

    if (colorkey != NULL) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                value = *src++;
                *dst++ = value;
                *dst++ = value != colorkey->r ? 0xff : 0;
            }
            dst += (dest_width - src_width) * 2;
        }
    } else if (flags & 4) {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                value = *src++;
                *dst++ = value;
                *dst++ = value;
            }
            value = dst[-1];
            for (; x < dest_width; x++) {
                *dst++ = value;
                *dst++ = value;
            }
        }
        last_row = dst - dest_width * 2;
        for (; y < dest_height; y++) {
            memcpy(dst, last_row, dest_width * 2);
            dst += dest_width * 2;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                *dst++ = *src++;
            }
            dst += dest_width - src_width;
        }
    }
    return dst;
}

/* Writes an 8-bit value image and a separate alpha map as a value byte and an alpha byte a pixel.
   Returns the destination past the rows it wrote. */
void * __fastcall hal_Convert8BitToValueAlpha(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src)
{
    byte *dst = dest;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            *dst++ = *src++;
            *dst++ = *alpha++;
        }
        dst += (dest_width - src_width) * 2;
    }
    gsys_free(amap);
    return dst;
}

/* Packs an 8-bit value image and a separate alpha map into one byte a pixel, the alpha's high nibble
   above the value's. Returns the destination past the rows it wrote. */
void * __fastcall hal_Convert8BitToValueAlpha4(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height, uint flags, hal_alpha_src *alpha_src)
{
    byte *dst = dest;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            *dst++ = *src++ >> 4 | (*alpha++ & 0xf0);
        }
        dst += dest_width - src_width;
    }
    gsys_free(amap);
    return dst;
}

/* Packs an 8-bit value image and a separate alpha map into one 16-bit word a pixel, the value going to
   r, g and b, each channel narrowed to its width and moved to its shift, then pads the surface
   with each row's last pixel and with the last row. Returns the destination past the surface. */
void * __fastcall hal_Convert8BitToPacked16(void *dest, ushort dest_width, ushort dest_height, byte *src,
        ushort src_width, ushort src_height,
        byte r_shift, byte r_bits, byte g_shift, byte g_bits,
        byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags,
        hal_alpha_src *alpha_src)
{
    ushort *dst = dest;
    ushort *last_row;
    uchar *amap;
    uchar *alpha;
    uint x;
    uint y;
    ushort pad;
    byte value;

    amap = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    alpha = amap;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            value = *src++;
            *dst++ = (ushort)(((uint)*alpha++ >> (8 - a_bits)) << a_shift
                    | ((uint)value >> (8 - b_bits)) << b_shift
                    | ((uint)value >> (8 - g_bits)) << g_shift
                    | ((uint)value >> (8 - r_bits)) << r_shift);
        }
        pad = dst[-1];
        for (; x < dest_width; x++) {
            *dst++ = pad;
        }
    }
    last_row = dst - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dst, last_row, dest_width * 2);
        dst += dest_width;
    }
    gsys_free(amap);
    return dst;
}

/* Packs an 8-bit value image and a separate alpha map (4-bit with bit 0 of flags, else 8-bit) into
   32-bit pixels, the value going to r, g and b; hal_invert_alpha is not read. Each row is
   padded with its last pixel to dest_width, the image with its last row to dest_height; returns
   the end. */
void *__fastcall hal_Convert8BitToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags,
    hal_alpha_src *alpha_src)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    uchar *alpha_map;
    uchar *ap;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    alpha_map = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift, flags);
    ap = alpha_map;
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            val = *src++;
            alpha = *ap++;
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    gsys_free(alpha_map);
    return dp;
}

/* Copies pixels of a value byte and an alpha byte, the value complemented where hal_invert_alpha
   is set. Nothing is padded; flags is not read. Returns the destination past the rows it wrote. */
void *__fastcall hal_Convert8BitAlphaToValueAlpha(void *dest, ushort dest_width,
    ushort dest_height, ushort *src, ushort src_width, ushort src_height, uint flags)
{
    ushort *dp = dest;
    ushort x;
    ushort y;

    if (hal_invert_alpha != 0) {
        /* note: this complements the low byte, the value; most of the unit's other
           conversions that read the flag complement the alpha */
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                *dp++ = *src++ ^ 0xff;
            }
            dp += dest_width - src_width;
        }
    } else {
        for (y = 0; y < src_height; y++) {
            for (x = 0; x < src_width; x++) {
                *dp++ = *src++;
            }
            dp += dest_width - src_width;
        }
    }
    return dp;
}

/* Packs an ARGB1555 image into 16-bit pixels, each channel widened to 8 bits first. The alpha
   is 0 on the colour key and 0xff elsewhere, or without a key comes from the separate alpha map
   (flags 1: a 4-bit map, 2: an 8-bit one) or, with flags 0, the source's top bit, complemented
   where hal_invert_alpha is set. Each row is padded with its last pixel to dest_width, the image
   with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert1555ToPacked16(void *dest, ushort dest_width, ushort dest_height,
    ushort *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags, hal_alpha_src *alpha_src)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    uint alpha_mode = flags & 3;
    uchar *alpha_map = NULL;
    uchar *ap = NULL;
    ushort pix;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    if (alpha_mode != 0) {
        alpha_map = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift,
                                       flags);
        ap = alpha_map;
    }
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            pix = *src++;
            r = (pix >> 10) & 0x1f;
            g = (pix >> 5) & 0x1f;
            b = pix & 0x1f;
            r = (byte)(r << 3 | r >> 2);
            g = (byte)(g << 3 | g >> 2);
            b = (byte)(b << 3 | b >> 2);
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (alpha_mode != 0) {
                    alpha = *ap++;
                } else {
                    alpha = (pix & 0x8000) != 0 ? 0xff : 0;
                }
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - alpha;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    if (alpha_mode != 0) {
        gsys_free(alpha_map);
    }
    return dp;
}

/* Packs an ARGB1555 image into 32-bit pixels, each channel widened to 8 bits first. The alpha
   is 0 on the colour key and 0xff elsewhere, or without a key comes from the separate alpha map
   (flags 1: a 4-bit map, 2: an 8-bit one) or, with flags 0, the source's top bit, complemented
   where hal_invert_alpha is set. Each row is padded with its last pixel to dest_width, the image
   with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert1555ToPacked32(void *dest, ushort dest_width, ushort dest_height,
    ushort *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags, hal_alpha_src *alpha_src)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    uint alpha_mode = flags & 3;
    uchar *alpha_map = NULL;
    uchar *ap = NULL;
    ushort pix;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    if (alpha_mode != 0) {
        alpha_map = hal_ExpandAlphaMap(alpha_src->map, src_width, src_height, alpha_src->shift,
                                       flags);
        ap = alpha_map;
    }
    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            pix = *src++;
            r = (pix >> 10) & 0x1f;
            g = (pix >> 5) & 0x1f;
            b = pix & 0x1f;
            r = (byte)(r << 3 | r >> 2);
            g = (byte)(g << 3 | g >> 2);
            b = (byte)(b << 3 | b >> 2);
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (alpha_mode != 0) {
                    alpha = *ap++;
                } else {
                    alpha = (pix & 0x8000) != 0 ? 0xff : 0;
                }
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - alpha;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    if (alpha_mode != 0) {
        gsys_free(alpha_map);
    }
    return dp;
}

/* Packs a three-byte RGB image into 16-bit pixels. The alpha is 0 on the colour key and 0xff
   elsewhere, or without a key opaque (0 where hal_invert_alpha is set). Each row is padded with
   its last pixel to dest_width, the image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert24BitToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Writes the second image of a dual-TMU texture, the texels for TMU 0 (the 565 image goes to
   TMU 1): a byte with the low bits of the 565 texel's channels, widened to 8 bits, minus the
   source's (3 bits of red, 2 of green, 3 of blue), then a 0x80 alpha byte. Nothing is padded;
   returns the destination past the rows it wrote. */
void *__fastcall hal_Convert24BitToResidual323(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height)
{
    byte *dp = dest;
    byte r;
    byte g;
    byte b;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            *dp++ = (byte)((((r >> 5) - r) & 7) << 5 | (((g >> 6) - g) & 3) << 3 |
                           (((b >> 5) - b) & 7));
            *dp++ = 0x80;
        }
        dp += (dest_width - src_width) * 2;
    }
    return dp;
}

/* Packs a three-byte RGB image into 32-bit pixels. The alpha is 0 on the colour key and 0xff
   elsewhere, or without a key opaque (0 where hal_invert_alpha is set). Nothing is padded;
   returns the destination past the rows it wrote. */
void *__fastcall hal_Convert24BitToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    uint *dp = dest;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift;
        }
        dp += dest_width - src_width;
    }
    return dp;
}

/* Packs a four-byte RGBA image into 16-bit pixels, the alpha complemented where
   hal_invert_alpha is set. Nothing is padded; flags is not read. Returns the destination past the
   rows it wrote. */
void *__fastcall hal_Convert32BitToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags)
{
    ushort *dp = dest;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            if (hal_invert_alpha != 0) {
                alpha = 0xff - *src++;
            } else {
                alpha = *src++;
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift);
        }
        dp += dest_width - src_width;
    }
    return dp;
}

/* Packs a four-byte RGBA image into 32-bit pixels, the alpha complemented where
   hal_invert_alpha is set. Nothing is padded; flags is not read. Returns the destination past the
   rows it wrote. */
void *__fastcall hal_Convert32BitToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, uint flags)
{
    uint *dp = dest;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            if (hal_invert_alpha != 0) {
                alpha = 0xff - *src++;
            } else {
                alpha = *src++;
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift;
        }
        dp += dest_width - src_width;
    }
    return dp;
}

/* Expands a 4-bit value image into 16-bit pixels, the value going to r, g and b. The alpha is 0
   on the colour key and 0xff elsewhere, or without a key the value itself, complemented where
   hal_invert_alpha is set. flags is not read. Each row is padded with its last pixel to
   dest_width, the image with its last row to dest_height; returns the end. */
void *__fastcall hal_Expand4BitToPacked16Key(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte val;
    byte alpha;
    ushort row_width = (src_width + 1) & 0xfffe;    /* a row ends on a whole byte */
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x++) {
            if ((x & 1) != 0) {
                val = *src++ & 0xf;
            } else {
                val = *src >> 4;
            }
            val = (byte)(val << 4 | val);
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - val;
                } else {
                    alpha = val;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Packs an 8-bit value image into 16-bit pixels, the value going to r, g and b. The alpha is 0
   on the colour key and 0xff elsewhere, or without a key the value itself, complemented where
   hal_invert_alpha is set. flags is not read. Each row is padded with its last pixel to
   dest_width, the image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert8BitToPacked16Key(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            val = *src++;
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - val;
                } else {
                    alpha = val;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Expands a 4-bit value image into 32-bit pixels, the value going to r, g and b. The alpha is 0
   on the colour key and 0xff elsewhere, or without a key the value itself, complemented where
   hal_invert_alpha is set. flags is not read. Each row is padded with its last pixel to
   dest_width, the image with its last row to dest_height; returns the end. */
void *__fastcall hal_Expand4BitToPacked32Key(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte val;
    byte alpha;
    ushort row_width = (src_width + 1) & 0xfffe;    /* a row ends on a whole byte */
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x++) {
            if ((x & 1) != 0) {
                val = *src++ & 0xf;
            } else {
                val = *src >> 4;
            }
            val = (byte)(val << 4 | val);
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - val;
                } else {
                    alpha = val;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}

/* Packs an 8-bit value image into 32-bit pixels, the value going to r, g and b. The alpha is 0
   on the colour key and 0xff elsewhere, or without a key the value itself, complemented where
   hal_invert_alpha is set. flags is not read. Each row is padded with its last pixel to
   dest_width, the image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert8BitToPacked32Key(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey,
    uint flags)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            val = *src++;
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - val;
                } else {
                    alpha = val;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}

/* Packs bytes of a 4-bit value and a 4-bit alpha into 16-bit pixels, the value going to r, g
   and b. The alpha is complemented where hal_invert_alpha is set; with a colour key it is 0 on
   the key and 0xff elsewhere instead. Each row is padded with its last pixel to dest_width, the
   image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert4BitAlphaToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte pix;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            pix = *src++;
            val = pix >> 4;
            val = (byte)(val << 4 | val);
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                alpha = pix & 0xf;
                alpha = (byte)(alpha << 4 | alpha);
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - alpha;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Packs pixels of a value byte and an alpha byte into 16-bit pixels, the value going to r, g
   and b. The alpha is complemented where hal_invert_alpha is set; with a colour key it is 0 on
   the key and 0xff elsewhere instead. Each row is padded with its last pixel to dest_width, the
   image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert8BitAlphaToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            val = *src++;
            if (hal_invert_alpha != 0) {
                alpha = 0xff - *src++;
            } else {
                alpha = *src++;
            }
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Packs bytes of a 4-bit value and a 4-bit alpha into 32-bit pixels, the value going to r, g
   and b. The alpha is complemented where hal_invert_alpha is set; with a colour key it is 0 on
   the key and 0xff elsewhere instead. Each row is padded with its last pixel to dest_width, the
   image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert4BitAlphaToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte pix;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            pix = *src++;
            val = pix >> 4;
            val = (byte)(val << 4 | val);
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            } else {
                alpha = pix & 0xf;
                alpha = (byte)(alpha << 4 | alpha);
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - alpha;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}

/* Packs pixels of a value byte and an alpha byte into 32-bit pixels, the value going to r, g
   and b. The alpha is complemented where hal_invert_alpha is set; with a colour key it is 0 on
   the key and 0xff elsewhere instead. Each row is padded with its last pixel to dest_width, the
   image with its last row to dest_height; returns the end. */
void *__fastcall hal_Convert8BitAlphaToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, hal_rgba *colorkey)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte val;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            val = *src++;
            if (hal_invert_alpha != 0) {
                alpha = 0xff - *src++;
            } else {
                alpha = *src++;
            }
            if (colorkey != NULL) {
                if (val == colorkey->r && val == colorkey->g && val == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)val >> (8 - b_bits) << b_shift |
                (uint)val >> (8 - g_bits) << g_shift |
                (uint)val >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}

/* Expands 4-bit palette indices as 16-bit pixels. With palette_alpha the entries are RGBA,
   their alpha complemented where hal_invert_alpha is set; without it RGB and opaque (0 where
   hal_invert_alpha is set). With a colour key the alpha is 0 on the key and 0xff elsewhere
   instead. Each row is padded with its last pixel to dest_width, the image with its last row to
   dest_height; returns the end. */
void *__fastcall hal_ExpandIndex4ToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette,
    hal_rgba *colorkey, byte palette_alpha)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte *pal = palette;
    byte *entry;
    byte index;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort row_width = (src_width + 1) & 0xfffe;    /* a row ends on a whole byte */
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x++) {
            if ((x & 1) != 0) {
                index = *src++ & 0xf;
            } else {
                index = *src >> 4;
            }
            if (palette_alpha != 0) {
                index <<= 2;
                entry = pal + index;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - entry[3];
                } else {
                    alpha = entry[3];
                }
            } else {
                index *= 3;
                entry = pal + index;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Expands 4-bit palette indices as 32-bit pixels. With palette_alpha the entries are RGBA,
   their alpha complemented where hal_invert_alpha is set; without it RGB and opaque (0 where
   hal_invert_alpha is set). With a colour key the alpha is 0 on the key and 0xff elsewhere
   instead. Each row is padded with its last pixel to dest_width, the image with its last row to
   dest_height; returns the end. */
void *__fastcall hal_ExpandIndex4ToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette,
    hal_rgba *colorkey, byte palette_alpha)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte *pal = palette;
    byte *entry;
    byte index;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort row_width = (src_width + 1) & 0xfffe;    /* a row ends on a whole byte */
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < row_width; x++) {
            if ((x & 1) != 0) {
                index = *src++ & 0xf;
            } else {
                index = *src >> 4;
            }
            if (palette_alpha != 0) {
                index <<= 2;
                entry = pal + index;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - entry[3];
                } else {
                    alpha = entry[3];
                }
            } else {
                index *= 3;
                entry = pal + index;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}

/* Writes 8-bit palette indices as 16-bit pixels. With palette_alpha the entries are RGBA, their
   alpha complemented where hal_invert_alpha is set; without it RGB and opaque (0 where
   hal_invert_alpha is set). With a colour key the alpha is 0 on the key and 0xff elsewhere
   instead. Each row is padded with its last pixel to dest_width, the image with its last row to
   dest_height; returns the end. */
void *__fastcall hal_ConvertIndex8ToPacked16(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette,
    hal_rgba *colorkey, byte palette_alpha)
{
    ushort *dp = dest;
    ushort *last_row;
    ushort pad;
    byte *pal = palette;
    byte *entry;
    byte index;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            index = *src++;
            if (palette_alpha != 0) {
                entry = pal + index * 4;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - entry[3];
                } else {
                    alpha = entry[3];
                }
            } else {
                entry = pal + index * 3;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (ushort)((uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift);
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(ushort));
        dp += dest_width;
    }
    return dp;
}

/* Writes 8-bit palette indices as 32-bit pixels. With palette_alpha the entries are RGBA, their
   alpha complemented where hal_invert_alpha is set; without it RGB and opaque (0 where
   hal_invert_alpha is set). With a colour key the alpha is 0 on the key and 0xff elsewhere
   instead. Each row is padded with its last pixel to dest_width, the image with its last row to
   dest_height; returns the end. */
void *__fastcall hal_ConvertIndex8ToPacked32(void *dest, ushort dest_width, ushort dest_height,
    byte *src, ushort src_width, ushort src_height, byte r_shift, byte r_bits, byte g_shift,
    byte g_bits, byte b_shift, byte b_bits, byte a_shift, byte a_bits, void *palette,
    hal_rgba *colorkey, byte palette_alpha)
{
    uint *dp = dest;
    uint *last_row;
    uint pad;
    byte *pal = palette;
    byte *entry;
    byte index;
    byte r;
    byte g;
    byte b;
    byte alpha;
    ushort x;
    ushort y;

    for (y = 0; y < src_height; y++) {
        for (x = 0; x < src_width; x++) {
            index = *src++;
            if (palette_alpha != 0) {
                entry = pal + index * 4;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                if (hal_invert_alpha != 0) {
                    alpha = 0xff - entry[3];
                } else {
                    alpha = entry[3];
                }
            } else {
                entry = pal + index * 3;
                r = entry[0];
                g = entry[1];
                b = entry[2];
                alpha = hal_invert_alpha != 0 ? 0 : 0xff;
            }
            if (colorkey != NULL) {
                if (r == colorkey->r && g == colorkey->g && b == colorkey->b) {
                    alpha = 0;
                } else {
                    alpha = 0xff;
                }
            }
            *dp++ = (uint)alpha >> (8 - a_bits) << a_shift |
                (uint)b >> (8 - b_bits) << b_shift |
                (uint)g >> (8 - g_bits) << g_shift |
                (uint)r >> (8 - r_bits) << r_shift;
        }
        /* repeat the row's last pixel up to dest_width */
        pad = dp[-1];
        for (; x < dest_width; x++) {
            *dp++ = pad;
        }
    }
    /* repeat the last row up to dest_height */
    last_row = dp - dest_width;
    for (; y < dest_height; y++) {
        memcpy(dp, last_row, dest_width * sizeof(uint));
        dp += dest_width;
    }
    return dp;
}
