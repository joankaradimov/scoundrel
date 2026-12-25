#include "rs3d_decls.h"

/* obj@0x584550: GSYS's memory copy, which the game and the HAL call for whole blocks of data. */

/* Copies size bytes from src to dst, dwords first, then the remaining bytes. */
void __fastcall gsys_memcpy(void *dst, void *src, uint size)
{
    /* The compiler expanded the call in place: REP MOVSD over size / 4 dwords, then REP MOVSB over the size % 4 bytes
       left. */
    memcpy(dst, src, size);
}
