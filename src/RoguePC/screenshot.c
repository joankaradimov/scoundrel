#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* screenshot: writes the picture on the screen to a numbered BMP file; the F12 key makes one, whose name is
   "snap_" and the first free number (CheckSnapKey). A debug print of the free memory, which nothing calls,
   stands here too. */

#ifndef BMP_HEADER_SIZE
#define BMP_HEADER_SIZE 26
#endif
#ifndef SCREENSHOT_MAX_FILES
#define SCREENSHOT_MAX_FILES 100
#endif
#ifndef GSYS_MEMORY_SIZE
#define GSYS_MEMORY_SIZE 0x4000000
#endif

/* Grabs the frame buffer and writes it as "<prefix>NNN.bmp" (24-bit, bottom-up, BGR rows), NNN being
   the first number from 000 to 099 whose file cannot be opened for reading. When all 100 exist, the
   last of them is overwritten. Nothing is written when the grab fails. */
void __cdecl screenshot_SaveBMP(char *prefix)
{
    uchar *pixels;
    ushort width;
    ushort height;
    uchar bpp;
    uchar header[BMP_HEADER_SIZE];
    char file_name[80];
    uint file_size;
    uchar *row;
    uchar *src;
    uchar *dst;
    FILE *file;
    int number;
    int x;
    int y;

    if (hal_GrabScreen(&pixels, &width, &height, &bpp)) {
        file_size = width * height * 3 + BMP_HEADER_SIZE;

        /* the file header: the signature, the file's size, two reserved words, the pixels' offset */
        header[0] = 'B';
        header[1] = 'M';
        header[2] = (uchar)(file_size & 0xff);
        header[3] = (uchar)((file_size >> 8) & 0xff);
        header[4] = (uchar)((file_size >> 16) & 0xff);
        header[5] = (uchar)((file_size >> 24) & 0xff);
        header[6] = header[7] = header[8] = header[9] = 0;
        header[10] = BMP_HEADER_SIZE;
        header[11] = header[12] = header[13] = 0;
        /* the 12-byte core header: its size, width, height, planes, bits per pixel */
        header[14] = 12;
        header[15] = header[16] = header[17] = 0;
        header[18] = (uchar)(width & 0xff);
        header[19] = (uchar)(width >> 8);
        header[20] = (uchar)(height & 0xff);
        header[21] = (uchar)(height >> 8);
        header[22] = 1;
        header[23] = 0;
        header[24] = 24;
        header[25] = 0;

        for (number = 0; number < SCREENSHOT_MAX_FILES; number++) {
            sprintf(file_name, "%s%03d.bmp", prefix, number);
            file = fopen(file_name, "rb");
            if (file == NULL) {
                break;
            }
            fclose(file);
        }

        row = gsys_malloc(width * 3, 0);
        if (row != NULL) {
            file = fopen(file_name, "wb");
            if (file != NULL) {
                fwrite(header, BMP_HEADER_SIZE, 1, file);
                /* note: the format asks for rows padded to 4 bytes; these are not */
                for (y = 0; y < height; y++) {
                    dst = row;
                    src = pixels + (height - 1 - y) * width * 3;
                    for (x = 0; x < width; x++) {
                        dst[0] = src[2];
                        dst[1] = src[1];
                        dst[2] = src[0];
                        src += 3;
                        dst += 3;
                    }
                    fwrite(row, width, 3, file);
                }
                fclose(file);
            }
            gsys_free(row);
        }
        gsys_free(pixels);
    }
}

/* Prints two debug texts: the available physical and virtual memory GlobalMemoryStatus reports, and
   the GSYS memory in use, taken as 64 MB less what gsys_GetFreeMemory returns. Nothing calls it. */
void __cdecl screenshot_PrintMemoryStatus(void)
{
    char text[80];
    _MEMORYSTATUS status;

    status.dwLength = sizeof(status);
    GlobalMemoryStatus(&status);
    sprintf(text, "Available: Phys: %d\n           Virt: %d", status.dwAvailPhys, status.dwAvailVirtual);
    hal_PrintDebugText(text);
    sprintf(text, "GSYS-used: %d", GSYS_MEMORY_SIZE - gsys_GetFreeMemory());
    hal_PrintDebugText(text);
}
