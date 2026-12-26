/* runtime.c: what the game got from its C runtime of 1998 and would not get from today's. These functions come before those of
   the runtime with the same names. */
#include "rs3d_decls.h"

/* ---- numbers with a fraction to whole ones. The compiler calls these two for every (int) of a float. Today's _ftol2_sse gives
   0x80000000 for everything that does not fit into 32 bits; the original has only _ftol, which gives the lower half of the
   64-bit result. Today's runtime still has that one too. */

int __cdecl _ftol(void);

__declspec(naked) void __cdecl _ftol2(void)
{
    __asm jmp _ftol
}

__declspec(naked) void __cdecl _ftol2_sse(void)
{
    __asm jmp _ftol
}

/* ---- memory. The original was made with the debug version of the runtime, which fills new memory with 0xcd and leaves four
   bytes free after every block. So code that reads memory before it writes it always got the same value, and code that
   writes a few bytes too far did no harm. */

#define ROOM 4        /* bytes after a block */
#define NEW 0xcd      /* what new memory holds */
#define BEHIND 0xfd   /* what the bytes after it hold */

void *__cdecl _malloc_base(size_t size);
void *__cdecl _realloc_base(void *block, size_t size);
size_t __cdecl _msize(void *block);

void *__cdecl malloc(size_t size)
{
    void *block = size + ROOM > size ? _malloc_base(size + ROOM) : NULL;

    if (block != NULL) {
        memset(block, NEW, size);
        memset((char *)block + size, BEHIND, ROOM);
    }
    return block;
}

void *__cdecl realloc(void *block, size_t size)
{
    size_t old_size;

    if (block == NULL)
        return malloc(size);
    if (size == 0) {
        free(block);
        return NULL;
    }
    old_size = _msize(block) - ROOM;
    block = size + ROOM > size ? _realloc_base(block, size + ROOM) : NULL;
    if (block != NULL) {
        if (size > old_size)
            memset((char *)block + old_size, NEW, size - old_size);
        memset((char *)block + size, BEHIND, ROOM);
    }
    return block;
}
