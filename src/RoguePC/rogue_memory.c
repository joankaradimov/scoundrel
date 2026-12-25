#include "rs3d_decls.h"

/* rogue_memory: the front end's memory allocator, the MEMORY services that main and fett_main choose with
   use_rogue_memory in place of INSANE's own. Each block has its size stored in front of it, so that
   rogue_memory_usage always holds what is allocated. rogue_memory_LogUsage writes that figure and gsys's
   free memory to the log, which the program does at many points as the front end starts and ends.
   bitmap_convert_pixels copies rows with rogue_memory_Copy. */

/* Stores the LecShare service table and config string and registers the module's interfaces. */
int __cdecl rogue_memory_Register(LecShare_ServiceTable *lecshare, char *config)
{
    rogue_memory_lecshare = lecshare;
    rogue_memory_module_config = config;
    rogue_memory_lecshare->Register("LECMODULE=rogue_memory", &rogue_memory_lecmodule_interface);
    rogue_memory_lecshare->Register("MEMORY=rogue", &rogue_memory_interface);
    rogue_memory_lecshare->Register("MEMORY=rogue_debug", &rogue_memory_debug_interface);
    rogue_memory_usage = 0;
    return 0;
}

/* Unregisters the module's three interfaces, in the reverse order of rogue_memory_Register. */
void __cdecl rogue_memory_Unregister(void)
{
    rogue_memory_lecshare->Unregister("MEMORY=rogue_debug");
    rogue_memory_lecshare->Unregister("MEMORY=rogue");
    rogue_memory_lecshare->Unregister("LECMODULE=rogue_memory");
}

/* Allocates a block with its size stored in front, and counts both in rogue_memory_usage. */
void * __cdecl rogue_memory_Alloc(int size)
{
    int *block;

    block = malloc(size + 4);
    if (block == NULL) {
        return NULL;
    }
    *block = size;
    rogue_memory_usage += size + 4;
    return block + 1;
}

/* Takes a block of rogue_memory_Alloc out of rogue_memory_usage and frees it. */
void __cdecl rogue_memory_Free(void *ptr)
{
    int *block = ptr;

    block--;
    rogue_memory_usage -= *block + 4;
    free(block);
}

/* Moves a block to a new one of another size: copies the smaller of the two sizes and frees the
   old block. */
void * __cdecl rogue_memory_Realloc(void *ptr, int size)
{
    int *old_block = ptr;
    int usage_without_old;
    int copy_size;
    int *new_block;

    if (old_block != NULL) {
        old_block--;
        usage_without_old = rogue_memory_usage - (*old_block + 4);
    }
    /* note: a NULL ptr is not handled: its size is read through NULL here, and usage_without_old is not set */
    copy_size = size < *old_block ? size : *old_block;
    new_block = malloc(size + 4);
    if (new_block == NULL) {
        return NULL;
    }
    *new_block = size;
    new_block++;
    memcpy(new_block, ptr, copy_size);
    free(old_block);
    rogue_memory_usage = usage_without_old + size + 4;
    return new_block;
}

/* Logs a numbered memory checkpoint labelled where: free GSYS memory, then this module's usage. */
void __cdecl rogue_memory_LogUsage(char *where)
{
    uint free_gsys_memory;

    rogue_memory_log_count++;
    free_gsys_memory = gsys_GetFreeMemory();
    log_printf("  %d. *** (%s) Free GSYS Memory = %d\n", rogue_memory_log_count, where,
               free_gsys_memory);
    log_printf("  %d. *** (%s) Total INSANE(%s) Usage = %d\n", rogue_memory_log_count, where,
               "ANSI", rogue_memory_usage);
}

/* Copies size bytes: a byte, a word and a dword as needed until dst is 8-byte aligned, then 8 bytes
   at a time as doubles, then the rest. */
void __cdecl rogue_memory_Copy(void *dst, void *src, int size)
{
    uchar *to = dst;
    uchar *from = src;
    uchar *end;

    if (size <= 0) {
        return;
    }
    if ((uint)to & 1) {
        *to = *from;
        size -= 1;
        from += 1;
        to += 1;
    }
    if (size >= 2) {
        if ((uint)to & 3) {
            *(ushort *)to = *(ushort *)from;
            from += 2;
            to += 2;
            size -= 2;
        }
        if (size >= 4) {
            if ((uint)to & 7) {
                *(uint *)to = *(uint *)from;
                to += 4;
                from += 4;
                size -= 4;
            }
            if (size >= 8) {
                end = (uchar *)((uint)(to + size) & ~7u);
                size &= 7;
                while (to != end) {
                    *(double *)to = *(double *)from;
                    from += 8;
                    to += 8;
                }
            }
            if (size >= 4) {
                *(uint *)to = *(uint *)from;
                to += 4;
                from += 4;
                size -= 4;
            }
        }
        if (size >= 2) {
            *(ushort *)to = *(ushort *)from;
            from += 2;
            to += 2;
            size -= 2;
        }
    }
    if (size >= 1) {
        *to = *from;
    }
}
