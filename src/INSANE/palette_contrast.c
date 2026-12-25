#include "rs3d_decls.h"

/* palette_contrast: contrast and brightness of a palette. palette_apply_contrast changes a palette's colours
   by the two, which Sweet does with the palette of each graphic it loads and again for its highlighted copy;
   the search for the darkest and the brightest entry and the contrast that would stretch a palette to the
   full range are not used. A palette is taken as bytes, four an entry: the three channels, then a fourth
   byte that is copied unchanged. */

/* The darkest and the brightest of count entries from first by the sum of their three channels, as positions from first. */
void __cdecl palette_find_extremes(byte *palette, int first, int count, int *darkest, int *brightest)
{
    int max_sum;
    int min_sum;
    int at;
    byte *entry;
    int sum;

    max_sum = 0;
    min_sum = 1000;
    entry = palette + first * 4;
    for (at = 0; at < count; at++) {
        sum = *entry++;
        sum += *entry++;
        sum += *entry++;
        entry++; /* the fourth byte */
        /* note: the first entry is never taken as the brightest, and since max_sum starts at 0 the second entry
           always is, until a later one at least as bright comes (a tie goes to the later entry, as it does for the
           darkest); the positions written count from first, where palette_find_color adds first to the index it
           returns */
        if (at != 0 && sum >= max_sum) {
            max_sum = sum;
            if (brightest != NULL) {
                *brightest = at;
            }
        }
        if (sum <= min_sum) {
            min_sum = sum;
            if (darkest != NULL) {
                *darkest = at;
            }
        }
    }
}

/* The contrast and brightness (palette_apply_contrast's units, clamped to -100..100) stretching the channels to 0..255. */
void __cdecl palette_calc_contrast(byte *palette, int count, int *contrast, int *brightness)
{
    int max_channel;
    int at;
    int min_channel;

    max_channel = -1;
    min_channel = 256;
    for (at = 0; at < count; at++) {
        if (palette[at * 4] > max_channel) {
            max_channel = palette[at * 4];
        }
        if (palette[at * 4 + 1] > max_channel) {
            max_channel = palette[at * 4 + 1];
        }
        if (palette[at * 4 + 2] > max_channel) {
            max_channel = palette[at * 4 + 2];
        }
        if (palette[at * 4] < min_channel) {
            min_channel = palette[at * 4];
        }
        if (palette[at * 4 + 1] < min_channel) {
            min_channel = palette[at * 4 + 1];
        }
        if (palette[at * 4 + 2] < min_channel) {
            min_channel = palette[at * 4 + 2];
        }
    }
    /* note: with no range (a count of 0 or less, or every channel the same value) *contrast and *brightness are not
       set, and the clamps below then apply to whatever the caller left in them */
    if (max_channel > min_channel) {
        *contrast = 0x7f80 / (max_channel - min_channel) - 128; /* 0x7f80 is 255 * 128 */
        *brightness = (128 - min_channel) * 255 / (max_channel - min_channel) - 128;
    }
    if (*contrast > 100) {
        *contrast = 100;
    }
    if (*contrast < -100) {
        *contrast = -100;
    }
    if (*brightness > 100) {
        *brightness = 100;
    }
    if (*brightness < -100) {
        *brightness = -100;
    }
}

/* Copies count entries from src to dst, each channel made channel * (contrast + 128) / 128 - contrast + brightness,
   clamped to 0..255; the fourth byte as it is. */
void __cdecl palette_apply_contrast(byte *dst, int count, int contrast, int brightness, byte *src)
{
    int at;
    int scaled;

    for (at = 0; at < count; at++) {
        scaled = src[at * 4] * (contrast + 128) / 128 - contrast + brightness;
        scaled = scaled > 255 ? 255 : (scaled < 0 ? 0 : scaled);
        dst[at * 4] = (byte)scaled;
        scaled = src[at * 4 + 1] * (contrast + 128) / 128 - contrast + brightness;
        scaled = scaled > 255 ? 255 : (scaled < 0 ? 0 : scaled);
        dst[at * 4 + 1] = (byte)scaled;
        scaled = src[at * 4 + 2] * (contrast + 128) / 128 - contrast + brightness;
        scaled = scaled > 255 ? 255 : (scaled < 0 ? 0 : scaled);
        dst[at * 4 + 2] = (byte)scaled;
        dst[at * 4 + 3] = src[at * 4 + 3];
    }
}
