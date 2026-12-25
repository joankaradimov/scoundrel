#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* gsys_res: GSYS's resource manager, which reads the game's data out of one big file (DATA.DAT) by a map of
   its sections (DATA.HDR). A section such as "data" is registered first, which loads its directory;
   resources are then found by path, loaded for a handle and copied out with gsys_GetData. The resources
   themselves are read by a thread of its own, the data thread: a request goes to it as a message and becomes
   a job in a ring of eight, and the caller waits for the reply or gives a gsys_reply to be sent later. At
   most four sections and 16 handles are open at a time. A resource can be read whole into the cache of
   gsys_cache; else gsys_GetData reads from the file. Compressed resources are refused. */

/* Clears the resource tables, allocates the resource cache (none when cache_size is 0), takes over
   the loaded resource map and starts the data thread. unused is stored, and nothing reads it. */
bool __stdcall gsys_SetupResourceManager(uint cache_size, uint unused)
{
    int i;
    bool ok;

    InitializeCriticalSection(&gsys_res_lock);
    UINT_006df3fc = unused;
    for (i = 0; i < 4; i++) {
        gsys_res_files[i].used = 0;
    }
    for (i = 0; i < 16; i++) {
        gsys_res_handles[i].used = 0;
    }

    UINT_006df160 = cache_size;
    gsys_res_cache_size = cache_size;
    if (cache_size != 0) {
        gsys_res_cache = gsys_malloc(cache_size, 0x81);
        if (gsys_res_cache == NULL) {
            gsys_ErrorPrintf("gsys_SetupResourceManager(): Could not allocate resource cache memory!\n");
            return false;
        }
    }
    gsys_SetupCache(gsys_res_cache, gsys_res_cache_size);

    gsys_res_map = gsys_pc_resmap;
    gsys_res_map_count = gsys_pc_resmap_size / sizeof(gsys_resmap);

    gsys_res_thread = gsys_CreateThread(8, 0x2000, 32, gsys_DataThread);
    if (gsys_res_thread == 0) {
        gsys_ErrorPrintf("gsys_SetupResourceManager(): Cannot create data thread!\n");
        return false;
    }
    ok = gsys_StartThread(gsys_res_thread);
    Sleep(100);
    return ok;
}

/* The data thread: takes resource requests from its message queue and runs the job ring in order
   (load, unload, get data, the last in 4 KB steps where the resource is in the cache), replying to
   the requesting thread. */
DWORD __stdcall gsys_DataThread(LPVOID param)
{
    gsys_thread *thread = param;
    gsys_resmsg *msg;
    gsys_resjob *job;
    int handle;
    int i;
    bool error;
    bool done;
    bool busy;

    gsys_ErrorPrintf("Data retrieval thread running...\n");
    for (i = 0; i < 8; i++) {
        gsys_res_jobs[i].active = 0;
    }
    busy = false;
    gsys_res_job_next = 0;
    gsys_res_jobmsg_next = 0;
    gsys_res_jobmsgs_free = 8;
    gsys_res_jobs_free = 8;
    gsys_res_job_cur = 0;

    while (true) {
        while (!busy) {
            EvalMsg((gsys_resmsg *)gsys_WaitMsg(thread->id));
            busy = true;
        }
        msg = (gsys_resmsg *)gsys_GetMsg(thread->id);
        if (msg != NULL) {
            EvalMsg(msg);
            busy = true;
        }

        job = &gsys_res_jobs[gsys_res_job_cur];
        if (job->active == 1) {
            /* note: a job of any other type leaves done as it was */
            switch (job->type) {
            case 0:
                done = _gsys_LoadResource(&handle);
                if (done == true) {
                    job->msg->reply->result = handle;
                }
                break;
            case 1:
                done = _gsys_UnloadResource();
                break;
            case 2:
                done = _gsys_GetData(&error);
                if (done == true) {
                    /* note: src is always NULL here: a finished copy clears it, a file read never sets it */
                    gsys_free(job->src);
                    job->msg->reply->result = error;
                }
                break;
            }
            if (done == true) {
                gsys_SendMsg(gsys_res_thread, job->msg->thread_id, &job->msg->reply->hdr, 1);
                gsys_res_jobs[gsys_res_job_cur].active = 0;
                gsys_res_job_cur = (gsys_res_job_cur + 1) % 8;
                gsys_res_jobmsgs_free++;
                gsys_res_jobs_free++;
            }
            if (gsys_res_jobs[gsys_res_job_cur].active == 0) {
                busy = false;
            }
        }
        gsys_YieldThread(gsys_res_thread);
    }
}

/* Data-thread side of a load request: takes a free resource handle and, when the request or the
   entry asks for it, reads the resource into the cache; stores the handle or -1. */
bool __cdecl _gsys_LoadResource(int *handle)
{
    gsys_reshandle *res;
    gsys_resmsg *msg;
    uint length;
    uint packed_length;
    void *data;
    int slot;

    for (slot = 0; slot < 16; slot++) {
        if (gsys_res_handles[slot].used == 0) {
            break;
        }
    }
    /* note: with every handle in use this reads the one past the table's end */
    res = &gsys_res_handles[slot];
    if (res->used != 0) {
        gsys_ErrorPrintf("gsys_LoadResource(): Out of resource handles!\n");
        *handle = -1;
        return true;
    }

    res->used = 1;
    msg = gsys_res_jobs[gsys_res_job_cur].msg;
    res->entry = msg->args.load.entry;
    res->flags = msg->args.load.flags;
    res->field2_0x8 = 0;
    res->file = msg->args.load.file;
    res->cache = NULL;
    *handle = slot;

    if ((res->flags & 1) != 0 || (res->entry->flags & 0x40) != 0) {
        if ((res->entry->flags & 4) != 0) {
            length = res->entry->packed_length;
        } else {
            length = res->entry->length;
        }

        /* note: a failure below leaves the handle in use */
        if ((res->entry->flags & 4) == 0 && res->entry->packed_length != 0xffffffff) {
            packed_length = res->entry->packed_length;
            res->cache = gsys_AllocCacheBlock(length + 0x40, &res->cache);
            if (res->cache == NULL) {
                gsys_ErrorPrintf("RESMGR.LoadResource(): Cache exhausted!\n");
                *handle = -1;
                return true;
            }
            /* the packed data goes to the end of the block, 8-byte aligned */
            data = (void *)(((uint)res->cache + (length - packed_length) + 0x40) & ~7u);
            if (!gsys_fseek(gsys_res_datafile, gsys_res_files[res->file].base + res->entry->offset, 0)) {
                gsys_ErrorPrintf("gsys_LoadResource(): Error seeking in resource!\n");
                *handle = -1;
                return true;
            }
            if (gsys_fread(data, 1, packed_length, gsys_res_datafile) != packed_length) {
                gsys_ErrorPrintf("gsys_LoadResource(): Error loading resource!\n");
                *handle = -1;
                return true;
            }
            gsys_ErrorPrintf("gsys_LoadResource(): Compressed resources are no longer supported!\n");
            *handle = -1;
            return true;
        }

        res->cache = gsys_AllocCacheBlock(length, &res->cache);
        if (res->cache == NULL) {
            gsys_ErrorPrintf("gsys_LoadResource(): Cache exhausted!\n");
            *handle = -1;
            return true;
        }
        if (!gsys_fseek(gsys_res_datafile, gsys_res_files[res->file].base + res->entry->offset, 0)) {
            gsys_ErrorPrintf("gsys_LoadResource(): Error seeking in resource!\n");
            *handle = -1;
            return true;
        }
        if (gsys_fread(res->cache, 1, length, gsys_res_datafile) != length) {
            gsys_ErrorPrintf("gsys_LoadResource(): Error loading resource!\n");
            *handle = -1;
            return true;
        }
    }
    return true;
}

/* Data-thread side of an unload request: frees the handle's cached data and releases the handle. */
bool __cdecl _gsys_UnloadResource(void)
{
    uint handle;

    handle = gsys_res_jobs[gsys_res_job_cur].msg->args.get.handle;
    if (handle >= 16) {
        gsys_ErrorPrintf("gsys_UnloadResource(): Illegal resource id %d!\n", handle);
        return true;
    }
    if (gsys_res_handles[handle].used == 0) {
        gsys_ErrorPrintf("gsys_UnloadResource(): Resource %d not used!\n", handle);
        return true;
    }
    if (gsys_res_handles[handle].cache != NULL) {
        gsys_FreeCacheBlock(gsys_res_handles[handle].cache);
        FUN_00587660();
    }
    gsys_res_handles[handle].used = 0;
    return true;
}

/* Data-thread side of a get-data request: reads from the data file, or copies from the cached copy
   in steps of at most 4 KB; returns true when finished, setting *error on failure. */
bool __cdecl _gsys_GetData(bool *error)
{
    gsys_resjob *job;
    gsys_resmsg *msg;
    gsys_reshandle *res;
    uchar *cache;

    job = &gsys_res_jobs[gsys_res_job_cur];
    msg = job->msg;
    res = &gsys_res_handles[msg->args.get.handle];
    *error = false;

    if (res->cache == NULL) {
        if (res->entry->packed_length != 0xffffffff && (res->entry->flags & 4) == 0) {
            gsys_ErrorPrintf("gsys_GetData(): Compressed resources are no longer supported!\n");
            *error = true;
            return true;
        }
        if (!gsys_fseek(gsys_res_datafile,
                        gsys_res_files[res->file].base + msg->args.get.offset + res->entry->offset, 0)) {
            gsys_ErrorPrintf("gsys_GetData(): Error seeking in resource!\n");
            *error = true;
            return true;
        }
        if (gsys_fread(msg->args.get.buf, 1, msg->args.get.length, gsys_res_datafile) != msg->args.get.length) {
            gsys_ErrorPrintf("gsys_GetData(): Error reading resource!\n");
            *error = true;
            return true;
        }
        return true;
    }

    if ((job->state & 0x200) == 0) {
        job->state |= 0x200;
        cache = res->cache;
        job->src = cache + job->msg->args.get.offset;
        job->dst = job->msg->args.get.buf;
        job->remaining = job->msg->args.get.length;
    }
    job->chunk = job->remaining < 0x1000 ? job->remaining : 0x1000;
    memcpy(job->dst, job->src, job->chunk);
    job->src += job->chunk;
    job->dst += job->chunk;
    job->remaining -= job->chunk;
    if (job->remaining != 0) {
        return false;
    }
    job->src = NULL;
    return true;
}

/* Turns a request message into a job in the data thread's job ring. */
bool __cdecl EvalMsg(gsys_resmsg *msg)
{
    int job;

    if (msg->hdr.id < 0x8000 || msg->hdr.id > 0x80ff) {
        gsys_ErrorPrintf("EvalMsg(): Misrouted message (id: %04x)!\n", msg->hdr.id);
        return false;
    }
    job = _gsys_AllocJob();
    if (job == -1) {
        gsys_ErrorPrintf("EvalMsg(): No free jobs!\n");
        return false;
    }
    gsys_res_jobs[job].active = 1;
    gsys_res_jobs[job].field2_0x2 = 0;
    gsys_res_jobs[job].msg = msg;
    switch (msg->hdr.id & 0xff) {
    case 0:
        gsys_res_jobs[job].type = 0;
        break;
    case 1:
        gsys_res_jobs[job].type = 1;
        break;
    case 2:
        gsys_res_jobs[job].type = 2;
        gsys_res_jobs[job].state = 0;
        gsys_res_jobs[job].src = NULL;
        break;
    default:
        /* note: the job stays active, with the type its slot had before */
        gsys_ErrorPrintf("EvalMsg(): Illegal message (id: %04x)!\n", msg->hdr.id);
        break;
    }
    return true;
}

/* Takes the next job slot from the data thread's job ring; -1 when none is free. */
int __cdecl _gsys_AllocJob(void)
{
    int job;

    if (gsys_res_jobs_free == 0) {
        gsys_ErrorPrintf("_gsys_AllocJob(): No more free data jobs!\n");
        return -1;
    }
    job = gsys_res_job_next;
    gsys_res_job_next = (gsys_res_job_next + 1) % 8;
    gsys_res_jobs_free--;
    return job;
}

/* Loads the resource directory file (DATA.HDR), opens the resource data file (DATA.DAT) and sets up
   the resource manager. unused is only handed on to gsys_SetupResourceManager. */
bool __stdcall gsys_SetupPCResourceManager(uint cache_size, uint unused, char *dir_name, char *data_name)
{
    gsys_file *dir_file;

    if (!gsys_IsMemoryManagerSetup()) {
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): Memory has not been setup yet!\n");
        return false;
    }
    if (!gsys_IsThreadManagerSetup()) {
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): Threads have not been setup yet!\n");
        return false;
    }
    if (!gsys_IsFileSystemSetup()) {
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): File I/O has not been setup yet!\n");
        return false;
    }

    dir_file = gsys_fopen(dir_name, "rb");
    if (dir_file == NULL) {
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): Could not open resource directory `%s'!\n", dir_name);
        return false;
    }
    gsys_pc_resmap_size = gsys_filelength(dir_file);
    gsys_pc_resmap = gsys_malloc(gsys_pc_resmap_size, 0x81);
    if (gsys_pc_resmap == NULL) {
        gsys_fclose(dir_file);
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): No memory to load resource directory!\n");
        return false;
    }
    if (gsys_fread(gsys_pc_resmap, 1, gsys_pc_resmap_size, dir_file) != gsys_pc_resmap_size) {
        gsys_free(gsys_pc_resmap);
        gsys_fclose(dir_file);
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): Error loading resource directory `%s'!\n", dir_name);
        return false;
    }
    gsys_fclose(dir_file);

    gsys_res_datafile = gsys_fopen(data_name, "rb");
    if (gsys_res_datafile == NULL) {
        gsys_free(gsys_pc_resmap);
        gsys_ErrorPrintf("gsys_SetupPCResourceManager(): Could not find resource file `%s'!\n", data_name);
        return false;
    }
    return gsys_SetupResourceManager(cache_size, unused);
}

/* Unregisters all resource files, stops the data thread and frees the resource cache. */
bool __cdecl gsys_ExitResourceManager(void)
{
    gsys_UnregisterResource(-1);
    FUN_00587660();
    UINT_006df3fc = 0;
    gsys_DeleteThread(gsys_res_thread);
    if (gsys_res_cache != NULL) {
        gsys_free(gsys_res_cache);
    }
    DeleteCriticalSection(&gsys_res_lock);
    return true;
}

/* Opens a named section of the resource file (a DATA.HDR entry such as "dbg_data") by loading its
   directory; returns its file index or -1. */
int __stdcall gsys_RegisterResource(char *name)
{
    gsys_resheader header;
    gsys_resfile *file;
    uint base;
    uint dir_offset;
    uint size;
    int index;
    int slot;

    EnterCriticalSection(&gsys_res_lock);
    for (index = 0; index < gsys_res_map_count; index++) {
        if (strcmp(gsys_res_map[index].name, name) == 0) {
            break;
        }
    }
    if (index == gsys_res_map_count) {
        gsys_ErrorPrintf("gsys_RegisterResource(): \"%s\" does not exist!\n", name);
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    base = gsys_res_map[index].offset;

    for (slot = 0; slot < 4; slot++) {
        if (gsys_res_files[slot].used == 0) {
            break;
        }
    }
    if (slot == 4) {
        gsys_ErrorPrintf("gsys_RegisterResource(): No more free resource handles!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    file = &gsys_res_files[slot];

    if (!gsys_fseek(gsys_res_datafile, base, 0)) {
        gsys_ErrorPrintf("gsys_RegisterResource(): Error locating the resource header!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    if (gsys_fread(&header, 1, sizeof(header), gsys_res_datafile) != sizeof(header)) {
        gsys_ErrorPrintf("gsys_RegisterResource(): Error reading the resource header!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    dir_offset = header.dir_offset;
    size = header.dir_size & 0x7fffffff;
    file->dir = gsys_malloc(size, 9);
    if (file->dir == NULL) {
        gsys_ErrorPrintf("gsys_RegisterResource(): No free memory!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }

    /* note: a failure below leaves the slot in use and its directory allocated */
    file->used = 1;
    file->base = base;
    file->field0_0x0[0] = '\0';
    file->cwd[0] = '\0';
    file->count = size / sizeof(gsys_resdirent);
    if (!gsys_fseek(gsys_res_datafile, base + dir_offset, 0)) {
        gsys_ErrorPrintf("gsys_RegisterResource(): Error locating the resource directory!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    if (gsys_fread(file->dir, 1, size, gsys_res_datafile) != size) {
        gsys_ErrorPrintf("gsys_RegisterResource(): Error reading the resource directory!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return -1;
    }
    LeaveCriticalSection(&gsys_res_lock);
    return slot;
}

/* Closes a registered resource file (or all with -1), dropping its open handles and cached data;
   returns false for an index out of range or not registered, else true, with -1 even when no file
   was registered. */
bool __stdcall gsys_UnregisterResource(int file)
{
    int i;
    int j;

    EnterCriticalSection(&gsys_res_lock);
    if (file == -1) {
        for (i = 0; i < 4; i++) {
            if (gsys_res_files[i].used == 1) {
                for (j = 0; j < 16; j++) {
                    if (gsys_res_handles[j].used == 1 && gsys_res_handles[j].file == i) {
                        if (gsys_res_handles[j].cache != NULL) {
                            gsys_FreeCacheBlock(gsys_res_handles[j].cache);
                        }
                        gsys_res_handles[j].used = 0;
                    }
                }
                gsys_free(gsys_res_files[i].dir);
                gsys_res_files[i].used = 0;
            }
        }
        LeaveCriticalSection(&gsys_res_lock);
        return true;
    }

    if ((uint)file >= 4) {
        gsys_ErrorPrintf("gsys_UnregisterResource(): Illegal ID (%d)!\n", file);
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }
    if (gsys_res_files[file].used == 0) {
        gsys_ErrorPrintf("gsys_UnregisterResource(): Resource %d not used!\n", file);
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }
    for (j = 0; j < 16; j++) {
        if (gsys_res_handles[j].used == 1 && gsys_res_handles[j].file == file) {
            if (gsys_res_handles[j].cache != NULL) {
                gsys_FreeCacheBlock(gsys_res_handles[j].cache);
            }
            gsys_res_handles[j].used = 0;
        }
    }
    FUN_00587660();
    gsys_free(gsys_res_files[file].dir);
    gsys_res_files[file].used = 0;
    LeaveCriticalSection(&gsys_res_lock);
    return true;
}

/* Looks a resource up by path and sends a load request to the data thread; bit 0 of flags has it
   read into the cache. With reply NULL waits and returns the handle (or -1), else returns -1 at once
   and the reply arrives later; 0, which is also the first handle, when not found or the queue is
   full. */
int __stdcall gsys_LoadResource(int thread_id, gsys_reply *reply, int file, char *name, ushort flags)
{
    gsys_reply wait_reply;
    gsys_resdirent *entry;
    gsys_resmsg *msg;
    gsys_reply *answer;
    int index;
    int handle;

    EnterCriticalSection(&gsys_res_lock);
    entry = _gsys_FindResource(&file, name, false);
    if (entry == NULL) {
        gsys_ErrorPrintf("gsys_LoadResource(): \"%s\" (%d) not found!\n", name, file);
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }
    index = _gsys_AllocJobMsg();
    if (index == -1) {
        gsys_ErrorPrintf("gsys_LoadResource(): Job queue is full!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }

    msg = &gsys_res_jobmsgs[index];
    msg->hdr.id = 0x8000;
    msg->thread_id = thread_id;
    msg->args.load.entry = entry;
    msg->args.load.file = file;
    msg->args.load.flags = flags;
    if (reply == NULL) {
        msg->reply = &wait_reply;
        wait_reply.hdr.id = 0x80ff;
        gsys_SendMsg(thread_id, gsys_res_thread, &msg->hdr, 1);
        do {
            answer = (gsys_reply *)gsys_WaitMsg(thread_id);
            if (answer->hdr.id != 0x80ff) {
                gsys_PutbackMsg(thread_id, &answer->hdr);
            }
        } while (answer->hdr.id != 0x80ff);
        handle = answer->result;
    } else {
        reply->hdr.id = 0xffff;
        msg->reply = reply;
        gsys_SendMsg(thread_id, gsys_res_thread, &msg->hdr, 1);
        handle = -1;
    }
    LeaveCriticalSection(&gsys_res_lock);
    return handle;
}

/* Takes the next request message from the ring; -1 when none is free. */
int __cdecl _gsys_AllocJobMsg(void)
{
    int index;

    if (gsys_res_jobmsgs_free == 0) {
        gsys_ErrorPrintf("_gsys_AllocJobMsg(): No more free data job messages!\n");
        return -1;
    }
    index = gsys_res_jobmsg_next;
    gsys_res_jobmsg_next = (gsys_res_jobmsg_next + 1) % 8;
    gsys_res_jobmsgs_free--;
    return index;
}

/* Finds a resource by path in one registered file, or with *file == -1 in each registered file in
   turn (storing the file found). */
gsys_resdirent * __cdecl _gsys_FindResource(int *file, char *name, bool quiet)
{
    gsys_resdirent *entry;
    int i;

    if (*file != -1) {
        return __gsys_FindResource(*file, name, quiet);
    }
    for (i = 0; i < 4; i++) {
        if (gsys_res_files[i].used != 0) {
            entry = __gsys_FindResource(i, name, quiet);
            if (entry != NULL) {
                *file = i;
                return entry;
            }
        }
    }
    return NULL;
}

/* Walks a registered file's directory along the path components of cwd + name and returns the
   entry, or NULL. quiet keeps only the "not found" message back: an illegal or unused file and a
   leading slash are reported all the same. */
gsys_resdirent * __cdecl __gsys_FindResource(int file, char *name, bool quiet)
{
    char path[256];
    char part[20];
    gsys_resdirent *entry;
    char *rest;
    char *slash;
    int left;

    if ((uint)file >= 4) {
        gsys_ErrorPrintf("__gsys_FindResource(): Illegal resource id!\n");
        return NULL;
    }
    if (gsys_res_files[file].used == 0) {
        gsys_ErrorPrintf("__gsys_FindResource(): Resource %d not used!\n", file);
        return NULL;
    }

    strcpy(path, gsys_res_files[file].cwd);
    if (path[0] != '\0' && path[strlen(path) - 1] != '/') {
        strcat(path, "/");
    }
    strcat(path, name);
    strcat(path, "/");
    if (path[0] == '/') {
        gsys_ErrorPrintf("__GSYS_FindResource(): Resource name may not begin with a slash ('/')!\n");
        return NULL;
    }

    entry = gsys_res_files[file].dir;
    left = gsys_res_files[file].count;
    slash = strchr(path, '/');
    /* note: a component of 20 characters or more overruns part */
    strncpy(part, path, slash - path);
    part[slash - path] = '\0';
    rest = slash + 1;
    do {
        if (strncmp(part, entry->name, sizeof(entry->name)) == 0) {
            if ((entry->flags & 0x80) == 0) {
                /* note: a file ends the walk, whatever is left of the path */
                return entry;
            }
            /* into the directory */
            left = entry->span / sizeof(gsys_resdirent);
            slash = strchr(rest, '/');
            if (slash == NULL) {
                /* note: so a directory itself is never found */
                if (!quiet) {
                    gsys_ErrorPrintf("__GSYS_FindResource(): Resource \"%s\" not found!\n", path);
                }
                return NULL;
            }
            strncpy(part, rest, slash - rest);
            part[slash - rest] = '\0';
            rest = slash + 1;
            entry++;
            left--;
        } else if ((entry->flags & 0x80) != 0) {
            /* past the directory and all it holds */
            left -= entry->span / sizeof(gsys_resdirent);
            entry += entry->span / sizeof(gsys_resdirent);
        } else {
            entry++;
            left--;
        }
    } while (left > 0);

    if (!quiet) {
        gsys_ErrorPrintf("__gsys_FindResource(): Resource \"%s\" not found!\n", path);
    }
    return NULL;
}

/* Sends an unload request for a resource handle to the data thread and waits for the reply; returns
   true when the request went through. */
bool __stdcall gsys_UnloadResource(int thread_id, int handle)
{
    gsys_reply wait_reply;
    gsys_resmsg *msg;
    gsys_msg *answer;
    int index;

    EnterCriticalSection(&gsys_res_lock);
    index = _gsys_AllocJobMsg();
    if (index == -1) {
        gsys_ErrorPrintf("gsys_UnloadResource(): Job queue is full!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }

    msg = &gsys_res_jobmsgs[index];
    wait_reply.hdr.id = 0x80ff;
    msg->hdr.id = 0x8001;
    msg->thread_id = thread_id;
    msg->reply = &wait_reply;
    msg->args.get.handle = handle;
    gsys_SendMsg(thread_id, gsys_res_thread, &msg->hdr, 1);
    do {
        answer = gsys_WaitMsg(thread_id);
        if (answer->id != 0x80ff) {
            gsys_PutbackMsg(thread_id, answer);
        }
    } while (answer->id != 0x80ff);
    LeaveCriticalSection(&gsys_res_lock);
    return true;
}

/* Returns 1 if a resource path exists and 0 if not, without printing that it was not found. */
int __stdcall gsys_ProbeResource(int file, char *name)
{
    gsys_resdirent *entry;
    int kind;

    EnterCriticalSection(&gsys_res_lock);
    entry = _gsys_FindResource(&file, name, true);
    if (entry == NULL) {
        kind = 0;
    } else {
        /* note: never 2, for a directory: __gsys_FindResource returns none, so a directory gives 0 */
        kind = (entry->flags & 0x80) != 0 ? 2 : 1;
    }
    LeaveCriticalSection(&gsys_res_lock);
    return kind;
}

/* Returns the buffer size a resource needs, or 0 if not found or a directory: its length, plus 0x40 for a
   packed resource whose entry does not send it to the cache (flag 0x40), or its packed length alone where
   the entry has flag 4. */
uint __stdcall gsys_GetResourceLength(int file, char *name)
{
    gsys_resdirent *entry;
    uint length;
    uint slack;

    EnterCriticalSection(&gsys_res_lock);
    entry = _gsys_FindResource(&file, name, false);
    if (entry == NULL) {
        gsys_ErrorPrintf("gsys_GetResourceLength(): \"%s\" not found!\n", name);
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }
    if ((entry->flags & 0x80) != 0) {
        gsys_ErrorPrintf("gsys_GetResourceLength(): \"%s\" is a directory!\n", name);
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }
    length = entry->packed_length;
    if (length != 0xffffffff && (entry->flags & 0x44) == 0) {
        slack = 0x40;
    } else {
        slack = 0;
    }
    if ((entry->flags & 4) == 0) {
        length = entry->length;
    }
    LeaveCriticalSection(&gsys_res_lock);
    return slack + length;
}

/* Returns a resource's data length (without the packed-resource slack), or 0 if not found or a
   directory. */
uint __stdcall gsys_GetResourceDataLength(int file, char *name)
{
    gsys_resdirent *entry;
    uint length;

    EnterCriticalSection(&gsys_res_lock);
    entry = _gsys_FindResource(&file, name, false);
    if (entry == NULL) {
        /* note: both messages name gsys_GetResourceLength */
        gsys_ErrorPrintf("gsys_GetResourceLength(): \"%s\" not found!\n", name);
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }
    if ((entry->flags & 0x80) != 0) {
        gsys_ErrorPrintf("gsys_GetResourceLength(): \"%s\" is a directory!\n", name);
        LeaveCriticalSection(&gsys_res_lock);
        return 0;
    }
    if ((entry->flags & 4) != 0) {
        length = entry->packed_length;
    } else {
        length = entry->length;
    }
    LeaveCriticalSection(&gsys_res_lock);
    return length;
}

/* Sends a request to copy length bytes at offset of a loaded resource into buf; with reply NULL
   waits and returns the error flag of the reply, else returns at once. */
bool __stdcall gsys_GetData(int thread_id, gsys_reply *reply, int handle, uint offset, uint length, void *buf)
{
    gsys_reply wait_reply;
    gsys_resmsg *msg;
    gsys_reply *answer;
    int index;
    bool error;

    /* note: a request that could not be sent returns false too, the value for no error */
    EnterCriticalSection(&gsys_res_lock);
    if ((uint)handle >= 16) {
        gsys_ErrorPrintf("gsys_GetData(): Illegal resource handle (%d)!\n", handle);
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }
    if (gsys_res_handles[handle].used == 0) {
        gsys_ErrorPrintf("gsys_GetData(): Resource %d is not used!\n", handle);
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }
    index = _gsys_AllocJobMsg();
    if (index == -1) {
        gsys_ErrorPrintf("gsys_GetData(): Job queue is full!\n");
        LeaveCriticalSection(&gsys_res_lock);
        return false;
    }

    msg = &gsys_res_jobmsgs[index];
    msg->hdr.id = 0x8002;
    msg->thread_id = thread_id;
    msg->args.get.handle = handle;
    msg->args.get.offset = offset;
    msg->args.get.length = length;
    msg->args.get.buf = buf;
    if (reply == NULL) {
        msg->reply = &wait_reply;
        wait_reply.hdr.id = 0x80ff;
        gsys_SendMsg(thread_id, gsys_res_thread, &msg->hdr, 1);
        do {
            answer = (gsys_reply *)gsys_WaitMsg(thread_id);
            if (answer->hdr.id != 0x80ff) {
                gsys_PutbackMsg(thread_id, &answer->hdr);
            }
        } while (answer->hdr.id != 0x80ff);
        error = (bool)gsys_GetMsgResult(answer);
        LeaveCriticalSection(&gsys_res_lock);
        return error;
    }
    reply->hdr.id = 0xffff;
    msg->reply = reply;
    gsys_SendMsg(thread_id, gsys_res_thread, &msg->hdr, 1);
    LeaveCriticalSection(&gsys_res_lock);
    return false;
}
