#include "rs3d_decls.h"

/* bitmap_draw_line: draws lines one pixel wide into a bitmap, clipped: slanted ones by Bresenham's method,
   the ends first moved to the clip rectangle's edges, and horizontal and vertical ones as a filled row or
   column, which other modules use too for borders and ellipses. */

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* One octant of a line: `major` + 1 pixels, a step along the major axis for each and one along the
   minor axis whenever the error term goes below zero. */
#define LINE_OCTANT(major, minor, PUT_PIXEL, MAJOR_STEP, MINOR_STEP) \
    {                                                                \
        int count = (major) + 1;                                     \
        int error = (major) >> 1;                                    \
                                                                     \
        while (count-- > 0) {                                        \
            PUT_PIXEL;                                               \
            MAJOR_STEP;                                              \
            error -= (minor);                                        \
            if (error < 0) {                                         \
                error += (major);                                    \
                MINOR_STEP;                                          \
            }                                                        \
        }                                                            \
    }

/* A line from the current pixel to the one dx to the right and dy down (left and up where they are
   negative), both ends drawn, by its octant. */
#define LINE(dx, dy, PUT_PIXEL, RIGHT, LEFT, DOWN, UP)          \
    if ((dx) >= 0 && (dy) >= 0) {                               \
        if ((dx) > (dy))                                        \
            LINE_OCTANT(dx, dy, PUT_PIXEL, RIGHT, DOWN)         \
        else                                                    \
            LINE_OCTANT(dy, dx, PUT_PIXEL, DOWN, RIGHT)         \
    } else if ((dy) >= 0) {                                     \
        if (-(dx) > (dy))                                       \
            LINE_OCTANT(-(dx), dy, PUT_PIXEL, LEFT, DOWN)       \
        else                                                    \
            LINE_OCTANT(dy, -(dx), PUT_PIXEL, DOWN, LEFT)       \
    } else if ((dx) >= 0) {                                     \
        if ((dx) > -(dy))                                       \
            LINE_OCTANT(dx, -(dy), PUT_PIXEL, RIGHT, UP)        \
        else                                                    \
            LINE_OCTANT(-(dy), dx, PUT_PIXEL, UP, RIGHT)        \
    } else {                                                    \
        if (-(dx) > -(dy))                                      \
            LINE_OCTANT(-(dx), -(dy), PUT_PIXEL, LEFT, UP)      \
        else                                                    \
            LINE_OCTANT(-(dy), -(dx), PUT_PIXEL, UP, LEFT)      \
    }

/* Draws a line between two points, clipped to the given rectangle or to the whole bitmap when it is
   NULL; a horizontal or a vertical line goes to bitmap_fill_row or bitmap_fill_column. */
void __cdecl bitmap_draw_line(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1,
                              uint color)
{
    byte pixel[20];
    int min_x;
    int max_x;
    int min_y;
    int max_y;
    int pitch;

    if (y0 == y1) {
        bitmap_fill_row(bitmap, clip, x0 < x1 ? x0 : x1, y0, (x0 - x1 < 0 ? -(x0 - x1) : x0 - x1) + 1,
                        color);
        return;
    }
    if (x0 == x1) {
        bitmap_fill_column(bitmap, clip, x0, y0 < y1 ? y0 : y1,
                           (y0 - y1 < 0 ? -(y0 - y1) : y0 - y1) + 1, color);
        return;
    }

    if (clip != NULL) {
        min_x = clip->x;
        min_y = clip->y;
        max_x = clip->x + clip->width - 1;
        max_y = clip->y + clip->height - 1;
    } else {
        min_x = 0;
        min_y = 0;
        max_x = bitmap->width - 1;
        max_y = bitmap->height - 1;
    }

    /* the first point, then the second, against the left and right edges */
    if (x1 != x0) {
        if (x0 < min_x) {
            if (x1 < min_x)
                return;
            y0 = y1 + (y0 - y1) * (min_x - x1) / (x0 - x1);
            x0 = min_x;
        } else if (x0 > max_x) {
            if (x1 > max_x)
                return;
            y0 = y1 + (y0 - y1) * (max_x - x1) / (x0 - x1);
            x0 = max_x;
        }
    }
    if (x1 != x0) {
        if (x1 < min_x) {
            y1 = y0 + (y1 - y0) * (min_x - x0) / (x1 - x0);
            x1 = min_x;
        } else if (x1 > max_x) {
            y1 = y0 + (y1 - y0) * (max_x - x0) / (x1 - x0);
            x1 = max_x;
        }
    } else if (x1 < min_x || x1 > max_x) {
        return;
    }

    /* the same against the top and bottom edges */
    if (y1 != y0) {
        if (y0 < min_y) {
            if (y1 < min_y)
                return;
            x0 = x1 + (x0 - x1) * (min_y - y1) / (y0 - y1);
            y0 = min_y;
        } else if (y0 > max_y) {
            if (y1 > max_y)
                return;
            x0 = x1 + (x0 - x1) * (max_y - y1) / (y0 - y1);
            y0 = max_y;
        }
    }
    if (y1 != y0) {
        if (y1 < min_y) {
            x1 = x0 + (x1 - x0) * (min_y - y0) / (y1 - y0);
            y1 = min_y;
        } else if (y1 > max_y) {
            x1 = x0 + (x1 - x0) * (max_y - y0) / (y1 - y0);
            y1 = max_y;
        }
    } else if (y1 < min_y || y1 > max_y) {
        return;
    }

    if (bitmap->format == BITMAP_FORMAT_PALETTE)
        pixel[0] = (byte)color;
    else
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);

    /* in each case x1 and y1 become the line's extent from its first point */
    switch (bitmap->bytes_per_pixel) {
    case 1: {
        byte *dst;

        pitch = bitmap->pitch;
        dst = bitmap->data + x0 + pitch * y0;
        x1 -= x0;
        y1 -= y0;
        LINE(x1, y1, *dst = pixel[0], dst += 1, dst -= 1, dst += pitch, dst -= pitch)
        break;
    }
    case 2: {
        byte *dst;

        pitch = bitmap->pitch;
        dst = bitmap->data + x0 * 2 + pitch * y0;
        x1 -= x0;
        y1 -= y0;
        LINE(x1, y1, *(ushort *)dst = *(ushort *)pixel, dst += 2, dst -= 2, dst += pitch, dst -= pitch)
        break;
    }
    case 3: {
        byte *dst;

        pitch = bitmap->pitch;
        dst = bitmap->data + x0 * 3 + pitch * y0;
        x1 -= x0;
        y1 -= y0;
        LINE(x1, y1, (dst[0] = pixel[0], dst[1] = pixel[1], dst[2] = pixel[2]), dst += 3, dst -= 3,
             dst += pitch, dst -= pitch)
        break;
    }
    case 4: {
        byte *dst;

        pitch = bitmap->pitch;
        dst = bitmap->data + x0 * 4 + pitch * y0;
        x1 -= x0;
        y1 -= y0;
        LINE(x1, y1, *(uint *)dst = *(uint *)pixel, dst += 4, dst -= 4, dst += pitch, dst -= pitch)
        break;
    }
    }
}

/* Fills `width` pixels of one row of a bitmap with one colour, clipped to the given rectangle or to
   the whole bitmap when it is NULL. */
void __cdecl bitmap_fill_row(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, uint color)
{
    byte pixel[20];

    if (clip == NULL) {
        if (x < 0) {
            width += x;
            x = 0;
        }
        if (width <= 0)
            return;
        if (x + width > (int)bitmap->width)
            width = bitmap->width - x;
        if (y < 0 || y > (int)(bitmap->height - 1))
            return;
    } else {
        if (x < clip->x) {
            width += x - clip->x;
            x = clip->x;
        }
        if (width <= 0)
            return;
        if (x + width > clip->x + clip->width)
            width = clip->x + clip->width - x;
        if (y < clip->y || y > clip->y + clip->height - 1)
            return;
    }
    if (width <= 0)
        return;

    if (bitmap->format == BITMAP_FORMAT_PALETTE)
        pixel[0] = (byte)color;
    else
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);

    bitmap_fill_pixels(bitmap->data + bitmap->pitch * y + x * bitmap->bytes_per_pixel, bitmap, width,
                       pixel);
}

/* Fills `height` pixels of one column of a bitmap with one colour, clipped to the given rectangle or
   to the whole bitmap when it is NULL. */
void __cdecl bitmap_fill_column(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int height,
                                uint color)
{
    byte pixel[20];
    byte *dst;
    int pitch;

    pitch = bitmap->pitch;
    if (clip == NULL) {
        if (y < 0) {
            height += y;
            y = 0;
        }
        if (height <= 0)
            return;
        if (y + height > (int)bitmap->height)
            height = bitmap->height - y;
        if (x < 0 || x > (int)(bitmap->width - 1))
            return;
    } else {
        if (y < clip->y) {
            height += y - clip->y;
            y = clip->y;
        }
        if (height <= 0)
            return;
        if (y + height > clip->y + clip->height)
            height = clip->y + clip->height - y;
        if (x < clip->x || x > clip->x + clip->width - 1)
            return;
    }
    if (height <= 0)
        return;

    if (bitmap->format == BITMAP_FORMAT_PALETTE)
        pixel[0] = (byte)color;
    else
        bitmap_pack_pixels(pixel, bitmap, 1, NULL, &color);

    switch (bitmap->bytes_per_pixel) {
    case 1:
        dst = bitmap->data + pitch * y + x;
        while (height--) {
            *dst = pixel[0];
            dst += pitch;
        }
        break;
    case 2:
        dst = bitmap->data + pitch * y + x * 2;
        while (height--) {
            *(ushort *)dst = *(ushort *)pixel;
            dst += pitch;
        }
        break;
    case 3:
        dst = bitmap->data + pitch * y + x * 3;
        while (height--) {
            dst[0] = pixel[0];
            dst[1] = pixel[1];
            dst[2] = pixel[2];
            dst += pitch;
        }
        break;
    case 4:
        dst = bitmap->data + pitch * y + x * 4;
        while (height--) {
            *(uint *)dst = *(uint *)pixel;
            dst += pitch;
        }
        break;
    }
}
