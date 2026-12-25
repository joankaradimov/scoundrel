/* gsys_thread.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

ushort gsys_msg_serial;
int gsys_last_thread_id;
gsys_thread *gsys_threads;
CRITICAL_SECTION gsys_thread_lock[1];
bool gsys_threads_initialized;
