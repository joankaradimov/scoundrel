#include "rs3d_decls.h"

/* rle_decode: the decoder of INSANE's run-length coding, whose encoder is rle_encode. A run starts with a
   header byte: its upper seven bits are the length less one, and its lowest bit tells one byte to repeat
   from bytes to copy. The image banks (image.c), the font pages (pageres.c) and the blocky16 movie decoder
   unpack with it, at once or a byte at a time; its position is global, so one stream is read at a time. */

/* Expands size bytes of a byte-run stream from src to dst, taking each byte from the run decoder in turn. */
void __cdecl rle_decode(byte *dst, byte *src, int size)
{
    rle_decode_begin(src);
    while (size--) {
        *dst++ = rle_get_byte();
    }
    rle_decode_end();
}

/* Starts the byte-run decoder on the stream at src, set so that the next byte read fetches a run header. */
void __cdecl rle_decode_begin(byte *src)
{
    rle_decode_src = src;
    rle_decode_state = 2;
}

/* Ends a byte-run decode: the body is empty, it keeps nothing and frees nothing. */
void __cdecl rle_decode_end(void)
{
}

/* Returns the next byte of the byte-run stream, reading a run's header byte first where the last run has ended. */
byte __cdecl rle_get_byte(void)
{
    byte value;

    if (rle_decode_state == 2) {
        /* a run header: its top seven bits plus one are the run's length, its lowest bit chooses a repeat run */
        rle_decode_count = (*rle_decode_src >> 1) + 1;
        if (*rle_decode_src++ & 1) {
            rle_decode_state = 1;
            rle_decode_value = *rle_decode_src++;
        } else {
            rle_decode_state = 0;
        }
    }
    /* note: the switch has no default, so a state other than 0 or 1 here returns value unset; the state starts at 0
       (the global lies in .data's zero fill), its only writers, rle_decode_begin and this function, write 0, 1 and 2,
       and 2 has become 0 or 1 above */
    switch (rle_decode_state) {
    case 1:
        value = rle_decode_value;
        break;
    case 0:
        value = *rle_decode_src++;
        break;
    }
    rle_decode_count--;
    if (rle_decode_count == 0) {
        rle_decode_state = 2;
    }
    return value;
}
