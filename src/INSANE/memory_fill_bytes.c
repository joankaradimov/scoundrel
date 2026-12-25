#include "rs3d_decls.h"

/* memory_fill_bytes: the fill loop behind memory_fill, which stores whole words, for a large size in blocks
   of 20000 bytes at first; the odd bytes of the size come before the last words. */

/* Fills size bytes at dst with value: value spread over a whole word, blocks of 5000 words, then the size modulo 4 odd bytes and the rest as words. */
void __cdecl memory_fill_bytes(void *dst, byte value, int size)
{
    uint fill_word;   /* value in each of the four bytes of a word */
    uint *words;      /* the address, stored a word at a time */
    byte *bytes;      /* the address, stored a byte at a time */
    uint count;       /* the stores left in the current run */

    /* The original is one inline-assembly block between PUSHAD and POPAD (EDI the address, EAX the
       word, ECX the size and each run's count): every register comes back as it was, so nothing is
       returned. dst carries the address from one run of stores to the next. */
    fill_word = value;
    fill_word = (fill_word << 8) | value;
    fill_word = (fill_word << 8) | value;
    fill_word = (fill_word << 8) | value;

    words = dst;
    if (size >= 20000) {
        /* blocks of 5000 words, 20000 bytes each */
        do {
            for (count = 5000; count != 0; count--) {
                *words++ = fill_word;
            }
            size -= 20000;
        } while (size > 20000);
        /* note: the first block runs at 20000 bytes or more, a later one only at more than 20000: a
           remainder of exactly 20000 goes to the word run at the end, which stores the same 5000 words. */
    }
    dst = words;

    /* the odd bytes, before the rest; note: they come first, so the words after them sit at
       dst + (size & 3), unaligned where dst is aligned, as the original stores them */
    if ((size & 3) != 0) {
        bytes = dst;
        for (count = size & 3; count != 0; count--) {
            *bytes++ = value;
        }
        dst = bytes;
    }

    /* the rest, as words; note: the size is tested signed above but shifted unsigned here, so a
       negative size stores 2^29 to 2^30 words */
    words = dst;
    for (count = (uint)size >> 2; count != 0; count--) {
        *words++ = fill_word;
    }
}
