#include "rs3d_decls.h"

/* cache.c: INSANE's file cache, a LecShare module that offers the FILIO service "insane_cache" to stdfile. A
   small enough file that is opened for reading, and not as text, is kept whole in memory and filled as it is
   read, in blocks of 0x800 bytes, from the FILIO provider the cache is chained to (bundle.c); every other
   open goes to that provider. The cached files (cache_entry) stay after they are closed, until the room is
   needed: the front of cache_entries is the least recently used. The open handles are in cache_handles.
   Opening the name $CACHE_PRE_DISK_SWAP$ opens nothing: it drops the files not in use, since the disk may be
   changed. */

#ifndef CACHE_C_FILE
#define CACHE_C_FILE "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cache.c" /* the file name the memory calls pass */
#endif

#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif

/* Stores the LecShare service table and config string and registers the insane_cache module's interfaces. */
int __cdecl cache_register(LecShare_ServiceTable *lecshare, char *config)
{
    cache_lecshare = lecshare;
    cache_module_config = config;
    cache_lecshare->Register("LECMODULE=insane_cache", &cache_lecmodule_interface);
    cache_lecshare->Register("DEBUG=insane_cache", &cache_debug_interface);
    cache_lecshare->Register("FILIO=insane_cache", &cache_interface);
    return 0;
}

/* The insane_cache module's option setter: a zero-terminated list of option and value pairs, option 1 setting the
   cache's total size and option 2 the largest file it will cache; 0 at the terminator, -1 at an option it does not know. */
int __cdecl cache_config(int option, ...)
{
    va_list ap;

    va_start(ap, option);
    while (option != 0) {
        switch (option) {
        case 1:
            cache_total_available = va_arg(ap, int);
            break;
        case 2:
            cache_maximum_file_size = va_arg(ap, int);
            break;
        default:
            return -1; /* note: without the va_end of the normal end */
        }
        option = va_arg(ap, int);
    }
    va_end(ap);
    return 0;
}

/* Withdraws insane_cache's FILIO, DEBUG and LECMODULE registrations. */
void __cdecl cache_unregister(void)
{
    cache_lecshare->Unregister("FILIO=insane_cache");
    cache_lecshare->Unregister("DEBUG=insane_cache");
    cache_lecshare->Unregister("LECMODULE=insane_cache");
}

/* LECMODULE Startup slot of insane_cache: subscribes the chained FILIO, the MEMORY buffers and the VIRTHERC debug
   console, empties the entry and handle lists and zeroes the used total; -1 with a message when filio or memory is missing. */
int __cdecl cache_startup(void)
{
    cache_filio = cache_lecshare->Subscribe("FILIO.chainto", cache_module_config);
    cache_memory = cache_lecshare->Subscribe("MEMORY.buffers", cache_module_config);
    cache_virtherc = cache_lecshare->Subscribe("VIRTHERC.debug", cache_module_config);
    if (cache_filio == NULL) {
        cache_lecshare->Printf("Cache Module: Cannot allocate filio services.");
        return -1;
    }
    if (cache_memory == NULL) {
        cache_lecshare->Printf("Cache Module: Cannot allocate memory services.");
        return -1;
    }
    list_init(&cache_entries);
    list_init(&cache_handles);
    cache_total_used = 0;
    return 0;
}

/* LECMODULE Shutdown slot of insane_cache: frees every cache entry and every cache handle, then unsubscribes the
   FILIO and MEMORY services the module took. */
void __cdecl cache_shutdown(void)
{
    while (cache_entries.head.next != &cache_entries.tail)
        cache_free_entry(cache_entries.head.next);
    while (cache_handles.head.next != &cache_handles.tail)
        cache_free_handle(cache_handles.head.next);
    cache_lecshare->Unsubscribe(cache_filio);
    cache_lecshare->Unsubscribe(cache_memory);
    /* note: the VIRTHERC subscription cache_startup took is not given back */
}

/* FILIO slot 0 of insane_cache: a new handle; an open the mode test counts as cacheable (r or R first, no t or T
   second, no + third) shares the entry of a file the cache holds, or starts one for a file that fits, and opens the
   file through the chained FILIO where the entry has neither the file open nor every block read. The name
   $CACHE_PRE_DISK_SWAP$ instead drops the unused entries at the front of the list, up to the first one in use, and
   marks every entry left to be dropped at its last close. */
void * __cdecl cache_open(char *name, char *mode)
{
    int size;
    int blocks;
    cache_entry *entry;
    cache_handle *handle;

    if (strcmp(name, "$CACHE_PRE_DISK_SWAP$") == 0) {
        /* the front of the list is the least recently used; the walk below runs from the back */
        while (cache_entries.head.next != &cache_entries.tail
               && ((cache_entry *)cache_entries.head.next)->users == 0)
            cache_free_entry(cache_entries.head.next);
        for (entry = cache_entries.tail.prev; &entry->link != &cache_entries.head; entry = entry->link.prev)
            entry->discard = 1;
        return NULL;
    }

    handle = cache_memory->alloc(sizeof(cache_handle), CACHE_C_FILE, 282);
    if (handle == NULL)
        return NULL;
    list_insert(handle, &cache_handles, 0);
    handle->file = NULL;
    /* note: only mode[2] is tested for '+', so "r+" counts as read-only: such a handle reads through the cache, and
       while it does it has no file of its own, so cache_write writes nothing and returns 0 */
    handle->cacheable = (*mode == 'r' || *mode == 'R') && (mode[1] == '\0' || mode[2] != '+')
                        && mode[1] != 't' && mode[1] != 'T';
    handle->entry = NULL;
    handle->pos = 0;

    for (entry = cache_entries.tail.prev; &entry->link != &cache_entries.head; entry = entry->link.prev) {
        if (_strcmpi(name, entry->name) == 0) {
            if (handle->cacheable) {
                /* the most recently used goes to the back */
                if (entry != cache_entries.tail.prev) {
                    list_remove(entry);
                    list_insert(entry, &cache_entries, 0);
                }
                handle->entry = entry;
                entry->users++;
            } else {
                /* any other open of a cached file drops the entry, and fails while a handle uses it */
                if (entry->users != 0) {
                    cache_free_handle(handle);
                    return NULL;
                }
                cache_free_entry(entry);
            }
            break;
        }
    }

    if ((!handle->cacheable || handle->entry == NULL || handle->entry->file == NULL)
        && (!handle->cacheable || handle->entry == NULL
            || memchr(handle->entry->loaded, 0, handle->entry->block_count) != NULL)) {
        handle->file = cache_filio->open(name, mode);
        if (handle->file == NULL) {
            if (handle->entry != NULL)
                handle->entry->users--;
            cache_free_handle(handle);
            return NULL;
        }
        if (handle->cacheable && handle->entry != NULL) {
            handle->entry->file = handle->file;
            handle->file = NULL;
        }
    }

    if (handle->cacheable && handle->entry == NULL) {
        cache_filio->seek(handle->file, 0, SEEK_END);
        size = cache_filio->tell(handle->file);
        cache_filio->seek(handle->file, 0, SEEK_SET);
        blocks = (size + 0x7ff) / 0x800;
        if (size < cache_maximum_file_size) {
            while (cache_total_used + size > cache_total_available
                   && cache_entries.head.next != &cache_entries.tail
                   && ((cache_entry *)cache_entries.head.next)->users == 0)
                cache_free_entry(cache_entries.head.next);
            if (cache_total_used + size <= cache_total_available) {
                /* the record, one flag per block, then the file's bytes */
                entry = cache_memory->alloc(sizeof(cache_entry) + blocks + size, CACHE_C_FILE, 404);
                if (entry != NULL) {
                    list_insert(entry, &cache_entries, 0);
                    strcpy(entry->name, name);
                    entry->data = entry->loaded + blocks;
                    entry->size = size;
                    entry->block_count = blocks;
                    entry->users = 1;
                    entry->file = handle->file;
                    entry->discard = 0;
                    memset(entry->loaded, 0, blocks);
                    cache_total_used += entry->size;
                    handle->entry = entry;
                    handle->file = NULL;
                }
            }
        }
    }

    cache_dump();
    if (cache_virtherc != NULL && (cache_debug_flags & 0x80000) != 0)
        cache_virtherc->printf("Open %s mode '%s' return %lx\n", name, mode, handle);
    return handle;
}

/* FILIO slot 1 of insane_cache: at an entry's last close, closes its file and either drops the entry (when marked) or
   puts it back in the list before the entries still in use; for a handle without an entry closes its chained file, if it
   has one; frees the handle. */
void __cdecl cache_close(void *file)
{
    cache_handle *handle = file;
    cache_entry *entry;

    if (handle->entry != NULL) {
        handle->entry->users--;
        if (handle->entry->users == 0) {
            if (handle->entry->file != NULL) {
                cache_filio->close(handle->entry->file);
                handle->entry->file = NULL;
            }
            if (handle->entry->discard) {
                cache_free_entry(handle->entry);
            } else {
                list_remove(handle->entry);
                for (entry = cache_entries.tail.prev; &entry->link != &cache_entries.head && entry->users != 0;
                     entry = entry->link.prev)
                    ;
                list_insert(handle->entry, entry, 1);
            }
        }
    } else if (handle->file != NULL) {
        cache_filio->close(handle->file);
    }
    cache_free_handle(handle);
    cache_dump();
    if (cache_virtherc != NULL && (cache_debug_flags & 0x80000) != 0)
        cache_virtherc->printf("Close %lx\n", file);
}

/* FILIO slot 2 of insane_cache: reads through the 0x800-byte block cache of the cached file, or from the chained file. */
int __cdecl cache_read(void *file, void *buf, int count)
{
    cache_handle *handle = file;
    void *chained_file;
    cache_entry *entry;
    int first_block;
    int last_block;

    chained_file = handle->entry != NULL ? handle->entry->file : handle->file;
    entry = handle->entry;
    if (entry != NULL) {
        if (handle->pos + count > entry->size)
            count = entry->size - handle->pos;
        if (count <= 0)
            return 0;
        first_block = handle->pos >> 11;
        last_block = (handle->pos + count - 1) >> 11;
        /* the blocks already read at either end of the range are skipped */
        /* note: the flag is read before the bound is tested: with every block of the range read, the first loop reads
           the flag one past the range (where the range ends at the file's last block, the first byte of the data) */
        while (entry->loaded[first_block] != 0 && first_block <= last_block)
            first_block++;
        while (entry->loaded[last_block] != 0 && first_block <= last_block)
            last_block--;
        if (first_block <= last_block) {
            if (chained_file == NULL)
                return 0;
            cache_filio->seek(chained_file, first_block << 11, SEEK_SET);
            /* note: neither length test below can fail, with first_block <= last_block and the count already cut at
               the file's end */
            if (last_block >= entry->block_count - 1) {
                /* the range reaches the last block, which may be short: read to the file's end */
                if (entry->size - (first_block << 11) != 0
                    && cache_filio->read(chained_file, entry->data + (first_block << 11),
                                         entry->size - (first_block << 11)) == 0)
                    return 0;
            } else {
                if (last_block - first_block + 1 != 0
                    && cache_filio->read(chained_file, entry->data + (first_block << 11),
                                         (last_block - first_block + 1) << 11) == 0)
                    return 0;
            }
            memset(&entry->loaded[first_block], 1, last_block - first_block + 1);
        }
        memcpy(buf, entry->data + handle->pos, count);
        handle->pos += count;
        return count;
    }
    if (chained_file == NULL)
        return 0;
    return cache_filio->read(chained_file, buf, count);
}

/* FILIO slot 3 of insane_cache: the chained write, 0 without a chained file. */
int __cdecl cache_write(void *file, void *buf, int count)
{
    cache_handle *handle = file;

    if (handle->file != NULL)
        return cache_filio->write(handle->file, buf, count);
    return 0;
}

/* FILIO slot 4 of insane_cache: the cached position, or the chained tell. */
int __cdecl cache_tell(void *file)
{
    cache_handle *handle = file;

    if (handle->entry != NULL)
        return handle->pos;
    if (handle->file != NULL)
        return cache_filio->tell(handle->file);
    return 0;
}

/* FILIO slot 5 of insane_cache: moves the cached position (whence 0 from the start, 1 from it, 2 from the end, kept
   within the file), or the chained seek. */
void __cdecl cache_seek(cache_handle *file, int offset, int whence)
{
    cache_entry *entry = file->entry;

    if (entry != NULL) {
        switch (whence) {
        case SEEK_SET:
            file->pos = offset;
            break;
        case SEEK_CUR:
            file->pos += offset;
            break;
        case SEEK_END:
            file->pos = entry->size + offset;
            break;
        }
        if (file->pos < 0)
            file->pos = 0;
        if (file->pos > entry->size)
            file->pos = entry->size;
    } else {
        cache_filio->seek(file->file, offset, whence);
    }
}

/* FILIO slot 6 of insane_cache: the chained flush for uncached files. */
void __cdecl cache_flush(cache_handle *file)
{
    if (file->entry != NULL)
        return;
    cache_filio->flush(file->file);
}

/* Unlinks a cache file handle from cache_handles and frees it. */
void __cdecl cache_free_handle(cache_handle *handle)
{
    /* note: list_remove reads the handle before the test for a null handle below */
    list_remove(handle);
    if (handle != NULL)
        cache_memory->free(handle, CACHE_C_FILE, 659);
    handle = NULL; /* a dead store: the free's clear of the pointer */
}

/* Drops a cached file: clears the handles that use it, closes its file, subtracts its size from cache_total_used,
   unlinks and frees it. */
void __cdecl cache_free_entry(cache_entry *entry)
{
    cache_handle *handle;

    for (handle = cache_handles.tail.prev; &handle->link != &cache_handles.head; handle = handle->link.prev) {
        if (handle->entry == entry)
            handle->entry = NULL;
    }
    if (entry->file != NULL)
        cache_filio->close(entry->file);
    cache_total_used -= entry->size;
    /* note: list_remove reads the entry before the test for a null entry below */
    list_remove(entry);
    if (entry != NULL)
        cache_memory->free(entry, CACHE_C_FILE, 692);
    entry = NULL; /* a dead store: the free's clear of the pointer */
}

/* DEBUG interface slot 0 of insane_cache: the module's name, title and description by index, an empty string past them. */
char * __cdecl cache_debug_info(int index)
{
    switch (index) {
    case 0:
        return "File Cache";
    case 1:
        return "Insane File-caching Debug.";
    case 2:
        return "The debugging interface for the Insance file-caching system."; /* "Insance": the program's spelling */
    }
    return "";
}

/* DEBUG interface slot 1 of insane_cache: sets the debug flags. */
void __cdecl cache_debug_setflags(uint flags)
{
    cache_debug_flags = flags;
}

/* DEBUG interface slot 2 of insane_cache: returns the debug flags. */
uint __cdecl cache_debug_getflags(void)
{
    return cache_debug_flags;
}

/* With the VIRTHERC console and either debug flag of 0xc0000000 set: clears the console and lists the cached files,
   most recently used first (users, size, name), while 8 rows or more are left, then the totals. */
void __cdecl cache_dump(void)
{
    int rows_left;
    cache_entry *entry;

    if (cache_virtherc != NULL && (cache_debug_flags & 0xc0000000) != 0) {
        /* the original makes the get_height call inside fill_rect's arguments, after pushing 0x20 and before the
           get_width call (MSVC evaluates them right to left); written out here in that order */
        rows_left = cache_virtherc->get_height();
        cache_virtherc->fill_rect(0, 0, cache_virtherc->get_width(), rows_left, 0x20);
        cache_virtherc->set_cursor(0, 0);
        cache_virtherc->printf("Cached Files:\n\n");
        for (entry = cache_entries.tail.prev; &entry->link != &cache_entries.head; entry = entry->link.prev) {
            if (rows_left-- < 8) {
                cache_virtherc->printf("...\n");
                break;
            }
            cache_virtherc->printf("   (%2d) %7d - %s\n", entry->users, entry->size, entry->name);
        }
        cache_virtherc->printf("\nTotal Used:      %ld\n", cache_total_used);
        cache_virtherc->printf("Total Available:   %ld\n", cache_total_available);
        cache_virtherc->printf("Maximum File size: %ld\n", cache_maximum_file_size);
    }
}
