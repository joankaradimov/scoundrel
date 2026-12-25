/* gsys_file.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

int gsys_file_error;
CRITICAL_SECTION gsys_file_lock;
CHAR gsys_file_base_dir[260];
gsys_file gsys_files[8];
bool gsys_files_initialized;
