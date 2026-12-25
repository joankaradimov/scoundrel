#include "rs3d_decls.h"

/* o_text.c: the text object of a Sweet view (tag TEXT): a text of its own, translated, or one field of a
   text database's record, in a rectangle with borders and, where asked for, a scroll bar. Its <target@text>
   tags and the words in it that the link index lists become links the user can click (link.c), made again at
   each swe_TextUpdate. The whole object can slide and fade in. Scripts change the text, the database record,
   the font and the opacity through swe_TextSetVal. It registers with LecShare as "LECMODULE=swe_text" and
   "SCROBJECT=text". */

#ifndef O_TEXT_FILE
#define O_TEXT_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_text.c"
#endif

/* the hotspot choice of the properties form */
#ifndef HOTSPOT_BOX
#define HOTSPOT_BOX 0
#endif
#ifndef HOTSPOT_POLY
#define HOTSPOT_POLY 1
#endif
#ifndef HOTSPOT_NONE
#define HOTSPOT_NONE 2
#endif
/* the action choice of the properties form */
#ifndef OBJECT_ACTION_NONE
#define OBJECT_ACTION_NONE 0
#endif
#ifndef OBJECT_ACTION_LINK
#define OBJECT_ACTION_LINK 1
#endif
#ifndef OBJECT_ACTION_CODE
#define OBJECT_ACTION_CODE 2
#endif
#ifndef OBJECT_ACTION_LINK_IMMEDIATE
#define OBJECT_ACTION_LINK_IMMEDIATE 3
#endif
#ifndef OBJECT_ACTION_CODE_IMMEDIATE
#define OBJECT_ACTION_CODE_IMMEDIATE 4
#endif

/* what a Describe service is asked for */
#ifndef DESCRIBE_NAME
#define DESCRIBE_NAME 0
#endif
#ifndef DESCRIBE_SHORT_DESCRIPTION
#define DESCRIBE_SHORT_DESCRIPTION 1
#endif
#ifndef DESCRIBE_LONG_DESCRIPTION
#define DESCRIBE_LONG_DESCRIPTION 2
#endif
#ifndef DESCRIBE_TAG
#define DESCRIBE_TAG 3
#endif
#ifndef DESCRIBE_OBJECT_NAME
#define DESCRIBE_OBJECT_NAME 4
#endif
#ifndef DESCRIBE_KEY
#define DESCRIBE_KEY 5
#endif

/* swe_object.flags */
#ifndef OBJECT_FLAG_NO_INPUT
#define OBJECT_FLAG_NO_INPUT 0x1
#endif
#ifndef OBJECT_FLAG_HITPOLY
#define OBJECT_FLAG_HITPOLY 0x2
#endif
#ifndef OBJECT_FLAG_SELECTED
#define OBJECT_FLAG_SELECTED 0x4
#endif
#ifndef OBJECT_FLAG_LINK
#define OBJECT_FLAG_LINK 0x8
#endif
#ifndef OBJECT_FLAG_RUN_CODE
#define OBJECT_FLAG_RUN_CODE 0x10
#endif
#ifndef OBJECT_FLAG_ACTIVATE_ON_PRESS
#define OBJECT_FLAG_ACTIVATE_ON_PRESS 0x20
#endif
#ifndef OBJECT_FLAG_HIDDEN
#define OBJECT_FLAG_HIDDEN 0x100
#endif
#ifndef OBJECT_FLAG_PRESSED
#define OBJECT_FLAG_PRESSED 0x1000
#endif
#ifndef OBJECT_BORDER_MASK
#define OBJECT_BORDER_MASK 0xe00
#endif
#ifndef OBJECT_BORDER_SHIFT
#define OBJECT_BORDER_SHIFT 9
#endif
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_HILITE
#define OBJECT_BORDER_HILITE 0x800
#endif

/* swe_text.text_flags, after the Text Properties and Text Appearance forms */
#ifndef TEXT_FLAG_JUSTIFY_RIGHT
#define TEXT_FLAG_JUSTIFY_RIGHT 0x1
#endif
#ifndef TEXT_FLAG_JUSTIFY_CENTER
#define TEXT_FLAG_JUSTIFY_CENTER 0x2
#endif
#ifndef TEXT_FLAG_AUTOWRAP
#define TEXT_FLAG_AUTOWRAP 0x4 /* line breaks with text right behind them are taken out, see swe_TextUpdate */
#endif
#ifndef TEXT_FLAG_SCROLLBAR
#define TEXT_FLAG_SCROLLBAR 0x8 /* always a scroll bar, inside the object */
#endif
#ifndef TEXT_FLAG_AUTO_SCROLLBAR
#define TEXT_FLAG_AUTO_SCROLLBAR 0x10 /* one beside the object, for a text that does not fit */
#endif
#ifndef TEXT_FLAG_SCROLLBAR_LEFT
#define TEXT_FLAG_SCROLLBAR_LEFT 0x20
#endif
#ifndef TEXT_FLAG_DATABASE
#define TEXT_FLAG_DATABASE 0x80 /* the text is a database's field, not swe_text.text */
#endif
#ifndef TEXT_FLAG_ALIGN_BOTTOM
#define TEXT_FLAG_ALIGN_BOTTOM 0x100
#endif
#ifndef TEXT_FLAG_ALIGN_MIDDLE
#define TEXT_FLAG_ALIGN_MIDDLE 0x200
#endif
#ifndef TEXT_FLAG_ROLLOVER
#define TEXT_FLAG_ROLLOVER 0x400 /* drawn in hilite_color while it is selected */
#endif

/* swe_text.cur_state */
#ifndef TEXT_STATE_SELECTED
#define TEXT_STATE_SELECTED 0x1
#endif
#ifndef TEXT_STATE_PRESSED
#define TEXT_STATE_PRESSED 0x2
#endif

/* the values of SetVal and GetVal, by the names the program gives its scripts */
#ifndef TEXT_SETVAL_source_database
#define TEXT_SETVAL_source_database 1
#endif
#ifndef TEXT_GETVAL_source_database
#define TEXT_GETVAL_source_database 1
#endif
#ifndef TEXT_SETVAL_source_text
#define TEXT_SETVAL_source_text 2
#endif
#ifndef TEXT_GETVAL_source_text
#define TEXT_GETVAL_source_text 2
#endif
#ifndef TEXT_SETVAL_final_opacity
#define TEXT_SETVAL_final_opacity 3
#endif
#ifndef TEXT_GETVAL_final_opacity
#define TEXT_GETVAL_final_opacity 3
#endif
#ifndef TEXT_SETVAL_clear
#define TEXT_SETVAL_clear 4
#endif
#ifndef TEXT_GETVAL_text_bottom
#define TEXT_GETVAL_text_bottom 4
#endif
#ifndef TEXT_SETVAL_alignment
#define TEXT_SETVAL_alignment 5
#endif
#ifndef TEXT_GETVAL_alignment
#define TEXT_GETVAL_alignment 5
#endif
#ifndef TEXT_SETVAL_font
#define TEXT_SETVAL_font 6
#endif
#ifndef TEXT_GETVAL_font
#define TEXT_GETVAL_font 6
#endif
#ifndef TEXT_GETVAL_target_text
#define TEXT_GETVAL_target_text 7
#endif
#ifndef OBJECT_SETVAL_bounds
#define OBJECT_SETVAL_bounds 0x101
#endif
#ifndef OBJECT_SETVAL_slide
#define OBJECT_SETVAL_slide 0x10c
#endif

/* TEXT_SETVAL_alignment's values, which are the Text Appearance form's choices too */
#ifndef TEXT_JUSTIFY_CENTER
#define TEXT_JUSTIFY_CENTER 1
#endif
#ifndef TEXT_JUSTIFY_RIGHT
#define TEXT_JUSTIFY_RIGHT 2
#endif

/* the buttons among the items of the Text Properties form */
#ifndef TEXT_ITEM_SET_ACTION
#define TEXT_ITEM_SET_ACTION 5
#endif
#ifndef TEXT_ITEM_APPEARANCE
#define TEXT_ITEM_APPEARANCE 6
#endif
#ifndef TEXT_ITEM_ANIMATION
#define TEXT_ITEM_ANIMATION 7
#endif
#ifndef TEXT_ITEM_MODIFY_TEXT
#define TEXT_ITEM_MODIFY_TEXT 8
#endif

/* text_draw's font and flags */
#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif
#ifndef TEXT_WORD_WRAP
#define TEXT_WORD_WRAP 0x4
#endif
#ifndef TEXT_KEEP_Y
#define TEXT_KEEP_Y 0x100
#endif

#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_ACTION_DRAG
#define GUI_ACTION_DRAG 7
#endif
#ifndef GUI_ACTION_INC
#define GUI_ACTION_INC 31
#endif
#ifndef GUI_ACTION_DEC
#define GUI_ACTION_DEC 32
#endif

#ifndef SCROLL_BAR_WIDTH
#define SCROLL_BAR_WIDTH 15
#endif

#ifndef SEEK_SET
#define SEEK_SET 0
#endif

#ifndef COLOR_R
#define COLOR_R(color) ((color) & 0xff)
#define COLOR_G(color) (((color) >> 8) & 0xff)
#define COLOR_B(color) (((color) >> 16) & 0xff)
#define COLOR_A(color) (((color) >> 24) & 0xff)
#define COLOR_RGBA(r, g, b, a) \
    (((r) & 0xff) | (((g) & 0xff) << 8) | (((b) & 0xff) << 16) | (((a) & 0xffu) << 24))
#endif

/* Registers the module with LecShare, under "LECMODULE=swe_text" for its start and stop and under
   "SCROBJECT=text" for the object's services, and keeps both parameters in globals. Returns 0
   whatever the registrations return. */
int __cdecl swe_TextRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_text_lecshare = lecshare;
    swe_text_module_config = config;
    lecshare->Register("LECMODULE=swe_text", &swe_text_lecmodule_interface);
    swe_text_lecshare->Register("SCROBJECT=text", &swe_text_interface);
    return 0;
}

/* Takes both of the module's entries out of LecShare again. */
void __cdecl swe_TextUnregister(void)
{
    swe_text_lecshare->Unregister("SCROBJECT=text");
    swe_text_lecshare->Unregister("LECMODULE=swe_text");
}

/* The module's Startup: nothing to do, returns 0. */
int __cdecl swe_TextStartup(void)
{
    return 0;
}

/* The module's Shutdown: nothing to do. */
void __cdecl swe_TextShutdown(void)
{
}

/* Returns the fixed text that a DESCRIBE_ code asks for, "" for any other code. */
char *__cdecl swe_TextDescribe(int what)
{
    char *text;

    switch (what) {
    case DESCRIBE_NAME:
        text = "Text";
        break;
    case DESCRIBE_SHORT_DESCRIPTION:
        text = "Text Screen Object (Short description)";
        break;
    case DESCRIBE_LONG_DESCRIPTION:
        text = "Text Screen Object (Long description)";
        break;
    case DESCRIBE_TAG:
        text = "TEXT";
        break;
    case DESCRIBE_OBJECT_NAME:
        text = "Text";
        break;
    case DESCRIBE_KEY:
        text = "t";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Allocates a text object into *object, all zero but for the link colors, a link owner of its own,
   borders of 5 and full opacity. Returns 0, or -1 with *object NULL where there is no memory. */
int __cdecl swe_TextAlloc(swe_text **object)
{
    swe_text *text;
    int result;

    *object = app_memory->alloc(sizeof(swe_text), O_TEXT_FILE, 183);
    result = *object != NULL ? 0 : -1;
    if (result == 0) {
        text = *object;
        memory_fill(*object, 0, sizeof(swe_text));
        text->link_color = swe_text_link_color;
        text->hilite_color = swe_text_hilite_color;
        text->link_owner = swe_LinkNewOwner();
        text->border_right = 5;
        text->border_left = 5;
        text->border_bottom = 5;
        text->border_top = 5;
        text->final_opacity = 255;
        text->start_opacity = 255;
        return 0;
    }
    return result;
}

/* Frees the object *handle holds, with its links, database, texts and scroll bars, and sets *handle
   to NULL. Both handle and *handle have to be valid: they are read before the tests for NULL. */
void __cdecl swe_TextFree(swe_text **handle)
{
    swe_text *text = *handle; /* note: read before handle is tested */

    /* note: and this before text is */
    if (text->link_owner != 0) {
        swe_LinkFreeLocalLinks(text->link_owner);
    }
    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_TEXT_FILE, 214);
    } else if (text == NULL) {
        native_printf("%s line %d: Free Null object.", O_TEXT_FILE, 215);
    } else {
        if (text->database != NULL) {
            dbs_DatabaseClose(text->database);
        }
        if (text->text != NULL) {
            if (text->text != NULL) {
                app_memory->free(text->text, O_TEXT_FILE, 218);
            }
            text->text = NULL;
        }
        if (text->display_text != NULL) {
            if (text->display_text != NULL) {
                app_memory->free(text->display_text, O_TEXT_FILE, 219);
            }
            text->display_text = NULL;
        }
        if (text->scrollbar != NULL) {
            app_gui->winobj_free(&text->scrollbar);
        }
        if (text->old_scrollbar != NULL) {
            app_gui->winobj_free(&text->old_scrollbar);
        }
        if (*handle != NULL) {
            app_memory->free(*handle, O_TEXT_FILE, 223);
        }
        *handle = NULL;
    }
}

/* Reads what swe_TextSave writes from a view file: a line it ignores, the flags, link colors and
   borders, the slide, opacities and font, the database's directory, file, record and field, another
   line it ignores (TSTART), and the text up to the TEND line or the file's end. Two opacities of 0
   become 255. It frees the text the object had and allocates the new one, for which it reads those
   lines twice. Returns 0, or -1 with no text where there is no memory for it. */
int __cdecl swe_TextLoad(void *file, swe_text *object)
{
    swe_text *text = object;
    int length;
    int text_pos;

    app_file->gets(file, swe_text_line, 79);
    if (text->text != NULL) {
        if (text->text != NULL) {
            app_memory->free(text->text, O_TEXT_FILE, 251);
        }
        text->text = NULL;
    }
    app_file->gets(file, swe_text_line, 199);
    sscanf(swe_text_line, "%ld %lx %lx %d %d %d %d", &text->text_flags, &text->link_color,
           &text->hilite_color, &text->border_top, &text->border_bottom, &text->border_left,
           &text->border_right);
    app_file->gets(file, swe_text_line, 79);
    sscanf(swe_text_line, "%d %d %d %d %d", &text->slide_x, &text->slide_y, &text->start_opacity,
           &text->final_opacity, &text->font);
    if (text->start_opacity == 0 && text->final_opacity == 0) {
        text->final_opacity = 255;
        text->start_opacity = 255;
    }
    app_file->gets(file, swe_text_line, 79);
    str_CopyLine(text->database_dir, str_SkipTokens(swe_text_line, 0));
    app_file->gets(file, swe_text_line, 79);
    str_CopyLine(text->database_file, str_SkipTokens(swe_text_line, 0));
    app_file->gets(file, swe_text_line, 79);
    sscanf(swe_text_line, "%d %d", &text->record, &text->field);
    app_file->gets(file, swe_text_line, 199);

    length = 0;
    text_pos = app_file->tell(file);
    while (app_file->gets(file, swe_text_line, 4999) != NULL) {
        swe_text_token[0] = '\0';
        sscanf(swe_text_line, " %s", swe_text_token);
        if (strcmp("TEND", swe_text_token) == 0) {
            break;
        }
        length += strlen(swe_text_line);
    }

    text->text = app_memory->alloc(length + 1, O_TEXT_FILE, 322);
    if (text->text != NULL) {
        app_file->seek(file, text_pos, SEEK_SET);
        *text->text = '\0';
        while (app_file->gets(file, swe_text_line, 4999) != NULL) {
            swe_text_token[0] = '\0';
            sscanf(swe_text_line, " %s", swe_text_token);
            if (strcmp("TEND", swe_text_token) == 0) {
                break;
            }
            strcat(text->text, swe_text_line);
        }
    } else {
        app_file->gets(file, swe_text_line, 79);
        native_printf("Can't allocate memory for text buffer");
        return -1;
    }
    return 0;
}

/* Writes the object to a view file: its lines behind indent tabs, then the text itself between
   TSTART and TEND, with a newline added where it does not end in one. indent has to be below 80.
   Returns 0. */
int __cdecl swe_TextSave(void *file, swe_text *object, int indent)
{
    swe_text *text = object;
    char indent_text[80];
    int i;
    int length;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, "\t");
    }
    app_file->printf(file, "%sTEXT\n", indent_text);
    app_file->printf(file, "%s\t%ld %lx %lx %d %d %d %d\n", indent_text, text->text_flags,
                     text->link_color, text->hilite_color, text->border_top, text->border_bottom,
                     text->border_left, text->border_right);
    app_file->printf(file, "%s\t%d %d %d %d %d\n", indent_text, text->slide_x, text->slide_y,
                     text->start_opacity, text->final_opacity, text->font);
    app_file->printf(file, "%s\t%s\n", indent_text, text->database_dir);
    app_file->printf(file, "%s\t%s\n", indent_text, text->database_file);
    app_file->printf(file, "%s\t%d %d\n", indent_text, text->record, text->field);
    app_file->printf(file, "%s   TSTART\n", indent_text);
    if (text->text != NULL) {
        length = strlen(text->text);
        if (length != 0) {
            app_file->write(file, text->text, length);
            if (strcmp(text->text + length - strlen("\n"), "\n") != 0) {
                app_file->printf(file, "\n");
            }
        }
    }
    app_file->printf(file, "%s   TEND\n", indent_text);
    return 0;
}

/* Called once by obj_ObjectUpdateLinks before it updates the objects, which make their links again:
   frees every link, those of other kinds of objects too. */
void __cdecl swe_TextBeginUpdateLinks(void)
{
    swe_LinkFreeAllLinks();
}

/* Called once by obj_ObjectUpdateLinks after the objects' UpdateLinks: does nothing. */
void __cdecl swe_TextEndUpdateLinks(void)
{
}

/* Called for each object by obj_ObjectUpdateLinks: does nothing. A text object's links are made by
   swe_TextUpdate. */
void __cdecl swe_TextUpdateLinks(void *object)
{
}

/* Makes the displayed text and its links again from the object's own text, translated, or from its
   database's field, and works out the rectangle inside the borders and the scroll bar. The displayed
   text starts with a ^f code for the object's font. A database text's first lines that start with $
   are skipped. Scrolls back to the top; where there is a text to display, the scroll bar becomes
   old_scrollbar, which swe_TextDraw frees when it has drawn. flag is not read. */
void __cdecl swe_TextUpdate(swe_text *object, int flag)
{
    swe_text *text = object;
    int line_has_text; /* the last character before the line break is not a blank */
    int field_size;
    char *translated;
    uchar *cursor;

    line_has_text = 0;
    if (text->display_text != NULL) {
        if (text->display_text != NULL) {
            app_memory->free(text->display_text, O_TEXT_FILE, 501);
        }
        text->display_text = NULL;
    }
    text->text_start = 0;

    if ((text->text_flags & TEXT_FLAG_DATABASE) != 0) {
        field_size = 0;
        if (text->database == NULL) {
            text->database = dbs_DatabaseOpen(text->database_dir, text->database_file);
        }
        if (text->database != NULL) {
            dbs_RecordSeek(text->database, text->record, SEEK_SET);
            field_size = dbs_FieldSize(text->database, text->field);
            text->display_text = app_memory->alloc(field_size + 5, O_TEXT_FILE, 520);
            if (text->display_text != NULL) {
                /* the 4 characters in front are for the font code */
                dbs_FieldGet(text->database, text->display_text + 4, field_size, text->field);
                while (text->display_text[text->text_start + 4] == '$') {
                    text->text_start++;
                    while (text->display_text[text->text_start + 4] != '\0' &&
                           text->display_text[text->text_start + 4] != '\n' &&
                           text->display_text[text->text_start + 4] != '\r') {
                        text->text_start++;
                    }
                    while (text->display_text[text->text_start + 4] == '\n' ||
                           text->display_text[text->text_start + 4] == '\r') {
                        text->text_start++;
                    }
                }
                text->display_text[text->text_start] = '^';
                text->display_text[text->text_start + 1] = 'f';
                text->display_text[text->text_start + 2] = (char)(text->font / 10 + '0');
                text->display_text[text->text_start + 3] = (char)(text->font % 10 + '0');
            }
        }
    } else if (text->text != NULL) {
        translated = app_polyglot->translate(NULL, text->text);
        text->display_text = app_memory->alloc(strlen(translated) + 5, O_TEXT_FILE, 558);
        if (text->display_text != NULL) {
            sprintf(text->display_text, "^f%02d", text->font);
            strcpy(text->display_text + 4, translated);
        }
    }

    /* note: without a new text the links of the old one stay, and they point into its freed block */
    if (text->display_text != NULL) {
        if (text->old_scrollbar != NULL) {
            app_gui->winobj_free(&text->old_scrollbar);
        }
        if (text->scrollbar != NULL) {
            text->old_scrollbar = text->scrollbar;
        }
        text->scrollbar = NULL;

        if ((text->text_flags & TEXT_FLAG_AUTOWRAP) != 0) {
            /* a line break with text right behind it becomes a space where text stood right before
               the break too, else a '\r' */
            for (cursor = (uchar *)(text->display_text + text->text_start); *cursor != '\0';
                 cursor++) {
                if ((*cursor == '\n' || *cursor == '\r') && cursor[1] > ' ') {
                    *cursor = line_has_text ? ' ' : '\r';
                }
                if (!(cursor[1] == '\n' && *cursor == '\r') &&
                    (cursor[1] == '\r' || cursor[1] == '\n')) {
                    line_has_text = *cursor > ' ';
                }
            }
        }

        if (text->link_owner != 0) {
            swe_LinkFreeLocalLinks(text->link_owner);
        }
        swe_LinkAllocLocalLinks(text->display_text + text->text_start, text->link_color,
                                text->hilite_color, text->link_owner, &text->object);
    }

    text->scroll = 0;
    text->text_rect = text->object.rect;
    text->text_rect.x += text->border_left;
    text->text_rect.y += text->border_top;
    text->text_rect.width -= text->border_left + text->border_right;
    text->text_rect.height -= text->border_top + text->border_bottom;
    if ((text->text_flags & TEXT_FLAG_SCROLLBAR) != 0) {
        text->text_rect.width -= 20;
        if ((text->text_flags & TEXT_FLAG_SCROLLBAR_LEFT) != 0) {
            text->text_rect.x += 20;
        }
    }
    text->drawn = 0;
}

/* Sets the object's opacity and slide for progress, 0 at the animation's start to 0x10000 at its
   end, where the slide is 0. Where that, the hidden flag, the state the object shows or its hilited
   link changed, where drawn is 0 or force is not, it adds the rectangle the object had and the one
   it has now to the dirty rectangles. A hidden object loses its scroll bar then, and one that was
   hidden or shown forgets where its links are. time is not read. */
void __cdecl swe_TextAnimate(swe_text *object, int progress, int force, int time)
{
    swe_text *text = object;
    uint state;
    int link_changed;
    uchar opacity;
    int link_hilite;
    int slide_x;
    int slide_y;

    state = ((text->object.flags & OBJECT_FLAG_SELECTED) != 0 ? TEXT_STATE_SELECTED : 0) |
            ((text->object.flags & OBJECT_FLAG_PRESSED) != 0 ? TEXT_STATE_PRESSED : 0);
    opacity = (uchar)(text->start_opacity +
                      (progress * (text->final_opacity - text->start_opacity) >> 16));
    link_hilite = text->link_owner == swe_LinkGetHiliteOwner(&link_changed);
    slide_x = text->slide_x - (progress * text->slide_x >> 16);
    slide_y = text->slide_y - (progress * text->slide_y >> 16);

    if (text->drawn == 0 || opacity != text->cur_opacity || slide_x != text->cur_slide_x ||
        slide_y != text->cur_slide_y ||
        ((state & (TEXT_STATE_SELECTED | TEXT_STATE_PRESSED)) !=
             (text->cur_state & (TEXT_STATE_SELECTED | TEXT_STATE_PRESSED)) &&
         ((text->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON ||
          (text->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_HILITE)) ||
        ((state & TEXT_STATE_SELECTED) != (text->cur_state & TEXT_STATE_SELECTED) &&
         (text->text_flags & TEXT_FLAG_ROLLOVER) != 0) ||
        link_hilite != text->cur_link_hilite || (link_hilite != 0 && link_changed != 0) ||
        force != 0 || text->cur_hidden != (text->object.flags & OBJECT_FLAG_HIDDEN)) {
        if ((text->object.flags & OBJECT_FLAG_HIDDEN) != 0 && text->scrollbar != NULL) {
            app_gui->winobj_free(&text->scrollbar);
        }
        if (text->cur_hidden != (text->object.flags & OBJECT_FLAG_HIDDEN)) {
            if (text->link_owner != 0) {
                swe_LinkClearOwnerRects(text->link_owner);
            }
            text->cur_hidden = text->object.flags & OBJECT_FLAG_HIDDEN;
        }

        swe_DirtyRectMerge(&text->dirty_rect);
        text->dirty_rect.x = text->object.rect.x - text->object.border_thickness -
                             text->object.border_spacing + slide_x;
        text->dirty_rect.y = text->object.rect.y - text->object.border_thickness -
                             text->object.border_spacing + slide_y;
        text->dirty_rect.width =
            text->object.rect.width + text->object.border_thickness + text->object.border_spacing +
            text->object.border_thickness + text->object.border_spacing +
            ((text->text_flags & (TEXT_FLAG_SCROLLBAR | TEXT_FLAG_AUTO_SCROLLBAR)) != 0
                 ? SCROLL_BAR_WIDTH
                 : 0);
        text->dirty_rect.height =
            text->object.rect.height + text->object.border_thickness + text->object.border_spacing +
            text->object.border_thickness + text->object.border_spacing;
        swe_DirtyRectMerge(&text->dirty_rect);
        text->cur_link_hilite = link_hilite;
        text->drawn = 1;
    }
    text->cur_opacity = opacity;
    text->cur_state = state;
    text->cur_slide_x = slide_x;
    text->cur_slide_y = slide_y;
}

/* Draws the part of the object that lies in rect, at the slide and opacity of the last
   swe_TextAnimate: background, border and text. Where there is a text, it also creates the scroll
   bar, if the object is to have one and has none, and draws that whole; of a bar the object has
   already it draws only what lies over the text's rectangle. Then it frees old_scrollbar. Nothing
   where rect does not meet the object with its border. Leaves the bottom of the text in text_bottom.
   color and edit are not read. */
void __cdecl swe_TextDraw(swe_text *object, bitmap *bitmap, bitmap_clip_rect *rect, int color, int edit)
{
    swe_text *text = object;
    char *string;
    int press_x;
    int press_y;
    bitmap_clip_rect clip;
    int content_height;
    uint text_color;
    int draw_x;
    int draw_y;
    uint draw_flags;
    int scroll_range;
    int scroll_max;
    int bar_x;
    int bar_y;
    int bar_height;

    string = text->display_text != NULL ? text->display_text + text->text_start : text->text;
    press_x = 0;
    press_y = 0;
    if ((text->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON &&
        (text->object.flags & OBJECT_FLAG_PRESSED) != 0) {
        press_x++;
        press_y++;
    }

    /* note: without a rect the clip rectangle is never set; obj_ObjectDraw always gives one */
    if (rect != NULL) {
        clip.x = text->object.rect.x - text->object.border_spacing - text->object.border_thickness +
                 text->cur_slide_x;
        clip.y = text->object.rect.y - text->object.border_spacing - text->object.border_thickness +
                 text->cur_slide_y;
        clip.width = text->object.rect.width +
                     (text->object.border_spacing + text->object.border_thickness) * 2;
        clip.height = text->object.rect.height +
                      (text->object.border_spacing + text->object.border_thickness) * 2;
        if (rect_intersect(&clip, &clip, rect) != 0) {
            return;
        }
    }

    obj_ObjectDrawBackground(&text->object, bitmap, &clip, text->object.rect.x + text->cur_slide_x,
                             text->object.rect.y + text->cur_slide_y, text->object.rect.width,
                             text->object.rect.height,
                             text->cur_opacity * COLOR_A(text->object.background_color) >> 8);
    obj_ObjectDrawBorder(&text->object, bitmap, &clip, text->object.rect.x + text->cur_slide_x,
                         text->object.rect.y + text->cur_slide_y, text->object.rect.width,
                         text->object.rect.height,
                         text->cur_opacity * COLOR_A(text->object.border_color) >> 8);

    /* text_rect slides along while the text is drawn */
    text->text_rect.x += text->cur_slide_x;
    text->text_rect.y += text->cur_slide_y;
    rect_intersect(&clip, &clip, &text->text_rect);
    /* note: this is the text's top; where the text is not drawn, it stands for its height below */
    content_height = text->text_rect.y - text->scroll + press_y;
    text->text_bottom = content_height;

    if (string != NULL) {
        text_color = text->object.foreground_color;
        if ((text->text_flags & TEXT_FLAG_ROLLOVER) != 0 &&
            (text->cur_state & TEXT_STATE_SELECTED) != 0) {
            text_color = text->hilite_color;
        }
        if (((text->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON ||
             (text->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_HILITE) &&
            (text->object.flags & OBJECT_FLAG_SELECTED) != 0) {
            /* half of the way to white */
            text_color = COLOR_RGBA(0xff - ((0xff - COLOR_R(text_color)) >> 1),
                                    0xff - ((0xff - COLOR_G(text_color)) >> 1),
                                    0xff - ((0xff - COLOR_B(text_color)) >> 1), 0xff);
        }

        if (text->cur_opacity > 0) {
            draw_x = text->text_rect.x + press_x;
            draw_y = text->text_rect.y - text->scroll + press_y;
            draw_flags = TEXT_KEEP_Y | TEXT_WORD_WRAP;
            if ((text->text_flags & TEXT_FLAG_JUSTIFY_RIGHT) != 0) {
                draw_x += text->text_rect.width;
                draw_flags |= TEXT_ALIGN_RIGHT;
            } else if ((text->text_flags & TEXT_FLAG_JUSTIFY_CENTER) != 0) {
                draw_x += text->text_rect.width / 2;
                draw_flags |= TEXT_ALIGN_CENTER;
            }
            /* a first call, at 0, 0 in color 0, gives the text's height */
            if ((text->text_flags & TEXT_FLAG_ALIGN_BOTTOM) != 0) {
                content_height = app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip, 0, 0, 0, 0,
                                                draw_flags, &text->text_rect, string);
                draw_y += text->text_rect.height - content_height;
            } else if ((text->text_flags & TEXT_FLAG_ALIGN_MIDDLE) != 0) {
                content_height = app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip, 0, 0, 0, 0,
                                                draw_flags, &text->text_rect, string);
                draw_y += (text->text_rect.height - content_height) / 2;
            }
            content_height =
                app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip, draw_x, draw_y,
                               (text_color & 0xffffff) | (uint)(uchar)text->cur_opacity << 24,
                               text->object.background_color, draw_flags, &text->text_rect, string);
            text->text_bottom = content_height;
            content_height -= draw_y;
        }
    }

    text->text_rect.x -= text->cur_slide_x;
    text->text_rect.y -= text->cur_slide_y;

    if (string != NULL) {
        if (text->scrollbar == NULL &&
            (((text->text_flags & TEXT_FLAG_AUTO_SCROLLBAR) != 0 &&
              content_height > text->text_rect.height) ||
             (text->text_flags & TEXT_FLAG_SCROLLBAR) != 0)) {
            scroll_range = text->text_rect.height > content_height ? text->text_rect.height
                                                                   : content_height;
            scroll_max = content_height + 10 - text->text_rect.height < 0
                             ? 0
                             : content_height + 10 - text->text_rect.height;
            bar_height = (text->text_flags & TEXT_FLAG_SCROLLBAR) != 0 ? text->text_rect.height
                                                                       : text->object.rect.height;
            bar_y = (text->text_flags & TEXT_FLAG_SCROLLBAR) != 0 ? text->text_rect.y
                                                                  : text->object.rect.y;
            if ((text->text_flags & TEXT_FLAG_SCROLLBAR) != 0 &&
                (text->text_flags & TEXT_FLAG_SCROLLBAR_LEFT) != 0) {
                bar_x = text->object.rect.x + text->border_left;
            } else if ((text->text_flags & TEXT_FLAG_SCROLLBAR) != 0) {
                bar_x = text->object.rect.x + text->object.rect.width - text->border_right -
                        SCROLL_BAR_WIDTH;
            } else if ((text->text_flags & TEXT_FLAG_SCROLLBAR_LEFT) != 0) {
                bar_x = text->object.rect.x - SCROLL_BAR_WIDTH;
            } else {
                bar_x = text->object.rect.x + text->object.rect.width;
            }
            app_gui->create_scroll(&text->scrollbar, GUI_SCROLL_VERTICAL, NULL, bar_x, bar_y,
                                   SCROLL_BAR_WIDTH, bar_height, swe_TextScrollProc, text, 0,
                                   NULL, text->scroll, scroll_max, text->text_rect.height,
                                   scroll_range, 10);
            if (text->scrollbar != NULL) {
                app_gui->winobj_draw(text->scrollbar, NULL, 0);
            }
        } else if (text->scrollbar != NULL) {
            /* note: clip was cut to the text's rectangle above, and the bar stands beside that: unless
               the text has slid over it, nothing of the bar is drawn here */
            app_gui->winobj_draw(text->scrollbar, &clip, 0);
        }
        if (text->old_scrollbar != NULL) {
            app_gui->winobj_free(&text->old_scrollbar);
        }
    }
}

/* Callback of an object's scroll bar: when the user worked it, sets the object's scroll position to
   value and has it drawn again, at once, by a frame run here, while the bar is dragged or one of its
   arrows works. The object's links have no place until they are drawn again. Returns 0. */
int __cdecl swe_TextScrollProc(void *win, int event, int part, void *object, void *value, int p6, int p7, int p8)
{
    swe_text *text;

    if (event == GUI_MSG_ACTION) {
        text = object;
        text->drawn = 0;
        text->scroll = (int)value;
        if (part == GUI_ACTION_DRAG || part == GUI_ACTION_INC || part == GUI_ACTION_DEC) {
            RunScrollFrame(0);
        }
        if (text->link_owner != 0) {
            text->cur_hidden = -1; /* neither value of the flag: swe_TextAnimate sees a change */
            swe_LinkClearOwnerRects(text->link_owner);
        }
    }
    return 0;
}

/* The object's Modify service: has the user choose the database, record and field the text comes
   from, or edit the object's own text in a dialog of up to 100 lines, and updates the object either
   way, also when the user cancels. */
void __cdecl swe_TextEditText(swe_text *object)
{
    swe_text *text = object;

    if ((text->text_flags & TEXT_FLAG_DATABASE) != 0) {
        swe_DatabaseChoose(text->database_dir, text->database_file, &text->record, &text->field);
        if (text->database != NULL) {
            dbs_DatabaseClose(text->database);
            text->database = NULL; /* swe_TextUpdate opens the chosen one */
        }
    } else {
        app_gui->dialog.get_edit(NULL, "^f02Edit Text", 100, &text->text,
                                 text->text != NULL ? text->text : "");
    }
    swe_TextUpdate(object, 1);
}

/* The object's Properties service: runs the Text Properties form over copies of the object's
   pointer, action, hotspot, rollover, source type, border and background, and stores them back and
   updates the object when the form returns 0. What the form's buttons change (swe_TextPropertiesProc)
   is not taken back when it is cancelled. */
void __cdecl swe_TextProperties(swe_text *object)
{
    swe_text *text = object;
    int pointer;
    int action;  /* one of OBJECT_ACTION_* */
    int hotspot; /* one of HOTSPOT_* */
    int rollover;
    uint border_style;
    int border_thickness;
    int border_spacing;
    uint border_r, border_g, border_b, border_a;
    uint background_r, background_g, background_b, background_a;

    swe_text_properties_object = text;
    swe_text_properties_form.proc = swe_TextPropertiesProc;

    swe_text_source_type = (text->text_flags & TEXT_FLAG_DATABASE) != 0;
    pointer = text->object.pointer;
    if ((text->object.flags & OBJECT_FLAG_LINK) != 0 &&
        (text->object.flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) != 0) {
        action = OBJECT_ACTION_LINK_IMMEDIATE;
    } else if ((text->object.flags & OBJECT_FLAG_RUN_CODE) != 0 &&
               (text->object.flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) != 0) {
        action = OBJECT_ACTION_CODE_IMMEDIATE;
    } else if ((text->object.flags & OBJECT_FLAG_LINK) != 0) {
        action = OBJECT_ACTION_LINK;
    } else {
        action = (text->object.flags & OBJECT_FLAG_RUN_CODE) != 0 ? OBJECT_ACTION_CODE : OBJECT_ACTION_NONE;
    }
    if ((text->object.flags & OBJECT_FLAG_NO_INPUT) != 0) {
        hotspot = HOTSPOT_NONE;
    } else {
        hotspot = (text->object.flags & OBJECT_FLAG_HITPOLY) != 0 ? HOTSPOT_POLY : HOTSPOT_BOX;
    }
    rollover = (text->text_flags & TEXT_FLAG_ROLLOVER) != 0;
    border_style = (text->object.flags & OBJECT_BORDER_MASK) >> OBJECT_BORDER_SHIFT;
    border_thickness = text->object.border_thickness;
    border_spacing = text->object.border_spacing;
    border_r = COLOR_R(text->object.border_color);
    border_g = COLOR_G(text->object.border_color);
    border_b = COLOR_B(text->object.border_color);
    border_a = COLOR_A(text->object.border_color);
    background_r = COLOR_R(text->object.background_color);
    background_g = COLOR_G(text->object.background_color);
    background_b = COLOR_B(text->object.background_color);
    background_a = COLOR_A(text->object.background_color);

    swe_text_properties_items[0].value = &pointer;
    swe_text_properties_items[2].value = &action;
    swe_text_properties_items[1].value = &hotspot;
    swe_text_properties_items[4].value = &rollover;
    swe_text_properties_items[12].value = &border_style;
    swe_text_properties_items[13].value = &border_thickness;
    swe_text_properties_items[14].value = &border_spacing;
    swe_text_properties_items[15].value = &border_r;
    swe_text_properties_items[16].value = &border_g;
    swe_text_properties_items[17].value = &border_b;
    swe_text_properties_items[18].value = &border_a;
    swe_text_properties_items[21].value = &background_r;
    swe_text_properties_items[22].value = &background_g;
    swe_text_properties_items[23].value = &background_b;
    swe_text_properties_items[24].value = &background_a;
    swe_text_properties_items[3].value = &swe_text_source_type;

    if (app_gui->dialog.form(NULL, &swe_text_properties_form) == 0) {
        text->object.pointer = pointer;
        text->text_flags &= ~TEXT_FLAG_ROLLOVER;
        if (rollover == 1) {
            text->text_flags |= TEXT_FLAG_ROLLOVER;
        }
        /* note: OBJECT_FLAG_ACTIVATE_ON_PRESS is set here but never taken back */
        text->object.flags &= ~(OBJECT_FLAG_LINK | OBJECT_FLAG_RUN_CODE);
        if (action == OBJECT_ACTION_LINK) {
            text->object.flags |= OBJECT_FLAG_LINK;
        } else if (action == OBJECT_ACTION_CODE) {
            text->object.flags |= OBJECT_FLAG_RUN_CODE;
        } else if (action == OBJECT_ACTION_LINK_IMMEDIATE) {
            text->object.flags |= OBJECT_FLAG_LINK | OBJECT_FLAG_ACTIVATE_ON_PRESS;
        } else if (action == OBJECT_ACTION_CODE_IMMEDIATE) {
            text->object.flags |= OBJECT_FLAG_RUN_CODE | OBJECT_FLAG_ACTIVATE_ON_PRESS;
        }
        text->object.flags &= ~(OBJECT_FLAG_NO_INPUT | OBJECT_FLAG_HITPOLY);
        if (hotspot == HOTSPOT_POLY) {
            text->object.flags |= OBJECT_FLAG_HITPOLY;
        } else if (hotspot == HOTSPOT_NONE) {
            text->object.flags |= OBJECT_FLAG_NO_INPUT;
        }
        text->object.flags &= ~OBJECT_BORDER_MASK;
        text->object.flags |= (border_style << OBJECT_BORDER_SHIFT) & OBJECT_BORDER_MASK;
        if (swe_text_source_type != 0) {
            text->text_flags |= TEXT_FLAG_DATABASE;
        } else {
            text->text_flags &= ~TEXT_FLAG_DATABASE;
        }
        text->object.border_thickness = border_thickness;
        text->object.border_spacing = border_spacing;
        text->object.border_color = COLOR_RGBA(border_r, border_g, border_b, border_a);
        text->object.background_color =
            COLOR_RGBA(background_r, background_g, background_b, background_a);
        swe_TextUpdate(text, 1);
    }
}

/* Callback of the Text Properties form: its buttons Set Action..., Appearance..., Animation... and
   Modify Text... act at once on the object the form was opened for, the first with the action and
   the last with the source type the form shows. Returns 0. */
int __cdecl swe_TextPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case TEXT_ITEM_MODIFY_TEXT:
        if (swe_text_source_type != 0) {
            swe_text_properties_object->text_flags |= TEXT_FLAG_DATABASE;
        } else {
            swe_text_properties_object->text_flags &= ~TEXT_FLAG_DATABASE;
        }
        swe_TextEditText(swe_text_properties_object);
        break;
    case TEXT_ITEM_SET_ACTION:
        /* note: obj_ObjectSetAction does nothing for the form's actions 3 and 4 but clear the two
           action flags of an object that is selected */
        obj_ObjectSetAction(*(int *)swe_text_properties_items[2].value,
                            &swe_text_properties_object->object);
        break;
    case TEXT_ITEM_ANIMATION:
        swe_TextAnimation(swe_text_properties_object);
        break;
    case TEXT_ITEM_APPEARANCE:
        swe_TextAppearance(swe_text_properties_object);
        break;
    }
    return 0;
}

/* Runs the Text Appearance form over copies of the object's text, link and hilite colors, final
   opacity, justification, alignment, wrapping, scroll bar, font and borders, and stores them back
   when the form returns 0. The three colors become opaque. It does not update the object. */
void __cdecl swe_TextAppearance(swe_text *object)
{
    swe_text *text = object;
    uint foreground_r, foreground_g, foreground_b;
    int opacity;
    uint background_r, background_g, background_b; /* note: set below, and never read */
    uint link_r, link_g, link_b;
    uint hilite_r, hilite_g, hilite_b;
    int align; /* 0 top, 1 middle, 2 bottom */
    int justify;
    int autowrap;
    int scroll_bar; /* 0 none, 1 always, 2 for a text that does not fit */
    int scroll_bar_type;
    int font;
    int border_top;
    int border_bottom;
    int border_left;
    int border_right;

    foreground_r = COLOR_R(text->object.foreground_color);
    foreground_g = COLOR_G(text->object.foreground_color);
    foreground_b = COLOR_B(text->object.foreground_color);
    opacity = text->final_opacity;
    background_r = COLOR_R(text->object.background_color);
    background_g = COLOR_G(text->object.background_color);
    background_b = COLOR_B(text->object.background_color);
    link_r = COLOR_R(text->link_color);
    link_g = COLOR_G(text->link_color);
    link_b = COLOR_B(text->link_color);
    hilite_r = COLOR_R(text->hilite_color);
    hilite_g = COLOR_G(text->hilite_color);
    hilite_b = COLOR_B(text->hilite_color);
    if ((text->text_flags & TEXT_FLAG_ALIGN_BOTTOM) != 0) {
        align = 2;
    } else {
        align = (text->text_flags & TEXT_FLAG_ALIGN_MIDDLE) != 0;
    }
    if ((text->text_flags & TEXT_FLAG_JUSTIFY_RIGHT) != 0) {
        justify = TEXT_JUSTIFY_RIGHT;
    } else {
        justify = (text->text_flags & TEXT_FLAG_JUSTIFY_CENTER) != 0 ? TEXT_JUSTIFY_CENTER : 0;
    }
    autowrap = (text->text_flags & TEXT_FLAG_AUTOWRAP) != 0;
    if ((text->text_flags & TEXT_FLAG_SCROLLBAR) != 0) {
        scroll_bar = 1;
    } else {
        scroll_bar = (text->text_flags & TEXT_FLAG_AUTO_SCROLLBAR) != 0 ? 2 : 0;
    }
    scroll_bar_type = (text->text_flags & TEXT_FLAG_SCROLLBAR_LEFT) != 0;
    font = text->font;
    border_top = text->border_top;
    border_bottom = text->border_bottom;
    border_left = text->border_left;
    border_right = text->border_right;

    swe_text_appearance_items[2].value = &foreground_r;
    swe_text_appearance_items[3].value = &foreground_g;
    swe_text_appearance_items[4].value = &foreground_b;
    swe_text_appearance_items[5].value = &opacity;
    swe_text_appearance_items[8].value = &link_r;
    swe_text_appearance_items[9].value = &link_g;
    swe_text_appearance_items[10].value = &link_b;
    swe_text_appearance_items[13].value = &hilite_r;
    swe_text_appearance_items[14].value = &hilite_g;
    swe_text_appearance_items[15].value = &hilite_b;
    swe_text_appearance_items[17].value = &align;
    swe_text_appearance_items[16].value = &justify;
    swe_text_appearance_items[18].value = &autowrap;
    swe_text_appearance_items[19].value = &scroll_bar;
    swe_text_appearance_items[20].value = &scroll_bar_type;
    swe_text_appearance_items[21].value = &font;
    swe_text_appearance_items[24].value = &border_top;
    swe_text_appearance_items[25].value = &border_bottom;
    swe_text_appearance_items[26].value = &border_left;
    swe_text_appearance_items[27].value = &border_right;

    if (app_gui->dialog.form(NULL, &swe_text_appearance_form) == 0) {
        text->text_flags &= ~(TEXT_FLAG_JUSTIFY_RIGHT | TEXT_FLAG_JUSTIFY_CENTER);
        if (justify == TEXT_JUSTIFY_CENTER) {
            text->text_flags |= TEXT_FLAG_JUSTIFY_CENTER;
        } else if (justify == TEXT_JUSTIFY_RIGHT) {
            text->text_flags |= TEXT_FLAG_JUSTIFY_RIGHT;
        }
        text->text_flags &= ~(TEXT_FLAG_ALIGN_BOTTOM | TEXT_FLAG_ALIGN_MIDDLE);
        if (align == 1) {
            text->text_flags |= TEXT_FLAG_ALIGN_MIDDLE;
        } else if (align == 2) {
            text->text_flags |= TEXT_FLAG_ALIGN_BOTTOM;
        }
        if (autowrap != 0) {
            text->text_flags |= TEXT_FLAG_AUTOWRAP;
        } else {
            text->text_flags &= ~TEXT_FLAG_AUTOWRAP;
        }
        if (scroll_bar_type != 0) {
            text->text_flags |= TEXT_FLAG_SCROLLBAR_LEFT;
        } else {
            text->text_flags &= ~TEXT_FLAG_SCROLLBAR_LEFT;
        }
        text->text_flags &= ~(TEXT_FLAG_SCROLLBAR | TEXT_FLAG_AUTO_SCROLLBAR);
        if (scroll_bar == 1) {
            text->text_flags |= TEXT_FLAG_SCROLLBAR;
        } else if (scroll_bar == 2) {
            text->text_flags |= TEXT_FLAG_AUTO_SCROLLBAR;
        }
        text->object.foreground_color = COLOR_RGBA(foreground_r, foreground_g, foreground_b, 0xff);
        text->link_color = COLOR_RGBA(link_r, link_g, link_b, 0xff);
        text->hilite_color = COLOR_RGBA(hilite_r, hilite_g, hilite_b, 0xff);
        text->final_opacity = opacity;
        text->font = font;
        text->border_top = border_top;
        text->border_bottom = border_bottom;
        text->border_left = border_left;
        text->border_right = border_right;
    }
}

/* Runs the Text Animation Properties form over copies of the animation's start and duration in
   milliseconds, its easing, slide and opacities, and stores them back when the form returns 0. */
void __cdecl swe_TextAnimation(swe_text *object)
{
    swe_text *text = object;
    int anim_start;
    int anim_duration;
    int ease_in;
    int ease_out;
    int slide_x;
    int slide_y;
    int start_opacity;
    int final_opacity;

    anim_start = text->object.anim_start;
    anim_duration = text->object.anim_duration;
    ease_in = text->object.ease_in;
    ease_out = text->object.ease_out;
    slide_x = text->slide_x;
    slide_y = text->slide_y;
    start_opacity = text->start_opacity;
    final_opacity = text->final_opacity;

    swe_text_animation_items[0].value = &anim_start;
    swe_text_animation_items[1].value = &anim_duration;
    swe_text_animation_items[7].value = &ease_out;
    swe_text_animation_items[6].value = &ease_in;
    swe_text_animation_items[9].value = &slide_x;
    swe_text_animation_items[10].value = &slide_y;
    swe_text_animation_items[3].value = &start_opacity;
    swe_text_animation_items[4].value = &final_opacity;

    if (app_gui->dialog.form(NULL, &swe_text_animation_form) == 0) {
        text->object.anim_start = anim_start;
        text->object.anim_duration = anim_duration;
        text->object.ease_out = ease_out;
        text->object.ease_in = ease_in;
        text->slide_x = slide_x;
        text->slide_y = slide_y;
        text->start_opacity = start_opacity;
        text->final_opacity = final_opacity;
    }
}

/* The object's Import service: does nothing. */
void __cdecl swe_TextImport(void *object)
{
}

/* The object's Export service: does nothing. */
void __cdecl swe_TextExport(void *object)
{
}

/* The object's Drag service: changes nothing and returns 0, on which obj_ObjectDrag does the
   dragging. */
int __cdecl swe_TextDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* The object's Activate service: changes nothing and returns 0, on which obj_ObjectActivate goes on
   to the object's link or code. */
int __cdecl swe_TextActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* The object's SetVal service; returns 0, also for a value it does not know, which it ignores.
   TEXT_SETVAL_source_database: p3 and p4 are the strings of the database's directory and file, p5 and
   p6 the record and the field. TEXT_SETVAL_source_text: p3 is the string to copy as the object's own
   text; it must not be the object's present text, which is freed first. TEXT_SETVAL_final_opacity: p3
   is the opacity. TEXT_SETVAL_clear frees the object's own text and makes it the source.
   TEXT_SETVAL_alignment: p3 is TEXT_JUSTIFY_CENTER, TEXT_JUSTIFY_RIGHT, or anything else for the left.
   TEXT_SETVAL_font: p3 is the font. OBJECT_SETVAL_bounds: updates the object for the rectangle
   obj_ObjectSetVal has set. OBJECT_SETVAL_slide: moves the object to p3, p4 and has it slide there from
   where it was, starting p5 milliseconds from now and taking p6. */
int __cdecl swe_TextSetVal(swe_text *object, int what, int p3, int p4, int p5, int p6)
{
    swe_text *text = object;

    switch (what) {
    case TEXT_SETVAL_source_database:
        text->text_flags |= TEXT_FLAG_DATABASE;
        /* note: a new directory is not looked at when p4 is the object's own file string, nor a new
           file when p3 is its directory string */
        if ((char *)p3 != text->database_dir && (char *)p4 != text->database_file &&
            (strcmp(text->database_dir, (char *)p3) != 0 ||
             strcmp(text->database_file, (char *)p4) != 0)) {
            if (text->database != NULL) {
                dbs_DatabaseClose(text->database);
                text->database = NULL;
            }
            strcpy(text->database_dir, (char *)p3);
            strcpy(text->database_file, (char *)p4);
        }
        if (text->database == NULL || text->record != p5 || text->field != p6) {
            text->record = p5;
            text->field = p6;
            swe_TextUpdate(object, 1);
        }
        break;
    case TEXT_SETVAL_source_text:
        text->text_flags &= ~TEXT_FLAG_DATABASE;
        if (text->text != NULL) {
            if (text->text != NULL) {
                app_memory->free(text->text, O_TEXT_FILE, 1275);
            }
            text->text = NULL;
        }
        text->text = app_memory->alloc(strlen((char *)p3) + 1, O_TEXT_FILE, 1277);
        if (text->text != NULL) {
            strcpy(text->text, (char *)p3);
        }
        swe_TextUpdate(object, 1);
        break;
    case TEXT_SETVAL_clear:
        text->text_flags &= ~TEXT_FLAG_DATABASE;
        if (text->text != NULL) {
            if (text->text != NULL) {
                app_memory->free(text->text, O_TEXT_FILE, 1291);
            }
            text->text = NULL;
        }
        swe_TextUpdate(object, 1);
        break;
    case TEXT_SETVAL_alignment:
        text->drawn = 0;
        text->text_flags &= ~(TEXT_FLAG_JUSTIFY_RIGHT | TEXT_FLAG_JUSTIFY_CENTER);
        if (p3 == TEXT_JUSTIFY_CENTER) {
            text->text_flags |= TEXT_FLAG_JUSTIFY_CENTER;
        } else if (p3 == TEXT_JUSTIFY_RIGHT) {
            text->text_flags |= TEXT_FLAG_JUSTIFY_RIGHT;
        }
        break;
    case TEXT_SETVAL_final_opacity:
        text->final_opacity = p3;
        text->drawn = 0;
        break;
    case TEXT_SETVAL_font:
        if (text->font != p3) {
            text->drawn = 0;
            text->font = p3;
            swe_TextUpdate(text, 0);
        }
        break;
    case OBJECT_SETVAL_bounds:
        swe_TextUpdate(text, 0);
        break;
    case OBJECT_SETVAL_slide:
        /* note: text_rect stays where it was until the next swe_TextUpdate */
        text->slide_x = object->object.rect.x - p3;
        text->slide_y = object->object.rect.y - p4;
        object->object.rect.x = p3;
        object->object.rect.y = p4;
        object->object.anim_start = GetTime() + p5;
        object->object.anim_duration = p6;
        text->drawn = 0;
        break;
    }
    return 0;
}

/* The object's GetVal service: stores a value through the pointers given, each of which may be NULL;
   returns 0, also for a value it does not know, for which it stores nothing. TEXT_GETVAL_alignment: 0 for
   the left, else TEXT_JUSTIFY_CENTER or TEXT_JUSTIFY_RIGHT. TEXT_GETVAL_source_database: pointers to the
   object's own directory and file strings, the record and the field. TEXT_GETVAL_source_text: copies the
   object's own text, which it has to have, into the buffer p3. TEXT_GETVAL_target_text: a pointer to the
   displayed text's block, or NULL. TEXT_GETVAL_final_opacity: the opacity. TEXT_GETVAL_text_bottom: the y
   below the text as last drawn, through p3 without the slide, through p4 with it. TEXT_GETVAL_font: the
   font. */
int __cdecl swe_TextGetVal(swe_text *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    swe_text *text = object;

    switch (what) {
    case TEXT_GETVAL_alignment:
        if (p3 != NULL) {
            *(int *)p3 = (text->text_flags & TEXT_FLAG_JUSTIFY_CENTER) != 0  ? TEXT_JUSTIFY_CENTER
                         : (text->text_flags & TEXT_FLAG_JUSTIFY_RIGHT) != 0 ? TEXT_JUSTIFY_RIGHT
                                                                             : 0;
        }
        break;
    case TEXT_GETVAL_source_database:
        if (p3 != NULL) {
            *(char **)p3 = text->database_dir;
        }
        if (p4 != NULL) {
            *(char **)p4 = text->database_file;
        }
        if (p5 != NULL) {
            *(int *)p5 = text->record;
        }
        if (p6 != NULL) {
            *(int *)p6 = text->field;
        }
        break;
    case TEXT_GETVAL_source_text:
        if (p3 != NULL) {
            strcpy(p3, text->text);
        }
        break;
    case TEXT_GETVAL_target_text:
        if (p3 != NULL) {
            *(char **)p3 = text->display_text;
        }
        break;
    case TEXT_GETVAL_final_opacity:
        if (p3 != NULL) {
            *(int *)p3 = text->final_opacity;
        }
        break;
    case TEXT_GETVAL_text_bottom:
        if (p3 != NULL) {
            *(int *)p3 = text->text_bottom - text->cur_slide_y;
        }
        if (p4 != NULL) {
            *(int *)p4 = text->text_bottom;
        }
        break;
    case TEXT_GETVAL_font:
        if (p3 != NULL) {
            *(int *)p3 = text->font;
        }
        break;
    }
    return 0;
}
