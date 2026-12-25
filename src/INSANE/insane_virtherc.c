#include "rs3d_decls.h"

/* insane_virtherc: INSANE's virtual text screen, a LecShare module behind the service VIRTHERC. Other
   modules of INSANE and Sweet (cache.c, bundle.c, dirty.c and more) print their debugging messages on it
   where their debug flags ask for it, and debug.c shows its rows in the debug window. The screen is 80 x 25
   characters kept in a bitmap, a byte a character, with a cursor; it scrolls up when it is full. Each row
   ends in a 0, so that it can be read as a string. */

#ifndef BITMAP_TYPE_INDEXED
#define BITMAP_TYPE_INDEXED 0 /* 8 bits, no palette */
#endif

/* Registers the module and its VIRTHERC service with LecShare, keeps config for the subscriptions
   virtherc_startup makes, and sets the text screen's size to 80 x 25. Always returns 0. */
int __cdecl virtherc_register(LecShare_ServiceTable *lecshare, char *config)
{
    virtherc_lecshare = lecshare;
    virtherc_module_config = config;
    virtherc_lecshare->Register("LECMODULE=insane_virtherc", &virtherc_lecmodule_interface);
    virtherc_lecshare->Register("VIRTHERC=insane", &virtherc_interface);
    virtherc_width = 80;
    virtherc_height = 25;
    return 0;
}

/* Takes back both registrations of virtherc_register. */
void __cdecl virtherc_unregister(void)
{
    virtherc_lecshare->Unregister("VIRTHERC=insane");
    virtherc_lecshare->Unregister("LECMODULE=insane_virtherc");
}

/* Subscribes the memory and bitmap services and allocates the text screen: a bitmap with one byte a
   character, two columns wider than the text, filled with spaces, a 0 in each row's column after
   the text. The cursor starts at 0,0. Returns 0, -1 without one of the services, or the
   allocation's error. */
int __cdecl virtherc_startup(void)
{
    int err;
    int y;

    virtherc_memory = virtherc_lecshare->Subscribe("MEMORY.workspace", virtherc_module_config);
    virtherc_bitmap = virtherc_lecshare->Subscribe("BITMAP.storage", virtherc_module_config);
    if (virtherc_memory == NULL) {
        virtherc_lecshare->Printf("VirtHerc Module: Cannot allocate memory services.");
        return -1;
    }
    if (virtherc_bitmap == NULL) {
        virtherc_lecshare->Printf("VirtHerc Module: Cannot allocate bitmap services.");
        return -1;
    }
    err = virtherc_bitmap->alloc(&virtherc_screen, virtherc_width + 2, virtherc_height, BITMAP_TYPE_INDEXED);
    if (err == 0) {
        bitmap_clear(virtherc_screen, ' ');
        for (y = 0; y < virtherc_height; y++) {
            virtherc_screen->data[y * virtherc_screen->pitch + virtherc_screen->width - 2] = '\0';
        }
        virtherc_cursor_x = 0;
        virtherc_cursor_y = 0;
    }
    return err;
}

/* Frees the text screen, if there is one, and unsubscribes the memory and bitmap services that
   virtherc_startup took. */
void __cdecl virtherc_shutdown(void)
{
    if (virtherc_screen != NULL) {
        virtherc_bitmap->free(&virtherc_screen);
    }
    virtherc_lecshare->Unsubscribe(virtherc_memory);
    virtherc_lecshare->Unsubscribe(virtherc_bitmap);
}

/* VIRTHERC slot 0: moves the text cursor to x,y, at most to the last text column and to the third
   row from the bottom. A negative coordinate goes to that limit too. */
void __cdecl virtherc_set_cursor(int x, int y)
{
    /* note: the bitmap's sizes are unsigned, so a negative coordinate is above the limit and the
       test for one below 0 never holds. The limit for y is that for x, though only the columns have
       two that are no text: this slot cannot reach the last two rows, printing does. */
    virtherc_cursor_x = (uint)x > virtherc_screen->width - 3 ? virtherc_screen->width - 3 : x < 0 ? 0 : x;
    virtherc_cursor_y = (uint)y > virtherc_screen->height - 3 ? virtherc_screen->height - 3 : y < 0 ? 0 : y;
}

/* VIRTHERC slot 1: the text cursor's column and row; either pointer may be NULL. */
void __cdecl virtherc_get_cursor(int *x, int *y)
{
    if (x != NULL) {
        *x = virtherc_cursor_x;
    }
    if (y != NULL) {
        *y = virtherc_cursor_y;
    }
}

/* VIRTHERC slot 2: puts one character at the cursor and moves the cursor on, wrapping at the right
   edge. A newline is stored like any other character. */
void __cdecl virtherc_putc(char c)
{
    virtherc_screen->data[virtherc_screen->pitch * virtherc_cursor_y + virtherc_cursor_x] = c;
    virtherc_advance_cursor(0, 1);
}

/* VIRTHERC slot 3: prints formatted text at the cursor, wrapping at the right edge; a newline goes
   to the start of the next row. The text is formatted into a buffer of 1,000 bytes, unchecked. */
void __cdecl virtherc_printf(char *format, ...)
{
    va_list args;
    int len;
    int i;

    va_start(args, format);
    vsprintf(virtherc_text_buffer, format, args);
    va_end(args);
    len = strlen(virtherc_text_buffer);
    for (i = 0; i < len; i++) {
        if (virtherc_text_buffer[i] == '\n') {
            virtherc_advance_cursor(1, 1);
        } else {
            virtherc_screen->data[virtherc_screen->pitch * virtherc_cursor_y + virtherc_cursor_x] =
                virtherc_text_buffer[i];
            virtherc_advance_cursor(0, 1);
        }
    }
}

/* VIRTHERC slot 4: like virtherc_printf, but ends at the character it puts in the last text column:
   the rest of the text is dropped, any later line of it too, and the cursor stays there. */
void __cdecl virtherc_printf_nowrap(char *format, ...)
{
    va_list args;
    int len;
    int i;

    va_start(args, format);
    vsprintf(virtherc_text_buffer, format, args);
    va_end(args);
    len = strlen(virtherc_text_buffer);
    for (i = 0; i < len; i++) {
        if (virtherc_text_buffer[i] == '\n') {
            virtherc_advance_cursor(1, 0);
        } else {
            virtherc_screen->data[virtherc_screen->pitch * virtherc_cursor_y + virtherc_cursor_x] =
                virtherc_text_buffer[i];
            if ((uint)virtherc_cursor_x >= virtherc_screen->width - 3) {
                break;
            }
            virtherc_advance_cursor(0, 0);
        }
    }
}

/* VIRTHERC slot 5: fills a rectangle of the text screen with one character. The cursor stays. */
void __cdecl virtherc_fill_rect(int x, int y, int width, int height, char fill_char)
{
    bitmap_fill_rect(virtherc_screen, NULL, x, y, width, height, fill_char);
}

/* VIRTHERC slot 6: the number of rows of the text screen. */
int __cdecl virtherc_get_height(void)
{
    return virtherc_screen->height;
}

/* VIRTHERC slot 7: the number of text columns, without the two extra ones of the bitmap. */
int __cdecl virtherc_get_width(void)
{
    return virtherc_screen->width - 2;
}

/* VIRTHERC slot 8: the characters of row y of the text screen; y is not checked. */
char * __cdecl virtherc_get_row(int y)
{
    return (char *)(virtherc_screen->data + y * virtherc_screen->pitch);
}

/* Moves the text cursor one column on, or to the start of the next row for a newline, and at the
   right edge when wrap is set; without wrap it stays in the last column there. Below the last row
   the screen scrolls up by one and its last row is filled with spaces. */
void __cdecl virtherc_advance_cursor(int newline, int wrap)
{
    if (!newline) {
        virtherc_cursor_x++;
        if ((uint)virtherc_cursor_x < virtherc_screen->width - 2) {
            return;
        }
        if (!wrap) {
            virtherc_cursor_x--;
            return;
        }
    }
    virtherc_cursor_x = 0;
    virtherc_cursor_y++;
    if ((uint)virtherc_cursor_y < virtherc_screen->height) {
        return;
    }
    virtherc_cursor_y--;
    bitmap_blit(virtherc_screen, NULL, 0, -1, virtherc_screen, NULL);
    memory_fill(virtherc_screen->data + virtherc_screen->pitch * (virtherc_screen->height - 1), ' ',
                virtherc_screen->width - 2);
}
