#include "rs3d_decls.h"

/* readbm.c: INSANE's reader for BM files, the images of Jedi Knight by the module's own description, a
   LecShare module. One file can hold several images, each with its own size, which are read as the frames of
   an animation; a palette for all of them, where the file has one, lies at its end. The header tells how
   many bits a pixel has and where its colors lie in them; the pixels are converted to the type of the
   caller's bitmap. */

#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* The first four bytes of a BM file, "BM" and two spaces, as one number. */
#ifndef BM_MAGIC
#define BM_MAGIC 0x424d2020
#endif
#ifndef BM_MAGIC_OF
#define BM_MAGIC_OF(bytes) ((uint)(bytes)[0] << 24 | (uint)(bytes)[1] << 16 | (uint)(bytes)[2] << 8 | (uint)(bytes)[3])
#endif

/* Converts a 32-bit value of the file, low byte first, to the machine's order: nothing to do here. */
#ifndef LITTLE_ENDIAN_32
#define LITTLE_ENDIAN_32(value) (value)
#endif

/* The bytes a pixel of that many bits takes in the file. */
#ifndef BYTES_FOR_BITS
#define BYTES_FOR_BITS(bits) ((bits) <= 8 ? 1 : (bits) <= 16 ? 2 : (bits) <= 24 ? 3 : 4)
#endif

/* readanim_services.Info: the index of the file extension. */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* The types of a bitmap, as the bitmap services' alloc takes them. */
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif
#ifndef BITMAP_TYPE_RGB555
#define BITMAP_TYPE_RGB555 2
#endif
#ifndef BITMAP_TYPE_RGB565
#define BITMAP_TYPE_RGB565 3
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
#ifndef BITMAP_TYPE_BGR555
#define BITMAP_TYPE_BGR555 7
#endif
#ifndef BITMAP_TYPE_BGR565
#define BITMAP_TYPE_BGR565 8
#endif
#ifndef BITMAP_TYPE_BGR888
#define BITMAP_TYPE_BGR888 9
#endif
#ifndef BITMAP_TYPE_ABGR1555
#define BITMAP_TYPE_ABGR1555 10
#endif
#ifndef BITMAP_TYPE_ABGR8888
#define BITMAP_TYPE_ABGR8888 11
#endif

/* LECMODULE Register slot: keeps the service table and the config string and registers the module's
   two interfaces. Always returns 0. */
int __cdecl img_readbm_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readbm_lecshare = lecshare;
    img_readbm_module_config = config;
    lecshare->Register("LECMODULE=insane_readbm", &img_readbm_lecmodule_interface);
    img_readbm_lecshare->Register("READANIM=insane_bm", &img_readbm_interface);
    return 0;
}

/* LECMODULE Unregister slot: takes back what img_readbm_Register registered. */
void __cdecl img_readbm_Unregister(void)
{
    img_readbm_lecshare->Unregister("READANIM=insane_bm");
    img_readbm_lecshare->Unregister("LECMODULE=insane_readbm");
}

/* LECMODULE Startup slot: subscribes the memory, file and bitmap services. Returns 0, or -1 with a
   message for the first one it did not get; the others stay subscribed. */
int __cdecl img_readbm_Startup(void)
{
    img_readbm_memory = img_readbm_lecshare->Subscribe("MEMORY.workspace", img_readbm_module_config);
    img_readbm_file = img_readbm_lecshare->Subscribe("FILE.io", img_readbm_module_config);
    img_readbm_bitmap = img_readbm_lecshare->Subscribe("BITMAP.workspace", img_readbm_module_config);

    if (img_readbm_memory == NULL) {
        img_readbm_lecshare->Printf("ReadBm Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readbm_file == NULL) {
        img_readbm_lecshare->Printf("ReadBm Module: Cannot allocate file services.");
        return -1;
    }
    if (img_readbm_bitmap == NULL) {
        img_readbm_lecshare->Printf("ReadBm Module: Cannot allocate bitmap services.");
        return -1;
    }
    return 0;
}

/* LECMODULE Shutdown slot: hands the three services back. */
void __cdecl img_readbm_Shutdown(void)
{
    img_readbm_lecshare->Unsubscribe(img_readbm_memory);
    img_readbm_lecshare->Unsubscribe(img_readbm_file);
    img_readbm_lecshare->Unsubscribe(img_readbm_bitmap);
}

/* Returns a text about the reader: 0 its name, 1 a short and 2 a long description, 100 the file
   extension; an empty string for any other index. */
char * __cdecl img_readbm_Info(int what)
{
    switch (what) {
    case 0:
        return "Std BM";
    case 1:
        return "Reads Std BM files.";
    case 2:
        return "This module reads Std (Jedi Knight) BM files. ";
    case READANIM_INFO_EXTENSION:
        return ".BM";
    default:
        return "";
    }
}

/* Returns 1 for a file name of four characters or more that ends in ".bm", in any case, and when
   pass is not 0 also for a file that starts with the BM magic; otherwise 0. */
int __cdecl img_readbm_Recognize(char *filename, int pass)
{
    int length = strlen(filename);

    if (length > 3 && _strcmpi(filename + length - 3, ".bm") == 0) {
        return 1;
    }
    if (pass != 0) {
        void *file = img_readbm_file->open(filename, "rb");

        if (file != NULL) {
            byte magic[4];

            img_readbm_file->read(file, magic, 4);
            img_readbm_file->close(file);
            if (BM_MAGIC_OF(magic) == BM_MAGIC) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens a BM file and reads its header and the size of its first image. Returns 0 with the reader's
   handle in *handle, -102 when the file is no BM file, -103 when it does not open and -1 when there
   is no memory; *handle is written only on success. */
int __cdecl img_readbm_Open(void **handle, char *filename)
{
    img_readbm_handle *bm;
    int err = 0;

    bm = img_readbm_memory->alloc(sizeof(img_readbm_handle), "F:\\btm\\INSANE\\source\\image\\Readbm.c", 212);
    err = bm != NULL ? 0 : -1;
    if (err == 0) {
        bm->file = img_readbm_file->open(filename, "rb");
        if (bm->file != NULL) {
            bm->header.magic[0] = 0;
            img_readbm_file->read(bm->file, &bm->header, sizeof(bm->header));
            img_readbm_file->read(bm->file, &bm->image, sizeof(bm->image));
            bm->header.field_0x4 = LITTLE_ENDIAN_32(bm->header.field_0x4);
            bm->header.compression = LITTLE_ENDIAN_32(bm->header.compression);
            bm->header.palette_type = LITTLE_ENDIAN_32(bm->header.palette_type);
            bm->header.num_images = LITTLE_ENDIAN_32(bm->header.num_images);
            bm->header.field_0x14 = LITTLE_ENDIAN_32(bm->header.field_0x14);
            bm->header.field_0x18 = LITTLE_ENDIAN_32(bm->header.field_0x18);
            bm->header.field_0x1c = LITTLE_ENDIAN_32(bm->header.field_0x1c);
            bm->header.bits_per_pixel = LITTLE_ENDIAN_32(bm->header.bits_per_pixel);
            bm->header.red_bits = LITTLE_ENDIAN_32(bm->header.red_bits);
            bm->header.green_bits = LITTLE_ENDIAN_32(bm->header.green_bits);
            bm->header.blue_bits = LITTLE_ENDIAN_32(bm->header.blue_bits);
            bm->header.red_shift = LITTLE_ENDIAN_32(bm->header.red_shift);
            bm->header.green_shift = LITTLE_ENDIAN_32(bm->header.green_shift);
            bm->header.blue_shift = LITTLE_ENDIAN_32(bm->header.blue_shift);
            bm->header.red_loss = LITTLE_ENDIAN_32(bm->header.red_loss);
            bm->header.green_loss = LITTLE_ENDIAN_32(bm->header.green_loss);
            bm->header.blue_loss = LITTLE_ENDIAN_32(bm->header.blue_loss);
            bm->header.alpha_bits = LITTLE_ENDIAN_32(bm->header.alpha_bits);
            bm->header.alpha_shift = LITTLE_ENDIAN_32(bm->header.alpha_shift);
            bm->header.alpha_loss = LITTLE_ENDIAN_32(bm->header.alpha_loss);
            if (BM_MAGIC_OF(bm->header.magic) == BM_MAGIC) {
                bm->frame_index = 0;
                *handle = bm;
                return 0;
            }
            err = -102;
            img_readbm_file->close(bm->file);
        } else {
            err = -103;
        }
        if (bm != NULL) {
            img_readbm_memory->free(bm, "F:\\btm\\INSANE\\source\\image\\Readbm.c", 263);
        }
        bm = NULL;
    }
    return err;
}

/* Closes the file, frees the reader's handle and sets *handle to NULL. Nothing happens when handle
   or *handle is NULL. */
void __cdecl img_readbm_Close(void **handle)
{
    if (handle != NULL && *handle != NULL) {
        img_readbm_handle *bm = *handle;

        if (bm->file != NULL) {
            img_readbm_file->close(bm->file);
        }
        if (*handle != NULL) {
            img_readbm_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\Readbm.c", 286);
        }
        *handle = NULL;
    }
}

/* Stores what each pointer that is not NULL asks for: the size of the image read last (the first
   one after img_readbm_Open), the speed (always 100000), the number of images, and in *format the
   type a bitmap needs to hold them, as the bitmap services' alloc takes it; *format is left as it is
   for a color mode outside 0 to 4. Returns 0, or -105 when handle is NULL. */
int __cdecl img_readbm_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readbm_handle *bm = handle;

    if (handle == NULL) {
        return -105;
    }
    if (width != NULL) {
        *width = bm->image.width;
    }
    if (height != NULL) {
        *height = bm->image.height;
    }
    if (frames != NULL) {
        *frames = bm->header.num_images;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        /* note: the BGR types are the RGB ones with red and blue exchanged, which the shifts would tell;
           the member tested is the blue loss, by the order img_readbm_GetFrame passes them in */
        switch (bm->header.color_mode) {
        case 0:
            *format = BITMAP_TYPE_INDEXED;
            break;
        case 1:
            if (bm->header.bits_per_pixel == 15) {
                if (bm->header.blue_loss == 0) {
                    *format = BITMAP_TYPE_RGB555;
                } else {
                    *format = BITMAP_TYPE_BGR555;
                }
            } else if (bm->header.bits_per_pixel == 16) {
                if (bm->header.blue_loss == 0) {
                    *format = BITMAP_TYPE_RGB565;
                } else {
                    *format = BITMAP_TYPE_BGR565;
                }
            } else if (bm->header.blue_loss == 0) {
                *format = BITMAP_TYPE_RGB888;
            } else {
                *format = BITMAP_TYPE_BGR888;
            }
            break;
        case 2:
            if (bm->header.bits_per_pixel == 16) {
                if (bm->header.blue_loss == 0) {
                    *format = BITMAP_TYPE_ARGB1555;
                } else {
                    *format = BITMAP_TYPE_ABGR1555;
                }
            } else if (bm->header.blue_loss == 0) {
                *format = BITMAP_TYPE_ARGB8888;
            } else {
                *format = BITMAP_TYPE_ABGR8888;
            }
            break;
        case 3:
        case 4:
            *format = BITMAP_TYPE_ARGB8888;
            break;
        }
    }
    return 0;
}

/* Reads the next image into dst and the palette at the file's end into palette (256 entries, red in
   the low byte); either can be NULL. Returns 0, -1 when the images are used up and -101 when there is
   no bitmap for the image: no memory, or a color mode outside 0 to 4.
   A palette is left as it is when the file has none. With dst NULL the image's pixels are not
   skipped, so a next call would take them for the next image's size. */
int __cdecl img_readbm_GetFrame(void *handle, bitmap *dst, uint *palette)
{
    img_readbm_handle *bm = handle;
    bitmap *work = NULL;

    /* note: lets one image too many through, the index counting from 0 */
    if (bm->frame_index > bm->header.num_images) {
        return -1;
    }
    if (bm->frame_index++ != 0) {
        img_readbm_file->read(bm->file, &bm->image, sizeof(bm->image));
    }

    if (dst != NULL) {
        int width = bm->image.width;
        int height = bm->image.height;
        int pixel_size = BYTES_FOR_BITS(bm->header.bits_per_pixel);
        int data_size = width * height * pixel_size;
        /* the format of the file's image, for the bitmap to read it into: the view of bitmap_format_desc that
           goes with the format */
        bitmap_rgb_format rgb_desc;
        bitmap_rgba_format rgba_desc;
        bitmap_rgb_format mode3_desc;
        bitmap_rgb_format mode4_desc;

        switch (bm->header.color_mode) {
        case 0:
            img_readbm_bitmap->alloc(&work, width, height, BITMAP_TYPE_INDEXED);
            break;
        case 1:
            rgb_desc.red_bits = bm->header.red_bits;
            rgb_desc.green_bits = bm->header.green_bits;
            rgb_desc.blue_bits = bm->header.blue_bits;
            rgb_desc.red_shift = bm->header.red_shift;
            rgb_desc.green_shift = bm->header.green_shift;
            rgb_desc.blue_shift = bm->header.blue_shift;
            rgb_desc.red_loss = bm->header.red_loss;
            rgb_desc.green_loss = bm->header.green_loss;
            rgb_desc.blue_loss = bm->header.blue_loss;
            img_readbm_bitmap->create(&work, width, height, 1, pixel_size, bm->header.bits_per_pixel,
                                      (bitmap_format_desc *)&rgb_desc);
            break;
        case 2:
            rgba_desc.red_bits = bm->header.red_bits;
            rgba_desc.green_bits = bm->header.green_bits;
            rgba_desc.blue_bits = bm->header.blue_bits;
            rgba_desc.alpha_bits = bm->header.alpha_bits;
            rgba_desc.red_shift = bm->header.red_shift;
            rgba_desc.green_shift = bm->header.green_shift;
            rgba_desc.blue_shift = bm->header.blue_shift;
            rgba_desc.alpha_shift = bm->header.alpha_shift;
            rgba_desc.red_loss = bm->header.red_loss;
            rgba_desc.green_loss = bm->header.green_loss;
            rgba_desc.blue_loss = bm->header.blue_loss;
            rgba_desc.alpha_loss = bm->header.alpha_loss;
            img_readbm_bitmap->create(&work, width, height, 2, pixel_size, bm->header.bits_per_pixel,
                                      (bitmap_format_desc *)&rgba_desc);
            break;
        case 3:
            mode3_desc.red_bits = bm->header.red_bits;
            mode3_desc.green_bits = bm->header.green_bits;
            mode3_desc.blue_bits = bm->header.blue_bits;
            mode3_desc.red_shift = bm->header.red_shift;
            mode3_desc.green_shift = bm->header.green_shift;
            mode3_desc.blue_shift = bm->header.blue_shift;
            mode3_desc.red_loss = bm->header.red_loss;
            mode3_desc.green_loss = bm->header.green_loss;
            mode3_desc.blue_loss = bm->header.blue_loss;
            img_readbm_bitmap->create(&work, width, height, 3, pixel_size, bm->header.bits_per_pixel,
                                      (bitmap_format_desc *)&mode3_desc);
            break;
        case 4:
            mode4_desc.red_bits = bm->header.red_bits;
            mode4_desc.green_bits = bm->header.green_bits;
            mode4_desc.blue_bits = bm->header.blue_bits;
            mode4_desc.red_shift = bm->header.red_shift;
            mode4_desc.green_shift = bm->header.green_shift;
            mode4_desc.blue_shift = bm->header.blue_shift;
            mode4_desc.red_loss = bm->header.red_loss;
            mode4_desc.green_loss = bm->header.green_loss;
            mode4_desc.blue_loss = bm->header.blue_loss;
            img_readbm_bitmap->create(&work, width, height, 5, pixel_size, bm->header.bits_per_pixel,
                                      (bitmap_format_desc *)&mode4_desc);
            break;
        }
        if (work == NULL) {
            img_readbm_lecshare->Printf("img_readbm_GetFrame: Can't allocate work memory.");
            return -101;
        }

        switch (bm->header.compression) {
        case 0:
            img_readbm_file->read(bm->file, work->data, data_size);
            break;
        case 1:
        case 2:
            /* note: the pixel size of dst, not of the file's image */
            img_readbm_ReadRLE(bm->file, work->data, dst->bytes_per_pixel, width * height);
            break;
        }
        bitmap_blit(dst, NULL, 0, 0, work, NULL);
        img_readbm_bitmap->free(&work);
    }

    if (palette != NULL) {
        if (bm->header.palette_type == 2) {
            /* 256 entries of three bytes: red, green, blue */
            byte rgb[768];
            int i;
            int position = img_readbm_file->tell(bm->file);

            img_readbm_file->seek(bm->file, -768, SEEK_END);
            img_readbm_file->read(bm->file, rgb, 768);
            for (i = 0; i < 256; i++) {
                palette[i] = rgb[i * 3] | rgb[i * 3 + 1] << 8 | rgb[i * 3 + 2] << 16 | 0xff000000;
            }
            img_readbm_file->seek(bm->file, position, SEEK_SET);
        } else if (bm->header.palette_type == 3) {
            /* 256 entries as palette holds them */
            int position = img_readbm_file->tell(bm->file);

            img_readbm_file->seek(bm->file, -1024, SEEK_END);
            img_readbm_file->read(bm->file, palette, 1024);
            img_readbm_file->seek(bm->file, position, SEEK_SET);
        }
    }
    return 0;
}

/* Unpacks count pixels of bpp bytes each (1 to 4) from the file's run-length data into dst: four
   bytes of length, which are read and not used, then packets. A packet byte with bit 0 set repeats
   the next pixel, one without is followed by that many pixels as they are; the other bits are the
   number of pixels less one. Stops without an error where the file ends in place of a packet: always
   returns 0. The last packet is not cut to count: it can write past it. */
int __cdecl img_readbm_ReadRLE(void *file, void *dst, int bpp, int count)
{
    byte *out = dst;
    ushort *out16;
    uint *out32;
    byte pixel8;
    ushort pixel16;
    uint pixel32;
    int run;                        /* the packet byte, then the pixels it stands for */
    int i;
    uint length;

    length = img_readbm_file->getc(file);
    length |= img_readbm_file->getc(file) << 8;
    length |= img_readbm_file->getc(file) << 16;
    length |= img_readbm_file->getc(file) << 24;
    (void)length;

    switch (bpp) {
    case 1:
        while (count > 0) {
            run = img_readbm_file->getc(file);
            if (run < 0) {
                break;
            }
            if (run & 1) {
                run = (run >> 1) + 1;
                memory_fill(out, (byte)img_readbm_file->getc(file), run);
            } else {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, out, run);
            }
            count -= run;
            out += run;
        }
        break;
    case 2:
        out16 = dst;
        while (count > 0) {
            run = img_readbm_file->getc(file);
            if (run < 0) {
                break;
            }
            if (run & 1) {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, &pixel16, 2);
                for (i = 0; i < run; i++) {
                    *out16++ = pixel16;
                }
            } else {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, out16, run * 2);
                out16 += run;
            }
            count -= run;
        }
        break;
    case 3:
        while (count > 0) {
            run = img_readbm_file->getc(file);
            if (run < 0) {
                break;
            }
            if (run & 1) {
                run = (run >> 1) + 1;
                pixel8 = (byte)img_readbm_file->getc(file);
                img_readbm_file->read(file, &pixel16, 2);
                for (i = 0; i < run; i++) {
                    out[0] = pixel8;
                    *(ushort *)(out + 1) = pixel16;
                    out += 3;
                }
            } else {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, out, run * 3);
                out += run * 3;
            }
            count -= run;
        }
        break;
    case 4:
        out32 = dst;
        while (count > 0) {
            run = img_readbm_file->getc(file);
            if (run < 0) {
                break;
            }
            if (run & 1) {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, &pixel32, 4);
                for (i = 0; i < run; i++) {
                    *out32++ = pixel32;
                }
            } else {
                run = (run >> 1) + 1;
                img_readbm_file->read(file, out32, run * 4);
                out32 += run;
            }
            count -= run;
        }
        break;
    }
    return 0;
}

/* Reads the first image of a file into dst and its palette into palette, either of which can be
   NULL, and closes the file again. Returns 0 or the error of img_readbm_Open or
   img_readbm_GetFrame. */
int __cdecl img_readbm_Load(bitmap *dst, uint *palette, char *filename)
{
    void *handle;
    int err = img_readbm_Open(&handle, filename);

    if (err == 0) {
        err = img_readbm_GetFrame(handle, dst, palette);
        img_readbm_Close(&handle);
    }
    return err;
}
