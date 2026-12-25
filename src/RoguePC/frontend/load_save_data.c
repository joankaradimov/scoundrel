/* load_save.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int load_save_unread_int = -1;
char *default_highscore_names[10] = {
    "BREETOI TUASTO", "AMVI SALIOV", "TMAESE ENGLAK", "FLOR SAAAR", "HELGOR SMILT", "MICOS DIELON",
    "MARTIAM SSUMPSI", "KOVAN GRINNDX", "MURKO HU HUTT-SAN", "LUKE SKYWALKER"
};
save_data saved_data;
saved_game current_saved_game;
char upgrade_text[64];
uchar load_save_unread_byte;
