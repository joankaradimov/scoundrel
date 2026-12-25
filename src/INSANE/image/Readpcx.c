#include "rs3d_decls.h"

/* readpcx.c: INSANE's reader for 8-bit PCX files, a LecShare module. It takes the image for one that starts
   at 0, 0 and reads the 256 colors from behind the pixels. Files whose names differ only in a running number
   are read as the frames of one animation (see readauto.c). */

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
int __cdecl img_readpcx_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readpcx_lecshare = lecshare;
    img_readpcx_module_config = config;
    lecshare->Register("LECMODULE=insane_readpcx", &img_readpcx_lecmodule_interface);
    img_readpcx_lecshare->Register("READANIM=insane_pcx", &img_readpcx_interface);
    return 0;
}

/* Takes both interfaces off the LecShare registry again. */
void __cdecl img_readpcx_Unregister(void)
{
    img_readpcx_lecshare->Unregister("READANIM=insane_pcx");
    img_readpcx_lecshare->Unregister("LECMODULE=insane_readpcx");
}

/* Subscribes to the memory and file services; returns 0, or -1 where one is missing. */
int __cdecl img_readpcx_Startup(void)
{
    img_readpcx_memory = img_readpcx_lecshare->Subscribe("MEMORY.workspace", img_readpcx_module_config);
    img_readpcx_file = img_readpcx_lecshare->Subscribe("FILE.io", img_readpcx_module_config);

    if (img_readpcx_memory == NULL) {
        img_readpcx_lecshare->Printf("ReadPcx Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readpcx_file == NULL) {
        img_readpcx_lecshare->Printf("ReadPcx Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Gives back the two services Startup subscribed to. */
void __cdecl img_readpcx_Shutdown(void)
{
    img_readpcx_lecshare->Unsubscribe(img_readpcx_memory);
    img_readpcx_lecshare->Unsubscribe(img_readpcx_file);
}

/* Returns one of the reader's texts: 0 its name, 1 a short and 2 a long description, 100 the extension
   it reads; an empty string for any other number. */
char * __cdecl img_readpcx_Info(int what)
{
    char *text;

    switch (what) {
    case 0:
        text = "PCX (8-Bit)";
        break;
    case 1:
        text = "Reads 8-Bit PCX files.";
        break;
    case 2:
        text = "This module reads 8-Bit PCX files. If multiple numerically-sequenced files are available, they will be treated as as a single animation.";
        break;
    case READANIM_INFO_EXTENSION:
        text = ".PCX";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Returns 1 for a file this reader takes: by its extension, or (pass other than 0) by its first byte. */
int __cdecl img_readpcx_Recognize(char *filename, int pass)
{
    int len;
    void *file;
    img_readpcx_header header;

    len = (int)strlen(filename);
    if (len > 4 && _strcmpi(filename + len - 4, ".pcx") == 0) {
        return 1;
    }
    if (pass != 0) {
        file = img_readpcx_file->open(filename, "rb");
        if (file != NULL) {
            img_readpcx_file->read(file, &header, sizeof(img_readpcx_header));
            img_readpcx_file->close(file);
            if (header.manufacturer == 10) {
                return 1;
            }
        }
    }
    return 0;
}

/* Opens a PCX file: allocates the reader's handle, reads and checks the header and counts the files of
   the sequence. Returns 0 and the handle, or an error below 0. */
int __cdecl img_readpcx_Open(void **handle, char *filename)
{
    img_readpcx_handle *pcx;
    int err;

    pcx = img_readpcx_memory->alloc(sizeof(img_readpcx_handle), "F:\\btm\\INSANE\\source\\image\\Readpcx.c", 233);
    err = (pcx != NULL) ? 0 : -1;
    if (err == 0) {
        pcx->file = img_readpcx_file->open(filename, "rb");
        if (pcx->file != NULL) {
            img_readpcx_file->read(pcx->file, &pcx->header, sizeof(img_readpcx_header));
            if (pcx->header.manufacturer == 10) {
                pcx->frame_index = 0;
                pcx->num_frames = img_readauto_CountFrames(img_readpcx_file, filename);
                strcpy(pcx->filename, filename);
                *handle = pcx;
                return 0;
            }
            err = -102;
            img_readpcx_lecshare->Printf("img_readpcx_Open: File %s is mangled", filename);
            img_readpcx_file->close(pcx->file);
        } else {
            err = -103;
        }
        if (pcx != NULL) {
            img_readpcx_memory->free(pcx, "F:\\btm\\INSANE\\source\\image\\Readpcx.c", 257);
        }
        pcx = NULL;
    } else {
        img_readpcx_lecshare->Printf("img_readpcx_Open: Cannot alloc work buffer");
    }
    return err;
}

/* Closes the image file, frees the reader's handle and clears it. */
void __cdecl img_readpcx_Close(void **handle)
{
    if (handle != NULL && *handle != NULL) {
        img_readpcx_handle *pcx = *handle;

        if (pcx->file != NULL) {
            img_readpcx_file->close(pcx->file);
        }
        if (*handle != NULL) {
            img_readpcx_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\Readpcx.c", 280);
        }
        *handle = NULL;
    }
}

/* Gives the image's size, the speed (always 100000), the type of bitmap that holds a frame (always
   BITMAP_TYPE_INDEXED) and the number of frames, each where the caller passed a pointer for it. Returns
   0, or -105 without a handle. */
int __cdecl img_readpcx_GetInfo(void *handle, int *width, int *height, int *speed, int *format, int *frames)
{
    img_readpcx_handle *pcx = handle;

    if (handle == NULL) {
        return -105;
    }
    /* note: the size is right for an image that starts at 0: xmin and ymin are not taken off */
    if (width != NULL) {
        *width = pcx->header.xmax + 1;
    }
    if (height != NULL) {
        *height = pcx->header.ymax + 1;
    }
    if (frames != NULL) {
        *frames = pcx->num_frames;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        *format = BITMAP_TYPE_INDEXED;
    }
    return 0;
}

/* Reads the next frame into the bitmap and the palette; palette can be NULL, bitmap cannot. The first
   frame is the opened file; each later one is the next file of the numbered sequence, loaded whole.
   Returns 0 or an error below 0. */
int __cdecl img_readpcx_GetFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_readpcx_handle *pcx = handle;
    byte *pixels;
    byte *out;
    uint width;
    uint height;
    uint size;
    byte ch;
    byte run_length;
    int color;

    if (pcx->frame_index++ != 0) {
        img_readauto_NextName(pcx->next_filename, pcx->filename, pcx->frame_index - 1);
        strcpy(pcx->filename, pcx->next_filename);
        return img_readpcx_Load(bitmap, palette, pcx->next_filename);
    }

    /* note: the value is never used, and the read comes before the test of bitmap for NULL below */
    pixels = bitmap->data;
    width = (uint)(pcx->header.xmax + 1);
    height = (uint)(pcx->header.ymax + 1);
    size = width * height;
    pixels = img_readpcx_memory->alloc(size, "F:\\btm\\INSANE\\source\\image\\Readpcx.c", 343);
    if (pixels != NULL) {
        out = pixels;
        while (out < pixels + size) {
            ch = (byte)img_readpcx_file->getc(pcx->file);
            if ((ch & 0xc0) == 0xc0) {
                /* note: a run is not checked against the end of the buffer */
                run_length = ch & 0x3f;
                ch = (byte)img_readpcx_file->getc(pcx->file);
                while (run_length-- != 0) {
                    *out++ = ch;
                }
            } else {
                *out++ = ch;
            }
        }
        if (bitmap != NULL) {
            uint copy_height = (height < bitmap->height) ? height : bitmap->height;
            uint copy_width = (width < bitmap->width) ? width : bitmap->width;

            memory_copy_rect(bitmap->data, pixels, 0, 0, 0, 0, (int)copy_width, (int)copy_height,
                             (int)bitmap->width, (int)width);
        }
        if (pixels != NULL) {
            img_readpcx_memory->free(pixels, "F:\\btm\\INSANE\\source\\image\\Readpcx.c", 369);
        }
        pixels = NULL;
    } else {
        img_readpcx_lecshare->Printf("img_readpcx_GetFrame: Can't allocate work memory");
        return -101;
    }

    /* the palette behind the pixels: one marker byte, then 256 colors of 3 bytes */
    img_readpcx_file->getc(pcx->file);
    if (palette != NULL) {
        for (color = 0; color < 256; color++) {
            img_readpcx_file->read(pcx->file, &palette[color], 3);
            palette[color] = (palette[color] & 0xffffff) | 0xff000000;
        }
    } else {
        img_readpcx_file->seek(pcx->file, 256 * 3, SEEK_CUR);
    }
    return 0;
}

/* Reads one image file into a bitmap and a palette: Open, GetFrame, Close. Returns 0 or the error. */
int __cdecl img_readpcx_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_readpcx_Open(&handle, filename);
    if (err == 0) {
        err = img_readpcx_GetFrame(handle, bitmap, palette);
        img_readpcx_Close(&handle);
    }
    return err;
}
