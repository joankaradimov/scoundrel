#include "rs3d_decls.h"

/* data.c: the loading of a whole resource of the game's data files into a buffer allocated for it, which is
   the caller's to free. It reads from game_resource_file and waits until the data is there. */

/* Allocates a buffer (gsys_malloc flags mem_flags) and reads the whole resource into it. The buffer is
   as long as gsys_GetResourceLength says, for a packed resource 0x40 bytes longer than the data unless
   its entry has flag 4 or 0x40. A resource that is not found has the length 0, for which gsys_malloc
   gives NULL: the first assert. */
void *__cdecl data_LoadResourceFlags(char *name, ushort mem_flags)
{
    uint size;
    void *resBuf;
    int handle;
    bool res;

    size = gsys_GetResourceLength(game_resource_file, name);
    resBuf = gsys_malloc(size, mem_flags);
    if (resBuf == NULL) {
        _assert("resBuf != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\data.c", 36);
    }

    handle = gsys_LoadResource(game_thread_id, NULL, game_resource_file, name, 0);
    res = gsys_GetData(game_thread_id, NULL, handle, 0, size, resBuf);
    if (res) {
        _assert("res == FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\data.c", 45);
    }
    gsys_UnloadResource(game_thread_id, handle);

    return resBuf;
}

/* Reads a whole resource into a buffer allocated without flags. */
void *__cdecl data_LoadResource(char *name)
{
    return data_LoadResourceFlags(name, 0);
}
