#include "rs3d_decls.h"

/* stdio: INSANE's plain files, a LecShare module that offers the FILIO service "insane_stdio" over the C
   runtime's fopen, fread and so on. It is the end of the chain of FILIO providers: the bundles (bundle.c)
   are read through it. The front end also uses it directly, to see which disk is in the drive
   (wor_GetCurrentDisk). */

/* Stores the LecShare service table and config string and registers the insane_stdio module's interfaces. */
int __cdecl stdio_register(LecShare_ServiceTable *lecshare, char *config)
{
    stdio_lecshare = lecshare;
    stdio_module_config = config;
    /* both calls read the service table back from stdio_lecshare, the first one too, not from lecshare */
    stdio_lecshare->Register("LECMODULE=insane_stdio", &stdio_lecmodule_interface);
    stdio_lecshare->Register("FILIO=insane_stdio", &stdio_interface);
    return 0;
}

/* Unregisters the module's FILIO interface and then its LECMODULE interface from LecShare. */
void __cdecl stdio_unregister(void)
{
    stdio_lecshare->Unregister("FILIO=insane_stdio");
    stdio_lecshare->Unregister("LECMODULE=insane_stdio");
}

/* The stdio provider needs no service, so its startup slot only reports success. */
int __cdecl stdio_startup(void)
{
    return 0;
}

/* The stdio provider subscribes nothing, so its shutdown slot is empty. */
void __cdecl stdio_shutdown(void)
{
}

/* FILIO slot 0 of insane_stdio: removes the file first when the mode starts with 'w', then fopen. */
FILE * __cdecl stdio_open(char *name, char *mode)
{
    if (*mode == 'w')
        remove(name);
    return fopen(name, mode);
}

/* FILIO slot 1 of insane_stdio: fclose. */
void __cdecl stdio_close(FILE *file)
{
    fclose(file);
}

/* FILIO slot 2 of insane_stdio: fread(buf, 1, count, file). */
int __cdecl stdio_read(FILE *file, void *buf, int count)
{
    return fread(buf, 1, count, file);
}

/* FILIO slot 3 of insane_stdio: fwrite(buf, 1, count, file). */
int __cdecl stdio_write(FILE *file, void *buf, int count)
{
    return fwrite(buf, 1, count, file);
}

/* FILIO slot 4 of insane_stdio: ftell. */
int __cdecl stdio_tell(FILE *file)
{
    return ftell(file);
}

/* FILIO slot 5 of insane_stdio: fseek. */
void __cdecl stdio_seek(FILE *file, int offset, int whence)
{
    fseek(file, offset, whence);
}

/* FILIO slot 6 of insane_stdio: fflush. */
void __cdecl stdio_flush(FILE *file)
{
    fflush(file);
}
