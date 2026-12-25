/* gsys_mem.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

CRITICAL_SECTION gsys_mem_lock;
uint gsys_mem_unused;
uint gsys_mem_available;
gsys_mem_table *gsys_mem_persistent;
uint gsys_mem_pool_size;
gsys_mem_table *gsys_mem_temporary;
bool gsys_mem_initialized;
bool gsys_mem_fill_freed;
