#include "rs3d_decls.h"

/* bitmap_blit_color: the drawing of a bitmap's shape in one colour, by the alpha of its pixels: pageres_draw
   draws the characters of a font with it. It works as bitmap_blit_alpha does, with its own two row buffers
   and its own count of the blits in progress (bitmap_blit_color_depth), which keeps a second one from
   starting; only the colour comes from the caller and not from the source. */

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Blits the shape of src into dst at (x, y) in one solid colour, clipped to a rectangle of dst (all
   of dst when clip is NULL), blending by each source pixel's own alpha scaled by alpha. Between two
   palettised one-byte bitmaps nothing is blended: color's low byte, a palette index, is written where the
   source pixel's alpha is 0x80 or more; any other source leaves a palettised dst as it is. It does nothing
   when alpha is 0, and nothing while another blit of its kind is in progress. */
void __cdecl bitmap_blit_color(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src,
                               void *palette, ushort alpha, uint color)
{
    bitmap_clip_rect clip_rect;
    int skip;
    int width;
    int height;
    int src_x;
    int src_y;
    int src_is_8;
    int dst_is_8;
    byte *src_row;
    byte *dst_row;

    if (alpha == 0) {
        return;
    }
    bitmap_blit_color_depth++;
    if (bitmap_blit_color_depth < 2) {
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
        if (width > 0 && height > 0) {
            src_is_8 = src->format == BITMAP_FORMAT_PALETTE && src->bytes_per_pixel == 1;
            dst_is_8 = dst->format == BITMAP_FORMAT_PALETTE && dst->bytes_per_pixel == 1;
            x *= dst->bytes_per_pixel;
            src_x *= src->bytes_per_pixel;
            dst_row = dst->data + dst->pitch * y + x;
            src_row = src->data + src->pitch * src_y + src_x;

            if (src_is_8 && dst_is_8) {
                bitmap_blit_color_8_to_8(
                    dst_row, dst, src_row, src,
                    src->desc.palette.colors != NULL ? src->desc.palette.colors : palette,
                    width, height, alpha, color);
            } else if (src_is_8) {
                bitmap_blit_color_8_to_any(
                    dst_row, dst, src_row, src,
                    src->desc.palette.colors != NULL ? src->desc.palette.colors : palette,
                    width, height, alpha, color,
                    bitmap_blit_color_depth);
            } else {
                /* note: a source whose format has no palette hands on its red_bits as one */
                bitmap_blit_color_any(
                    dst_row, dst, src_row, src,
                    src->desc.palette.colors != NULL ? src->desc.palette.colors : palette,
                    width, height, alpha, color,
                    bitmap_blit_color_depth);
            }
        }
    }
    bitmap_blit_color_depth--;
}

/* Blends one solid colour into a rectangle of dst, row by row, by the alpha of each source pixel:
   both rows are unpacked to four bytes a pixel (red, green, blue, alpha), blended through
   bitmap_blend_table and packed back. A bitmap already in that form is used in place. A destination
   whose format bitmap_pack_pixels does not write, a palettised one too, stays as it was. */
void __cdecl bitmap_blit_color_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src,
                                   void *palette, int width, int height, uint alpha, uint color,
                                   int depth)
{
    int src_is_rgba;
    int dst_is_rgba;
    int rows_left;
    int cols_left;
    int pixel_alpha;
    uint red;
    uint green;
    uint blue;
    void *src_pixels;
    void *dst_pixels;
    byte *src_pixel;
    byte *dst_pixel;
    byte *alpha_scale;
    byte *src_scale;
    byte *dst_scale;

    red = color & 0xff;
    green = (color >> 8) & 0xff;
    blue = (color >> 16) & 0xff;
    color |= 0xff000000;

    src_is_rgba = src->format == 2 && src->bytes_per_pixel == 4 && src->desc.rgba.red_shift == 0
                  && src->desc.rgba.green_shift == 8 && src->desc.rgba.blue_shift == 16;
    dst_is_rgba = dst->format == 2 && dst->bytes_per_pixel == 4 && dst->desc.rgba.red_shift == 0
                  && dst->desc.rgba.green_shift == 8 && dst->desc.rgba.blue_shift == 16;

    /* note: the depth, 1 for the only blit that runs, moves the row by 8 bytes, not by a row */
    /* the loop points src_pixels and dst_pixels at the rows of a bitmap that needs no unpacking */
    if (!src_is_rgba) {
        src_pixels = &bitmap_blit_color_src_row[depth * 2];
    }
    if (!dst_is_rgba) {
        dst_pixels = &bitmap_blit_color_dst_row[depth * 2];
    }

    rows_left = height;
    while (rows_left-- != 0) {
        alpha_scale = bitmap_blend_table[alpha];
        if (src_is_rgba) {
            src_pixels = src_row;
        } else if (bitmap_unpack_pixels(src_row, src, width, palette, src_pixels) != 0) {
            return;
        }
        if (dst_is_rgba) {
            dst_pixels = dst_row;
        } else if (bitmap_unpack_pixels(dst_row, dst, width, palette, dst_pixels) != 0) {
            return;
        }

        src_pixel = src_pixels;
        dst_pixel = dst_pixels;
        cols_left = width;
        while (cols_left-- != 0) {
            if (src_pixel[3] != 0) {
                pixel_alpha = alpha_scale[src_pixel[3]];
                if (pixel_alpha >= 0xf0) {
                    *(uint *)dst_pixel = color;
                } else if (pixel_alpha > 0x10) {
                    src_scale = bitmap_blend_table[pixel_alpha];
                    dst_scale = bitmap_blend_table[0xff - pixel_alpha];
                    if (dst_pixel[3] > pixel_alpha) {
                        pixel_alpha = dst_pixel[3];
                    }
                    *(uint *)dst_pixel =
                        ((src_scale[red] + dst_scale[dst_pixel[0]]) & 0xff)
                        | ((src_scale[green] + dst_scale[dst_pixel[1]]) & 0xff) << 8
                        | ((src_scale[blue] + dst_scale[dst_pixel[2]]) & 0xff) << 16
                        | (uint)(pixel_alpha & 0xff) << 24;
                }
            }
            src_pixel += 4;
            dst_pixel += 4;
        }

        if (!dst_is_rgba && bitmap_pack_pixels(dst_row, dst, width, palette, dst_pixels) != 0) {
            return;
        }
        dst_row += dst->pitch;
        src_row += src->pitch;
    }
}

/* The case where only the source is a palettised one-byte bitmap: bitmap_blit_color_any does the
   work, as it does for a source that is not palettised. */
void __cdecl bitmap_blit_color_8_to_any(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src,
                                        void *palette, int width, int height, uint alpha, uint color,
                                        int depth)
{
    bitmap_blit_color_any(dst_row, dst, src_row, src, palette, width, height, alpha, color, depth);
}

/* Writes one solid colour into a palettised one-byte destination wherever the palettised one-byte
   source has a pixel whose palette entry has the top bit of its alpha byte set. */
void __cdecl bitmap_blit_color_8_to_8(byte *dst_row, bitmap *dst, byte *src_row, bitmap *src,
                                      void *palette, int width, int height, uint alpha, uint color)
{
    int rows_left;
    int cols_left;
    byte *src_at;
    byte *dst_at;

    rows_left = height;
    while (rows_left-- != 0) {
        dst_at = dst_row;
        src_at = src_row;
        cols_left = width;
        while (cols_left-- != 0) {
            if ((((byte *)palette)[*src_at * 4 + 3] & 0x80) != 0) {
                *dst_at = (byte)color;
            }
            src_at++;
            dst_at++;
        }
        dst_row += dst->pitch;
        src_row += src->pitch;
    }
}
