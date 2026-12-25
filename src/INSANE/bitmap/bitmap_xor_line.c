#include "rs3d_decls.h"

/* bitmap_xor_line: lines in exclusive-or in an 8-bit bitmap, clipped: any line, a row and a column. The row
   and the column make the outline of bitmap_xor_rect_frame; nothing calls bitmap_xor_line itself. */

/* Exclusive-ors a colour along the line from (x0, y0) to (x1, y1) in an 8-bit bitmap, clipped to a rectangle of it. */
void __cdecl bitmap_xor_line(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, uint color)
{
    int clip_x0;
    int clip_x1;
    int clip_y0;
    int clip_y1;
    int pitch;
    int count;
    int err;
    byte *dst;

    /* the clip rectangle as inclusive bounds: the given one, else the whole bitmap */
    if (clip != NULL) {
        clip_x0 = clip->x;
        clip_y0 = clip->y;
        clip_x1 = clip->x + clip->width - 1;
        clip_y1 = clip->y + clip->height - 1;
    } else {
        clip_x0 = 0;
        clip_y0 = 0;
        clip_x1 = bitmap->width - 1;
        clip_y1 = bitmap->height - 1;
    }

    /* clip in x: an end outside the bounds moves onto the bound along the line */
    if (x1 != x0) {
        if (x0 < clip_x0) {
            if (x1 < clip_x0)
                return;
            y0 = y1 + (y0 - y1) * (clip_x0 - x1) / (x0 - x1);
            x0 = clip_x0;
        } else if (x0 > clip_x1) {
            if (x1 > clip_x1)
                return;
            y0 = y1 + (y0 - y1) * (clip_x1 - x1) / (x0 - x1);
            x0 = clip_x1;
        }
        if (x1 < clip_x0) {
            y1 = y0 + (y1 - y0) * (clip_x0 - x0) / (x1 - x0);
            x1 = clip_x0;
        } else if (x1 > clip_x1) {
            y1 = y0 + (y1 - y0) * (clip_x1 - x0) / (x1 - x0);
            x1 = clip_x1;
        }
    } else {
        if (x1 < clip_x0 || x1 > clip_x1)
            return;
    }

    /* clip in y, the same way, on the ends the x clip left */
    if (y1 != y0) {
        if (y0 < clip_y0) {
            if (y1 < clip_y0)
                return;
            x0 = x1 + (x0 - x1) * (clip_y0 - y1) / (y0 - y1);
            y0 = clip_y0;
        } else if (y0 > clip_y1) {
            if (y1 > clip_y1)
                return;
            x0 = x1 + (x0 - x1) * (clip_y1 - y1) / (y0 - y1);
            y0 = clip_y1;
        }
        if (y1 < clip_y0) {
            x1 = x0 + (x1 - x0) * (clip_y0 - y0) / (y1 - y0);
            y1 = clip_y0;
        } else if (y1 > clip_y1) {
            x1 = x0 + (x1 - x0) * (clip_y1 - y0) / (y1 - y0);
            y1 = clip_y1;
        }
    } else {
        if (y1 < clip_y0 || y1 > clip_y1)
            return;
    }

    /* note: the row stride is the bitmap's width, not the record's pitch member, as in its two siblings below */
    pitch = bitmap->width;
    dst = bitmap->data + x0 + pitch * y0;
    /* from here on x1 and y1 hold the line's extents from (x0, y0), both ends drawn */
    x1 -= x0;
    y1 -= y0;
    if (x1 == 0) {
        /* one pixel, or a column */
        if (y1 == 0) {
            *dst ^= color;
        } else if (y1 > 0) {
            while (y1-- >= 0) {
                *dst ^= color;
                dst += pitch;
            }
        } else {
            while (y1++ <= 0) {
                *dst ^= color;
                dst -= pitch;
            }
        }
    } else if (y1 == 0) {
        /* a row */
        if (x1 > 0) {
            while (x1-- >= 0) {
                *dst ^= color;
                dst++;
            }
        } else {
            while (x1++ <= 0) {
                *dst ^= color;
                dst--;
            }
        }
    } else if (x1 >= 0 && y1 >= 0) {
        /* right and down: one step along the longer extent per pixel, the error term deciding the other */
        if (x1 > y1) {
            count = x1 + 1;
            err = x1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst++;
                err -= y1;
                if (err < 0) {
                    err += x1;
                    dst += pitch;
                }
            }
        } else {
            count = y1 + 1;
            err = y1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst += pitch;
                err -= x1;
                if (err < 0) {
                    err += y1;
                    dst++;
                }
            }
        }
    } else if (y1 >= 0) {
        /* left and down: the code takes the x extent's size as -x1 at each use */
        if (-x1 > y1) {
            count = -x1 + 1;
            err = -x1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst--;
                err -= y1;
                if (err < 0) {
                    err += -x1;
                    dst += pitch;
                }
            }
        } else {
            count = y1 + 1;
            err = y1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst += pitch;
                err -= -x1;
                if (err < 0) {
                    err += y1;
                    dst--;
                }
            }
        }
    } else if (x1 >= 0) {
        /* right and up: the y extent's size is -y1 */
        if (x1 > -y1) {
            count = x1 + 1;
            err = x1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst++;
                err -= -y1;
                if (err < 0) {
                    err += x1;
                    dst -= pitch;
                }
            }
        } else {
            count = -y1 + 1;
            err = -y1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst -= pitch;
                err -= x1;
                if (err < 0) {
                    err += -y1;
                    dst++;
                }
            }
        }
    } else {
        /* left and up */
        if (-x1 > -y1) {
            count = -x1 + 1;
            err = -x1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst--;
                err -= -y1;
                if (err < 0) {
                    err += -x1;
                    dst -= pitch;
                }
            }
        } else {
            count = -y1 + 1;
            err = -y1 >> 1;
            while (count-- > 0) {
                *dst ^= color;
                dst -= pitch;
                err -= -x1;
                if (err < 0) {
                    err += -y1;
                    dst--;
                }
            }
        }
    }
}

/* Exclusive-ors color into a run of width bytes along row y of an 8-bit bitmap, clipped to the clip rectangle or the bitmap. */
void __cdecl bitmap_xor_hline(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, uint color)
{
    byte *dst;

    if (clip == NULL) {
        if (x < 0) {
            width += x;
            x = 0;
        }
        /* note: an unsigned compare, so a run wholly left of column 0 with at least one column between them (its
           width now negative) is stretched to the whole row */
        if ((uint)(x + width) > bitmap->width)
            width = bitmap->width - x;
        if (y < 0 || (uint)y > bitmap->height - 1)
            return;
    } else {
        if (x < clip->x) {
            width += x - clip->x;
            x = clip->x;
        }
        if (x + width > clip->x + clip->width)
            width = clip->x + clip->width - x;
        if (y < clip->y || y > clip->y + clip->height - 1)
            return;
    }
    if (width <= 0)
        return;
    /* note: the row stride is the bitmap's width, not the record's pitch member */
    dst = bitmap->data + bitmap->width * y + x;
    while (width--) {
        *dst ^= color;
        dst++;
    }
}

/* Exclusive-ors color into a run of height bytes down column x of an 8-bit bitmap, clipped to the clip rectangle or the bitmap. */
void __cdecl bitmap_xor_vline(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int height, uint color)
{
    int pitch;
    byte *dst;

    /* note: the row stride is the bitmap's width, not the record's pitch member */
    pitch = bitmap->width;
    if (clip == NULL) {
        if (y < 0) {
            height += y;
            y = 0;
        }
        /* note: an unsigned compare, so a column wholly above row 0 with at least one row between them (its height
           now negative) is stretched to the whole column */
        if ((uint)(y + height) > bitmap->height)
            height = bitmap->height - y;
        if (x < 0 || (uint)x > bitmap->width - 1)
            return;
    } else {
        if (y < clip->y) {
            height += y - clip->y;
            y = clip->y;
        }
        if (y + height > clip->y + clip->height)
            height = clip->y + clip->height - y;
        if (x < clip->x || x > clip->x + clip->width - 1)
            return;
    }
    /* note: no test of the clipped height, which bitmap_xor_hline makes of its width: a column wholly above or below
       the clip rectangle, or wholly below the bitmap, with at least one row between them gets a negative count here,
       and the loop below, which stops only at zero, runs on past the bitmap */
    dst = bitmap->data + pitch * y + x;
    while (height--) {
        *dst ^= color;
        dst += pitch;
    }
}
