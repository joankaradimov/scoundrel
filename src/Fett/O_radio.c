#include "rs3d_decls.h"

/* o_radio.c: the radio object of a Sweet view (tag RADO): a choice of one among up to 20 lines of text, each
   behind a mark, the check text at the chosen line and the uncheck text at the others. Only the marks take
   the mouse; a click chooses the line and then runs the object's code, where it has any. Scripts set and
   read the chosen line's number through swe_RadioSetVal and swe_RadioGetVal. It registers with LecShare as
   "LECMODULE=swe_radio" and "SCROBJECT=radio". */

/* the codes of the Describe service */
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
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_MASK
#define OBJECT_BORDER_MASK 0xe00
#endif
#ifndef OBJECT_BORDER_SHIFT
#define OBJECT_BORDER_SHIFT 9
#endif
#ifndef OBJECT_FLAG_PRESSED
#define OBJECT_FLAG_PRESSED 0x1000
#endif

/* swe_radio.cur_state */
#ifndef RADIO_STATE_SELECTED
#define RADIO_STATE_SELECTED 0x1
#endif
#ifndef RADIO_STATE_PRESSED
#define RADIO_STATE_PRESSED 0x2
#endif

/* the one value of its own that a radio object has, the number of its checked line, by the names the
   program gives its scripts */
#ifndef OBJECT_SETVAL_value
#define OBJECT_SETVAL_value 0x100
#endif
#ifndef OBJECT_GETVAL_value
#define OBJECT_GETVAL_value 0x100
#endif

/* the entries of swe_radio.line_start and swe_radio.line_length */
#ifndef RADIO_MAX_LINES
#define RADIO_MAX_LINES 20
#endif

/* the properties form's two buttons for the marks, by their item numbers */
#ifndef RADIO_ITEM_SET_CHECK_TEXT
#define RADIO_ITEM_SET_CHECK_TEXT 3
#endif
#ifndef RADIO_ITEM_SET_UNCHECK_TEXT
#define RADIO_ITEM_SET_UNCHECK_TEXT 4
#endif

/* the text service */
#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif
#ifndef TEXT_ALIGN_MIDDLE
#define TEXT_ALIGN_MIDDLE 0x40
#endif

#ifndef SEEK_SET
#define SEEK_SET 0
#endif

#ifndef O_RADIO_FILE
#define O_RADIO_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_radio.c"
#endif

/* Registers the module with LecShare, under "LECMODULE=swe_radio" for its start and stop and under
   "SCROBJECT=radio" for the object's services, and keeps both parameters in globals. Returns 0
   whatever the registrations return. */
int __cdecl swe_RadioRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_radio_lecshare = lecshare;
    swe_radio_module_config = config;
    lecshare->Register("LECMODULE=swe_radio", &swe_radio_lecmodule_interface);
    swe_radio_lecshare->Register("SCROBJECT=radio", &swe_radio_interface);
    return 0;
}

/* Takes both registrations back, the later one first. swe_RadioRegister has to have run. */
void __cdecl swe_RadioUnregister(void)
{
    swe_radio_lecshare->Unregister("SCROBJECT=radio");
    swe_radio_lecshare->Unregister("LECMODULE=swe_radio");
}

/* The module's Startup: nothing to do, returns 0. */
int __cdecl swe_RadioStartup(void)
{
    return 0;
}

/* The module's Shutdown: nothing to do. */
void __cdecl swe_RadioShutdown(void)
{
}

/* Returns the fixed text that a DESCRIBE_ code asks for, "" for any other code. */
char * __cdecl swe_RadioDescribe(int what)
{
    char *text;

    switch (what) {
    case DESCRIBE_NAME:
        text = "Radio";
        break;
    case DESCRIBE_SHORT_DESCRIPTION:
        text = "Radio Screen Object (Short description)";
        break;
    case DESCRIBE_LONG_DESCRIPTION:
        text = "Radio Screen Object (Long description)";
        break;
    case DESCRIBE_TAG:
        text = "RADO";
        break;
    case DESCRIBE_OBJECT_NAME:
        text = "Radio";
        break;
    case DESCRIBE_KEY:
        text = "r";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Allocates a radio object into *object, all zero but for the default colors, border spacing and
   marks ("On" and "Off"). Returns 0, or -1 with *object NULL where there is no memory. */
int __cdecl swe_RadioAlloc(swe_radio **object)
{
    swe_radio *radio;
    int result;

    *object = app_memory->alloc(sizeof(swe_radio), O_RADIO_FILE, 180);
    result = (*object != NULL) - 1;
    if (result == 0) {
        radio = *object;
        memory_fill(*object, 0, sizeof(swe_radio));
        radio->foreground_color = swe_radio_foreground_color;
        radio->background_color = swe_radio_background_color;
        radio->border_color = 0xffffffff;
        radio->border_spacing = 1;
        strcpy(radio->check_text, swe_radio_check_text);
        strcpy(radio->uncheck_text, swe_radio_uncheck_text);
        result = 0;
    }
    return result;
}

/* Frees the object *handle holds, its text first, and sets *handle to NULL. Where *handle is NULL
   already it only prints a message. */
void __cdecl swe_RadioFree(swe_radio **handle)
{
    /* note: the handle is read before the test for a NULL handle, which so comes too late */
    swe_radio *radio = *handle;

    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_RADIO_FILE, 210);
    } else if (radio == NULL) {
        native_printf("%s line %d: Free Null object.", O_RADIO_FILE, 211);
    } else {
        if (radio->text != NULL) {
            if (radio->text != NULL) {
                app_memory->free(radio->text, O_RADIO_FILE, 213);
            }
            radio->text = NULL;
        }
        if (*handle != NULL) {
            app_memory->free(*handle, O_RADIO_FILE, 215);
        }
        *handle = NULL;
    }
}

/* Reads what swe_RadioSave writes from a view file: the flags and the text color, the two marks,
   three lines it ignores (the third is TSTART), and the text up to the TEND line or the file's end.
   It frees the text the object had and allocates the new one, for which it reads those lines twice.
   Returns 0, or -1 with no text where there is no memory for it. */
int __cdecl swe_RadioLoad(void *file, swe_radio *object)
{
    swe_radio *radio = object;
    int length;
    int text_pos;

    if (radio->text != NULL) {
        if (radio->text != NULL) {
            app_memory->free(radio->text, O_RADIO_FILE, 237);
        }
        radio->text = NULL;
    }
    app_file->gets(file, swe_radio_line, 199);
    sscanf(swe_radio_line, "%ld %lx", &radio->radio_flags, &radio->foreground_color);
    app_file->gets(file, swe_radio_line, 79);
    str_CopyLine(radio->check_text, str_SkipTokens(swe_radio_line, 0));
    app_file->gets(file, swe_radio_line, 79);
    str_CopyLine(radio->uncheck_text, str_SkipTokens(swe_radio_line, 0));
    app_file->gets(file, swe_radio_line, 79);
    app_file->gets(file, swe_radio_line, 79);
    app_file->gets(file, swe_radio_line, 199);

    length = 0;
    text_pos = app_file->tell(file);
    while (app_file->gets(file, swe_radio_line, 4999) != NULL) {
        swe_radio_token[0] = '\0';
        sscanf(swe_radio_line, " %s", swe_radio_token);
        if (strcmp("TEND", swe_radio_token) == 0) {
            break;
        }
        length += strlen(swe_radio_line);
    }

    radio->text = app_memory->alloc(length + 1, O_RADIO_FILE, 277);
    if (radio->text != NULL) {
        app_file->seek(file, text_pos, SEEK_SET);
        *radio->text = '\0';
        while (app_file->gets(file, swe_radio_line, 4999) != NULL) {
            swe_radio_token[0] = '\0';
            sscanf(swe_radio_line, " %s", swe_radio_token);
            if (strcmp("TEND", swe_radio_token) == 0) {
                break;
            }
            strcat(radio->text, swe_radio_line);
        }
    } else {
        app_file->gets(file, swe_radio_line, 79);
        native_printf("Can't allocate memory for radio text buffer");
        return -1;
    }
    return 0;
}

/* Writes the object to a view file as swe_RadioLoad reads it, each line but the text's own behind
   indent spaces (fewer than 80) and three more. Returns 0. */
int __cdecl swe_RadioSave(void *file, swe_radio *object, int indent)
{
    swe_radio *radio = object;
    char indent_text[80];
    size_t text_length;
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%s   %ld %lx\n", indent_text, radio->radio_flags,
                     radio->foreground_color);
    app_file->printf(file, "%s   %s\n", indent_text, radio->check_text);
    app_file->printf(file, "%s   %s\n", indent_text, radio->uncheck_text);
    app_file->printf(file, "%s   \n", indent_text);
    app_file->printf(file, "%s   \n", indent_text);
    app_file->printf(file, "%s   TSTART\n", indent_text);
    if (radio->text != NULL) {
        text_length = strlen(radio->text);
        if (text_length != 0) {
            app_file->write(file, radio->text, text_length);
            if (strcmp(radio->text + text_length - strlen("\n"), "\n") != 0) {
                app_file->printf(file, "\n");
            }
        }
    }
    app_file->printf(file, "%s   TEND\n", indent_text);
    return 0;
}

/* Called for the object type before obj_ObjectUpdateLinks goes through the objects: nothing to do. */
void __cdecl swe_RadioBeginUpdateLinks(void)
{
}

/* Called for the object type after obj_ObjectUpdateLinks went through the objects: nothing to do. */
void __cdecl swe_RadioEndUpdateLinks(void)
{
}

/* Called for each object by obj_ObjectUpdateLinks: a radio object has no links. */
void __cdecl swe_RadioUpdateLinks(void *object)
{
}

/* Works out what follows from the object's rectangle, text and marks: where the lines of the text
   start and how long they are, the height of a line and the width of a mark, and the polygon that
   takes the mouse, which covers the marks alone. It also makes the object one that runs its code
   when activated and follows no link, and has it drawn again. flag is not read. */
void __cdecl swe_RadioUpdate(swe_radio *object, int flag)
{
    swe_radio *radio = object;
    int check_size;
    int uncheck_size;
    int text_length;
    int line_start;
    int height;
    int i;

    radio->object.flags &= ~OBJECT_FLAG_LINK;
    radio->object.flags |= OBJECT_FLAG_RUN_CODE;
    radio->object.flags |= OBJECT_FLAG_HITPOLY;

    radio->num_lines = 0;
    check_size = app_text->get_height(TEXT_DEFAULT_FONT, radio->check_text);
    uncheck_size = app_text->get_height(TEXT_DEFAULT_FONT, radio->uncheck_text);
    radio->line_height = check_size > uncheck_size
        ? app_text->get_height(TEXT_DEFAULT_FONT, radio->check_text)
        : app_text->get_height(TEXT_DEFAULT_FONT, radio->uncheck_text);

    if (radio->text != NULL && (text_length = strlen(radio->text)) != 0) {
        /* note: a line counts only where a line end follows it, so a last line without one is
           left out */
        line_start = 0;
        for (i = 0; i < text_length; i++) {
            if (radio->text[i + 1] == '\n' || radio->text[i + 1] == '\r') {
                if (radio->text[i] != '\n' && radio->text[i] != '\r') {
                    radio->line_start[radio->num_lines] = line_start;
                    radio->line_length[radio->num_lines] = i - line_start + 1;
                    radio->num_lines++;
                    height = app_text->get_height_n(TEXT_DEFAULT_FONT, radio->text + line_start,
                                                    i - line_start + 1);
                    if (height > radio->line_height) {
                        radio->line_height = height;
                    }
                    if (radio->num_lines >= RADIO_MAX_LINES) {
                        break;
                    }
                }
                line_start = i + 2;
            }
        }
    } else {
        /* note: the one line keeps the start and length an earlier text gave it */
        radio->num_lines = 1;
        radio->line_height = 12;
    }

    check_size = app_text->get_width(TEXT_DEFAULT_FONT, radio->check_text);
    uncheck_size = app_text->get_width(TEXT_DEFAULT_FONT, radio->uncheck_text);
    radio->mark_width = check_size > uncheck_size
        ? app_text->get_width(TEXT_DEFAULT_FONT, radio->check_text)
        : app_text->get_width(TEXT_DEFAULT_FONT, radio->uncheck_text);

    radio->object.hitpoly[0] = radio->object.rect.x;
    radio->object.hitpoly[1] = radio->object.rect.y;
    radio->object.hitpoly[2] = radio->object.rect.x + radio->mark_width + 14;
    radio->object.hitpoly[3] = radio->object.rect.y;
    radio->object.hitpoly[4] = radio->object.rect.x + radio->mark_width + 14;
    radio->object.hitpoly[5] = radio->object.rect.y + radio->object.rect.height;
    radio->object.hitpoly[6] = radio->object.rect.x;
    radio->object.hitpoly[7] = radio->object.rect.y + radio->object.rect.height;
    radio->drawn = 0;
}

/* Adds the object's rectangle to the dirty rectangles where it has to be drawn again: after a
   change (drawn is 0), where force is not 0, and for a border of the button style when the object
   was selected, deselected, pressed or released since the last call. progress and time are not
   read: a radio object has no animation. */
void __cdecl swe_RadioAnimate(swe_radio *object, int progress, int force, int time)
{
    swe_radio *radio = object;
    uint state;

    state = ((radio->object.flags & OBJECT_FLAG_SELECTED) != 0 ? RADIO_STATE_SELECTED : 0) |
            ((radio->object.flags & OBJECT_FLAG_PRESSED) != 0 ? RADIO_STATE_PRESSED : 0);
    if (radio->drawn == 0 ||
        ((state & (RADIO_STATE_SELECTED | RADIO_STATE_PRESSED)) !=
             (radio->cur_state & (RADIO_STATE_SELECTED | RADIO_STATE_PRESSED)) &&
         (radio->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON) ||
        force != 0) {
        swe_DirtyRectMerge(&radio->object.rect);
        radio->drawn = 1;
    }
    radio->cur_state = state;
}

/* Draws the part of the object that lies in rect: background, border, and each line of the text
   behind its mark. Nothing where rect does not meet the object with its border. color and edit are
   not read. */
void __cdecl swe_RadioDraw(swe_radio *object, bitmap *bitmap, bitmap_clip_rect *rect, int color,
                           int edit)
{
    swe_radio *radio = object;
    bitmap_clip_rect clip;
    char *mark_text;
    char end_char;
    int line;

    /* note: without a rect the clip rectangle is never set; obj_ObjectDraw always gives one */
    if (rect != NULL) {
        clip.x = radio->object.rect.x - radio->object.border_spacing -
                 radio->object.border_thickness;
        clip.y = radio->object.rect.y - radio->object.border_spacing -
                 radio->object.border_thickness;
        clip.width = radio->object.rect.width +
                     (radio->object.border_spacing + radio->object.border_thickness) * 2;
        clip.height = radio->object.rect.height +
                      (radio->object.border_spacing + radio->object.border_thickness) * 2;
        if (rect_intersect(&clip, &clip, rect) != 0) {
            return;
        }
    }

    obj_ObjectDrawBackground(&radio->object, bitmap, &clip, radio->object.rect.x,
                             radio->object.rect.y, radio->object.rect.width,
                             radio->object.rect.height,
                             (radio->object.background_color >> 24) & 0xff);
    obj_ObjectDrawBorder(&radio->object, bitmap, &clip, radio->object.rect.x,
                         radio->object.rect.y, radio->object.rect.width,
                         radio->object.rect.height, (radio->object.border_color >> 24) & 0xff);

    rect = &clip;
    for (line = 0; line < radio->num_lines; line++) {
        if (line == radio->checked_line) {
            mark_text = radio->check_text;
        } else {
            mark_text = radio->uncheck_text;
        }
        app_text->draw(TEXT_DEFAULT_FONT, bitmap, rect, radio->object.rect.x + 7,
                       radio->object.rect.y + line * radio->line_height + 7 +
                           radio->line_height / 2,
                       radio->foreground_color, radio->background_color, TEXT_ALIGN_MIDDLE, NULL,
                       mark_text);

        /* note: swe_RadioUpdate gives an object without a text one line too, and text is NULL
           here then */
        end_char = radio->text[radio->line_start[line] + radio->line_length[line]];
        radio->text[radio->line_start[line] + radio->line_length[line]] = '\0';
        app_text->draw(TEXT_DEFAULT_FONT, bitmap, rect,
                       radio->object.rect.x + radio->mark_width + 14,
                       radio->object.rect.y + line * radio->line_height + 7 +
                           radio->line_height / 2,
                       radio->foreground_color, radio->background_color, TEXT_ALIGN_MIDDLE, NULL,
                       radio->text + radio->line_start[line]);
        radio->text[radio->line_start[line] + radio->line_length[line]] = end_char;
    }
}

/* The object's Modify service: has the user edit the text in a dialog of up to 100 lines, which
   replaces radio->text when the user accepts it, and updates the object either way. */
void __cdecl swe_RadioEditText(swe_radio *object)
{
    swe_radio *radio = object;

    app_gui->dialog.get_edit(NULL, "^f02Edit Text", 100, &radio->text,
                             radio->text != NULL ? radio->text : "");
    swe_RadioUpdate(object, 1);
}

/* Runs the properties form on the object: its pointer, border style, border, colors and marks. The
   form edits copies, which go back into the object only where it returns 0; its two buttons for the
   marks change those in the object at once. Updates the object either way. */
void __cdecl swe_RadioProperties(swe_radio *object)
{
    swe_radio *radio = object;
    int pointer;
    uint border_style;
    int border_thickness;
    int border_spacing;
    uint border_r;
    uint border_g;
    uint border_b;
    uint border_a;
    uint foreground_r;
    uint foreground_g;
    uint foreground_b;
    uint background_r;
    uint background_g;
    uint background_b;
    uint background_a;

    swe_radio_properties_object = radio;
    swe_radio_properties_form.proc = swe_RadioPropertiesProc;

    /* note: the border's thickness, spacing and color are the radio's own members, which
       swe_RadioDraw does not use: it draws the border from those of radio->object */
    pointer = radio->object.pointer;
    border_style = (radio->object.flags & OBJECT_BORDER_MASK) >> OBJECT_BORDER_SHIFT;
    border_thickness = radio->border_thickness;
    border_spacing = radio->border_spacing;
    border_r = radio->border_color & 0xff;
    border_g = (radio->border_color >> 8) & 0xff;
    border_b = (radio->border_color >> 16) & 0xff;
    border_a = (radio->border_color >> 24) & 0xff;
    foreground_r = radio->foreground_color & 0xff;
    foreground_g = (radio->foreground_color >> 8) & 0xff;
    foreground_b = (radio->foreground_color >> 16) & 0xff;
    background_r = radio->background_color & 0xff;
    background_g = (radio->background_color >> 8) & 0xff;
    background_b = (radio->background_color >> 16) & 0xff;
    background_a = (radio->background_color >> 24) & 0xff;

    swe_radio_properties_items[0].value = &pointer;
    swe_radio_properties_items[22].value = &foreground_r;
    swe_radio_properties_items[23].value = &foreground_g;
    swe_radio_properties_items[24].value = &foreground_b;
    swe_radio_properties_items[7].value = &border_style;
    swe_radio_properties_items[8].value = &border_thickness;
    swe_radio_properties_items[9].value = &border_spacing;
    swe_radio_properties_items[10].value = &border_r;
    swe_radio_properties_items[11].value = &border_g;
    swe_radio_properties_items[12].value = &border_b;
    swe_radio_properties_items[13].value = &border_a;
    swe_radio_properties_items[16].value = &background_r;
    swe_radio_properties_items[17].value = &background_g;
    swe_radio_properties_items[18].value = &background_b;
    swe_radio_properties_items[19].value = &background_a;

    if (app_gui->dialog.form(NULL, &swe_radio_properties_form) == 0) {
        radio->object.pointer = pointer;
        radio->border_thickness = border_thickness;
        radio->border_spacing = border_spacing;
        radio->object.flags &= ~OBJECT_BORDER_MASK;
        radio->object.flags |= (border_style << OBJECT_BORDER_SHIFT) & OBJECT_BORDER_MASK;
        radio->foreground_color = (foreground_r & 0xff) | ((foreground_g & 0xff) << 8) |
                                  ((foreground_b & 0xff) << 16) | 0xff000000;
        radio->background_color = (background_r & 0xff) | ((background_g & 0xff) << 8) |
                                  ((background_b & 0xff) << 16) | ((background_a & 0xff) << 24);
        radio->border_color = (border_r & 0xff) | ((border_g & 0xff) << 8) |
                              ((border_b & 0xff) << 16) | ((border_a & 0xff) << 24);
    }
    radio->drawn = 0;
    swe_RadioUpdate(object, 1);
}

/* The properties form's callback: the form's two buttons for the marks each run a text dialog that
   writes into the object being edited. Nothing for any other item. Returns 0. */
int __cdecl swe_RadioPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case RADIO_ITEM_SET_CHECK_TEXT:
        app_gui->dialog.get_string(NULL, "^f02Set Check Text...", 19,
                                   swe_radio_properties_object->check_text,
                                   swe_radio_properties_object->check_text);
        break;
    case RADIO_ITEM_SET_UNCHECK_TEXT:
        app_gui->dialog.get_string(NULL, "^f02Set Uncheck Text...", 19,
                                   swe_radio_properties_object->uncheck_text,
                                   swe_radio_properties_object->uncheck_text);
        break;
    }
    return 0;
}

/* The object's Import service: does nothing. */
void __cdecl swe_RadioImport(void *object)
{
}

/* The object's Export service: does nothing. */
void __cdecl swe_RadioExport(void *object)
{
}

/* The object's Drag service: changes nothing and returns 0. */
int __cdecl swe_RadioDrag(void *object, int handle, int *x, int *y, int width, int height,
                          int begin)
{
    return 0;
}

/* Checks the line at y, a y above or below the object counting as its first or last row; nothing
   where buttons is 0. The rectangle's height is shared out evenly among the lines. Always returns 0,
   on which obj_ObjectActivate goes on to the object's link or code. */
int __cdecl swe_RadioActivate(swe_radio *object, int x, int y, int buttons)
{
    swe_radio *radio = object;
    int line;

    if (buttons != 0) {
        if (y > radio->object.rect.y + radio->object.rect.height - 1) {
            y = radio->object.rect.y + radio->object.rect.height - 1;
        } else if (y < radio->object.rect.y) {
            y = radio->object.rect.y;
        }
        line = (y - radio->object.rect.y) * radio->num_lines / radio->object.rect.height;
        if (line != radio->checked_line) {
            radio->checked_line = line;
            radio->drawn = 0;
        }
    }
    return 0;
}

/* Checks line number value, which is not tested against the number of lines, where what is
   OBJECT_SETVAL_value; ignores any other what. Returns 0. */
int __cdecl swe_RadioSetVal(swe_radio *object, int what, int value, int value2, int value3,
                            int value4)
{
    if (what == OBJECT_SETVAL_value && object->checked_line != value) {
        object->checked_line = value;
        object->drawn = 0;
    }
    return 0;
}

/* Stores the number of the checked line into the int at dst where what is OBJECT_GETVAL_value
   and dst is not NULL; ignores any other what. Returns 0. */
int __cdecl swe_RadioGetVal(swe_radio *object, int what, void *dst, void *dst2, void *dst3,
                            void *dst4)
{
    if (what == OBJECT_GETVAL_value && dst != NULL) {
        *(int *)dst = object->checked_line;
    }
    return 0;
}
