#include "rs3d_decls.h"

/* bitmap_draw_line_pixels8_transparent: draws a clipped line in an 8-bit bitmap with a repeating row of
   pixels, one colour of which is left out. The gui's buttons use it for the dotted underline that marks a
   shortcut key to be pressed with Ctrl or Alt. */

/* Draws the line from (x0, y0) to (x1, y1) into an 8-bit bitmap from a repeating source row, as bitmap_draw_line_pixels8 does, but leaves every pixel whose source byte equals the transparent colour untouched, except on a line of one pixel, which takes the source row's first byte without that test. */
void __cdecl bitmap_draw_line_pixels8_transparent(bitmap *bitmap, bitmap_clip_rect *clip, int x0, int y0, int x1, int y1, int src_width, byte *src_row, uint transparent)
{
    int clip_x0;
    int clip_x1;
    int clip_y0;
    int clip_y1;
    int pitch;
    int count;
    int err;
    int src_x;
    byte *dst;

    /* The clip rectangle's inclusive bounds: the given rectangle, else the whole bitmap. */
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

    /* Clip the line to the columns clip_x0..clip_x1, moving its end points along it; a line
       wholly outside them is dropped. */
    if (x1 != x0) {
        if (x0 < clip_x0) {
            if (x1 < clip_x0) {
                return;
            }
            y0 = y1 + (y0 - y1) * (clip_x0 - x1) / (x0 - x1);
            x0 = clip_x0;
        } else if (x0 > clip_x1) {
            if (x1 > clip_x1) {
                return;
            }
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

    /* The same for the rows clip_y0..clip_y1. */
    if (y1 != y0) {
        if (y0 < clip_y0) {
            if (y1 < clip_y0) {
                return;
            }
            x0 = x1 + (x0 - x1) * (clip_y0 - y1) / (y0 - y1);
            y0 = clip_y0;
        } else if (y0 > clip_y1) {
            if (y1 > clip_y1) {
                return;
            }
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

    /* note: the rows are the bitmap's width apart, not its pitch member (bitmap_draw_line_pixels8
       steps by the width too): right only where an 8-bit bitmap's pitch equals its width. */
    pitch = bitmap->width;
    dst = bitmap->data + x0 + pitch * y0;

    /* From here x1 and y1 hold the line's extents, x1 - x0 and y1 - y0 (the code keeps them in
       the two parameters); -x1 and -y1 are their sizes where they are negative. Each walk below
       counts both end points, takes its pixels from src_row in turn, back to its first byte after
       src_width of them, and skips every pixel whose source byte is the transparent colour's low
       byte. A slanted walk steps dst along the longer axis and, through err, along the other. */
    x1 -= x0;
    y1 -= y0;
    if (x1 == 0) {
        if (y1 == 0) {
            /* note: a line of one pixel is drawn without the transparency test of every other
               case. */
            *dst = *src_row;
        } else if (y1 > 0) {
            /* +y */
            y1 += 1;
            count = y1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += pitch;
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* -y */
            y1 -= 1;
            count = -y1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= pitch;
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    } else if (y1 == 0) {
        if (x1 > 0) {
            /* +x */
            x1 += 1;
            count = x1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += 1;
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* -x */
            x1 -= 1;
            count = -x1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= 1;
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    } else if (x1 >= 0 && y1 >= 0) {
        if (x1 > y1) {
            /* +x, +y: x the longer */
            count = x1 + 1;
            err = x1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += 1;
                err -= y1;
                if (err < 0) {
                    err += x1;
                    dst += pitch;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* +x, +y: y as long or longer */
            count = y1 + 1;
            err = y1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += pitch;
                err -= x1;
                if (err < 0) {
                    err += y1;
                    dst += 1;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    } else if (y1 >= 0) {
        if (-x1 > y1) {
            /* -x, +y: x the longer */
            count = -x1 + 1;
            err = -x1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= 1;
                err -= y1;
                if (err < 0) {
                    err += -x1;
                    dst += pitch;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* -x, +y: y as long or longer */
            count = y1 + 1;
            err = y1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += pitch;
                err -= -x1;
                if (err < 0) {
                    err += y1;
                    dst -= 1;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    } else if (x1 >= 0) {
        if (x1 > -y1) {
            /* +x, -y: x the longer */
            count = x1 + 1;
            err = x1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst += 1;
                err -= -y1;
                if (err < 0) {
                    err += x1;
                    dst -= pitch;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* +x, -y: y as long or longer */
            count = -y1 + 1;
            err = -y1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= pitch;
                err -= x1;
                if (err < 0) {
                    err += -y1;
                    dst += 1;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    } else {
        if (-x1 > -y1) {
            /* -x, -y: x the longer */
            count = -x1 + 1;
            err = -x1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= 1;
                err -= -y1;
                if (err < 0) {
                    err += -x1;
                    dst -= pitch;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        } else {
            /* -x, -y: y as long or longer */
            count = -y1 + 1;
            err = -y1 >> 1;
            src_x = 0;
            while (count-- > 0) {
                if (src_row[src_x] != (transparent & 0xff)) {
                    *dst = src_row[src_x];
                }
                dst -= pitch;
                err -= -x1;
                if (err < 0) {
                    err += -y1;
                    dst -= 1;
                }
                src_x += 1;
                if (src_x == src_width) {
                    src_x = 0;
                }
            }
        }
    }
}
