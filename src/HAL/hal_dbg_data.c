/* hal_dbg.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *hal_dbg_fontchars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+-=()!\"$%&/:.,#\\_;<>";
hal_dbg_char hal_dbg_chars[2048];
short hal_dbg_charcount;
ushort hal_dbg_fontmat;
byte hal_dbg_fontready;
ushort hal_dbg_cursorx;
ushort hal_dbg_cursory;
ushort hal_dbg_fontwidth;
ushort hal_dbg_fontheight;
