#include "rs3d_decls.h"

/* gif_lzw: the LZW coding of GIF images, one pixel a call, read and written through the caller's file
   services. The decoder serves readgif.c; the compressor is used by nothing in the program. All of its state
   is global and the two halves share it, the compressor's hash and code tables being the decoder's suffix
   and prefix tables, so only one image can be in work at a time. */

/* Starts GIF LZW compression of one image; returns 1 when the code-size byte could not be written, else the write-error count. */
short __cdecl gif_compress_start(file_services *services, void *file, int code_size)
{
    byte code_size_byte;

    gif_file = services;
    gif_write_errors = 0;
    gif_bit_pos = 0;
    gif_cleared = 0;
    gif_start_code_size = (short)(code_size + 1);
    gif_clear_code = 1 << code_size;
    gif_end_code = gif_clear_code + 1;
    gif_first_free_code = gif_end_code + 1;
    gif_code_size = gif_start_code_size;
    gif_max_code = (1 << gif_code_size) - 1;
    gif_free_code = (short)gif_first_free_code;
    memset(gif_hash, 0xff, sizeof(gif_hash));
    gif_code_size = gif_start_code_size; /* note: stored a second time, as the code does */
    gif_first_pixel = 1;
    code_size_byte = (byte)code_size;
    if (gif_file->write(file, &code_size_byte, 1) != 1)
        return 1;
    gif_output_code((short)gif_clear_code, file);
    return (short)gif_write_errors;
}

/* Appends one LZW code to the GIF sub-block being built, writes the sub-block out when it fills, and raises the code size when the free code passes the maximum. */
void __cdecl gif_output_code(short code, void *file)
{
    short bits_left;
    short byte_index;
    short bit_offset;

    bit_offset = gif_bit_pos;
    bits_left = gif_code_size;
    byte_index = (bit_offset >> 3) + 1; /* past the sub-block's length byte */
    bit_offset &= 7;
    gif_bit_pos += gif_code_size;
    gif_block[byte_index] = (gif_block[byte_index] & gif_low_mask[bit_offset]) |
                            ((code << bit_offset) & gif_high_mask[bit_offset]);
    byte_index++;
    bits_left -= 8 - bit_offset;
    code >>= 8 - bit_offset;
    if (bits_left >= 8) {
        gif_block[byte_index] = (byte)code;
        byte_index++;
        code >>= 8;
        bits_left -= 8;
    }
    if (byte_index == 0x100) {
        gif_write_block(0xff, file);
        gif_bit_pos -= 0x7f8; /* the 255 bytes written */
        byte_index = 1;
    }
    if (bits_left > 0) {
        if (byte_index == 0xff) {
            gif_write_block(0xfe, file);
            byte_index = 1;
            gif_bit_pos -= 0x7f0; /* the 254 bytes written */
        }
        gif_block[byte_index] = (byte)code;
    }
    if (gif_bit_pos == 0x7f0) {
        gif_write_block(0xfe, file);
        gif_bit_pos = 0;
    }
    if (gif_free_code > gif_max_code || gif_cleared > 0) {
        if (gif_cleared) {
            gif_code_size = gif_start_code_size;
            gif_max_code = (1 << gif_code_size) - 1;
            gif_cleared = 0;
        } else {
            gif_code_size++;
            if (gif_code_size == 12)
                gif_max_code = gif_code_limit;
            else
                gif_max_code = (1 << gif_code_size) - 1;
        }
    }
}

/* Feeds one pixel index to the GIF LZW compressor (the first pixel only sets the prefix code and the hash shift); returns the write-error count. */
short __cdecl gif_compress_pixel(void *file, int pixel)
{
    short probe_step;
    short slot;

    gif_write_errors = 0;
    if (gif_first_pixel) {
        gif_prefix_code = (byte)pixel;
        gif_hash_shift = 0;
        for (gif_hash_key = 5003; gif_hash_key < 0x10000; gif_hash_key *= 2)
            gif_hash_shift++;
        gif_hash_shift = 8 - gif_hash_shift;
        gif_first_pixel = 0;
        return (short)gif_write_errors;
    }
    gif_hash_key = ((pixel & 0xff) << 12) + gif_prefix_code;
    slot = ((pixel & 0xff) << gif_hash_shift) ^ gif_prefix_code;
    if (gif_hash[slot] == gif_hash_key) {
        gif_prefix_code = gif_code_table[slot];
        return (short)gif_write_errors;
    }
    if (gif_hash[slot] >= 0) {
        /* the slot holds another key: probe with the secondary step */
        probe_step = 5003 - slot;
        if (slot == 0)
            probe_step = 1;
        do {
            slot -= probe_step;
            if (slot < 0)
                slot += 5003;
            if (gif_hash[slot] == gif_hash_key) {
                gif_prefix_code = gif_code_table[slot];
                return (short)gif_write_errors;
            }
        } while (gif_hash[slot] > 0);
    }
    gif_output_code(gif_prefix_code, file);
    gif_prefix_code = (byte)pixel;
    if (gif_free_code < gif_code_limit) {
        gif_code_table[slot] = gif_free_code;
        gif_free_code++;
        gif_hash[slot] = gif_hash_key;
    } else {
        gif_clear_codes(file);
    }
    return (short)gif_write_errors;
}

/* Clears the GIF LZW compressor's code assignments and emits the clear code. */
void __cdecl gif_clear_codes(void *file)
{
    memset(gif_hash, 0xff, sizeof(gif_hash));
    gif_free_code = (short)gif_first_free_code;
    gif_cleared = 1;
    gif_output_code((short)gif_clear_code, file);
}

/* Starts GIF LZW decompression of one image: the codes, the tables, an empty output stack and a used-up sub-block; returns 0. */
int __cdecl gif_decompress_start(file_services *services, int code_size)
{
    short code;

    gif_file = services;
    gif_start_code_size = (short)(code_size + 1);
    gif_clear_code = 1 << code_size;
    gif_end_code = gif_clear_code + 1;
    gif_first_free_code = gif_end_code + 1;
    gif_code_size = gif_start_code_size;
    gif_cleared = 0;
    gif_code_size = gif_start_code_size; /* note: stored a second time, as the code does */
    gif_max_code = (1 << gif_code_size) - 1;
    memset(gif_prefix_table, 0, 0x400); /* the first 0x200 prefix codes */
    for (code = 0xff; code >= 0; code--)
        gif_suffix_table[code] = (byte)code;
    gif_free_code = (short)gif_first_free_code;
    gif_stack_ptr = gif_stack;
    gif_block_pos = gif_block_size; /* the next read fetches a sub-block */
    gif_bit_pos = 0;
    return 0;
}

/* Returns the next pixel index of the GIF image, or -1 at the end code: expands one code onto the output stack when it is empty, then pops it. */
int __cdecl gif_decompress_pixel(void *file)
{
    short in_code;
    short code;

    if (gif_stack_ptr == gif_stack) {
        code = gif_read_code(file);
        /* note: never true below a code size of 16 bits: gif_read_code masks its code to the code size and cannot
           reach its own -1 returns; the same holds for the -1 test after a clear code */
        if (code <= -1)
            return -1;
        if (code == gif_clear_code) {
            memset(gif_prefix_table, 0, 0x400);
            gif_cleared = 1;
            gif_free_code = (short)(gif_first_free_code - 1);
            code = gif_read_code(file);
            if (code == -1)
                return -1;
        }
        if (code == gif_end_code)
            return -1;
        in_code = code;
        if (code >= gif_free_code) {
            /* a code the tables do not hold yet: the previous string, then its own first byte */
            *gif_stack_ptr++ = (byte)gif_first_byte;
            code = gif_old_code;
        }
        while (code >= gif_end_code) {
            *gif_stack_ptr++ = gif_suffix_table[code];
            code = gif_prefix_table[code];
        }
        gif_first_byte = gif_suffix_table[code];
        *gif_stack_ptr++ = (byte)gif_first_byte;
        code = gif_free_code;
        if (code < gif_code_limit) {
            gif_prefix_table[code] = gif_old_code;
            gif_suffix_table[code] = (byte)gif_first_byte;
            gif_free_code = code + 1;
        }
        gif_old_code = in_code;
    }
    gif_stack_ptr--;
    return *gif_stack_ptr;
}

/* Reads the next LZW code of the current code size out of the GIF sub-block stream, raising the code size as the free code passes the maximum and resetting it after a clear. */
short __cdecl gif_read_code(void *file)
{
    short bits_left;
    short next_byte;
    short code;
    short shift;

    if (gif_free_code > gif_max_code) {
        gif_code_size++;
        if (gif_code_size == 12)
            gif_max_code = gif_code_limit;
        else
            gif_max_code = (1 << gif_code_size) - 1;
    }
    if (gif_cleared > 0) {
        gif_code_size = gif_start_code_size;
        gif_max_code = (1 << gif_code_size) - 1;
        gif_cleared = 0;
    }
    if (gif_bit_pos == 0) {
        code = gif_read_block_byte(file);
        /* note: never true: the short is sign-extended before the compare with 0xffff, so a failed read's -1 is
           taken as the byte 0xff; the same holds for the two tests below */
        if (code == 0xffff)
            return -1;
        gif_cur_byte = (byte)code;
    }
    shift = gif_bit_pos;
    bits_left = gif_code_size;
    shift &= 7;
    code = gif_cur_byte >> shift;
    bits_left -= 8 - shift;
    shift = 8 - shift;
    if (bits_left >= 8) {
        next_byte = gif_read_block_byte(file);
        if (next_byte == 0xffff)
            return -1;
        gif_cur_byte = (byte)next_byte;
        code |= gif_cur_byte << shift;
        shift += 8;
        bits_left -= 8;
    }
    if (bits_left > 0) {
        next_byte = gif_read_block_byte(file);
        if (next_byte == 0xffff)
            return -1;
        gif_cur_byte = (byte)next_byte;
        code |= (next_byte & gif_low_mask[bits_left]) << shift;
    }
    gif_bit_pos += gif_code_size;
    gif_bit_pos &= 7;
    return code & ((1 << gif_code_size) - 1);
}

/* Returns the next byte of the GIF image's sub-block stream, reading the next sub-block when this one is used up; -1 when a read is short. */
short __cdecl gif_read_block_byte(void *file)
{
    if (gif_block_pos == gif_block_size) {
        gif_block_size = 0; /* the one-byte length is read into its low byte */
        if (gif_file->read(file, &gif_block_size, 1) != 1)
            return -1;
        if (gif_file->read(file, gif_block, gif_block_size) != gif_block_size)
            return -1;
        gif_block_pos = 0;
    }
    return gif_block[gif_block_pos++];
}

/* Ends GIF LZW compression of one image: emits the prefix code and the end code and writes the last sub-block; returns the write-error count. */
short __cdecl gif_compress_end(void *file)
{
    gif_write_errors = 0;
    gif_output_code(gif_prefix_code, file);
    gif_output_code((short)gif_end_code, file);
    /* note: the test is against 1, not 0: at a bit position of 1 the last byte, holding one bit, is not written,
       and at 0 a sub-block of length 0 is */
    if (gif_bit_pos != 1)
        gif_write_block((gif_bit_pos + 7) >> 3, file);
    return (short)gif_write_errors;
}

/* Writes one GIF sub-block, its length byte and count data bytes, counting a short write as an error. */
void __cdecl gif_write_block(short count, void *file)
{
    gif_block[0] = (byte)count;
    if (gif_file->write(file, gif_block, count + 1) != count + 1)
        gif_write_errors++;
}
