#include "rs3d_decls.h"

/* bitmap_blit_rotate_90: copies of a bitmap that are turned by a quarter turn or mirrored left to right or
   top to bottom. Sweet turns and mirrors its graphics with them as it loads them, the TGA reader mirrors
   files that do not start at the top left, and the TGA writer mirrors its picture to write the rows from the
   bottom up. Only the mirroring top to bottom converts between pixel formats; the other two do nothing where
   the pixel sizes differ. */

/* Copies src into dst at (x, y) turned a quarter turn, clipped to a rectangle of dst (all of dst
   when clip is NULL), and only where the two bitmaps have the same pixel size: a row of dst is a
   column of src read from the bottom up. */
void __cdecl bitmap_blit_rotate_90(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src,
                                   void *palette)
{
    bitmap_clip_rect clip_rect;
    int over;
    int width;
    int height;
    int src_x;
    int src_y;
    int src_pitch;
    int dst_gap;
    int rows_left;
    int cols_left;
    byte *src_column;
    byte *src_at;
    byte *dst_at;

    if (clip == NULL) {
        clip = &clip_rect;
        clip_rect.x = 0;
        clip_rect.y = 0;
        clip_rect.width = dst->width;
        clip_rect.height = dst->height;
    }

    src_x = 0;
    src_y = 0;
    width = src->height;
    height = src->width;

    over = clip->x - x;
    if (over > 0) {
        x += over;
        width -= over;
    }
    over = clip->y - y;
    if (over > 0) {
        y += over;
        height -= over;
        src_x += over;
    }
    over = x + width - clip->x - clip->width;
    if (over > 0) {
        width -= over;
        src_y += over;
    }
    over = y + height - clip->y - clip->height;
    if (over > 0) {
        height -= over;
    }
    if (width <= 0 || height <= 0 || src->bytes_per_pixel != dst->bytes_per_pixel) {
        return;
    }

    dst_gap = dst->pitch - width * dst->bytes_per_pixel;
    src_pitch = src->pitch;
    dst_at = dst->data + dst->pitch * y + x * dst->bytes_per_pixel;
    src_at = src->data + src->pitch * (src_y + width - 1) + src_x * src->bytes_per_pixel;

    switch (dst->bytes_per_pixel) {
    case 1:
        rows_left = height;
        while (rows_left-- != 0) {
            src_column = src_at;
            cols_left = width;
            while (cols_left-- != 0) {
                *dst_at = *src_at;
                dst_at++;
                src_at -= src_pitch;
            }
            dst_at += dst_gap;
            src_at = src_column + 1;
        }
        break;
    case 2:
        rows_left = height;
        while (rows_left-- != 0) {
            src_column = src_at;
            cols_left = width;
            while (cols_left-- != 0) {
                *(ushort *)dst_at = *(ushort *)src_at;
                dst_at += 2;
                src_at -= src_pitch;
            }
            dst_at += dst_gap;
            src_at = src_column + 2;
        }
        break;
    case 3:
        rows_left = height;
        while (rows_left-- != 0) {
            src_column = src_at;
            cols_left = width;
            while (cols_left-- != 0) {
                dst_at[0] = src_at[0];
                dst_at[1] = src_at[1];
                dst_at[2] = src_at[2];
                dst_at += 3;
                src_at -= src_pitch;
            }
            dst_at += dst_gap;
            src_at = src_column + 3;
        }
        break;
    case 4:
        rows_left = height;
        while (rows_left-- != 0) {
            src_column = src_at;
            cols_left = width;
            while (cols_left-- != 0) {
                *(uint *)dst_at = *(uint *)src_at;
                dst_at += 4;
                src_at -= src_pitch;
            }
            dst_at += dst_gap;
            src_at = src_column + 4;
        }
        break;
    }
}

/* Copies src into dst at (x, y) mirrored left to right, clipped to a rectangle of dst (all of dst
   when clip is NULL), and only where the two bitmaps have the same pixel size. */
void __cdecl bitmap_blit_flip_x(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src,
                                void *palette)
{
    bitmap_clip_rect clip_rect;
    int skip;
    int width;
    int height;
    int src_x;
    int src_y;
    int src_gap;
    int dst_gap;
    int rows_left;
    int cols_left;
    byte *src_at;
    byte *dst_at;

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
    if (width <= 0 || height <= 0 || src->bytes_per_pixel != dst->bytes_per_pixel) {
        return;
    }

    /* note: src_x counts from the left of src although the row is read from its right */
    dst_gap = dst->pitch - width * dst->bytes_per_pixel;
    src_gap = src->pitch + width * src->bytes_per_pixel;
    dst_at = dst->data + dst->pitch * y + x * dst->bytes_per_pixel;
    src_at = src->data + src->pitch * src_y + (src_x + width - 1) * src->bytes_per_pixel;

    switch (dst->bytes_per_pixel) {
    case 1:
        rows_left = height;
        while (rows_left-- != 0) {
            cols_left = width;
            while (cols_left-- != 0) {
                *dst_at = *src_at;
                dst_at++;
                src_at--;
            }
            dst_at += dst_gap;
            src_at += src_gap;
        }
        break;
    case 2:
        rows_left = height;
        while (rows_left-- != 0) {
            cols_left = width;
            while (cols_left-- != 0) {
                *(ushort *)dst_at = *(ushort *)src_at;
                dst_at += 2;
                src_at -= 2;
            }
            dst_at += dst_gap;
            src_at += src_gap;
        }
        break;
    case 3:
        rows_left = height;
        while (rows_left-- != 0) {
            cols_left = width;
            while (cols_left-- != 0) {
                dst_at[0] = src_at[0];
                dst_at[1] = src_at[1];
                dst_at[2] = src_at[2];
                dst_at += 3;
                src_at -= 3;
            }
            dst_at += dst_gap;
            src_at += src_gap;
        }
        break;
    case 4:
        rows_left = height;
        while (rows_left-- != 0) {
            cols_left = width;
            while (cols_left-- != 0) {
                *(uint *)dst_at = *(uint *)src_at;
                dst_at += 4;
                src_at -= 4;
            }
            dst_at += dst_gap;
            src_at += src_gap;
        }
        break;
    }
}

/* Blits src into dst at (x, y) with its rows reversed, clipped to the given rectangle or to the
   whole destination when it is NULL. */
void __cdecl bitmap_blit_flip_y(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src,
                                void *palette)
{
    bitmap_clip_rect clip_rect;
    int skip;
    int width;
    int height;
    int src_x;
    int src_y;
    int src_pitch;
    int dst_pitch;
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

    dst_pitch = dst->pitch;
    src_pitch = src->pitch;
    dst_row = dst->data + dst_pitch * y + x * dst->bytes_per_pixel;
    src_row = src->data + src_pitch * (src_y + height - 1) + src_x * src->bytes_per_pixel;
    for (rows_left = height; rows_left > 0; rows_left--) {
        bitmap_convert_pixels(src_row, src, width, palette, dst_row, dst, NULL);
        dst_row += dst_pitch;
        src_row -= src_pitch;
    }
}
