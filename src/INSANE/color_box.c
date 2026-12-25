#include "rs3d_decls.h"

/* color_box: INSANE's colour quantizer, of the median-cut kind: it cuts the colour cube into boxes, each
   time the box with the largest deviation, at its mean, and keeps them in bitmap_color_boxes. Sweet uses it
   for a quick search in a palette: before it scales an image smoothly, swe_GraphicLoadImage has
   bitmap_build_color_boxes make a table of 256 boxes for the palette, and for each colour
   bitmap_find_color_box then gives the palette index kept with the box the colour lies in. */

/* Adds weight to counts[pixel] for every 8-bit pixel of the bitmap, or of the rectangle rect in
   it, after clearing the 256 counts when clear is set. */
void __cdecl bitmap_count_colors(bitmap *bitmap, bitmap_clip_rect *rect, int *counts, int weight, int clear)
{
    byte *pixel;
    bitmap_clip_rect full_rect;
    int pixels_left;
    int rows_left;

    if (rect == NULL) {
        rect = &full_rect;
        full_rect.x = full_rect.y = 0;
        full_rect.width = bitmap->width;
        full_rect.height = bitmap->height;
    }
    if (clear != 0)
        memory_fill(counts, 0, 256 * sizeof(int));

    /* note: never taken, since rect was set above */
    if (rect == NULL) {
        pixel = bitmap->data;
        for (pixels_left = bitmap->width * bitmap->height * bitmap->bytes_per_pixel;
             pixels_left != 0; pixels_left--) {
            counts[*pixel] += weight;
            pixel++;
        }
    } else {
        /* note: the rows are width apart, not pitch */
        pixel = bitmap->data + rect->x + rect->y * bitmap->width;
        for (rows_left = rect->height; rows_left != 0; rows_left--) {
            for (pixels_left = rect->width; pixels_left != 0; pixels_left--) {
                counts[*pixel] += weight;
                pixel++;
            }
            pixel += bitmap->width - rect->width;
        }
    }
}

/* Reduces a palette to num_boxes colors by median cut: starts from one box over the whole color
   cube, splits boxes until there are num_boxes, sorts them by brightness, and writes their mean
   colors and weights where asked. */
void __cdecl bitmap_quantize_colors(byte *palette, int *counts, int num_colors, int num_boxes,
                                    char *out_palette, int *out_counts)
{
    int channel;
    int box;
    int brightness;
    int next_brightness;
    int swapped;
    bitmap_color_box swap_box;

    for (channel = 0; channel < 3; channel++) {
        bitmap_color_boxes[0].min[channel] = 0;
        bitmap_color_boxes[0].max[channel] = 256;
    }
    bitmap_calc_color_box(bitmap_color_boxes, palette, num_colors, counts);

    for (bitmap_num_color_boxes = 1; bitmap_num_color_boxes < num_boxes; bitmap_num_color_boxes++)
        bitmap_split_color_box(bitmap_color_boxes, bitmap_num_color_boxes, palette, num_colors,
                               counts);

    do {
        swapped = 0;
        for (box = 0; box < num_boxes - 1; box++) {
            brightness = bitmap_color_boxes[box].mean[0] * 3 + bitmap_color_boxes[box].mean[1] * 5 +
                         bitmap_color_boxes[box].mean[2] * 2;
            next_brightness = bitmap_color_boxes[box + 1].mean[0] * 3 +
                              bitmap_color_boxes[box + 1].mean[1] * 5 +
                              bitmap_color_boxes[box + 1].mean[2] * 2;
            if (brightness > next_brightness) {
                swap_box = bitmap_color_boxes[box];
                bitmap_color_boxes[box] = bitmap_color_boxes[box + 1];
                bitmap_color_boxes[box + 1] = swap_box;
                swapped = 1;
            }
        }
    } while (swapped != 0);

    for (box = 0; box < num_boxes; box++) {
        if (out_palette != NULL) {
            out_palette[box * 4] = (char)bitmap_color_boxes[box].mean[0];
            out_palette[box * 4 + 1] = (char)bitmap_color_boxes[box].mean[1];
            out_palette[box * 4 + 2] = (char)bitmap_color_boxes[box].mean[2];
        }
        if (out_counts != NULL)
            out_counts[box] = bitmap_color_boxes[box].count;
    }
}

/* Quantizes the count palette entries from first into count color boxes, all entries weighted
   alike, and writes one record per box: its bounds, the palette index of the first of those entries
   inside it, and the number of boxes. */
int __cdecl bitmap_build_color_boxes(bitmap_color_box_entry *out, uint *palette, int first,
                                     int count)
{
    int blue;
    int red;
    int green;
    int i;
    int counts[1024];
    int index;

    for (i = 0; i < 1024; i++)
        counts[i] = 10;
    bitmap_quantize_colors((byte *)(palette + first), counts, count, count, NULL, NULL);

    for (i = 0; i < count; i++) {
        /* note: in the original the index stays unset when no entry falls inside the box */
        for (index = 0; index < count; index++) {
            red = palette[index + first] & 0xff;
            green = (palette[index + first] >> 8) & 0xff;
            blue = (palette[index + first] >> 16) & 0xff;
            if (red >= bitmap_color_boxes[i].min[0] && red < bitmap_color_boxes[i].max[0] &&
                green >= bitmap_color_boxes[i].min[1] && green < bitmap_color_boxes[i].max[1] &&
                blue >= bitmap_color_boxes[i].min[2] && blue < bitmap_color_boxes[i].max[2]) {
                out[i].index = (byte)(first + index);
                break;
            }
        }
        if (index == count) {
            /* not in the original: no entry falls inside the box, so its range holds no color */
            out[i].index = 0;
            out[i].min_r = out[i].min_g = out[i].min_b = 1;
            out[i].max_r = out[i].max_g = out[i].max_b = 0;
            out[i].num_boxes = (byte)count;
            continue;
        }
        out[i].min_r = (byte)bitmap_color_boxes[i].min[0];
        out[i].min_g = (byte)bitmap_color_boxes[i].min[1];
        out[i].min_b = (byte)bitmap_color_boxes[i].min[2];
        out[i].num_boxes = (byte)count;
        out[i].max_r = (byte)(bitmap_color_boxes[i].max[0] - 1);
        out[i].max_g = (byte)(bitmap_color_boxes[i].max[1] - 1);
        out[i].max_b = (byte)(bitmap_color_boxes[i].max[2] - 1);
    }
    return 0;
}

/* Returns the palette index of the first color box of the table that contains (r, g, b), or 0 when
   none does. */
int __cdecl bitmap_find_color_box(bitmap_color_box_entry *boxes, int count, byte r, byte g, byte b)
{
    int boxes_left;

    boxes_left = count;
    while (boxes_left--) {
        if (r >= boxes->min_r && r <= boxes->max_r && g >= boxes->min_g && g <= boxes->max_g &&
            b >= boxes->min_b && b <= boxes->max_b)
            return boxes->index;
        boxes++;
    }
    return 0;
}

/* Measures a color box over the first count palette entries: the total weight of the entries inside
   it, their mean color rounded up, and per channel the weighted sum of the squares less the weight
   times that mean squared: the total squared deviation where the mean is whole, less than that where
   it was rounded up (it can fall below 0). An empty box gets -1.0 there and keeps the mean it had. */
void __cdecl bitmap_calc_color_box(bitmap_color_box *box, byte *palette, int count, int *counts)
{
    double sum[3];
    int ch;
    double sum_sq[3];
    int index;
    byte *entry;

    for (ch = 0; ch < 3; ch++) {
        sum[ch] = 0.0;
        sum_sq[ch] = 0.0;
        box->var[ch] = 0.0;
    }
    box->count = 0;

    entry = palette;
    for (index = 0; index < count; index++) {
        if (counts[index] != 0 &&
            entry[0] >= box->min[0] && entry[0] < box->max[0] &&
            entry[1] >= box->min[1] && entry[1] < box->max[1] &&
            entry[2] >= box->min[2] && entry[2] < box->max[2]) {
            box->count += counts[index];
            for (ch = 0; ch < 3; ch++) {
                sum[ch] += (double)entry[ch] * (double)counts[index];
                sum_sq[ch] += (double)entry[ch] * (double)entry[ch] * (double)counts[index];
            }
        }
        entry += 4;
    }

    if (box->count != 0) {
        for (ch = 0; ch < 3; ch++) {
            box->mean[ch] = (int)(((double)box->count + sum[ch] - 1.0) / (double)box->count);
            box->var[ch] = sum_sq[ch] -
                           (double)box->count * (double)box->mean[ch] * (double)box->mean[ch];
        }
    } else {
        for (ch = 0; ch < 3; ch++)
            box->var[ch] = -1.0;
    }
}

/* Splits the color box with the largest squared deviation on any channel in two: copies it into slot
   num_boxes, cuts both at its mean on that channel and measures them again. Where no deviation is
   above 0, that is box 0, on channel 0. */
void __cdecl bitmap_split_color_box(bitmap_color_box *boxes, int num_boxes, byte *palette,
                                    int num_colors, int *counts)
{
    double best_var;
    int channel;
    int box;
    int best_box;
    int best_channel;

    best_box = 0;
    best_channel = 0;
    best_var = 0.0;
    for (box = 0; box < num_boxes; box++) {
        if (boxes[box].count != 0) {
            for (channel = 0; channel < 3; channel++) {
                if (boxes[box].var[channel] > best_var) {
                    best_var = boxes[box].var[channel];
                    best_box = box;
                    best_channel = channel;
                }
            }
        }
    }

    boxes[num_boxes] = boxes[best_box];
    boxes[best_box].max[best_channel] = boxes[best_box].mean[best_channel];
    boxes[num_boxes].min[best_channel] = boxes[best_box].max[best_channel];
    bitmap_calc_color_box(&boxes[best_box], palette, num_colors, counts);
    bitmap_calc_color_box(&boxes[num_boxes], palette, num_colors, counts);
}
