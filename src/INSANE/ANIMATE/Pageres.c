#include "rs3d_decls.h"

/* pageres.c: INSANE's page resources, a LecShare module that offers the ANIMRES service "insane_page". A
   page is an image cut into numbered cells by lines of the colour of its first pixel, read from an image
   file or from a PRes block in memory; a cell is drawn in one colour, blended by its own alpha, or copied as
   it is. The front end has its fonts in such pages, a cell a character, and its mouse cursors, a cell a
   frame. One page is built into the program and is taken where a caller gives none. */

#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif
#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* The flags of pageres_draw */
#ifndef ANIMRES_DRAW_OPAQUE
#define ANIMRES_DRAW_OPAQUE 0x1
#endif
#ifndef ANIMRES_DRAW_COLOR
#define ANIMRES_DRAW_COLOR 0x2
#endif

/* Register slot of the insane_pageres LecShare module: keeps the service table and the config string
   and registers the module's interface and the ANIMRES services it offers. Returns 0. */
int __cdecl pageres_register(LecShare_ServiceTable *lecshare, char *config)
{
    pageres_lecshare = lecshare;
    pageres_module_config = config;
    lecshare->Register("LECMODULE=insane_pageres", &pageres_lecmodule_interface);
    pageres_lecshare->Register("ANIMRES=insane_page", &pageres_interface);
    return 0;
}

/* Unregister slot of the insane_pageres LecShare module: takes both interfaces back. */
void __cdecl pageres_unregister(void)
{
    pageres_lecshare->Unregister("ANIMRES=insane_page");
    pageres_lecshare->Unregister("LECMODULE=insane_pageres");
}

/* Startup slot of the insane_pageres LecShare module: subscribes the image reader, bitmap and memory
   services and opens the page built into the program as the current one. Returns -1, with a message,
   when a service is missing, and otherwise what pageres_open returns. */
int __cdecl pageres_startup(void)
{
    pageres_readanim = pageres_lecshare->Subscribe("READANIM.images", pageres_module_config);
    pageres_bitmap = pageres_lecshare->Subscribe("BITMAP.storage", pageres_module_config);
    pageres_memory = pageres_lecshare->Subscribe("MEMORY.workspace", pageres_module_config);
    if (pageres_bitmap == NULL) {
        pageres_lecshare->Printf("PageRes Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (pageres_memory == NULL) {
        pageres_lecshare->Printf("PageRes Module: Cannot allocate memory services.");
        return -1;
    }
    if (pageres_readanim == NULL) {
        pageres_lecshare->Printf("PageRes Module: Cannot allocate readanim services.");
        return -1;
    }
    return pageres_open(&pageres_default_page, pageres_builtin_pres);
}

/* Shutdown slot of the insane_pageres LecShare module: gives the three services back and closes the
   current page. */
void __cdecl pageres_shutdown(void)
{
    pageres_lecshare->Unsubscribe(pageres_readanim);
    pageres_lecshare->Unsubscribe(pageres_memory);
    pageres_lecshare->Unsubscribe(pageres_bitmap);
    /* note: the page is freed through the bitmap and memory services just given back */
    pageres_close(&pageres_default_page);
}

/* Opens a page: an image cut into cells by lines of the colour of its first pixel. name is the name
   of an image file, or the address of a PRes block in memory, which starts with the string "PRes".
   Stores the page through res and returns 0, or returns the error of the reader or of the bitmap
   service, or -1 without memory, and stores nothing. */
int __cdecl pageres_open(pageres_page **res, char *name)
{
    int format;
    int count;
    int width;
    int height;
    int i;
    pageres_page *page;
    bitmap *image;
    int err;
    void *handle;
    uint palette[256];

    if (strcmp(name, "PRes") == 0) {
        return pageres_open_pres(res, (pageres_pres *)name);
    }

    err = pageres_readanim->Open(&handle, name);
    if (err == 0) {
        pageres_readanim->GetInfo(handle, &width, &height, NULL, &format, NULL);
        err = pageres_bitmap->alloc(&image, width, height, format);
        if (err == 0) {
            pageres_readanim->GetFrame(handle, image, palette);
            for (count = 0; pageres_find_cell(image, count, NULL) == 0; count++) {
            }
            page = pageres_memory->alloc(sizeof(pageres_page) + count * sizeof(bitmap_clip_rect),
                                         "F:\\btm\\INSANE\\source\\ANIMATE\\Pageres.c", 221);
            err = page != NULL ? 0 : -1;
            if (err == 0) {
                memory_copy(page->palette, palette, sizeof(palette));
                memory_copy(page->alpha_palette, palette, sizeof(palette));
                /* in this palette an entry's alpha is its index: ANIMRES_DRAW_COLOR blends color by it, so
                   index 0 draws nothing and index 255 draws it whole. alpha_palette keeps the image's own */
                for (i = 0; i < 256; i++) {
                    page->palette[i][3] = (byte)i;
                }
                /* a palette whose every alpha is 0xfe or 0xff has none of its own: only its last
                   colour is transparent then */
                for (i = 0; i < 256; i++) {
                    if (page->alpha_palette[i][3] < 0xfe) {
                        break;
                    }
                }
                if (i >= 256) {
                    for (i = 0; i < 256; i++) {
                        page->alpha_palette[i][3] = i != 255 ? 0xff : 0;
                    }
                }
                page->bitmap = image;
                page->count = count;
                for (i = 0; i < count; i++) {
                    pageres_find_cell(image, i, &page->cells[i]);
                }
                pageres_readanim->Close(&handle);
                *res = page;
                return 0;
            }
            pageres_bitmap->free(&image);
        }
        pageres_readanim->Close(&handle);
    }
    return err;
}

/* Builds a page from a PRes block in memory, whose numbers have their high byte first: unpacks its
   8-bit image, copies its palette and finds its cells. Stores the page through res and returns 0, or
   returns the bitmap service's error, or -1 without memory, and stores nothing. */
int __cdecl pageres_open_pres(pageres_page **res, pageres_pres *pres)
{
    int count;
    int width;
    int packed_size;
    int height;
    int i;
    pageres_page *page;
    bitmap *image;
    int err;
    int size;

    width = pres->width[0] << 8 | pres->width[1];
    height = pres->height[0] << 8 | pres->height[1];
    /* note: read and never used */
    packed_size = pres->packed_size[0] << 24 | pres->packed_size[1] << 16 | pres->packed_size[2] << 8 |
                  pres->packed_size[3];
    (void)packed_size;
    size = pres->size[0] << 24 | pres->size[1] << 16 | pres->size[2] << 8 | pres->size[3];

    err = pageres_bitmap->alloc(&image, width, height, BITMAP_TYPE_INDEXED);
    if (err == 0) {
        rle_decode(image->data, pres->data, size);
        for (count = 0; pageres_find_cell(image, count, NULL) == 0; count++) {
        }
        page = pageres_memory->alloc(sizeof(pageres_page) + count * sizeof(bitmap_clip_rect),
                                     "F:\\btm\\INSANE\\source\\ANIMATE\\Pageres.c", 292);
        err = page != NULL ? 0 : -1;
        if (err == 0) {
            /* note: alpha_palette is left as the memory came, and pageres_draw reads it when it is
               called with neither flag */
            memory_copy(page->palette, pres->palette, sizeof(page->palette));
            /* an entry's alpha is its index here too */
            for (i = 0; i < 256; i++) {
                page->palette[i][3] = (byte)i;
            }
            page->bitmap = image;
            page->count = count;
            for (i = 0; i < count; i++) {
                pageres_find_cell(image, i, &page->cells[i]);
            }
            *res = page;
            return 0;
        }
        pageres_bitmap->free(&image);
    }
    return err;
}

/* Frees a page and its bitmap and clears the caller's pointer to it. */
void __cdecl pageres_close(pageres_page **res)
{
    pageres_page *page = *res;

    /* note: the page is read before the test for a null one */
    if (page->bitmap != NULL) {
        pageres_bitmap->free(&page->bitmap);
    }
    if (*res != NULL) {
        pageres_memory->free(*res, "F:\\btm\\INSANE\\source\\ANIMATE\\Pageres.c", 329);
    }
    *res = NULL;
}

/* Draws cell index of a page, the one built into the program when res is NULL, into a bitmap with its
   top left corner at (x, y), clipped to the rectangle clip when there is one. ANIMRES_DRAW_COLOR draws the
   cell's shape in color, ANIMRES_DRAW_OPAQUE copies the cell without blending, and with neither it is
   blended by its own alpha. The two that blend scale by color's high byte, or by 0xff where the
   bitmap has a palette. Returns 0, -1 without a page and -105 for a cell the page does not have.
   back_color and text_pos are not used. */
int __cdecl pageres_draw(void *res, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, uint color, int back_color,
                         int index, uint flags, char *text_pos)
{
    bitmap_clip_rect rect;
    pageres_page *page = res;

    if (page == NULL) {
        page = pageres_default_page;
    }
    if (page == NULL) {
        return -1;
    }
    if (index < 0 || index >= page->count) {
        return -105;
    }

    rect = page->cells[index];
    rect.x = x;
    rect.y = y;
    if (clip != NULL) {
        rect_intersect(&rect, &rect, clip);
    }
    if (flags & ANIMRES_DRAW_COLOR) {
        bitmap_blit_color(bitmap, &rect, x - page->cells[index].x, y - page->cells[index].y, page->bitmap,
                          page->palette, bitmap->format == BITMAP_FORMAT_PALETTE ? 0xff : color >> 24, color);
    } else if (flags & ANIMRES_DRAW_OPAQUE) {
        bitmap_blit(bitmap, &rect, x - page->cells[index].x, y - page->cells[index].y, page->bitmap, page->palette);
    } else {
        bitmap_blit_alpha(bitmap, &rect, x - page->cells[index].x, y - page->cells[index].y, page->bitmap,
                          page->alpha_palette, bitmap->format == BITMAP_FORMAT_PALETTE ? 0xff : color >> 24);
    }
    return 0;
}

/* Returns the number of cells of a page, the one built into the program when res is NULL, and 0
   without one. */
int __cdecl pageres_get_count(pageres_page *res)
{
    if (res == NULL) {
        res = pageres_default_page;
    }
    if (res == NULL) {
        return 0;
    }
    return res->count;
}

/* Slot +0xc of the ANIMRES services: returns 0 with a page and without one. */
int __cdecl FUN_0050b355(pageres_page *res)
{
    if (res == NULL) {
        res = pageres_default_page;
    }
    if (res == NULL) {
        return 0;
    }
    return 0;
}

/* Slot +0x10 of the ANIMRES services: returns 0 with a page and without one. */
int __cdecl FUN_0050b374(pageres_page *res)
{
    if (res == NULL) {
        res = pageres_default_page;
    }
    if (res == NULL) {
        return 0;
    }
    return 0;
}

/* Returns the width of a cell of a page, the one built into the program when res is NULL, and 1 without
   one. The index is not checked. */
int __cdecl pageres_get_width(pageres_page *res, int index)
{
    if (res == NULL) {
        res = pageres_default_page;
    }
    if (res == NULL) {
        return 1;
    }
    return res->cells[index].width;
}

/* Returns the height of a cell of a page, the one built into the program when res is NULL, and 1 without
   one. The index is not checked. */
int __cdecl pageres_get_height(pageres_page *res, int index)
{
    if (res == NULL) {
        res = pageres_default_page;
    }
    if (res == NULL) {
        return 1;
    }
    return res->cells[index].height;
}

/* Finds the next cell of a page's bitmap, whose cells are separated by lines of the colour at (0, 0).
   Index 0 starts the scan at (1, 1), and any other index goes on from the cell found last, whatever
   its value. Stores the cell's rectangle through rect when it is given. Returns 0, -1 when the rows
   are at their end and -2 when the scan stops on a separating line. */
int __cdecl pageres_find_cell(bitmap *bitmap, int index, bitmap_clip_rect *rect)
{
    int width;
    int height;

    if (index == 0) {
        pageres_scan_x = 1;
        pageres_scan_y = 1;
        pageres_grid_color = pageres_get_pixel(bitmap, 0, 0);
        while (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) == pageres_grid_color &&
               pageres_scan_x < bitmap->width) {
            pageres_scan_x++;
        }
    } else {
        /* past the last cell, then past the line after it */
        while (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) != pageres_grid_color &&
               pageres_scan_x < bitmap->width) {
            pageres_scan_x++;
        }
        while (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) == pageres_grid_color &&
               pageres_scan_x < bitmap->width) {
            pageres_scan_x++;
        }
        /* no line above: the row is at its end, and the next one starts below the second line from here down */
        if (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y - 1) != pageres_grid_color) {
            pageres_scan_x = 1;
            do {
                pageres_scan_y++;
                if (pageres_scan_y >= bitmap->height) {
                    return -1;
                }
            } while (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) != pageres_grid_color);
            do {
                pageres_scan_y++;
                if (pageres_scan_y >= bitmap->height) {
                    return -1;
                }
            } while (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) != pageres_grid_color);
            pageres_scan_y++;
        }
    }

    if (pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y) == pageres_grid_color) {
        return -2;
    }
    for (width = 1; pageres_get_pixel(bitmap, pageres_scan_x + width, pageres_scan_y) != pageres_grid_color &&
                    width + pageres_scan_x < bitmap->width;
         width++) {
    }
    for (height = 1; pageres_get_pixel(bitmap, pageres_scan_x, pageres_scan_y + height) != pageres_grid_color &&
                     height + pageres_scan_y < bitmap->height;
         height++) {
    }
    if (rect != NULL) {
        rect->x = pageres_scan_x;
        rect->y = pageres_scan_y;
        rect->width = width;
        rect->height = height;
    }
    return 0;
}

/* Returns one pixel of a bitmap: its palette index where the bitmap has a palette, and otherwise the
   four bytes bitmap_unpack_pixels makes of it. */
uint __cdecl pageres_get_pixel(bitmap *bitmap, int x, int y)
{
    uint pixel;

    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        return bitmap->data[bitmap->pitch * y + x * bitmap->bytes_per_pixel];
    }
    bitmap_unpack_pixels(bitmap->data + bitmap->pitch * y + bitmap->bytes_per_pixel * x, bitmap, 1, NULL, &pixel);
    return pixel;
}
