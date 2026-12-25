#include "rs3d_decls.h"

/* resource.c: INSANE's service for reading a whole file into a block of memory and freeing that block, a
   LecShare module. The front end reads its startup script with it, and text.c would read a double-byte glyph
   set with it. */

#ifndef RESOURCE_C_FILE
#define RESOURCE_C_FILE "F:\\btm\\INSANE\\source\\RESOURCE\\Resource.c" /* the file name the calls of the memory service pass, with their line */
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* LECMODULE slot 0 (and fett_lecshare_modules entry 28): keeps LecShare's table and the configuration, then
   registers the module's interface and its RESOURCE services. */
int __cdecl resource_register(LecShare_ServiceTable *lecshare, char *config)
{
    resource_lecshare = lecshare;
    resource_module_config = config;
    resource_lecshare->Register("LECMODULE=insane_resource", &resource_lecmodule_interface);
    resource_lecshare->Register("RESOURCE=insane", &resource_interface);
    return 0;
}

/* LECMODULE slot 1: unregisters the RESOURCE services, then the module itself. */
void __cdecl resource_unregister(void)
{
    resource_lecshare->Unregister("RESOURCE=insane");
    resource_lecshare->Unregister("LECMODULE=insane_resource");
}

/* LECMODULE slot 2: subscribes to the memory and file services; 0, or -1 when either is missing. */
int __cdecl resource_startup(void)
{
    resource_memory = resource_lecshare->Subscribe("MEMORY.workspace", resource_module_config);
    resource_file = resource_lecshare->Subscribe("FILE.io", resource_module_config);
    if (resource_memory == NULL) {
        resource_lecshare->Printf("Resource Module: Cannot allocate memory services.");
        return -1;
    }
    if (resource_file == NULL) {
        resource_lecshare->Printf("Resource Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* LECMODULE slot 3: unsubscribes the memory and file services resource_startup took. */
void __cdecl resource_shutdown(void)
{
    resource_lecshare->Unsubscribe(resource_memory);
    resource_lecshare->Unsubscribe(resource_file);
}

/* RESOURCE slot 0: reads a whole file into a new block; 0, or a negative error. */
int __cdecl resource_load(void **data, int *size, char *name)
{
    void *file;
    int length;

    file = resource_file->open(name, "rb");
    if (file != NULL) {
        resource_file->seek(file, 0, SEEK_END);       /* to the end, for the length */
        length = resource_file->tell(file);
        if (size != NULL)
            *size = length;
        *data = resource_memory->alloc(length, RESOURCE_C_FILE, 136);
        if (*data != NULL) {
            resource_file->seek(file, 0, SEEK_SET);   /* back to the start */
            resource_file->read(file, *data, length);
        } else {
            resource_file->close(file);
            return -101;                       /* no memory for the block */
        }
        resource_file->close(file);
        return 0;
    }
    return -103;                               /* the file does not open */
}

/* RESOURCE slot 1: frees a block resource_load returned and clears the pointer. */
void __cdecl resource_free(void **data)
{
    if (*data != NULL)
        resource_memory->free(*data, RESOURCE_C_FILE, 158);
    *data = NULL;
}
