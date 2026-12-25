#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* directory: INSANE's directory module, a LecShare module that offers the DIRECTORY service: listing a
   directory's names, the current directory, parents, relative paths and drives, and renaming and deleting
   files. The file dialog of the gui uses it (gui_get_file, gui_file_list), and the front end deletes files
   with it. A directory's path ends in a backslash here. The functions that open a file and read its time are
   used by nothing. */

/* The platform's values the code passes and compares, as the platform documents them. */
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)-1)   /* what FindFirstFileA returns when it finds nothing */
#endif
#ifndef FILE_ATTRIBUTE_DIRECTORY
#define FILE_ATTRIBUTE_DIRECTORY 0x10       /* the bit of dwFileAttributes that marks a directory */
#endif
#ifndef GENERIC_READ
#define GENERIC_READ 0x80000000             /* CreateFileA's access */
#endif
#ifndef FILE_SHARE_READ
#define FILE_SHARE_READ 0x1                 /* CreateFileA's sharing */
#endif
#ifndef OPEN_EXISTING
#define OPEN_EXISTING 3                     /* CreateFileA's disposition */
#endif
#ifndef FILE_ATTRIBUTE_NORMAL
#define FILE_ATTRIBUTE_NORMAL 0x80          /* CreateFileA's attributes */
#endif
#ifndef DRIVE_REMOVABLE
#define DRIVE_REMOVABLE 2                   /* GetDriveTypeA's results, from here to DRIVE_CDROM */
#endif
#ifndef DRIVE_FIXED
#define DRIVE_FIXED 3
#endif
#ifndef DRIVE_REMOTE
#define DRIVE_REMOTE 4
#endif
#ifndef DRIVE_CDROM
#define DRIVE_CDROM 5
#endif

/* What directory_list leaves out. */
#ifndef DIRECTORY_SKIP_DIRS
#define DIRECTORY_SKIP_DIRS 0x1
#endif
#ifndef DIRECTORY_SKIP_FILES
#define DIRECTORY_SKIP_FILES 0x2
#endif

/* Stores the LecShare service table and config string and registers the insane_directory module's interfaces. */
int __cdecl directory_register(LecShare_ServiceTable *lecshare, char *config)
{
    directory_lecshare = lecshare;
    directory_module_config = config;
    directory_lecshare->Register("LECMODULE=insane_directory", &directory_lecmodule_interface);
    directory_lecshare->Register("DIRECTORY=insane_directory", &directory_interface);
    return 0;
}

/* Unregisters the two interfaces directory_register registered, the DIRECTORY one first. */
void __cdecl directory_unregister(void)
{
    directory_lecshare->Unregister("DIRECTORY=insane_directory");
    directory_lecshare->Unregister("LECMODULE=insane_directory");
}

/* Subscribes the FILE service and reports it missing; 0 or -1. Nothing in the module calls the service: it is only
   handed back by directory_shutdown. */
int __cdecl directory_startup(void)
{
    directory_file = directory_lecshare->Subscribe("FILE.io", directory_module_config);
    if (directory_file == NULL) {
        directory_lecshare->Printf("Directory Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Hands the file service directory_startup subscribed back to the module manager. */
void __cdecl directory_shutdown(void)
{
    directory_lecshare->Unsubscribe(directory_file);
}

/* Makes drive the current drive and reports success unconditionally. */
void __cdecl directory_set_drive(int drive, int *result)
{
    _chdrive(drive);
    *result = 1;   /* note: whatever _chdrive returned */
}

/* Writes the current drive number through its out-parameter. */
void __cdecl directory_get_drive(int *drive)
{
    *drive = _getdrive();
}

/* DIRECTORY slot 5: non-zero when FindFirstFileA finds name. */
int __cdecl directory_exists(char *name)
{
    _WIN32_FIND_DATAA find_data;

    /* note: the search handle FindFirstFileA opens is never closed */
    return FindFirstFileA(name, &find_data) != INVALID_HANDLE_VALUE;
}

/* DIRECTORY slot 6: renames a file. */
void __cdecl directory_rename(char *old_name, char *new_name)
{
    rename(old_name, new_name);
}

/* DIRECTORY slot 7: deletes a file. */
void __cdecl directory_remove(char *name)
{
    remove(name);
}

/* DIRECTORY slot 0: lists the directory names, then the file names, matching dir+pattern into 64-byte entries;
   returns the count. */
int __cdecl directory_list(char *dir, char *names, int max_names, char *pattern, uint flags)
{
    int count;
    _WIN32_FIND_DATAA find_data;
    HANDLE find_handle;
    char search_path[268];

    count = 0;
    sprintf(search_path, "%s%s", dir, pattern);
    if (!(flags & DIRECTORY_SKIP_DIRS)) {   /* the directories, but for those whose name starts with '.' */
        find_handle = FindFirstFileA(search_path, &find_data);
        if (find_handle != INVALID_HANDLE_VALUE) {
            /* note: one entry is copied before count is first compared with max_names */
            do {
                if ((find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    && (unsigned char)find_data.cFileName[0] != '.')
                    strncpy(names + count++ * 64, find_data.cFileName, 64);
            } while (FindNextFileA(find_handle, &find_data) && count < max_names);
        }
    }
    if (!(flags & DIRECTORY_SKIP_FILES) && count < max_names) {
        /* note: the first search's handle is overwritten without being closed, and this one is not closed either */
        find_handle = FindFirstFileA(search_path, &find_data);
        if (find_handle != INVALID_HANDLE_VALUE) {
            do {
                if (!(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                    strncpy(names + count++ * 64, find_data.cFileName, 64);
            } while (FindNextFileA(find_handle, &find_data) && count < max_names);
        }
    }
    return count;
}

/* DIRECTORY slot 1: the current directory with a trailing backslash; non-zero on failure. */
int __cdecl directory_get_cwd(char *buf, int maxlen)
{
    int len;
    int failed;

    failed = !_getcwd(buf, maxlen);
    if (!failed) {
        len = strlen(buf);
        if (len != 0 && len < maxlen && buf[len - 1] != ':' && buf[len - 1] != '\\' && buf[len - 1] != '/')
            strcat(buf, "\\");   /* note: with len == maxlen - 1 this writes one byte past maxlen */
    }
    return failed;
}

/* DIRECTORY slot 2: copies path, which has to end in a backslash, without its last component and with the backslash
   before that; 0. For a drive's root ("C:\"), a path of fewer than three characters or one without the backslash at
   its end it returns -1 and leaves dest alone. */
int __cdecl directory_get_parent(char *dest, char *path)
{
    int len;

    len = strlen(path);
    if (len >= 3 && path[len - 2] != ':' && path[len - 1] == '\\') {
        do {
            len--;
        } while (len != 0 && path[len - 1] != '\\' && path[len - 1] != ':');
        strncpy(dest, path, len);
        dest[len] = '\0';
        return 0;
    }
    return -1;
}

/* DIRECTORY slot 3: builds a full directory path from base and a relative or drive path, resolving "." and "..". */
int __cdecl directory_resolve(char *dest, char *base, char *path, int maxlen)
{
    char *end;
    int set_result;
    int old_drive;
    int drive_letter;

    if (strlen(path) >= 2 && path[1] == ':') {
        /* a drive path: start from that drive's current directory */
        directory_get_drive(&old_drive);
        if (path[0] >= 'a' && path[0] <= 'z')
            drive_letter = path[0] - ('a' - 'A');
        else
            drive_letter = path[0];
        directory_set_drive(drive_letter - ('A' - 1), &set_result);   /* drive numbers count 'A' as 1 */
        directory_get_cwd(dest, maxlen);
        directory_set_drive(old_drive, &set_result);
        path += 2;
    } else if (dest != base) {
        strcpy(dest, base);
    }
    if (path[0] == '\\' && path[1] != '\\') {
        /* from the root: note: dest is taken to start with a drive's "X:" */
        dest[2] = '\\';
        dest[3] = '\0';
        path++;
    }
    while (*path != '\0') {
        for (end = path; *end != '\0' && *end != '\\'; end++)
            ;
        if (path[0] == '.' && path[1] == '.') {
            directory_get_parent(dest, dest);
        } else if (path[0] != '.') {
            strncat(dest, path, end - path);
            strcat(dest, "\\");
        }
        if (*end != '\0')
            path = end + 1;
        else
            break;
    }
    return 0;   /* note: always 0; maxlen bounds only the drive's current directory */
}

/* DIRECTORY slot 4: lists the drives for which GetDriveTypeA returns 2, 3, 4 or 5, each as "X:" in a 30-byte
   entry, at most max_drives of them; returns the count. */
int __cdecl directory_get_drives(char *drives, int max_drives, int unused3)
{
    UINT drive_type;
    int count;
    int letter;
    char root[4];

    /* note: the frame holds 40 bytes between letter and root that no instruction reads or writes */
    count = 0;
    for (letter = 'A'; letter <= 'Z'; letter++) {
        sprintf(root, "%c:\\", letter);
        drive_type = GetDriveTypeA(root);
        if ((drive_type == DRIVE_FIXED || drive_type == DRIVE_REMOTE || drive_type == DRIVE_CDROM
             || drive_type == DRIVE_REMOVABLE)
            && count < max_drives) {
            drives[count * 30] = (char)letter;
            drives[count * 30 + 1] = ':';
            drives[count * 30 + 2] = '\0';
            count++;
        }
    }
    return count;
}

/* Opens name for reading and returns its handle through the third argument; non-zero when the handle came back
   null. */
int __cdecl directory_open_file(char *name, int unused2, HANDLE *file)
{
    *file = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    /* note: CreateFileA fails with INVALID_HANDLE_VALUE, not NULL, so this test never sees a failure */
    if (*file != NULL)
        return 0;
    return 1;
}

/* Closes a file handle; returns CloseHandle's result. */
BOOL __cdecl directory_close_file(HANDLE file)
{
    return CloseHandle(file);
}

/* Returns a file's last-write time as a DOS date and time pair; the result is GetFileTime's, not the conversion's. Unreferenced in this build. */
BOOL __cdecl directory_get_file_time(HANDLE file, LPWORD dos_date, LPWORD dos_time)
{
    _FILETIME write_time;
    _FILETIME creation_time;
    _FILETIME access_time;
    BOOL ok;

    ok = GetFileTime(file, &creation_time, &access_time, &write_time);
    /* note: the conversion runs whether GetFileTime succeeded or not (on a write_time it never set, when it failed),
       and its own result is dropped: the function returns GetFileTime's */
    FileTimeToDosDateTime(&write_time, dos_date, dos_time);
    return ok;
}
