#include "rs3d_decls.h"

/* bitmap_convert_asm: the inner loops of the pixel conversion in bitmap_convert_pixels: the mapping of 8-bit
   and 16-bit pixels through a table, and the packing and unpacking of the 555 and 565 formats. The original
   is hand-written assembly, and the loops here keep its ways. A loop's body runs before its count is tested,
   so a count of 0 still converts pixels; `count > 1 && --count` ends such a loop without a decrement that
   could overflow. Two 16-bit pixels are read or written at once where the assembly does so, an odd one first
   by itself, and with a table of three-byte entries four bytes are read and written for each pixel. */

/* Maps count one-byte pixels through a table whose entries are size bytes wide (the low byte of size, 1 to 4; another
   maps nothing), writing them one, two, three or four bytes at a time; with three-byte entries see the note there. */
void __cdecl bitmap_map_pixels8(void *dst, byte *src, int count, int size, void *table)
{
    byte index;
    int pairs_left;
    ushort pixel_pair;
    ushort mapped;
    uint mapped_high;
    uint entry_offset;

    switch ((byte)size) {                       /* only the low byte of size is compared */
    case 1: {                                   /* one-byte entries, a byte out per pixel */
        byte *entries = table;
        byte *out = dst;

        do {
            index = *src;
            src++;
            *out = entries[index];
            out++;
        } while (count > 1 && --count);
        break;
    }
    case 2: {                                   /* two-byte entries: an odd count's first pixel alone, then two a pass */
        ushort *entries = table;

        pairs_left = (uint)count >> 1;          /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
        if ((count & 1) != 0) {
            ushort *out = dst;

            index = *src;
            src++;
            *out = entries[index];
            dst = out + 1;
        }
        /* note: the pair loop is a do-while too: a count of 0 or 1 still maps one pair, two pixels past count */
        do {
            uint *out = dst;

            pixel_pair = *(ushort *)src;        /* two pixels with one load, the first in the low byte */
            mapped_high = entries[pixel_pair >> 8];
            mapped = entries[pixel_pair & 0xff];
            src += 2;
            *out = mapped_high << 16 | mapped;  /* both entries with one store, the first pixel's in the low half */
            dst = out + 1;
        } while (--pairs_left > 0);
        break;
    }
    case 3: {                                   /* three-byte entries: a dword read and a dword written per pixel */
        byte *entries = table;
        byte *out = dst;

        entry_offset = 0;
        do {
            /* note: the assembly clears the offset once, before the loop, and each pass replaces only its low byte
               with the pixel: from the second pixel on, the bits above the low byte of the previous offset (three
               times its index) stay in the index. Once an offset passes 0xff, the next pixel's offset is 0x300 or
               more, past the table's 256 entries, and the high bits it keeps carry on to the pixels after it. */
            entry_offset = ((entry_offset & 0xffffff00) | *src) * 3;
            src++;
            *(uint *)out = *(uint *)(entries + entry_offset);   /* note: four bytes read and written for three */
            out += 3;
        } while (count > 1 && --count);
        break;
    }
    case 4: {                                   /* four-byte entries */
        uint *entries = table;
        uint *out = dst;

        do {
            index = *src;
            src++;
            *out = entries[index];
            out++;
        } while (count > 1 && --count);
        break;
    }
    default:                                    /* any other size maps nothing */
        break;
    }
}

/* Maps count two-byte pixels through a table whose entries are size bytes wide (the low byte of size, 1 to 4; another
   maps nothing), writing them one, two, three or four bytes at a time; with three-byte entries see the note there. */
void __cdecl bitmap_map_pixels16(void *dst, ushort *src, int count, int size, void *table)
{
    ushort pixel;
    int pairs_left;
    uint pixel_pair;
    ushort mapped;
    uint mapped_high;
    uint entry_offset;

    switch ((byte)size) {                       /* only the low byte of size is compared */
    case 1: {                                   /* one-byte entries, a byte out per pixel */
        byte *entries = table;
        byte *out = dst;

        do {
            pixel = *src;
            src++;
            *out = entries[pixel];
            out++;
        } while (count > 1 && --count);
        break;
    }
    case 2: {                                   /* two-byte entries: an odd count's first pixel alone, then two a pass */
        ushort *entries = table;

        pairs_left = (uint)count >> 1;          /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
        if ((count & 1) != 0) {
            ushort *out = dst;

            pixel = *src;
            src++;
            *out = entries[pixel];
            dst = out + 1;
        }
        /* note: the pair loop is a do-while too: a count of 0 or 1 still maps one pair, two pixels past count */
        do {
            uint *out = dst;

            pixel_pair = *(uint *)src;          /* two pixels with one load, the first in the low half */
            src += 2;
            mapped = entries[pixel_pair & 0xffff];
            mapped_high = entries[pixel_pair >> 16];
            *out = mapped_high << 16 | mapped;  /* the first pixel's entry in the low half */
            dst = out + 1;
        } while (--pairs_left > 0);
        break;
    }
    case 3: {                                   /* three-byte entries: a dword read and a dword written per pixel */
        byte *entries = table;
        byte *out = dst;

        entry_offset = 0;
        do {
            /* note: as in bitmap_map_pixels8, the offset is cleared once, before the loop, and each pass replaces only
               its low half with the pixel: from the second pixel on, the bits above the low half of the previous
               offset (three times its index) stay in the index. Once an offset passes 0xffff, the next pixel's
               offset is 0x30000 or more, past the table's 65536 entries, and the high bits it keeps carry on to
               the pixels after it. */
            entry_offset = ((entry_offset & 0xffff0000) | *src) * 3;
            src++;
            *(uint *)out = *(uint *)(entries + entry_offset);   /* note: four bytes read and written for three */
            out += 3;
        } while (count > 1 && --count);
        break;
    }
    case 4: {                                   /* four-byte entries */
        uint *entries = table;
        uint *out = dst;

        do {
            pixel = *src;
            src++;
            *out = entries[pixel];
            out++;
        } while (count > 1 && --count);
        break;
    }
    default:                                    /* any other size maps nothing */
        break;
    }
}

/* Packs count four-byte pixels into 16-bit pixels of five bits a component, the first component in bits 14 to 10;
   hand-written assembly, two pixels a pass. */
void __cdecl bitmap_pack_555(void *dst, void *rgba, int count)
{
    uint *in = rgba;
    int pairs_left;
    uint pix;
    uint pix0;
    uint pix1;
    uint packed;
    uint packed0;
    uint packed1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        ushort *out = dst;

        pix = in[0] & 0xf8f8f8;                 /* the top five bits of bytes 0 to 2; byte 3 is dropped */
        packed = (pix & 0xf8) << 7              /* byte 0 to bits 14..10 */
               | (pix & 0xf800) >> 6            /* byte 1 to bits 9..5 */
               | pix >> 19;                     /* byte 2 to bits 4..0 */
        *out = (ushort)packed;
        in += 1;
        dst = out + 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still packs one pair, two pixels past count */
    do {
        uint *out = dst;                        /* from here on, two pixels a store */

        pix1 = in[1] & 0xf8f8f8;
        pix0 = in[0] & 0xf8f8f8;
        packed1 = (pix1 & 0xf8) << 7 | (pix1 & 0xf800) >> 6 | pix1 >> 19;
        packed0 = (pix0 & 0xf8) << 7 | (pix0 & 0xf800) >> 6 | pix0 >> 19;
        *out = packed1 << 16 | packed0;         /* the first pixel in the low half */
        in += 2;
        dst = out + 1;
    } while (--pairs_left > 0);
}

/* Unpacks count 16-bit pixels of five bits a component, the first component in bits 14 to 10, into four bytes each;
   hand-written assembly, two pixels a pass. */
void __cdecl bitmap_unpack_555(void *rgba, void *src, int count)
{
    uint *out = rgba;
    ushort *in = src;
    int pairs_left;
    ushort pix;
    ushort pix0;
    ushort pix1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        pix = in[0];
        /* each component to the top five bits of its byte with the three bits below it set, and 0xff in byte 3: the
           assembly moves bytes through EBX, rotates it, then ORs it with 0xff070707 */
        out[0] = (pix & 0x7c00) >> 7            /* bits 14..10 to byte 0 */
               | (pix & 0x3e0) << 6             /* bits 9..5 to byte 1 */
               | (pix & 0x1f) << 19             /* bits 4..0 to byte 2 */
               | 0xff070707;
        in += 1;
        out += 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still unpacks one pair, two pixels past count */
    do {
        pix1 = in[1];
        pix0 = in[0];
        out[1] = (pix1 & 0x7c00) >> 7 | (pix1 & 0x3e0) << 6 | (pix1 & 0x1f) << 19 | 0xff070707;
        out[0] = (pix0 & 0x7c00) >> 7 | (pix0 & 0x3e0) << 6 | (pix0 & 0x1f) << 19 | 0xff070707;
        in += 2;
        out += 2;
    } while (--pairs_left > 0);
}

/* Packs count four-byte pixels into 16-bit pixels of five, six and five bits, the first component in bits 15 to 11;
   hand-written assembly, two pixels a pass. */
void __cdecl bitmap_pack_565(void *dst, void *rgba, int count)
{
    uint *in = rgba;
    int pairs_left;
    uint pix;
    uint pix0;
    uint pix1;
    uint packed;
    uint packed0;
    uint packed1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        ushort *out = dst;

        pix = in[0] & 0xf8fcf8;                 /* the top five, six and five bits of bytes 0 to 2; byte 3 is dropped */
        packed = (pix & 0xf8) << 8              /* byte 0 to bits 15..11 */
               | (pix & 0xfc00) >> 5            /* byte 1 to bits 10..5 */
               | pix >> 19;                     /* byte 2 to bits 4..0 */
        *out = (ushort)packed;
        in += 1;
        dst = out + 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still packs one pair, two pixels past count */
    do {
        uint *out = dst;                        /* from here on, two pixels a store */

        pix1 = in[1] & 0xf8fcf8;
        pix0 = in[0] & 0xf8fcf8;
        packed1 = (pix1 & 0xf8) << 8 | (pix1 & 0xfc00) >> 5 | pix1 >> 19;
        packed0 = (pix0 & 0xf8) << 8 | (pix0 & 0xfc00) >> 5 | pix0 >> 19;
        *out = packed1 << 16 | packed0;         /* the first pixel in the low half */
        in += 2;
        dst = out + 1;
    } while (--pairs_left > 0);
}

/* Unpacks count 16-bit pixels of five, six and five bits, the first component in bits 15 to 11, into four bytes each;
   hand-written assembly, two pixels a pass. */
void __cdecl bitmap_unpack_565(void *rgba, void *src, int count)
{
    uint *out = rgba;
    ushort *in = src;
    int pairs_left;
    ushort pix;
    ushort pix0;
    ushort pix1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        pix = in[0];
        /* each component to the top of its byte with the bits below it set, and 0xff in byte 3: the assembly moves
           bytes through EBX, rotates it, then ORs it with 0xff070307 */
        out[0] = (pix & 0xf800) >> 8            /* bits 15..11 to byte 0 */
               | (pix & 0x7e0) << 5             /* bits 10..5 to byte 1 */
               | (pix & 0x1f) << 19             /* bits 4..0 to byte 2 */
               | 0xff070307;
        in += 1;
        out += 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still unpacks one pair, two pixels past count */
    do {
        pix1 = in[1];
        pix0 = in[0];
        out[1] = (pix1 & 0xf800) >> 8 | (pix1 & 0x7e0) << 5 | (pix1 & 0x1f) << 19 | 0xff070307;
        out[0] = (pix0 & 0xf800) >> 8 | (pix0 & 0x7e0) << 5 | (pix0 & 0x1f) << 19 | 0xff070307;
        in += 2;
        out += 2;
    } while (--pairs_left > 0);
}

/* Packs count four-byte pixels into 16-bit pixels of five, six and five bits with the first component in the low five
   bits, the other 565 order; hand-written assembly, two pixels a pass. */
void __cdecl bitmap_pack_bgr565(void *dst, void *rgba, int count)
{
    uint *in = rgba;
    int pairs_left;
    uint pix;
    uint pix0;
    uint pix1;
    uint packed;
    uint packed0;
    uint packed1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        ushort *out = dst;

        /* unlike in bitmap_pack_555 and bitmap_pack_565, the pixel is not masked as a whole: the assembly's shifts
           drop each component's low bits, which the masks below stand for, and its 16-bit store drops byte 3 */
        pix = in[0];
        packed = (pix & 0xf8) >> 3              /* byte 0 to bits 4..0 */
               | (pix & 0xfc00) >> 5            /* byte 1 to bits 10..5 */
               | (pix & 0xf80000) >> 8;         /* byte 2 to bits 15..11 */
        *out = (ushort)packed;
        in += 1;
        dst = out + 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still packs one pair, two pixels past count */
    do {
        uint *out = dst;                        /* from here on, two pixels a store */

        pix1 = in[1];
        pix0 = in[0];
        packed1 = (pix1 & 0xf8) >> 3 | (pix1 & 0xfc00) >> 5 | (pix1 & 0xf80000) >> 8;
        packed0 = (pix0 & 0xf8) >> 3 | (pix0 & 0xfc00) >> 5 | (pix0 & 0xf80000) >> 8;
        *out = packed1 << 16 | packed0;         /* the first pixel in the low half */
        in += 2;
        dst = out + 1;
    } while (--pairs_left > 0);
}

/* Unpacks count 16-bit pixels of five, six and five bits with the first component in the low five bits, the other
   565 order, into four bytes each; hand-written assembly, two pixels a pass. */
void __cdecl bitmap_unpack_bgr565(void *rgba, void *src, int count)
{
    uint *out = rgba;
    ushort *in = src;
    int pairs_left;
    ushort pix;
    ushort pix0;
    ushort pix1;

    pairs_left = (uint)count >> 1;              /* SHR: the count as unsigned; the bit shifted out is the odd pixel */
    if ((count & 1) != 0) {
        pix = in[0];
        /* each component to the top of its byte */
        /* note: no OR here, unlike bitmap_unpack_555 and bitmap_unpack_565: the bits below each component and byte 3
           stay 0, where those two set them and give 0xff in byte 3 */
        out[0] = (pix & 0x1f) << 3              /* bits 4..0 to byte 0 */
               | (pix & 0x7e0) << 5             /* bits 10..5 to byte 1 */
               | (pix & 0xf800) << 8;           /* bits 15..11 to byte 2 */
        in += 1;
        out += 1;
    }
    /* note: the loop is a do-while: a count of 0 or 1 still unpacks one pair, two pixels past count */
    do {
        pix1 = in[1];
        pix0 = in[0];
        out[1] = (pix1 & 0x1f) << 3 | (pix1 & 0x7e0) << 5 | (pix1 & 0xf800) << 8;
        out[0] = (pix0 & 0x1f) << 3 | (pix0 & 0x7e0) << 5 | (pix0 & 0xf800) << 8;
        in += 2;
        out += 2;
    } while (--pairs_left > 0);
}
