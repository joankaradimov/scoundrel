#include "rs3d_decls.h"

/* memory: INSANE's memory module, with two MEMORY services for LecShare: "MEMORY=insane", the C runtime's
   malloc, free and realloc, and "MEMORY=insane_debug", which prints each request with its caller's file and
   line and keeps a memory_request for each block address, freed blocks' too, to report blocks freed twice,
   overwritten or never freed. A debug block is its size (a uint), the caller's bytes, and a guard word that
   holds the block's own address; usage counts the size plus 4, without the guard. The game starts LecShare
   with MEMORY=rogue, the service of rogue_memory, so nothing in it gets its memory from here. */

/* Registers the module and both MEMORY interfaces with LecShare, zeroes usage and empties requests; returns 0. */
int __cdecl memory_register(LecShare_ServiceTable *lecshare, char *config)
{
    memory_lecshare = lecshare;
    memory_module_config = config;
    memory_lecshare->Register("LECMODULE=insane_memory", &memory_lecmodule_interface);
    memory_lecshare->Register("MEMORY=insane", &memory_interface);
    memory_lecshare->Register("MEMORY=insane_debug", &memory_debug_interface);
    usage = 0;
    list_init(&requests);
    return 0;
}

/* Unregisters both MEMORY interfaces and the module; prints, unlinks and frees every request on
   the list, a freed block's too, newest first. */
void __cdecl memory_unregister(void)
{
    memory_request *entry;

    memory_lecshare->Unregister("MEMORY=insane_debug");
    memory_lecshare->Unregister("MEMORY=insane");
    memory_lecshare->Unregister("LECMODULE=insane_memory");
    if (requests.tail.prev != &requests.head) {
        printf("\nMaximum Usage = %ld\n", maximum_usage);
        printf("\nRequest Summary\n\n");
        while (requests.tail.prev != &requests.head) {
            entry = requests.tail.prev;
            printf("%-16s,\tline %4d:\t%8ld bytes, [%08lx]\tstatus = %s\n", entry->file, entry->line, entry->bytes,
                   (uint)entry->chunk,
                   entry->alloc_count > 0 ? "Unfreed" : (entry->alloc_count == 0 ? "Freed" : "Freed Twice"));
            list_remove(entry);
            free(entry);
        }
    }
}

/* MEMORY=insane_debug alloc: mallocs bytes + 8, logs it as "Alloc"; the address after its size dword, or NULL. */
void * __cdecl memory_debug_alloc(uint bytes, char *file, int line)
{
    uint *chunk;

    chunk = malloc(bytes + 8);
    if (chunk == NULL)
        return NULL;
    memory_debug_log_alloc(chunk, bytes, file, line, "Alloc");
    *chunk = bytes;
    usage += bytes + 4;
    return chunk + 1;
}

/* Writes a block's guard, tracks maximum_usage, prints the block and counts it on its request (made if none); 0. */
int __cdecl memory_debug_log_alloc(void *chunk, uint bytes, char *file, int line, char *what)
{
    memory_request *entry;
    memory_request *request;

    *(void **)((char *)chunk + bytes + 4) = chunk;
    /* note: the callers raise usage for a new block only after this call, so maximum_usage and the usage printed here
       leave it out */
    if (usage > maximum_usage)
        maximum_usage = usage;
    printf("%-16s,\tline %4d:\t%s %8ld [%08lx] (usage = %ld)\n", file, line, what, bytes, (uint)chunk,
           usage);
    for (entry = requests.tail.prev; &entry->link != &requests.head; entry = entry->link.prev) {
        if (chunk == entry->chunk) {
            entry->alloc_count++;
            return 0;
        }
    }
    request = malloc(sizeof(memory_request));
    if (request != NULL) {
        request->chunk = chunk;
        request->bytes = bytes;
        request->line = line;
        request->file = file;
        request->alloc_count = 1;
        list_insert(request, &requests.tail, 0);
    }
    return 0;
}

/* MEMORY=insane_debug free: takes the block off usage, checks it as "Free" and frees it when the check returns 0. */
void __cdecl memory_debug_free(void *ptr, char *file, int line)
{
    uint *chunk;

    /* note: a NULL ptr is not tested: the size is read from address -4 */
    chunk = ptr;
    chunk--;
    /* note: usage loses the block before the check, so a block the check refuses (freed twice, or no request's) is
       taken off usage all the same */
    usage -= *chunk + 4;
    if (memory_debug_check_free(chunk, *chunk, file, line, "Free") == 0)
        free(chunk);
}

/* Uncounts a block on its request and prints it; 0, -1 when freed once too often, -2 when no request has it. */
int __cdecl memory_debug_check_free(void *chunk, uint bytes, char *file, int line, char *action)
{
    memory_request *entry;
    int overwritten;

    overwritten = *(void **)((char *)chunk + bytes + 4) != chunk;
    for (entry = requests.tail.prev; &entry->link != &requests.head; entry = entry->link.prev) {
        if (chunk == entry->chunk) {
            entry->alloc_count--;
            if (entry->alloc_count < 0) {
                printf("%-16s,\tline %4d:\t%s  %8ld [%08lx] (usage = %ld)  %s FREE TWICE!!\n", file, line, action,
                       bytes, (uint)chunk, usage, overwritten ? "OVERWRITTEN!!" : "");
                return -1;
            }
            printf("%-16s,\tline %4d:\t%s  %8ld [%08lx] (usage = %ld)  %s \n", file, line, action, bytes,
                   (uint)chunk, usage, overwritten ? "OVERWRITTEN!!" : "");
            return 0;
        }
    }
    printf("%-16s,\tline %4d:\t%s  %8ld [%08lx] (usage = %ld)  FREEING INVALID CHUNK!\n", file, line, action, bytes,
           (uint)chunk, usage);
    return -2;
}

/* MEMORY=insane_debug realloc: checks the block as "Re-Free", reallocs and logs it; the new address, or NULL. */
void * __cdecl memory_debug_realloc(void *ptr, uint bytes, char *file, int line)
{
    uint *chunk;
    int rest_usage;
    uint *new_chunk;

    chunk = ptr;
    if (chunk != NULL) {
        chunk--;
        rest_usage = usage - (*chunk + 4);
    }
    /* note: a NULL ptr is tested and then read all the same: *chunk below reads address 0, and rest_usage is never
       set on that path */
    if (memory_debug_check_free(chunk, *chunk, file, line, "Re-Free") != 0)
        return NULL;
    new_chunk = realloc(chunk, bytes + 8);
    if (new_chunk == NULL) {
        memory_debug_log_alloc(chunk, *chunk, file, line, "Re-UnAlloc");
        return NULL;
    }
    memory_debug_log_alloc(new_chunk, bytes, file, line, "Re-Alloc");
    *new_chunk = bytes;
    usage = rest_usage + (bytes + 4);
    return new_chunk + 1;
}
