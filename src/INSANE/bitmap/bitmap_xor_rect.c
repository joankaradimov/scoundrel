#include "rs3d_decls.h"

/* bitmap_xor_rect: INSANE's rectangle in exclusive-or, with which the gui marks the selection and the cursor
   in its text fields and the chosen entry of its file list: the colour it is given is the exclusive-or of
   two others, so that each of them turns into the other. */

/* Exclusive-ors color into every byte of a width-by-height rectangle of an 8-bit bitmap, clipped to the clip
   rectangle or, where that is NULL, to the bitmap, whose right edge is not kept to (the second note). */
void __cdecl bitmap_xor_rect(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int width, int height, uint color)
{
    byte *dst;
    int row;
    int col;
    int pitch;

    pitch = bitmap->width;   /* an 8-bit bitmap's rows lie its width apart */
    if (clip == NULL) {
        if (y < 0) {
            height += y;
            y = 0;
        }
        /* note: an unsigned comparison, as against the bitmap's unsigned height: a height the clamp above left
           negative wraps y + height round to a large value, and the height becomes the bitmap's height less y */
        if ((uint)(y + height) > bitmap->height) {
            height = bitmap->height - y;
        }
        if (x < 0) {
            width += x;
            x = 0;
        }
        if ((uint)(x + width) > bitmap->width) {
            /* note: the clip path's matching clamp sets the width; this one sets the height, so the width
               stays unclamped and the row count becomes the bitmap's width less x */
            height = bitmap->width - x;
        }
    } else {
        if (y < clip->y) {
            height += y - clip->y;
            y = clip->y;
        }
        if (y + height > clip->y + clip->height) {
            height = clip->y + clip->height - y;
        }
        if (x < clip->x) {
            width += x - clip->x;
            x = clip->x;
        }
        if (x + width > clip->x + clip->width) {
            width = clip->x + clip->width - x;
        }
    }
    if (width < 0 || height < 0) {
        return;
    }
    dst = bitmap->data;
    dst += pitch * y + x;
    pitch -= width;   /* from here on, the bytes from the end of one row's run to the start of the next */
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            *dst ^= (byte)color;
            dst++;
        }
        dst += pitch;
    }
}
