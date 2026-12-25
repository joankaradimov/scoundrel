#include "rs3d_decls.h"

/* text.c: INSANE's text drawing, a LecShare module that measures strings and draws them into bitmaps. A font
   is a page of character cells (an ANIMRES resource), and fonts are opened as a numbered chain; without a
   font a small built-in one of 4 by 5 pixels is used. A ^ in a string starts a code: ^f and a number changes
   the font, ^c and ^r the color. The module can also draw double-byte characters (Shift-JIS, Big5 and a
   third encoding) from a glyph set, but nothing in the program configures one with text_config. The window
   system, its widgets and the objects of the front end draw their text with it. */

/* text_config's options */
#ifndef TEXT_CONFIG_END
#define TEXT_CONFIG_END 0
#endif
#ifndef TEXT_CONFIG_DBCS_FONT
#define TEXT_CONFIG_DBCS_FONT 1
#endif

/* the drawing flags */
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif
#ifndef TEXT_WORD_WRAP
#define TEXT_WORD_WRAP 0x4
#endif
#ifndef TEXT_FILL_BACKGROUND
#define TEXT_FILL_BACKGROUND 0x10
#endif
#ifndef TEXT_ALIGN_MIDDLE
#define TEXT_ALIGN_MIDDLE 0x40
#endif
#ifndef TEXT_PLAIN_CARETS
#define TEXT_PLAIN_CARETS 0x80
#endif
#ifndef TEXT_KEEP_Y
#define TEXT_KEEP_Y 0x100
#endif

/* the font argument that stands for text_default_font */
#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif

/* a character that takes no room and lets a line wrap, as a space does; '\xfe' as a char */
#ifndef TEXT_BREAK_CHAR
#define TEXT_BREAK_CHAR 0xfe
#endif

/* the built-in font, which a NULL font stands for */
#ifndef TEXT_BUILTIN_WIDTH
#define TEXT_BUILTIN_WIDTH 4
#endif
#ifndef TEXT_BUILTIN_HEIGHT
#define TEXT_BUILTIN_HEIGHT 5
#endif
#ifndef TEXT_BUILTIN_LINE_HEIGHT
#define TEXT_BUILTIN_LINE_HEIGHT 6
#endif

/* the length text_get_width and text_get_height pass for a whole string */
#ifndef TEXT_WHOLE_STRING
#define TEXT_WHOLE_STRING 100000
#endif

/* the lines a wrapped string can have */
#ifndef TEXT_MAX_LINES
#define TEXT_MAX_LINES 1500
#endif

/* the ANIMRES draw flag that draws a cell in the color passed */
#ifndef ANIMRES_DRAW_COLOR
#define ANIMRES_DRAW_COLOR 2
#endif

/* text_draw's flags that these functions test */
#ifndef TEXT_DBCS_SHADOW
#define TEXT_DBCS_SHADOW 0x20
#endif

/* LECMODULE slot 0: registers the module and its TEXT service with LecShare, and starts with no
   double-byte glyph set. Always returns 0. */
int __cdecl text_register(LecShare_ServiceTable *lecshare, char *config)
{
    text_lecshare = lecshare;
    text_module_config = config;
    lecshare->Register("LECMODULE=insane_text", &text_lecmodule_interface);
    text_lecshare->Register("TEXT=insane", &text_interface);
    text_dbcs_glyphs = NULL;
    text_dbcs_font[0] = '\0';
    text_dbcs_encoding = -1;
    return 0;
}

/* Sets module options from a list that ends with 0. Option 1 is followed by a double-byte encoding
   and the resource name of its glyph set, which text_startup loads. Returns -1 at an unknown
   option, else 0. */
int __cdecl text_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    while (option != TEXT_CONFIG_END) {
        switch (option) {
        case TEXT_CONFIG_DBCS_FONT:
            text_dbcs_encoding = va_arg(args, int);
            strcpy(text_dbcs_font, va_arg(args, char *));
            break;
        default:
            return -1;
        }
        option = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* LECMODULE slot 1: takes the TEXT service and the module off LecShare's list. */
void __cdecl text_unregister(void)
{
    text_lecshare->Unregister("TEXT=insane");
    text_lecshare->Unregister("LECMODULE=insane_text");
}

/* LECMODULE slot 2: subscribes to the ANIMRES, MEMORY and RESOURCE services and loads the
   double-byte glyph set, if one is configured. Returns 0, -1 when a service is missing, or the
   glyph set's load error. */
int __cdecl text_startup(void)
{
    animres_renderer = text_lecshare->Subscribe("ANIMRES.renderer", text_module_config);
    text_memory = text_lecshare->Subscribe("MEMORY.workspace", text_module_config);
    text_resource = text_lecshare->Subscribe("RESOURCE.foreignfont", text_module_config);
    if (animres_renderer == NULL) {
        text_lecshare->Printf("Text Module: Cannot allocate animres services.");
        return -1;
    }
    if (text_memory == NULL) {
        text_lecshare->Printf("Text Module: Cannot allocate memory services.");
        return -1;
    }
    if (text_resource == NULL) {
        text_lecshare->Printf("Text Module: Cannot allocate resource services.");
        return -1;
    }
    return text_load_dbcs_glyphs(text_dbcs_font, text_dbcs_encoding, &text_dbcs_glyphs,
                                 &text_dbcs_advance, &text_dbcs_line_height, text_resource);
}

/* LECMODULE slot 3: unsubscribes from the three services text_startup took and frees the
   double-byte glyph set. */
void __cdecl text_shutdown(void)
{
    text_lecshare->Unsubscribe(animres_renderer);
    text_lecshare->Unsubscribe(text_memory);
    text_lecshare->Unsubscribe(text_resource);
    if (text_dbcs_glyphs != NULL) {
        text_free_dbcs_glyphs(&text_dbcs_glyphs);
    }
}

/* TEXT slot 0: opens count fonts, whose names are the arguments from name on, and chains them into
   *font, the first at its head with index 0. For a NULL font it replaces the default chain,
   text_default_font. Returns 0, or an error, after which the whole chain is closed. */
int __cdecl text_open(text_font **font, int count, char *name, ...)
{
    text_font **chain;
    text_font *chain_font;
    va_list args;
    int index;
    int err = 0;

    chain = font;
    if (chain == NULL) {
        text_close(NULL);
        chain = &text_default_font;
    }
    err = text_open_font(chain, name, 0);
    if (err == 0) {
        va_start(args, name);
        /* note: the loop goes on after a font that fails, so only the last font's error counts */
        for (index = 1; index < count; index++) {
            err = text_open_font(&chain_font, va_arg(args, char *), index);
            if (err == 0) {
                list_insert(chain_font, *chain, 1);
            }
        }
        va_end(args);
        if (err == 0) {
            return 0;
        }
        while ((chain_font = (*chain)->prev) != *chain) {
            list_remove(chain_font);
            text_close_font(&chain_font);
        }
        text_close_font(chain);
    }
    return err;
}

/* TEXT slot 1: closes every font of the chain *font, or of the default chain for a NULL font, and
   clears the chain's pointer. Does nothing when the chain is empty. */
void __cdecl text_close(text_font **font)
{
    text_font **chain;
    text_font *chain_font;

    chain = font;
    if (chain == NULL) {
        chain = &text_default_font;
    }
    /* note: the program makes this same test twice */
    if (*chain == NULL) {
        return;
    }
    while ((chain_font = (*chain)->prev) != *chain) {
        list_remove(chain_font);
        text_close_font(&chain_font);
    }
    text_close_font(chain);
}

/* Allocates a font record into *font, opens its ANIMRES resource and links the record to itself, a
   chain of one. Its height is that of the cell of 'y', or of 'H' or the space in a font with fewer
   cells, or 4. Returns 0, -1 when out of memory, or the resource's open error; *font is NULL after
   either. */
int __cdecl text_open_font(text_font **font, char *font_name, int index)
{
    int err = 0;

    *font = text_memory->alloc(sizeof(text_font), "F:\\btm\\INSANE\\source\\TEXT\\Text.c", 336);
    err = *font != NULL ? 0 : -1;
    if (err == 0) {
        err = animres_renderer->open(&(*font)->res, font_name);
        if (err == 0) {
            (*font)->next = *font;
            (*font)->prev = *font;
            (*font)->count = animres_renderer->get_count((*font)->res);
            if ((*font)->count > 'y') {
                (*font)->height = animres_renderer->get_height((*font)->res, 'y');
            } else if ((*font)->count > 'H') {
                (*font)->height = animres_renderer->get_height((*font)->res, 'H');
            } else if ((*font)->count > ' ') {
                (*font)->height = animres_renderer->get_height((*font)->res, ' ');
            } else {
                (*font)->height = 4;
            }
            (*font)->index = index;
            return 0;
        }
        text_lecshare->Printf("Cannot open font %s.", font_name);
        if (*font != NULL) {
            text_memory->free(*font, "F:\\btm\\INSANE\\source\\TEXT\\Text.c", 362);
        }
        *font = NULL;
    }
    return err;
}

/* Closes one font's ANIMRES resource, frees its record and clears *font; a caller
   with more fonts in the chain has unlinked the record first. Does nothing when *font is NULL. */
void __cdecl text_close_font(text_font **font)
{
    if (*font != NULL) {
        if ((*font)->res != NULL) {
            animres_renderer->close(&(*font)->res);
        }
        if (*font != NULL) {
            text_memory->free(*font, "F:\\btm\\INSANE\\source\\TEXT\\Text.c", 380);
        }
        *font = NULL;
    }
}

/* TEXT slot 2: the width of a string, as text_get_width_n measures it. */
int __cdecl text_get_width(text_font *font, char *str)
{
    return text_get_width_n(font, str, TEXT_WHOLE_STRING);
}

/* TEXT slot 4: the width in pixels of the widest line in the first len characters of str, 0
   for a len of 0, or else -105 for a NULL str. The font is a chain, -1 for the default one or NULL
   for the built-in font. The ^ codes take no room unless text_no_format_codes is set (^l does with
   the built-in font); ^f selects a font of the chain, and text_current_font is left at the last one
   selected. A code that len cuts short takes len below 0, and all the rest of the string counts. */
int __cdecl text_get_width_n(text_font *font, char *str, int len)
{
    text_font *use_font;
    int font_index;
    uchar ch;
    int line_width = 0;
    int width = 0;

    use_font = font;
    if (len == 0) {
        return 0;
    }
    if (str == NULL) {
        return -105;
    }
    if (use_font == TEXT_DEFAULT_FONT) {
        use_font = text_default_font;
    }
    text_current_font = use_font;

    if (use_font == NULL) {
        while ((ch = *str++) != '\0' && len-- != 0) {
            if (ch == '^' && text_no_format_codes != 0) {
                goto add_builtin_char;
            }
            if (ch == '^' && *str == '\0') {
                continue;
            }
            if (ch == '^' && *str == '^') {
                str++;
                len--;
                goto add_builtin_char;
            } else if (ch == '^' && *str == 'f') {
                if (str[1] == '\0' || str[2] == '\0') {
                    len = 0;
                } else {
                    str += 3;
                    len -= 3;
                }
            } else if (ch == '^' && *str == 'c') {
                if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0') {
                    len = 0;
                } else {
                    str += 4;
                    len -= 4;
                }
            } else if (ch == '^' && *str == 'r') {
                if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0' || str[4] == '\0' ||
                    str[5] == '\0' || str[6] == '\0' || str[7] == '\0' || str[8] == '\0') {
                    len = 0;
                } else {
                    str += 9;
                    len -= 9;
                }
            } else if (ch == '\n') {
                /* note: a line no wider than the widest is not reset, and the next adds to it */
                if (line_width > width) {
                    width = line_width;
                    line_width = 0;
                }
            } else if (ch == '\t') {
                line_width += text_tab_width - line_width % text_tab_width;
            } else if (ch != '\r' && ch != TEXT_BREAK_CHAR) {
add_builtin_char:
                line_width += TEXT_BUILTIN_WIDTH;
            }
        }
        if (line_width > width) {
            width = line_width;
        }
        return width;
    }

    while ((ch = *str++) != '\0' && len-- != 0) {
        if (ch == '^' && text_no_format_codes != 0) {
            goto add_char;
        }
        if (ch == '^' && *str == '\0') {
            continue;
        }
        if (ch == '^' && *str == '^') {
            str++;
            len--;
            goto add_char;
        } else if (ch == '^' && *str == 'f') {
            if (str[1] == '\0' || str[2] == '\0') {
                len = 0;
            } else {
                font_index = (str[1] - '0') * 10 + str[2] - '0';
                str += 3;
                len -= 3;
                while (text_current_font->index != 0) {
                    text_current_font = text_current_font->next;
                }
                if (font_index != 0) {
                    text_current_font = text_current_font->prev;
                    while (text_current_font->index != font_index && text_current_font->index != 0) {
                        text_current_font = text_current_font->prev;
                    }
                }
            }
        } else if (ch == '^' && *str == 'c') {
            if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0') {
                len = 0;
            } else {
                str += 4;
                len -= 4;
            }
        } else if (ch == '^' && *str == 'r') {
            if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0' || str[4] == '\0' ||
                str[5] == '\0' || str[6] == '\0' || str[7] == '\0' || str[8] == '\0') {
                len = 0;
            } else {
                str += 9;
                len -= 9;
            }
        } else if (ch == '^' && *str == 'l') {
            str++;
            len--;
        } else if (ch == '\n') {
            /* note: as above, a line no wider than the widest is not reset */
            if (line_width > width) {
                width = line_width;
                line_width = 0;
            }
        } else if (ch == '\t') {
            line_width += text_tab_width - line_width % text_tab_width;
        } else if (ch == '\r' || ch == TEXT_BREAK_CHAR) {
            continue;
        } else if (text_dbcs_glyphs != NULL && *str != '\0' &&
                   text_is_dbcs_lead(ch, text_dbcs_encoding) &&
                   /* after ^l, a lead byte is a character of its own; note: at the string's first
                      characters this reads what lies before it */
                   (str[-2] != 'l' || str[-3] != '^')) {
            line_width += text_dbcs_advance;
            str++;
            len--;
        } else {
add_char:
            if (ch < text_current_font->count) {
                line_width += animres_renderer->get_width(text_current_font->res, ch);
            }
        }
    }
    if (line_width > width) {
        width = line_width;
    }
    return width;
}

/* TEXT slot 3: the height of a string, as text_get_height_n measures it. */
int __cdecl text_get_height(text_font *font, char *str)
{
    return text_get_height_n(font, str, TEXT_WHOLE_STRING);
}

/* TEXT slot 5: the height in pixels of the lines in the first len characters of str, 0 for a len
   of 0, or else -105 for a NULL str. A line is as high as the highest font it uses, plus one. Newlines after the last
   character that has a height do not count, except with the built-in font. The font, the ^ codes
   and text_current_font are as for text_get_width_n. */
int __cdecl text_get_height_n(text_font *font, char *str, int len)
{
    text_font *use_font;
    int font_index;
    uchar ch;
    int line_height = 0;
    int height = 0;
    int lines_height = 0;

    use_font = font;
    if (len == 0) {
        return 0;
    }
    if (str == NULL) {
        return -105;
    }
    if (use_font == TEXT_DEFAULT_FONT) {
        use_font = text_default_font;
    }
    text_current_font = use_font;

    if (use_font == NULL) {
        while ((ch = *str++) != '\0' && len-- != 0) {
            if (ch == '\n') {
                height += TEXT_BUILTIN_LINE_HEIGHT;
            }
        }
        height += TEXT_BUILTIN_LINE_HEIGHT;
        return height;
    }

    line_height = 0;
    while ((ch = *str++) != '\0' && len-- != 0) {
        if (ch == '^' && text_no_format_codes != 0) {
            goto set_height;
        }
        if (ch == '^' && *str == '\0') {
            continue;
        }
        if (ch == '^' && *str == '^') {
            str++;
            len--;
            /* note: takes the current font's height even where the line is higher already */
            goto set_height;
        } else if (ch == '^' && *str == 'f') {
            if (str[1] == '\0' || str[2] == '\0') {
                len = 0;
            } else {
                font_index = (str[1] - '0') * 10 + str[2] - '0';
                str += 3;
                len -= 3;
                while (text_current_font->index != 0) {
                    text_current_font = text_current_font->next;
                }
                if (font_index != 0) {
                    text_current_font = text_current_font->prev;
                    while (text_current_font->index != font_index && text_current_font->index != 0) {
                        text_current_font = text_current_font->prev;
                    }
                }
            }
        } else if (ch == '^' && *str == 'c') {
            if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0') {
                len = 0;
            } else {
                str += 4;
                len -= 4;
            }
        } else if (ch == '^' && *str == 'r') {
            if (str[1] == '\0' || str[2] == '\0' || str[3] == '\0' || str[4] == '\0' ||
                str[5] == '\0' || str[6] == '\0' || str[7] == '\0' || str[8] == '\0') {
                len = 0;
            } else {
                str += 9;
                len -= 9;
            }
        } else if (ch == '^' && *str == 'l') {
            str++;
            len--;
        } else if (ch == '\n') {
            if (line_height != 0) {
                lines_height += line_height + 1;
                height = lines_height;
                line_height = 0;
            } else {
                lines_height += text_current_font->height + 1;
            }
        } else if (ch == '\r' || ch == TEXT_BREAK_CHAR) {
            continue;
        } else if (text_dbcs_glyphs != NULL && *str != '\0' &&
                   text_is_dbcs_lead(ch, text_dbcs_encoding) &&
                   /* as in text_get_width_n */
                   (str[-2] != 'l' || str[-3] != '^')) {
            if (line_height < text_dbcs_line_height) {
                line_height = text_dbcs_line_height;
            }
            str++;
            len--;
        } else if (line_height < text_current_font->height) {
set_height:
            line_height = text_current_font->height;
        }
    }
    if (line_height != 0) {
        height = lines_height + line_height + 1;
    }
    return height;
}

/* TEXT slot 6: draws a string into a bitmap at x, y and returns the y after its lines; a NULL str
   draws nothing and returns y. The font is as for text_get_width_n. clip and bounds are the whole
   bitmap when NULL: clip cuts what is drawn, bounds is where a wrapped text goes. A line that starts
   below bounds is not drawn, except where the text is neither wrapped, centered nor at the right:
   there it is drawn, but y stays. Flags: TEXT_ALIGN_CENTER and TEXT_ALIGN_RIGHT put each line's
   middle or right end at x, TEXT_ALIGN_MIDDLE the text's middle at y; TEXT_WORD_WRAP breaks lines at
   the width of bounds and moves the text into bounds, TEXT_KEEP_Y with it only sideways;
   TEXT_PLAIN_CARETS draws ^ as a character. text_draw_line gets the flags too, for
   TEXT_FILL_BACKGROUND and for the shadow of double-byte characters, 0x20. */
int __cdecl text_draw(void *font, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, int default_color,
                      int back_color, uint flags, bitmap_clip_rect *bounds, char *str)
{
    int line_height[TEXT_MAX_LINES + 1];
    int line_len[TEXT_MAX_LINES + 1];
    int line_start[TEXT_MAX_LINES + 1];
    int line_width[TEXT_MAX_LINES + 1];
    bitmap_clip_rect full_bounds;
    bitmap_clip_rect full_clip;
    text_font *cur_font;
    int color;
    int len;
    int start;
    int i;
    int word_end;
    int gap_width;
    int word_width;
    int cur_width;
    int wrap_width;
    int max_width;
    int total_height;
    int num_lines;
    int width;

    cur_font = font;
    color = default_color;
    if (str == NULL) {
        return y;
    }
    text_no_format_codes = flags & TEXT_PLAIN_CARETS;
    if (cur_font == TEXT_DEFAULT_FONT) {
        cur_font = text_default_font;
    }
    len = strlen(str);
    if (clip == NULL) {
        full_clip.x = full_clip.y = 0;
        full_clip.width = bitmap->width;
        full_clip.height = bitmap->height;
        clip = &full_clip;
    }
    if (bounds == NULL) {
        full_bounds.x = full_bounds.y = 0;
        full_bounds.width = bitmap->width;
        full_bounds.height = bitmap->height;
        bounds = &full_bounds;
    }
    text_current_font = cur_font;

    if (flags & TEXT_WORD_WRAP) {
        wrap_width = bounds->width;
        cur_width = 0;
        word_width = 0;
        total_height = 0;
        num_lines = 0;
        line_start[0] = 0;

        /* split the string into lines, a word at a time; i is where the word before ended */
        i = -1;
        while (i < len) {
            for (start = i + 1; str[start] == ' ' || str[start] == '\xfe'; start++) {
            }
            if (i >= 0) {
                gap_width = text_get_width_n(text_current_font, str + i, start - i);
            } else {
                gap_width = 0;
            }
            for (word_end = start;
                 str[word_end] != ' ' && str[word_end] != '\xfe' &&
                 str[word_end] != '\0' && str[word_end] != '\n' && word_end < len;
                 word_end++) {
            }
            if (word_end > start) {
                word_width = text_get_width_n(text_current_font, str + start, word_end - start);
            } else {
                word_width = 0;
            }
            if (cur_width + gap_width + word_width > wrap_width && cur_width != 0) {
                if (num_lines < TEXT_MAX_LINES) {
                    line_width[num_lines] = cur_width;
                    line_len[num_lines] = i - line_start[num_lines];
                    num_lines++;
                }
                cur_width = word_width;
                line_start[num_lines] = start;
            } else {
                cur_width += gap_width + word_width;
            }
            i = word_end;
            if (str[i] != ' ' && str[i] != '\xfe') {
                if (num_lines < TEXT_MAX_LINES) {
                    line_width[num_lines] = cur_width;
                    line_len[num_lines] = i - line_start[num_lines];
                    num_lines++;
                    line_start[num_lines] = i + 1;
                }
                cur_width = 0;
            }
        }
        if (cur_width != 0 && num_lines < TEXT_MAX_LINES) {
            line_width[num_lines] = cur_width;
            line_len[num_lines] = i - line_start[num_lines];
            num_lines++;
        }

        /* measure the lines; an empty one is as high as a space, but for the last */
        text_current_font = cur_font;
        total_height = 0;
        max_width = 0;
        for (i = 0; i < num_lines; i++) {
            if (line_width[i] > max_width) {
                max_width = line_width[i];
            }
            line_height[i] = text_get_height_n(text_current_font, str + line_start[i], line_len[i]);
            if (line_height[i] == 0 && i < num_lines - 1) {
                line_height[i] = text_get_height_n(text_current_font, " ", 1);
            }
            total_height += line_height[i];
        }
        total_height += line_height[num_lines - 1] / 2;

        if (flags & TEXT_ALIGN_MIDDLE) {
            y -= total_height / 2;
        }
        /* move the text into bounds */
        if ((flags & (TEXT_WORD_WRAP | TEXT_KEEP_Y)) != (TEXT_WORD_WRAP | TEXT_KEEP_Y)) {
            if (y + total_height > bounds->y + bounds->height) {
                y = bounds->y + bounds->height - total_height;
            }
            if (y < bounds->y) {
                y = bounds->y;
            }
        }

        text_current_font = cur_font;
        if (flags & TEXT_ALIGN_CENTER) {
            if (x + max_width / 2 > bounds->x + bounds->width) {
                x = bounds->x + bounds->width - max_width / 2;
            }
            if (x - max_width / 2 < bounds->x) {
                x = bounds->x + max_width / 2;
            }
            for (i = 0; i < num_lines; i++) {
                if (y <= bounds->y + bounds->height) {
                    text_draw_line(text_current_font, bitmap, clip, x - line_width[i] / 2, y, flags,
                                   default_color, back_color, &color, str + line_start[i],
                                   line_len[i]);
                }
                y += line_height[i];
            }
        } else if (flags & TEXT_ALIGN_RIGHT) {
            if (x > bounds->x + bounds->width) {
                x = bounds->x + bounds->width;
            }
            if (x - max_width < bounds->x) {
                x = bounds->x + max_width;
            }
            for (i = 0; i < num_lines; i++) {
                if (y <= bounds->y + bounds->height) {
                    text_draw_line(text_current_font, bitmap, clip, x - line_width[i], y, flags,
                                   default_color, back_color, &color, str + line_start[i],
                                   line_len[i]);
                }
                y += line_height[i];
            }
        } else {
            if (x + max_width > bounds->x + bounds->width) {
                x = bounds->x + bounds->width - max_width;
            }
            if (x < bounds->x) {
                x = bounds->x;
            }
            for (i = 0; i < num_lines; i++) {
                if (y <= bounds->y + bounds->height) {
                    text_draw_line(text_current_font, bitmap, clip, x, y, flags, default_color,
                                   back_color, &color, str + line_start[i], line_len[i]);
                }
                y += line_height[i];
            }
        }
    } else {
        /* a line per newline; an empty one takes no height here */
        if (flags & TEXT_ALIGN_MIDDLE) {
            y -= text_get_height_n(cur_font, str, len) / 2;
        }
        start = 0;
        if (flags & TEXT_ALIGN_CENTER) {
            for (i = 0; i <= len; i++) {
                if (str[i] == '\n' || str[i] == '\0') {
                    width = text_get_width_n(cur_font, str + start, i - start);
                    if (y <= bounds->y + bounds->height) {
                        text_draw_line(cur_font, bitmap, clip, x - width / 2, y, flags,
                                       default_color, back_color, &color, str + start, i - start);
                    }
                    y += text_get_height_n(cur_font, str + start, i - start);
                    cur_font = text_current_font;
                    start = i + 1;
                }
            }
        } else if (flags & TEXT_ALIGN_RIGHT) {
            for (i = 0; i <= len; i++) {
                if (str[i] == '\n' || str[i] == '\0') {
                    width = text_get_width_n(cur_font, str + start, i - start);
                    if (y <= bounds->y + bounds->height) {
                        text_draw_line(cur_font, bitmap, clip, x - width, y, flags, default_color,
                                       back_color, &color, str + start, i - start);
                    }
                    y += text_get_height_n(cur_font, str + start, i - start);
                    cur_font = text_current_font;
                    start = i + 1;
                }
            }
        } else {
            for (i = 0; i <= len; i++) {
                if (str[i] == '\n' || str[i] == '\0') {
                    /* note: here every line is drawn, and y stops once it is below bounds; the two
                       loops above do it the other way round */
                    text_draw_line(cur_font, bitmap, clip, x, y, flags, default_color, back_color,
                                   &color, str + start, i - start);
                    if (y <= bounds->y + bounds->height) {
                        y += text_get_height_n(cur_font, str + start, i - start);
                    }
                    cur_font = text_current_font;
                    start = i + 1;
                }
            }
        }
    }
    text_no_format_codes = 0;
    return y;
}

/* TEXT slot 8: draws the character c into a bitmap with its top at y; x is its left end, its middle
   with TEXT_ALIGN_CENTER, its right end with TEXT_ALIGN_RIGHT. font and clip are as for text_draw.
   TEXT_FILL_BACKGROUND fills its cell with back_color first. The built-in font draws a character
   only when all of it is inside clip; another font draws nothing for one it has no cell for. */
void __cdecl text_draw_char(void *font, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                            int default_color, int back_color, uint flags, char c)
{
    text_font *cur_font;
    bitmap_clip_rect full_clip;
    int width;

    cur_font = font;
    if (cur_font == TEXT_DEFAULT_FONT) {
        cur_font = text_default_font;
    }
    text_no_format_codes = flags & TEXT_PLAIN_CARETS;
    if (clip == NULL) {
        full_clip.x = full_clip.y = 0;
        full_clip.width = bitmap->width;
        full_clip.height = bitmap->height;
        clip = &full_clip;
    }
    text_current_font = cur_font;
    if (cur_font == NULL) {
        if (flags & TEXT_ALIGN_CENTER) {
            x -= TEXT_BUILTIN_WIDTH / 2;
        }
        if (flags & TEXT_ALIGN_RIGHT) {
            x -= TEXT_BUILTIN_WIDTH;
        }
        if (x >= clip->x && x + TEXT_BUILTIN_WIDTH <= clip->x + clip->width && y >= clip->y &&
            y + TEXT_BUILTIN_HEIGHT <= clip->y + clip->height) {
            text_draw_builtin_char(bitmap->data, x, y, default_color, back_color, bitmap->width, c);
        }
    } else if (c < cur_font->count) {
        /* note: c is signed, so one above 0x7f passes this test and get_width reads before the cells */
        width = animres_renderer->get_width(text_current_font->res, c);
        if (flags & TEXT_ALIGN_CENTER) {
            x -= width / 2;
        }
        if (flags & TEXT_ALIGN_RIGHT) {
            x -= width;
        }
        if (flags & TEXT_FILL_BACKGROUND) {
            bitmap_fill_rect(bitmap, clip, x, y, width,
                             text_current_font->height, back_color);
        }
        animres_renderer->draw(text_current_font->res, bitmap, clip, x, y, default_color,
                               back_color, c, ANIMRES_DRAW_COLOR, NULL);
    }
    text_no_format_codes = 0;
}

/* TEXT slot 7: formats a string into text_printf_buffer, whose size nothing checks, and draws it
   with text_draw, whose result it returns; a NULL format draws nothing and returns y. */
int __cdecl text_printf(void *font, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                        int default_color, int back_color, uint flags, bitmap_clip_rect *bounds,
                        char *format, ...)
{
    va_list args;

    if (format == NULL) {
        return y;
    }
    va_start(args, format);
    vsprintf(text_printf_buffer, format, args);
    va_end(args);
    return text_draw(font, bitmap, clip, x, y, default_color, back_color, flags, bounds,
                     text_printf_buffer);
}

/* Draws up to len characters of str, one line, at x,y, and returns the height it took: that of the
   tallest font used plus 1, or 6 with no font (NULL), where text_draw_builtin_line draws it.
   Unless text_no_format_codes is set, these codes are obeyed: ^fNN font number NN, ^cNNN color NNN
   (default_color from 256 on), ^rXXXXXXXX a color as eight hexadecimal digits, ^l the next
   character is no lead byte, ^^ a ^. *fore_color is the color to start with; the codes change it,
   and text_current_font, for the caller's next line. str has to be writable: ^r ends its digits
   with a 0 for a moment. */
int __cdecl text_draw_line(text_font *font, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                           uint flags, int default_color, int back_color, int *fore_color, char *str,
                           int len)
{
    int start_x;
    int height;
    int font_index;
    int color;
    short char_width;
    short char_height;
    uchar ch;
    char saved;

    start_x = x;
    text_current_font = font;
    if (font == NULL) {
        text_draw_builtin_line(bitmap, clip, x, y, fore_color, back_color, str, len);
        return TEXT_BUILTIN_LINE_HEIGHT;
    }
    height = text_current_font->height;
    while ((ch = *str++) != '\0' && len-- > 0) {
        if (ch == '^' && text_no_format_codes) {
            /* drawn like any other character */
        } else if (ch == '^' && *str == '\0') {
            continue;
        } else if (ch == '^' && *str == '^') {
            str++;
            len--;
        } else if (ch == '^' && *str == 'f') {
            len -= 3;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else {
                font_index = (str[1] - '0') * 10 + str[2] - '0';
                str += 3;
                /* the fonts are a ring, in which the one of index 0 is the start */
                while (text_current_font->index != 0) {
                    text_current_font = text_current_font->next;
                }
                if (font_index != 0) {
                    text_current_font = text_current_font->prev;
                    while (text_current_font->index != font_index && text_current_font->index != 0) {
                        text_current_font = text_current_font->prev;
                    }
                }
                if (height < text_current_font->height) {
                    height = text_current_font->height;
                }
            }
            continue;
        } else if (ch == '^' && *str == 'c') {
            len -= 4;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else if (str[3] == '\0') {
                str += 3;
            } else {
                color = (str[1] - '0') * 100 + (str[2] - '0') * 10 + str[3] - '0';
                *fore_color = color < 256 ? color : default_color;
                str += 4;
            }
            continue;
        } else if (ch == '^' && *str == 'r') {
            len -= 9;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else if (str[3] == '\0') {
                str += 3;
            } else if (str[4] == '\0') {
                str += 4;
            } else if (str[5] == '\0') {
                str += 5;
            } else if (str[6] == '\0') {
                str += 6;
            } else if (str[7] == '\0') {
                str += 7;
            } else if (str[8] == '\0') {
                str += 8;
            } else {
                saved = str[9];
                str[9] = '\0';
                sscanf(str + 1, "%lx", fore_color);
                /* the digits' last byte becomes the color's highest */
                *fore_color = ((byte *)fore_color)[0] << 24 | ((byte *)fore_color)[1] << 16 |
                              ((byte *)fore_color)[2] << 8 | ((byte *)fore_color)[3];
                str[9] = saved;
                str += 9;
            }
            continue;
        } else if (ch == '^' && *str == 'l') {
            str++;
            len--;
            continue;
        } else if (ch == '\r' || ch == TEXT_BREAK_CHAR) {
            continue;
        } else if (ch == '\t') {
            x += text_tab_width - (x - start_x) % text_tab_width;
            continue;
        } else if (text_dbcs_glyphs != NULL && *str != '\0' &&
                   text_is_dbcs_lead(ch, text_dbcs_encoding) && !(str[-2] == 'l' && str[-3] == '^')) {
            /* note: the test for a ^l before ch reads up to two characters before the line */
            len--;
            text_draw_dbcs_glyph(text_dbcs_glyphs, text_dbcs_encoding, bitmap, clip, x, y, fore_color,
                                 back_color, flags, ch, *str++);
            x += text_dbcs_advance;
            continue;
        }

        if (ch < text_current_font->count) {
            char_width = (short)animres_renderer->get_width(text_current_font->res, ch);
            char_height = (short)animres_renderer->get_height(text_current_font->res, ch);
            if (y + char_height > 0 && y < (short)bitmap->height) {
                if (flags & TEXT_FILL_BACKGROUND) {
                    bitmap_fill_rect(bitmap, clip, x, y, char_width, text_current_font->height,
                                     back_color);
                }
                animres_renderer->draw(text_current_font->res, bitmap, clip, x, y, *fore_color,
                                       back_color, ch, ANIMRES_DRAW_COLOR, str - 1);
            }
            x += char_width;
        }
    }
    return height + 1;
}

/* text_draw_line without a font: draws up to len characters of str with text_builtin_font in
   *fore_color, clipped to whole characters: nothing where the characters' 6 rows, the last of them
   blank, do not all lie above the bottom edge of the clip rectangle (the bitmap for NULL), no
   characters left of it, and an end at its right edge or at a character above 0x7e. The
   rectangle's top is not tested. Unless text_no_format_codes is set, the ^ codes are skipped,
   without effect. */
void __cdecl text_draw_builtin_line(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                                    int *fore_color, int back_color, char *str, int len)
{
    int start_x;
    bitmap_clip_rect full_clip;
    uchar ch;

    start_x = x;
    if (clip == NULL) {
        full_clip.x = 0;
        full_clip.y = 0;
        full_clip.width = bitmap->width;
        full_clip.height = bitmap->height;
        clip = &full_clip;
    }
    if (y + TEXT_BUILTIN_HEIGHT >= clip->y + clip->height) {
        return;
    }
    /* note: this takes every character for one of 4 pixels, those of a ^ code and tabs too, and does
       not look for the end of str */
    while (x < clip->x) {
        str++;
        len--;
        x += TEXT_BUILTIN_WIDTH;
    }
    while ((ch = *str++) != '\0' && len-- > 0) {
        if (ch == '^' && text_no_format_codes) {
            /* drawn like any other character */
        } else if (ch == '^' && *str == '\0') {
            continue;
        } else if (ch == '^' && *str == '^') {
            str++;
            len--;
        } else if (ch == '^' && *str == 'f') {
            len -= 3;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else {
                str += 3;
            }
            continue;
        } else if (ch == '^' && *str == 'c') {
            len -= 4;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else if (str[3] == '\0') {
                str += 3;
            } else {
                str += 4;
            }
            continue;
        } else if (ch == '^' && *str == 'r') {
            len -= 9;
            if (str[1] == '\0') {
                str += 1;
            } else if (str[2] == '\0') {
                str += 2;
            } else if (str[3] == '\0') {
                str += 3;
            } else if (str[4] == '\0') {
                str += 4;
            } else if (str[5] == '\0') {
                str += 5;
            } else if (str[6] == '\0') {
                str += 6;
            } else if (str[7] == '\0') {
                str += 7;
            } else if (str[8] == '\0') {
                str += 8;
            } else {
                str += 9;
            }
            continue;
        } else if (ch == '\t') {
            x += text_tab_width - (x - start_x) % text_tab_width;
            continue;
        } else if (ch == '\r' || ch == TEXT_BREAK_CHAR) {
            continue;
        }

        /* note: ^l is not known here: its two characters are drawn */
        if (x + TEXT_BUILTIN_WIDTH > clip->x + clip->width || ch > 0x7e) {
            break;
        }
        x += text_draw_builtin_char(bitmap->data, x, y, *fore_color, back_color, bitmap->width, ch);
    }
}

/* Draws character c of text_builtin_font at x,y into a buffer of one byte a pixel, row_width pixels
   a row: fore_color where the glyph's bit is set, back_color where it is clear. Returns the glyph's
   width, 0 for a character without a glyph. Nothing is clipped, and c has to be below 128, the
   number of the font's offsets. */
byte __cdecl text_draw_builtin_char(byte *data, int x, int y, int fore_color, int back_color,
                                    int row_width, char c)
{
    text_bitmap_font *font;
    int offset;
    byte *src;
    byte *dst;
    byte width;
    byte height;
    byte mask;
    byte bits;
    int row_offset;
    uint row;
    uint col;

    font = &text_builtin_font;
    offset = font->offsets[(byte)c];
    if (offset == 0) {
        return 0;
    }
    /* a glyph, its offset counted from the font's start: width, height, two bytes not read here,
       then the bits of all rows without a gap between them, the highest of a byte first */
    src = (byte *)&text_builtin_font + offset;
    width = src[0];
    height = src[1];
    src += 4;
    mask = 0x80;
    bits = *src++;
    row_offset = y * row_width;
    for (row = 0; row < height; row++) {
        dst = data + row_offset + x;
        row_offset += row_width;
        for (col = 0; col < width; col++) {
            if (bits & mask) {
                *dst++ = (byte)fore_color;
            } else {
                *dst++ = (byte)back_color;
            }
            mask >>= 1;
            if (mask == 0) {
                bits = *src++;
                mask = 0x80;
            }
        }
    }
    return width;
}

/* Loads the double-byte glyph set font_name through resource into *glyphs, after freeing one that is
   there, and stores its cell size for the encoding in *width and *height and in text_dbcs_width and
   text_dbcs_height: 16 x 16 for 0, the set's byte 2 plus one by its byte 3 for 1, 17 x 15 for 2;
   another encoding leaves *width and *height as they are. Returns 0 or the load's error; 0 too,
   with nothing done, without a name or for a negative encoding. */
int __cdecl text_load_dbcs_glyphs(char *font_name, int encoding, void **glyphs, int *width,
                                  int *height, resource_services *resource)
{
    int err;

    if (font_name == NULL || *font_name == '\0' || encoding < 0) {
        return 0;
    }
    text_dbcs_resource = resource;
    if (*glyphs != NULL) {
        text_dbcs_resource->free(glyphs);
    }
    err = text_dbcs_resource->load(glyphs, NULL, font_name);
    if (err == 0) {
        if (encoding == 0) {
            *width = 16;
            *height = 16;
        }
        if (encoding == 1) {
            *width = ((byte *)*glyphs)[2] + 1;
            *height = ((byte *)*glyphs)[3];
        }
        if (encoding == 2) {
            *width = 17;
            *height = 15;
        }
        text_dbcs_width = *width;
        text_dbcs_height = *height;
    }
    return err;
}

/* Frees the double-byte glyph set *glyphs, if there is one, through the service that
   text_load_dbcs_glyphs last loaded one with. */
void __cdecl text_free_dbcs_glyphs(void **glyphs)
{
    if (*glyphs != NULL) {
        text_dbcs_resource->free(glyphs);
    }
}

/* Draws the double-byte character lead,trail_byte at x,y into an 8-bit bitmap: *fore_color at each bit
   set in the glyph's rows of 16 bits. Nothing is drawn unless the cell with one more column at
   its right and one more row below fits in the clip rectangle (the bitmap for NULL).
   TEXT_FILL_BACKGROUND first fills that box with back_color; TEXT_DBCS_SHADOW puts a 0 to the right
   of each pixel set, which the next one covers if it is set too. */
void __cdecl text_draw_dbcs_glyph(void *glyphs, int encoding, bitmap *bitmap, bitmap_clip_rect *clip,
                                  int x, int y, int *fore_color, int back_color, uint flags,
                                  char lead, char trail_byte)
{
    byte *glyph_data;
    int offset;
    short *src;
    byte *dst;
    int rows;
    int bits;

    glyph_data = glyphs;
    offset = text_get_dbcs_glyph_offset(encoding, lead, trail_byte);
    if ((clip != NULL && x >= clip->x && x + text_dbcs_width + 1 <= clip->x + clip->width &&
         y >= clip->y && y + text_dbcs_height + 1 <= clip->y + clip->height) ||
        (clip == NULL && x >= 0 && (uint)(x + text_dbcs_width + 1) <= bitmap->width &&
         y >= 0 && (uint)(y + text_dbcs_height + 1) <= bitmap->height)) {
        src = (short *)(glyph_data + offset);
        dst = bitmap->data + y * bitmap->width + x;
        if (flags & TEXT_FILL_BACKGROUND) {
            bitmap_fill_rect(bitmap, clip, x, y, text_dbcs_width + 1, text_dbcs_height + 1, back_color);
        }
        /* a row's first byte holds its left 8 pixels, the highest bit leftmost */
        if (flags & TEXT_DBCS_SHADOW) {
            rows = text_dbcs_height;
            while (rows-- != 0) {
                bits = *src;
                if (bits & 0x80) {
                    dst[0] = (byte)*fore_color;
                    dst[1] = 0;
                }
                if (bits & 0x40) {
                    dst[1] = (byte)*fore_color;
                    dst[2] = 0;
                }
                if (bits & 0x20) {
                    dst[2] = (byte)*fore_color;
                    dst[3] = 0;
                }
                if (bits & 0x10) {
                    dst[3] = (byte)*fore_color;
                    dst[4] = 0;
                }
                if (bits & 0x8) {
                    dst[4] = (byte)*fore_color;
                    dst[5] = 0;
                }
                if (bits & 0x4) {
                    dst[5] = (byte)*fore_color;
                    dst[6] = 0;
                }
                if (bits & 0x2) {
                    dst[6] = (byte)*fore_color;
                    dst[7] = 0;
                }
                if (bits & 0x1) {
                    dst[7] = (byte)*fore_color;
                    dst[8] = 0;
                }
                if (bits & 0x8000) {
                    dst[8] = (byte)*fore_color;
                    dst[9] = 0;
                }
                if (bits & 0x4000) {
                    dst[9] = (byte)*fore_color;
                    dst[10] = 0;
                }
                if (bits & 0x2000) {
                    dst[10] = (byte)*fore_color;
                    dst[11] = 0;
                }
                if (bits & 0x1000) {
                    dst[11] = (byte)*fore_color;
                    dst[12] = 0;
                }
                if (bits & 0x800) {
                    dst[12] = (byte)*fore_color;
                    dst[13] = 0;
                }
                if (bits & 0x400) {
                    dst[13] = (byte)*fore_color;
                    dst[14] = 0;
                }
                if (bits & 0x200) {
                    dst[14] = (byte)*fore_color;
                    dst[15] = 0;
                }
                if (bits & 0x100) {
                    dst[15] = (byte)*fore_color;
                    dst[16] = 0;
                }
                dst += bitmap->width;
                src++;
            }
        } else {
            rows = text_dbcs_height;
            while (rows-- != 0) {
                bits = *src;
                if (bits & 0x80) {
                    dst[0] = (byte)*fore_color;
                }
                if (bits & 0x40) {
                    dst[1] = (byte)*fore_color;
                }
                if (bits & 0x20) {
                    dst[2] = (byte)*fore_color;
                }
                if (bits & 0x10) {
                    dst[3] = (byte)*fore_color;
                }
                if (bits & 0x8) {
                    dst[4] = (byte)*fore_color;
                }
                if (bits & 0x4) {
                    dst[5] = (byte)*fore_color;
                }
                if (bits & 0x2) {
                    dst[6] = (byte)*fore_color;
                }
                if (bits & 0x1) {
                    dst[7] = (byte)*fore_color;
                }
                if (bits & 0x8000) {
                    dst[8] = (byte)*fore_color;
                }
                if (bits & 0x4000) {
                    dst[9] = (byte)*fore_color;
                }
                if (bits & 0x2000) {
                    dst[10] = (byte)*fore_color;
                }
                if (bits & 0x1000) {
                    dst[11] = (byte)*fore_color;
                }
                if (bits & 0x800) {
                    dst[12] = (byte)*fore_color;
                }
                if (bits & 0x400) {
                    dst[13] = (byte)*fore_color;
                }
                if (bits & 0x200) {
                    dst[14] = (byte)*fore_color;
                }
                if (bits & 0x100) {
                    dst[15] = (byte)*fore_color;
                }
                dst += bitmap->width;
                src++;
            }
        }
    }
}

/* 1 when c is the lead byte of a double-byte character of the encoding, else 0: 0x80-0x9f and
   0xe0-0xfc for 0 (Shift-JIS), 0xb0-0xd0 for 1, 0xa0 and above for 2; none for another encoding. */
int __cdecl text_is_dbcs_lead(char c, int encoding)
{
    if (encoding == 0) {
        return ((byte)c >= 0x80 && (byte)c <= 0x9f) || ((byte)c >= 0xe0 && (byte)c <= 0xfc);
    }
    if (encoding == 1) {
        return (byte)c >= 0xb0 && (byte)c <= 0xd0;
    }
    if (encoding == 2) {
        return (byte)c >= 0xa0;
    }
    return 0;
}

/* Where the glyph of the double-byte character lead,trail_byte starts, in bytes from the glyph set's
   start. Encoding 0: the glyph index of the Shift-JIS code's JIS code, times 32 bytes. Encoding 1:
   the character's number from 0xb0a1 on, 94 to a lead byte, times a glyph's bytes, after a header
   of 4. Encoding 2: see the note. Another encoding: 0. */
int __cdecl text_get_dbcs_glyph_offset(int encoding, char lead, char trail_byte)
{
    int offset;
    uint code;

    offset = 0;
    if (encoding == 0) {
        if ((byte)lead == 0xfd) {
            lead = 0;
        }
        code = (byte)lead << 8 | (byte)trail_byte;
        offset = text_convert_sjis_to_jis(code);
        offset = text_get_jis_glyph_index(offset) << 5;
    } else if (encoding == 1) {
        offset = ((byte)lead - 0xb0) * 94 + (byte)trail_byte - 0xa1;
        offset = offset * (((text_dbcs_width + 7) >> 3) * text_dbcs_height) + 4;
    } else if (encoding == 2) {
        /* note: this is the code's distance from 0xa440, less the gap of 34 codes between trail
           bytes 0x7e and 0xa1; it is not multiplied by a glyph's size */
        code = (byte)lead << 8 | (byte)trail_byte;
        offset = code - 0xa440;
        if ((byte)trail_byte >= 0x40 && (byte)trail_byte <= 0x7e) {
            offset = code - 0xa440;
        } else if ((byte)trail_byte >= 0xa1 && (byte)trail_byte <= 0xfe) {
            offset = code - 0xa462;
        }
    }
    return offset;
}

/* The JIS X 0208 code of a Shift-JIS code, lead byte high: row 0x21 for lead 0x81 and cell 0x21 for
   trail 0x40; a trail of 0x9f and up is in the row after. */
uint __cdecl text_convert_sjis_to_jis(uint code)
{
    uint jis;
    uint trail_byte;

    if (code >= 0xe000) {
        jis = (code & 0x1f00) * 2 + 0x5f00;
    } else {
        jis = (code & 0x7f00) * 2 + 0x1f00;
    }
    trail_byte = code & 0xff;
    if (trail_byte < 0x1f) {
        jis += trail_byte + 0xe1;
    } else if (trail_byte >= 0x9f) {
        jis += trail_byte + 0x82;
    } else if (trail_byte < 0x7f) {
        jis += trail_byte - 0x1f;
    } else {
        /* 0x7f is no trail byte */
        jis += trail_byte - 0x20;
    }
    return jis;
}

/* The index of a JIS X 0208 code's glyph in the Japanese glyph set. The set runs in strips of 32
   cells (the code's low 5 bits). Below 0x2000 a code's strip follows from its row alone, below
   0x3000 and from there on from its row and its bits 5 and 6, each range in its own way. */
uint __cdecl text_get_jis_glyph_index(uint code)
{
    uint index;
    uint row;
    uint strip;
    uint skipped;
    uint base;

    if (code < 0x2000) {
        code %= 0x1000;
        index = (code >> 3) & 0xffe0;
    } else if (code < 0x3000) {
        skipped = 0;
        if (code >= 0x2800 && ((code >> 5) & 3) != 0) {
            skipped = 0x100;
        }
        row = (code >> 3) & 0x3e0;
        strip = code & 0x7f;
        if (strip < 0x40) {
            strip = 0;
        } else if (strip < 0x60) {
            strip = 0x200;
        } else {
            strip = 0x100;
        }
        index = row + strip - skipped;
    } else {
        strip = code & 0x60;
        if (strip != 0) {
            base = (((code - 0x3000) & 0xf000) >> 4) * 6 + 0x400;
            strip = base + ((strip - 0x20) << 4);
        }
        index = strip + ((code >> 3) & 0x1e0);
        if (index >= 0x2000) {
            index -= 0x400;
        }
    }
    index += code & 0x1f;
    return index;
}
