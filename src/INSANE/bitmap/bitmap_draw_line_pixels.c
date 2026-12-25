#include "rs3d_decls.h"

/* bitmap_draw_line_pixels: draws a line whose pixels are taken from a row of source pixels, spread over the
   line's length. bitmap_stretch_blit draws each row of a scaled image with it. The source pixels are spread
   over the part of the line that is left after clipping, not over the whole line. */

/* Draws the line from (x0, y0) to (x1, y1), clipped to a rectangle of the bitmap (its whole extent
   when clip is NULL), each pixel a copy of one of src_row, whose pixels are of the bitmap's own
   size. The src_width source pixels are spread over what the clipping leaves of the line: a part of
   the line that is cut off takes none of them with it. Nothing is drawn where a pixel is not of 1
   to 4 bytes. */
void __cdecl bitmap_draw_line_pixels(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, int src_width, byte *src_row)
{
    int min_x;
    int max_x;
    int min_y;
    int max_y;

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

    /* Clip the line to the columns min_x..max_x, then to the rows min_y..max_y, moving the end
       points along the line. */
    if (x1 != x0) {
        if (x0 < min_x) {
            if (x1 < min_x) {
                return;
            }
            y0 = y1 + (y0 - y1) * (min_x - x1) / (x0 - x1);
            x0 = min_x;
        } else if (x0 > max_x) {
            if (x1 > max_x) {
                return;
            }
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
    } else {
        if (x1 < min_x || x1 > max_x) {
            return;
        }
    }
    if (y1 != y0) {
        if (y0 < min_y) {
            if (y1 < min_y) {
                return;
            }
            x0 = x1 + (x0 - x1) * (min_y - y1) / (y0 - y1);
            y0 = min_y;
        } else if (y0 > max_y) {
            if (y1 > max_y) {
                return;
            }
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
    } else {
        if (y1 < min_y || y1 > max_y) {
            return;
        }
    }

    /* One case per pixel size, each the same walk. Each case first turns x1 and y1 into the
       line's extents (x1 - x0, y1 - y0); -x1 and -y1 are their sizes where they are negative. A
       walk along one axis widens its extent by one, to count both end points; a slanted walk steps
       dst along the longer axis and, through err, along the other one. Every step copies one
       pixel from src_row, and src_err moves src_row through src_width source pixels over the
       walk's length. */
    switch (bitmap->bytes_per_pixel) {
    case 1: {
        int pitch8;
        int n8;
        int err8;
        int src_err8;
        byte *dst8;

        pitch8 = bitmap->pitch;
        dst8 = bitmap->data + x0 + pitch8 * y0;
        x1 -= x0;
        y1 -= y0;
        if (x1 == 0) {
            if (y1 == 0) {
                *dst8 = *src_row;
            } else if (y1 > 0) {
                y1 += 1;
                n8 = y1;
                src_err8 = y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += pitch8;
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += y1;
                        src_row += 1;
                    }
                }
            } else {
                y1 -= 1;
                n8 = -y1;
                src_err8 = -y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= pitch8;
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -y1;
                        src_row += 1;
                    }
                }
            }
        } else if (y1 == 0) {
            if (x1 >= 0) {
                x1 += 1;
                n8 = x1;
                src_err8 = x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += 1;
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += x1;
                        src_row += 1;
                    }
                }
            } else {
                x1 -= 1;
                n8 = -x1;
                src_err8 = -x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= 1;
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -x1;
                        src_row += 1;
                    }
                }
            }
        } else if (x1 >= 0 && y1 >= 0) {
            if (x1 > y1) {
                n8 = x1 + 1;
                err8 = x1 >> 1;
                src_err8 = x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += 1;
                    err8 -= y1;
                    if (err8 < 0) {
                        err8 += x1;
                        dst8 += pitch8;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += x1 + 1;
                        src_row += 1;
                    }
                }
            } else {
                n8 = y1 + 1;
                err8 = y1 >> 1;
                src_err8 = y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += pitch8;
                    err8 -= x1;
                    if (err8 < 0) {
                        err8 += y1;
                        dst8 += 1;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += y1 + 1;
                        src_row += 1;
                    }
                }
            }
        } else if (y1 >= 0) {
            if (-x1 > y1) {
                n8 = -x1 + 1;
                err8 = -x1 >> 1;
                src_err8 = -x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= 1;
                    err8 -= y1;
                    if (err8 < 0) {
                        err8 += -x1;
                        dst8 += pitch8;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -x1 + 1;
                        src_row += 1;
                    }
                }
            } else {
                n8 = y1 + 1;
                err8 = y1 >> 1;
                src_err8 = y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += pitch8;
                    err8 -= -x1;
                    if (err8 < 0) {
                        err8 += y1;
                        dst8 -= 1;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += y1 + 1;
                        src_row += 1;
                    }
                }
            }
        } else if (x1 >= 0) {
            if (x1 > -y1) {
                n8 = x1 + 1;
                err8 = x1 >> 1;
                src_err8 = x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 += 1;
                    err8 -= -y1;
                    if (err8 < 0) {
                        err8 += x1;
                        dst8 -= pitch8;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += x1 + 1;
                        src_row += 1;
                    }
                }
            } else {
                n8 = -y1 + 1;
                err8 = -y1 >> 1;
                src_err8 = -y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= pitch8;
                    err8 -= x1;
                    if (err8 < 0) {
                        err8 += -y1;
                        dst8 += 1;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -y1 + 1;
                        src_row += 1;
                    }
                }
            }
        } else {
            if (-x1 > -y1) {
                n8 = -x1 + 1;
                err8 = -x1 >> 1;
                src_err8 = -x1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= 1;
                    err8 -= -y1;
                    if (err8 < 0) {
                        err8 += -x1;
                        dst8 -= pitch8;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -x1 + 1;
                        src_row += 1;
                    }
                }
            } else {
                n8 = -y1 + 1;
                err8 = -y1 >> 1;
                src_err8 = -y1;
                while (n8-- > 0) {
                    *dst8 = *src_row;
                    dst8 -= pitch8;
                    err8 -= -x1;
                    if (err8 < 0) {
                        err8 += -y1;
                        dst8 -= 1;
                    }
                    src_err8 -= src_width;
                    while (src_err8 < 0) {
                        src_err8 += -y1 + 1;
                        src_row += 1;
                    }
                }
            }
        }
        break;
    }
    case 2: {
        int pitch16;
        int n16;
        int err16;
        int src_err16;
        byte *dst16;

        pitch16 = bitmap->pitch;
        dst16 = bitmap->data + x0 * 2 + pitch16 * y0;
        x1 -= x0;
        y1 -= y0;
        if (x1 == 0) {
            if (y1 == 0) {
                *(ushort *)dst16 = *(ushort *)src_row;
            } else if (y1 > 0) {
                y1 += 1;
                n16 = y1;
                src_err16 = y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += pitch16;
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += y1;
                        src_row += 2;
                    }
                }
            } else {
                y1 -= 1;
                n16 = -y1;
                src_err16 = -y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= pitch16;
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -y1;
                        src_row += 2;
                    }
                }
            }
        } else if (y1 == 0) {
            if (x1 >= 0) {
                x1 += 1;
                n16 = x1;
                src_err16 = x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += 2;
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += x1;
                        src_row += 2;
                    }
                }
            } else {
                x1 -= 1;
                n16 = -x1;
                src_err16 = -x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= 2;
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -x1;
                        src_row += 2;
                    }
                }
            }
        } else if (x1 >= 0 && y1 >= 0) {
            if (x1 > y1) {
                n16 = x1 + 1;
                err16 = x1 >> 1;
                src_err16 = x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += 2;
                    err16 -= y1;
                    if (err16 < 0) {
                        err16 += x1;
                        dst16 += pitch16;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += x1 + 1;
                        src_row += 2;
                    }
                }
            } else {
                n16 = y1 + 1;
                err16 = y1 >> 1;
                src_err16 = y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += pitch16;
                    err16 -= x1;
                    if (err16 < 0) {
                        err16 += y1;
                        dst16 += 2;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += y1 + 1;
                        src_row += 2;
                    }
                }
            }
        } else if (y1 >= 0) {
            if (-x1 > y1) {
                n16 = -x1 + 1;
                err16 = -x1 >> 1;
                src_err16 = -x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= 2;
                    err16 -= y1;
                    if (err16 < 0) {
                        err16 += -x1;
                        dst16 += pitch16;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -x1 + 1;
                        src_row += 2;
                    }
                }
            } else {
                n16 = y1 + 1;
                err16 = y1 >> 1;
                src_err16 = y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += pitch16;
                    err16 -= -x1;
                    if (err16 < 0) {
                        err16 += y1;
                        dst16 -= 2;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += y1 + 1;
                        src_row += 2;
                    }
                }
            }
        } else if (x1 >= 0) {
            if (x1 > -y1) {
                n16 = x1 + 1;
                err16 = x1 >> 1;
                src_err16 = x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 += 2;
                    err16 -= -y1;
                    if (err16 < 0) {
                        err16 += x1;
                        dst16 -= pitch16;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += x1 + 1;
                        src_row += 2;
                    }
                }
            } else {
                n16 = -y1 + 1;
                err16 = -y1 >> 1;
                src_err16 = -y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= pitch16;
                    err16 -= x1;
                    if (err16 < 0) {
                        err16 += -y1;
                        dst16 += 2;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -y1 + 1;
                        src_row += 2;
                    }
                }
            }
        } else {
            if (-x1 > -y1) {
                n16 = -x1 + 1;
                err16 = -x1 >> 1;
                src_err16 = -x1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= 2;
                    err16 -= -y1;
                    if (err16 < 0) {
                        err16 += -x1;
                        dst16 -= pitch16;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -x1 + 1;
                        src_row += 2;
                    }
                }
            } else {
                n16 = -y1 + 1;
                err16 = -y1 >> 1;
                src_err16 = -y1;
                while (n16-- > 0) {
                    *(ushort *)dst16 = *(ushort *)src_row;
                    dst16 -= pitch16;
                    err16 -= -x1;
                    if (err16 < 0) {
                        err16 += -y1;
                        dst16 -= 2;
                    }
                    src_err16 -= src_width;
                    while (src_err16 < 0) {
                        src_err16 += -y1 + 1;
                        src_row += 2;
                    }
                }
            }
        }
        break;
    }
    case 3: {
        int pitch24;
        int n24;
        int err24;
        int src_err24;
        byte *dst24;

        pitch24 = bitmap->pitch;
        dst24 = bitmap->data + x0 * 3 + pitch24 * y0;
        x1 -= x0;
        y1 -= y0;
        if (x1 == 0) {
            if (y1 == 0) {
                dst24[0] = src_row[0];
                dst24[1] = src_row[1];
                dst24[2] = src_row[2];
            } else if (y1 > 0) {
                y1 += 1;
                n24 = y1;
                src_err24 = y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += pitch24;
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += y1;
                        src_row += 3;
                    }
                }
            } else {
                y1 -= 1;
                n24 = -y1;
                src_err24 = -y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= pitch24;
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -y1;
                        src_row += 3;
                    }
                }
            }
        } else if (y1 == 0) {
            if (x1 >= 0) {
                x1 += 1;
                n24 = x1;
                src_err24 = x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += 3;
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += x1;
                        src_row += 3;
                    }
                }
            } else {
                x1 -= 1;
                n24 = -x1;
                src_err24 = -x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= 3;
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -x1;
                        src_row += 3;
                    }
                }
            }
        } else if (x1 >= 0 && y1 >= 0) {
            if (x1 > y1) {
                n24 = x1 + 1;
                err24 = x1 >> 1;
                src_err24 = x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += 3;
                    err24 -= y1;
                    if (err24 < 0) {
                        err24 += x1;
                        dst24 += pitch24;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += x1 + 1;
                        src_row += 3;
                    }
                }
            } else {
                n24 = y1 + 1;
                err24 = y1 >> 1;
                src_err24 = y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += pitch24;
                    err24 -= x1;
                    if (err24 < 0) {
                        err24 += y1;
                        dst24 += 3;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += y1 + 1;
                        src_row += 3;
                    }
                }
            }
        } else if (y1 >= 0) {
            if (-x1 > y1) {
                n24 = -x1 + 1;
                err24 = -x1 >> 1;
                src_err24 = -x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= 3;
                    err24 -= y1;
                    if (err24 < 0) {
                        err24 += -x1;
                        dst24 += pitch24;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -x1 + 1;
                        src_row += 3;
                    }
                }
            } else {
                n24 = y1 + 1;
                err24 = y1 >> 1;
                src_err24 = y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += pitch24;
                    err24 -= -x1;
                    if (err24 < 0) {
                        err24 += y1;
                        dst24 -= 3;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += y1 + 1;
                        src_row += 3;
                    }
                }
            }
        } else if (x1 >= 0) {
            if (x1 > -y1) {
                n24 = x1 + 1;
                err24 = x1 >> 1;
                src_err24 = x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 += 3;
                    err24 -= -y1;
                    if (err24 < 0) {
                        err24 += x1;
                        dst24 -= pitch24;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += x1 + 1;
                        src_row += 3;
                    }
                }
            } else {
                n24 = -y1 + 1;
                err24 = -y1 >> 1;
                src_err24 = -y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= pitch24;
                    err24 -= x1;
                    if (err24 < 0) {
                        err24 += -y1;
                        dst24 += 3;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -y1 + 1;
                        src_row += 3;
                    }
                }
            }
        } else {
            if (-x1 > -y1) {
                n24 = -x1 + 1;
                err24 = -x1 >> 1;
                src_err24 = -x1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= 3;
                    err24 -= -y1;
                    if (err24 < 0) {
                        err24 += -x1;
                        dst24 -= pitch24;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -x1 + 1;
                        src_row += 3;
                    }
                }
            } else {
                n24 = -y1 + 1;
                err24 = -y1 >> 1;
                src_err24 = -y1;
                while (n24-- > 0) {
                    dst24[0] = src_row[0];
                    dst24[1] = src_row[1];
                    dst24[2] = src_row[2];
                    dst24 -= pitch24;
                    err24 -= -x1;
                    if (err24 < 0) {
                        err24 += -y1;
                        dst24 -= 3;
                    }
                    src_err24 -= src_width;
                    while (src_err24 < 0) {
                        src_err24 += -y1 + 1;
                        src_row += 3;
                    }
                }
            }
        }
        break;
    }
    case 4: {
        int pitch32;
        int n32;
        int err32;
        int src_err32;
        byte *dst32;

        pitch32 = bitmap->pitch;
        dst32 = bitmap->data + x0 * 4 + pitch32 * y0;
        x1 -= x0;
        y1 -= y0;
        if (x1 == 0) {
            if (y1 == 0) {
                *(uint *)dst32 = *(uint *)src_row;
            } else if (y1 > 0) {
                y1 += 1;
                n32 = y1;
                src_err32 = y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += pitch32;
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += y1;
                        src_row += 4;
                    }
                }
            } else {
                y1 -= 1;
                n32 = -y1;
                src_err32 = -y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= pitch32;
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -y1;
                        src_row += 4;
                    }
                }
            }
        } else if (y1 == 0) {
            if (x1 >= 0) {
                x1 += 1;
                n32 = x1;
                src_err32 = x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += 4;
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += x1;
                        src_row += 4;
                    }
                }
            } else {
                x1 -= 1;
                n32 = -x1;
                src_err32 = -x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= 4;
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -x1;
                        src_row += 4;
                    }
                }
            }
        } else if (x1 >= 0 && y1 >= 0) {
            if (x1 > y1) {
                n32 = x1 + 1;
                err32 = x1 >> 1;
                src_err32 = x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += 4;
                    err32 -= y1;
                    if (err32 < 0) {
                        err32 += x1;
                        dst32 += pitch32;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += x1 + 1;
                        src_row += 4;
                    }
                }
            } else {
                n32 = y1 + 1;
                err32 = y1 >> 1;
                src_err32 = y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += pitch32;
                    err32 -= x1;
                    if (err32 < 0) {
                        err32 += y1;
                        dst32 += 4;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += y1 + 1;
                        src_row += 4;
                    }
                }
            }
        } else if (y1 >= 0) {
            if (-x1 > y1) {
                n32 = -x1 + 1;
                err32 = -x1 >> 1;
                src_err32 = -x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= 4;
                    err32 -= y1;
                    if (err32 < 0) {
                        err32 += -x1;
                        dst32 += pitch32;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -x1 + 1;
                        src_row += 4;
                    }
                }
            } else {
                n32 = y1 + 1;
                err32 = y1 >> 1;
                src_err32 = y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += pitch32;
                    err32 -= -x1;
                    if (err32 < 0) {
                        err32 += y1;
                        dst32 -= 4;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += y1 + 1;
                        src_row += 4;
                    }
                }
            }
        } else if (x1 >= 0) {
            if (x1 > -y1) {
                n32 = x1 + 1;
                err32 = x1 >> 1;
                src_err32 = x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 += 4;
                    err32 -= -y1;
                    if (err32 < 0) {
                        err32 += x1;
                        dst32 -= pitch32;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += x1 + 1;
                        src_row += 4;
                    }
                }
            } else {
                n32 = -y1 + 1;
                err32 = -y1 >> 1;
                src_err32 = -y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= pitch32;
                    err32 -= x1;
                    if (err32 < 0) {
                        err32 += -y1;
                        dst32 += 4;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -y1 + 1;
                        src_row += 4;
                    }
                }
            }
        } else {
            if (-x1 > -y1) {
                n32 = -x1 + 1;
                err32 = -x1 >> 1;
                src_err32 = -x1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= 4;
                    err32 -= -y1;
                    if (err32 < 0) {
                        err32 += -x1;
                        dst32 -= pitch32;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -x1 + 1;
                        src_row += 4;
                    }
                }
            } else {
                n32 = -y1 + 1;
                err32 = -y1 >> 1;
                src_err32 = -y1;
                while (n32-- > 0) {
                    *(uint *)dst32 = *(uint *)src_row;
                    dst32 -= pitch32;
                    err32 -= -x1;
                    if (err32 < 0) {
                        err32 += -y1;
                        dst32 -= 4;
                    }
                    src_err32 -= src_width;
                    while (src_err32 < 0) {
                        src_err32 += -y1 + 1;
                        src_row += 4;
                    }
                }
            }
        }
    }
    }
}
