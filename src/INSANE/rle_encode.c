#include "rs3d_decls.h"

/* rle_encode: INSANE's run-length encoder, with which image.c packs a changed bitmap when it goes from the
   cache back into its image bank; rle_decode unpacks it. Each run starts with a header byte: its top seven
   bits plus one are the run's length, and its lowest bit chooses a repeat run (header, then the byte to
   repeat) over a literal run (header, then the bytes). The encoder takes one byte at a time and keeps its
   state in globals, so there is one encoding at a time. */

/* Run-length encodes count bytes from src into the buffer at out and returns the encoded length, or 0 when the output has reached out_size bytes with a byte still to write. */
int __cdecl rle_encode(byte *out, byte *src, int count, int out_size)
{
    rle_begin(out, out_size);
    while (count--) {
        if (rle_put_byte(*src++)) {
            return 0;
        }
    }
    return rle_end();
}

/* Starts a run-length encoding run: records the output buffer and its size, clears the written count and sets the state to 3 (nothing pending). */
void __cdecl rle_begin(byte *out, int out_size)
{
    rle_out_len = 0;
    rle_out_size = out_size;
    rle_out = out;
    rle_state = 3;
}

/* Finishes a run-length encoding run: emits the one byte still pending as a one-byte literal run and returns the encoded length, or 0 when a byte is pending and the output has no free byte. */
int __cdecl rle_end(void)
{
    if (rle_state == 2) {
        /* note: room is checked for one byte and two are written: the output can end one byte past out_size */
        if (rle_out_len >= rle_out_size) {
            return 0;
        }
        *rle_out++ = 0; /* a literal run of one */
        /* note: rle_out is left on this byte, not past it; nothing writes after rle_end before rle_begin sets it again */
        *rle_out = rle_prev_byte;
        rle_out_len += 2;
    }
    return rle_out_len;
}

/* Feeds one byte to the run-length encoder, opening, extending or closing a literal or repeat run as the byte matches the previous one or not; returns 0, or -1 when a byte has to be added to an output that has no free byte. */
int __cdecl rle_put_byte(byte b)
{
    /* note: each room check below asks for one free byte, and opening a run then writes two or three: the output
       can run two bytes past out_size (rle_encode's one caller, imagebank_store_bitmap, allocates out_size + 100 bytes) */
    switch (rle_state) {
    case 0: /* inside a literal run */
        if (b == rle_prev_byte) {
            rle_repeat_count++;
        } else {
            rle_repeat_count = 0;
        }
        if (rle_repeat_count < 3) {
            if (rle_out_len >= rle_out_size) {
                return -1;
            }
            *rle_count_at += 2;
            *rle_out++ = b;
            if (*rle_count_at == 0xfe) { /* 128 literal bytes: the run is full */
                rle_state = 3;
            }
            rle_out_len++;
        } else {
            /* the last three bytes written equal this one: the literal run gives back its last two, and a repeat
               run of three (those two and this one) is written over them, its header then the byte */
            *rle_count_at -= 4;
            rle_out -= 2;
            rle_count_at = rle_out++;
            *rle_count_at = 5;
            rle_state = 1;
            *rle_out++ = b;
        }
        break;
    case 1: /* inside a repeat run */
        if (b == rle_prev_byte) {
            *rle_count_at += 2;
            if (*rle_count_at == 0xff) { /* 128 repeats: the run is full */
                rle_state = 3;
            }
        } else {
            rle_state = 2;
        }
        break;
    case 2: /* one byte pending, rle_prev_byte */
        if (b == rle_prev_byte) {
            if (rle_out_len >= rle_out_size) {
                return -1;
            }
            rle_count_at = rle_out++;
            *rle_count_at = 3; /* a repeat run of two */
            rle_state = 1;
            *rle_out++ = b;
            rle_out_len += 2;
        } else {
            if (rle_out_len >= rle_out_size) {
                return -1;
            }
            rle_count_at = rle_out++;
            *rle_count_at = 2; /* a literal run of two */
            rle_state = 0;
            *rle_out++ = rle_prev_byte;
            *rle_out++ = b;
            rle_out_len += 3;
            rle_repeat_count = 0;
        }
        break;
    case 3: /* no run open */
        rle_state = 2;
        break;
    }
    rle_prev_byte = b;
    return 0;
}
