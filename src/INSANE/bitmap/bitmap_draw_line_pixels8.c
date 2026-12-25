#include "rs3d_decls.h"

/* bitmap_draw_line_pixels8: draws a clipped line in an 8-bit bitmap with a repeating row of pixels in place
   of one colour. In the program it only draws the rows of bitmap_tile_rect's rectangles. */

/* Draws the line from (x0, y0) to (x1, y1) into an 8-bit bitmap, taking each pixel from a source row that repeats every src_width bytes, clipped to a rectangle of the bitmap (its whole extent where clip is NULL). */
void __cdecl bitmap_draw_line_pixels8(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1,
                                      int src_width, byte *src_row)
{
    int clip_x0;    /* the clip rectangle's first and last columns and rows, both included */
    int clip_x1;
    int clip_y0;
    int clip_y1;
    int pitch;      /* bytes from one row of the bitmap to the next */
    byte *dst;      /* the pixel drawn next */
    int dx;         /* the line's runs in x and in y, from (x0, y0) to (x1, y1) */
    int dy;
    int count;      /* pixels left to draw */
    int err;        /* the error term of the minor axis */
    int src_x;      /* the source row's pixel drawn next */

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

    /* Clip in x: an end outside the rectangle moves to its edge along the line; nothing is drawn where both ends lie
       beyond one edge, or where a vertical line lies outside. */
    /* note: with an empty clip rectangle (width 0: clip_x1 == clip_x0 - 1), a line whose x0 lies beyond one edge and
       whose x1 lies on that edge divides by zero below, x1 - x0 being 0 once x0 has moved to the edge; the y clip does
       the same with height 0 */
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
    } else if (x1 < clip_x0 || x1 > clip_x1) {
        return;
    }

    /* Clip in y, the same way. */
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
    } else if (y1 < clip_y0 || y1 > clip_y1) {
        return;
    }

    /* note: the row step is the bitmap's width, not its pitch member, by which bitmap_draw_line_pixels steps the rows
       of a bitmap of 1-byte pixels; the two differ for a bitmap whose rows are padded */
    pitch = bitmap->width;
    dst = bitmap->data + x0 + pitch * y0;
    dx = x1 - x0;   /* the original keeps the two runs in x1 and y1 */
    dy = y1 - y0;

    /* Each case draws count pixels from (x0, y0) to (x1, y1): one step along the major axis per pixel, and one along
       the minor axis where the error term goes below 0 (Bresenham); the source index wraps back to 0 at src_width. */
    /* note: src_x starts at 0 at the clipped start point, so the pattern of a line clipped at its start begins at the
       clip edge rather than at the (x0, y0) the caller gave */
    if (dx == 0) {
        if (dy == 0) {
            *dst = *src_row;
        } else if (dy > 0) {
            dy++;   /* the straight cases step the run itself, then count it */
            count = dy;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst += pitch;
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            dy--;
            count = -dy;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst -= pitch;
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    } else if (dy == 0) {
        if (dx > 0) {
            dx++;
            count = dx;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst++;
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            dx--;
            count = -dx;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst--;
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    } else if (dx >= 0 && dy >= 0) {
        /* dx > 0, dy > 0: the runs' lengths are dx and dy */
        if (dx > dy) {
            count = dx + 1;
            err = dx >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst++;
                err -= dy;
                if (err < 0) {
                    err += dx;
                    dst += pitch;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            count = dy + 1;
            err = dy >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst += pitch;
                err -= dx;
                if (err < 0) {
                    err += dy;
                    dst++;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    } else if (dy >= 0) {
        /* dx < 0, dy > 0: the runs' lengths are -dx and dy */
        if (-dx > dy) {
            count = -dx + 1;
            err = -dx >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst--;
                err -= dy;
                if (err < 0) {
                    err += -dx;
                    dst += pitch;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            count = dy + 1;
            err = dy >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst += pitch;
                err -= -dx;
                if (err < 0) {
                    err += dy;
                    dst--;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    } else if (dx >= 0) {
        /* dx > 0, dy < 0: the runs' lengths are dx and -dy */
        if (dx > -dy) {
            count = dx + 1;
            err = dx >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst++;
                err -= -dy;
                if (err < 0) {
                    err += dx;
                    dst -= pitch;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            count = -dy + 1;
            err = -dy >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst -= pitch;
                err -= dx;
                if (err < 0) {
                    err += -dy;
                    dst++;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    } else {
        /* dx < 0, dy < 0: the runs' lengths are -dx and -dy */
        if (-dx > -dy) {
            count = -dx + 1;
            err = -dx >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst--;
                err -= -dy;
                if (err < 0) {
                    err += -dx;
                    dst -= pitch;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        } else {
            count = -dy + 1;
            err = -dy >> 1;
            src_x = 0;
            while (count-- > 0) {
                *dst = src_row[src_x];
                dst -= pitch;
                err -= -dx;
                if (err < 0) {
                    err += -dy;
                    dst--;
                }
                src_x++;
                if (src_x == src_width)
                    src_x = 0;
            }
        }
    }
}
