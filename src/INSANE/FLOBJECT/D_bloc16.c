#include "rs3d_decls.h"

/* d_bloc16.c: INSANE's "Blocky16" decoder, a LecShare module that offers the FLOBDEC service for the
   animation blocks tagged 'Bl16': animframe hands it each such block, and it decodes a frame of 16-bit
   pixels and blits it. It keeps three frame buffers, the one being decoded and the two reference frames
   before it, which change places as the frame's header says. The header also names the codec: whole pixels,
   half the resolution, run lengths, a repeat of a reference frame, or codec 2, which builds blocks of 8 by 8
   pixels, split down to 2 by 2, from motion vectors into the reference frames, solid colours and two-colour
   glyphs. With blocky16_config a caller puts its own function in place of the blit, as Sweet's animations
   do. */

/* The decoder's id: the characters 'Bl16'. */
#ifndef BLOCKY16_ID
#define BLOCKY16_ID 0x426c3136
#endif

/* The tags of blocky16_config. */
#ifndef BLOCKY16_TAG_END
#define BLOCKY16_TAG_END 0
#endif
#ifndef BLOCKY16_TAG_SET_BLIT_HOOK
#define BLOCKY16_TAG_SET_BLIT_HOOK 1
#endif
#ifndef BLOCKY16_TAG_GET_BLIT_HOOK
#define BLOCKY16_TAG_GET_BLIT_HOOK 2
#endif
#ifndef BLOCKY16_TAG_GET_FRAME_BITMAP
#define BLOCKY16_TAG_GET_FRAME_BITMAP 3
#endif

/* Decode flag: leave out a frame of codec 2, 3 or 4 that keeps the buffers where they are. */
#ifndef BLOCKY16_SKIP_UNKEPT
#define BLOCKY16_SKIP_UNKEPT 0x4
#endif

/* blocky16_frame_header.buffer_swap: what becomes of the frame buffers after the frame. */
#ifndef BLOCKY16_SWAP_NONE
#define BLOCKY16_SWAP_NONE 0
#endif
#ifndef BLOCKY16_SWAP_PREV
#define BLOCKY16_SWAP_PREV 1
#endif
#ifndef BLOCKY16_SWAP_ROTATE
#define BLOCKY16_SWAP_ROTATE 2
#endif

/* Where a glyph's point lies in its block. */
#ifndef BLOCKY16_EDGE_TOP
#define BLOCKY16_EDGE_TOP 0
#endif
#ifndef BLOCKY16_EDGE_BOTTOM
#define BLOCKY16_EDGE_BOTTOM 1
#endif
#ifndef BLOCKY16_EDGE_LEFT
#define BLOCKY16_EDGE_LEFT 2
#endif
#ifndef BLOCKY16_EDGE_RIGHT
#define BLOCKY16_EDGE_RIGHT 3
#endif
#ifndef BLOCKY16_EDGE_NONE
#define BLOCKY16_EDGE_NONE 4
#endif

/* Codec 2's opcodes; those below 0xf5 are indexes into the motion table. */
#ifndef BLOCKY16_OP_MOTION
#define BLOCKY16_OP_MOTION 0xf5
#endif
#ifndef BLOCKY16_OP_COPY_PREV2
#define BLOCKY16_OP_COPY_PREV2 0xf6
#endif
#ifndef BLOCKY16_OP_GLYPH_INDEXED
#define BLOCKY16_OP_GLYPH_INDEXED 0xf7
#endif
#ifndef BLOCKY16_OP_GLYPH
#define BLOCKY16_OP_GLYPH 0xf8
#endif
#ifndef BLOCKY16_OP_FILL_FIRST
#define BLOCKY16_OP_FILL_FIRST 0xf9
#endif
#ifndef BLOCKY16_OP_FILL_INDEXED
#define BLOCKY16_OP_FILL_INDEXED 0xfd
#endif
#ifndef BLOCKY16_OP_FILL
#define BLOCKY16_OP_FILL 0xfe
#endif
#ifndef BLOCKY16_OP_SPLIT
#define BLOCKY16_OP_SPLIT 0xff
#endif

#ifndef ABS
#define ABS(a) (((a) < 0) ? -(a) : (a))
#endif
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

/* Two neighbouring pixels of one 16-bit colour. */
#ifndef PIXEL_PAIR
#define PIXEL_PAIR(pixel) ((uint)(ushort)(pixel) << 16 | (uint)(ushort)(pixel))
#endif

/* Keeps the LecShare service table and the config string and registers the module and its FLOBDEC
   interface. Always returns 0. */
int __cdecl blocky16_register(LecShare_ServiceTable *lecshare, char *config)
{
    blocky16_lecshare = lecshare;
    blocky16_module_config = config;
    blocky16_lecshare->Register("LECMODULE=insane_blocky16_flobdec", &blocky16_lecmodule_interface);
    blocky16_lecshare->Register("FLOBDEC=insane_blocky16", &blocky16_interface);
    return 0;
}

/* Sets and reads the decoder's settings from a list of tags, each with its value, closed by a tag of
   0: the blit hook to use from now on, or a pointer that receives the blit hook or the bitmap of the
   frame blitted last (NULL when there is none). Returns 0, or -1 at an unknown tag. */
int __cdecl blocky16_config(int tag, ...)
{
    va_list args;

    va_start(args, tag);
    while (tag != BLOCKY16_TAG_END) {
        switch (tag) {
        case BLOCKY16_TAG_SET_BLIT_HOOK:
            blocky16_blit_hook = va_arg(args, blocky16_blit);
            break;
        case BLOCKY16_TAG_GET_BLIT_HOOK: {
            blocky16_blit *hook = va_arg(args, blocky16_blit *);

            *hook = blocky16_blit_hook;
            break;
        }
        case BLOCKY16_TAG_GET_FRAME_BITMAP: {
            bitmap **frame_bitmap = va_arg(args, bitmap **);

            *frame_bitmap = blocky16_frame_bitmap;
            break;
        }
        default:
            return -1;
        }
        tag = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* Takes the two interfaces blocky16_register registered out again. */
void __cdecl blocky16_unregister(void)
{
    blocky16_lecshare->Unregister("FLOBDEC=insane_blocky16");
    blocky16_lecshare->Unregister("LECMODULE=insane_blocky16_flobdec");
}

/* Subscribes to the bitmap and memory services the decoder needs. Returns 0, or -1 after reporting
   the first one that is missing. */
int __cdecl blocky16_startup(void)
{
    blocky16_bitmap = blocky16_lecshare->Subscribe("BITMAP.clear", blocky16_module_config);
    blocky16_memory = blocky16_lecshare->Subscribe("MEMORY.workspace", blocky16_module_config);
    if (blocky16_bitmap == NULL) {
        blocky16_lecshare->Printf("FlobDec-Blocky16 Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (blocky16_memory == NULL) {
        blocky16_lecshare->Printf("FlobDec-Blocky16 Module: Cannot allocate memory services.");
        return -1;
    }
    return 0;
}

/* Frees the decoder's buffers and gives the bitmap and memory services back. */
void __cdecl blocky16_shutdown(void)
{
    blocky16_reset();
    blocky16_lecshare->Unsubscribe(blocky16_bitmap);
    blocky16_lecshare->Unsubscribe(blocky16_memory);
}

/* Returns the decoder's name (0), its short description (1) or its long one (2), and an empty string
   for anything else. */
char * __cdecl blocky16_info(int what)
{
    switch (what) {
    case 0:
        return "Blocky16-Tile";
    case 1:
        return "Decompresses a block16-tile video frame.";
    case 2:
        return "This module decompresses the block16-tile compressed animations used in Outlaws, Monkey Island III, and Shadows of the Empire PC. Images are deltad, so they must be decompressed sequentially from frame 0.";
    default:
        return "";
    }
}

/* Returns the tag of the blocks this decoder takes. */
uint __cdecl blocky16_get_id(void)
{
    return BLOCKY16_ID;
}

/* Returns the decoder's capability flags: none. */
int __cdecl blocky16_get_flags(void)
{
    return 0;
}

/* Frees the decoder's buffers. */
void __cdecl blocky16_reset(void)
{
    blocky16_free_buffers();
}

/* Allocates the decoder's buffers again when the setup chunk asks for another bitmap type or frame
   size than they have, or when there are none. chunk is a blocky16_setup_chunk; size is not used.
   Returns 0 even when the allocation fails. */
int __cdecl blocky16_setup(void *chunk, int size)
{
    blocky16_setup_chunk *setup = chunk;
    int width = setup->width;
    int height = setup->height;

    height = (height + 7) & ~7;
    if (setup->bitmap_type != blocky16_bitmap_type || blocky16_frame_bitmap1 == NULL ||
        width != (int)blocky16_frame_bitmap1->width || height != (int)blocky16_frame_bitmap1->height) {
        blocky16_free_buffers();
        blocky16_alloc_buffers(width, height, setup->bitmap_type);
    }
    return 0;
}

/* Builds codec 2's glyphs and allocates the three frame bitmaps, cleared, and the colour table for
   frames of width by height pixels. Returns 0, or an error after freeing the bitmaps it got. */
int __cdecl blocky16_alloc_buffers(int width, int height, int type)
{
    int err;

    blocky16_frame_pixels = width * height;
    blocky16_build_glyphs(4);
    blocky16_build_glyphs(8);
    blocky16_table_dst_fields[0] = 0;
    blocky16_table_dst_fields[1] = 0;
    blocky16_table_dst_fields[2] = 0;
    err = blocky16_bitmap->alloc(&blocky16_frame_bitmap1, width, height, type);
    if (err == 0) {
        err = blocky16_bitmap->alloc(&blocky16_frame_bitmap2, width, height, type);
        if (err == 0) {
            err = blocky16_bitmap->alloc(&blocky16_frame_bitmap3, width, height, type);
            if (err == 0) {
                blocky16_bitmap_type = type;
                blocky16_prev2_pixels = (ushort *)blocky16_frame_bitmap1->data;
                blocky16_prev_pixels = (ushort *)blocky16_frame_bitmap2->data;
                blocky16_cur_pixels = (ushort *)blocky16_frame_bitmap3->data;
                memory_fill(blocky16_prev2_pixels, 0, blocky16_frame_pixels * 2);
                memory_fill(blocky16_prev_pixels, 0, blocky16_frame_pixels * 2);
                memory_fill(blocky16_cur_pixels, 0, blocky16_frame_pixels * 2);
                blocky16_work_buffer = blocky16_memory->alloc(
                    0x20000, "F:\\btm\\INSANE\\source\\FLOBJECT\\D_bloc16.c", 328);
                err = (blocky16_work_buffer != NULL) ? 0 : -1;
                if (err == 0) {
                    return 0;
                }
                blocky16_bitmap->free(&blocky16_frame_bitmap3);
            }
            blocky16_bitmap->free(&blocky16_frame_bitmap2);
        }
        blocky16_bitmap->free(&blocky16_frame_bitmap1);
    }
    return err;
}

/* Frees the three frame bitmaps and the colour table, those there are, and forgets the frame blitted
   last. */
void __cdecl blocky16_free_buffers(void)
{
    if (blocky16_frame_bitmap1 != NULL) {
        blocky16_bitmap->free(&blocky16_frame_bitmap1);
    }
    if (blocky16_frame_bitmap2 != NULL) {
        blocky16_bitmap->free(&blocky16_frame_bitmap2);
    }
    if (blocky16_frame_bitmap3 != NULL) {
        blocky16_bitmap->free(&blocky16_frame_bitmap3);
    }
    if (blocky16_work_buffer != NULL) {
        if (blocky16_work_buffer != NULL) {
            blocky16_memory->free(blocky16_work_buffer,
                                  "F:\\btm\\INSANE\\source\\FLOBJECT\\D_bloc16.c", 352);
        }
        blocky16_work_buffer = NULL;
    }
    blocky16_frame_bitmap = NULL;
    blocky16_frame_pixels = 0;
}

/* The decode slot of the FLOBDEC interface: decodes the frame at frame, a blocky16_frame_header and
   its data, and returns what blocky16_decode_frame does. The block's size and the last two parameters
   are not used. */
int __cdecl blocky16_decode(bitmap *dst, bitmap_clip_rect *clip, int x, int y, void *palette, void *frame, int size,
                            int flags, int unused9, int unused10)
{
    return blocky16_decode_frame(dst, clip, x, y, palette, frame, flags);
}

/* The slot at 0x18 of the FLOBDEC interface: does nothing and returns -1. */
int __cdecl FUN_0052caaa(void)
{
    return -1;
}

/* For query 0x100, stores the first four numbers of a frame's header, the last two its width and
   height, each where its pointer is not NULL, and returns 0. Any other query returns -1. */
int __cdecl blocky16_get_info(blocky16_frame_header *header, int what, int *p3, int *p4, int *width,
                              int *height)
{
    switch (what) {
    case 0x100:
        if (p3 != NULL) {
            *p3 = header->field_0x0;
        }
        if (p4 != NULL) {
            *p4 = header->field_0x4;
        }
        if (width != NULL) {
            *width = header->width;
        }
        if (height != NULL) {
            *height = header->height;
        }
        return 0;
    }
    return -1;
}

/* Computes, for frames of width pixels a row, the pixel offsets codec 2 uses: of each motion vector,
   and of each pixel of the 4x4 and 8x8 glyphs, which have to be built. Does nothing when the width is
   that of the last call. */
void __cdecl blocky16_build_offsets(int width)
{
    int entry;
    int pixel;
    int x;
    int y;

    if (width != blocky16_table_width) {
        blocky16_table_width = width;
        for (entry = 0; entry < 255; entry++) {
            blocky16_motion_offsets[entry] =
                (short)(blocky16_motion_deltas[entry].dy * width + blocky16_motion_deltas[entry].dx);
        }
        for (entry = 0; entry < 256; entry++) {
            for (pixel = 0; pixel < blocky16_glyph4_table[entry].count_a; pixel++) {
                x = blocky16_glyph4_table[entry].pixels_a[pixel] & 3;
                y = blocky16_glyph4_table[entry].pixels_a[pixel] >> 2;
                blocky16_glyph4_table[entry].offsets_a[pixel] = (ushort)(y * width + x);
            }
            for (pixel = 0; pixel < blocky16_glyph4_table[entry].count_b; pixel++) {
                x = blocky16_glyph4_table[entry].pixels_b[pixel] & 3;
                y = blocky16_glyph4_table[entry].pixels_b[pixel] >> 2;
                blocky16_glyph4_table[entry].offsets_b[pixel] = (ushort)(y * width + x);
            }
            for (pixel = 0; pixel < blocky16_glyph8_table[entry].count_a; pixel++) {
                x = blocky16_glyph8_table[entry].pixels_a[pixel] & 7;
                y = blocky16_glyph8_table[entry].pixels_a[pixel] >> 3;
                blocky16_glyph8_table[entry].offsets_a[pixel] = (ushort)(y * width + x);
            }
            for (pixel = 0; pixel < blocky16_glyph8_table[entry].count_b; pixel++) {
                x = blocky16_glyph8_table[entry].pixels_b[pixel] & 7;
                y = blocky16_glyph8_table[entry].pixels_b[pixel] >> 3;
                blocky16_glyph8_table[entry].offsets_b[pixel] = (ushort)(y * width + x);
            }
        }
    }
}

/* Builds the 256 two-colour glyphs for blocks of size by size pixels, size being 4 or 8: for each
   pair of the size's 16 points it draws the line between them, fills the block from the line to one
   side, chosen by the edges the points lie on (two points inside the block give the line alone), and
   lists the marked pixels as the glyph's run a and the others as its run b, from the last pixel to
   the first. */
void __cdecl blocky16_build_glyphs(int size)
{
    int *point_x;
    int *point_y;
    int grid[64];
    int glyph;
    int i;
    int j;
    int k;
    int n;
    int edge_a;
    int edge_b;
    int points;
    int px;
    int py;

    /* note: for a size other than 4 or 8 point_x and point_y are never set */
    glyph = 0;
    if (size == 8) {
        point_x = blocky16_glyph8_x;
        point_y = blocky16_glyph8_y;
        for (i = 0; i < 256; i++) {
            blocky16_glyph8_table[i].count_a = 0;
        }
        for (i = 0; i < 256; i++) {
            blocky16_glyph8_table[i].count_b = 0;
        }
    }
    if (size == 4) {
        point_x = blocky16_glyph4_x;
        point_y = blocky16_glyph4_y;
        for (i = 0; i < 256; i++) {
            blocky16_glyph4_table[i].count_a = 0;
        }
        for (i = 0; i < 256; i++) {
            blocky16_glyph4_table[i].count_b = 0;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (point_y[i] == 0) {
                edge_a = BLOCKY16_EDGE_TOP;
            }
            else if (point_y[i] == size - 1) {
                edge_a = BLOCKY16_EDGE_BOTTOM;
            }
            else if (point_x[i] == 0) {
                edge_a = BLOCKY16_EDGE_LEFT;
            }
            else if (point_x[i] == size - 1) {
                edge_a = BLOCKY16_EDGE_RIGHT;
            }
            else {
                edge_a = BLOCKY16_EDGE_NONE;
            }
            if (point_y[j] == 0) {
                edge_b = BLOCKY16_EDGE_TOP;
            }
            else if (point_y[j] == size - 1) {
                edge_b = BLOCKY16_EDGE_BOTTOM;
            }
            else if (point_x[j] == 0) {
                edge_b = BLOCKY16_EDGE_LEFT;
            }
            else if (point_x[j] == size - 1) {
                edge_b = BLOCKY16_EDGE_RIGHT;
            }
            else {
                edge_b = BLOCKY16_EDGE_NONE;
            }
            k = size * size;
            while (k-- != 0) {
                grid[k] = 0;
            }
            points = MAX(ABS(point_x[i] - point_x[j]), ABS(point_y[i] - point_y[j])) + 1;
            for (k = 0; k < points; k++) {
                if (points > 1) {
                    px = (point_x[i] * k + point_x[j] * (points - 1 - k) + ((points - 1) >> 1)) /
                         (points - 1);
                    py = (point_y[i] * k + point_y[j] * (points - 1 - k) + ((points - 1) >> 1)) /
                         (points - 1);
                }
                else {
                    px = point_x[i];
                    py = point_y[i];
                }
                grid[py * size + px] = 1;
                if ((edge_a == BLOCKY16_EDGE_LEFT && edge_b == BLOCKY16_EDGE_RIGHT) ||
                    (edge_b == BLOCKY16_EDGE_LEFT && edge_a == BLOCKY16_EDGE_RIGHT) ||
                    (edge_a == BLOCKY16_EDGE_TOP && edge_b != BLOCKY16_EDGE_BOTTOM) ||
                    (edge_b == BLOCKY16_EDGE_TOP && edge_a != BLOCKY16_EDGE_BOTTOM)) {
                    for (n = py; n >= 0; n--) {
                        grid[n * size + px] = 1;
                    }
                }
                else if ((edge_a == BLOCKY16_EDGE_BOTTOM && edge_b != BLOCKY16_EDGE_TOP) ||
                         (edge_b == BLOCKY16_EDGE_BOTTOM && edge_a != BLOCKY16_EDGE_TOP)) {
                    for (n = py; n < size; n++) {
                        grid[n * size + px] = 1;
                    }
                }
                else if ((edge_a == BLOCKY16_EDGE_TOP && edge_b == BLOCKY16_EDGE_BOTTOM) ||
                         (edge_b == BLOCKY16_EDGE_TOP && edge_a == BLOCKY16_EDGE_BOTTOM) ||
                         (edge_a == BLOCKY16_EDGE_RIGHT && edge_b != BLOCKY16_EDGE_LEFT) ||
                         (edge_b == BLOCKY16_EDGE_RIGHT && edge_a != BLOCKY16_EDGE_LEFT)) {
                    for (n = px; n < size; n++) {
                        grid[py * size + n] = 1;
                    }
                }
                else if ((edge_a == BLOCKY16_EDGE_LEFT && edge_b != BLOCKY16_EDGE_RIGHT) ||
                         (edge_b == BLOCKY16_EDGE_LEFT && edge_a != BLOCKY16_EDGE_RIGHT)) {
                    for (n = px; n >= 0; n--) {
                        grid[py * size + n] = 1;
                    }
                }
            }
            if (size == 8) {
                n = size * size;
                while (n-- != 0) {
                    if (grid[n] != 0) {
                        blocky16_glyph8_table[glyph].pixels_a[blocky16_glyph8_table[glyph].count_a] = (byte)n;
                        blocky16_glyph8_table[glyph].count_a++;
                    }
                    else {
                        blocky16_glyph8_table[glyph].pixels_b[blocky16_glyph8_table[glyph].count_b] = (byte)n;
                        blocky16_glyph8_table[glyph].count_b++;
                    }
                }
            }
            else if (size == 4) {
                n = size * size;
                while (n-- != 0) {
                    if (grid[n] != 0) {
                        blocky16_glyph4_table[glyph].pixels_a[blocky16_glyph4_table[glyph].count_a] = (byte)n;
                        blocky16_glyph4_table[glyph].count_a++;
                    }
                    else {
                        blocky16_glyph4_table[glyph].pixels_b[blocky16_glyph4_table[glyph].count_b] = (byte)n;
                        blocky16_glyph4_table[glyph].count_b++;
                    }
                }
            }
            glyph++;
        }
    }
}

/* Decodes one frame, a blocky16_frame_header and its data, into the current frame buffer, blits it to
   dst at (x, y) through the blit hook, or bitmap_blit_table when none is set, and, for a frame that
   follows the last one, exchanges the frame buffers as the header says. Buffers of another size are
   allocated again first; the frame numbered 0 fills the two reference buffers with the header's
   background. With BLOCKY16_SKIP_UNKEPT, a frame of codec 2, 3 or 4 that leaves the buffers in place is
   neither decoded nor blitted: it only becomes the last one, and the result is 0. Otherwise returns the
   hook's result, or 1 without a hook; where nothing is blitted (no dst, or nothing decoded yet) the
   result means nothing. */
int __cdecl blocky16_decode_frame(bitmap *dst, bitmap_clip_rect *clip, int x, int y, void *palette, void *frame,
                                  int flags)
{
    blocky16_frame_header *header = frame;
    void *data = (byte *)frame + sizeof(blocky16_frame_header);
    int width = header->width;
    int height = header->height;
    int prev_delta;
    int prev2_delta;
    int extra;
    ushort *cur;
    ushort *out;
    byte *in;
    int left;
    void *table;
    ushort *swap;
    int result;

    if (blocky16_frame_bitmap1 == NULL || width != (int)blocky16_frame_bitmap1->width ||
        ((height + 7) & ~7) != (int)blocky16_frame_bitmap1->height) {
        blocky16_free_buffers();
        blocky16_alloc_buffers(width, (height + 7) & ~7,
                               (header->bitmap_type != 0) ? header->bitmap_type : 8);
    }
    prev_delta = blocky16_prev_pixels - blocky16_cur_pixels;
    prev2_delta = blocky16_prev2_pixels - blocky16_cur_pixels;
    if (dst != NULL) {
        blocky16_build_color_table(dst);
    }
    extra = width * 8 - (width & ~7);
    if (header->number == 0) {
        blocky16_build_offsets(width);
        bitmap_fill_pixels(blocky16_prev2_pixels, blocky16_frame_bitmap1,
                           blocky16_frame_bitmap1->width * blocky16_frame_bitmap1->height,
                           header->background);
        bitmap_fill_pixels(blocky16_prev_pixels, blocky16_frame_bitmap1,
                           blocky16_frame_bitmap1->width * blocky16_frame_bitmap1->height,
                           header->background);
        blocky16_last_frame = -1;
    }
    cur = blocky16_cur_pixels;
    switch (header->codec) {
    case 0: /* 16-bit pixels as they are */
        memory_copy(blocky16_cur_pixels, data, width * height * 2);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 6: /* 8-bit indexes into the header's colours */
        out = blocky16_cur_pixels;
        in = data;
        left = width * height;
        while (left-- != 0) {
            *out = header->colors[*in];
            out++;
            in++;
        }
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 1: /* 16-bit pixels at half the resolution */
        blocky16_decode_codec1(blocky16_cur_pixels, data, width, height);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 7: /* 8-bit indexes at half the resolution */
        blocky16_decode_codec7(blocky16_cur_pixels, data, width, height, header->colors);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 8: /* 8-bit indexes in byte runs */
        rle_decode_begin(data);
        out = blocky16_cur_pixels;
        left = width * height;
        while (left-- != 0) {
            *out = header->colors[rle_get_byte()];
            out++;
        }
        rle_decode_end();
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 5: /* 16-bit pixels in byte runs */
        rle_decode((byte *)blocky16_cur_pixels, data, header->unpacked_size);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 4: /* the second reference frame again */
        if ((flags & BLOCKY16_SKIP_UNKEPT) != 0 && header->buffer_swap == BLOCKY16_SWAP_NONE) {
            blocky16_last_frame = header->number;
            return 0;
        }
        memory_copy(blocky16_cur_pixels, blocky16_prev2_pixels, width * height * 2);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 3: /* the first reference frame again */
        if ((flags & BLOCKY16_SKIP_UNKEPT) != 0 && header->buffer_swap == BLOCKY16_SWAP_NONE) {
            blocky16_last_frame = header->number;
            return 0;
        }
        memory_copy(blocky16_cur_pixels, blocky16_prev_pixels, width * height * 2);
        blocky16_decoded_pixels = blocky16_cur_pixels;
        break;
    case 2: /* 8x8 blocks against the two reference frames */
        if ((flags & BLOCKY16_SKIP_UNKEPT) != 0 && header->buffer_swap == BLOCKY16_SWAP_NONE) {
            blocky16_last_frame = header->number;
            return 0;
        }
        /* note: out of sequence the frame is not decoded, and what was decoded last is blitted */
        if (header->number == blocky16_last_frame + 1) {
            blocky16_decode_codec2(cur, data, prev_delta, prev2_delta, width, blocky16_motion_offsets,
                                   header->fill_colors, height, extra + width, blocky16_glyph4_table,
                                   blocky16_glyph8_table, header->colors);
            blocky16_decoded_pixels = blocky16_cur_pixels;
        }
        break;
    }
    if (blocky16_decoded_pixels != NULL && dst != NULL) {
        table = (blocky16_table_dst_fields[0] == 0 && blocky16_table_dst_fields[1] == 0)
                    ? NULL
                    : blocky16_work_buffer;
        if (blocky16_blit_hook != NULL) {
            if (blocky16_decoded_pixels == blocky16_frame_bitmap1->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap1;
                result = blocky16_blit_hook(dst, clip, x, y, blocky16_frame_bitmap1, palette, table);
            }
            else if (blocky16_decoded_pixels == blocky16_frame_bitmap2->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap2;
                result = blocky16_blit_hook(dst, clip, x, y, blocky16_frame_bitmap2, palette, table);
            }
            else if (blocky16_decoded_pixels == blocky16_frame_bitmap3->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap3;
                result = blocky16_blit_hook(dst, clip, x, y, blocky16_frame_bitmap3, palette, table);
            }
        }
        else {
            if (blocky16_decoded_pixels == blocky16_frame_bitmap1->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap1;
                bitmap_blit_table(dst, clip, x, y, blocky16_frame_bitmap1, palette, table);
            }
            else if (blocky16_decoded_pixels == blocky16_frame_bitmap2->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap2;
                bitmap_blit_table(dst, clip, x, y, blocky16_frame_bitmap2, palette, table);
            }
            else if (blocky16_decoded_pixels == blocky16_frame_bitmap3->data) {
                blocky16_frame_bitmap = blocky16_frame_bitmap3;
                bitmap_blit_table(dst, clip, x, y, blocky16_frame_bitmap3, palette, table);
            }
            result = 1;
        }
    }
    if (header->number == blocky16_last_frame + 1) {
        if (header->buffer_swap == BLOCKY16_SWAP_PREV) {
            swap = blocky16_cur_pixels;
            blocky16_cur_pixels = blocky16_prev_pixels;
            blocky16_prev_pixels = swap;
        }
        else if (header->buffer_swap == BLOCKY16_SWAP_ROTATE) {
            swap = blocky16_prev2_pixels;
            blocky16_prev2_pixels = blocky16_prev_pixels;
            blocky16_prev_pixels = blocky16_cur_pixels;
            blocky16_cur_pixels = swap;
        }
    }
    blocky16_last_frame = header->number;
    /* note: never set where nothing was blitted */
    return result;
}

/* Builds the table that turns each 16-bit pixel of a frame into dst's, for a dst of two bytes a pixel
   whose colour shifts (format 1, or 2, with alpha) differ from the frames'. Does nothing when the
   table was last built for the same shifts, or without a buffer for it. The frame bitmaps have to be
   there. */
void __cdecl blocky16_build_color_table(bitmap *dst)
{
    int pixel;

    if (blocky16_work_buffer != NULL && dst->bytes_per_pixel == 2 &&
        (dst->format == 1 || dst->format == 2) &&
        (dst->desc.rgb.red_shift != blocky16_frame_bitmap1->desc.rgb.red_shift ||
         dst->desc.rgb.blue_shift != blocky16_frame_bitmap1->desc.rgb.blue_shift ||
         dst->desc.rgb.green_shift != blocky16_frame_bitmap1->desc.rgb.green_shift) &&
        (dst->desc.rgb.red_shift != blocky16_table_dst_fields[0] ||
         dst->desc.rgb.blue_shift != blocky16_table_dst_fields[2] ||
         dst->desc.rgb.green_shift != blocky16_table_dst_fields[1])) {
        blocky16_table_dst_fields[0] = dst->desc.rgb.red_shift;
        blocky16_table_dst_fields[1] = dst->desc.rgb.green_shift;
        blocky16_table_dst_fields[2] = dst->desc.rgb.blue_shift;
        for (pixel = 0; pixel < 0x10000; pixel++) {
            blocky16_work_buffer[pixel] = (ushort)pixel;
        }
        bitmap_convert_pixels(blocky16_work_buffer, blocky16_frame_bitmap1, 0x10000, NULL,
                              blocky16_work_buffer, dst, NULL);
    }
}

/* Codec 1: expands an image of half the width and height into dst, width by height 16-bit pixels.
   The source's pixels go to the odd columns of the odd rows; the pixels between two of them in a row
   and then the rows between two of those get their averages. The first column and the first row repeat
   the ones after them. */
void __cdecl blocky16_decode_codec1(ushort *dst, ushort *src, int width, int height)
{
    ushort *out;
    int rows;
    int cols;
    uint pixel;
    uint prev;

    out = dst + width;
    for (rows = height; rows > 0; rows -= 2) {
        pixel = *src;
        src++;
        *(uint *)out = pixel | pixel << 16;
        out += 2;
        for (cols = width - 2; cols > 0; cols -= 2) {
            prev = pixel;
            pixel = *src;
            src++;
            *(uint *)out = blocky16_average_pixels((ushort)prev, (ushort)pixel) | pixel << 16;
            out += 2;
        }
        out += width;
    }
    memory_copy(dst, dst + width, width * 2);
    out = dst + width + width;
    for (rows = height - 2; rows > 0; rows -= 2) {
        cols = width;
        while (cols-- != 0) {
            *out = blocky16_average_pixels(out[width], out[-width]);
            out++;
        }
        out += width;
    }
}

/* Returns the average of two 16-bit pixels of 5, 6 and 5 bits, each colour by itself, rounded down. */
ushort __cdecl blocky16_average_pixels(ushort pixel_a, ushort pixel_b)
{
    return (((pixel_a & 0x1f) + (pixel_b & 0x1f)) >> 1) |
           ((((pixel_a & 0x7e0) + (pixel_b & 0x7e0)) >> 1) & 0x7e0) |
           ((((pixel_a & 0xf800) + (pixel_b & 0xf800)) >> 1) & 0xf800);
}

/* Codec 7: codec 1 with a source of 8-bit indexes into table, the frame's 256 colours. */
void __cdecl blocky16_decode_codec7(ushort *dst, byte *src, int width, int height, ushort *table)
{
    ushort *out;
    int rows;
    int cols;
    uint pixel;
    uint prev;

    out = dst + width;
    for (rows = height; rows > 0; rows -= 2) {
        pixel = table[*src];
        src++;
        *(uint *)out = pixel | pixel << 16;
        out += 2;
        for (cols = width - 2; cols > 0; cols -= 2) {
            prev = pixel;
            pixel = table[*src];
            src++;
            *(uint *)out = blocky16_average_pixels((ushort)prev, (ushort)pixel) | pixel << 16;
            out += 2;
        }
        out += width;
    }
    memory_copy(dst, dst + width, width * 2);
    out = dst + width + width;
    for (rows = height - 2; rows > 0; rows -= 2) {
        cols = width;
        while (cols-- != 0) {
            *out = blocky16_average_pixels(out[width], out[-width]);
            out++;
        }
        out += width;
    }
}

/* Codec 1's expansion for 8-bit pixels, stride of them a row: average is a table of 0x10000 bytes that
   gives a pair of pixels, one of them the index's high byte, the pixel between them. Nothing in the
   program calls it. */
void __cdecl blocky16_expand_half_8bit(void *dst, byte *src, int stride, int height, byte *average)
{
    byte *out = dst;
    byte pixel;
    byte prev;
    int rows;
    int cols;

    rows = height;
    do {
        out += stride;
        pixel = *src;
        src++;
        *(ushort *)out = pixel << 8 | pixel;
        out += 2;
        cols = stride - 2;
        do {
            prev = pixel;
            pixel = *src;
            /* note: the index keeps the high half of height above its 16 bits, so with a height of
               0x10000 or more this reads far behind the table */
            *(ushort *)out = pixel << 8 | average[(height & ~0xffff) | prev << 8 | pixel];
            src++;
            out += 2;
        } while (cols > 2 && (cols -= 2));
    } while (rows > 2 && (rows -= 2));
    out = dst;
    memcpy(out, out + stride, stride);
    out += stride;
    rows = height - 2;
    do {
        out += stride;
        cols = stride;
        do {
            *out = average[out[stride] << 8 | out[-stride]];
            out++;
        } while (cols > 1 && --cols);
    } while (rows > 2 && (rows -= 2));
}

/* Codec 2: decodes the command stream into dst, width by height pixels in blocks of 8 by 8, a size
   that is no multiple of 8 rounded up. ref1_delta and ref2_delta are the distances in pixels from dst
   to the two reference frames, motion_table the pixel offsets of the motion vectors, fill_colors the
   colours of the opcodes 0xf9 to 0xfc and color_table the frame's 256 colours. The block functions
   read the reference offsets, the glyphs and the tables from globals. */
void __cdecl blocky16_decode_codec2(void *dst, byte *stream, int ref1_delta, int ref2_delta, int width,
                                    short *motion_table, short *fill_colors, int height, int unused9,
                                    blocky16_glyph4 *glyphs4, blocky16_glyph8 *glyphs8,
                                    ushort *color_table)
{
    byte *out = dst;
    int stride;

    blocky16_ref1_offset = ref1_delta * 2;
    blocky16_ref2_offset = ref2_delta * 2;
    blocky16_frame_width = width;
    blocky16_motion_table = motion_table;
    blocky16_fill_colors = fill_colors - BLOCKY16_OP_FILL_FIRST;
    blocky16_glyph4_cur = glyphs4;
    blocky16_glyph8_cur = glyphs8;
    blocky16_color_table = color_table;
    blocky16_block_rows_left = (byte)((uint)(height + 7) >> 3);
    blocky16_block_cols = (byte)((uint)(width + 7) >> 3);
    stride = width * 2;
    blocky16_block_row_step = stride;
    blocky16_block_row_step <<= 3;
    blocky16_block_row_step -= stride;
    do {
        blocky16_block_cols_left = blocky16_block_cols;
        do {
            stream = blocky16_decode_block8(stream, out, stride);
            out += 16;
            blocky16_block_cols_left--;
        } while (blocky16_block_cols_left != 0);
        out += blocky16_block_row_step;
        blocky16_block_rows_left--;
    } while (blocky16_block_rows_left != 0);
}

/* Decodes one block of 8 by 8 pixels at dst, whose rows are stride bytes apart, and returns the
   stream past its commands. In the program its arguments are in ESI, EDI and EBP and its result in
   ESI. */
byte * __cdecl blocky16_decode_block8(byte *stream, void *dst, int stride)
{
    byte *top = dst;
    byte *bottom = top + stride * 4;
    ushort *pixels = dst;
    blocky16_glyph8 *glyph;
    ushort *offset;
    byte opcode = *stream;
    int delta;
    uint colors;
    uint upper;
    uint lower;
    int left;
    int row;
    int col;

    if (opcode < BLOCKY16_OP_COPY_PREV2) {
        if (opcode == BLOCKY16_OP_MOTION) {
            delta = *(short *)(stream + 1) * 2;
            stream += 3;
        }
        else {
            delta = blocky16_motion_table[opcode] * 2;
            stream += 1;
        }
        delta += blocky16_ref1_offset;
    }
    else if (opcode == BLOCKY16_OP_SPLIT) {
        stream = blocky16_decode_block4(stream + 1, top, stride);
        stream = blocky16_decode_block4(stream, top + 8, stride);
        stream = blocky16_decode_block4(stream, bottom, stride);
        return blocky16_decode_block4(stream, bottom + 8, stride);
    }
    else if (opcode >= BLOCKY16_OP_FILL_FIRST) {
        if (opcode == BLOCKY16_OP_FILL) {
            colors = PIXEL_PAIR(*(ushort *)(stream + 1));
            stream += 3;
        }
        else if (opcode == BLOCKY16_OP_FILL_INDEXED) {
            colors = PIXEL_PAIR(blocky16_color_table[stream[1]]);
            stream += 2;
        }
        else {
            colors = PIXEL_PAIR(blocky16_fill_colors[opcode]);
            stream += 1;
        }
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 16; col += 4) {
                *(uint *)(bottom + col) = colors;
                *(uint *)(top + col) = colors;
            }
            bottom += stride;
            top += stride;
        }
        return stream;
    }
    else if (opcode != BLOCKY16_OP_COPY_PREV2) {
        glyph = &blocky16_glyph8_cur[stream[1]];
        if (opcode == BLOCKY16_OP_GLYPH) {
            colors = *(uint *)(stream + 2);
            stream += 6;
        }
        else {
            colors = (uint)blocky16_color_table[stream[3]] << 16 | blocky16_color_table[stream[2]];
            stream += 4;
        }
        /* note: a run without pixels still paints its first entry */
        offset = glyph->offsets_a;
        left = glyph->count_a;
        do {
            pixels[*offset] = (ushort)colors;
            offset++;
            left--;
        } while (left > 0);
        offset = glyph->offsets_b;
        left = glyph->count_b;
        do {
            pixels[*offset] = colors >> 16;
            offset++;
            left--;
        } while (left > 0);
        return stream;
    }
    else {
        delta = blocky16_ref2_offset;
        stream += 1;
    }
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 16; col += 4) {
            lower = *(uint *)(bottom + delta + col);
            upper = *(uint *)(top + delta + col);
            *(uint *)(bottom + col) = lower;
            *(uint *)(top + col) = upper;
        }
        bottom += stride;
        top += stride;
    }
    return stream;
}

/* Decodes one block of 4 by 4 pixels at dst, as blocky16_decode_block8 does one of 8 by 8, with its
   arguments and result in the same registers. */
byte * __cdecl blocky16_decode_block4(byte *stream, void *dst, int stride)
{
    byte *top = dst;
    byte *bottom = top + stride * 2;
    ushort *pixels = dst;
    blocky16_glyph4 *glyph;
    ushort *offset;
    byte opcode = *stream;
    int delta;
    uint colors;
    uint upper;
    uint lower;
    int left;
    int row;
    int col;

    if (opcode < BLOCKY16_OP_COPY_PREV2) {
        if (opcode == BLOCKY16_OP_MOTION) {
            delta = *(short *)(stream + 1) * 2;
            stream += 3;
        }
        else {
            delta = blocky16_motion_table[opcode] * 2;
            stream += 1;
        }
        delta += blocky16_ref1_offset;
    }
    else if (opcode == BLOCKY16_OP_SPLIT) {
        stream = blocky16_decode_block2(stream + 1, top, stride);
        stream = blocky16_decode_block2(stream, top + 4, stride);
        stream = blocky16_decode_block2(stream, bottom, stride);
        return blocky16_decode_block2(stream, bottom + 4, stride);
    }
    else if (opcode >= BLOCKY16_OP_FILL_FIRST) {
        if (opcode == BLOCKY16_OP_FILL) {
            colors = PIXEL_PAIR(*(ushort *)(stream + 1));
            stream += 3;
        }
        else if (opcode == BLOCKY16_OP_FILL_INDEXED) {
            colors = PIXEL_PAIR(blocky16_color_table[stream[1]]);
            stream += 2;
        }
        else {
            colors = PIXEL_PAIR(blocky16_fill_colors[opcode]);
            stream += 1;
        }
        for (row = 0; row < 4; row++) {
            *(uint *)top = colors;
            *(uint *)(top + 4) = colors;
            top += stride;
        }
        return stream;
    }
    else if (opcode != BLOCKY16_OP_COPY_PREV2) {
        glyph = &blocky16_glyph4_cur[stream[1]];
        if (opcode == BLOCKY16_OP_GLYPH) {
            colors = *(uint *)(stream + 2);
            stream += 6;
        }
        else {
            colors = (uint)blocky16_color_table[stream[3]] << 16 | blocky16_color_table[stream[2]];
            stream += 4;
        }
        /* note: a run without pixels still paints its first entry */
        offset = glyph->offsets_a;
        left = glyph->count_a;
        do {
            pixels[*offset] = (ushort)colors;
            offset++;
            left--;
        } while (left > 0);
        offset = glyph->offsets_b;
        left = glyph->count_b;
        do {
            pixels[*offset] = colors >> 16;
            offset++;
            left--;
        } while (left > 0);
        return stream;
    }
    else {
        delta = blocky16_ref2_offset;
        stream += 1;
    }
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 8; col += 4) {
            lower = *(uint *)(bottom + delta + col);
            upper = *(uint *)(top + delta + col);
            *(uint *)(bottom + col) = lower;
            *(uint *)(top + col) = upper;
        }
        bottom += stride;
        top += stride;
    }
    return stream;
}

/* Decodes one block of 2 by 2 pixels at dst and returns the stream past its command. The opcodes are
   those of the larger blocks, but the split and the glyph opcode are followed by the four pixels
   themselves, and the indexed glyph by the four pixels' indexes into the frame's colours. Its
   arguments and result are in the registers blocky16_decode_block8 has them in. */
byte * __cdecl blocky16_decode_block2(byte *stream, void *dst, int stride)
{
    byte *top = dst;
    byte *bottom = top + stride;
    byte opcode = *stream;
    int delta;
    uint colors;

    if (opcode < BLOCKY16_OP_COPY_PREV2) {
        if (opcode == BLOCKY16_OP_MOTION) {
            delta = *(short *)(stream + 1) * 2;
            stream += 3;
        }
        else {
            delta = blocky16_motion_table[opcode] * 2;
            stream += 1;
        }
        delta += blocky16_ref1_offset;
    }
    else if (opcode == BLOCKY16_OP_SPLIT || opcode == BLOCKY16_OP_GLYPH) {
        *(uint *)top = *(uint *)(stream + 1);
        *(uint *)bottom = *(uint *)(stream + 5);
        return stream + 9;
    }
    else if (opcode >= BLOCKY16_OP_FILL_FIRST) {
        if (opcode == BLOCKY16_OP_FILL) {
            colors = PIXEL_PAIR(*(ushort *)(stream + 1));
            stream += 3;
        }
        else if (opcode == BLOCKY16_OP_FILL_INDEXED) {
            colors = PIXEL_PAIR(blocky16_color_table[stream[1]]);
            stream += 2;
        }
        else {
            colors = PIXEL_PAIR(blocky16_fill_colors[opcode]);
            stream += 1;
        }
        *(uint *)top = colors;
        *(uint *)bottom = colors;
        return stream;
    }
    else if (opcode == BLOCKY16_OP_GLYPH_INDEXED) {
        ((ushort *)top)[0] = blocky16_color_table[stream[1]];
        ((ushort *)top)[1] = blocky16_color_table[stream[2]];
        ((ushort *)bottom)[0] = blocky16_color_table[stream[3]];
        ((ushort *)bottom)[1] = blocky16_color_table[stream[4]];
        return stream + 5;
    }
    else {
        delta = blocky16_ref2_offset;
        stream += 1;
    }
    *(uint *)top = *(uint *)(top + delta);
    *(uint *)bottom = *(uint *)(bottom + delta);
    return stream;
}
