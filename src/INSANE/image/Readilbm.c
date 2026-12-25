#include "rs3d_decls.h"

/* readilbm.c: INSANE's reader for the 8-bit IFF images of Deluxe Paint, a LecShare module: the form ILBM,
   whose rows are bit planes (Amiga), and the form PBM, whose rows are bytes (PC), both raw or run-length
   packed. A file is a row of chunks: BMHD gives the size, CMAP the palette, BODY the pixels. Files whose
   names differ only in a running number are read as the frames of one animation (see readauto.c). */

/* The four-character codes of an IFF file, as the big-endian reads give them. */
#ifndef ID_ILBM
#define ID_ILBM 0x494c424d /* "ILBM": planar rows */
#endif
#ifndef ID_PBM
#define ID_PBM 0x50424d20 /* "PBM ": chunky rows */
#endif
#ifndef ID_BMHD
#define ID_BMHD 0x424d4844 /* "BMHD": the bitmap header */
#endif
#ifndef ID_CMAP
#define ID_CMAP 0x434d4150 /* "CMAP": the palette */
#endif
#ifndef ID_BODY
#define ID_BODY 0x424f4459 /* "BODY": the pixels */
#endif

/* A 16-bit field as its two bytes, the first one the high byte. */
#ifndef BIG_ENDIAN_16
#define BIG_ENDIAN_16(field) (((byte *)&(field))[0] << 8 | ((byte *)&(field))[1])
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

/* readanim_services.Info: 100 + n asks for the reader's file extension n. */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* Registers the module's own interface and its image reader with the module manager. */
int __cdecl img_readilbm_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readilbm_lecshare = lecshare;
    img_readilbm_module_config = config;
    img_readilbm_lecshare->Register("LECMODULE=insane_readilbm", &img_readilbm_lecmodule_interface);
    img_readilbm_lecshare->Register("READANIM=insane_ilbm", &img_readilbm_interface);
    return 0;
}

/* Takes both interfaces back, the reader first. */
void __cdecl img_readilbm_Unregister(void)
{
    img_readilbm_lecshare->Unregister("READANIM=insane_ilbm");
    img_readilbm_lecshare->Unregister("LECMODULE=insane_readilbm");
}

/* Subscribes the memory and file services and reports the first one missing; 0 or -1. */
int __cdecl img_readilbm_Startup(void)
{
    img_readilbm_memory = img_readilbm_lecshare->Subscribe("MEMORY.workspace", img_readilbm_module_config);
    img_readilbm_file = img_readilbm_lecshare->Subscribe("FILE.io", img_readilbm_module_config);
    if (img_readilbm_memory == NULL) {
        img_readilbm_lecshare->Printf("ReadILBM Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readilbm_file == NULL) {
        img_readilbm_lecshare->Printf("ReadILBM Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Hands the memory and file services back to the module manager. */
void __cdecl img_readilbm_Shutdown(void)
{
    img_readilbm_lecshare->Unsubscribe(img_readilbm_memory);
    img_readilbm_lecshare->Unsubscribe(img_readilbm_file);
}

/* Returns the reader's name (0), its descriptions (1 and 2) or its file extension (100). */
char * __cdecl img_readilbm_Info(int what)
{
    switch (what) {
    case 0:
        return "EA Ilbm (8-bit)";
    case 1:
        return "Reads Electronic Arts 8-bit IFF-ILBM chunky or planar files.";
    case 2:
        return "This module reads Electronic Arts 8-bit (Deluxe Paint) ILBM files. It supports reading either chunky (PC) or planar (Amiga) formats, but currently does not support 24-bit (IFF24) or HAM file formats. If multiple numerically-sequenced files are available, they will be treated as as a single animation.";
    case READANIM_INFO_EXTENSION:
        return ".LBM";
    default:
        return "";
    }
}

/* Tells whether a file is one of this reader's: by its .lbm extension, and on a later pass by the
   FORM and ILBM codes at its start. */
int __cdecl img_readilbm_Recognize(char *filename, int pass)
{
    int len;
    void *file;
    char header[12];

    len = (int)strlen(filename);
    if (len > 4 && _strcmpi(filename + len - 4, ".lbm") == 0) {
        return 1;
    }
    if (pass != 0) {
        file = img_readilbm_file->open(filename, "rb");
        if (file != NULL) {
            img_readilbm_file->read(file, header, sizeof(header));
            img_readilbm_file->close(file);
            /* note: a chunky file's code is "PBM ", which this test does not take */
            if (memcmp(header, "FORM", 4) == 0 && memcmp(header + 8, "ILBM", 4) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens an ILBM or PBM file, reads up to its bitmap header and hands back a new reader handle;
   0 or a negative error. */
int __cdecl img_readilbm_Open(void **handle, char *filename)
{
    img_readilbm_handle *ilbm;
    int file_size;
    int form_type;
    int err = 0;

    ilbm = img_readilbm_memory->alloc(sizeof(img_readilbm_handle), "F:\\btm\\INSANE\\source\\image\\Readilbm.c", 242);
    if (ilbm != NULL) {
        ilbm->file = img_readilbm_file->open(filename, "rb");
        if (ilbm->file != NULL) {
            img_readilbm_file->seek(ilbm->file, 0, SEEK_END);
            file_size = img_readilbm_file->tell(ilbm->file);
            img_readilbm_file->seek(ilbm->file, 8, SEEK_SET);
            form_type = img_readilbm_file->getc(ilbm->file) << 24;
            form_type |= img_readilbm_file->getc(ilbm->file) << 16;
            form_type |= img_readilbm_file->getc(ilbm->file) << 8;
            form_type |= img_readilbm_file->getc(ilbm->file);
            ilbm->form_type = form_type;
            if (ilbm->form_type == ID_ILBM || ilbm->form_type == ID_PBM) {
                do {
                    img_readilbm_ReadChunkHeader(ilbm->file, &ilbm->chunk);
                    switch (ilbm->chunk.id) {
                    case ID_BMHD:
                        img_readilbm_ReadBmhd(ilbm->file, &ilbm->bmhd);
                        ilbm->frame_index = 0;
                        ilbm->num_frames = img_readauto_CountFrames(img_readilbm_file, filename);
                        strcpy(ilbm->filename, filename);
                        *handle = ilbm;
                        return 0;
                    default:
                        break;
                    }
                    img_readilbm_file->seek(ilbm->file, ilbm->chunk.size, SEEK_CUR);
                    if ((ilbm->chunk.size & 1) != 0) {
                        img_readilbm_file->getc(ilbm->file);
                    }
                } while (img_readilbm_file->tell(ilbm->file) < file_size - 1);
                img_readilbm_lecshare->Printf("img_readilbm_Open: File does not contain a BMHD chunk.");
                err = -0x6a;
            } else {
                err = -0x66;
                img_readilbm_lecshare->Printf("img_readilbm_Open: File is not an ILBM or PBM.");
            }
            img_readilbm_file->close(ilbm->file);
        } else {
            err = -0x67;
        }
        if (ilbm != NULL) {
            img_readilbm_memory->free(ilbm, "F:\\btm\\INSANE\\source\\image\\Readilbm.c", 298);
        }
        ilbm = NULL;
    } else {
        err = -0x65;
        img_readilbm_lecshare->Printf("img_readilbm_Open: Cannot allocate work buffer");
    }
    return err;
}

/* Closes the image file, frees the reader handle and clears the caller's pointer to it. */
void __cdecl img_readilbm_Close(void **handle)
{
    img_readilbm_handle *ilbm = *handle;

    if (ilbm != NULL) {
        img_readilbm_file->close(ilbm->file);
        if (ilbm != NULL) {
            img_readilbm_memory->free(ilbm, "F:\\btm\\INSANE\\source\\image\\Readilbm.c", 319);
        }
        ilbm = NULL;
        *handle = NULL;
    }
}

/* Returns the image size, speed, pixel format and frame count through optional pointers. */
int __cdecl img_readilbm_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readilbm_handle *ilbm = handle;

    if (ilbm == NULL) {
        return -0x69;
    }
    if (width != NULL) {
        *width = ilbm->bmhd.width;
    }
    if (height != NULL) {
        *height = ilbm->bmhd.height;
    }
    if (frames != NULL) {
        *frames = ilbm->num_frames;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        *format = 0;
    }
    return 0;
}

/* Decodes the next frame into a bitmap and a palette, either of which may be missing: the first
   from the open file, each later one from the next file of the numbered sequence. */
int __cdecl img_readilbm_GetFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_readilbm_handle *ilbm = handle;
    int file_size;
    int pos;
    int err = -0x6b;

    if (ilbm->frame_index++ != 0) {
        img_readauto_NextName(ilbm->next_filename, ilbm->filename, ilbm->frame_index - 1);
        strcpy(ilbm->filename, ilbm->next_filename);
        return img_readilbm_Load(bitmap, palette, ilbm->next_filename);
    }

    pos = img_readilbm_file->tell(ilbm->file);
    img_readilbm_file->seek(ilbm->file, 0, SEEK_END);
    file_size = img_readilbm_file->tell(ilbm->file);
    img_readilbm_file->seek(ilbm->file, pos, SEEK_SET);
    do {
        img_readilbm_ReadChunkHeader(ilbm->file, &ilbm->chunk);
        pos = img_readilbm_file->tell(ilbm->file);
        switch (ilbm->chunk.id) {
        case ID_CMAP:
            if (palette != NULL) {
                img_readilbm_ReadCmap(ilbm->file, &ilbm->chunk, palette, 768);
            }
            break;
        case ID_BODY:
            err = 0;
            if (bitmap != NULL) {
                /* note: the bitmap's width, not its pitch, is the distance between rows */
                switch (ilbm->form_type) {
                case ID_PBM:
                    img_readilbm_ReadBody(ilbm->file, &ilbm->bmhd, bitmap->data, (int)bitmap->width, (int)bitmap->height);
                    break;
                case ID_ILBM:
                    img_readilbm_ReadPlanarBody(ilbm->file, &ilbm->bmhd, bitmap->data, (int)bitmap->width, (int)bitmap->height);
                    break;
                default:
                    break;
                }
            }
            break;
        default:
            break;
        }
        img_readilbm_file->seek(ilbm->file, pos + ilbm->chunk.size, SEEK_SET);
        if ((ilbm->chunk.size & 1) != 0) {
            img_readilbm_file->getc(ilbm->file);
        }
    } while (img_readilbm_file->tell(ilbm->file) < file_size - 1);
    return err;
}

/* Reads one image file into a bitmap and a palette: Open, GetFrame, Close. */
int __cdecl img_readilbm_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_readilbm_Open(&handle, filename);
    if (err == 0) {
        err = img_readilbm_GetFrame(handle, bitmap, palette);
        img_readilbm_Close(&handle);
    }
    return err;
}

/* Reads an IFF chunk header: the four-character id and the length, both big-endian. */
void __cdecl img_readilbm_ReadChunkHeader(void *file, img_readilbm_chunk *chunk)
{
    int value;

    value = img_readilbm_file->getc(file) << 24;
    value |= img_readilbm_file->getc(file) << 16;
    value |= img_readilbm_file->getc(file) << 8;
    value |= img_readilbm_file->getc(file);
    chunk->id = value;
    value = img_readilbm_file->getc(file) << 24;
    value |= img_readilbm_file->getc(file) << 16;
    value |= img_readilbm_file->getc(file) << 8;
    value |= img_readilbm_file->getc(file);
    chunk->size = value;
}

/* Reads the chunky rows of a BODY chunk, raw or run-length packed, and copies the first `rows` of
   them to dst, each cut to the pitch. */
void __cdecl img_readilbm_ReadBody(void *file, img_readilbm_bmhd *header, byte *dst, int pitch, int rows)
{
    int row;
    int x;
    byte *dst_row;

    switch (header->compression) {
    case 0:
        for (row = 0; row < header->height; row++) {
            /* note: unlike the packed rows, a raw row is not held to the row buffer's size */
            for (x = 0; x < header->width; x++) {
                img_readilbm_row_buffer[x] = (byte)img_readilbm_file->getc(file);
            }
            if (row < rows) {
                dst_row = dst + row * pitch;
                memory_copy(dst_row, img_readilbm_row_buffer, header->width < pitch ? header->width : pitch);
            }
        }
        break;
    case 1:
        for (row = 0; row < header->height; row++) {
            img_readilbm_UnpackByteRun(file, header->width, img_readilbm_row_buffer);
            if (row < rows) {
                dst_row = dst + row * pitch;
                memory_copy(dst_row, img_readilbm_row_buffer, header->width < pitch ? header->width : pitch);
            }
        }
        break;
    default:
        break;
    }
}

/* Unpacks one run-length packed row into dst: a count byte under 0x80 is followed by that many
   plus one literal bytes, one of 0x80 and above by a byte to repeat 0x101 minus it times. */
void __cdecl img_readilbm_UnpackByteRun(void *file, int max_bytes, byte *dst)
{
    int value;
    int count;
    int written;

    /* The length is tested between runs only, and the longest run is 129 bytes: this cap keeps the
       last one inside the 2000-byte row buffer. */
    if (max_bytes > 1870) {
        max_bytes = 1870;
    }
    written = 0;
    do {
        value = img_readilbm_file->getc(file);
        if (value < 0x80) {
            /* note: a getc that returns -1 at the file's end makes the count 0, and the loop then
               runs through the whole range of an int */
            count = value + 1;
            do {
                *dst = (byte)img_readilbm_file->getc(file);
                dst++;
                written++;
                count--;
            } while (count != 0);
        } else {
            /* note: 0x80 is a run of 129 here; the format has it as no operation */
            count = 0x100 - value;
            value = img_readilbm_file->getc(file);
            do {
                *dst = (byte)value;
                dst++;
                written++;
            } while (count-- != 0);
        }
    } while (written < max_bytes);
}

/* Reads the planar rows of a BODY chunk, raw or run-length packed, and turns the first `rows` of
   them into one byte per pixel at dst. */
void __cdecl img_readilbm_ReadPlanarBody(void *file, img_readilbm_bmhd *bmhd, byte *dst, int pitch, int rows)
{
    int plane_bytes;
    byte compressed;
    int row;
    int at;

    /* note: from the pitch the caller gives, the bitmap's width, not from the image's in the header */
    plane_bytes = ((pitch + 15) >> 4) * 2;
    compressed = 1;
    switch (bmhd->compression) {
    case 0:
        compressed = 0;
        break;
    case 1:
        break;
    default:
        return;
    }
    for (row = 0; row < bmhd->height; row++) {
        if (compressed) {
            img_readilbm_UnpackByteRun(file, plane_bytes * bmhd->num_planes, img_readilbm_row_buffer);
        } else {
            for (at = 0; at < plane_bytes * bmhd->num_planes; at++) {
                img_readilbm_row_buffer[at] = (byte)img_readilbm_file->getc(file);
            }
        }
        if (row < rows) {
            img_readilbm_UnpackPlanes(img_readilbm_row_buffer, dst + pitch * row, bmhd->num_planes,
                                      pitch < bmhd->width ? pitch : bmhd->width);
        }
    }
}

/* Turns one row of bit planes into one byte per pixel: a pixel's bit in plane p becomes bit p of
   its byte. dst gets width rounded up to a multiple of 16 bytes. */
void __cdecl img_readilbm_UnpackPlanes(byte *planes, byte *dst, int num_planes, int width)
{
    int plane_bytes;
    int at;
    int bit;
    int plane;
    int plane_bit;
    byte pixel;

    plane_bytes = (width + 15) / 16 * 2;
    for (at = 0; at < plane_bytes; at++) {
        for (bit = 0; bit < 8; bit++) {
            pixel = 0;
            plane_bit = 1;
            for (plane = 0; plane < num_planes; plane++) {
                if ((planes[at + plane_bytes * plane] & img_readilbm_plane_masks[bit]) != 0) {
                    pixel += (byte)plane_bit;
                }
                plane_bit <<= 1;
            }
            *dst = pixel;
            dst++;
        }
    }
}

/* Reads a CMAP chunk into a palette: three channel bytes per entry and a fourth of 0xff, up to
   max_bytes channels; the rest of the chunk is read and dropped. */
void __cdecl img_readilbm_ReadCmap(void *file, img_readilbm_chunk *chunk, uint *palette, int max_bytes)
{
    byte *dst = (byte *)palette;
    int at;

    for (at = 0; at < chunk->size; at++) {
        if (at < max_bytes) {
            *dst = (byte)img_readilbm_file->getc(file);
            dst++;
            if (at % 3 == 2) {
                *dst = 0xff;
                dst++;
            }
        } else {
            img_readilbm_file->getc(file);
        }
    }
}

/* Reads a BMHD chunk and turns its 16-bit fields from big-endian in place. */
void __cdecl img_readilbm_ReadBmhd(void *file, img_readilbm_bmhd *bmhd)
{
    img_readilbm_file->read(file, bmhd, sizeof(img_readilbm_bmhd));
    bmhd->width = (short)BIG_ENDIAN_16(bmhd->width);
    bmhd->height = (short)BIG_ENDIAN_16(bmhd->height);
    bmhd->x = (short)BIG_ENDIAN_16(bmhd->x);
    bmhd->y = (short)BIG_ENDIAN_16(bmhd->y);
    bmhd->transparent_color = (short)BIG_ENDIAN_16(bmhd->transparent_color);
    bmhd->page_width = (short)BIG_ENDIAN_16(bmhd->page_width);
    bmhd->page_height = (short)BIG_ENDIAN_16(bmhd->page_height);
}
