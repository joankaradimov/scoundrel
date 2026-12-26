/* stream_player.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

uint stream_next_handle;
stream_slot stream_slots[8];
HANDLE stream_lock;
bool stream_owns_package;
bool stream_ready;
int stream_lock_depth;
uint *stream_package_entries;
byte *stream_package_base;
uint stream_package_entry_count;
