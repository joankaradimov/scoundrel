#include "rs3d_decls.h"

/* bitmap.c: INSANE's bitmap module, a LecShare module that offers the BITMAP service: it allocates and frees
   bitmaps, in one of a list of pixel types (BITMAP_TYPE_SCREEN takes the screen's format) or with a format
   the caller describes. A bitmap is one block: 8 bytes nothing here writes, the record, the pixels, then
   room for a palette's colours. Its format is 0 where the pixels are palette indexes, 1 for red, green and
   blue and 2 for those with alpha, each with its number of bits, its shift and its loss (how many of 8 bits
   are dropped). */

/* note: bitmap_alloc, bitmap_create and bitmap_free name their first parameter bitmap, which hides the type's name in
   their bodies; there the record's type is spelled by its tag, `struct bitmap`. */

#ifndef BITMAP_C_FILE
#define BITMAP_C_FILE "F:\\btm\\INSANE\\source\\bitmap\\Bitmap.c" /* the file every allocation, free and message names */
#endif
#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* bitmap_alloc's types; a name gives the channels from the pixel's top bits down */
#ifndef BITMAP_TYPE_SCREEN
#define BITMAP_TYPE_SCREEN (-1) /* the screen's own pixel size and format */
#endif
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#define BITMAP_TYPE_INDEXED_PALETTE 1 /* 8 bits with a palette of 256 colours */
#endif
#ifndef BITMAP_TYPE_RGB565
#define BITMAP_TYPE_RGB565 3
#endif
#ifndef BITMAP_TYPE_RGBA8888
#define BITMAP_TYPE_RGBA8888 12
#endif
#ifndef BITMAP_TYPE_RGB555
#define BITMAP_TYPE_RGB555 2
#define BITMAP_TYPE_RGB888 4
#define BITMAP_TYPE_ARGB1555 5
#define BITMAP_TYPE_ARGB8888 6
#define BITMAP_TYPE_BGR555 7
#define BITMAP_TYPE_BGR565 8
#define BITMAP_TYPE_BGR888 9
#define BITMAP_TYPE_ABGR1555 10
#define BITMAP_TYPE_ABGR8888 11 /* its blue shift comes out wrong: the note in bitmap_alloc */
#endif

/* Keeps the LecShare table and the configuration string, and registers the module's two interfaces with
   the table. */
int __cdecl bitmap_register(LecShare_ServiceTable *lecshare, char *config)
{
    bitmap_lecshare = lecshare;
    bitmap_module_config = config;
    /* note: both calls go through the global just stored, not through the parameter */
    bitmap_lecshare->Register("LECMODULE=insane_bitmap", &bitmap_lecmodule_interface);
    bitmap_lecshare->Register("BITMAP=insane", &bitmap_interface);
    return 0;
}

/* Unregisters the module's two interfaces from the LecShare table, in the reverse order of
   bitmap_register. */
void __cdecl bitmap_unregister(void)
{
    bitmap_lecshare->Unregister("BITMAP=insane");
    bitmap_lecshare->Unregister("LECMODULE=insane_bitmap");
}

/* Subscribes the MEMORY and VIDEO services the bitmap module needs and reports a missing memory service;
   0 or -1. */
int __cdecl bitmap_startup(void)
{
    bitmap_memory = bitmap_lecshare->Subscribe("MEMORY.workspace", bitmap_module_config);
    bitmap_video = bitmap_lecshare->Subscribe("VIDEO.getbm", bitmap_module_config);
    if (bitmap_memory == NULL) {
        /* note: the bitmap module's message names the video module; a missing video service is not reported */
        bitmap_lecshare->Printf("Video Module: Cannot allocate memory services.");
        return -1;
    }
    return 0;
}

/* Hands the memory and video services bitmap_startup subscribed back to the module manager. */
void __cdecl bitmap_shutdown(void)
{
    /* note: the memory service is handed back untested, the video service only where it was found */
    bitmap_lecshare->Unsubscribe(bitmap_memory);
    if (bitmap_video != NULL) {
        bitmap_lecshare->Unsubscribe(bitmap_video);
    }
}

/* Allocates one block for a bitmap record and its pixels in a pixel type (-1 takes the screen's pixel size
   and format), stores the record's address through bitmap, and returns 0, -101 when the block cannot be allocated,
   or -1 for a type it does not support.
   The block: 8 bytes nothing here writes, the record (0x54 bytes) at 8, the pixels at 0x5c, then room for the
   palette's colours. */
int __cdecl bitmap_alloc(bitmap **bitmap, int width, int height, int type)
{
    int palette_size;
    byte *mem;
    int pixel_size;

    pixel_size = 1; /* note: a dead store; every case of the switch sets it again or returns */
    palette_size = 0;
    switch (type) {
    case BITMAP_TYPE_INDEXED_PALETTE: /* 8 bits with a palette of 256 colours */
        palette_size = 0x100;
        /* fall through */
    case BITMAP_TYPE_INDEXED: /* 8 bits, no palette */
        pixel_size = 1;
        break;
    case BITMAP_TYPE_RGB555:
    case BITMAP_TYPE_RGB565:
    case BITMAP_TYPE_ARGB1555:
    case BITMAP_TYPE_BGR555:
    case BITMAP_TYPE_BGR565:
    case BITMAP_TYPE_ABGR1555:
        pixel_size = 2;
        break;
    case BITMAP_TYPE_RGB888:
    case BITMAP_TYPE_BGR888:
        pixel_size = 3;
        break;
    case BITMAP_TYPE_ARGB8888:
    case BITMAP_TYPE_ABGR8888:
    case BITMAP_TYPE_RGBA8888:
        pixel_size = 4;
        break;
    case BITMAP_TYPE_SCREEN: /* the screen's pixel size */
        if (bitmap_video != NULL) {
            pixel_size = bitmap_video->GetBitmap()->bytes_per_pixel;
        } else {
            /* note: the format prints the line number, an int, with %s */
            native_printf("%s, line %s:  Type %d not supported", BITMAP_C_FILE, 190, type);
            return -1;
        }
        break;
    default:
        native_printf("%s, line %s:  Type %d not supported", BITMAP_C_FILE, 196, type);
        return -1;
    }
    mem = bitmap_memory->alloc(width * height * pixel_size + 0x5c + palette_size * 4, BITMAP_C_FILE, 200);
    /* note: the code computes this test as a value, mem ? 0 : -1, and branches on it being zero */
    if (mem != NULL) {
        *bitmap = (struct bitmap *)(mem + 8);
        (*bitmap)->data = mem + 0x5c;
        (*bitmap)->width = width;
        (*bitmap)->pitch = width * pixel_size;
        (*bitmap)->height = height;
        (*bitmap)->bytes_per_pixel = pixel_size;
        (*bitmap)->field_0x1c = 0;
        (*bitmap)->field_0x18 = 0;
        switch (type) {
        case BITMAP_TYPE_INDEXED_PALETTE:
            (*bitmap)->bits_per_pixel = 8;
            (*bitmap)->format = BITMAP_FORMAT_PALETTE;
            (*bitmap)->desc.palette.num_colors = palette_size;
            /* note: the palette is given the pixels' address, the same as data, not the room reserved after them */
            (*bitmap)->desc.palette.colors = (uint *)(mem + 0x5c);
            break;
        case BITMAP_TYPE_INDEXED:
            (*bitmap)->bits_per_pixel = 8;
            (*bitmap)->format = BITMAP_FORMAT_PALETTE;
            (*bitmap)->desc.palette.num_colors = palette_size;
            (*bitmap)->desc.palette.colors = NULL;
            break;
        case BITMAP_TYPE_ARGB1555:
        case BITMAP_TYPE_ABGR1555: /* 16 bits with one bit of alpha: red at bit 10 for ARGB1555, blue for ABGR1555 */
            (*bitmap)->bits_per_pixel = 16;
            (*bitmap)->format = 2;
            (*bitmap)->desc.rgba.red_bits = 5;
            (*bitmap)->desc.rgba.green_bits = 5;
            (*bitmap)->desc.rgba.blue_bits = 5;
            (*bitmap)->desc.rgba.alpha_bits = 1;
            (*bitmap)->desc.rgba.red_shift = (type == BITMAP_TYPE_ARGB1555) ? 10 : 0;
            (*bitmap)->desc.rgba.green_shift = 5;
            (*bitmap)->desc.rgba.blue_shift = (type == BITMAP_TYPE_ARGB1555) ? 0 : 10;
            (*bitmap)->desc.rgba.alpha_shift = 15;
            (*bitmap)->desc.rgba.red_loss = 3;
            (*bitmap)->desc.rgba.green_loss = 3;
            (*bitmap)->desc.rgba.blue_loss = 3;
            (*bitmap)->desc.rgba.alpha_loss = 7;
            break;
        case BITMAP_TYPE_RGB555:
        case BITMAP_TYPE_BGR555: /* 15 bits: red at bit 10 for RGB555, blue for BGR555 */
            (*bitmap)->bits_per_pixel = 15;
            (*bitmap)->format = 1;
            (*bitmap)->desc.rgb.red_bits = 5;
            (*bitmap)->desc.rgb.green_bits = 5;
            (*bitmap)->desc.rgb.blue_bits = 5;
            (*bitmap)->desc.rgb.red_shift = (type == BITMAP_TYPE_RGB555) ? 10 : 0;
            (*bitmap)->desc.rgb.green_shift = 5;
            (*bitmap)->desc.rgb.blue_shift = (type == BITMAP_TYPE_RGB555) ? 0 : 10;
            (*bitmap)->desc.rgb.red_loss = 3;
            (*bitmap)->desc.rgb.green_loss = 3;
            (*bitmap)->desc.rgb.blue_loss = 3;
            break;
        case BITMAP_TYPE_RGB565:
        case BITMAP_TYPE_BGR565: /* 16 bits, 5-6-5: red at bit 11 for RGB565, blue for BGR565 */
            (*bitmap)->bits_per_pixel = 16;
            (*bitmap)->format = 1;
            (*bitmap)->desc.rgb.red_bits = 5;
            (*bitmap)->desc.rgb.green_bits = 6;
            (*bitmap)->desc.rgb.blue_bits = 5;
            (*bitmap)->desc.rgb.red_shift = (type == BITMAP_TYPE_RGB565) ? 11 : 0;
            (*bitmap)->desc.rgb.green_shift = 5;
            (*bitmap)->desc.rgb.blue_shift = (type == BITMAP_TYPE_RGB565) ? 0 : 11;
            (*bitmap)->desc.rgb.red_loss = 3;
            (*bitmap)->desc.rgb.green_loss = 2;
            (*bitmap)->desc.rgb.blue_loss = 3;
            break;
        case BITMAP_TYPE_ARGB8888:
        case BITMAP_TYPE_ABGR8888:
        case BITMAP_TYPE_RGBA8888: /* 32 bits with alpha */
            (*bitmap)->bits_per_pixel = 32;
            (*bitmap)->format = 2;
            (*bitmap)->desc.rgba.red_bits = 8;
            (*bitmap)->desc.rgba.green_bits = 8;
            (*bitmap)->desc.rgba.blue_bits = 8;
            (*bitmap)->desc.rgba.alpha_bits = 8;
            (*bitmap)->desc.rgba.red_shift = (type == BITMAP_TYPE_ARGB8888) ? 16 : ((type == BITMAP_TYPE_ABGR8888) ? 0 : 24);
            (*bitmap)->desc.rgba.green_shift = (type == BITMAP_TYPE_RGBA8888) ? 16 : 8;
            /* note: the inner test repeats the outer one's, which has already failed, so ABGR8888 gets 8,
               the same shift as its green */
            (*bitmap)->desc.rgba.blue_shift = (type == BITMAP_TYPE_ARGB8888) ? 0 : ((type == BITMAP_TYPE_ARGB8888) ? 16 : 8);
            (*bitmap)->desc.rgba.alpha_shift = (type == BITMAP_TYPE_RGBA8888) ? 0 : 24;
            (*bitmap)->desc.rgba.red_loss = 0;
            (*bitmap)->desc.rgba.green_loss = 0;
            (*bitmap)->desc.rgba.blue_loss = 0;
            (*bitmap)->desc.rgba.alpha_loss = 0;
            break;
        case BITMAP_TYPE_RGB888:
        case BITMAP_TYPE_BGR888: /* 24 bits: red at bit 16 for RGB888, blue for BGR888 */
            (*bitmap)->bits_per_pixel = 24;
            (*bitmap)->format = 1;
            (*bitmap)->desc.rgb.red_bits = 8;
            (*bitmap)->desc.rgb.green_bits = 8;
            (*bitmap)->desc.rgb.blue_bits = 8;
            (*bitmap)->desc.rgb.red_shift = (type == BITMAP_TYPE_RGB888) ? 16 : 0;
            (*bitmap)->desc.rgb.green_shift = 8;
            (*bitmap)->desc.rgb.blue_shift = (type == BITMAP_TYPE_RGB888) ? 0 : 16;
            (*bitmap)->desc.rgb.red_loss = 0;
            (*bitmap)->desc.rgb.green_loss = 0;
            (*bitmap)->desc.rgb.blue_loss = 0;
            break;
        case BITMAP_TYPE_SCREEN: /* the screen's format */
            (*bitmap)->bits_per_pixel = bitmap_video->GetBitmap()->bits_per_pixel;
            (*bitmap)->format = bitmap_video->GetBitmap()->format;
            (*bitmap)->desc.palette = bitmap_video->GetBitmap()->desc.palette;
            /* note: this view, the longest, takes the place of the palette just copied too */
            (*bitmap)->desc.rgba = bitmap_video->GetBitmap()->desc.rgba;
            break;
        }
        return 0;
    }
    return -101;
}

/* Allocates a bitmap with an explicit pixel size and format, taking the palette size or a colour-format
   description from its last argument; returns 0, or -101 when the block cannot be allocated.
   format_desc holds the view that goes with the format: palette for 0, of which only the number of colours is
   read, rgb for 1, 3 and 5, rgba for 2, 4 and 6, and format7 for 7. */
int __cdecl bitmap_create(bitmap **bitmap, int width, int height, int format, int pixel_size, int bits_per_pixel,
                          bitmap_format_desc *format_desc)
{
    int palette_size;
    byte *mem;

    palette_size = 0;
    if (format == BITMAP_FORMAT_PALETTE) {
        palette_size = format_desc->palette.num_colors;
    }
    mem = bitmap_memory->alloc(width * height * pixel_size + 0x5c + palette_size * 4, BITMAP_C_FILE, 354);
    /* note: the code computes this test as a value, mem ? 0 : -1, and branches on it being zero */
    if (mem != NULL) {
        *bitmap = (struct bitmap *)(mem + 8);
        (*bitmap)->data = mem + 0x5c;
        (*bitmap)->width = width;
        (*bitmap)->pitch = width * pixel_size;
        (*bitmap)->height = height;
        (*bitmap)->bytes_per_pixel = pixel_size;
        (*bitmap)->bits_per_pixel = bits_per_pixel;
        (*bitmap)->field_0x1c = 0;
        (*bitmap)->field_0x18 = 0;
        (*bitmap)->format = format;
        switch (format) {
        case BITMAP_FORMAT_PALETTE:
            (*bitmap)->desc.palette.num_colors = palette_size;
            /* note: the palette is given the pixels' address, the same as data, as in bitmap_alloc */
            (*bitmap)->desc.palette.colors = (uint *)(mem + 0x5c);
            break;
        case 1:
        case 3:
        case 5:
            (*bitmap)->desc.rgb = format_desc->rgb;
            break;
        case 2:
        case 4:
        case 6:
            (*bitmap)->desc.rgba = format_desc->rgba;
            break;
        case 7:
            (*bitmap)->desc.format7[0] = format_desc->format7[0];
            (*bitmap)->desc.format7[1] = format_desc->format7[1];
            (*bitmap)->desc.format7[2] = format_desc->format7[2];
            break;
        }
        return 0;
    }
    return -101;
}

/* Frees a bitmap and clears the pointer.
   It frees the block bitmap_alloc or bitmap_create allocated, which starts 8 bytes before the record. */
void __cdecl bitmap_free(bitmap **bitmap)
{
    byte *base;
    byte *block;

    /* the block's address, as a macro that finds a record's container from a member would compute it: the record's
       address less that of offset 8 from a null block pointer, added to the same null pointer */
    base = NULL;
    block = base + ((byte *)*bitmap - (base + 8));
    base = block; /* note: a dead store */
    /* note: block is NULL only where *bitmap is 8: a NULL *bitmap is freed as the address -8 */
    if (block != NULL) {
        bitmap_memory->free(block, BITMAP_C_FILE, 446);
    }
    block = NULL; /* note: a dead store, as a free-and-clear macro leaves it */
    *bitmap = NULL;
}
