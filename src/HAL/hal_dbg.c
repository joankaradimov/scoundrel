#include "rs3d_decls.h"

/* hal_dbg: the HAL's debug text. hal_PrintDebugText puts a line's characters into a queue at a text cursor,
   and hal_EndFrame has them drawn over the frame, in a font of 8 by 7 pixels loaded from "dbg_data", and the
   queue emptied. The game's debug messages come out this way, and so does the text of main_frontend_Choose. */

/* the debug font: 21 glyphs of 8x7 pixels in a row */
#ifndef HAL_DBG_GLYPHS_PER_ROW
#define HAL_DBG_GLYPHS_PER_ROW 21
#endif
#ifndef HAL_DBG_GLYPH_WIDTH
#define HAL_DBG_GLYPH_WIDTH 8
#endif
#ifndef HAL_DBG_GLYPH_HEIGHT
#define HAL_DBG_GLYPH_HEIGHT 7
#endif

/* where the text starts, from the left and from the top */
#ifndef HAL_DBG_MARGIN
#define HAL_DBG_MARGIN 16
#endif

/* Makes room for size bytes at the display list's cursor: where the chunk has none left, ends it
   with the op 0xff and goes on in a new one. */
#ifndef HAL_DL_RESERVE
#define HAL_DL_RESERVE(dl, size)                                                                   \
    do {                                                                                           \
        if ((dl) + (size) > hal_dl_limit) {                                                        \
            *(dl) = 0xff;                                                                          \
            (dl) = hal_dl_NewChunk()->data;                                                        \
            hal_dl_limit = (dl) + 0xfff;                                                           \
        }                                                                                          \
    } while (0)
#endif
#ifndef HAL_FORMAT_COLORKEY
#define HAL_FORMAT_COLORKEY 0x4000 /* texels of the color key are transparent */
#endif

/* Appends the queued debug-text characters to the display list, one textured rectangle each in the
   debug font's material (none for a character the font lacks), empties the queue and resets the text
   cursor; returns the advanced list cursor. */
uchar *__fastcall hal_AppendDebugText(uchar *dl)
{
    short i;
    char c;
    char *found;
    int glyph;
    float u;
    float v;
    hal_dl_flattexrect *rect;

    if (hal_dbg_charcount != 0) {
        hal_fixed_z = -1.0f;
        dl = hal_dl_SetRenderState(dl, 0x98000, NULL);

        /* no iterated color */
        HAL_DL_RESERVE(dl, 4);
        dl[0] = 0x08;
        dl[1] = 0;
        dl += 4;

        dl = hal_dl_SetTexture(dl, hal_dbg_fontmat, 0);
        dl = hal_dl_SetSolidMode(dl, 0x98000, hal_dbg_fontmat, 0);

        /* no culling */
        HAL_DL_RESERVE(dl, 4);
        dl[0] = 0x0d;
        dl[1] = 0;
        dl += 4;

        /* the depth mode, both of its arguments off */
        HAL_DL_RESERVE(dl, 4);
        dl[0] = 0x09;
        dl[1] = 0;
        dl[2] = 0;
        dl += 4;

        for (i = 0; i < hal_dbg_charcount; i++) {
            c = hal_dbg_chars[i].ch;
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            found = strchr(hal_dbg_fontchars, c);
            if (found != NULL) {
                glyph = (char)(found - hal_dbg_fontchars);
                u = (float)(glyph % HAL_DBG_GLYPHS_PER_ROW * HAL_DBG_GLYPH_WIDTH)
                  / (float)(hal_dbg_fontwidth - 1);
                v = (float)(glyph / HAL_DBG_GLYPHS_PER_ROW * HAL_DBG_GLYPH_HEIGHT)
                  / (float)(hal_dbg_fontheight - 1);

                HAL_DL_RESERVE(dl, sizeof(hal_dl_flattexrect));
                rect = (hal_dl_flattexrect *)dl;
                rect->op = 0x40;
                rect->x1 = (float)hal_dbg_chars[i].x;
                rect->y1 = (float)hal_dbg_chars[i].y;
                rect->x2 = (float)(hal_dbg_chars[i].x + HAL_DBG_GLYPH_WIDTH);
                rect->y2 = (float)(hal_dbg_chars[i].y + HAL_DBG_GLYPH_HEIGHT);
                rect->u0 = u;
                rect->v0 = v;
                /* note: the near edge divides by the size less one, the far edge by the size */
                rect->u1 = (float)HAL_DBG_GLYPH_WIDTH / (float)hal_dbg_fontwidth + u;
                rect->v1 = (float)HAL_DBG_GLYPH_HEIGHT / (float)hal_dbg_fontheight + v;
                rect->color.r = 0xff;
                rect->color.g = 0xff;
                rect->color.b = 0xff;
                rect->color.a = 0xff;
                dl += sizeof(hal_dl_flattexrect);
            }
        }
        hal_dbg_charcount = 0;
    }

    hal_dbg_cursorx = HAL_DBG_MARGIN;
    hal_dbg_cursory = HAL_DBG_MARGIN;
    return dl;
}

/* Queues one debug-font character at a screen position; drops it when the queue is full or the font
   is not loaded. */
void __fastcall hal_QueueDebugChar(short x, short y, char ch)
{
    if (hal_dbg_charcount < 2048 && hal_dbg_fontready) {
        hal_dbg_chars[hal_dbg_charcount].x = x;
        hal_dbg_chars[hal_dbg_charcount].y = y;
        hal_dbg_chars[hal_dbg_charcount].ch = ch;
        hal_dbg_charcount++;
    }
}

/* Queues a line of text at the debug text cursor (tab: the next 64-pixel column, newline: the next
   8-pixel row) and moves the cursor to the start of the next line. */
void __fastcall hal_PrintDebugText(char *text)
{
    for (; *text != '\0'; text++) {
        switch (*text) {
        case '\t':
            hal_dbg_cursorx = (hal_dbg_cursorx / 64 + 1) * 64;
            break;
        case '\n':
            hal_dbg_cursory += 8;
            hal_dbg_cursorx = HAL_DBG_MARGIN;
            break;
        default:
            hal_QueueDebugChar(hal_dbg_cursorx, hal_dbg_cursory, *text);
            /* fall through */
        case ' ':
            hal_dbg_cursorx += HAL_DBG_GLYPH_WIDTH;
            break;
        }
    }
    hal_dbg_cursory += 8;
    hal_dbg_cursorx = HAL_DBG_MARGIN;
}

/* Loads the resource 'dbg_font' from the resource file 'dbg_data', creates the material
   'dbg_fontmat' from it, records the font texture's size, resets the text cursor and marks the
   debug font ready. */
void __fastcall hal_LoadDebugFont(int thread_id)
{
    int file;
    uint size;
    hal_dbg_font *font;
    int handle;
    hal_material_desc desc;
    hal_tex_info tex;

    hal_dbg_fontready = 0;
    hal_dbg_charcount = 0;

    file = gsys_RegisterResource("dbg_data");
    if (file != -1) {
        size = gsys_GetResourceLength(file, "dbg_font");
        font = gsys_malloc(size, 8);
        handle = gsys_LoadResource(thread_id, NULL, file, "dbg_font", 0);
        gsys_GetData(thread_id, NULL, handle, 0, size, font);
        gsys_UnloadResource(thread_id, handle);

        /* the pixels follow the header */
        tex.data[0] = font + 1;
        tex.data[8] = font->palette;
        tex.name = "dbg_fonttex";
        hal_dbg_fontwidth = font->width;
        tex.width = hal_dbg_fontwidth;
        hal_dbg_fontheight = font->height;
        tex.height = hal_dbg_fontheight;
        tex.level = 1;
        tex.format = font->format | HAL_FORMAT_COLORKEY;
        /* note: tex.data[1] to [7], the key's fourth byte, tex.alpha_shift and all of desc but its
           name stay unset */
        tex.colorkey.r = 0;
        tex.colorkey.g = 0;
        tex.colorkey.b = 0;
        strcpy(desc.name, "dbg_fontmat");
        hal_dbg_fontmat = hal_CreateMaterial(&desc, &tex, true);

        gsys_free(font);
        gsys_UnregisterResource(file);
        hal_dbg_fontready = 1;
        hal_dbg_cursorx = HAL_DBG_MARGIN;
        hal_dbg_cursory = HAL_DBG_MARGIN;
    }
}
