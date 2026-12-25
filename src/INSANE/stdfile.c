#include "rs3d_decls.h"

/* stdfile: INSANE's file module, a LecShare module that offers the FILE service most of the front end reads
   and writes files with. It adds lines, single characters, formatted text, the length and the end of a file
   to the FILIO provider it is configured with, which is the cache (cache.c); behind that come the bundles
   (bundle.c) and the C runtime's files (stdio). The file it hands out is that provider's own handle. */

#ifndef SEEK_SET
#define SEEK_SET 0 /* fseek's origin: stdio_seek, a FILIO provider's seek, hands its whence to fseek */
#endif
#ifndef SEEK_END
#define SEEK_END 2 /* fseek's origin, as SEEK_SET */
#endif

/* Registers the module with the module manager: keeps its service table and config, registers both interfaces; 0. */
int __cdecl stdfile_register(LecShare_ServiceTable *lecshare, char *config)
{
    stdfile_lecshare = lecshare;
    stdfile_module_config = config;
    stdfile_lecshare->Register("LECMODULE=insane_stdfile", &stdfile_lecmodule_interface);
    stdfile_lecshare->Register("FILE=insane_stdfile", &stdfile_interface);
    return 0;
}

/* Unregisters "FILE=insane_stdfile" and then "LECMODULE=insane_stdfile" with the module manager. */
void __cdecl stdfile_unregister(void)
{
    stdfile_lecshare->Unregister("FILE=insane_stdfile");
    stdfile_lecshare->Unregister("LECMODULE=insane_stdfile");
}

/* Subscribes the FILIO service the stdfile provider chains to and reports it missing; 0 or -1. */
int __cdecl stdfile_startup(void)
{
    stdfile_filio = stdfile_lecshare->Subscribe("FILIO.chainto", stdfile_module_config);
    if (stdfile_filio == NULL) {
        stdfile_lecshare->Printf("StdFile Module: Cannot allocate filio services.");
        return -1;
    }
    return 0;
}

/* Hands the filio service stdfile_startup subscribed back to the module manager. */
void __cdecl stdfile_shutdown(void)
{
    stdfile_lecshare->Unsubscribe(stdfile_filio);
}

/* FILE slot 0: opens through the chained FILIO. */
void * __cdecl stdfile_open(char *name, char *mode)
{
    return stdfile_filio->open(name, mode);
}

/* FILE slot 1: closes through the chained FILIO. */
void __cdecl stdfile_close(void *file)
{
    stdfile_filio->close(file);
}

/* FILE slot 2: reads through the chained FILIO. */
int __cdecl stdfile_read(void *file, void *buf, int count)
{
    return stdfile_filio->read(file, buf, count);
}

/* FILE slot 3: writes through the chained FILIO. */
int __cdecl stdfile_write(void *file, void *buf, int count)
{
    return stdfile_filio->write(file, buf, count);
}

/* FILE slot 4: the chained FILIO position. */
int __cdecl stdfile_tell(void *file)
{
    return stdfile_filio->tell(file);
}

/* FILE slot 5: seeks through the chained FILIO. */
void __cdecl stdfile_seek(void *file, int offset, int whence)
{
    stdfile_filio->seek(file, offset, whence);
}

/* FILE slot 6: flushes through the chained FILIO. */
void __cdecl stdfile_flush(void *file)
{
    stdfile_filio->flush(file);
}

/* FILE slot 7: returns the file size (seeks to the end and back). */
int __cdecl stdfile_length(void *file)
{
    int length;
    int saved_position;

    saved_position = stdfile_filio->tell(file);
    stdfile_filio->seek(file, 0, SEEK_END);
    length = stdfile_filio->tell(file);
    stdfile_filio->seek(file, saved_position, SEEK_SET);
    return length;
}

/* FILE slot 8: reads one line (up to size bytes, newline kept) into buf; NULL at end of file. */
char * __cdecl stdfile_gets(void *file, char *buf, int size)
{
    int c;
    int len;

    for (len = 0; len < size; len++) {
        c = stdfile_getc(file);
        if (c == -1) {
            if (len == 0)
                return NULL;
            buf[len] = '\0';
            break;
        }
        buf[len] = (char)c;
        if (c == '\n' && len + 1 < size) {
            buf[len + 1] = '\0';
            break;
        }
    }
    /* note: a line that fills all size bytes comes back without a terminating zero */
    return buf;
}

/* FILE slot 9: non-zero when the position is at or past the file size. */
int __cdecl stdfile_eof(void *file)
{
    int position;

    /* the original is one expression, its first call's result held in ESI; the local keeps the order of the
       two calls, which C leaves open inside one expression */
    position = stdfile_tell(file);
    return position >= stdfile_length(file);
}

/* FILE slot 10: formats into a 500-byte buffer and writes it. */
void __cdecl stdfile_printf(void *file, char *format, ...)
{
    char text[500];
    va_list ap;

    va_start(ap, format);
    vsprintf(text, format, ap); /* note: nothing bounds the text to the 500 bytes */
    va_end(ap);
    stdfile_filio->write(file, text, strlen(text));
}

/* FILE slot 11: reads one byte; -1 at end of file. */
int __cdecl stdfile_getc(void *file)
{
    int ch;
    int bytes_read;

    bytes_read = stdfile_filio->read(file, &ch, 1);
    /* read stores one byte, in ch's low byte: the mask drops the three bytes nothing set */
    return bytes_read != 0 ? (ch & 0xff) : -1;
}

/* FILE slot 12: writes one byte; returns it, or -1. */
int __cdecl stdfile_putc(void *file, int c)
{
    int bytes_written;

    bytes_written = stdfile_filio->write(file, &c, 1); /* c's low byte, the first in memory */
    return bytes_written != 0 ? (c & 0xff) : -1;
}
