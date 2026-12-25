/* Wob_edit.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

char *gui_edit_menu[5] = {"Cut     (CTRL-X)", "Copy    (CTRL-C)", "Paste   (CTRL-V)", "", "Goto... (CTRL-G)"};
int gui_edit_menu_keys[5] = {8312, 8291, 8310, 0, 8295};
char gui_edit_newline_measure[2] = "\n";
char gui_edit_newline_append[2] = "\n";
int gui_edit_last_key;
int gui_edit_prev_key;
int gui_edit_key_count;
