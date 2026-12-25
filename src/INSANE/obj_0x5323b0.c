#include "rs3d_decls.h"

/* obj@0x5323b0: a filled ellipse and the smooth scaling of a palettised image. Sweet's map draws the
   ellipses; swe_GraphicLoadImage scales an image that is not of its graphic's size with bitmap_scale_8,
   unless the graphic asks for the fast way, bitmap_stretch_blit. The scaling averages the colours of the
   source pixels that a destination pixel covers, with positions in fixed point (FIXED_SHIFT), and looks the
   average up in the palette with swe_GraphicFindColor. */

#ifndef ABS
#define ABS(value) ((value) < 0 ? -(value) : (value))
#endif

/* The scaler's positions and weights are fixed point, with 12 bits of fraction. */
#ifndef FIXED_SHIFT
#define FIXED_SHIFT 12
#endif
#ifndef FIXED_ONE
#define FIXED_ONE (1 << FIXED_SHIFT)
#endif

/* Fills the ellipse inscribed in the box between the corners (x0, y0) and (x1, y1) with one colour,
   clipped to clip, or to the whole bitmap when clip is NULL. A midpoint sweep paints columns from the
   middle outwards while the outline is flatter than 45 degrees, then rows for the steep rest. */
void __cdecl bitmap_fill_ellipse(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, uint color)
{
    /* A box with an even number of pixels across has two middle columns, or two middle rows. */
    int center_x = (x0 + x1) / 2;
    int center_y = (y0 + y1) / 2;
    int center_x2 = (x0 + x1 + 1) / 2;
    int center_y2 = (y0 + y1 + 1) / 2;
    int radius_x = ABS(x0 - x1) / 2;
    int radius_y = ABS(y0 - y1) / 2;
    int x = 0;
    int y = radius_y;
    int rx2 = radius_x * radius_x;
    int two_rx2 = rx2 * 2;
    int ry2 = radius_y * radius_y;
    int two_ry2 = ry2 * 2;
    int err = ry2 - rx2 * radius_y + rx2 / 4;
    int slope_x = 0;
    int slope_y = two_rx2 * radius_y;

    while (slope_x < slope_y) {
        bitmap_fill_column(bitmap, clip, center_x - x, center_y - y, center_y2 - center_y + y + y + 1, color);
        bitmap_fill_column(bitmap, clip, center_x2 + x, center_y - y, center_y2 - center_y + y + y + 1, color);
        if (err > 0) {
            y--;
            slope_y -= two_rx2;
            err -= slope_y;
        }
        x++;
        slope_x += two_ry2;
        err += ry2 + slope_x;
    }

    err += ((rx2 - ry2) * 3 / 2 - (slope_x + slope_y)) / 2;
    while (y >= 0) {
        bitmap_fill_row(bitmap, clip, center_x - x, center_y - y, center_x2 - center_x + x + x + 1, color);
        bitmap_fill_row(bitmap, clip, center_x - x, center_y2 + y, center_x2 - center_x + x + x + 1, color);
        if (err < 0) {
            x++;
            slope_x += two_ry2;
            err += slope_x;
        }
        y--;
        slope_y -= two_rx2;
        err += rx2 - slope_y;
    }
}

/* Scales a rectangle of a palettised bitmap into a rectangle of another one: each destination pixel
   gets first plus the index the colour search finds for the average of the source pixels it covers, and
   stays as it was where their weights add up to nothing. Both bitmaps have one
   byte a pixel and rows of width bytes (their pitch is not read), and nothing is clipped. palette is
   the one the source's pixels index; first and count are handed to the colour search. */
void __cdecl bitmap_scale_8(bitmap *dst, bitmap *src, int dst_x, int dst_y, int dst_width, int dst_height, int src_x, int src_y, int src_width, int src_height, uint *palette, int first, int count)
{
    byte *dst_pixel = dst->data;
    byte *src_base = src->data;
    int dst_stride = dst->width;
    int src_stride = src->width;
    byte unused = 0;
    int x_step;
    int y_step;
    int row_from;
    int row_to;
    int x;
    int y;

    dst_pixel += dst_y * dst_stride + dst_x;
    src_base += src_y * src_stride + src_x;
    x_step = (src_width << FIXED_SHIFT) / dst_width;
    y_step = (src_height << FIXED_SHIFT) / dst_height;

    row_from = 0;
    row_to = y_step;
    for (y = 0; y < dst_height; y++, row_from = row_to, row_to += y_step) {
        byte *row_base = src_base + (row_from >> FIXED_SHIFT) * src_stride;
        int col_from = 0;
        int col_to = x_step;

        for (x = 0; x < dst_width; x++, col_from = col_to, col_to += x_step) {
            byte *src_row = row_base + (col_from >> FIXED_SHIFT);
            int red = 0;
            int green = 0;
            int blue = 0;
            int weight = 0;
            int alpha = 0;   /* note: nothing adds to it, so the test of it below only asks for a weight above 0 */
            int row_at = row_from & ~(FIXED_ONE - 1);

            if (row_at < row_from) {
                bitmap_scale_8_row(&red, &green, &blue, &weight, &alpha, src_row, palette, col_from, col_to, row_at - row_from + FIXED_ONE, unused);
                src_row += src_stride;
                row_at += FIXED_ONE;
            }
            while (row_at <= row_to - FIXED_ONE) {
                bitmap_scale_8_row(&red, &green, &blue, &weight, &alpha, src_row, palette, col_from, col_to, FIXED_ONE, unused);
                src_row += src_stride;
                row_at += FIXED_ONE;
            }
            if (row_at < row_to) {
                bitmap_scale_8_row(&red, &green, &blue, &weight, &alpha, src_row, palette, col_from, col_to, row_to - row_at, unused);
                row_at += FIXED_ONE;
            }

            if (weight > alpha * 0.5 && weight != 0) {
                *dst_pixel = (byte)(first + swe_GraphicFindColor(palette, first, count, red / weight, green / weight, blue / weight));
                dst_pixel++;
            } else {
                dst_pixel++;
            }
        }
        dst_pixel += dst_stride - dst_width;
    }
}

/* Adds one source row's part of a destination pixel to the sums of bitmap_scale_8: the palette colours
   of the row's pixels between the fixed-point positions from and to, and their weights. src_row points
   to the pixel from lies in. A pixel covered in part, at either end, weighs its covered part times
   row_weight; the first one counts up to its own end, also where to comes before that. alpha and the last
   parameter are not used. */
void __cdecl bitmap_scale_8_row(int *red, int *green, int *blue, int *weight, int *alpha, byte *src_row, uint *palette, int from, int to, int row_weight, byte unused)
{
    int at = from & ~(FIXED_ONE - 1);
    byte index;
    byte *entry;
    int pixel_weight;

    if (at < from) {
        index = *src_row++;
        entry = (byte *)&palette[index];
        pixel_weight = (row_weight * (at - from + FIXED_ONE)) >> FIXED_SHIFT;
        *red += entry[0] * pixel_weight;
        *green += entry[1] * pixel_weight;
        *blue += entry[2] * pixel_weight;
        *weight += pixel_weight;
        at += FIXED_ONE;
    }
    /* note: a pixel covered across its whole width weighs a full pixel, whatever row_weight is */
    while (at <= to - FIXED_ONE) {
        index = *src_row++;
        entry = (byte *)&palette[index];
        *red += entry[0] << FIXED_SHIFT;
        *green += entry[1] << FIXED_SHIFT;
        *blue += entry[2] << FIXED_SHIFT;
        *weight += FIXED_ONE;
        at += FIXED_ONE;
    }
    if (at < to) {
        index = *src_row++;
        entry = (byte *)&palette[index];
        pixel_weight = (row_weight * (to - at)) >> FIXED_SHIFT;
        *red += entry[0] * pixel_weight;
        *green += entry[1] * pixel_weight;
        *blue += entry[2] * pixel_weight;
        *weight += pixel_weight;
    }
}
