#include "rs3d_decls.h"

/* bundle.c: INSANE's file bundler, a LecShare module that offers the FILIO service "insane_bundle": files
   packed into BUNDLE.000, BUNDLE.001 and so on are opened by their names as if they were loose.
   bundle_startup loads the directories of the bundles, up to the first it cannot open (50 at most), into
   bundle_list. bundle_open tries a loose file in the unbundled directory, when one is set, then, in a
   read-only mode, those directories (without regard to case, by a hash of the name; the stored names are
   xor-coded with the directory's key), and last the FILIO provider it is chained to, stdio. A bundle's file
   is opened when it is first read from, one at a time, and the user is asked for the disk where it is not
   found. */

#ifndef BUNDLE_C_FILE
#define BUNDLE_C_FILE "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Bundle.c" /* the file name the memory calls pass */
#endif

/* The big-endian 32-bit number in the four bytes at p, as a bundle file's header stores its fields: each byte read
   zero-extended, the result unsigned. */
#ifndef BUNDLE_BE32
#define BUNDLE_BE32(p) (((uint)(uchar)(p)[0] << 24) | ((uint)(uchar)(p)[1] << 16) | ((uint)(uchar)(p)[2] << 8) \
                        | (uint)(uchar)(p)[3])
#endif

#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* bundle_config's options: each but the last of a list, BUNDLE_CONFIG_END, is followed by its value. */
#ifndef BUNDLE_CONFIG_END
#define BUNDLE_CONFIG_END 0
#endif
#ifndef BUNDLE_CONFIG_NAME_FORMAT
#define BUNDLE_CONFIG_NAME_FORMAT 1
#endif
#ifndef BUNDLE_CONFIG_ROOT_DIR
#define BUNDLE_CONFIG_ROOT_DIR 2
#endif
#ifndef BUNDLE_CONFIG_LOG_PATH
#define BUNDLE_CONFIG_LOG_PATH 3
#endif
#ifndef BUNDLE_CONFIG_DISK_PROMPT
#define BUNDLE_CONFIG_DISK_PROMPT 4
#endif
#ifndef BUNDLE_CONFIG_UNBUNDLED_DIR
#define BUNDLE_CONFIG_UNBUNDLED_DIR 5
#endif
#ifndef BUNDLE_CONFIG_SEARCH_PATH
#define BUNDLE_CONFIG_SEARCH_PATH 6
#endif

/* The default disk-prompt hook: prints "Please insert Disk #%d.  (R)etry (F)ail." with disk + 1 and waits for a key; 1 (give up) for 'f', else 0 (try again). */
int __cdecl bundle_prompt_disk(int disk, int retry)
{
    printf("Please insert Disk #%d.  (R)etry (F)ail.\n", disk + 1);
    /* note: only a lower-case 'f' gives up; the 'F' the prompt shows retries like any other key */
    return _getch() == 'f';
}

/* Keeps the module manager's service table and config, empties the search paths (one in use: the current directory) and registers the LECMODULE, DEBUG and FILIO interfaces. */
int __cdecl bundle_register(LecShare_ServiceTable *lecshare, char *config)
{
    int i;

    bundle_lecshare = lecshare;
    bundle_module_config = config;
    for (i = 0; i < 5; i++)
        bundle_search_paths[i][0] = '\0';
    bundle_num_search_paths = 1;
    /* note: the table's own Register slot holds stdio_register, not this function; LecShare calls the other three
       slots only */
    bundle_lecshare->Register("LECMODULE=insane_bundle", &bundle_lecmodule_interface);
    bundle_lecshare->Register("DEBUG=insane_bundle", &bundle_debug_interface);
    bundle_lecshare->Register("FILIO=insane_bundle", &bundle_interface);
    return 0;
}

/* Reads 0-terminated option/value pairs: 1 the bundle name template, 2, 3 and 5 paths, 4 the disk prompt callback, 6 one more search path; 0, or -1 at an unknown option. */
int __cdecl bundle_config(int option, ...)
{
    va_list ap;

    va_start(ap, option);
    while (option != BUNDLE_CONFIG_END) {
        switch (option) { /* the cases in the order the code lays them out */
        case BUNDLE_CONFIG_SEARCH_PATH: /* one more search path */
            /* note: nothing tests the count against the five entries of bundle_search_paths */
            strcpy(bundle_search_paths[bundle_num_search_paths++], va_arg(ap, char *));
            break;
        case BUNDLE_CONFIG_ROOT_DIR: /* the directory bundle_open puts before a name that is not absolute */
            strcpy(bundle_root_dir, va_arg(ap, char *));
            break;
        case BUNDLE_CONFIG_NAME_FORMAT: /* the bundle files' name template */
            strcpy(bundle_name_format, va_arg(ap, char *));
            break;
        case BUNDLE_CONFIG_LOG_PATH: /* the file that logs every name looked up in the bundles */
            strcpy(bundle_log_path, va_arg(ap, char *));
            break;
        case BUNDLE_CONFIG_DISK_PROMPT: /* the disk-prompt hook */
            bundle_disk_prompt = va_arg(ap, bundle_prompt_cb);
            break;
        case BUNDLE_CONFIG_UNBUNDLED_DIR: /* the directory of loose files tried before the bundles */
            strcpy(bundle_unbundled_dir, va_arg(ap, char *));
            break;
        default:
            return -1; /* note: without the va_end of the normal end */
        }
        option = va_arg(ap, int);
    }
    va_end(ap);
    return 0;
}

/* Withdraws the module's FILIO, DEBUG and LECMODULE registrations. */
void __cdecl bundle_unregister(void)
{
    bundle_lecshare->Unregister("FILIO=insane_bundle");
    bundle_lecshare->Unregister("DEBUG=insane_bundle");
    bundle_lecshare->Unregister("LECMODULE=insane_bundle");
}

/* Subscribes to the FILIO, MEMORY and VIRTHERC services, loads the directory of each bundle file from BUNDLE.000 up to the first one that cannot be opened, 50 at most, into the bundle list and opens the log file when one is set; 0, or -1 when FILIO or MEMORY is missing. */
int __cdecl bundle_startup(void)
{
    void *file;
    char name[200];
    bundle_node *node;
    int num;
    uchar file_header[16];
    uint size;

    bundle_filio = bundle_lecshare->Subscribe("FILIO.chainto", bundle_module_config);
    bundle_memory = bundle_lecshare->Subscribe("MEMORY.buffers", bundle_module_config);
    bundle_virtherc = bundle_lecshare->Subscribe("VIRTHERC.debug", bundle_module_config);
    if (bundle_filio == NULL) {
        bundle_lecshare->Printf("Bundle Module: Cannot allocate filio services.");
        return -1;
    }
    if (bundle_memory == NULL) {
        bundle_lecshare->Printf("Bundle Module: Cannot allocate memory services.");
        return -1;
    }
    list_init(&bundle_list);
    for (num = 0; num < 50; num++) {
        sprintf(name, bundle_name_format, num);
        file = bundle_filio->open(name, "rb");
        if (file != NULL) {
            bundle_filio->read(file, file_header, 16);
            if (BUNDLE_BE32(file_header) == 0x42554e44) { /* "BUND" */
                /* the directory's size, from the header's fourth field; the node, the directory and its tables
                   are one block */
                size = BUNDLE_BE32(file_header + 12);
                node = bundle_memory->alloc(size + sizeof(bundle_node), BUNDLE_C_FILE, 278);
                if (node != NULL) {
                    bundle_filio->read(file, node + 1, size);
                    list_insert(node, &bundle_list.head, 1);
                    node->number = num;
                    strcpy(node->name, name);
                    node->dir = (bundle_dir_header *)(node + 1);
                    node->slots = (ushort *)(node->dir + 1);
                    node->entries = (bundle_dir_entry *)(node->slots + node->dir->hash_size);
                    node->data_offset = size + 24;
                    node->hash_mask = (ushort)(node->dir->hash_size - 1);
                    node->file = NULL;
                    node->file_pos = -1;
                } else {
                    bundle_lecshare->Printf("Bundle Module: Cannot allocate memory for Bundle Header.");
                }
            } else {
                bundle_lecshare->Printf("Bundle Module: Invalid Bundle file found.");
            }
            bundle_filio->close(file);
        } else {
            break;
        }
    }
    if (bundle_log_path[0] != '\0')
        bundle_log_file = bundle_filio->open(bundle_log_path, "wt");
    return 0;
}

/* LecShare Shutdown slot of the bundle module: closes the log file, frees the bundle list and unsubscribes its services. */
void __cdecl bundle_shutdown(void)
{
    bundle_node *node;

    if (bundle_log_file != NULL) {
        bundle_filio->close(bundle_log_file);
        bundle_log_file = NULL;
    }
    while (bundle_list.head.next != &bundle_list.tail) {
        node = bundle_list.head.next;
        list_remove(node);
        if (node != NULL)
            bundle_memory->free(node, BUNDLE_C_FILE, 345);
        node = NULL; /* a dead store: the free's clear of the pointer */
    }
    bundle_lecshare->Unsubscribe(bundle_filio);
    bundle_lecshare->Unsubscribe(bundle_memory);
    if (bundle_virtherc != NULL)
        bundle_lecshare->Unsubscribe(bundle_virtherc);
}

/* Opens BUNDLE.000 to BUNDLE.009 and returns the number of the last whose BUND chunk is more than 100 bytes longer than its BNHD directory, a file that holds data and not only its index; -1 when none does. */
int __cdecl bundle_find_full_bundle(void)
{
    void *file;
    char buf[52];
    int num;
    int found_num;

    found_num = -1;
    for (num = 0; num < 10; num++) {
        sprintf(buf, bundle_name_format, num);
        file = bundle_filio->open(buf, "rb");
        if (file != NULL) {
            bundle_filio->read(file, buf, 16); /* the file's header, over its name */
            if (BUNDLE_BE32(buf + 4) > BUNDLE_BE32(buf + 12) + 100)
                found_num = num;
            bundle_filio->close(file);
        }
    }
    return found_num;
}

/* FILIO slot 0 of insane_bundle: a handle for a name, first a loose file in the unbundled directory, then (read-only modes) a member of a loaded bundle, else the chained FILIO's file; $PRE_DISK_SWAP$ closes every bundle's file instead. */
/* note: the code reads hash and bundle before it sets either (the "Looking for file" message), which the strict
   build's check of a local used before it is set (C4700) rejects; it is off for this function alone, and the
   function has no other such read (built without the pragma, the two reads on that line are its only errors) */
#pragma warning(push)
#pragma warning(disable: 4700)
void * __cdecl bundle_open(char *name, char *mode)
{
    bundle_node *entry;
    uint hash;
    int j;
    int pass;
    bundle_node *bundle;
    bundle_handle *handle;
    int i;
    int full_num;
    char path[204];
    char *filename;
    char coded_name[204];
    char unbundled_path[200];

    full_num = -1;
    if (strcmp(name, "$PRE_DISK_SWAP$") == 0) {
        /* closes every bundle's file, before the disk is changed */
        for (entry = bundle_list.tail.prev; &entry->link != &bundle_list.head; entry = entry->link.prev) {
            if (entry->file != NULL) {
                bundle_filio->close(entry->file);
                entry->file = NULL;
            }
        }
        if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
            bundle_virtherc->printf("Closing all bundles\n");
        return NULL;
    }
    handle = bundle_memory->alloc(sizeof(bundle_handle), BUNDLE_C_FILE, 458);
    if (handle == NULL) {
        if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
            bundle_virtherc->printf("Bundler Memory Alloc fail");
        return NULL;
    }
    handle->file = NULL;
    if (bundle_unbundled_dir[0] != '\0') {
        /* the name after the root directory (unless it starts with a backslash or a drive), its doubled
           backslashes made single, its terminator copied too */
        if (*name != '\\' && name[1] != ':')
            strcpy(path, bundle_root_dir);
        else
            path[0] = '\0';
        for (i = 0, j = strlen(path); ; i++) {
            if (name[i] != '\\' || name[i + 1] != '\\') {
                path[j] = name[i];
                j++;
            }
            if (name[i] == '\0')
                break;
        }
        filename = path + (path[1] == ':' ? 2 : 0); /* past a drive */
        strcpy(unbundled_path, bundle_unbundled_dir);
        strcat(unbundled_path, filename);
        handle->file = bundle_filio->open(unbundled_path, mode);
        if (handle->file != NULL) {
            if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
                bundle_virtherc->printf("Open Unbundled '%s': %s\n", mode, name);
            return handle;
        }
    }
    if (bundle_list.tail.prev != &bundle_list.head
        && (*mode == 'r' || *mode == 'R') && mode[1] != '+' && (mode[1] == '\0' || mode[2] != '+')) {
        /* a read-only mode: the name is looked up in the bundles, built as above */
        if (*name != '\\' && name[1] != ':')
            strcpy(path, bundle_root_dir);
        else
            path[0] = '\0';
        for (i = 0, j = strlen(path); ; i++) {
            if (name[i] != '\\' || name[i + 1] != '\\') {
                path[j] = name[i];
                j++;
            }
            if (name[i] == '\0')
                break;
        }
        filename = path + (path[1] == ':' ? 2 : 0);
        /* note: hash and bundle are read here before either is set: the message prints what their frame slots
           hold, and reads hash_mask through a pointer no statement has set */
        if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
            bundle_virtherc->printf("Looking for file '%s' Hash=%hx\n", filename, hash & bundle->hash_mask);
        if (bundle_log_file != NULL) {
            bundle_filio->write(bundle_log_file, filename, strlen(filename));
            bundle_filio->write(bundle_log_file, "\n", strlen("\n"));
        }
        if (bundle_list.tail.prev != &bundle_list.head)
            hash = bundle_hash_name(filename, ((bundle_node *)bundle_list.tail.prev)->dir);
        /* is any bundle's file open? */
        for (bundle = bundle_list.tail.prev; &bundle->link != &bundle_list.head; bundle = bundle->link.prev) {
            if (bundle->file != NULL)
                break;
        }
        if (&bundle->link == &bundle_list.head)
            full_num = bundle_find_full_bundle();
        /* pass 0 the bundles whose file is open, pass 1 the full bundle, pass 2 the others */
        for (pass = 0; pass < 3; pass++) {
            for (bundle = bundle_list.tail.prev; &bundle->link != &bundle_list.head; bundle = bundle->link.prev) {
                if ((pass == 0 && bundle->file != NULL)
                    || (pass == 1 && bundle->file == NULL && bundle->number == full_num)
                    || (pass == 2 && bundle->file == NULL && bundle->number != full_num)) {
                    /* the name as the directory stores it: upper case, each character xor-ed with the key, the
                       terminator too */
                    for (j = 0; ; j++) {
                        coded_name[j] = (char)(toupper(filename[j]) ^ bundle->dir->xor_key);
                        if (filename[j] == '\0')
                            break;
                    }
                    for (i = bundle->slots != NULL ? bundle->slots[hash & bundle->hash_mask] : 0;
                         i < bundle->dir->count; i++) {
                        for (j = 0; coded_name[j] != bundle->dir->xor_key
                                    && bundle->entries[i].name[j] != bundle->dir->xor_key
                                    && bundle->entries[i].name[j] == coded_name[j]; j++)
                            ;
                        if (coded_name[j] == bundle->dir->xor_key
                            && bundle->entries[i].name[j] == bundle->dir->xor_key) {
                            handle->pos = 0;
                            handle->bundle = bundle;
                            handle->entry = &bundle->entries[i];
                            return handle;
                        }
                    }
                }
            }
        }
    }
    handle->file = bundle_filio->open(name, mode);
    if (handle->file != NULL) {
        if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
            bundle_virtherc->printf("Open Unbundled '%s': %s\n", mode, name);
        return handle;
    }
    if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
        bundle_virtherc->printf("Cannot find '%s': %s\n", mode, name);
    if (handle != NULL)
        bundle_memory->free(handle, BUNDLE_C_FILE, 659);
    handle = NULL; /* a dead store: the free's clear of the pointer */
    return NULL;
}
#pragma warning(pop)

/* The directory hash of a file name, case-blind: version 0 sums the upper-cased characters onto the length; later versions xor h = h * 37 + c (from 0xabcd) into it. */
uint __cdecl bundle_hash_name(char *name, bundle_dir_header *dir)
{
    uint hash;
    int i;
    int c;
    int j;
    uint h;

    hash = strlen(name);
    if (dir->version == 0) {
        for (i = 0; name[i] != '\0'; i++)
            hash += toupper(name[i]);
    } else {
        h = 0xabcd;
        for (j = 0; name[j] != '\0'; j++) {
            c = toupper(name[j]);
            h = h * 37 + c;
            hash ^= h;
        }
    }
    return hash;
}

/* FILIO slot 1 of insane_bundle: closes the chained file if the handle owns one and frees the handle. */
void __cdecl bundle_close(void *file)
{
    bundle_handle *handle = file;

    /* note: the handle is read before the test for a null handle below */
    if (handle->file != NULL)
        bundle_filio->close(handle->file);
    if (handle != NULL)
        bundle_memory->free(handle, BUNDLE_C_FILE, 684);
    handle = NULL; /* a dead store: the free's clear of the pointer */
}

/* FILIO slot 2 of insane_bundle: reads from the member's range of its bundle's file (opening the bundle on demand), or from a plain chained file. */
int __cdecl bundle_read(void *file, void *buf, int count)
{
    bundle_handle *handle = file;

    if (handle->file != NULL)
        return bundle_filio->read(handle->file, buf, count);
    if (handle->pos + count > handle->entry->size)
        count = handle->entry->size - handle->pos;
    if (count <= 0)
        return 0;
    if (handle->bundle->file == NULL && bundle_open_bundle(handle->bundle) != 0)
        return 0;
    if (handle->bundle->file_pos != handle->bundle->data_offset + handle->entry->offset + handle->pos) {
        handle->bundle->file_pos = handle->bundle->data_offset + handle->entry->offset + handle->pos;
        bundle_filio->seek(handle->bundle->file, handle->bundle->file_pos, SEEK_SET); /* 0: from the start */
    }
    count = bundle_filio->read(handle->bundle->file, buf, count);
    handle->bundle->file_pos += count;
    handle->pos += count;
    return count;
}

/* FILIO slot 3 of insane_bundle: the chained write for plain files, 0 for bundle members. */
int __cdecl bundle_write(void *file, void *buf, int count)
{
    bundle_handle *handle = file;

    if (handle->file != NULL)
        return bundle_filio->write(handle->file, buf, count);
    return 0;
}

/* FILIO slot 4 of insane_bundle: the chained tell, or the member position. */
int __cdecl bundle_tell(void *file)
{
    bundle_handle *handle = file;

    if (handle->file != NULL)
        return bundle_filio->tell(handle->file);
    return handle->pos;
}

/* FILIO slot 5 of insane_bundle: the chained seek, or moves the member position (whence 0/1/2), held inside the member. */
void __cdecl bundle_seek(void *file, int offset, int whence)
{
    bundle_handle *handle = file;

    if (handle->file != NULL) {
        bundle_filio->seek(handle->file, offset, whence);
    } else {
        switch (whence) {
        case SEEK_SET: /* from the start */
            handle->pos = offset;
            break;
        case SEEK_CUR: /* from the position */
            handle->pos += offset;
            break;
        case SEEK_END: /* from the end */
            handle->pos = handle->entry->size + offset;
            break;
        }
        if (handle->pos < 0)
            handle->pos = 0;
        if (handle->pos > handle->entry->size)
            handle->pos = handle->entry->size;
    }
}

/* FILIO slot 6 of insane_bundle: the chained flush for plain files. */
void __cdecl bundle_flush(void *file)
{
    bundle_handle *handle = file;

    if (handle->file != NULL)
        bundle_filio->flush(handle->file);
}

/* DEBUG interface slot 0 of bundle: its three describing texts by index, "" for any other. */
char * __cdecl bundle_debug_info(int index)
{
    switch (index) {
    case 0:
        return "File Bundler";
    case 1:
        return "Insane File-bundler Debug.";
    case 2:
        return "The debugging interface for the Insance file-bundling system.";
    default:
        return "";
    }
}

/* DEBUG interface slot 1 of bundle: sets the debug flags. */
void __cdecl bundle_debug_setflags(uint flags)
{
    bundle_debug_flags = flags;
}

/* DEBUG interface slot 2 of bundle: returns the debug flags. */
uint __cdecl bundle_debug_getflags(void)
{
    return bundle_debug_flags;
}

/* Opens the file of a bundle that has none (closing every other bundle's file first), trying each search path in turn and asking the disk-prompt hook to try again when none holds it with its data; 0 once it has an open file, -1 when the user gives up. */
int __cdecl bundle_open_bundle(bundle_node *bundle)
{
    int attempt;
    bundle_node *entry;
    int path_index;
    char filename[264];

    attempt = 0;
    if (bundle->file == NULL) {
        for (entry = bundle_list.tail.prev; &entry->link != &bundle_list.head; entry = entry->link.prev) {
            if (entry->file != NULL) {
                bundle_filio->close(entry->file);
                entry->file = NULL;
            }
        }
        do {
            for (path_index = 0; path_index < bundle_num_search_paths; path_index++) {
                sprintf(filename, "%s%s", bundle_search_paths[path_index], bundle->name);
                bundle->file = bundle_filio->open(filename, "rb");
                if (bundle->file != NULL) {
                    if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
                        bundle_virtherc->printf("Opening bundle %s\n", filename);
                    bundle_filio->seek(bundle->file, 0, SEEK_END); /* 2: from the end */
                    bundle->file_pos = bundle_filio->tell(bundle->file);
                    if (bundle->file_pos > bundle->data_offset)
                        return 0;
                    bundle_filio->close(bundle->file);
                    bundle->file = NULL;
                }
            }
            if (bundle_virtherc != NULL && (bundle_debug_flags & 0x80000) != 0)
                bundle_virtherc->printf("Failed Opening bundle %s", bundle->name);
        } while (bundle_disk_prompt(bundle->number, attempt++) == 0);
        return -1;
    }
    return 0;
}
