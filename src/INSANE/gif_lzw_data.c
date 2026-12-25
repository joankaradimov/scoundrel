/* gif_lzw.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

short gif_code_limit = 4096;
byte gif_high_mask[9] = {255, 254, 252, 248, 240, 224, 192, 128};
byte gif_low_mask[9] = {0, 1, 3, 7, 15, 31, 63, 127, 255};
short *gif_prefix_table = gif_code_table;
byte *gif_suffix_table = (byte *)gif_hash;
short gif_old_code;
short gif_start_code_size;
byte gif_cur_byte;
int gif_first_free_code;
short gif_free_code;
short gif_first_pixel;
byte gif_block[256];
int gif_hash[5003];
file_services *gif_file;
short gif_hash_shift;
ushort gif_prefix_code;
short gif_block_pos;
int gif_clear_code;
byte gif_stack[5004];
int gif_hash_key;
int gif_end_code;
byte *gif_stack_ptr;
short gif_code_size;
short gif_first_byte;
int gif_cleared;
short gif_bit_pos;
short gif_code_table[5003];
short gif_block_size;
short gif_max_code;
int gif_write_errors;
