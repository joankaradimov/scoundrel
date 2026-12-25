#include "rs3d_decls.h"

/* memory_copy_bytes: the copy loop behind memory_copy: the odd bytes of the size first, then the rest as
   words. */

/* Copies size bytes from src to dst: first the size modulo 4 odd bytes, then whole words. */
/* note: the original is an inline assembly block, REP MOVSB for the odd bytes and REP MOVSD for the words behind them,
   with every register saved and restored around it. */
void __cdecl memory_copy_bytes(void *dst, void *src, int size)
{
    uint odd = size & 3;

    memcpy(dst, src, odd);
    memcpy((byte *)dst + odd, (byte *)src + odd, (uint)size / 4 * 4);
}
