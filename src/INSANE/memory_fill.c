#include "rs3d_decls.h"

/* memory_fill: INSANE's memset, a call of memory_fill_bytes with the same arguments. */

/* Fills size bytes at dst with value (memset argument order) with the fill routine memory_fill_bytes. */
void __cdecl memory_fill(void *dst, byte value, int size)
{
    memory_fill_bytes(dst, value, size);
}
