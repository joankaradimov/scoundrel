#include "rs3d_decls.h"

/* writtga.c: INSANE's TGA writer, a LecShare module that offers the WRITEANIM service "insane_tga".
   writauto.c finds it by the extension ".tga"; the front end saves its screen dump, "screen.tga", that way.
   A file holds one uncompressed picture, always with 256 palette entries, its rows from the bottom up;
   further frames go into files of their own, with the number in the name raised by one each time. */

/* The image types a Targa header can name: color-mapped, true color, gray scale. */
#ifndef TGA_IMAGE_COLOR_MAPPED
#define TGA_IMAGE_COLOR_MAPPED 1
#endif
#ifndef TGA_IMAGE_TRUE_COLOR
#define TGA_IMAGE_TRUE_COLOR 2
#endif
#ifndef TGA_IMAGE_GRAY
#define TGA_IMAGE_GRAY 3
#endif

/* A 16-bit value in the file's byte order, which is this machine's. */
#ifndef TGA_WORD
#define TGA_WORD(value) ((ushort)(value))
#endif
#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* The pixel types of the bitmap service's alloc used here: 8 bits, 24 bits and 32 bits, the last two
   with blue in the first byte. */
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0
#endif
#ifndef BITMAP_TYPE_RGB888
#define BITMAP_TYPE_RGB888 4
#endif
#ifndef BITMAP_TYPE_ARGB8888
#define BITMAP_TYPE_ARGB8888 6
#endif

/* Keeps the LecShare service table and the config string, and registers the module's two
   interfaces: the module itself and its WRITEANIM writer. Always returns 0. */
int __cdecl img_writetga_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_writetga_lecshare = lecshare;
    img_writetga_module_config = config;
    img_writetga_lecshare->Register("LECMODULE=insane_writetga", &img_writetga_lecmodule_interface);
    img_writetga_lecshare->Register("WRITEANIM=insane_tga", &img_writetga_interface);
    return 0;
}

/* Takes back the two registrations of img_writetga_Register. */
void __cdecl img_writetga_Unregister(void)
{
    img_writetga_lecshare->Unregister("WRITEANIM=insane_tga");
    img_writetga_lecshare->Unregister("LECMODULE=insane_writetga");
}

/* Subscribes to the bitmap, memory and file services. Returns 0, or -1 after a message that names
   the first one it did not get; the others stay subscribed then. */
int __cdecl img_writetga_Startup(void)
{
    img_writetga_bitmap =
        img_writetga_lecshare->Subscribe("BITMAP.workspace", img_writetga_module_config);
    img_writetga_memory =
        img_writetga_lecshare->Subscribe("MEMORY.workspace", img_writetga_module_config);
    img_writetga_file = img_writetga_lecshare->Subscribe("FILE.io", img_writetga_module_config);

    if (img_writetga_bitmap == NULL) {
        img_writetga_lecshare->Printf("WriteTga Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (img_writetga_memory == NULL) {
        img_writetga_lecshare->Printf("WriteTga Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_writetga_file == NULL) {
        img_writetga_lecshare->Printf("WriteTga Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Unsubscribes the three services of img_writetga_Startup. */
void __cdecl img_writetga_Shutdown(void)
{
    img_writetga_lecshare->Unsubscribe(img_writetga_bitmap);
    img_writetga_lecshare->Unsubscribe(img_writetga_memory);
    img_writetga_lecshare->Unsubscribe(img_writetga_file);
}

/* Returns a text about the writer: 0 its name, 1 a short description, 2 a long one, 100 the file
   extension; an empty string for any other number. */
char *__cdecl img_writetga_Info(int what)
{
    switch (what) {
    case 0:
        return "Targa";
    case 1:
        return "Writes Targa (.TGA) files.";
    case 2:
        return "This module writes 8,16,24, and 32-bit Tga files. Multiple frames will be saved as numerically-sequenced files, provided the selected filename ends in a number (before extension).";
    case 100:
        return ".TGA";
    default:
        return "";
    }
}

/* Returns 1 when filename ends in ".tga", in either case, with at least one character before it,
   and 0 otherwise. */
int __cdecl img_writetga_CheckExtension(char *filename)
{
    int length = strlen(filename);

    if (length > 4 && _strcmpi(filename + length - 4, ".tga") == 0) {
        return 1;
    }
    return 0;
}

/* Creates the file and stores a new writer handle for it through handle. Nothing is written to the
   file yet. Returns 0, -1 when the handle cannot be allocated or -104 when the file cannot be
   opened; *handle is left alone on an error. */
int __cdecl img_writetga_Open(void **handle, char *filename)
{
    img_writetga_handle *tga;
    int err = 0;

    tga = img_writetga_memory->alloc(sizeof(img_writetga_handle),
                                     "F:\\btm\\INSANE\\source\\image\\Writtga.c", 208);
    err = (tga != NULL) ? 0 : -1;
    if (err == 0) {
        tga->file = img_writetga_file->open(filename, "wb");
        if (tga->file != NULL) {
            memory_fill(&tga->header, 0, sizeof(img_tga_header));
            tga->frame_index = 0;
            strcpy(tga->filename, filename);
            *handle = tga;
            return 0;
        }
        img_writetga_lecshare->Printf("img_writetga_Open: Cannot open file %s", filename);
        err = -104;
        if (tga != NULL) {
            img_writetga_memory->free(tga, "F:\\btm\\INSANE\\source\\image\\Writtga.c", 224);
        }
        tga = NULL;
    } else {
        img_writetga_lecshare->Printf("img_writetga_Open: Cannot alloc work buffer");
    }
    return err;
}

/* Closes the handle's file, frees the handle and sets *handle to NULL. Nothing happens when handle
   or *handle is NULL. */
void __cdecl img_writetga_Close(void **handle)
{
    img_writetga_handle *tga;

    if (handle != NULL && *handle != NULL) {
        tga = *handle;
        if (tga->file != NULL) {
            img_writetga_file->close(tga->file);
        }
        if (*handle != NULL) {
            img_writetga_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\Writtga.c", 248);
        }
        *handle = NULL;
    }
}

/* The writer's slot at +0xc of its WRITEANIM table: does nothing and returns 0. */
int __cdecl FUN_0053642a(void *handle, int unused2, int unused3, int unused4)
{
    return 0;
}

/* Writes the next frame. The first one goes into the handle's own file: the header, the 256 palette
   entries and the rows from the bottom up; pixels of 2 or 3 bytes are written as 3, blue first.
   Each later one goes into a file of its own, whose name is the last one's with its number raised
   by one. Returns 0, or -1 without a bitmap, when the number cannot be raised or when the
   turned copy of the bitmap cannot be allocated; for a later frame also img_writetga_Save's error. */
int __cdecl img_writetga_PutFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_writetga_handle *tga = handle;
    struct bitmap *flipped;
    int i;

    if (bitmap == NULL) {
        return -1;
    }

    if (tga->frame_index++ != 0) {
        if (img_readauto_NextName(tga->next_filename, tga->filename, tga->frame_index - 1) != 0) {
            img_writetga_lecshare->Printf(
                "WriteTga Module: Can't increment filename (expecting NAMExxx.EXT)");
            return -1;
        }
        strcpy(tga->filename, tga->next_filename);
        return img_writetga_Save(bitmap, palette, tga->next_filename);
    }

    if (palette != NULL) {
        tga->header.color_map_type = 1;
        tga->header.color_map_length = 256;
        tga->header.color_map_entry_size = 32;
    }
    if (bitmap != NULL) {
        switch (bitmap->format) {
        case BITMAP_FORMAT_PALETTE:
            tga->header.image_type = TGA_IMAGE_COLOR_MAPPED;
            break;
        case 7:
        case 8:
            tga->header.image_type = TGA_IMAGE_GRAY;
            break;
        default:
            tga->header.image_type = TGA_IMAGE_TRUE_COLOR;
            break;
        }
        tga->header.width = (ushort)bitmap->width;
        tga->header.height = (ushort)bitmap->height;
        tga->header.pixel_depth = bitmap->bytes_per_pixel >= 4   ? 32
                                  : bitmap->bytes_per_pixel >= 2 ? 24
                                                                 : 8;
    }

    tga->header.color_map_first = TGA_WORD(tga->header.color_map_first);
    tga->header.color_map_length = TGA_WORD(tga->header.color_map_length);
    tga->header.x_origin = TGA_WORD(tga->header.x_origin);
    tga->header.y_origin = TGA_WORD(tga->header.y_origin);
    tga->header.width = TGA_WORD(tga->header.width);
    tga->header.height = TGA_WORD(tga->header.height);
    img_writetga_file->write(tga->file, &tga->header, sizeof(img_tga_header));

    /* note: the entries are written without a palette too, and then read through NULL */
    for (i = 0; i < 256; i++) {
        img_writetga_file->putc(tga->file, (palette[i] >> 16) & 0xff);
        img_writetga_file->putc(tga->file, (palette[i] >> 8) & 0xff);
        img_writetga_file->putc(tga->file, palette[i] & 0xff);
        img_writetga_file->putc(tga->file, (palette[i] >> 24) & 0xff);
    }

    flipped = NULL;
    switch (bitmap->bytes_per_pixel) {
    case 1:
        img_writetga_bitmap->alloc(&flipped, bitmap->width, bitmap->height, BITMAP_TYPE_INDEXED);
        break;
    case 2:
    case 3:
        img_writetga_bitmap->alloc(&flipped, bitmap->width, bitmap->height, BITMAP_TYPE_RGB888);
        break;
    case 4:
        img_writetga_bitmap->alloc(&flipped, bitmap->width, bitmap->height, BITMAP_TYPE_ARGB8888);
        break;
    }
    if (flipped == NULL) {
        return -1;
    }
    bitmap_blit_flip_y(flipped, NULL, 0, 0, bitmap, NULL);
    img_writetga_file->write(tga->file, flipped->data, flipped->pitch * flipped->height);
    img_writetga_bitmap->free(&flipped);
    return 0;
}

/* Writes one bitmap and its palette to a file of its own. Returns 0, or the error of
   img_writetga_Open or img_writetga_PutFrame. */
int __cdecl img_writetga_Save(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_writetga_Open(&handle, filename);
    if (err == 0) {
        err = img_writetga_PutFrame(handle, bitmap, palette);
        img_writetga_Close(&handle);
    }
    return err;
}

/* The writer's slot at +0x1c of its WRITEANIM table: does nothing and returns -1. */
int __cdecl FUN_00536812(void *handle, int unused2, int unused3, int unused4, int unused5,
                         int unused6)
{
    return -1;
}

/* The writer's slot at +0x20 of its WRITEANIM table: does nothing and returns -1. */
int __cdecl FUN_0053681a(void *handle, int unused2, int unused3, int unused4, int unused5,
                         int unused6)
{
    return -1;
}
