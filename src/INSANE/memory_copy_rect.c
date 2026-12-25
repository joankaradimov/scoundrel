#include "rs3d_decls.h"

/* memory_copy_rect: copies a rectangle of bytes between two buffers whose rows are each their own pitch
   apart; the bitmap blit, the video module and the GIF and PCX readers copy their rows with it. */

/* Copies a width x height block of bytes from src (at src_x, src_y, src_pitch) to dst (at dst_x,
   dst_y, dst_pitch). */
void __cdecl memory_copy_rect(void *dst, void *src, int dst_x, int dst_y, int src_x, int src_y,
                              int width, int height, int dst_pitch, int src_pitch)
{
    byte *dst_row = dst;
    byte *src_row = src;
    int rows_left;

    dst_row += dst_pitch * dst_y + dst_x;
    src_row += src_pitch * src_y + src_x;
    for (rows_left = height; rows_left > 0; rows_left--) {
        memory_copy(dst_row, src_row, width);
        dst_row += dst_pitch;
        src_row += src_pitch;
    }
}
