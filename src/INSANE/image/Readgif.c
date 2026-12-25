#include "rs3d_decls.h"

/* readgif.c: INSANE's reader for GIF files (GIF87a and GIF89a), a LecShare module; gif_lzw unpacks the
   pixels. Only the first image of a file is read: the frames of an animation are files whose names differ
   only in a running number (see readauto.c). */

#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif

/* readanim_services.Info: the index of the file extension. */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* A type of a bitmap, as the bitmap services' alloc takes it. */
#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif

/* Stores the LecShare service table and the config string, and registers the module's two interfaces. */
int __cdecl img_readgif_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readgif_lecshare = lecshare;
    img_readgif_module_config = config;
    lecshare->Register("LECMODULE=insane_readgif", &img_readgif_lecmodule_interface);
    img_readgif_lecshare->Register("READANIM=insane_gif", &img_readgif_interface);
    return 0;
}

/* Takes both interfaces off the LecShare registry again. */
void __cdecl img_readgif_Unregister(void)
{
    img_readgif_lecshare->Unregister("READANIM=insane_gif");
    img_readgif_lecshare->Unregister("LECMODULE=insane_readgif");
}

/* Subscribes to the memory and file services; returns 0, or -1 where one is missing. */
int __cdecl img_readgif_Startup(void)
{
    img_readgif_memory = img_readgif_lecshare->Subscribe("MEMORY.workspace", img_readgif_module_config);
    img_readgif_file = img_readgif_lecshare->Subscribe("FILE.io", img_readgif_module_config);

    if (img_readgif_memory == NULL) {
        img_readgif_lecshare->Printf("ReadGif Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readgif_file == NULL) {
        img_readgif_lecshare->Printf("ReadGif Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Gives back the two services Startup subscribed to. */
void __cdecl img_readgif_Shutdown(void)
{
    img_readgif_lecshare->Unsubscribe(img_readgif_memory);
    img_readgif_lecshare->Unsubscribe(img_readgif_file);
}

/* Returns one of the reader's texts: 0 its name, 1 a short and 2 a long description, 100 the extension
   it reads; an empty string for any other number. */
char * __cdecl img_readgif_Info(int what)
{
    char *text;

    switch (what) {
    case 0:
        text = "Compuserve Gif (8-bit)";
        break;
    case 1:
        text = "Reads Compuserve 8-bit Gif files.";
        break;
    case 2:
        text = "This module reads 8-bit Gif files with either a GIF87a or GIF89a signature. If multiple numerically-sequenced files are available, they will be treated as as a single animation.";
        break;
    case READANIM_INFO_EXTENSION:
        text = ".GIF";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Returns 1 for a file this reader takes: by its extension, or (pass other than 0) by its signature. */
int __cdecl img_readgif_Recognize(char *filename, int pass)
{
    int len;
    void *file;
    char signature[12];

    len = (int)strlen(filename);
    if (len > 4 && _strcmpi(filename + len - 4, ".gif") == 0) {
        return 1;
    }
    if (pass != 0) {
        file = img_readgif_file->open(filename, "rb");
        if (file != NULL) {
            img_readgif_file->read(file, signature, 6);
            img_readgif_file->close(file);
            if (memcmp(signature, "GIF87a", 6) == 0 || memcmp(signature, "GIF89a", 6) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens a GIF file: allocates the reader's handle, checks the signature, reads the screen descriptor and
   counts the files of the sequence. Returns 0 and the handle, or an error below 0; for a file that ends
   inside the screen descriptor 0 without a handle. */
int __cdecl img_readgif_Open(void **handle, char *filename)
{
    img_readgif_handle *gif;
    char signature[8];
    int err;

    gif = img_readgif_memory->alloc(sizeof(img_readgif_handle), "F:\\btm\\INSANE\\source\\image\\Readgif.c", 253);
    err = (gif != NULL) ? 0 : -1;
    if (err == 0) {
        gif->file = img_readgif_file->open(filename, "rb");
        if (gif->file != NULL) {
            img_readgif_file->read(gif->file, signature, 6);
            if (memcmp(signature, "GIF87a", 6) == 0 || memcmp(signature, "GIF89a", 6) == 0) {
                /* note: a file that ends inside the screen descriptor leaves err at 0: the caller is told
                   of a success and gets no handle */
                if (img_readgif_file->read(gif->file, &gif->screen, 7) == 7) {
                    gif->data_pos = img_readgif_file->tell(gif->file);
                    gif->frame_index = 0;
                    gif->num_frames = img_readauto_CountFrames(img_readgif_file, filename);
                    strcpy(gif->filename, filename);
                    *handle = gif;
                    return 0;
                }
            } else {
                err = -102;
            }
            img_readgif_file->close(gif->file);
        } else {
            err = -103;
        }
        if (gif != NULL) {
            img_readgif_memory->free(gif, "F:\\btm\\INSANE\\source\\image\\Readgif.c", 287);
        }
        gif = NULL;
    } else {
        img_readgif_lecshare->Printf("img_readgif_Open: Cannot alloc work buffer");
    }
    return err;
}

/* Closes the image file, frees the reader's handle and clears it. */
void __cdecl img_readgif_Close(void **handle)
{
    if (handle != NULL && *handle != NULL) {
        img_readgif_handle *gif = *handle;

        if (gif->file != NULL) {
            img_readgif_file->close(gif->file);
        }
        if (*handle != NULL) {
            img_readgif_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\Readgif.c", 310);
        }
        *handle = NULL;
    }
}

/* Gives the size of the GIF's screen (its image can be smaller), the speed (always 100000), the type of
   bitmap that holds a frame (always BITMAP_TYPE_INDEXED) and the number of frames, each where the caller
   passed a pointer for it. Returns 0, or -105 without a handle. */
int __cdecl img_readgif_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readgif_handle *gif = handle;

    if (handle == NULL) {
        return -105;
    }
    if (width != NULL) {
        *width = gif->screen.width;
    }
    if (height != NULL) {
        *height = gif->screen.height;
    }
    if (frames != NULL) {
        *frames = gif->num_frames;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        *format = BITMAP_TYPE_INDEXED;
    }
    return 0;
}

/* Reads the next frame into the bitmap and the palette, either of which can be NULL. The first frame is
   the opened file's first image; each later one is the next file of the numbered sequence, loaded whole.
   Returns 0 or an error below 0; 0 too, with the bitmap left as it is, where the file's trailer comes
   before any image or there is no memory for the pixels. */
int __cdecl img_readgif_GetFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_readgif_handle *gif = handle;
    byte ch;
    byte block_size;
    int num_colors;
    int colors_read;
    int color;
    byte *pixels;
    byte *out;
    int pass;
    int row;
    int row_step;
    int line;
    int column;

    if (gif->frame_index++ != 0) {
        img_readauto_NextName(gif->next_filename, gif->filename, gif->frame_index - 1);
        strcpy(gif->filename, gif->next_filename);
        return img_readgif_Load(bitmap, palette, gif->next_filename);
    }

    if (gif->data_pos != img_readgif_file->tell(gif->file)) {
        return -107;
    }

    /* the global color table */
    if (gif->screen.flags & 0x80) {
        /* note: the table's size is the low 3 bits; this takes bit 3, the sort flag, with them */
        num_colors = 1 << ((gif->screen.flags & 0xf) + 1);
        colors_read = 0;
        if (palette != NULL) {
            colors_read = (num_colors > 256) ? 256 : num_colors;
            for (color = 0; color < colors_read; color++) {
                img_readgif_file->read(gif->file, &palette[color], 3);
                palette[color] = (palette[color] & 0xffffff) | 0xff000000;
            }
        }
        img_readgif_file->seek(gif->file, (num_colors - colors_read) * 3, SEEK_CUR);
    }

    /* the blocks before the image */
    do {
        ch = (byte)img_readgif_file->getc(gif->file);
        switch (ch) {
        case ',':
            break;
        case '!':
            /* an extension: its label, then blocks up to an empty one */
            img_readgif_file->getc(gif->file);
            do {
                block_size = (byte)img_readgif_file->getc(gif->file);
                if (block_size != 0) {
                    img_readgif_file->seek(gif->file, block_size, SEEK_CUR);
                }
            } while (block_size != 0);
            break;
        case ';':
            return 0;
        default:
            img_readgif_lecshare->Printf("ReadGif: File Image is mangled");
            return -106;
        }
    } while (ch != ',');

    if (img_readgif_file->read(gif->file, &gif->image, 9) != 9) {
        return -107;
    }

    /* the image's own color table */
    if (gif->image.flags & 0x80) {
        num_colors = 1 << ((gif->image.flags & 0xf) + 1);
        colors_read = 0;
        if (palette != NULL) {
            colors_read = (num_colors > 256) ? 256 : num_colors;
            for (color = 0; color < colors_read; color++) {
                img_readgif_file->read(gif->file, &palette[color], 3);
                palette[color] = (palette[color] & 0xffffff) | 0xff000000;
            }
        }
        /* note: not (num_colors - colors_read) * 3 as above: with a palette this skips too far */
        img_readgif_file->seek(gif->file, num_colors * 3 - colors_read, SEEK_CUR);
    }

    pixels = img_readgif_memory->alloc((uint)(gif->image.width * gif->image.height),
                                       "F:\\btm\\INSANE\\source\\image\\Readgif.c", 444);
    /* note: without the memory the frame is skipped and 0 returned all the same */
    if (pixels != NULL) {
        ch = (byte)img_readgif_file->getc(gif->file);
        gif_decompress_start(img_readgif_file, ch);

        pass = 0;
        row_step = (gif->image.flags & 0x40) ? 8 : 1;
        row = 0;
        for (line = 0; line < gif->image.height; line++) {
            out = pixels + row * gif->image.width;
            for (column = 0; column < gif->image.width; column++) {
                *out++ = (byte)gif_decompress_pixel(gif->file);
            }
            row += row_step;
            if (row >= gif->image.height) {
                /* note: after the last line of an interlaced image of 5 lines or more, pass is 4, one past
                   the table; what it reads there is not used. In one of 2 to 4 lines the second pass has
                   no line and is not left out: its first_row 4 lies behind the pixels allocated */
                pass++;
                row = img_readgif_interlace_passes[pass].first_row;
                row_step = img_readgif_interlace_passes[pass].row_step;
            }
        }
        img_readgif_file->getc(gif->file);

        if (bitmap != NULL) {
            uint copy_height = ((uint)gif->image.height < bitmap->height) ? (uint)gif->image.height : bitmap->height;
            uint copy_width = ((uint)gif->image.width < bitmap->width) ? (uint)gif->image.width : bitmap->width;

            memory_copy_rect(bitmap->data, pixels, gif->image.left, gif->image.top, 0, 0, (int)copy_width,
                             (int)copy_height, (int)bitmap->width, gif->image.width);
        }
        if (pixels != NULL) {
            img_readgif_memory->free(pixels, "F:\\btm\\INSANE\\source\\image\\Readgif.c", 484);
        }
        pixels = NULL;
    }
    return 0;
}

/* Reads one image file into a bitmap and a palette: Open, GetFrame, Close. Returns 0 or the error. */
int __cdecl img_readgif_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_readgif_Open(&handle, filename);
    if (err == 0) {
        err = img_readgif_GetFrame(handle, bitmap, palette);
        img_readgif_Close(&handle);
    }
    return err;
}
