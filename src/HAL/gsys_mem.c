#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* gsys_mem: GSYS's memory manager, over GlobalAlloc: it keeps the program's blocks within the size WinMain
   sets, frees them by group and notices writes past their ends. A block is a 16-byte header
   (gsys_mem_header, with two guard words), the data rounded up to 16 bytes and an 8-byte tail guard, all
   guards 0xCD bytes; gsys_free reports a damaged one and keeps the block. Each block has a descriptor in a
   table of 256 (gsys_mem_table), on one of two lists: gsys_mem_persistent, or gsys_mem_temporary, whose
   blocks all go when boot_ResetHALAndSound starts the display anew. gsys_malloc's flags, which the program
   names nowhere: 1 = fixed memory, 2 = moveable memory (locked while allocated), 0x10 = fill the data with
   0xFF, 0x20 or 0x80 = the persistent list. */

#ifndef TRUE
#define TRUE 1                      /* the bool results */
#endif
#ifndef FALSE
#define FALSE 0                     
#endif

/* gsys_malloc's flag for fixed memory */
#ifndef GSYS_MEM_FIXED
#define GSYS_MEM_FIXED 0x1
#endif

/* GlobalAlloc's flags, as the platform documents them */
#ifndef GMEM_FIXED
#define GMEM_FIXED 0x0000
#endif
#ifndef GMEM_MOVEABLE
#define GMEM_MOVEABLE 0x0002        /* for a block that is not fixed */
#endif
#ifndef GMEM_NOCOMPACT
#define GMEM_NOCOMPACT 0x0010
#endif
#ifndef GMEM_NODISCARD
#define GMEM_NODISCARD 0x0020       /* with GMEM_NOCOMPACT, for a fixed block */
#endif
#ifndef GMEM_ZEROINIT
#define GMEM_ZEROINIT 0x0040        /* with both, for a descriptor table */
#endif

/* The compilers' intrinsic for the return address of the function that calls it, declared as <intrin.h> declares
   it, since the rewrite includes no system header. It is no function of the program: MSVC and clang compile it to a
   load from the frame. */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)

/* Sets the pool size counters, empties both block lists and initialises the memory lock. */
bool __stdcall gsys_SetupMemoryManager(uint pool_size)
{
    gsys_mem_unused = pool_size;
    gsys_mem_available = pool_size;
    gsys_mem_pool_size = pool_size;     /* note: set here and read by no function of the program */
    gsys_mem_temporary = NULL;
    gsys_mem_persistent = NULL;
    InitializeCriticalSection(&gsys_mem_lock);
    gsys_mem_initialized = TRUE;
    return TRUE;
}

/* Frees every block of both lists and deletes the memory lock. */
bool __cdecl gsys_ExitMemoryManager(void)
{
    EnterCriticalSection(&gsys_mem_lock);
    _gsys_FreeMemList(&gsys_mem_temporary);
    _gsys_FreeMemList(&gsys_mem_persistent);
    gsys_mem_initialized = FALSE;
    LeaveCriticalSection(&gsys_mem_lock);
    DeleteCriticalSection(&gsys_mem_lock);
    return TRUE;
}

/* Frees every block of a table list and the tables, adding the sizes back to the counters. */
void __cdecl _gsys_FreeMemList(gsys_mem_table **list)
{
    gsys_mem_table *table;
    gsys_mem_table *next;
    gsys_mem_desc *desc;
    int i;

    table = *list;
    while (table != NULL) {
        for (i = 0; i < 256; i++) {
            desc = &table->desc[i];
            if (desc->size != 0) {              /* a descriptor in use: a free one has the size 0 */
                gsys_mem_available += desc->size;
                gsys_mem_unused += desc->size;
                if ((desc->flags & GSYS_MEM_FIXED) == 0)    /* not fixed: moveable memory, locked since its allocation */
                    GlobalUnlock(desc->hmem);
                GlobalFree(desc->hmem);
            }
        }
        next = table->next;
        GlobalFree(table);
        table = next;
    }
    *list = NULL;
}

/* Frees every block allocated without the persistent flags (0xa0). */
bool __cdecl gsys_FreeTemporaryMemory(void)
{
    EnterCriticalSection(&gsys_mem_lock);
    _gsys_FreeMemList(&gsys_mem_temporary);
    LeaveCriticalSection(&gsys_mem_lock);
    return TRUE;
}

/* Allocates a block from GlobalAlloc with a guarded header; flags 0xa0 = persistent list, 0x10 = fill with 0xFF,
   bit 0 = fixed memory. Records the caller's return address. Returns NULL for a size of 0, for one above
   gsys_mem_available and where no memory is left. */
/* note: the original reads its return address from its own stack frame, and is the one function of the module with a frame pointer: most likely an __asm block, written here as the compilers' intrinsic */
void * __stdcall gsys_malloc(uint size, ushort flags)
{
    void *caller;
    gsys_mem_table **list;
    void *block;

    caller = _ReturnAddress();
    if (size == 0)
        return NULL;
    if (gsys_mem_available < size)
        return NULL;
    /* note: the test of the size against gsys_mem_available is made before the lock is taken */
    EnterCriticalSection(&gsys_mem_lock);
    if ((flags & 3) == 0)               /* neither fixed nor moveable: fixed */
        flags |= GSYS_MEM_FIXED;
    list = &gsys_mem_persistent;
    if ((flags & 0xa0) == 0)
        list = &gsys_mem_temporary;
    block = _gsys_AllocMem(list, size, flags, caller);
    if (flags & 0x10) {
        /* note: block is not tested: when _gsys_AllocMem fails, this writes size bytes of 0xFF from address 0 */
        memset(block, 0xFF, size);
    }
    LeaveCriticalSection(&gsys_mem_lock);
    return block;
}

/* Takes a free descriptor (adding a table if needed), GlobalAllocs the size rounded up to 16 plus the header and
   the tail guard, and fills the header's guard words and every byte after the data with 0xCD. */
void * __cdecl _gsys_AllocMem(gsys_mem_table **list, uint size, ushort flags, void *caller)
{
    gsys_mem_table *table;
    gsys_mem_desc *desc;
    gsys_mem_header *header;
    HGLOBAL hmem;
    SIZE_T alloc_size;

    /* the data rounded up to 16, the header (16 bytes) and the tail guard (8 bytes) */
    alloc_size = ((size + 15) & ~15u) + 0x18;

    /* the first table of the list with a free descriptor, else a new table at the head of the list */
    table = *list;
    while (table != NULL && table->nfree == 0)
        table = table->next;
    if (table == NULL) {
        table = _gsys_NewMemTable();
        if (table == NULL)
            return NULL;
        table->next = *list;
        if (*list != NULL)
            (*list)->prev = table;
        *list = table;
    }

    if (flags & GSYS_MEM_FIXED) {
        hmem = GlobalAlloc(GMEM_FIXED | GMEM_NOCOMPACT | GMEM_NODISCARD, alloc_size);
        header = hmem;                  /* fixed memory: the handle is the address */
    } else {
        hmem = GlobalAlloc(GMEM_MOVEABLE, alloc_size);
        if (hmem != NULL)
            header = GlobalLock(hmem);
        /* note: header is left unset when GlobalAlloc fails; the test below then returns before it is read */
    }
    if (hmem == NULL)
        return NULL;

    /* the table's first free descriptor, taken off its free list */
    desc = &table->desc[table->free_head];
    if (desc->prev_free != 0xFFFF)
        table->desc[desc->prev_free].next_free = desc->next_free;
    if (desc->next_free != 0xFFFF)
        table->desc[desc->next_free].prev_free = desc->prev_free;
    table->free_head = desc->next_free;
    desc->prev_free = 0xFFFF;
    desc->next_free = 0xFFFF;
    table->nfree--;

    desc->caller = caller;
    desc->hmem = hmem;
    desc->flags = flags;
    desc->size = size;
    desc->block = header;
    header->desc = desc;
    header->table = table;
    header->guard[0] = 0xCDCDCDCD;
    header->guard[1] = 0xCDCDCDCD;

    /* the bytes from the end of the data to the end of the block: the padding up to 16 and the tail guard */
    memset((uchar *)(header + 1) + size, 0xCD, alloc_size - size - sizeof(gsys_mem_header));

    gsys_mem_unused -= size;
    gsys_mem_available -= size;
    return header + 1;
}

/* GlobalAllocs a zeroed descriptor table and links its 256 descriptors into a free list. */
gsys_mem_table * __cdecl _gsys_NewMemTable(void)
{
    gsys_mem_table *table;
    int i;

    table = GlobalAlloc(GMEM_FIXED | GMEM_NOCOMPACT | GMEM_NODISCARD | GMEM_ZEROINIT, sizeof(gsys_mem_table));
    if (table != NULL) {
        /* free_head stays 0 from the zeroed memory: the list starts at the first descriptor */
        for (i = 0; i < 256; i++) {
            table->desc[i].prev_free = (ushort)(i - 1);
            table->desc[i].next_free = (ushort)(i + 1);
            table->desc[i].index = (ushort)i;
        }
        table->nfree = 256;
        table->desc[255].next_free = 0xFFFF;
        table->desc[0].prev_free = 0xFFFF;
    }
    return table;
}

/* Checks the block's guards and releases it; a block with a damaged guard is reported and stays allocated. */
void __stdcall gsys_free(void *ptr)
{
    gsys_mem_header *header;
    uint *epilogue;

    if (ptr != NULL) {
        header = (gsys_mem_header *)ptr - 1;    /* the header: the 16 bytes before the data */
        if (header->guard[0] == 0xCDCDCDCD && header->guard[1] == 0xCDCDCDCD) {
            /* the tail guard: right after the data, rounded up to 16 */
            epilogue = (uint *)((uchar *)ptr + ((header->desc->size + 15) & ~15u));
            if (epilogue[0] == 0xCDCDCDCD && epilogue[1] == 0xCDCDCDCD) {
                EnterCriticalSection(&gsys_mem_lock);
                _gsys_ReleaseMem(header);
                LeaveCriticalSection(&gsys_mem_lock);
            } else {
                gsys_ErrorPrintf("gsys_free(): Memory epilogue has been damaged at address 0x%08x!\n", ptr);
            }
        } else {
            gsys_ErrorPrintf("gsys_free(): Memory prologue has been damaged at address 0x%08x!\n", ptr);
        }
    }
}

/* Frees a block's memory, returns its descriptor to the table's free list and frees the table when it becomes
   empty. */
void __cdecl _gsys_ReleaseMem(gsys_mem_header *block)
{
    gsys_mem_desc *desc;
    gsys_mem_table *table;
    gsys_mem_table **list;
    ushort head;

    desc = block->desc;
    table = block->table;
    /* note: gsys_malloc puts a block on the persistent list for either flag of 0xa0, but this takes the list by 0x80
       alone: a block allocated with 0x20 and without 0x80 is unlinked below as if it were on the temporary list,
       and an emptied table at the head of the persistent list stays its head after it is freed */
    list = &gsys_mem_persistent;
    if ((desc->flags & 0x80) == 0)
        list = &gsys_mem_temporary;
    if (gsys_mem_fill_freed) {
        /* note: gsys_mem_fill_freed lies in .data's zero fill and no function of the program writes it, so this
           fill never runs */
        memset(desc->block + 1, 0xCD, (desc->size + 15) & ~15u);
    }
    /* note: the not is of the flags, not of the test: true only when the flags are 0, where _gsys_FreeMemList unlocks for (flags & 1) == 0. gsys_malloc gives every block flag 1 or 2, so this never unlocks, and a moveable block is freed while still locked. */
    if ((!desc->flags) & GSYS_MEM_FIXED)
        GlobalUnlock(desc->hmem);
    GlobalFree(desc->hmem);
    gsys_mem_available += desc->size;
    gsys_mem_unused += desc->size;

    /* the descriptor goes back to the head of the table's free list, by its index */
    head = table->free_head;
    if (head != 0xFFFF) {
        table->desc[head].prev_free = desc->index;
        table->desc[desc->index].next_free = head;
    }
    table->free_head = desc->index;
    table->desc[desc->index].size = 0;
    table->nfree++;
    if (table->nfree == 256) {          /* every descriptor free: the table goes */
        if (table->prev != NULL)
            table->prev->next = table->next;
        if (table->next != NULL)
            table->next->prev = table->prev;
        if (*list == table)
            *list = table->next;
        GlobalFree(table);
    }
}

/* Returns gsys_mem_available. */
uint __cdecl gsys_GetFreeMemory(void)
{
    return gsys_mem_available;
}

/* Returns gsys_mem_initialized, which gsys_SetupMemoryManager sets and gsys_ExitMemoryManager clears. Name
   inferred. */
bool __cdecl gsys_IsMemoryManagerSetup(void)
{
    return gsys_mem_initialized;
}
