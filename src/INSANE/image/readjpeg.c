#include "rs3d_decls.h"

/* readjpeg.c: INSANE's reader for JPEG files, a LecShare module over the IJG JPEG library, which it gives
   its own memory and file services. Files whose names differ only in a running number are read as the frames
   of one animation (see readauto.c). It reports every image as one of 24 bits and never fills in a palette;
   an image whose colors are not stored as YCbCr is taken for a gray one. */

/* The version of the JPEG library's interface, and its memory pool that lasts for one image. */
#ifndef JPEG_LIB_VERSION
#define JPEG_LIB_VERSION 62
#endif
#ifndef JPOOL_IMAGE
#define JPOOL_IMAGE 1
#endif

/* readanim_services.Info: the first number that asks for a file extension; this reader has only one */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
#endif

/* Pixel types of the bitmap services' alloc, both of 24 bits: blue in the first byte, red in the first byte. */
#ifndef BITMAP_TYPE_RGB888
#define BITMAP_TYPE_RGB888 4
#endif
#ifndef BITMAP_TYPE_BGR888
#define BITMAP_TYPE_BGR888 9
#endif

/* Keeps the LecShare service table and the config string, and registers the module's two
   interfaces: the module itself and its READANIM reader. Always returns 0. */
int __cdecl img_readjpeg_Register(LecShare_ServiceTable *lecshare, char *config)
{
    img_readjpeg_lecshare = lecshare;
    img_readjpeg_module_config = config;
    img_readjpeg_lecshare->Register("LECMODULE=insane_readjpeg", &img_readjpeg_lecmodule_interface);
    img_readjpeg_lecshare->Register("READANIM=insane_jpeg", &img_readjpeg_interface);
    return 0;
}

/* Takes back the two registrations of img_readjpeg_Register. */
void __cdecl img_readjpeg_Unregister(void)
{
    img_readjpeg_lecshare->Unregister("READANIM=insane_jpeg");
    img_readjpeg_lecshare->Unregister("LECMODULE=insane_readjpeg");
}

/* Subscribes to the memory, file and bitmap services. Returns 0, or -1 after a message that names
   the first one it did not get; the others stay subscribed then. */
int __cdecl img_readjpeg_Startup(void)
{
    img_readjpeg_memory =
        img_readjpeg_lecshare->Subscribe("MEMORY.workspace", img_readjpeg_module_config);
    img_readjpeg_file = img_readjpeg_lecshare->Subscribe("FILE.io", img_readjpeg_module_config);
    img_readjpeg_bitmap =
        img_readjpeg_lecshare->Subscribe("BITMAP.work", img_readjpeg_module_config);

    if (img_readjpeg_memory == NULL) {
        img_readjpeg_lecshare->Printf("ReadJpeg Module: Cannot allocate memory services.");
        return -1;
    }
    if (img_readjpeg_file == NULL) {
        img_readjpeg_lecshare->Printf("ReadJpeg Module: Cannot allocate file services.");
        return -1;
    }
    if (img_readjpeg_bitmap == NULL) {
        img_readjpeg_lecshare->Printf("ReadJpeg Module: Cannot allocate bitmap services.");
        return -1;
    }
    return 0;
}

/* Unsubscribes the three services of img_readjpeg_Startup. */
void __cdecl img_readjpeg_Shutdown(void)
{
    img_readjpeg_lecshare->Unsubscribe(img_readjpeg_memory);
    img_readjpeg_lecshare->Unsubscribe(img_readjpeg_file);
    img_readjpeg_lecshare->Unsubscribe(img_readjpeg_bitmap);
}

/* Returns a text about the reader: 0 its name, 1 a short description, 2 a long one, 100 the file
   extension; an empty string for any other number. */
char *__cdecl img_readjpeg_Info(int what)
{
    switch (what) {
    case 0:
        return "Jpeg";
    case 1:
        return "Reads Jpeg (.JPG) files.";
    case 2:
        return "This module reads JPEG files. If multiple numerically-sequenced files are available, they will be treated as as a single animation.";
    case READANIM_INFO_EXTENSION:
        return ".JPG";
    default:
        return "";
    }
}

/* Returns 1 when filename ends in ".jpg", in either case, and 0 otherwise. pass is not used. */
int __cdecl img_readjpeg_Recognize(char *filename, int pass)
{
    int length = strlen(filename);

    if (length > 3 && _strcmpi(filename + length - 4, ".jpg") == 0) {
        return 1;
    }
    return 0;
}

/* Opens a JPEG file, reads its header, counts the files of its numbered sequence, and
   stores a new reader handle through handle. Returns 0, -1 when the handle cannot be allocated or
   -103 when the file cannot be opened; *handle is left alone on an error. */
int __cdecl img_readjpeg_Open(void **handle, char *filename)
{
    img_readjpeg_handle *jpeg;
    int err = 0;

    jpeg = img_readjpeg_memory->alloc(sizeof(img_readjpeg_handle),
                                      "F:\\btm\\INSANE\\source\\image\\readjpeg.c", 211);
    err = (jpeg != NULL) ? 0 : -1;
    if (err == 0) {
        jpeg->file = img_readjpeg_file->open(filename, "rb");
        if (jpeg->file != NULL) {
            jpeg_set_memory_services(img_readjpeg_memory);
            jpeg_set_file_services(img_readjpeg_file);
            jpeg->cinfo.err = jpeg_std_error(&img_readjpeg_error_mgr);
            jpeg_CreateDecompress(&jpeg->cinfo, JPEG_LIB_VERSION, sizeof(jpeg_decompress_struct));
            jpeg_stdio_src(&jpeg->cinfo, jpeg->file);
            jpeg_read_header(&jpeg->cinfo, true);
            jpeg->frame_index = 0;
            jpeg->num_frames = img_readauto_CountFrames(img_readjpeg_file, filename);
            strcpy(jpeg->filename, filename);
            *handle = jpeg;
            return 0;
        }
        err = -103;
        if (jpeg != NULL) {
            img_readjpeg_memory->free(jpeg, "F:\\btm\\INSANE\\source\\image\\readjpeg.c", 241);
        }
        jpeg = NULL;
    }
    return err;
}

/* Closes the handle's file, frees the handle and sets *handle to NULL. Nothing happens when handle
   or *handle is NULL. */
void __cdecl img_readjpeg_Close(void **handle)
{
    /* note: the decompressor is destroyed only where img_readjpeg_GetFrame decodes the image */
    img_readjpeg_handle *jpeg;

    if (handle != NULL && *handle != NULL) {
        jpeg = *handle;
        if (jpeg->file != NULL) {
            img_readjpeg_file->close(jpeg->file);
        }
        if (*handle != NULL) {
            img_readjpeg_memory->free(*handle, "F:\\btm\\INSANE\\source\\image\\readjpeg.c", 264);
        }
        *handle = NULL;
    }
}

/* Gives what the caller asks for through each pointer that is not NULL: the image's size, the
   number of frames, and a speed and a pixel type that are the same for every file (100000 and 24 bits).
   Returns 0, or -105 without a handle. */
int __cdecl img_readjpeg_GetInfo(void *handle, int *width, int *height, int *speed, int *format,
                                 int *frames)
{
    img_readjpeg_handle *jpeg = handle;

    if (handle == NULL) {
        return -105;
    }
    if (width != NULL) {
        *width = jpeg->cinfo.image_width;
    }
    if (height != NULL) {
        *height = jpeg->cinfo.image_height;
    }
    if (frames != NULL) {
        *frames = jpeg->num_frames;
    }
    if (speed != NULL) {
        *speed = 100000;
    }
    if (format != NULL) {
        *format = BITMAP_TYPE_RGB888;
    }
    return 0;
}

/* Reads the next frame into bitmap, converting it to the bitmap's pixels. The first one is the
   handle's own file; each later one is the next file of the numbered sequence, which
   img_readjpeg_Load opens. Without a bitmap the first frame is only counted. Returns 0, -101 when
   the work bitmap cannot be allocated, or for a later frame img_readjpeg_Load's result. palette is
   never written. */
int __cdecl img_readjpeg_GetFrame(void *handle, bitmap *bitmap, uint *palette)
{
    img_readjpeg_handle *jpeg = handle;
    int width;
    int height;
    struct bitmap *work;
    byte *dst_row;
    int row_bytes;
    JSAMPARRAY scanlines;
    byte *src;
    byte *dst;
    int i;

    if (jpeg->frame_index++ != 0) {
        /* note: the result is not looked at, so next_filename may not hold a new name */
        img_readauto_NextName(jpeg->next_filename, jpeg->filename, jpeg->frame_index - 1);
        strcpy(jpeg->filename, jpeg->next_filename);
        return img_readjpeg_Load(bitmap, palette, jpeg->next_filename);
    }

    if (bitmap != NULL) {
        width = jpeg->cinfo.image_width;
        height = jpeg->cinfo.image_height;
        work = NULL;
        img_readjpeg_bitmap->alloc(&work, width, height, BITMAP_TYPE_BGR888);
        if (work == NULL) {
            img_readjpeg_lecshare->Printf("img_readjpeg_GetFrame: Can't allocate work memory.");
            return -101;
        }
        dst_row = work->data;
        jpeg_start_decompress(&jpeg->cinfo);
        row_bytes = jpeg->cinfo.output_width * jpeg->cinfo.output_components;
        scanlines = jpeg->cinfo.mem->alloc_sarray((j_common_ptr)&jpeg->cinfo, JPOOL_IMAGE,
                                                  row_bytes, 1);
        while (jpeg->cinfo.output_scanline < jpeg->cinfo.output_height) {
            jpeg_read_scanlines(&jpeg->cinfo, scanlines, 1);
            if (jpeg->cinfo.jpeg_color_space == JCS_YCbCr) {
                memcpy(dst_row, scanlines[0], row_bytes);
            } else {
                /* note: every other color space is taken for gray, one byte a pixel */
                src = scanlines[0];
                dst = dst_row;
                for (i = 0; i < row_bytes; i++) {
                    *dst++ = *src;
                    *dst++ = *src;
                    *dst++ = *src;
                    src++;
                }
            }
            dst_row += work->pitch;
        }
        jpeg_finish_decompress(&jpeg->cinfo);
        jpeg_destroy_decompress(&jpeg->cinfo);
        bitmap_blit(bitmap, NULL, 0, 0, work, NULL);
        img_readjpeg_bitmap->free(&work);
    }
    return 0;
}

/* Reads the first frame of a file into bitmap. Returns 0, or the error of img_readjpeg_Open or
   img_readjpeg_GetFrame. */
int __cdecl img_readjpeg_Load(bitmap *bitmap, uint *palette, char *filename)
{
    void *handle;
    int err;

    err = img_readjpeg_Open(&handle, filename);
    if (err == 0) {
        err = img_readjpeg_GetFrame(handle, bitmap, palette);
        img_readjpeg_Close(&handle);
    }
    return err;
}
