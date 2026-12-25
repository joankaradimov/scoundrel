#include "rs3d_decls.h"

/* downscale.c: the halving of a 24-bit texture's width and height while a model's textures are loaded.
   object_LoadHMTAndHOB does it where its flags ask for it, which no call in the program does. */

/* A channel average as a byte, at most 255. */
#define CLAMP_CHANNEL(value) (uchar)((value) < 0xff ? (value) : 0xff)
/* hal_tex_info.format */
#ifndef HAL_FORMAT_KIND
#define HAL_FORMAT_KIND 0xf
#endif
#ifndef HAL_FORMAT_RGB32
#define HAL_FORMAT_RGB32 3 /* 3 bytes a texel in the data, unless it has an alpha */
#endif
#ifndef HAL_FORMAT_ALPHA
#define HAL_FORMAT_ALPHA 0x8000 /* the data has an alpha of its own */
#endif

/* Halves a 24-bit RGB texture (HAL_FORMAT_RGB32) in place by resampling a copy of it, and halves its
   width and height. The four edges are sampled at the source's own first and last row and column.
   Returns false for a texture that is too small or of another format. */
bool __cdecl downscale_HalveTexture(hal_tex_info *ti)
{
    ushort texel[3];
    uchar *dest;
    uchar *src_copy;
    float x_step;
    int y_step;
    int w;
    int h;
    int new_w;
    int new_h;
    int x;
    int y;
    int src_x;
    int src_y;
    int out_pos;

    if (ti->level != 1) {
        _assert("ti->level==1", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\downscale.c", 63);
    }
    w = ti->width;
    h = ti->height;
    if (w > 2 || h > 2) {
        switch (ti->format & HAL_FORMAT_KIND) {
        case HAL_FORMAT_RGB32:
            if ((w & 1) != 0) {
                _assert("(w & 1)==0", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\downscale.c", 74);
            }
            if ((ti->format & HAL_FORMAT_ALPHA) == 0) {
                new_w = w >> 1;
                new_h = h >> 1;
                dest = ti->data[0];
                src_copy = gsys_malloc(w * h * 3, 0);
                if (dest == NULL) {
                    _assert("dest!=NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\downscale.c", 85);
                }
                gsys_memcpy(src_copy, dest, w * h * 3);
                out_pos = 0;
                x_step = (float)(w - 2) / (float)(new_w - 2);
                y_step = (int)((float)(h - 2) / (float)(new_h - 2));

                /* the first row */
                downscale_AverageTexel(texel, src_copy, w, 0.0f, 0.0f);
                dest[out_pos] = (uchar)texel[0];
                out_pos++;
                dest[out_pos] = (uchar)texel[1];
                out_pos++;
                dest[out_pos] = (uchar)texel[2];
                out_pos++;
                src_x = 1;
                for (x = 1; x < new_w - 1; x++) {
                    downscale_AverageTexel(texel, src_copy, w, (float)src_x, 0.0f);
                    dest[out_pos] = CLAMP_CHANNEL(texel[0]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[1]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[2]);
                    out_pos++;
                    src_x = (int)((float)src_x + x_step);
                }
                downscale_AverageTexel(texel, src_copy, w, (float)(w - 1), 0.0f);
                dest[out_pos] = (uchar)texel[0];
                out_pos++;
                dest[out_pos] = (uchar)texel[1];
                out_pos++;
                dest[out_pos] = (uchar)texel[2];
                out_pos++;

                /* the rows between */
                src_y = 1;
                for (y = 1; y < new_h - 1; y++) {
                    downscale_AverageTexel(texel, src_copy, w, 0.0f, (float)src_y);
                    dest[out_pos] = CLAMP_CHANNEL(texel[0]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[1]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[2]);
                    out_pos++;
                    src_x = 1;
                    for (x = 1; x < new_w - 1; x++) {
                        downscale_AverageTexel(texel, src_copy, w, (float)src_x, (float)src_y);
                        dest[out_pos] = CLAMP_CHANNEL(texel[0]);
                        out_pos++;
                        dest[out_pos] = CLAMP_CHANNEL(texel[1]);
                        out_pos++;
                        dest[out_pos] = CLAMP_CHANNEL(texel[2]);
                        out_pos++;
                        src_x = (int)((float)src_x + x_step);
                    }
                    downscale_AverageTexel(texel, src_copy, w, (float)w - 1.0f, (float)src_y);
                    dest[out_pos] = CLAMP_CHANNEL(texel[0]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[1]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[2]);
                    out_pos++;
                    src_y += y_step;
                }

                /* the last row */
                downscale_AverageTexel(texel, src_copy, w, 0.0f, (float)(h - 1));
                dest[out_pos] = (uchar)texel[0];
                out_pos++;
                dest[out_pos] = (uchar)texel[1];
                out_pos++;
                dest[out_pos] = (uchar)texel[2];
                out_pos++;
                src_x = 1;
                for (x = 1; x < new_w - 1; x++) {
                    downscale_AverageTexel(texel, src_copy, w, (float)src_x, (float)(h - 1));
                    dest[out_pos] = CLAMP_CHANNEL(texel[0]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[1]);
                    out_pos++;
                    dest[out_pos] = CLAMP_CHANNEL(texel[2]);
                    out_pos++;
                    src_x = (int)((float)src_x + x_step);
                }
                downscale_AverageTexel(texel, src_copy, w, (float)(w - 1), (float)(h - 1));
                dest[out_pos] = (uchar)texel[0];
                out_pos++;
                dest[out_pos] = (uchar)texel[1];
                out_pos++;
                dest[out_pos] = (uchar)texel[2];
                out_pos++;
                gsys_free(src_copy);
            } else {
                _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\downscale.c", 162);
            }
            /* note: new_w and new_h have no value here when the assert above returned */
            ti->width = (short)new_w;
            ti->height = (short)new_h;
            return true;
        default:
            break;
        }
    }
    return false;
}

/* Averages the four texels at columns x and x + 0.5 and rows y and y + 0.5 of a 24-bit RGB image of the
   given width in texels, and writes the three channel averages through out. For whole x and y, all its
   caller passes, the four are one texel. */
void __cdecl downscale_AverageTexel(ushort *out, byte *src, int width, float x, float y)
{
    int x0;
    int y0;
    int x1;
    int y1;
    int pos;

    x0 = (int)(x + 0.0f);
    y0 = (int)(y + 0.0f);
    x1 = (int)(x + 0.5f);
    y1 = (int)(y + 0.5f);

    pos = (x0 + y0 * width) * 3;
    out[0] = src[pos];
    out[1] = src[pos + 1];
    out[2] = src[pos + 2];
    pos = (x1 + y0 * width) * 3;
    out[0] += src[pos];
    out[1] += src[pos + 1];
    out[2] += src[pos + 2];
    pos = (x0 + y1 * width) * 3;
    out[0] += src[pos];
    out[1] += src[pos + 1];
    out[2] += src[pos + 2];
    pos = (x1 + y1 * width) * 3;
    out[0] += src[pos];
    out[1] += src[pos + 1];
    out[2] += src[pos + 2];

    out[0] = (ushort)((out[0] + 2) >> 2);
    out[1] = (ushort)((out[1] + 2) >> 2);
    out[2] = (ushort)((out[2] + 2) >> 2);
}
