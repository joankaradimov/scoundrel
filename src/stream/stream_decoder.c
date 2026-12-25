#include "rs3d_decls.h"

static uint __fastcall stream_swap_bytes(uint value);

/* stream_decoder: the decoder of one packed speech sample while it is played; the speech player has one for
   each of its eight streams and calls stream_decoder_update from the HAL's 10 ms hook. A pass copies up to
   0x400 bytes of the sample into a ring of 0x1000 bytes, decodes a few blocks of 160 samples into the output
   buffer, another ring, and pads that with silence once the sample is used up. The states: 0 no sample, 1
   filling the buffer, 2 ready, 3 playing, 4 finished. */

/* Copies count bytes from src to dst, one byte at a time, lowest address first. */
void __fastcall stream_copy_bytes(void *dst, void *src, int count)
{
    byte *src_p = src;
    byte *dst_p = dst;

    for (; count != 0; count--) {
        *dst_p = *src_p;
        dst_p++;
        src_p++;
    }
}

/* Writes the same byte to count bytes starting at dst. */
void __fastcall stream_fill_bytes(void *dst, byte value, int count)
{
    byte *dst_p = dst;

    for (; count != 0; count--) {
        *dst_p = value;
        dst_p++;
    }
}

/* Resets a decoder onto a packed sample and its 16-bit output buffer; state 1 with a source, 0 without. */
void __fastcall stream_decoder_init(stream_decoder *dec, byte *source, short *pcm, uint pcm_samples)
{
    stream_fill_bytes(dec, 0, 0x190);   /* the codec state: every member before source */
    dec->last_lag = 40;
    dec->source = source;
    dec->pcm = pcm;
    dec->pcm_samples = pcm_samples;
    dec->play_samples_left = 0;
    if (source == NULL)
        dec->state = 0;
    else
        dec->state = 1;
    dec->field_0x41bc = 0;
    dec->rate = 0;
    dec->fetch_dwords_left = 0;
    dec->blocks_left = 0;
    dec->bit_pos = 0;
    dec->fetched_bytes = 0;
    dec->consumed_bytes = 0;
    dec->decode_pos = 0;
    dec->play_pos = 0;
    dec->blocks_per_pass = 2;
    dec->fetch_done = 0;
}

/* One pass of a decoder: accounts a fetch, starts the next, decodes or pads blocks, and moves state 1 to 2 once the output
   buffer is within 320 samples of full. */
void __fastcall stream_decoder_update(stream_decoder *dec)
{
    int pass_blocks_left = dec->blocks_per_pass;
    int copy_bytes;

    if (dec->fetch_done) {
        dec->fetch_done = 0;
        if (dec->fetched_bytes == 0) {
            /* the sample's 12-byte big-endian header: a dword skipped, the block count and the rate in one
               dword, the size in dwords in the low 24 bits of the next */
            dec->blocks_left = (stream_swap_bytes(dec->fetch_ring[1]) >> 16) & 0xffff;
            dec->rate = stream_swap_bytes(dec->fetch_ring[1]) & 0xffff;
            dec->fetch_dwords_left = stream_swap_bytes(dec->fetch_ring[2]) & 0xffffff;
            dec->bit_pos = 0x60;   /* past the header's 96 bits */
        }
        dec->fetched_bytes += 0x400;
        if (dec->fetch_dwords_left > 0x100)
            dec->fetch_dwords_left -= 0x100;
        else
            dec->fetch_dwords_left = 0;
        dec->field_0x41bc = 0;
    }

    /* the next fetch of up to 0x400 bytes into the 0x1000-byte ring, while at most 0xc00 fetched bytes wait */
    if ((dec->state == 1 || dec->state == 2 || dec->state == 3)
        && dec->fetched_bytes - dec->consumed_bytes <= 0xc00) {
        if (dec->fetched_bytes == 0)
            copy_bytes = 0x400;
        else
            copy_bytes = dec->fetch_dwords_left > 0x100 ? 0x400 : dec->fetch_dwords_left << 2;
        if (copy_bytes > 0) {
            stream_copy_bytes(&dec->fetch_ring[(dec->fetched_bytes % 0x1000) / 4], dec->source + dec->fetched_bytes,
                              copy_bytes);
            dec->fetch_done = 1;
        }
    }

    /* decode blocks of 160 samples while the buffer has room and enough of the sample is fetched */
    /* note: the original addresses the output buffer in dwords: it halves the sample index and scales it by four
       bytes (SHR 1, then x4), which rounds an odd index down; written here as / 2 * 2 samples */
    /* note: state 1 does not look at the block count: a sample with fewer blocks than are decoded before the state
       leaves 1 is decoded on past its end, and blocks_left wraps from 0 to 0xffff, so the silence below does not
       follow it */
    while (dec->decode_pos - dec->play_pos < dec->pcm_samples - 160
           && (dec->state == 1 || dec->blocks_left > 0)
           && ((dec->fetched_bytes > 0 && dec->fetch_dwords_left <= 0)
               || dec->fetched_bytes - dec->consumed_bytes > 0x24)
           && pass_blocks_left > 0) {
        stream_decode_block(dec, dec->pcm + (dec->decode_pos % dec->pcm_samples) / 2 * 2);
        dec->consumed_bytes = (dec->bit_pos >> 3) & ~3u;   /* the bytes read, rounded down to a dword */
        dec->decode_pos += 160;
        dec->blocks_left--;
        if (dec->blocks_left == 0)
            dec->play_samples_left = dec->pcm_samples;
        pass_blocks_left--;
    }

    /* once the sample's blocks are used up, pad with blocks of silence (320 bytes) */
    if ((dec->state == 3 || dec->state == 4) && dec->blocks_left <= 0) {
        while (dec->decode_pos - dec->play_pos < dec->pcm_samples - 160 && pass_blocks_left > 0) {
            stream_fill_bytes(dec->pcm + (dec->decode_pos % dec->pcm_samples) / 2 * 2, 0, 320);
            dec->decode_pos += 160;
            pass_blocks_left--;
        }
    }

    switch (dec->state) {   /* a switch in the original (the state in a temporary, compared with 1), with one case */
    case 1:
        if (dec->decode_pos - dec->play_pos >= dec->pcm_samples - 320)
            dec->state = 2;
        break;
    }
}

/* Returns its argument with the order of its four bytes reversed. */
uint __fastcall stream_swap_bytes(uint value)
{
    uint swapped;

    swapped = value >> 24;
    swapped |= (value >> 8) & 0xff00;
    swapped |= (value << 8) & 0xff0000;
    swapped |= value << 24;
    return swapped;
}

/* Takes count consumed samples off a playing decoder's drain counter, where that runs, and finishes the decoder when
   it is used up; moves the play cursor on by count, but no further than is decoded, and returns how far it moved.
   Returns 0 when the decoder is not playing. */
uint __fastcall stream_decoder_consume(stream_decoder *dec, uint count)
{
    uint moved;

    if (dec->state == 3) {
        if (dec->play_samples_left > 0) {
            dec->play_samples_left -= count;
            if (dec->play_samples_left <= 0) {
                dec->state = 4;
                dec->play_samples_left = 0;
            }
        }
        if (dec->decode_pos - dec->play_pos > count)
            moved = count;
        else
            moved = dec->decode_pos - dec->play_pos;
        dec->play_pos += moved;
        return moved;
    }
    return 0;
}

/* Starts playback on a decoder that has filled its buffer: state 2 becomes 3, any other state stays. */
void __fastcall stream_decoder_play(stream_decoder *dec)
{
    if (dec->state == 2)
        dec->state = 3;
}

/* Puts a decoder straight into state 4, the finished state. */
void __fastcall stream_decoder_stop(stream_decoder *dec)
{
    dec->state = 4;
}
