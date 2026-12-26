/* services.c: what zlib and the JPEG library call instead of the C runtime. The game gives both libraries its own files, so
   that they can read out of its bundles, and the JPEG library its own memory too. In the original the libraries themselves
   were changed for this; here CMakeLists.txt gives the unchanged ones these functions instead of fopen, fread and so on.
   Not in the original in this form. */
#include "rs3d_decls.h"

/* ---- zlib's gzio.c: the files of the FILIO provider that zfilio.c is chained to */

void *__cdecl gz_file_open(char *path, char *mode)
{
    return zfilio_filio->open(path, mode);
}

int __cdecl gz_file_close(void *file)
{
    zfilio_filio->close(file);
    return 0;
}

uint __cdecl gz_file_read(void *buf, uint size, uint count, void *file)
{
    int n = zfilio_filio->read(file, buf, size * count);

    return n > 0 ? n / size : 0;
}

uint __cdecl gz_file_write(void *buf, uint size, uint count, void *file)
{
    int n = zfilio_filio->write(file, buf, size * count);

    return n > 0 ? n / size : 0;
}

int __cdecl gz_file_putc(int c, void *file)
{
    byte b = (byte)c;

    return zfilio_filio->write(file, &b, 1) == 1 ? b : -1;
}

long __cdecl gz_file_tell(void *file)
{
    return zfilio_filio->tell(file);
}

int __cdecl gz_file_seek(void *file, long offset, int whence)
{
    zfilio_filio->seek(file, offset, whence);
    return 0;
}

int __cdecl gz_file_flush(void *file)
{
    zfilio_filio->flush(file);
    return 0;
}

int __cdecl gz_file_error(void *file)
{
    return 0; /* the FILIO providers tell of no errors */
}

/* ---- the JPEG library: the file and memory services that readjpeg.c gives it before it opens a picture */

static file_services *jpeg_file;
static memory_services *jpeg_memory;

void __cdecl jpeg_set_file_services(file_services *file)
{
    jpeg_file = file;
}

void __cdecl jpeg_set_memory_services(memory_services *memory)
{
    jpeg_memory = memory;
}

uint __cdecl jpeg_file_read(void *buf, uint size, uint count, void *file)
{
    int n = jpeg_file->read(file, buf, size * count);

    return n > 0 ? n / size : 0;
}

void *__cdecl jpeg_memory_alloc(uint size)
{
    return jpeg_memory->alloc(size, __FILE__, __LINE__);
}

void __cdecl jpeg_memory_free(void *p)
{
    jpeg_memory->free(p, __FILE__, __LINE__);
}

/* The library writes a message to stderr before it ends the program. The game has no console to show it on. */
int __cdecl jpeg_message(void *stream, char *format, ...)
{
    return 0;
}

void *__cdecl jpeg_message_stream(uint which)
{
    return NULL;
}
