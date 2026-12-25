#include "rs3d_decls.h"

/* readauto.c: INSANE's image reader for any format the program knows, a LecShare module. It asks the other
   READANIM modules in turn, first by the file's name and then by its contents, and passes every later call
   on to the first that recognizes the file. The front end starts LecShare with this reader as the default,
   so its graphics and the font pages of pageres.c are read through it. The numbered sequences are here too:
   a file whose name has a number of three digits or more before the extension is the first frame of an
   animation, and the file with the next number is the next frame. */

#ifndef READAUTO_C_FILE
#define READAUTO_C_FILE "F:\\btm\\INSANE\\source\\image\\Readauto.c" /* the file the memory service's calls name */
#endif

/* readanim_services.Info: a reader's file extension of rank n is asked for as 100 + n */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* Register slot of the insane_readauto module: keeps the LecShare table and the config, and registers the module
   and its READANIM=insane_auto reader table. */
int __cdecl img_readauto_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readauto_lecshare = lecshare;
    img_readauto_module_config = config;
    img_readauto_lecshare->Register("LECMODULE=insane_readauto", &img_readauto_lecmodule_interface);
    img_readauto_lecshare->Register("READANIM=insane_auto", &img_readauto_interface);
    return 0;
}

/* Unregister slot: unregisters the reader table and the module, in the reverse of img_readauto_Register's order. */
void __cdecl img_readauto_Unregister(void)
{
    img_readauto_lecshare->Unregister("READANIM=insane_auto");
    img_readauto_lecshare->Unregister("LECMODULE=insane_readauto");
}

/* Startup slot: subscribes the memory and file services; -1, with a message, when either is missing. */
int __cdecl img_readauto_Startup(void)
{
    img_readauto_memory = img_readauto_lecshare->Subscribe("MEMORY.workspace", img_readauto_module_config);
    img_readauto_file = img_readauto_lecshare->Subscribe("FILE.io", img_readauto_module_config);
    if (img_readauto_memory == NULL) {
        img_readauto_lecshare->Printf("ReadAuto Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readauto_file == NULL) {
        img_readauto_lecshare->Printf("ReadAuto Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Shutdown slot of the insane_readauto module: unsubscribes the memory and file services that img_readauto_Startup
   subscribed. */
void __cdecl img_readauto_Shutdown(void)
{
    img_readauto_lecshare->Unsubscribe(img_readauto_memory);
    img_readauto_lecshare->Unsubscribe(img_readauto_file);
}

/* Returns the reader's name, descriptions or extension list by index: 0-2 its texts, 100-119 the extension of that
   rank among every other published READANIM reader's, "" otherwise. */
char * __cdecl img_readauto_Info(int what)
{
    readanim_services *reader;
    int count;
    char *ext;
    char *entry;
    int index;
    int ext_index;

    switch (what) {
    case 0:
        return "Auto Reader";
    case 1:
        return "Reads an animation file automatically using published modules.";
    case 2:
        return "This module searches the system for all published READANIM modules and queries them in sequence "
               "from earliest to latest to see if any of them are compatible with a given file.  The check is first "
               "done using filenames only.  If none are found to match, data-level comparisons are done.";
    }
    if (what >= READANIM_INFO_EXTENSION && what < READANIM_INFO_EXTENSION + 20) {
        count = img_readauto_lecshare->GetNumEntries("READANIM");
        for (index = 0; index < count && what >= READANIM_INFO_EXTENSION; index++) {
            entry = img_readauto_lecshare->GetEntry("READANIM", index);
            if (entry != NULL) {
                reader = img_readauto_lecshare->Subscribe("READANIM.chainto", entry);
                if (reader != NULL) {
                    if (reader != &img_readauto_interface) {
                        /* each extension the reader lists counts one down; stop at its first empty one */
                        ext_index = 0;
                        do {
                            ext = reader->Info(ext_index + READANIM_INFO_EXTENSION);
                            ext_index++;
                            if (ext != NULL && *ext != '\0')
                                what--;
                        } while (ext != NULL && *ext != '\0' && what >= READANIM_INFO_EXTENSION);
                    }
                    img_readauto_lecshare->Unsubscribe(reader);
                }
            }
        }
        /* note: ext is set whenever what has dropped below 100, so this never returns it unset */
        if (what < READANIM_INFO_EXTENSION)
            return ext;
    }
    return "";
}

/* Empty implementation of the Recognize slot of the READANIM=insane_auto table, returns 0. */
int __cdecl img_readauto_Recognize(char *filename, int pass)
{
    return 0;
}

/* Reads one image file into a bitmap and a palette (Open, GetFrame, Close). */
int __cdecl img_readauto_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_readauto_Open(&handle, filename);
    if (err == 0) {
        err = img_readauto_GetFrame(handle, bitmap, palette);
        img_readauto_Close(&handle);
        return err;
    }
    return err;
}

/* Opens a file through the first other published READANIM reader that recognizes it, by its name in pass 0 and by
   its data in pass 1; the handle carries that reader and the reader's own handle. */
int __cdecl img_readauto_Open(void **handle, char *filename)
{
    int entry_count;
    img_readauto_handle *work;
    char *config;
    int entry_index;
    int pass;
    int err;

    work = img_readauto_memory->alloc(sizeof(img_readauto_handle), READAUTO_C_FILE, 251);
    err = (work != NULL) ? 0 : -1;
    if (err != 0)
        return err;
    entry_count = img_readauto_lecshare->GetNumEntries("READANIM");
    for (pass = 0; pass < 2; pass++) {
        for (entry_index = 0; entry_index < entry_count; entry_index++) {
            config = img_readauto_lecshare->GetEntry("READANIM", entry_index);
            if (config != NULL) {
                work->reader = img_readauto_lecshare->Subscribe("READANIM.chainto", config);
                if (work->reader != NULL) {
                    if (work->reader != &img_readauto_interface) {
                        switch (work->reader->Recognize(filename, pass)) {
                        case 0:
                            break;
                        default:
                            goto open_reader; /* out of both loops, past the failure path below */
                        }
                    }
                    img_readauto_lecshare->Unsubscribe(work->reader);
                }
            }
        }
    }
    img_readauto_lecshare->Printf("ReadAuto Module: Cannot Recognize File Type");
    if (work != NULL)
        img_readauto_memory->free(work, READAUTO_C_FILE, 280);
    work = NULL; /* note: a dead store, as the original makes it */
    return -1;

open_reader:
    err = work->reader->Open(&work->reader_handle, filename);
    if (err != 0) {
        img_readauto_lecshare->Unsubscribe(work->reader);
        if (work != NULL)
            img_readauto_memory->free(work, READAUTO_C_FILE, 290);
        work = NULL; /* note: a dead store, as the original makes it */
        return err;
    }
    *handle = work;
    return 0;
}

/* Closes the image file and frees the reader handle. */
void __cdecl img_readauto_Close(void **handle)
{
    img_readauto_handle *work;

    work = *handle;
    work->reader->Close(&work->reader_handle);
    img_readauto_lecshare->Unsubscribe(work->reader);
    if (*handle != NULL)
        img_readauto_memory->free(*handle, READAUTO_C_FILE, 310);
    *handle = NULL;
}

/* Returns the image size, speed, pixel format and frame count through optional pointers, from the chained
   reader. */
int __cdecl img_readauto_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readauto_handle *work;

    work = handle;
    return work->reader->GetInfo(work->reader_handle, width, height, speed, format, frames);
}

/* Decodes the next frame into a bitmap and a palette, through the chained reader. */
int __cdecl img_readauto_GetFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_readauto_handle *work;

    work = handle;
    return work->reader->GetFrame(work->reader_handle, bitmap, palette);
}

/* Counts the files of a numbered image sequence: it opens name itself, then builds the next name after the one it has
   and opens that, and stops at the first one that is not there or where img_readauto_NextName makes no next name (a
   name without a number of three digits or more counts as one file). Returns how many it opened. */
int __cdecl img_readauto_CountFrames(file_services *file, char *name)
{
    void *fp;
    char prev_name[200];
    int count;
    char next_name[200];

    count = 0;
    strcpy(prev_name, name);
    while (img_readauto_NextName(next_name, prev_name, count) == 0) {
        fp = file->open(next_name, "rb");
        if (fp != NULL) {
            file->close(fp);
            count++;
            strcpy(prev_name, next_name);
        } else {
            break;
        }
    }
    return count;
}

/* Writes the name of the next file of a numbered sequence into dst: src itself for index 0, else src with its last
   number of three digits or more before the extension raised by one at the same width; 0, -1 (no such number) or -2
   (the raised number no longer fits). */
int __cdecl img_readauto_NextName(char *dst, char *src, int index)
{
    int last;
    int i;
    int number;
    int first;

    if (index == 0) {
        strcpy(dst, src);
        return 0;
    }
    for (i = strlen(src) - 1; i >= 0; i--) {
        /* a digit that ends the name or comes right before a '.' ends a number */
        if (src[i] >= '0' && src[i] <= '9' && (src[i + 1] == '.' || src[i + 1] == '\0')) {
            last = i;
            do
                i--;
            while (i >= 0 && src[i] >= '0' && src[i] <= '9');
            first = i + 1;
            if (last - first + 1 >= 3) {
                if (first != 0)
                    strncpy(dst, src, first);
                dst[first] = '\0';
                sscanf(src + first, "%d", &number);
                sprintf(dst + first, "%0*d", last - first + 1, number + 1);
                if (strlen(dst) > (uint)(last + 1))
                    return -2;
                strcat(dst, src + last + 1);
                return 0;
            }
        }
    }
    return -1;
}
