#include "rs3d_decls.h"

/* zfilio.c: INSANE's provider of compressed files, a LecShare module that offers the FILIO service
   "insane_zfilio". Files with a listed extension (".gz", and ".znm", which main and fett_main add) are, when
   opened read-only, read through zlib's gzio, which here does its own file work through the FILIO provider
   zfilio is chained to; everything else goes to that provider directly. The streamer (cdstream.c) reads its
   files through it, and it is chained to the bundles (bundle.c). */

#ifndef ZFILIO_C_FILE
#define ZFILIO_C_FILE "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\zfilio\\zfilio.c" /* the file name the memory calls pass */
#endif

/* zfilio_config's option tags. */
#ifndef ZFILIO_CONFIG_END
#define ZFILIO_CONFIG_END 0
#endif
#ifndef ZFILIO_CONFIG_EXTENSION
#define ZFILIO_CONFIG_EXTENSION 1 /* a file extension follows */
#endif

/* zlib's flush mode that ends the stream. */
#ifndef Z_FINISH
#define Z_FINISH 4
#endif

#ifndef SEEK_END
#define SEEK_END 2
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif

/* Keeps the module manager's service table and config, and registers zfilio's module and FILIO interfaces. */
int __cdecl zfilio_register(LecShare_ServiceTable *lecshare, char *config)
{
    zfilio_lecshare = lecshare;
    zfilio_module_config = config;
    zfilio_lecshare->Register("LECMODULE=insane_zfilio", &zfilio_lecmodule_interface);
    zfilio_lecshare->Register("FILIO=insane_zfilio", &zfilio_interface);
    return 0;
}

/* Takes a list of option tags that ends with ZFILIO_CONFIG_END: ZFILIO_CONFIG_EXTENSION adds the file extension that
   follows it, whose text is not copied, to the list, which holds 50 and starts with ".gz"; any other tag gives -1. */
int __cdecl zfilio_config(int option, ...)
{
    va_list ap;

    va_start(ap, option);
    while (option != ZFILIO_CONFIG_END) {
        switch (option) {
        case ZFILIO_CONFIG_EXTENSION:
            /* note: only the first branch takes the extension's argument: with the list full, the va_arg below reads
               the extension's pointer as the next tag, which ends the call with -1 (a pointer is neither 0 nor 1) */
            if (zfilio_extension_count < 50) { /* zfilio_extensions holds 50 */
                zfilio_extensions[zfilio_extension_count] = va_arg(ap, char *);
                zfilio_extension_count++;
            } else if (zfilio_virtherc != NULL) {
                zfilio_virtherc->printf("Too many zfilio extension set");
            }
            break;
        default:
            return -1; /* note: without the va_end of the normal end */
        }
        option = va_arg(ap, int);
    }
    va_end(ap);
    return 0;
}

/* Withdraws zfilio's FILIO and module registrations. */
void __cdecl zfilio_unregister(void)
{
    zfilio_lecshare->Unregister("FILIO=insane_zfilio");
    zfilio_lecshare->Unregister("LECMODULE=insane_zfilio");
}

/* Subscribes the chained FILIO, the MEMORY buffers and the VIRTHERC debug text; -1 when FILIO or MEMORY is missing, else 0. */
int __cdecl zfilio_startup(void)
{
    zfilio_filio = zfilio_lecshare->Subscribe("FILIO.chainto", zfilio_module_config);
    zfilio_memory = zfilio_lecshare->Subscribe("MEMORY.buffers", zfilio_module_config);
    zfilio_virtherc = zfilio_lecshare->Subscribe("VIRTHERC.debug", zfilio_module_config);
    if (zfilio_filio == NULL) {
        zfilio_lecshare->Printf("Zfile Module: Cannot allocate filio services.");
        return -1;
    }
    if (zfilio_memory == NULL) {
        zfilio_lecshare->Printf("Zfile Module: Cannot allocate memory services.");
        return -1;
    }
    return 0;
}

/* Hands the filio, memory and debug services zfilio_startup subscribed back to the module manager. */
void __cdecl zfilio_shutdown(void)
{
    zfilio_lecshare->Unsubscribe(zfilio_filio);
    zfilio_lecshare->Unsubscribe(zfilio_memory);
    if (zfilio_virtherc != NULL)
        zfilio_lecshare->Unsubscribe(zfilio_virtherc);
}

/* FILIO slot 0: a new handle, its file opened with gzopen when read-only with a listed extension (size from its last 4
   bytes), else, or when gzopen fails, through the chained FILIO; NULL when that fails too. */
void * __cdecl zfilio_open(char *path, char *mode)
{
    zfilio_handle *handle;
    char *ext;
    int ext_index;
    void *raw_file;
    int uncompressed_size;

    handle = zfilio_memory->alloc(sizeof(zfilio_handle), ZFILIO_C_FILE, 211);
    if (handle == NULL) {
        if (zfilio_virtherc != NULL && (zfilio_debug_flags & 1) != 0)
            zfilio_virtherc->printf("Zfile Memory Alloc fail");
        return NULL;
    }
    handle->file = NULL;
    handle->is_gz = 0;
    if ((*mode == 'r' || *mode == 'R') && mode[1] != '+' && (mode[1] == '\0' || mode[2] != '+')) {
        for (ext_index = 0; ext_index < zfilio_extension_count; ext_index++) {
            ext = strrchr(path, '.');
            if (ext != NULL && _strcmpi(ext, zfilio_extensions[ext_index]) == 0) {
                handle->file = gzopen(path, mode);
                if (handle->file != NULL) {
                    handle->is_gz = 1;
                    handle->gz_pos = 0;
                    handle->pos = 0;
                    /* note: the chained open's result is not tested before the seek, the read and the close */
                    raw_file = zfilio_filio->open(path, mode);
                    zfilio_filio->seek(raw_file, -4, SEEK_END);
                    zfilio_filio->read(raw_file, &uncompressed_size, 4); /* gzip's trailer: the uncompressed size */
                    handle->size = uncompressed_size;
                    zfilio_filio->close(raw_file);
                    return handle;
                }
                break;
            }
        }
    }
    handle->file = zfilio_filio->open(path, mode);
    if (handle->file != NULL)
        return handle;
    if (handle != NULL)
        zfilio_memory->free(handle, ZFILIO_C_FILE, 266);
    handle = NULL; /* a dead store: the free's clear of the pointer */
    return NULL;
}

/* FILIO slot 1: gzclose or the chained close, then frees the handle. */
void __cdecl zfilio_close(void *file)
{
    zfilio_handle *handle = file;

    /* note: the handle is read before the test for a null handle below */
    if (handle->file != NULL) {
        if (handle->is_gz)
            gzclose(handle->file);
        else
            zfilio_filio->close(handle->file);
    }
    if (handle != NULL)
        zfilio_memory->free(handle, ZFILIO_C_FILE, 292);
    handle = NULL; /* a dead store: the free's clear of the pointer */
}

/* FILIO slot 2: gzread at the handle's position (the gzip stream sought there first when it stands elsewhere), or the chained read. */
int __cdecl zfilio_read(void *file, void *buf, int count)
{
    zfilio_handle *handle = file;
    int bytes_read = 0;

    if (handle->file != NULL) {
        if (handle->is_gz) {
            if (handle->gz_pos != handle->pos) {
                gzseek(handle->file, handle->pos, SEEK_SET);
                handle->gz_pos = handle->pos;
            }
            bytes_read = gzread(handle->file, buf, count);
            /* note: both positions move by count, not by what gzread read */
            handle->gz_pos += count;
            handle->pos += count;
        } else {
            bytes_read = zfilio_filio->read(handle->file, buf, count);
        }
    }
    return bytes_read;
}

/* FILIO slot 3: gzwrite or the chained write. gzwrite refuses a file opened for reading, the only kind zfilio_open
   gives gzopen, so on a gzip file nothing is written. */
int __cdecl zfilio_write(void *file, void *buf, int count)
{
    zfilio_handle *handle = file;
    int bytes_written = 0;

    if (handle->file != NULL) {
        if (handle->is_gz) {
            /* note: both positions move by count although gzwrite writes nothing, and the seek to pos that zfilio_read
               makes is missing */
            bytes_written = gzwrite(handle->file, buf, count);
            handle->gz_pos += count;
            handle->pos += count;
        } else {
            bytes_written = zfilio_filio->write(handle->file, buf, count);
        }
    }
    return bytes_written;
}

/* FILIO slot 4: the handle's position, or the chained tell. */
int __cdecl zfilio_tell(void *file)
{
    zfilio_handle *handle = file;
    int pos = 0;

    if (handle->file != NULL) {
        if (handle->is_gz)
            pos = handle->pos;
        else
            pos = zfilio_filio->tell(handle->file);
    }
    return pos;
}

/* FILIO slot 5: moves the handle's position (whence 0 from the start, 1 from it, 2 from the end), or the chained seek. */
void __cdecl zfilio_seek(void *file, int offset, int whence)
{
    zfilio_handle *handle = file;

    if (handle->file != NULL) {
        if (handle->is_gz) {
            switch (whence) {
            case SEEK_SET:
                handle->pos = offset;
                break;
            case SEEK_CUR:
                handle->pos += offset;
                break;
            case SEEK_END:
                handle->pos = handle->size + offset;
                break;
            }
        } else {
            zfilio_filio->seek(handle->file, offset, whence);
        }
    }
}

/* FILIO slot 6: gzflush or the chained flush. gzflush, too, refuses a file opened for reading, so on a gzip file it
   does nothing. */
void __cdecl zfilio_flush(void *file)
{
    zfilio_handle *handle = file;

    if (handle->file != NULL) {
        if (handle->is_gz)
            gzflush(handle->file, Z_FINISH);
        else
            zfilio_filio->flush(handle->file);
    }
}
