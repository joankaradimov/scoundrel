#include "rs3d_decls.h"

/* MusyX's memory layer: the sound library's own names for allocating and freeing memory, which pass
   the call on to the C runtime's malloc and free. It keeps no state. sndQuit and
   sndShutdown would free the reverb's delay line through it, but nothing in the program makes one. */

/* Allocates size bytes and returns them, not cleared, or NULL when there is no memory. Nothing in
   the program calls it. */
void * __fastcall salMalloc(uint size)
{
    return malloc(size);
}

/* Frees memory of the C runtime's heap. */
void __fastcall salFree(void *ptr)
{
    free(ptr);
}
