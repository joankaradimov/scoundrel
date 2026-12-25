#include "rs3d_decls.h"

/* memory_copy: INSANE's memcpy, a call of memory_copy_bytes with the same arguments. */

/* Copies size bytes from src to dst (memcpy argument order) with the copy routine memory_copy_bytes. */
void __cdecl memory_copy(void *dst, void *src, int size)
{
    memory_copy_bytes(dst, src, size);
}
