#include "rs3d_decls.h"

static uint __fastcall stream_swap_bytes(uint value);

/* stream_decode: the speech codec behind stream_decoder: it turns the packed bits of one block into 160
   samples of 16 bits. The arithmetic is that of a GSM 06.10 full-rate (RPE-LTP) decoder, without the
   reference's saturating additions: every sum is a 32-bit int, and a store into a short keeps its low 16
   bits. The stream is not GSM's 33-byte frames but the same fields packed low bit first, in runs of coded or
   of silent blocks, each run behind a header with its kind and length. */

/* Decodes the frame's coefficients into its bank, filters the 160 values in runs of 13, 14, 13 and 120, flips the bank. */
void __fastcall stream_synth_filter(stream_decoder *dec, short *coeff_codes, short *history, short *out)
{
    short *cur_coeffs;   /* this frame's bank */
    short coeffs[8];     /* the blend handed to the lattice filter */
    int i;
    short *prev_coeffs;  /* the previous frame's bank */

    cur_coeffs = dec->coeff_hist[dec->coeff_bank];
    prev_coeffs = dec->coeff_hist[dec->coeff_bank ^ 1];
    cur_coeffs[0] = ((((coeff_codes[0] - 0x20) << 10) * 0x3333 + 0x4000) >> 15) << 1;
    cur_coeffs[1] = ((((coeff_codes[1] - 0x20) << 10) * 0x3333 + 0x4000) >> 15) << 1;
    cur_coeffs[2] = (((((coeff_codes[2] - 0x10) << 10) - 0x1000) * 0x3333 + 0x4000) >> 15) << 1;
    cur_coeffs[3] = (((((coeff_codes[3] - 0x10) << 10) + 0x1400) * 0x3333 + 0x4000) >> 15) << 1;
    cur_coeffs[4] = (((((coeff_codes[4] - 8) << 10) - 0xbc) * 0x4b17 + 0x4000) >> 15) << 1;
    cur_coeffs[5] = (((((coeff_codes[5] - 8) << 10) + 0xe00) * 0x4444 + 0x4000) >> 15) << 1;
    cur_coeffs[6] = (((((coeff_codes[6] - 4) << 10) + 0x2aa) * 0x7ade + 0x4000) >> 15) << 1;
    cur_coeffs[7] = (((((coeff_codes[7] - 4) << 10) + 0x8f0) * 0x740c + 0x4000) >> 15) << 1;

    /* the first 13 values: three quarters of the previous bank, one quarter of this one */
    for (i = 0; i < 8; i++)
        coeffs[i] = (prev_coeffs[i] >> 2) + (cur_coeffs[i] >> 2) + (prev_coeffs[i] >> 1);
    stream_filter_lattice(dec, coeffs, 13, history, out);

    /* the next 14: half of each */
    for (i = 0; i < 8; i++)
        coeffs[i] = (prev_coeffs[i] >> 1) + (cur_coeffs[i] >> 1);
    stream_filter_lattice(dec, coeffs, 14, history + 13, out + 13);

    /* the next 13: one quarter of the previous bank, three quarters of this one */
    for (i = 0; i < 8; i++)
        coeffs[i] = (prev_coeffs[i] >> 2) + (cur_coeffs[i] >> 2) + (cur_coeffs[i] >> 1);
    stream_filter_lattice(dec, coeffs, 13, history + 27, out + 27);

    /* the last 120: this bank alone */
    for (i = 0; i < 8; i++)
        coeffs[i] = cur_coeffs[i];
    stream_filter_lattice(dec, coeffs, 120, history + 40, out + 40);

    dec->coeff_bank ^= 1;
}

/* Expands the eight coefficients in place, then runs count values of in through the eight-stage lattice filter. */
void __fastcall stream_filter_lattice(stream_decoder *dec, short *coeffs, int count, short *in, short *out)
{
    int n;
    int *state;
    int value;  /* a coefficient's magnitude in the first loop, the value being filtered in the second: one
                   variable of the original's frame */
    int i;

    state = dec->filter_state;
    for (i = 0; i < 8; i++) {
        value = coeffs[i] < 0 ? -coeffs[i] : coeffs[i];
        value = value < 0x2b33 ? value << 1 : (value < 0x4e66 ? value + 0x2b33 : (value >> 2) + 0x6600);
        value = value > 0x7fff ? 0x7fff : value;
        coeffs[i] = (short)(coeffs[i] < 0 ? -value : value);
    }
    for (n = 0; n < count; n++) {
        value = in[n];
        for (i = 7; i >= 0; i--) {
            value -= (coeffs[i] * state[i] + 0x4000) >> 15;
            state[i + 1] = state[i] + ((coeffs[i] * value + 0x4000) >> 15);
        }
        *state = value;
        out[n] = (short)value;  /* note: neither saturated nor clamped: the store keeps the low 16 bits */
    }
}

/* Builds one 160-sample block from its unpacked fields, then smooths and doubles every sample and clamps it to 16 bits;
   the low three bits are cleared but in a sample clamped to 0x7fff. The thirteen pulses of each subframe are rescaled
   in place. */
void __fastcall stream_synth_block(stream_decoder *dec, short *coeff_codes, short *lags, short *gains, short *offsets,
                                   short *scales, short *pulses, short *out)
{
    short subframe[40];
    int postfilter_state;
    int value;  /* the state's scaled share, then the doubled sample: one variable of the original's frame */
    int i;

    for (i = 0; i <= 3; i++, scales++, gains++, lags++, offsets++, pulses += 13) {
        stream_synth_pulses(*scales, *offsets, pulses, subframe);
        stream_synth_lag(dec, *lags, *gains, subframe);
    }
    stream_synth_filter(dec, coeff_codes, dec->history, out);
    postfilter_state = dec->postfilter_state;
    for (i = 0; i < 160; i++) {
        value = (postfilter_state * 0x6e14 + 0x4000) >> 15;
        postfilter_state = out[i] + value;
        value = postfilter_state << 1;
        out[i] = value < -0x8000 ? -0x8000 : (value > 0x7fff ? 0x7fff : value & ~7);
    }
    dec->postfilter_state = (short)postfilter_state;
}

/* Slides the history down by 40 and appends a subframe plus the gained history at the coded lag; a lag outside 40 to
   120 is replaced by the last one used. */
void __fastcall stream_synth_lag(stream_decoder *dec, short lag, short gain_index, short *block)
{
    short gain;
    int i;
    short lagged;  /* the gained history value of one sample */
    int lag_used;

    lag_used = (lag < 40 || lag > 120) ? dec->last_lag : lag;
    dec->last_lag = (short)lag_used;
    gain = stream_gain_table[gain_index];
    for (i = 0; i < 120; i++)
        dec->history[i] = dec->history[i + 40];
    for (i = 0; i < 40; i++) {
        lagged = (gain * dec->history[120 - lag_used + i] + 0x4000) >> 15;
        dec->history[i + 120] = block[i] + lagged;
    }
}

/* Rescales a subframe's thirteen coded pulses in place and spreads them over forty zeroed samples from the coded offset. */
void __fastcall stream_synth_pulses(short scale, short offset, short *pulses, short *block)
{
    int pulse;
    int factor;      /* the mantissa's Q15 factor */
    short rounding;
    short shift;
    int i;
    short exp;
    short mant;

    switch (scale) {
    case 0:
        exp = -4;
        mant = 7;
        break;
    case 1:
        exp = -3;
        mant = 7;
        break;
    case 2:
        exp = -2;
        mant = 3;
        break;
    case 3:
        exp = -2;
        mant = 7;
        break;
    case 4:
        exp = -1;
        mant = 1;
        break;
    case 5:
        exp = -1;
        mant = 3;
        break;
    case 6:
        exp = -1;
        mant = 5;
        break;
    case 7:
        exp = -1;
        mant = 7;
        break;
    default:
        exp = (scale - 8) >> 3;
        mant = scale & 7;
    }
    factor = (mant << 11) + 0x47ff;
    shift = 6 - exp;
    /* note: scale codes 56 to 63 give exp 6 and shift 0, so this shifts by -1: the x86 shift masks the count to 31,
       and the short keeps the low 16 bits of 0x80000000, which are 0 */
    rounding = 1 << (shift - 1);
    for (i = 0; i < 13; i++) {
        pulse = (pulses[i] << 13) - 0x7000;
        pulse = (pulse * factor + 0x4000) >> 15;
        pulse = (pulse + rounding) >> shift;
        pulses[i] = (short)pulse;
    }
    for (i = 0; i <= 39; i++)
        block[i] = 0;
    for (i = 0; i <= 12; i++)
        block[offset + i * 3] = pulses[i];
}

/* Unpacks one 33-byte frame into the block builder's fields and decodes it; nothing calls it, and it returns 0. */
int __fastcall stream_decode_frame(stream_decoder *dec, byte *frame, short *out)
{
    short lags[4];
    short scales[4];
    short offsets[4];
    short coeff_codes[8];
    int subframe;
    short pulses[52];
    short gains[4];

    coeff_codes[0] = ((frame[0] & 0xf) << 2) | ((frame[1] >> 6) & 3);
    coeff_codes[1] = frame[1] & 0x3f;
    coeff_codes[2] = (frame[2] >> 3) & 0x1f;
    coeff_codes[3] = ((frame[2] & 7) << 2) | ((frame[3] >> 6) & 3);
    coeff_codes[4] = (frame[3] >> 2) & 0xf;
    coeff_codes[5] = ((frame[3] & 3) << 2) | ((frame[4] >> 6) & 3);
    coeff_codes[6] = (frame[4] >> 3) & 7;
    coeff_codes[7] = frame[4] & 7;
    for (subframe = 0; subframe < 4; subframe++) {
        lags[subframe] = (frame[subframe * 7 + 5] >> 1) & 0x7f;
        gains[subframe] = ((frame[subframe * 7 + 5] & 1) << 1) | ((frame[subframe * 7 + 6] >> 7) & 1);
        offsets[subframe] = (frame[subframe * 7 + 6] >> 5) & 3;
        scales[subframe] = ((frame[subframe * 7 + 6] & 0x1f) << 1) | ((frame[subframe * 7 + 7] >> 7) & 1);
        pulses[subframe * 13] = (frame[subframe * 7 + 7] >> 4) & 7;
        pulses[subframe * 13 + 1] = (frame[subframe * 7 + 7] >> 1) & 7;
        pulses[subframe * 13 + 2] = ((frame[subframe * 7 + 7] & 1) << 2) | ((frame[subframe * 7 + 8] >> 6) & 3);
        pulses[subframe * 13 + 3] = (frame[subframe * 7 + 8] >> 3) & 7;
        pulses[subframe * 13 + 4] = frame[subframe * 7 + 8] & 7;
        pulses[subframe * 13 + 5] = (frame[subframe * 7 + 9] >> 5) & 7;
        pulses[subframe * 13 + 6] = (frame[subframe * 7 + 9] >> 2) & 7;
        pulses[subframe * 13 + 7] = ((frame[subframe * 7 + 9] & 3) << 1) | ((frame[subframe * 7 + 10] >> 7) & 1);
        pulses[subframe * 13 + 8] = (frame[subframe * 7 + 10] >> 4) & 7;
        pulses[subframe * 13 + 9] = (frame[subframe * 7 + 10] >> 1) & 7;
        pulses[subframe * 13 + 10] = ((frame[subframe * 7 + 10] & 1) << 2) | ((frame[subframe * 7 + 11] >> 6) & 3);
        pulses[subframe * 13 + 11] = (frame[subframe * 7 + 11] >> 3) & 7;
        pulses[subframe * 13 + 12] = frame[subframe * 7 + 11] & 7;
    }
    stream_synth_block(dec, coeff_codes, lags, gains, offsets, scales, pulses, out);
    return 0;
}

/* One field of n bits from the fetch ring into dst, low bit first: from the word in bits while that word holds more than n bits; otherwise its last bits_left bits, then the next ring word, byte-swapped, for the rest. The original repeats these statements, unchanged, for every one of the 28 reads in stream_decode_block: by its form, a macro there too. A plain block, not a do-while: an unoptimized build keeps the never-taken test of a do-while, which the original has after no read. Use it as a statement of its own, never before an else. */
#define STREAM_BLOCK_READ_BITS(dst, n)                                          \
    {                                                                           \
        if (bits_left > (n)) {                                                  \
            (dst) = bits & ((1 << (n)) - 1);                                    \
            bits >>= (n);                                                       \
            bits_left -= (n);                                                   \
        } else {                                                                \
            (dst) = bits & ((1 << bits_left) - 1);                              \
            bit_pos += 32;                                                      \
            bits = stream_swap_bytes(ring[(bit_pos >> 5) & ring_mask]);         \
            if (bits_left != (n))                                               \
                (dst) |= (bits & ((1 << ((n) - bits_left)) - 1)) << bits_left;  \
            bits >>= (n) - bits_left;                                           \
            bits_left += 32 - (n);                                              \
        }                                                                       \
    }

/* Decodes the next 160-sample block from the fetch ring into out (a run header first where no run is left), a silent block as zeros, a coded one through stream_synth_block; returns 0. */
int __fastcall stream_decode_block(stream_decoder *dec, short *out)
{
    uint *ring;
    int ring_mask;
    int bit_pos;
    uint bits;
    int bits_left;
    int i;
    short coeff_codes[8];
    short lags[4];
    short gains[4];
    short offsets[4];
    short scales[4];
    short pulses[4 * 13];   /* 13 pulses for each of the four subframes */

    ring = dec->fetch_ring;
    ring_mask = 0x3ff;
    bit_pos = dec->bit_pos;
    bits = stream_swap_bytes(ring[(bit_pos >> 5) & ring_mask]) >> (bit_pos & 0x1f);
    bits_left = 32 - (bit_pos & 0x1f);
    if (dec->run_blocks_left == 0 && dec->silent_blocks_left == 0) {
        /* a run header: one tag bit, which the code keeps in the subframe counter i, then the run's length less
           one: four bits of silent blocks where the tag is set, seven bits of coded blocks where it is clear */
        STREAM_BLOCK_READ_BITS(i, 1);
        if (i != 0) {
            STREAM_BLOCK_READ_BITS(dec->silent_blocks_left, 4);
            dec->silent_blocks_left++;
        } else {
            STREAM_BLOCK_READ_BITS(dec->run_blocks_left, 7);
            dec->run_blocks_left++;
        }
    }
    if (dec->silent_blocks_left != 0) {
        stream_zero_bytes(out, 320);   /* 160 samples of two bytes */
        dec->silent_blocks_left--;
    } else {
        STREAM_BLOCK_READ_BITS(coeff_codes[0], 6);
        STREAM_BLOCK_READ_BITS(coeff_codes[1], 6);
        STREAM_BLOCK_READ_BITS(coeff_codes[2], 5);
        STREAM_BLOCK_READ_BITS(coeff_codes[3], 5);
        STREAM_BLOCK_READ_BITS(coeff_codes[4], 4);
        STREAM_BLOCK_READ_BITS(coeff_codes[5], 4);
        STREAM_BLOCK_READ_BITS(coeff_codes[6], 3);
        STREAM_BLOCK_READ_BITS(coeff_codes[7], 3);
        for (i = 0; i < 4; i++) {
            STREAM_BLOCK_READ_BITS(lags[i], 7);
            STREAM_BLOCK_READ_BITS(gains[i], 2);
            STREAM_BLOCK_READ_BITS(offsets[i], 2);
            STREAM_BLOCK_READ_BITS(scales[i], 6);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 0], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 1], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 2], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 3], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 4], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 5], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 6], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 7], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 8], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 9], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 10], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 11], 3);
            STREAM_BLOCK_READ_BITS(pulses[i * 13 + 12], 3);
        }
        dec->run_blocks_left--;
        stream_synth_block(dec, coeff_codes, lags, gains, offsets, scales, pulses, out);
    }
    dec->bit_pos = (bit_pos & ~0x1f) + (32 - bits_left);
    return 0;
}

#undef STREAM_BLOCK_READ_BITS

/* Writes zero to count bytes starting at dst. */
void __fastcall stream_zero_bytes(void *dst, int count)
{
    byte *dst_p;

    dst_p = dst;
    for (; count != 0; count--) {
        *dst_p = 0;
        dst_p++;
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
