#include "rs3d_decls.h"

/* o_scroll.c: the scroll object of a Sweet view (tag SCRL): a list that shows one field of a text database's
   records, one record a line, with a scroll bar beside it unless SCROLL_NO_BAR is set. A click on a line
   chooses its record, which is drawn hilited unless SCROLL_NO_HILITE is set; scripts set and read the chosen
   record, the top record and the database through swe_ScrollSetVal and swe_ScrollGetVal. Only the texts of
   the lines in view are held. It registers with LecShare as "LECMODULE=swe_scroll" and "SCROBJECT=scroll",
   and object.c calls it through the second, swe_scroll_interface. */

#ifndef O_SCROLL_FILE
#define O_SCROLL_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_scroll.c"
#endif

/* what swe_ScrollDescribe is asked for */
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
#ifndef OBJECT_FLAG_RUN_CODE
#define OBJECT_FLAG_RUN_CODE 0x10
#endif
#ifndef OBJECT_FLAG_ACTIVATE_ON_PRESS
#define OBJECT_FLAG_ACTIVATE_ON_PRESS 0x20
#endif
#ifndef OBJECT_FLAG_PRESSED
#define OBJECT_FLAG_PRESSED 0x1000
#endif
#ifndef OBJECT_BORDER_MASK
#define OBJECT_BORDER_MASK 0xe00
#endif
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_SHIFT
#define OBJECT_BORDER_SHIFT 9
#endif

#ifndef OBJECT_ACTION_CODE
#define OBJECT_ACTION_CODE 2
#endif

/* swe_scroll.scroll_flags */
#ifndef SCROLL_TEXT_RIGHT
#define SCROLL_TEXT_RIGHT 0x1
#endif
#ifndef SCROLL_TEXT_CENTER
#define SCROLL_TEXT_CENTER 0x2
#endif
#ifndef SCROLL_BAR_AT_LEFT
#define SCROLL_BAR_AT_LEFT 0x4
#endif
#ifndef SCROLL_NO_BAR
#define SCROLL_NO_BAR 0x8
#endif
#ifndef SCROLL_NO_HILITE
#define SCROLL_NO_HILITE 0x10
#endif
#ifndef SCROLL_BRIGHTEN /* the chosen record gets the hilite's text color, but no box behind it */
#define SCROLL_BRIGHTEN 0x20
#endif

/* swe_scroll.cur_state */
#ifndef SCROLL_STATE_SELECTED
#define SCROLL_STATE_SELECTED 0x1
#endif
#ifndef SCROLL_STATE_PRESSED
#define SCROLL_STATE_PRESSED 0x2
#endif

#ifndef SCROLL_MAX_LINES /* the entries of swe_scroll.lines */
#define SCROLL_MAX_LINES 500
#endif
#ifndef SCROLL_BAR_WIDTH
#define SCROLL_BAR_WIDTH 15
#endif
#ifndef SCROLL_BAR_SPACE /* what the text loses in width to the scroll bar */
#define SCROLL_BAR_SPACE 20
#endif

/* the choices of the forms, in the order of their lists; the first of each list is 0 */
#ifndef HOTSPOT_BOX
#define HOTSPOT_BOX 0
#endif
#ifndef HOTSPOT_POLY
#define HOTSPOT_POLY 1
#endif
#ifndef HOTSPOT_NONE
#define HOTSPOT_NONE 2
#endif
#ifndef JUSTIFY_LEFT
#define JUSTIFY_LEFT 0
#endif
#ifndef JUSTIFY_CENTER
#define JUSTIFY_CENTER 1
#endif
#ifndef JUSTIFY_RIGHT
#define JUSTIFY_RIGHT 2
#endif
#ifndef SCROLL_BAR_TYPE_LEFT
#define SCROLL_BAR_TYPE_LEFT 1
#endif
#ifndef SCROLL_BAR_TYPE_NONE
#define SCROLL_BAR_TYPE_NONE 2
#endif
#ifndef SCROLL_MODE_NO_HILITE
#define SCROLL_MODE_NO_HILITE 1
#endif
#ifndef SCROLL_MODE_BRIGHTEN
#define SCROLL_MODE_BRIGHTEN 2
#endif

/* the buttons among the items of swe_scroll_properties_form */
#ifndef SCROLL_ITEM_EDIT_CODE
#define SCROLL_ITEM_EDIT_CODE 2
#endif
#ifndef SCROLL_ITEM_APPEARANCE
#define SCROLL_ITEM_APPEARANCE 3
#endif
#ifndef SCROLL_ITEM_ANIMATION
#define SCROLL_ITEM_ANIMATION 4
#endif
#ifndef SCROLL_ITEM_SET_DATABASE
#define SCROLL_ITEM_SET_DATABASE 5
#endif

/* the values swe_ScrollSetVal and swe_ScrollGetVal know, by the names the program gives its scripts */
#ifndef SCROLL_SETVAL_source_database
#define SCROLL_SETVAL_source_database 1
#endif
#ifndef SCROLL_GETVAL_source_database
#define SCROLL_GETVAL_source_database 1
#endif
#ifndef SCROLL_SETVAL_clear
#define SCROLL_SETVAL_clear 2
#endif
#ifndef SCROLL_SETVAL_scroll_y
#define SCROLL_SETVAL_scroll_y 4
#endif
#ifndef SCROLL_GETVAL_scroll_y
#define SCROLL_GETVAL_scroll_y 4
#endif
#ifndef OBJECT_SETVAL_value
#define OBJECT_SETVAL_value 0x100
#endif
#ifndef OBJECT_GETVAL_value
#define OBJECT_GETVAL_value 0x100
#endif

#ifndef GUI_SCROLL_VERTICAL
#define GUI_SCROLL_VERTICAL 0x29
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_SET
#define GUI_MSG_SET 11
#endif
#ifndef GUI_SET_VALUE_MAX
#define GUI_SET_VALUE_MAX 15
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

#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif
#ifndef TEXT_ALIGN_CENTER
#define TEXT_ALIGN_CENTER 0x1
#endif
#ifndef TEXT_ALIGN_RIGHT
#define TEXT_ALIGN_RIGHT 0x2
#endif

#ifndef SEEK_SET
#define SEEK_SET 0
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef CLAMP
#define CLAMP(value, low, high) ((value) > (high) ? (high) : (value) < (low) ? (low) : (value))
#endif

/* The highest record the scroll bar can bring to the top: with it the last record is on the last
   line, or it is 0 where all records fit. */
#define SCROLL_LAST_TOP(scroll) MAX((scroll)->num_records - (scroll)->num_visible, 0)

/* Keeps the service table and the configuration text, and registers the module's interface and its
   screen object type. Returns 0. */
int __cdecl swe_ScrollRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_scroll_lecshare = lecshare;
    swe_scroll_module_config = config;
    lecshare->Register("LECMODULE=swe_scroll", &swe_scroll_lecmodule_interface);
    swe_scroll_lecshare->Register("SCROBJECT=scroll", &swe_scroll_interface);
    return 0;
}

/* Takes both registrations of swe_ScrollRegister back. */
void __cdecl swe_ScrollUnregister(void)
{
    swe_scroll_lecshare->Unregister("SCROBJECT=scroll");
    swe_scroll_lecshare->Unregister("LECMODULE=swe_scroll");
}

/* Does nothing; returns 0. */
int __cdecl swe_ScrollStartup(void)
{
    return 0;
}

/* Does nothing. */
void __cdecl swe_ScrollShutdown(void)
{
}

/* Returns one of the object type's fixed texts: its name, a description, the tag that stands for the
   type in a view file, the name for a new object, or its key; "" for any other what. */
char *__cdecl swe_ScrollDescribe(int what)
{
    char *str;

    switch (what) {
    case DESCRIBE_NAME:
        str = "Scroll";
        break;
    case DESCRIBE_SHORT_DESCRIPTION:
        str = "Scroll Screen Object (Short description)";
        break;
    case DESCRIBE_LONG_DESCRIPTION:
        str = "Scroll Screen Object (Long description)";
        break;
    case DESCRIBE_TAG:
        str = "SCRL";
        break;
    case DESCRIBE_OBJECT_NAME:
        str = "Scroll";
        break;
    case DESCRIBE_KEY:
        str = "s";
        break;
    default:
        str = "";
        break;
    }
    return str;
}

/* Allocates a scroll object into *object, all zero but for borders of 5 pixels, full opacity and the
   hilite's colors, black on white. Returns 0, or -1 with *object NULL where there is no memory. */
int __cdecl swe_ScrollAlloc(swe_scroll **object)
{
    swe_scroll *scroll;
    int result;

    *object = app_memory->alloc(sizeof(swe_scroll), O_SCROLL_FILE, 180);
    result = (*object != NULL) - 1;
    if (result == 0) {
        scroll = *object;
        memory_fill(*object, 0, sizeof(swe_scroll));
        scroll->border_right = 5;
        scroll->border_left = 5;
        scroll->border_bottom = 5;
        scroll->border_top = 5;
        scroll->final_opacity = 0xff;
        scroll->start_opacity = 0xff;
        scroll->hilite_foreground_color = 0xff000000;
        scroll->hilite_background_color = 0xffffffff;
        return 0;
    }
    return result;
}

/* Closes the database of the object *handle holds, frees its scroll bar and the object, and sets
   *handle to NULL. Where *handle is NULL already it only prints a message. */
void __cdecl swe_ScrollFree(swe_scroll **handle)
{
    /* note: the handle is read before the test for a NULL handle, which so comes too late */
    swe_scroll *scroll = *handle;

    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_SCROLL_FILE, 207);
    } else if (scroll == NULL) {
        native_printf("%s line %d: Free Null object.", O_SCROLL_FILE, 208);
    } else {
        /* note: the texts in scroll->lines are not freed */
        if (scroll->database != NULL) {
            dbs_DatabaseClose(scroll->database);
        }
        if (scroll->scrollbar != NULL) {
            app_gui->winobj_free(&scroll->scrollbar);
        }
        if (*handle != NULL) {
            app_memory->free(*handle, O_SCROLL_FILE, 213);
        }
        *handle = NULL;
    }
}

/* Reads what swe_ScrollSave writes from a view file: a line it ignores, the flags, the hilite's
   colors, the borders and the gap between lines, the slide and the opacities, the database's
   directory and file, and the record and the field. Returns 0. */
int __cdecl swe_ScrollLoad(void *file, swe_scroll *object)
{
    swe_scroll *scroll = object;

    app_file->gets(file, swe_scroll_line, 79);
    app_file->gets(file, swe_scroll_line, 199);
    sscanf(swe_scroll_line, "%ld %lx %lx %d %d %d %d %d", &scroll->scroll_flags,
           &scroll->hilite_foreground_color, &scroll->hilite_background_color, &scroll->border_top,
           &scroll->border_bottom, &scroll->border_left, &scroll->border_right, &scroll->line_gap);
    app_file->gets(file, swe_scroll_line, 79);
    sscanf(swe_scroll_line, "%d %d %d %d", &scroll->slide_x, &scroll->slide_y,
           &scroll->start_opacity, &scroll->final_opacity);
    app_file->gets(file, swe_scroll_line, 79);
    str_CopyLine(scroll->database_dir, str_SkipTokens(swe_scroll_line, 0));
    app_file->gets(file, swe_scroll_line, 79);
    str_CopyLine(scroll->database_file, str_SkipTokens(swe_scroll_line, 0));
    app_file->gets(file, swe_scroll_line, 79);
    sscanf(swe_scroll_line, "%d %d", &scroll->record, &scroll->field);
    return 0;
}

/* Writes the tag SCRL and then what swe_ScrollLoad reads to a view file, the tag's line behind indent
   spaces and each other line behind three more. indent has to be below 80. Returns 0. */
int __cdecl swe_ScrollSave(void *file, swe_scroll *object, int indent)
{
    swe_scroll *scroll = object;
    char indent_text[80];
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%sSCRL\n", indent_text);
    app_file->printf(file, "%s   %ld %lx %lx %d %d %d %d %d\n", indent_text, scroll->scroll_flags,
                     scroll->hilite_foreground_color, scroll->hilite_background_color,
                     scroll->border_top, scroll->border_bottom, scroll->border_left,
                     scroll->border_right, scroll->line_gap);
    app_file->printf(file, "%s   %d %d %d %d\n", indent_text, scroll->slide_x, scroll->slide_y,
                     scroll->start_opacity, scroll->final_opacity);
    app_file->printf(file, "%s   %s\n", indent_text, scroll->database_dir);
    app_file->printf(file, "%s   %s\n", indent_text, scroll->database_file);
    app_file->printf(file, "%s   %d %d\n", indent_text, scroll->record, scroll->field);
    return 0;
}

/* Does nothing. */
void __cdecl swe_ScrollBeginUpdateLinks(void)
{
}

/* Does nothing. */
void __cdecl swe_ScrollEndUpdateLinks(void)
{
}

/* Does nothing. */
void __cdecl swe_ScrollUpdateLinks(void *object)
{
}

/* Brings the object up to date after a change of its rectangle, appearance or database: works out the
   text's rectangle and the lines that fit in it, opens the database where it is not open, brings
   top_record into range, reads the lines and makes a new scroll bar in place of the old one, or none
   with SCROLL_NO_BAR. flag is not read. */
void __cdecl swe_ScrollUpdate(swe_scroll *object, int flag)
{
    swe_scroll *scroll = object;
    void *old_scrollbar;
    char font_sample[8];

    scroll->object.flags |= OBJECT_FLAG_ACTIVATE_ON_PRESS;
    scroll->text_rect = scroll->object.rect;
    scroll->text_rect.x += scroll->border_left;
    scroll->text_rect.y += scroll->border_top;
    scroll->text_rect.width -= scroll->border_left + scroll->border_right;
    scroll->text_rect.height -= scroll->border_top + scroll->border_bottom;
    /* note: the inner test never holds; the outer one looks meant for SCROLL_NO_BAR. As it is, the text
       makes room at the right also where there is no bar, and none for a bar at the left, which lies
       over it */
    if ((scroll->scroll_flags & SCROLL_BAR_AT_LEFT) == 0) {
        scroll->text_rect.width -= SCROLL_BAR_SPACE;
        if ((scroll->scroll_flags & SCROLL_BAR_AT_LEFT) != 0) {
            scroll->text_rect.x += SCROLL_BAR_SPACE;
        }
    }

    sprintf(font_sample, "^f%02dABC", scroll->font);
    scroll->line_height = app_text->get_height(TEXT_DEFAULT_FONT, font_sample) + scroll->line_gap;
    scroll->num_visible = scroll->text_rect.height / scroll->line_height;
    scroll->num_visible = CLAMP(scroll->num_visible, 1, SCROLL_MAX_LINES);

    if (scroll->database == NULL) {
        scroll->database = dbs_DatabaseOpen(scroll->database_dir, scroll->database_file);
    }
    if (scroll->database != NULL) {
        scroll->num_records = dbs_RecordCount(scroll->database);
    }
    scroll->top_record = CLAMP(scroll->top_record, 0, SCROLL_LAST_TOP(scroll));
    swe_ScrollLoadLines(scroll);

    old_scrollbar = scroll->scrollbar;
    scroll->scrollbar = NULL;
    if ((scroll->scroll_flags & SCROLL_NO_BAR) == 0) {
        app_gui->create_scroll(&scroll->scrollbar, GUI_SCROLL_VERTICAL, NULL,
                               (scroll->scroll_flags & SCROLL_BAR_AT_LEFT) != 0
                                   ? scroll->object.rect.x + scroll->border_left
                                   : scroll->object.rect.x + scroll->object.rect.width -
                                         scroll->border_right - SCROLL_BAR_WIDTH,
                               scroll->text_rect.y, SCROLL_BAR_WIDTH, scroll->text_rect.height,
                               swe_ScrollScrollProc, scroll, 0, NULL, scroll->top_record,
                               SCROLL_LAST_TOP(scroll), scroll->num_visible,
                               MAX(scroll->num_visible, scroll->num_records), 1);
        if (scroll->scrollbar != NULL) {
            app_gui->winobj_draw(scroll->scrollbar, NULL, 0);
        }
    }
    if (old_scrollbar != NULL) {
        app_gui->winobj_free(&old_scrollbar);
    }
    scroll->drawn = 0;
}

/* Callback of the object's scroll bar; object is the scroll object. For GUI_MSG_ACTION with a new
   value that becomes the top record, the lines are read again and the object's code, where it has
   any to run, is run; a step by an arrow draws a frame before that. While the bar is dragged, or
   where the value is the same, it only runs a frame. Nothing for any other event. Returns 0. */
int __cdecl swe_ScrollScrollProc(void *win, int event, int part, void *object, void *value, int p6,
                                 int p7, int p8)
{
    swe_scroll *scroll;
    swe_object *screen_object;

    if (event == GUI_MSG_ACTION) {
        scroll = object;
        screen_object = object;
        if (part != GUI_ACTION_DRAG && scroll->top_record != (int)value) {
            scroll->top_record = (int)value;
            swe_ScrollLoadLines(scroll);
            scroll->drawn = 0;
            if (part == GUI_ACTION_INC || part == GUI_ACTION_DEC) {
                RunScrollFrame(0);
            }
            if ((screen_object->flags & OBJECT_FLAG_RUN_CODE) != 0 && screen_object->code != 0) {
                app_script->code_run(screen_object->code, 0);
            }
        } else {
            RunScrollFrame(0);
        }
    }
    return 0;
}

/* Frees the texts of the lines and reads those of the records now visible, from top_record on: the
   object's field of each, up to its first line break. Opens the database where it is not open; with
   none there are no lines. */
void __cdecl swe_ScrollLoadLines(swe_scroll *object)
{
    int size = 0;
    int i;
    char *p;

    for (i = 0; i < SCROLL_MAX_LINES; i++) {
        if (object->lines[i] != NULL) {
            if (object->lines[i] != NULL) {
                app_memory->free(object->lines[i], O_SCROLL_FILE, 420);
            }
            object->lines[i] = NULL;
        }
    }

    if (object->database == NULL) {
        object->database = dbs_DatabaseOpen(object->database_dir, object->database_file);
    }
    if (object->database != NULL) {
        for (i = object->top_record;
             i < object->top_record + object->num_visible && i < object->num_records; i++) {
            dbs_RecordSeek(object->database, i, SEEK_SET);
            size = dbs_FieldSize(object->database, object->field);
            object->lines[i - object->top_record] = app_memory->alloc(size + 1, O_SCROLL_FILE, 432);
            if (object->lines[i - object->top_record] != NULL) {
                dbs_FieldGet(object->database, object->lines[i - object->top_record], size,
                             object->field);
                for (p = object->lines[i - object->top_record]; *p != '\0'; p++) {
                    if (*p == '\n' || *p == '\r') {
                        *p = '\0';
                        break;
                    }
                }
            }
        }
    }
}

/* Moves the object to its place and opacity at progress, 0 to 0x10000, of its animation: it slides in
   from slide_x, slide_y beside its place, and goes from start_opacity to final_opacity. Its old and
   new rectangle with the border go to the dirty rectangles where it has to be drawn again: after a
   change (drawn is 0), where place or opacity changed, for a border of the button style where the
   object was selected, deselected, pressed or released since the last call, and where force is not 0.
   time is not read. */
void __cdecl swe_ScrollAnimate(swe_scroll *object, int progress, int force, int time)
{
    swe_scroll *scroll = object;
    uint state;
    uchar opacity;
    int slide_x;
    int slide_y;

    state = ((scroll->object.flags & OBJECT_FLAG_SELECTED) != 0 ? SCROLL_STATE_SELECTED : 0) |
            ((scroll->object.flags & OBJECT_FLAG_PRESSED) != 0 ? SCROLL_STATE_PRESSED : 0);
    opacity = (uchar)(scroll->start_opacity +
                      ((progress * (scroll->final_opacity - scroll->start_opacity)) >> 16));
    slide_x = scroll->slide_x - ((progress * scroll->slide_x) >> 16);
    slide_y = scroll->slide_y - ((progress * scroll->slide_y) >> 16);

    if (scroll->drawn == 0 || slide_x != scroll->cur_slide_x || slide_y != scroll->cur_slide_y ||
        opacity != scroll->cur_opacity ||
        ((state & (SCROLL_STATE_SELECTED | SCROLL_STATE_PRESSED)) !=
             (scroll->cur_state & (SCROLL_STATE_SELECTED | SCROLL_STATE_PRESSED)) &&
         (scroll->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON) ||
        force != 0) {
        swe_DirtyRectAdd(scroll->object.rect.x - scroll->object.border_thickness -
                             scroll->object.border_spacing + scroll->cur_slide_x,
                         scroll->object.rect.y - scroll->object.border_thickness -
                             scroll->object.border_spacing + scroll->cur_slide_y,
                         scroll->object.rect.width + scroll->object.border_thickness +
                             scroll->object.border_spacing + scroll->object.border_thickness +
                             scroll->object.border_spacing,
                         scroll->object.rect.height + scroll->object.border_thickness +
                             scroll->object.border_spacing + scroll->object.border_thickness +
                             scroll->object.border_spacing);
        swe_DirtyRectAdd(scroll->object.rect.x - scroll->object.border_thickness -
                             scroll->object.border_spacing + slide_x,
                         scroll->object.rect.y - scroll->object.border_thickness -
                             scroll->object.border_spacing + slide_y,
                         scroll->object.rect.width + scroll->object.border_thickness +
                             scroll->object.border_spacing + scroll->object.border_thickness +
                             scroll->object.border_spacing,
                         scroll->object.rect.height + scroll->object.border_thickness +
                             scroll->object.border_spacing + scroll->object.border_thickness +
                             scroll->object.border_spacing);
        scroll->drawn = 1;
    }
    scroll->cur_opacity = opacity;
    scroll->cur_state = state;
    scroll->cur_slide_x = slide_x;
    scroll->cur_slide_y = slide_y;
}

/* Draws the part of the object that lies in rect, at the place and opacity of the last
   swe_ScrollAnimate: background, border and the lines, the chosen record's hilited unless
   SCROLL_NO_HILITE is set (the box behind it is always opaque). Then draws the whole scroll bar, which
   neither slides nor fades with the object. Nothing where rect does not meet the object with its
   border. color and edit are not read. */
void __cdecl swe_ScrollDraw(swe_scroll *object, bitmap *bitmap, bitmap_clip_rect *rect, int color,
                            int edit)
{
    swe_scroll *scroll = object;
    bitmap_clip_rect clip;
    int line;
    int draw_y;
    uint fg_color;
    uint bg_color;

    /* note: without a rect the clip rectangle is never set; obj_ObjectDraw always gives one */
    if (rect != NULL) {
        clip.x = scroll->object.rect.x - scroll->object.border_spacing -
                 scroll->object.border_thickness + scroll->cur_slide_x;
        clip.y = scroll->object.rect.y - scroll->object.border_spacing -
                 scroll->object.border_thickness + scroll->cur_slide_y;
        clip.width = scroll->object.rect.width +
                     (scroll->object.border_spacing + scroll->object.border_thickness) * 2;
        clip.height = scroll->object.rect.height +
                      (scroll->object.border_spacing + scroll->object.border_thickness) * 2;
        if (rect_intersect(&clip, &clip, rect) != 0) {
            return;
        }
    }

    obj_ObjectDrawBackground(&scroll->object, bitmap, &clip,
                             scroll->object.rect.x + scroll->cur_slide_x,
                             scroll->object.rect.y + scroll->cur_slide_y,
                             scroll->object.rect.width, scroll->object.rect.height,
                             (scroll->cur_opacity * ((scroll->object.background_color >> 24) & 0xff)) >> 8);
    obj_ObjectDrawBorder(&scroll->object, bitmap, &clip,
                         scroll->object.rect.x + scroll->cur_slide_x,
                         scroll->object.rect.y + scroll->cur_slide_y, scroll->object.rect.width,
                         scroll->object.rect.height,
                         (scroll->cur_opacity * ((scroll->object.border_color >> 24) & 0xff)) >> 8);

    /* the text's rectangle slides with the object while the lines are drawn */
    scroll->text_rect.x += scroll->cur_slide_x;
    scroll->text_rect.y += scroll->cur_slide_y;
    /* note: the result is not tested; where the two do not meet, the lines are gone through all the
       same, with an empty clip rectangle */
    rect_intersect(&clip, &clip, &scroll->text_rect);

    draw_y = scroll->text_rect.y;
    for (line = 0; line < SCROLL_MAX_LINES && scroll->lines[line] != NULL; line++) {
        if (scroll->top_record + line == scroll->record &&
            (scroll->scroll_flags & SCROLL_NO_HILITE) == 0) {
            fg_color = (scroll->hilite_foreground_color & 0xffffff) |
                       ((uint)(uchar)scroll->cur_opacity << 24);
            if ((scroll->scroll_flags & SCROLL_BRIGHTEN) != 0) {
                bg_color = scroll->object.background_color;
            } else {
                bg_color = scroll->hilite_background_color;
                bitmap_fill_rect(bitmap, &clip, scroll->text_rect.x, draw_y, scroll->text_rect.width,
                                 scroll->line_height, bg_color);
            }
        } else {
            fg_color = (scroll->object.foreground_color & 0xffffff) |
                       ((uint)(uchar)scroll->cur_opacity << 24);
            bg_color = scroll->object.background_color;
        }

        /* note: the text gets the object's background color, not bg_color */
        if ((scroll->scroll_flags & SCROLL_TEXT_RIGHT) != 0) {
            app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip,
                           scroll->text_rect.x + scroll->text_rect.width,
                           draw_y + scroll->line_gap / 2, fg_color, scroll->object.background_color,
                           TEXT_ALIGN_RIGHT, NULL, scroll->lines[line]);
        } else if ((scroll->scroll_flags & SCROLL_TEXT_CENTER) != 0) {
            app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip,
                           scroll->text_rect.x + scroll->text_rect.width / 2,
                           draw_y + scroll->line_gap / 2, fg_color, scroll->object.background_color,
                           TEXT_ALIGN_CENTER, NULL, scroll->lines[line]);
        } else {
            app_text->draw(TEXT_DEFAULT_FONT, bitmap, &clip, scroll->text_rect.x,
                           draw_y + scroll->line_gap / 2, fg_color, scroll->object.background_color,
                           0, NULL, scroll->lines[line]);
        }
        draw_y += scroll->line_height;
    }

    scroll->text_rect.x -= scroll->cur_slide_x;
    scroll->text_rect.y -= scroll->cur_slide_y;
    if (scroll->scrollbar != NULL) {
        app_gui->winobj_draw(scroll->scrollbar, NULL, 0);
    }
}

/* Closes the object's database, lets the user choose another one with the record and the field, and
   updates the object, also where the user cancels. */
void __cdecl swe_ScrollModify(swe_scroll *object)
{
    swe_scroll *scroll = object;

    if (scroll->database != NULL) {
        dbs_DatabaseClose(scroll->database);
        scroll->database = NULL;
    }
    swe_DatabaseChoose(scroll->database_dir, scroll->database_file, &scroll->record, &scroll->field);
    swe_ScrollUpdate(object, 1);
}

/* Runs the properties form on the object: its pointer, hotspot, border style, border, colors and final
   opacity. The form edits copies, which go back into the object, and the object is updated, only where
   it returns 0; what its buttons do (swe_ScrollPropertiesProc) stays either way, but for the final
   opacity: a 0 puts this form's copy, taken at the start, over the one the animation form set. */
void __cdecl swe_ScrollProperties(swe_scroll *object)
{
    swe_scroll *scroll = object;
    int pointer;
    int hotspot;
    uint border_style;
    int border_thickness;
    int border_spacing;
    uint border_r;
    uint border_g;
    uint border_b;
    uint border_a;
    uint background_r;
    uint background_g;
    uint background_b;
    uint background_a;
    uint foreground_r;
    uint foreground_g;
    uint foreground_b;
    int opacity;

    swe_scroll_properties_object = scroll;
    swe_scroll_properties_form.proc = swe_ScrollPropertiesProc;

    pointer = scroll->object.pointer;
    hotspot = (scroll->object.flags & OBJECT_FLAG_NO_INPUT) != 0  ? HOTSPOT_NONE
              : (scroll->object.flags & OBJECT_FLAG_HITPOLY) != 0 ? HOTSPOT_POLY
                                                                  : HOTSPOT_BOX;
    border_style = (scroll->object.flags & OBJECT_BORDER_MASK) >> OBJECT_BORDER_SHIFT;
    border_thickness = scroll->object.border_thickness;
    border_spacing = scroll->object.border_spacing;
    border_r = scroll->object.border_color & 0xff;
    border_g = (scroll->object.border_color >> 8) & 0xff;
    border_b = (scroll->object.border_color >> 16) & 0xff;
    border_a = (scroll->object.border_color >> 24) & 0xff;
    background_r = scroll->object.background_color & 0xff;
    background_g = (scroll->object.background_color >> 8) & 0xff;
    background_b = (scroll->object.background_color >> 16) & 0xff;
    background_a = (scroll->object.background_color >> 24) & 0xff;
    foreground_r = scroll->object.foreground_color & 0xff;
    foreground_g = (scroll->object.foreground_color >> 8) & 0xff;
    foreground_b = (scroll->object.foreground_color >> 16) & 0xff;
    opacity = scroll->final_opacity;

    swe_scroll_properties_items[0].value = &pointer;
    swe_scroll_properties_items[1].value = &hotspot;
    swe_scroll_properties_items[8].value = &border_style;
    swe_scroll_properties_items[9].value = &border_thickness;
    swe_scroll_properties_items[10].value = &border_spacing;
    swe_scroll_properties_items[11].value = &border_r;
    swe_scroll_properties_items[12].value = &border_g;
    swe_scroll_properties_items[13].value = &border_b;
    swe_scroll_properties_items[14].value = &border_a;
    swe_scroll_properties_items[17].value = &background_r;
    swe_scroll_properties_items[18].value = &background_g;
    swe_scroll_properties_items[19].value = &background_b;
    swe_scroll_properties_items[20].value = &background_a;
    swe_scroll_properties_items[23].value = &foreground_r;
    swe_scroll_properties_items[24].value = &foreground_g;
    swe_scroll_properties_items[25].value = &foreground_b;
    swe_scroll_properties_items[26].value = &opacity;

    if (app_gui->dialog.form(NULL, &swe_scroll_properties_form) == 0) {
        scroll->object.pointer = pointer;
        scroll->object.flags &= ~(OBJECT_FLAG_NO_INPUT | OBJECT_FLAG_HITPOLY);
        if (hotspot == HOTSPOT_POLY) {
            scroll->object.flags |= OBJECT_FLAG_HITPOLY;
        } else if (hotspot == HOTSPOT_NONE) {
            scroll->object.flags |= OBJECT_FLAG_NO_INPUT;
        }
        scroll->object.flags &= ~OBJECT_BORDER_MASK;
        scroll->object.flags |= (border_style << OBJECT_BORDER_SHIFT) & OBJECT_BORDER_MASK;
        scroll->object.border_thickness = border_thickness;
        scroll->object.border_spacing = border_spacing;
        scroll->object.border_color = (border_r & 0xff) | ((border_g & 0xff) << 8) |
                                      ((border_b & 0xff) << 16) | ((border_a & 0xff) << 24);
        scroll->object.background_color = (background_r & 0xff) | ((background_g & 0xff) << 8) |
                                          ((background_b & 0xff) << 16) |
                                          ((background_a & 0xff) << 24);
        scroll->object.foreground_color = (foreground_r & 0xff) | ((foreground_g & 0xff) << 8) |
                                          ((foreground_b & 0xff) << 16) | 0xff000000;
        scroll->final_opacity = opacity;
        swe_ScrollUpdate(object, 1);
    }
}

/* The properties form's callback: item is the form's item that was used, of which the four buttons act
   on the object being edited: make it run code, which the user then edits (obj_ObjectSetAction, only
   while the object is selected), or run the appearance form, the animation form or the choice of a
   database. Nothing for any other item. bitmap and rect are not read. Returns 0. */
int __cdecl swe_ScrollPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case SCROLL_ITEM_EDIT_CODE:
        obj_ObjectSetAction(OBJECT_ACTION_CODE, &swe_scroll_properties_object->object);
        break;
    case SCROLL_ITEM_APPEARANCE:
        swe_ScrollAppearance(swe_scroll_properties_object);
        break;
    case SCROLL_ITEM_ANIMATION:
        swe_ScrollAnimation(swe_scroll_properties_object);
        break;
    case SCROLL_ITEM_SET_DATABASE:
        swe_ScrollModify(swe_scroll_properties_object);
        break;
    }
    return 0;
}

/* Runs the appearance form on the object: the text's justification, the scroll bar's place, how the
   chosen record is shown, the borders, the gap between lines and the hilite's two colors. The form
   edits copies, which go back into the object only where it returns 0. It does not update the
   object. */
void __cdecl swe_ScrollAppearance(swe_scroll *object)
{
    swe_scroll *scroll = object;
    int justify;
    int scroll_bar_type;
    int mode;
    int border_top;
    int border_bottom;
    int border_left;
    int border_right;
    int line_gap;
    uint hilite_back_r;
    uint hilite_back_g;
    uint hilite_back_b;
    uint hilite_fore_r;
    uint hilite_fore_g;
    uint hilite_fore_b;

    scroll_bar_type = (scroll->scroll_flags & SCROLL_BAR_AT_LEFT) != 0 ? SCROLL_BAR_TYPE_LEFT
                      : (scroll->scroll_flags & SCROLL_NO_BAR) != 0    ? SCROLL_BAR_TYPE_NONE
                                                                       : 0;
    justify = (scroll->scroll_flags & SCROLL_TEXT_RIGHT) != 0    ? JUSTIFY_RIGHT
              : (scroll->scroll_flags & SCROLL_TEXT_CENTER) != 0 ? JUSTIFY_CENTER
                                                                 : JUSTIFY_LEFT;
    mode = (scroll->scroll_flags & SCROLL_BRIGHTEN) != 0    ? SCROLL_MODE_BRIGHTEN
           : (scroll->scroll_flags & SCROLL_NO_HILITE) != 0 ? SCROLL_MODE_NO_HILITE
                                                            : 0;
    border_top = scroll->border_top;
    border_bottom = scroll->border_bottom;
    border_left = scroll->border_left;
    border_right = scroll->border_right;
    line_gap = scroll->line_gap;
    hilite_back_r = scroll->hilite_background_color & 0xff;
    hilite_back_g = (scroll->hilite_background_color >> 8) & 0xff;
    hilite_back_b = (scroll->hilite_background_color >> 16) & 0xff;
    hilite_fore_r = scroll->hilite_foreground_color & 0xff;
    hilite_fore_g = (scroll->hilite_foreground_color >> 8) & 0xff;
    hilite_fore_b = (scroll->hilite_foreground_color >> 16) & 0xff;

    swe_scroll_appearance_items[0].value = &justify;
    swe_scroll_appearance_items[1].value = &scroll_bar_type;
    swe_scroll_appearance_items[2].value = &mode;
    swe_scroll_appearance_items[5].value = &border_top;
    swe_scroll_appearance_items[6].value = &border_bottom;
    swe_scroll_appearance_items[7].value = &border_left;
    swe_scroll_appearance_items[8].value = &border_right;
    swe_scroll_appearance_items[9].value = &line_gap;
    swe_scroll_appearance_items[17].value = &hilite_back_r;
    swe_scroll_appearance_items[18].value = &hilite_back_g;
    swe_scroll_appearance_items[19].value = &hilite_back_b;
    swe_scroll_appearance_items[12].value = &hilite_fore_r;
    swe_scroll_appearance_items[13].value = &hilite_fore_g;
    swe_scroll_appearance_items[14].value = &hilite_fore_b;

    if (app_gui->dialog.form(NULL, &swe_scroll_appearance_form) == 0) {
        scroll->scroll_flags &= ~(SCROLL_TEXT_RIGHT | SCROLL_TEXT_CENTER);
        if (justify == JUSTIFY_CENTER) {
            scroll->scroll_flags |= SCROLL_TEXT_CENTER;
        } else if (justify == JUSTIFY_RIGHT) {
            scroll->scroll_flags |= SCROLL_TEXT_RIGHT;
        }
        scroll->scroll_flags &= ~(SCROLL_BAR_AT_LEFT | SCROLL_NO_BAR);
        if (scroll_bar_type == SCROLL_BAR_TYPE_LEFT) {
            scroll->scroll_flags |= SCROLL_BAR_AT_LEFT;
        } else if (scroll_bar_type == SCROLL_BAR_TYPE_NONE) {
            scroll->scroll_flags |= SCROLL_NO_BAR;
        }
        scroll->scroll_flags &= ~(SCROLL_NO_HILITE | SCROLL_BRIGHTEN);
        if (mode == SCROLL_MODE_NO_HILITE) {
            scroll->scroll_flags |= SCROLL_NO_HILITE;
        } else if (mode == SCROLL_MODE_BRIGHTEN) {
            scroll->scroll_flags |= SCROLL_BRIGHTEN;
        }
        scroll->border_top = border_top;
        scroll->border_bottom = border_bottom;
        scroll->border_left = border_left;
        scroll->border_right = border_right;
        scroll->line_gap = line_gap;
        scroll->hilite_background_color = (hilite_back_r & 0xff) | ((hilite_back_g & 0xff) << 8) |
                                          ((hilite_back_b & 0xff) << 16) | 0xff000000;
        scroll->hilite_foreground_color = (hilite_fore_r & 0xff) | ((hilite_fore_g & 0xff) << 8) |
                                          ((hilite_fore_b & 0xff) << 16) | 0xff000000;
    }
}

/* Runs the animation form on the object: the animation's start, duration and easing, the slide, and the
   opacity at its start and end. The form edits copies, which go back into the object only where it
   returns 0. */
void __cdecl swe_ScrollAnimation(swe_scroll *object)
{
    swe_scroll *scroll = object;
    int anim_start;
    int anim_duration;
    int ease_in;
    int ease_out;
    int slide_x;
    int slide_y;
    int start_opacity;
    int final_opacity;

    anim_start = scroll->object.anim_start;
    anim_duration = scroll->object.anim_duration;
    ease_in = scroll->object.ease_in;
    ease_out = scroll->object.ease_out;
    slide_x = scroll->slide_x;
    slide_y = scroll->slide_y;
    start_opacity = scroll->start_opacity;
    final_opacity = scroll->final_opacity;

    swe_scroll_animation_items[0].value = &anim_start;
    swe_scroll_animation_items[1].value = &anim_duration;
    swe_scroll_animation_items[7].value = &ease_out;
    swe_scroll_animation_items[6].value = &ease_in;
    swe_scroll_animation_items[9].value = &slide_x;
    swe_scroll_animation_items[10].value = &slide_y;
    swe_scroll_animation_items[3].value = &start_opacity;
    swe_scroll_animation_items[4].value = &final_opacity;

    if (app_gui->dialog.form(NULL, &swe_scroll_animation_form) == 0) {
        scroll->object.anim_start = anim_start;
        scroll->object.anim_duration = anim_duration;
        scroll->object.ease_out = ease_out;
        scroll->object.ease_in = ease_in;
        scroll->slide_x = slide_x;
        scroll->slide_y = slide_y;
        scroll->start_opacity = start_opacity;
        scroll->final_opacity = final_opacity;
    }
}

/* Does nothing. */
void __cdecl swe_ScrollImport(void *object)
{
}

/* Does nothing. */
void __cdecl swe_ScrollExport(void *object)
{
}

/* Does nothing; returns 0. */
int __cdecl swe_ScrollDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* Makes the record on the line at x, y the chosen one and has the object drawn again; nothing where
   there is no record. buttons is not read. Always returns 0. */
int __cdecl swe_ScrollActivate(swe_scroll *object, int x, int y, int buttons)
{
    swe_scroll *scroll = object;
    int row;

    if (rect_contains_point(&scroll->text_rect, x, y) != 0) {
        row = (y - scroll->text_rect.y) / scroll->line_height;
        if (row >= 0 && row < scroll->num_visible &&
            scroll->top_record + row < scroll->num_records) {
            scroll->record = scroll->top_record + row;
            scroll->drawn = 0;
        }
    }
    return 0;
}

/* Sets one of the object's own values; ignores any other what. Returns 0.
   OBJECT_SETVAL_value: chooses record p3, brought into -1 (none) to the last one, scrolls until it is
   visible and sets the scroll bar; nothing where p3 is the chosen record already.
   SCROLL_SETVAL_source_database: p3 and p4 are the texts of the database's directory and file, p5 the
   record and p6 the field; updates the object.
   SCROLL_SETVAL_scroll_y: p3 becomes the top record, whatever it is; the scroll bar is not told.
   SCROLL_SETVAL_clear: closes the database, empties its directory and file, sets the record and the
   field to 0 and updates the object. */
int __cdecl swe_ScrollSetVal(swe_scroll *object, int what, int p3, int p4, int p5, int p6)
{
    swe_scroll *scroll = object;
    winobj *scrollbar;
    int old_top;

    switch (what) {
    case OBJECT_SETVAL_value:
        if (scroll->record != p3) {
            old_top = scroll->top_record;
            scroll->record = CLAMP(p3, -1, scroll->num_records - 1);
            if (scroll->record >= 0) {
                scroll->top_record = CLAMP(scroll->top_record,
                                           scroll->record - scroll->num_visible + 1, scroll->record);
            }
            if (old_top != scroll->top_record) {
                swe_ScrollLoadLines(scroll);
            }
            if (scroll->scrollbar != NULL) {
                scrollbar = scroll->scrollbar;
                if (scrollbar->proc != NULL) {
                    scrollbar->proc(scrollbar, GUI_MSG_SET, GUI_SET_VALUE_MAX, NULL,
                                    (void *)scroll->top_record, SCROLL_LAST_TOP(scroll), 0, 0);
                }
            }
            scroll->drawn = 0;
        }
        break;
    case SCROLL_SETVAL_source_database:
        if (strcmp(scroll->database_dir, (char *)p3) != 0 ||
            strcmp(scroll->database_file, (char *)p4) != 0) {
            if (scroll->database != NULL) {
                dbs_DatabaseClose(scroll->database);
                scroll->database = NULL;
            }
            strcpy(scroll->database_dir, (char *)p3);
            strcpy(scroll->database_file, (char *)p4);
        }
        scroll->record = p5;
        scroll->field = p6;
        swe_ScrollUpdate(object, 1);
        break;
    case SCROLL_SETVAL_scroll_y:
        scroll->top_record = p3;
        swe_ScrollLoadLines(scroll);
        scroll->drawn = 0;
        break;
    case SCROLL_SETVAL_clear:
        /* note: num_records keeps its value unless swe_ScrollUpdate can open a database */
        strcpy(scroll->database_dir, "");
        strcpy(scroll->database_file, "");
        scroll->record = 0;
        scroll->field = 0;
        if (scroll->database != NULL) {
            dbs_DatabaseClose(scroll->database);
            scroll->database = NULL;
        }
        swe_ScrollUpdate(object, 1);
        break;
    }
    return 0;
}

/* Gets one of the object's own values; ignores any other what, and stores nothing through a NULL
   pointer. Returns 0.
   OBJECT_GETVAL_value: the chosen record, into the int at p3.
   SCROLL_GETVAL_source_database: the database's directory, into the text at p3, and its file, into
   that at p4.
   SCROLL_GETVAL_scroll_y: the top record, into the int at p3. */
int __cdecl swe_ScrollGetVal(swe_scroll *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    swe_scroll *scroll = object;

    switch (what) {
    case OBJECT_GETVAL_value:
        if (p3 != NULL) {
            *(int *)p3 = object->record;
        }
        break;
    case SCROLL_GETVAL_source_database:
        if (p3 != NULL) {
            strcpy(p3, scroll->database_dir);
        }
        if (p4 != NULL) {
            strcpy(p4, scroll->database_file);
        }
        break;
    case SCROLL_GETVAL_scroll_y:
        if (p3 != NULL) {
            *(int *)p3 = scroll->top_record;
        }
        break;
    }
    return 0;
}
