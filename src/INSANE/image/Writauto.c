#include "rs3d_decls.h"

/* writauto.c: INSANE's image writer for whatever format a file name asks for, a LecShare module. It hands
   each file to the first other WRITEANIM module that recognizes its name and passes every later call on to
   that one; its own handle holds the chosen writer and that writer's handle. The only other WRITEANIM module
   of the program is the Targa writer of writtga.c. The front end saves the screen to "screen.tga" through
   this one. */

#ifndef WRITAUTO_C_FILE
/* the file name every call of the memory service passes, with its line */
#define WRITAUTO_C_FILE "F:\\btm\\INSANE\\source\\image\\Writauto.c"
#endif

/* Stores the LecShare service table and config string and registers the insane_writeauto module's interfaces. */
int __cdecl img_writeauto_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_writeauto_lecshare = lecshare;
    img_writeauto_module_config = config;
    img_writeauto_lecshare->Register("LECMODULE=insane_writeauto", &img_writeauto_lecmodule_interface);
    img_writeauto_lecshare->Register("WRITEANIM=insane_auto", &img_writeauto_interface);
    return 0;
}

/* Unregisters the module's two interfaces, the WRITEANIM one first. */
void __cdecl img_writeauto_Unregister(void)
{
    img_writeauto_lecshare->Unregister("WRITEANIM=insane_auto");
    img_writeauto_lecshare->Unregister("LECMODULE=insane_writeauto");
}

/* Subscribes the MEMORY and FILE services the image writer needs and reports the first one missing; 0 or -1. */
int __cdecl img_writeauto_Startup(void)
{
    img_writeauto_memory = img_writeauto_lecshare->Subscribe("MEMORY.workspace", img_writeauto_module_config);
    img_writeauto_file = img_writeauto_lecshare->Subscribe("FILE.io", img_writeauto_module_config);
    if (img_writeauto_memory == NULL) {
        img_writeauto_lecshare->Printf("WriteAuto Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_writeauto_file == NULL) {
        img_writeauto_lecshare->Printf("WriteAuto Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Hands the memory and file services img_writeauto_Startup subscribed back to the module manager. */
void __cdecl img_writeauto_Shutdown(void)
{
    img_writeauto_lecshare->Unsubscribe(img_writeauto_memory);
    img_writeauto_lecshare->Unsubscribe(img_writeauto_file);
}

/* Returns the writer's name (0), its descriptions (1, 2) or an extension of the other WRITEANIM modules (100-119). */
char * __cdecl img_writeauto_Info(int what)
{
    writeanim_services *writer;
    int count;
    char *ext;
    char *entry;
    int index;
    int ext_index;

    switch (what) {
    case 0:
        return "Auto Writer";
    case 1:
        return "Writes an animation file automatically using published modules.";
    case 2:
        return "This module searches the system for all published WRITEANIM modules and queries them in sequence "
               "from earliest to latest to see if any of them are compatible with a given filename. If found, that "
               "format is used to save the file. ";
    }
    if (what >= 100 && what < 120) {
        count = img_writeauto_lecshare->GetNumEntries("WRITEANIM");
        for (index = 0; index < count && what >= 100; index++) {
            entry = img_writeauto_lecshare->GetEntry("WRITEANIM", index);
            if (entry != NULL) {
                writer = img_writeauto_lecshare->Subscribe("WRITEANIM.chainto", entry);
                if (writer != NULL) {
                    if (writer != &img_writeauto_interface) {
                        /* count down what through this writer's extensions, Info(100), Info(101), ... */
                        ext_index = 0;
                        do {
                            ext = writer->Info(ext_index + 100);
                            ext_index++;
                            if (ext != NULL && *ext != '\0')
                                what--;
                        } while (ext != NULL && *ext != '\0' && what >= 100);
                    }
                    img_writeauto_lecshare->Unsubscribe(writer);
                }
            }
        }
        /* what falls below 100 only on the step that read a non-empty ext, so ext is set here */
        if (what < 100)
            return ext;
    }
    /* any other number, or one past the last extension */
    return "";
}

/* Empty implementation of the Recognize slot of the WRITEANIM=insane_auto table, returns 0. */
int __cdecl img_writeauto_Recognize(char *filename)
{
    return 0;
}

/* Opens a file with the first other WRITEANIM module that recognizes its name; 0, that module's error or -1. */
int __cdecl img_writeauto_Open(void **handle, char *filename)
{
    img_writeauto_chain *chain;
    int count;
    char *entry;
    int index;
    int err;

    chain = img_writeauto_memory->alloc(sizeof(img_writeauto_chain), WRITAUTO_C_FILE, 228);
    err = (chain != NULL) - 1;
    if (err != 0)
        return err;
    count = img_writeauto_lecshare->GetNumEntries("WRITEANIM");
    for (index = 0; index < count; index++) {
        entry = img_writeauto_lecshare->GetEntry("WRITEANIM", index);
        if (entry != NULL) {
            chain->writer = img_writeauto_lecshare->Subscribe("WRITEANIM.chainto", entry);
            if (chain->writer != NULL) {
                /* the code places the open after the failure exit below, and jumps there from the loop */
                if (chain->writer != &img_writeauto_interface && chain->writer->Recognize(filename) != 0)
                    goto found;
                img_writeauto_lecshare->Unsubscribe(chain->writer);
            }
        }
    }
    img_writeauto_lecshare->Printf("WriteAuto Module: Cannot Recognize File Type");
    if (chain != NULL)
        img_writeauto_memory->free(chain, WRITAUTO_C_FILE, 253);
    chain = NULL; /* note: a dead store, as the code makes it: each free is followed by clearing the pointer */
    return -1;

found:
    err = chain->writer->Open(&chain->handle, filename);
    if (err != 0) {
        img_writeauto_lecshare->Unsubscribe(chain->writer);
        if (chain != NULL)
            img_writeauto_memory->free(chain, WRITAUTO_C_FILE, 261);
        chain = NULL;
        return err;
    }
    *handle = chain;
    return 0;
}

/* Closes the image file and frees the writer handle. */
void __cdecl img_writeauto_Close(void **handle)
{
    img_writeauto_chain *chain;

    chain = *handle;
    chain->writer->Close(&chain->handle);
    img_writeauto_lecshare->Unsubscribe(chain->writer);
    /* note: *handle was used above already, so this test comes too late to guard anything */
    if (*handle != NULL)
        img_writeauto_memory->free(*handle, WRITAUTO_C_FILE, 281);
    *handle = NULL;
}

/* Forwards WRITEANIM slot +0xc to the chained writer, with its own handle and the three arguments unchanged. */
int __cdecl FUN_00536c79(void *handle, int param_2, int param_3, int param_4)
{
    img_writeauto_chain *chain;

    chain = handle;
    return chain->writer->field_0xc(chain->handle, param_2, param_3, param_4);
}

/* Writes a bitmap and its palette as the next frame, through the chained writer. */
int __cdecl img_writeauto_PutFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_writeauto_chain *chain;

    chain = handle;
    return chain->writer->PutFrame(chain->handle, bitmap, palette);
}

/* Writes a bitmap and its palette to a file (Open, PutFrame, Close). */
int __cdecl img_writeauto_Save(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_writeauto_Open(&handle, filename);
    if (err == 0) {
        err = img_writeauto_PutFrame(handle, bitmap, palette);
        img_writeauto_Close(&handle);
        return err;
    }
    return err;
}

/* Forwards WRITEANIM slot +0x1c to the chained writer, with its own handle and the five arguments unchanged. */
int __cdecl FUN_00536d1b(void *handle, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    img_writeauto_chain *chain;

    chain = handle;
    return chain->writer->field_0x1c(chain->handle, param_2, param_3, param_4, param_5, param_6);
}

/* Forwards WRITEANIM slot +0x20 to the chained writer, with its own handle and the five arguments unchanged. */
int __cdecl FUN_00536d4f(void *handle, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    img_writeauto_chain *chain;

    chain = handle;
    return chain->writer->field_0x20(chain->handle, param_2, param_3, param_4, param_5, param_6);
}
