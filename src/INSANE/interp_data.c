/* interp.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char clami_operator_right_assoc[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
char clami_operator_precedence[64] = {
    0, 14, 14, 14, 14, '\r', '\r', '\r', 12, 12, 11, 11, '\n', '\n', '\n', '\n', '\t', '\t', 8, 7, 6, 5, 4, 3, 3, 2,
    15, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2
};
byte clami_type_size[16] = {1, 1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 1, 1};
clami_keyword clami_keywords[28] = {
    {.name = "for", .length = 3},
    {.name = "if", .length = 2},
    {.name = "while", .length = 5},
    {.name = "break", .length = 5},
    {.name = "continue", .length = 8},
    {.name = "do", .length = 2},
    {.name = "else", .length = 4},
    {.name = "goto", .length = 4},
    {.name = "return", .length = 6},
    {.name = "static", .length = 6},
    {.name = "public", .length = 6},
    {.name = "unsigned", .length = 8},
    {.name = "signed", .length = 6},
    {.name = "char", .length = 4},
    {.name = "uchar", .length = 5},
    {.name = "short", .length = 5},
    {.name = "ushort", .length = 6},
    {.name = "long", .length = 4},
    {.name = "ulong", .length = 5},
    {.name = "int", .length = 3},
    {.name = "uint", .length = 4},
    {.name = "#define", .length = 7},
    {.name = "string", .length = 6},
    {.name = "pchar", .length = 5},
    {.name = "pshort", .length = 6},
    {.name = "plong", .length = 5},
    {.name = "pint", .length = 4},
    {.name = "#proc", .length = 5}
};
int clami_symbol_mark;
clami_native *clami_natives;
clami_constant *clami_constants;
char *clami_output;
int *clami_output_len;
int clami_output_max;
int clami_popped_state;
clami_symtable_services *clami_symtab;
int clami_compiling;
int clami_num_natives;
int clami_num_constants;
int clami_last_error;
