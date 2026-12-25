#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* gsys_file: GSYS's files, at most eight open at a time, each opened below the base directory; only the
   resource manager uses them, for its two files. The calls are like stdio's, with a mode that must have a
   "b", but gsys_fseek takes the origins 1 and 2 the other way round. A call that fails leaves a code in
   gsys_file_error, which nothing reads. */

#ifndef TRUE
#define TRUE 1                              /* the bool results */
#endif
#ifndef FALSE
#define FALSE 0                             
#endif

/* CreateFileA's arguments in gsys_fopen */
#ifndef GENERIC_READ
#define GENERIC_READ 0x80000000             /* the access of a file that is read */
#endif
#ifndef GENERIC_WRITE
#define GENERIC_WRITE 0x40000000            /* the access of a file that is written; with GENERIC_READ where it is both */
#endif
#ifndef FILE_SHARE_READ
#define FILE_SHARE_READ 0x1                 /* the sharing: others may read the file */
#endif
#ifndef CREATE_ALWAYS
#define CREATE_ALWAYS 2                     /* the disposition of a file that is only written */
#endif
#ifndef OPEN_EXISTING
#define OPEN_EXISTING 3                     /* of a file that is only read */
#endif
#ifndef OPEN_ALWAYS
#define OPEN_ALWAYS 4                       /* of any other */
#endif
#ifndef FILE_ATTRIBUTE_NORMAL
#define FILE_ATTRIBUTE_NORMAL 0x80          /* the flags, with FILE_FLAG_RANDOM_ACCESS */
#endif
#ifndef FILE_FLAG_RANDOM_ACCESS
#define FILE_FLAG_RANDOM_ACCESS 0x10000000
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)-1)   /* CreateFileA's failure */
#endif

/* GetLastError's codes gsys_fopen and gsys_fread tell apart */
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND 2
#endif
#ifndef ERROR_PATH_NOT_FOUND
#define ERROR_PATH_NOT_FOUND 3
#endif
#ifndef ERROR_TOO_MANY_OPEN_FILES
#define ERROR_TOO_MANY_OPEN_FILES 4
#endif
#ifndef ERROR_INVALID_DRIVE
#define ERROR_INVALID_DRIVE 15
#endif
#ifndef ERROR_NO_MORE_FILES
#define ERROR_NO_MORE_FILES 18
#endif
#ifndef ERROR_SECTOR_NOT_FOUND
#define ERROR_SECTOR_NOT_FOUND 27
#endif
#ifndef ERROR_WRITE_FAULT
#define ERROR_WRITE_FAULT 29
#endif
#ifndef ERROR_READ_FAULT
#define ERROR_READ_FAULT 30
#endif
#ifndef ERROR_HANDLE_EOF
#define ERROR_HANDLE_EOF 38
#endif
#ifndef ERROR_FILE_INVALID
#define ERROR_FILE_INVALID 1006
#endif
#ifndef ERROR_FILE_CORRUPT
#define ERROR_FILE_CORRUPT 1392
#endif

/* SetFilePointer's move methods and failure, in gsys_fseek */
#ifndef FILE_BEGIN
#define FILE_BEGIN 0                        /* for origin 0 */
#endif
#ifndef FILE_CURRENT
#define FILE_CURRENT 1                      /* for origin 2 */
#endif
#ifndef FILE_END
#define FILE_END 2                          /* for origin 1 */
#endif
#ifndef INVALID_SET_FILE_POINTER
#define INVALID_SET_FILE_POINTER 0xffffffff 
#endif

/* Initialises the file lock and table and sets the base directory. */
bool __stdcall gsys_SetupFileSystem(char *base_dir)
{
    uint len;

    InitializeCriticalSection(&gsys_file_lock);
    memset(gsys_files, 0, sizeof(gsys_files));
    /* note: the copy is not bounded: a base directory of 260 characters or more runs on past gsys_file_base_dir,
       and one of 264 or more into gsys_files, the table just cleared */
    strcpy(gsys_file_base_dir, base_dir);
    if (gsys_file_base_dir[0] != '\0') {
        len = strlen(gsys_file_base_dir);
        if (gsys_file_base_dir[len - 1] == '\\') {        /* the trailing separator is cut off */
            len = strlen(gsys_file_base_dir);
            gsys_file_base_dir[len - 1] = '\0';
        }
    }
    gsys_files_initialized = TRUE;
    return TRUE;
}

/* Closes every open file and deletes the file lock. */
bool __cdecl gsys_ExitFileSystem(void)
{
    int i;

    EnterCriticalSection(&gsys_file_lock);
    for (i = 0; i < 8; i++) {
        if (gsys_files[i].used == 1 && gsys_files[i].open == 1)
            CloseHandle(gsys_files[i].handle);
    }
    gsys_files_initialized = FALSE;
    LeaveCriticalSection(&gsys_file_lock);
    DeleteCriticalSection(&gsys_file_lock);
    return TRUE;
}

/* Opens base_dir\name with stdio-like mode letters (r, w, +, b required, v); sets gsys_file_error on failure. */
gsys_file * __stdcall gsys_fopen(char *name, char *mode)
{
    gsys_file *file;
    int i;
    int len;
    uchar write;
    DWORD disposition;
    DWORD access;
    char path[260];

    EnterCriticalSection(&gsys_file_lock);
    gsys_file_error = 0;
    if (_gsys_FindFile(name) != NULL) {
        gsys_file_error = 1;                        /* the name is open already */
        LeaveCriticalSection(&gsys_file_lock);
        return NULL;
    }
    file = _gsys_AllocFile(name);
    if (file == NULL) {
        gsys_file_error = 2;                        /* no free record */
        LeaveCriticalSection(&gsys_file_lock);
        return NULL;
    }
    file->verbose = 0;
    file->binary = 0;
    file->write = 0;
    file->read = 0;
    for (i = 0;; i++) {
        len = (int)strlen(mode);                    /* taken again before every letter */
        if (i >= len)
            break;
        switch (mode[i]) {
        case '+':
            file->write = 1;
            file->read = 1;
            break;
        case 'b':
            file->binary = 1;
            break;
        case 'r':
            file->read = 1;
            break;
        case 'v':
            file->verbose = 1;
            break;
        case 'w':
            file->write = 1;
            break;
        default:
            gsys_file_error = 3;                    /* a letter the mode does not take */
            _gsys_ClearFile(file);
            LeaveCriticalSection(&gsys_file_lock);
            return NULL;
        }
    }
    if (file->binary == 0) {
        gsys_file_error = 3;                        /* no 'b': only binary files are opened */
        _gsys_ClearFile(file);
        LeaveCriticalSection(&gsys_file_lock);
        return NULL;
    }
    /* note: neither the base directory nor the name is bounded against path's 260 bytes */
    sprintf(path, "%s\\%s", gsys_file_base_dir, name);
    write = file->write;
    if (write == 1 && file->read == 0)
        disposition = CREATE_ALWAYS;
    else if (write == 0 && file->read == 1)
        disposition = OPEN_EXISTING;
    else
        disposition = OPEN_ALWAYS;
    if (file->read != 0 && write != 0)
        access = GENERIC_READ | GENERIC_WRITE;
    else
        access = write != 0 ? GENERIC_WRITE : GENERIC_READ;
    file->handle = CreateFileA(path, access, FILE_SHARE_READ, NULL, disposition,
                               FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS, NULL);
    if (file->handle != INVALID_HANDLE_VALUE) {
        file->open = 1;
        LeaveCriticalSection(&gsys_file_lock);
        return file;
    }
    switch (GetLastError()) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:
    case ERROR_INVALID_DRIVE:
        gsys_file_error = 4;
        break;
    case ERROR_TOO_MANY_OPEN_FILES:
    case ERROR_NO_MORE_FILES:
        gsys_file_error = 2;
        break;
    case ERROR_WRITE_FAULT:
        gsys_file_error = 13;
        break;
    case ERROR_SECTOR_NOT_FOUND:
    case ERROR_READ_FAULT:
    case ERROR_FILE_INVALID:
    case ERROR_FILE_CORRUPT:
        gsys_file_error = 9;
        break;
    default:
        gsys_file_error = 0xff;
        break;
    }
    _gsys_ClearFile(file);
    LeaveCriticalSection(&gsys_file_lock);
    return NULL;
}

/* Returns the used file record with this name (case-insensitive), or 0. */
gsys_file * __cdecl _gsys_FindFile(char *name)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (gsys_files[i].used == 1 && _strcmpi(gsys_files[i].name, name) == 0)
            return &gsys_files[i];
    }
    return NULL;
}

/* Takes a free file record and stores the name. */
gsys_file * __cdecl _gsys_AllocFile(char *name)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (gsys_files[i].used == 0) {
            gsys_files[i].used = 1;
            /* note: the copy is not bounded: a name of 256 characters or more runs on into handle */
            strcpy(gsys_files[i].name, name);
            return &gsys_files[i];
        }
    }
    return NULL;
}

/* Zeroes a file record. */
void __cdecl _gsys_ClearFile(gsys_file *file)
{
    memset(file, 0, sizeof(gsys_file));
}

/* Closes a file opened by gsys_fopen. */
bool __stdcall gsys_fclose(gsys_file *file)
{
    gsys_file *found;
    int i;

    EnterCriticalSection(&gsys_file_lock);
    gsys_file_error = 0;
    found = NULL;
    for (i = 0; i < 8; i++) {
        if (file == &gsys_files[i]) {
            found = &gsys_files[i];
            break;
        }
    }
    if (found == NULL) {
        gsys_file_error = 10;                       /* not a record of the table */
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    if (found->open == 0) {
        gsys_file_error = 7;                        /* not open */
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    CloseHandle(found->handle);
    _gsys_ClearFile(found);
    LeaveCriticalSection(&gsys_file_lock);
    return TRUE;
}

/* Seeks a file opened by gsys_fopen and keeps the new position in its record. */
bool __stdcall gsys_fseek(gsys_file *file, long offset, int origin)
{
    gsys_file *found;
    int i;
    DWORD move_method;

    EnterCriticalSection(&gsys_file_lock);
    gsys_file_error = 0;
    found = NULL;
    for (i = 0; i < 8; i++) {
        if (file == &gsys_files[i]) {
            found = &gsys_files[i];
            break;
        }
    }
    if (found == NULL) {
        gsys_file_error = 10;
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    if (found->open == 0) {
        gsys_file_error = 7;
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    if (origin != 0 && origin != 1 && origin != 2) {
        gsys_file_error = 10;                       /* the same code as a file not in the table */
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    /* note: origin 1 seeks from the end and 2 from the current position, the reverse of stdio's SEEK_CUR (1) and
       SEEK_END (2); every call site passes 0 */
    move_method = origin == 0 ? FILE_BEGIN : origin == 1 ? FILE_END : FILE_CURRENT;
    found->pos = SetFilePointer(found->handle, offset, NULL, move_method);
    if (found->pos == INVALID_SET_FILE_POINTER) {
        gsys_file_error = 11;
        LeaveCriticalSection(&gsys_file_lock);
        return FALSE;
    }
    LeaveCriticalSection(&gsys_file_lock);
    return TRUE;
}

/* Reads count items of size bytes; returns the items read. */
uint __stdcall gsys_fread(void *buf, uint size, uint count, gsys_file *file)
{
    gsys_file *found;
    int i;
    DWORD nread;

    EnterCriticalSection(&gsys_file_lock);
    gsys_file_error = 0;
    found = NULL;
    for (i = 0; i < 8; i++) {
        if (file == &gsys_files[i]) {
            found = &gsys_files[i];
            break;
        }
    }
    if (found == NULL) {
        gsys_file_error = 10;
        LeaveCriticalSection(&gsys_file_lock);
        return 0;
    }
    if (found->open == 0) {
        gsys_file_error = 7;
        LeaveCriticalSection(&gsys_file_lock);
        return 0;
    }
    if (!ReadFile(found->handle, buf, count * size, &nread, NULL)) {
        if (nread == 0) {
            gsys_file_error = 8;
            LeaveCriticalSection(&gsys_file_lock);
            return 0;
        }
        gsys_file_error = GetLastError() == ERROR_HANDLE_EOF ? 8 : 9;
    } else if (nread != count * size) {
        gsys_file_error = 8;                        /* a short read */
    }
    found->pos += nread;
    LeaveCriticalSection(&gsys_file_lock);
    return nread / size;
}

/* Returns a file's size. */
uint __stdcall gsys_filelength(gsys_file *file)
{
    gsys_file *found;
    int i;
    DWORD length;

    EnterCriticalSection(&gsys_file_lock);
    gsys_file_error = 0;
    found = NULL;
    for (i = 0; i < 8; i++) {
        if (file == &gsys_files[i]) {
            found = &gsys_files[i];
            break;
        }
    }
    if (found == NULL) {
        gsys_file_error = 10;
        LeaveCriticalSection(&gsys_file_lock);
        return 0;
    }
    if (found->open == 0) {
        gsys_file_error = 7;
        LeaveCriticalSection(&gsys_file_lock);
        return 0;
    }
    length = GetFileSize(found->handle, NULL);
    LeaveCriticalSection(&gsys_file_lock);
    return length;
}

/* Returns whether the file layer is set up (gsys_files_initialized). */
bool __cdecl gsys_IsFileSystemSetup(void)
{
    return gsys_files_initialized;
}
