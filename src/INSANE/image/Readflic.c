#include "rs3d_decls.h"

/* readflic.c: INSANE's reader for Autodesk's Flic animations of 256 colors, FLC and FLI files, a LecShare
   module. A frame is a set of chunks, which can hold only the changes to the frame before, so the caller has
   to pass the same bitmap for each frame in turn; the palette is carried from frame to frame in the reader's
   handle. The rows of the bitmap are taken to lie its width, not its pitch, in bytes apart. */

#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* readanim_services.Info: 100 + n asks for the reader's file extension n. */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* The two file magics, the frame's and the chunk types, under the names of the FLIC format. The headers hold
   a magic as a signed 16-bit number, so each of the three is the negative number of its 16 bits. */
#ifndef FLI_FILE_MAGIC
#define FLI_FILE_MAGIC (0xaf11 - 0x10000)
#endif
#ifndef FLC_FILE_MAGIC
#define FLC_FILE_MAGIC (0xaf12 - 0x10000)
#endif
#ifndef FLI_FRAME_MAGIC
#define FLI_FRAME_MAGIC (0xf1fa - 0x10000)
#endif
#ifndef FLI_COLOR256
#define FLI_COLOR256 4
#endif
#ifndef FLI_SS2
#define FLI_SS2 7
#endif
#ifndef FLI_COLOR
#define FLI_COLOR 11
#endif
#ifndef FLI_LC
#define FLI_LC 12
#endif
#ifndef FLI_BLACK
#define FLI_BLACK 13
#endif
#ifndef FLI_BRUN
#define FLI_BRUN 15
#endif
#ifndef FLI_COPY
#define FLI_COPY 16
#endif

/* The file's little-endian values as the machine's own: nothing to do on this one. */
#ifndef FROM_LE
#define FROM_LE(value) (value)
#endif

/* LECMODULE Register slot: keeps the service table and the module's configuration string, and
   registers the module itself and its image reader. Always returns 0. */
int __cdecl fle_flic_Register(LecShare_ServiceTable *lecshare, char *config)
{
    fle_flic_lecshare = lecshare;
    fle_flic_module_config = config;
    lecshare->Register("LECMODULE=insane_readflic", &fle_flic_lecmodule_interface);
    fle_flic_lecshare->Register("READANIM=insane_flic", &fle_flic_interface);
    return 0;
}

/* LECMODULE Unregister slot: takes back the two names fle_flic_Register registered. */
void __cdecl fle_flic_Unregister(void)
{
    fle_flic_lecshare->Unregister("READANIM=insane_flic");
    fle_flic_lecshare->Unregister("LECMODULE=insane_readflic");
}

/* LECMODULE Startup slot: subscribes the file and memory services. Returns 0, or -1 with a message
   for the first of the two that is missing. */
int __cdecl fle_flic_Startup(void)
{
    fle_flic_file = fle_flic_lecshare->Subscribe("FILE.io", fle_flic_module_config);
    fle_flic_memory = fle_flic_lecshare->Subscribe("MEMORY.workspace", fle_flic_module_config);
    if (fle_flic_file == NULL) {
        fle_flic_lecshare->Printf("ReadFlic Module: Cannot allocate file services.");
        return -1;
    }
    if (fle_flic_memory == NULL) {
        fle_flic_lecshare->Printf("ReadFlic Module: Cannot allocate memory services.");
        return -1;
    }
    return 0;
}

/* LECMODULE Shutdown slot: hands back the services fle_flic_Startup subscribed. */
void __cdecl fle_flic_Shutdown(void)
{
    fle_flic_lecshare->Unsubscribe(fle_flic_memory);
    fle_flic_lecshare->Unsubscribe(fle_flic_file);
}

/* Returns one of the reader's texts: 0 its name, 1 a short description, 2 a long one, 100 and 101
   the extensions it reads; an empty string for any other index. */
char * __cdecl fle_flic_Info(int what)
{
    switch (what) {
    case 0:
        return "Autodesk Flic (8-bit)";
    case 1:
        return "Reads Autodesk Flc and Fli files.";
    case 2:
        return "This module reads Autodesk Flic files in either .FLI (old 320x200) or .FLC (new) format. ";
    case READANIM_INFO_EXTENSION:
        return ".FLC";
    case READANIM_INFO_EXTENSION + 1:
        return ".FLI";
    default:
        return "";
    }
}

/* Returns 1 if the file is a FLIC: by its extension (.flc or .fli, in any case) and, where that
   fails and pass is not 0, by the magic in the file's header. Returns 0 otherwise. */
int __cdecl fle_flic_Recognize(char *filename, int pass)
{
    fle_flic_header header;
    void *file;
    int len;

    len = strlen(filename);
    if (len > 4 && _strcmpi(filename + len - 4, ".flc") == 0) {
        return 1;
    }
    if (len > 4 && _strcmpi(filename + len - 4, ".fli") == 0) {
        return 1;
    }
    if (pass != 0) {
        file = fle_flic_file->open(filename, "rb");
        if (file != NULL) {
            /* note: the count read is not checked, so a file of less than 6 bytes leaves the magic unset. */
            fle_flic_file->read(file, &header, sizeof(header));
            fle_flic_file->close(file);
            if (header.magic == FLI_FILE_MAGIC || header.magic == FLC_FILE_MAGIC) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens a FLIC file, reads its header and stores a new reader handle in *handle, the file standing
   at the first frame. Returns 0, or with a message -101 (no memory), -103 (the file does not open)
   or -102 (neither an FLC nor an FLI); *handle is not written then. */
int __cdecl fle_flic_Open(void **handle, char *filename)
{
    int err = 0;
    fle_flic_handle *work;
    int file_size;

    work = fle_flic_memory->alloc(sizeof(fle_flic_handle), "F:\\btm\\INSANE\\source\\image\\Readflic.c", 262);
    if (work != NULL) {
        work->file = fle_flic_file->open(filename, "rb");
        if (work->file != NULL) {
            /* note: the size of the file is measured and never used. */
            fle_flic_file->seek(work->file, 0, SEEK_END);
            file_size = fle_flic_file->tell(work->file);
            (void)file_size;
            fle_flic_file->seek(work->file, 0, SEEK_SET);

            fle_flic_file->read(work->file, &work->header, sizeof(work->header));
            work->frame_index = 0;
            work->header.size = FROM_LE(work->header.size);
            work->header.speed = FROM_LE(work->header.speed);
            work->header.created = FROM_LE(work->header.created);
            work->header.creator = FROM_LE(work->header.creator);
            work->header.updated = FROM_LE(work->header.updated);
            work->header.updater = FROM_LE(work->header.updater);
            work->header.frame1_offset = FROM_LE(work->header.frame1_offset);
            work->header.frame2_offset = FROM_LE(work->header.frame2_offset);
            work->header.magic = FROM_LE(work->header.magic);
            work->header.frames = FROM_LE(work->header.frames);
            work->header.width = FROM_LE(work->header.width);
            work->header.height = FROM_LE(work->header.height);
            work->header.depth = FROM_LE(work->header.depth);
            work->header.flags = FROM_LE(work->header.flags);
            work->header.aspect_x = FROM_LE(work->header.aspect_x);
            work->header.aspect_y = FROM_LE(work->header.aspect_y);

            if (work->header.magic == FLC_FILE_MAGIC) {
                fle_flic_file->seek(work->file, work->header.frame1_offset, SEEK_SET);
                *handle = work;
                return 0;
            }
            if (work->header.magic == FLI_FILE_MAGIC) {
                work->header.width = 320;
                work->header.height = 200;
                *handle = work;
                return 0;
            }
            err = -102;
            fle_flic_lecshare->Printf("fle_flic_Open: File is not a valid FLIC.");
            fle_flic_file->close(work->file);
        } else {
            err = -103;
            fle_flic_lecshare->Printf("fle_flic_Open: Cannot open file %s", filename);
        }
        if (work != NULL) {
            fle_flic_memory->free(work, "F:\\btm\\INSANE\\source\\image\\Readflic.c", 328);
        }
        work = NULL;
    } else {
        err = -101;
        fle_flic_lecshare->Printf("fle_flic_Open: Cannot allocate work buffer");
    }
    return err;
}

/* Closes the file, frees the reader handle and sets *handle to NULL; does nothing where *handle is
   NULL already. */
void __cdecl fle_flic_Close(void **handle)
{
    fle_flic_handle *work;

    work = *handle;
    if (work != NULL) {
        fle_flic_file->close(work->file);
        if (work != NULL) {
            fle_flic_memory->free(work, "F:\\btm\\INSANE\\source\\image\\Readflic.c", 349);
        }
        work = NULL;
        *handle = NULL;
    }
}

/* Stores what the header says of the animation through each pointer that is not NULL: the size in
   pixels, the header's speed times 1000, the pixel format (always 0) and the number of frames.
   Returns 0, or -105 where handle is NULL. */
int __cdecl fle_flic_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    fle_flic_handle *work = handle;

    if (work == NULL) {
        return -105;
    }
    if (width != NULL) {
        *width = work->header.width;
    }
    if (height != NULL) {
        *height = work->header.height;
    }
    if (frames != NULL) {
        *frames = work->header.frames;
    }
    if (speed != NULL) {
        *speed = work->header.speed * 1000;
    }
    if (format != NULL) {
        *format = 0;
    }
    return 0;
}

/* Reads the next frame: applies its chunks to bitmap, which has to hold the frame before it (the
   first frame clears it), and copies the palette as it then stands, 256 colors, to palette. Either
   may be NULL. Returns 0, -1 after the last frame, or -106 with a message where no frame stands at
   the file's position. */
int __cdecl fle_flic_read_frame(void *handle, bitmap *bitmap, uint *palette)
{
    fle_flic_handle *work = handle;
    int frame_size;
    int frame_pos;
    int chunks_left;
    int chunk_size;
    int chunk_pos;

    if (work->frame_index >= work->header.frames) {
        return -1;
    }
    if (work->frame_index == 0 && bitmap != NULL) {
        bitmap_clear(bitmap, 0);
    }
    work->frame_index++;

    fle_flic_file->read(work->file, &work->frame, sizeof(work->frame));
    frame_size = work->frame.size - 16;
    frame_pos = fle_flic_file->tell(work->file);
    if (work->frame.magic == FLI_FRAME_MAGIC) {
        chunks_left = work->frame.chunks;
        while (chunks_left-- != 0) {
            fle_flic_file->read(work->file, &work->chunk, sizeof(work->chunk));
            chunk_size = work->chunk.size - 6;
            chunk_pos = fle_flic_file->tell(work->file);
            switch (work->chunk.type) {
            case FLI_COLOR256:
                fle_flic_read_color256(work, work->palette);
                break;
            case FLI_COLOR:
                fle_flic_read_color64(work, work->palette);
                break;
            case FLI_SS2:
                if (bitmap != NULL) {
                    fle_flic_read_ss2(work, bitmap);
                }
                break;
            case FLI_LC:
                if (bitmap != NULL) {
                    fle_flic_read_linedelta(work, bitmap);
                }
                break;
            case FLI_BLACK:
                if (bitmap != NULL) {
                    fle_flic_read_black(work, bitmap);
                }
                break;
            case FLI_BRUN:
                if (bitmap != NULL) {
                    fle_flic_read_byterun(work, bitmap);
                }
                break;
            case FLI_COPY:
                if (bitmap != NULL) {
                    fle_flic_read_copy(work, bitmap);
                }
                break;
            }
            fle_flic_file->seek(work->file, chunk_pos + chunk_size, SEEK_SET);
        }
        fle_flic_file->seek(work->file, frame_pos + frame_size, SEEK_SET);
    } else {
        fle_flic_lecshare->Printf("Bad frame type 0x%hx..at 0x%lx\n", work->frame.magic,
                                  fle_flic_file->tell(work->file));
        return -106;
    }
    if (palette != NULL) {
        memory_copy(palette, work->palette, sizeof(work->palette));
    }
    return 0;
}

/* Reads a color chunk with 8-bit channels into palette, red in the low byte and 0xff in the high
   one: a packet count, then per packet the entries to skip, the entries it sets (0 for 256) and
   their red, green and blue bytes. */
void __cdecl fle_flic_read_color256(fle_flic_handle *handle, uint *palette)
{
    byte rgb[768];
    int at;
    int pal_at;
    int count;
    int packets_left;

    fle_flic_file->read(handle->file, &packets_left, 2);
    packets_left = (short)packets_left;
    pal_at = 0;
    while (packets_left-- != 0) {
        pal_at += fle_flic_file->getc(handle->file) & 0xff;
        count = fle_flic_file->getc(handle->file) & 0xff;
        if (count == 0) {
            count = 256;
        }
        fle_flic_file->read(handle->file, rgb, count * 3);
        for (at = 0; at < count; at++) {
            palette[at + pal_at] = rgb[at * 3] | (rgb[at * 3 + 1] << 8) | (rgb[at * 3 + 2] << 16) | 0xff000000;
        }
        pal_at += count;
    }
}

/* The same for a color chunk with 6-bit channels, each of them multiplied by four. */
void __cdecl fle_flic_read_color64(fle_flic_handle *handle, uint *palette)
{
    byte rgb[768];
    int at;
    int pal_at;
    int count;
    int packets_left;

    fle_flic_file->read(handle->file, &packets_left, 2);
    packets_left = (short)packets_left;
    pal_at = 0;
    while (packets_left-- != 0) {
        pal_at += fle_flic_file->getc(handle->file) & 0xff;
        count = fle_flic_file->getc(handle->file) & 0xff;
        if (count == 0) {
            count = 256;
        }
        fle_flic_file->read(handle->file, rgb, count * 3);
        for (at = 0; at < count; at++) {
            palette[at + pal_at] = ((rgb[at * 3] & 0x3f) << 2) | ((rgb[at * 3 + 1] & 0x3f) << 10) |
                                   ((rgb[at * 3 + 2] & 0x3f) << 18) | 0xff000000;
        }
        pal_at += count;
    }
}

/* Reads a word-oriented delta chunk into bitmap: a count of rows, then per row its opcode words (the
   rows to skip, the row's last byte, and at the end the number of packets) and its packets, each
   the columns to skip and a count of byte pairs: negative for one pair repeated, else the pairs
   themselves. Rows below the bitmap are read and dropped, columns past its width are clipped. Stops
   with a message at an opcode of an undefined kind. The bitmap's rows are taken to lie width bytes
   apart. */
void __cdecl fle_flic_read_ss2(fle_flic_handle *handle, bitmap *bitmap)
{
    byte *dst;
    byte *dst_row;
    byte pixels[2];
    int rows_left;
    int packets_left;
    int last_byte;
    uint op_word;
    uint row;
    uint col;
    byte skip;
    char count;

    dst = bitmap->data;
    fle_flic_file->read(handle->file, &rows_left, 2);
    rows_left = (short)rows_left;
    row = 0;
    while (rows_left-- != 0) {
        last_byte = -1;
        packets_left = -1;
        while (packets_left < 0) {
            fle_flic_file->read(handle->file, &op_word, 2);
            op_word = (short)op_word;
            switch ((op_word & 0xc000) >> 14) {
            case 0:
                packets_left = op_word;
                break;
            case 1:
                fle_flic_lecshare->Printf("fle_flic_read_frame: Illegal SS2 chunk\n");
                return;
            case 2:
                last_byte = op_word & 0xff;
                break;
            case 3:
                /* the word is minus the number of rows to skip */
                row -= op_word;
                dst += (-(int)op_word & 0xffff) * bitmap->width;
                break;
            }
        }

        dst_row = dst;
        col = 0;
        while (packets_left-- != 0) {
            skip = (byte)fle_flic_file->getc(handle->file);
            count = (char)fle_flic_file->getc(handle->file);
            col += skip;
            dst += skip;
            if (count < 0) {
                fle_flic_file->read(handle->file, pixels, 2);
                if (row < bitmap->height) {
                    if (col - count - count <= bitmap->width) {
                        col += -count - count;
                        while (count++ != 0) {
                            *dst++ = pixels[0];
                            *dst++ = pixels[1];
                        }
                    } else {
                        while (count++ != 0) {
                            if (++col > bitmap->width) {
                                break;
                            }
                            *dst++ = pixels[0];
                            if (++col > bitmap->width) {
                                break;
                            }
                            *dst++ = pixels[1];
                        }
                    }
                }
            } else if (row < bitmap->height) {
                if (col + count + count <= bitmap->width) {
                    fle_flic_file->read(handle->file, dst, count + count);
                    dst += count + count;
                    col += count + count;
                } else {
                    while (count-- != 0) {
                        fle_flic_file->read(handle->file, pixels, 2);
                        if (++col <= bitmap->width) {
                            *dst++ = pixels[0];
                        }
                        if (++col <= bitmap->width) {
                            *dst++ = pixels[1];
                        }
                    }
                }
            } else {
                fle_flic_file->seek(handle->file, count * 2, SEEK_CUR);
            }
        }

        /* note: unlike the packets, the last byte is stored without a test of the row. */
        if (last_byte >= 0 && (uint)handle->header.width <= bitmap->width) {
            dst_row[handle->header.width - 1] = (byte)last_byte;
        }
        dst = dst_row + bitmap->width;
        row++;
    }
}

/* Reads a byte-oriented delta chunk into bitmap: the first row and a count of rows, then per row a
   count of packets, each the columns to skip and a count of bytes: negative for one byte repeated,
   else the bytes themselves. Rows below the bitmap are read and dropped, columns past its width are
   clipped. The bitmap's rows are taken to lie width bytes apart. */
void __cdecl fle_flic_read_linedelta(fle_flic_handle *handle, bitmap *bitmap)
{
    byte *dst;
    byte *dst_row;
    byte packets_left;
    byte pixel;
    byte skip;
    char count;
    int rows_left;
    uint row;
    uint col;

    dst = bitmap->data;
    fle_flic_file->read(handle->file, &row, 2);
    row = (short)row;
    fle_flic_file->read(handle->file, &rows_left, 2);
    rows_left = (short)rows_left;
    dst += row * bitmap->width;
    while (rows_left-- != 0) {
        col = 0;
        dst_row = dst;
        packets_left = (byte)fle_flic_file->getc(handle->file);
        while (packets_left-- != 0) {
            skip = (byte)fle_flic_file->getc(handle->file);
            count = (char)fle_flic_file->getc(handle->file);
            col += skip;
            dst += skip;
            if (count < 0) {
                pixel = (byte)fle_flic_file->getc(handle->file);
                if (row < bitmap->height) {
                    if (col - count <= bitmap->width) {
                        col += -count;
                        while (count++ != 0) {
                            *dst++ = pixel;
                        }
                    } else {
                        while (count++ != 0) {
                            if (++col > bitmap->width) {
                                break;
                            }
                            *dst++ = pixel;
                        }
                    }
                }
            } else if (row < bitmap->height) {
                if (col + count <= bitmap->width) {
                    fle_flic_file->read(handle->file, dst, count);
                    dst += count;
                    col += count;
                } else {
                    while (count-- != 0) {
                        pixel = (byte)fle_flic_file->getc(handle->file);
                        if (++col <= bitmap->width) {
                            *dst++ = pixel;
                        }
                    }
                }
            } else {
                fle_flic_file->seek(handle->file, count, SEEK_CUR);
            }
        }
        dst = dst_row + bitmap->width;
        row++;
    }
}

/* Applies the chunk of an all-black frame: skips whatever body it has and clears bitmap to color 0. */
void __cdecl fle_flic_read_black(fle_flic_handle *handle, bitmap *bitmap)
{
    fle_flic_file->seek(handle->file, handle->chunk.size - 6, SEEK_CUR);
    bitmap_clear(bitmap, 0);
}

/* Reads a run-length chunk, a whole frame, into bitmap: per row a byte it skips (the count of
   packets), then packets up to the frame's width, each a count: negative for that many bytes as
   they are, else for the one byte that follows, repeated. Rows below the bitmap are read and
   dropped, columns past its width are clipped. The bitmap's rows are taken to lie width bytes
   apart. */
void __cdecl fle_flic_read_byterun(fle_flic_handle *handle, bitmap *bitmap)
{
    byte *dst;
    byte *dst_row;
    int row;
    int col;
    byte pixel;
    char count;

    dst = bitmap->data;
    for (row = 0; row < handle->header.height; row++) {
        dst_row = dst;
        fle_flic_file->seek(handle->file, 1, SEEK_CUR);
        col = 0;
        while (col < handle->header.width) {
            count = (char)fle_flic_file->getc(handle->file);
            if (count < 0) {
                if ((uint)row < bitmap->height) {
                    if ((uint)(col - count) <= bitmap->width) {
                        fle_flic_file->read(handle->file, dst, -count);
                        dst += -count;
                        col += -count;
                    } else {
                        while (count++ != 0) {
                            pixel = (byte)fle_flic_file->getc(handle->file);
                            if ((uint)++col <= bitmap->width) {
                                *dst++ = pixel;
                            }
                        }
                    }
                } else {
                    fle_flic_file->seek(handle->file, -count, SEEK_CUR);
                    col += -count;
                }
            } else {
                pixel = (byte)fle_flic_file->getc(handle->file);
                if ((uint)row < bitmap->height) {
                    if ((uint)(col + count) <= bitmap->width) {
                        col += count;
                        while (count-- != 0) {
                            *dst++ = pixel;
                        }
                    } else {
                        while (count-- != 0) {
                            if ((uint)++col <= bitmap->width) {
                                *dst++ = pixel;
                            }
                        }
                    }
                } else {
                    col += count;
                }
            }
        }
        dst = dst_row + bitmap->width;
    }
}

/* Reads an uncompressed chunk, a whole frame, into bitmap: the frame's rows one after another. Rows
   below the bitmap and columns past its width are skipped in the file. The bitmap's rows are taken
   to lie width bytes apart. */
void __cdecl fle_flic_read_copy(fle_flic_handle *handle, bitmap *bitmap)
{
    byte *dst;
    int row;

    dst = bitmap->data;
    for (row = 0; row < handle->header.height; row++) {
        if ((uint)row < bitmap->height) {
            if (bitmap->width >= (uint)handle->header.width) {
                fle_flic_file->read(handle->file, dst, handle->header.width);
            } else {
                fle_flic_file->read(handle->file, dst, bitmap->width);
                fle_flic_file->seek(handle->file, handle->header.width - bitmap->width, SEEK_CUR);
            }
        } else {
            fle_flic_file->seek(handle->file, handle->header.width, SEEK_CUR);
        }
        dst += bitmap->width;
    }
}

/* Reads the first frame of a FLIC file into bitmap and its 256 colors into palette; either may be
   NULL. Returns 0, or what fle_flic_Open or fle_flic_read_frame failed with. */
int __cdecl fle_flic_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = fle_flic_Open(&handle, filename);
    if (err == 0) {
        err = fle_flic_read_frame(handle, bitmap, palette);
        fle_flic_Close(&handle);
    }
    return err;
}
