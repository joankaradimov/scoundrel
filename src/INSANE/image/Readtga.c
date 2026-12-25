#include "rs3d_decls.h"

/* readtga.c: INSANE's reader for Targa files of 8, 16, 24 and 32 bits, raw or run-length packed, a LecShare
   module. It decodes into a bitmap of its own and copies that into the caller's, turning an image that is
   stored from the bottom row up. Files whose names differ only in a running number are read as the frames of
   one animation (see readauto.c). */

#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif

/* The two bits of a Targa descriptor that say where the first stored pixel belongs. */
#ifndef TGA_FIRST_PIXEL_RIGHT
#define TGA_FIRST_PIXEL_RIGHT 0x10
#endif
#ifndef TGA_FIRST_PIXEL_TOP
#define TGA_FIRST_PIXEL_TOP 0x20
#endif

/* Converts a 16-bit value of the file, low byte first, to the machine's order: nothing to do here. */
#ifndef LITTLE_ENDIAN_16
#define LITTLE_ENDIAN_16(value) (value)
#endif

/* The bytes a pixel or a color map entry of that many bits takes in the file. */
#ifndef BYTES_FOR_BITS
#define BYTES_FOR_BITS(bits) ((bits) <= 8 ? 1 : (bits) <= 16 ? 2 : (bits) <= 24 ? 3 : 4)
#endif

/* readanim_services.Info: the first number that asks for a file extension; this reader has only one */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* Pixel types of the bitmap services' alloc. */
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif
#ifndef BITMAP_TYPE_RGB555
#define BITMAP_TYPE_RGB555 2
#endif
#ifndef BITMAP_TYPE_RGB888
#define BITMAP_TYPE_RGB888 4
#endif
#ifndef BITMAP_TYPE_ARGB1555
#define BITMAP_TYPE_ARGB1555 5
#endif
#ifndef BITMAP_TYPE_ARGB8888
#define BITMAP_TYPE_ARGB8888 6
#endif

/* LECMODULE Register slot: keeps the service table and the config string and registers the module's
   two interfaces. Always returns 0. */
int __cdecl img_readtga_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readtga_lecshare = lecshare;
    img_readtga_module_config = config;
    lecshare->Register("LECMODULE=insane_readtga", &img_readtga_lecmodule_interface);
    img_readtga_lecshare->Register("READANIM=insane_tga", &img_readtga_interface);
    return 0;
}

/* LECMODULE Unregister slot: takes back what img_readtga_Register registered. */
void __cdecl img_readtga_Unregister(void)
{
    img_readtga_lecshare->Unregister("READANIM=insane_tga");
    img_readtga_lecshare->Unregister("LECMODULE=insane_readtga");
}

/* LECMODULE Startup slot: subscribes the memory, file and bitmap services. Returns 0, or -1 with a
   message for the first one it did not get; the others stay subscribed. */
int __cdecl img_readtga_Startup(void)
{
    img_readtga_memory = img_readtga_lecshare->Subscribe("MEMORY.workspace", img_readtga_module_config);
    img_readtga_file = img_readtga_lecshare->Subscribe("FILE.io", img_readtga_module_config);
    img_readtga_bitmap = img_readtga_lecshare->Subscribe("BITMAP.work", img_readtga_module_config);

    if (img_readtga_memory == NULL) {
        img_readtga_lecshare->Printf("ReadTga Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readtga_file == NULL) {
        img_readtga_lecshare->Printf("ReadTga Module: Cannot allocate file services.");
        return -1;
    }
    if (img_readtga_bitmap == NULL) {
        img_readtga_lecshare->Printf("ReadTga Module: Cannot allocate bitmap services.");
        return -1;
    }
    return 0;
}

/* LECMODULE Shutdown slot: hands the three services back. */
void __cdecl img_readtga_Shutdown(void)
{
    img_readtga_lecshare->Unsubscribe(img_readtga_memory);
    img_readtga_lecshare->Unsubscribe(img_readtga_file);
    img_readtga_lecshare->Unsubscribe(img_readtga_bitmap);
}

/* Returns a text about the reader: 0 its name, 1 a short and 2 a long description, 100 the file
   extension; an empty string for any other index. */
char * __cdecl img_readtga_Info(int what)
{
    switch (what) {
    case 0:
        return "Targa";
    case 1:
        return "Reads Targa (.TGA) files.";
    case 2:
        return "This module reads 8,16,24,and 32-bit Targa files. If multiple numerically-sequenced files are available, they will be treated as as a single animation.";
    case READANIM_INFO_EXTENSION:
        return ".TGA";
    default:
        return "";
    }
}

/* Returns 1 for a file name that ends in ".tga", in any case, otherwise 0. The file is not opened,
   whatever the pass. */
int __cdecl img_readtga_Recognize(char *filename, int pass)
{
    int length = strlen(filename);

    if (length > 3 && _strcmpi(filename + length - 4, ".tga") == 0) {
        return 1;
    }
    return 0;
}

/* Opens a Targa file, reads its header and counts the files of the numbered sequence it starts.
   Returns 0 with the reader's handle in *handle, -103 when the file does not open and -1 when there
   is no memory; *handle is written only on success. */
int __cdecl img_readtga_Open(void **handle, char *filename)
{
    img_readtga_handle *tga;
    int err = 0;

    tga = img_readtga_memory->alloc(sizeof(img_readtga_handle), "F:\\btm\\INSANE\\source\\image\\Readtga.c", 205);
    err = tga != NULL ? 0 : -1;
    if (err == 0) {
        tga->file = img_readtga_file->open(filename, "rb");
        if (tga->file != NULL) {
            img_readtga_file->read(tga->file, &tga->header, sizeof(tga->header));
            tga->header.color_map_first = LITTLE_ENDIAN_16(tga->header.color_map_first);
            tga->header.color_map_length = LITTLE_ENDIAN_16(tga->header.color_map_length);
            tga->header.x_origin = LITTLE_ENDIAN_16(tga->header.x_origin);
            tga->header.y_origin = LITTLE_ENDIAN_16(tga->header.y_origin);
            tga->header.width = LITTLE_ENDIAN_16(tga->header.width);
            tga->header.height = LITTLE_ENDIAN_16(tga->header.height);
            tga->frame_index = 0;
            tga->num_frames = img_readauto_CountFrames(img_readtga_file, filename);
            strcpy(tga->filename, filename);
            *handle = tga;
            return 0;
        }
        err = -103;
        if (tga != NULL) {
            img_readtga_memory->free(tga, "F:\\btm\\INSANE\\source\\image\\Readtga.c", 232);
        }
        tga = NULL;
    }
    return err;
}

/* Closes the file, frees the reader's handle and sets *handle to NULL. Nothing happens when handle
   or *handle is NULL. */
void __cdecl img_readtga_Close(void **handle)
{
    if (handle != NULL && *handle != NULL) {
        img_readtga_handle *tga = *handle;

        if (tga->file != NULL) {
            img_readtga_file->close(tga->file);
        }
        if (*handle != NULL) {
            img_readtga_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\Readtga.c", 255);
        }
        *handle = NULL;
    }
}

/* Stores what each pointer that is not NULL asks for: the size of the first image, the speed (always
   100000), the number of files in the sequence, and in *format the type a bitmap needs to hold the
   image, as the bitmap services' alloc takes it. Returns 0, or -105 when handle is NULL. */
int __cdecl img_readtga_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readtga_handle *tga = handle;

    if (handle == NULL) {
        return -105;
    }
    if (width != NULL) {
        *width = tga->header.width;
    }
    if (height != NULL) {
        *height = tga->header.height;
    }
    if (frames != NULL) {
        *frames = tga->num_frames;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        if (tga->header.pixel_depth <= 8) {
            *format = BITMAP_TYPE_INDEXED;
        } else if (tga->header.pixel_depth <= 15) {
            *format = BITMAP_TYPE_RGB555;
        } else if (tga->header.pixel_depth <= 16) {
            *format = BITMAP_TYPE_ARGB1555;
        } else if (tga->header.pixel_depth <= 24) {
            *format = BITMAP_TYPE_RGB888;
        } else {
            *format = BITMAP_TYPE_ARGB8888;
        }
    }
    return 0;
}

/* Reads the next frame into dst and its color map into palette (256 entries, red in the low byte);
   either can be NULL. The first call reads the open file, each later one opens the next file of the
   sequence and reads that. Returns 0, -101 when there is no memory for the image, or what
   img_readtga_Load returns.
   A palette is left as it is when the file has no color map or one with entries of another size than
   15, 16, 24 or 32 bits, and past the map's own entries. */
int __cdecl img_readtga_GetFrame(void *handle, bitmap *dst, uint *palette)
{
    img_readtga_handle *tga = handle;
    byte entry[4];
    int i;

    if (tga->frame_index++ != 0) {
        /* note: the result is not looked at: with no next name, next_filename keeps what it held or
           gets the raised number without the extension */
        img_readauto_NextName(tga->next_filename, tga->filename, tga->frame_index - 1);
        strcpy(tga->filename, tga->next_filename);
        return img_readtga_Load(dst, palette, tga->next_filename);
    }

    if (palette != NULL && tga->header.color_map_type != 0) {
        img_readtga_file->seek(tga->file, tga->header.id_length + 18, SEEK_SET);
        switch (tga->header.color_map_entry_size) {
        default:
            img_readtga_file->seek(tga->file,
                                   tga->header.color_map_length * BYTES_FOR_BITS(tga->header.color_map_entry_size),
                                   SEEK_CUR);
            break;
        case 15:
        case 16:
            for (i = 0; i < tga->header.color_map_length; i++) {
                img_readtga_file->read(tga->file, entry, 2);
                if (i < 256) {
                    palette[i] = ((entry[1] << 1) & 0xf8)
                               | (((entry[1] << 6) | (entry[0] >> 2)) & 0xf8) << 8
                               | ((entry[0] << 3) & 0xff) << 16
                               | 0xff000000;
                }
            }
            break;
        case 24:
            for (i = 0; i < tga->header.color_map_length; i++) {
                img_readtga_file->read(tga->file, entry, 3);
                if (i < 256) {
                    palette[i] = entry[2] | entry[1] << 8 | entry[0] << 16 | 0xff000000;
                }
            }
            break;
        case 32:
            for (i = 0; i < tga->header.color_map_length; i++) {
                img_readtga_file->read(tga->file, entry, 4);
                if (i < 256) {
                    palette[i] = entry[2] | entry[1] << 8 | entry[0] << 16 | (uint)entry[3] << 24;
                }
            }
            break;
        }
    } else {
        /* note: the image id is skipped only above; here a file that has one is read from the wrong
           place */
        img_readtga_file->seek(tga->file,
                               tga->header.color_map_length * BYTES_FOR_BITS(tga->header.color_map_entry_size),
                               SEEK_CUR);
    }

    if (dst != NULL) {
        int width = tga->header.width;
        int height = tga->header.height;
        int pixel_size = BYTES_FOR_BITS(tga->header.pixel_depth);
        int data_size = width * height * pixel_size;
        bitmap *work = NULL;

        switch (pixel_size) {
        case 1:
            img_readtga_bitmap->alloc(&work, width, height, BITMAP_TYPE_INDEXED);
            break;
        case 2:
            /* note: 16-bit pixels too, which img_readtga_GetInfo gives BITMAP_TYPE_ARGB1555 */
            img_readtga_bitmap->alloc(&work, width, height, BITMAP_TYPE_RGB555);
            break;
        case 3:
            img_readtga_bitmap->alloc(&work, width, height, BITMAP_TYPE_RGB888);
            break;
        case 4:
            img_readtga_bitmap->alloc(&work, width, height, BITMAP_TYPE_ARGB8888);
            break;
        }
        if (work == NULL) {
            img_readtga_lecshare->Printf("img_readtga_GetFrame: Can't allocate work memory.");
            return -101;
        }

        /* image types from 9 on are the run-length encoded ones */
        if (tga->header.image_type >= 9) {
            img_readtga_ReadRLE(tga->file, work->data, pixel_size, width * height);
        } else {
            img_readtga_file->read(tga->file, work->data, data_size);
        }

        /* note: an image stored from the bottom right is mirrored in one direction only, one stored
           from the top right in both, the second time from dst onto itself: the two cases look
           exchanged */
        switch (tga->header.descriptor & (TGA_FIRST_PIXEL_RIGHT | TGA_FIRST_PIXEL_TOP)) {
        case 0:
            bitmap_blit_flip_y(dst, NULL, 0, 0, work, NULL);
            break;
        case TGA_FIRST_PIXEL_RIGHT:
            bitmap_blit_flip_x(dst, NULL, 0, 0, work, NULL);
            break;
        case TGA_FIRST_PIXEL_TOP:
            bitmap_blit(dst, NULL, 0, 0, work, NULL);
            break;
        case TGA_FIRST_PIXEL_RIGHT | TGA_FIRST_PIXEL_TOP:
            bitmap_blit_flip_x(dst, NULL, 0, 0, work, NULL);
            bitmap_blit_flip_y(dst, NULL, 0, 0, dst, NULL);
            break;
        }
        img_readtga_bitmap->free(&work);
    }
    return 0;
}

/* Unpacks count pixels of bpp bytes each (1 to 4) from the file's run-length packets into dst: a
   packet byte with bit 7 set repeats the next pixel, one without is followed by that many pixels as
   they are; the other seven bits are the number of pixels less one. Returns 0, or -1 when the file
   ends where a packet should start. The last packet is not cut to count: it can write past it. */
int __cdecl img_readtga_ReadRLE(void *file, void *dst, int bpp, int count)
{
    byte *out = dst;

    while (count > 0) {
        int run;
        int packet = img_readtga_file->getc(file);

        if (packet == -1) {
            return -1;
        }
        if (packet & 0x80) {
            int pixel8;
            ushort pixel16;
            uint pixel32;

            run = (packet & 0x7f) + 1;
            count -= run;
            switch (bpp) {
            case 1:
                pixel8 = img_readtga_file->getc(file);
                memory_fill(out, (byte)pixel8, run);
                out += run;
                break;
            case 2:
                img_readtga_file->read(file, &pixel16, 2);
                while (run-- > 0) {
                    *(ushort *)out = pixel16;
                    out += 2;
                }
                break;
            case 3:
                img_readtga_file->read(file, &pixel8, 1);
                img_readtga_file->read(file, &pixel16, 2);
                while (run-- > 0) {
                    *out = (byte)pixel8;
                    out++;
                    *(ushort *)out = pixel16;
                    out += 2;
                }
                break;
            case 4:
                img_readtga_file->read(file, &pixel32, 4);
                while (run-- > 0) {
                    *(uint *)out = pixel32;
                    out += 4;
                }
                break;
            }
        } else {
            run = (packet & 0x7f) + 1;
            count -= run;
            img_readtga_file->read(file, out, run * bpp);
            out += run * bpp;
        }
    }
    return 0;
}

/* Reads the first frame of a file into dst and palette, either of which can be NULL, and closes the
   file again. Returns 0 or the error of img_readtga_Open or img_readtga_GetFrame. */
int __cdecl img_readtga_Load(bitmap *dst, uint *palette, char *filename)
{
    void *handle;
    int err = img_readtga_Open(&handle, filename);

    if (err == 0) {
        err = img_readtga_GetFrame(handle, dst, palette);
        img_readtga_Close(&handle);
    }
    return err;
}
