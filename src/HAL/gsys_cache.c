#include "rs3d_decls.h"

/* gsys_cache: the cache in which GSYS's data thread keeps the resources that are loaded whole: a first-fit
   allocator over one block of memory. The memory is a list of blocks in address order, each a 16-byte header
   (gsys_cache_block) right before its data: a block's size counts its header, a free block has no owner, and
   an end block of size 0 closes the list. A block's owner is the address of the pointer variable that holds
   its data, which freeing the block clears. */

/* Sets up the resource cache in a block of memory (no cache when mem is 0); returns whether there is one. */
bool __cdecl gsys_SetupCache(void *mem, uint size)
{
    if (mem != NULL) {
        /* the memory's last 16 bytes are left for the end block's header */
        _gsys_SetupCache(mem, size - sizeof(gsys_cache_block));
        return true;
    }
    gsys_cache_first = NULL;
    return false;
}

/* Makes the cache one free block followed by an end block. */
void __cdecl _gsys_SetupCache(gsys_cache_block *first, uint size)
{
    gsys_cache_size = size;
    gsys_cache_first = first;
    gsys_cache_end = (gsys_cache_block *)((char *)first + size);
    gsys_cache_free_bytes = size - 0x20;
    first->next = gsys_cache_end;
    gsys_cache_first->prev = NULL;
    gsys_cache_first->size = gsys_cache_size;
    gsys_cache_first->owner = NULL;
    gsys_cache_end->next = NULL;
    gsys_cache_end->prev = gsys_cache_first;
    gsys_cache_end->size = 0;
    gsys_cache_end->owner = NULL;
}

/* Allocates size bytes from the resource cache for the pointer variable at owner (cleared again when the block is
   freed); 0 when the cache is missing or full. */
void * __cdecl gsys_AllocCacheBlock(uint size, void **owner)
{
    if (gsys_cache_first != NULL)
        return _gsys_AllocCacheBlock(size, owner);
    return NULL;
}

/* First-fit allocation from the cache block list: size is rounded up to 16 bytes, and the header added. The data is
   aligned as the cache's memory is. NULL when no free block is large enough. */
void * __cdecl _gsys_AllocCacheBlock(uint size, void **owner)
{
    gsys_cache_block *block;
    gsys_cache_block *rest;
    uint need;

    /* the data rounded up to 16 bytes, and the header */
    need = ((size + 0xf) & 0xfffffff0) + sizeof(gsys_cache_block);
    for (block = gsys_cache_first; block->next != NULL; block = block->next) {
        if (block->size >= need && block->owner == NULL) {
            /* the block keeps need bytes, and the rest of it becomes a free block after them */
            /* note: an exact fit (block->size == need) puts rest on the next block's own header, which these
               stores overwrite: its size and owner become 0 and its next becomes itself */
            rest = (gsys_cache_block *)((char *)block + need);
            rest->size = block->size - need;
            rest->prev = block;
            rest->owner = NULL;
            rest->next = block->next;
            /* note: the next block's prev becomes block, where the split has made rest its previous block */
            block->next->prev = block;
            block->size = need;
            block->owner = owner;
            block->next = rest;
            gsys_cache_free_bytes -= need;
            return block + 1;
        }
    }
    return NULL;
}

/* Frees a resource-cache block (ignores 0). */
void __cdecl gsys_FreeCacheBlock(void *ptr)
{
    if (ptr != NULL)
        _gsys_FreeCacheBlock(ptr);
}

/* Marks the block free, clears its owner's pointer and merges it with free neighbours. */
void __cdecl _gsys_FreeCacheBlock(void *ptr)
{
    gsys_cache_block *block;
    gsys_cache_block *next;

    if (ptr != NULL) {
        block = (gsys_cache_block *)ptr - 1; /* the header right before the data */
        gsys_cache_free_bytes += block->size;
        *block->owner = NULL;
        next = block->next;
        block->owner = NULL;
        if (next->owner == NULL) {
            /* the next block is free, or it is the end block (size 0), which stays in the list */
            block->size += next->size;
            if (next->next != NULL)
                block->next = next->next; /* note: the block after next keeps next as its prev */
            else
                next->prev = block;
        }
        if (block->prev != NULL && block->prev->owner == NULL) {
            /* the previous block is free: it takes this one in */
            block->prev->size += block->size;
            block->prev->next = block->next; /* note: the block after this one keeps it as its prev */
        }
    }
}
