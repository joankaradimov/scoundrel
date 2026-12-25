#include "rs3d_decls.h"

/* o_field.c: the field object of a Sweet view (tag FELD), a line the user types text into. The typing and
   the text are those of a string widget of INSANE's gui, which the object makes when it is first drawn and
   drops, text and all, at each update; scripts read the text with FIELD_GETVAL_text and cannot set it. The
   program calls it Field, but registers it with LecShare as "LECMODULE=swe_string" and "SCROBJECT=string". */

/* the one value swe_StringGetVal knows, by the name the program gives its scripts */
#ifndef FIELD_GETVAL_text
#define FIELD_GETVAL_text 1
#endif

/* The file name the program's allocation and error calls carry. */
#ifndef O_FIELD_FILE
#define O_FIELD_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_field.c"
#endif
/* what a Describe service is asked for */
#ifndef DESCRIBE_KEY
#define DESCRIBE_KEY 5
#endif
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

/* the type and the messages of the string widget */
#ifndef GUI_TYPE_STRING
#define GUI_TYPE_STRING 0x32
#endif
#ifndef GUI_MSG_ACTION
#define GUI_MSG_ACTION 5
#endif
#ifndef GUI_MSG_GET
#define GUI_MSG_GET 12
#endif
#ifndef GUI_GET_STRING
#define GUI_GET_STRING 24
#endif

/* Registers the module and its screen-object interface with LecShare. */
int __cdecl swe_StringRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_string_lecshare = lecshare;
    swe_string_module_config = config;
    swe_string_lecshare->Register("LECMODULE=swe_string", &swe_string_lecmodule_interface);
    swe_string_lecshare->Register("SCROBJECT=string", &swe_string_interface);
    return 0;
}

/* Takes both registrations back, in reverse order. */
void __cdecl swe_StringUnregister(void)
{
    swe_string_lecshare->Unregister("SCROBJECT=string");
    swe_string_lecshare->Unregister("LECMODULE=swe_string");
}

/* The module has nothing to start. */
int __cdecl swe_StringStartup(void)
{
    return 0;
}

/* The module has nothing to shut down. */
void __cdecl swe_StringShutdown(void)
{
}

/* Returns one of the object type's descriptive strings: name, descriptions, file tag, default name, shortcut. */
char * __cdecl swe_StringDescribe(int what)
{
    switch (what) {
    case DESCRIBE_KEY:
        return "f";
    case DESCRIBE_NAME:
        return "Field";
    case DESCRIBE_SHORT_DESCRIPTION:
        return "Field Screen Object (Short description)";
    case DESCRIBE_LONG_DESCRIPTION:
        return "Field Screen Object (Long description)";
    case DESCRIBE_TAG:
        return "FELD";
    case DESCRIBE_OBJECT_NAME:
        return "Field";
    default:
        return "";
    }
}

/* Allocates a zeroed field object with room for 20 characters; returns 0, or -1 without memory. */
int __cdecl swe_StringAlloc(void **object)
{
    swe_string *field;
    int result;

    *object = app_memory->alloc(sizeof(swe_string), O_FIELD_FILE, 170);
    result = (*object != NULL) - 1;
    if (result == 0) {
        field = *object;
        memory_fill(*object, 0, sizeof(swe_string));
        field->max_character_count = 20;
        return 0;
    }
    return result;
}

/* Frees the object's widget and the object, and clears the caller's pointer. */
void __cdecl swe_StringFree(void **handle)
{
    swe_string *field = *handle;   /* note: read before handle itself is checked */

    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_FIELD_FILE, 191);
    } else if (field == NULL) {
        native_printf("%s line %d: Free Null object.", O_FIELD_FILE, 192);
    } else {
        if (field->widget != NULL) {
            app_gui->winobj_free(&field->widget);
        }
        if (*handle != NULL) {
            app_memory->free(*handle, O_FIELD_FILE, 196);
        }
        *handle = NULL;
    }
}

/* Reads the object's own lines from a view file: only the second of the four holds values. */
int __cdecl swe_StringLoad(void *file, void *object)
{
    swe_string *field = object;

    app_file->gets(file, swe_string_line, 199);
    app_file->gets(file, swe_string_line, 199);
    sscanf(swe_string_line, "%lx %d %d", &field->field_flags, &field->max_character_count, &field->file_value);
    app_file->gets(file, swe_string_line, 79);
    app_file->gets(file, swe_string_line, 79);
    return 0;
}

/* Writes the four lines swe_StringLoad reads, each indented by the given number of spaces. */
int __cdecl swe_StringSave(void *file, void *object, int indent)
{
    swe_string *field = object;
    char indent_text[80];
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%sFELD\n", indent_text);
    app_file->printf(file, "%s   %lx %d %d\n", indent_text, field->field_flags, field->max_character_count,
                     field->file_value);
    app_file->printf(file, "%s   \n", indent_text);
    app_file->printf(file, "%s   \n", indent_text);
    return 0;
}

/* The object type has no links to update. */
void __cdecl swe_StringBeginUpdateLinks(void)
{
}

/* The object type has no links to update. */
void __cdecl swe_StringEndUpdateLinks(void)
{
}

/* The object has no links to update. */
void __cdecl swe_StringUpdateLinks(void *object)
{
}

/* Drops the widget, so that the next draw makes it again with the object's current rectangle and character count;
   what was typed into it is lost. */
void __cdecl swe_StringUpdate(void *object, int flag)
{
    swe_string *field = object;

    if (field->widget != NULL) {
        app_gui->winobj_free(&field->widget);
    }
    field->drawn = 0;
}

/* Adds the object's rectangle to the dirty rectangles once after `drawn` was cleared, as swe_StringUpdate does;
   progress, force and time are not read. */
void __cdecl swe_StringAnimate(void *object, int progress, int force, int time)
{
    swe_string *field = object;

    if (field->drawn == 0) {
        swe_DirtyRectMerge(&field->object.rect);
        field->drawn = 1;
    }
}

/* Draws the object's widget, into the widget's own bitmap, when the dirty rectangle touches the object or rect is NULL.
   Where there is no widget it is made first, 5 pixels inside the object's rectangle and with no text, but only for an
   object more than 20 pixels wide and high. bitmap, color and edit are not read. */
void __cdecl swe_StringDraw(void *object, bitmap *bitmap, bitmap_clip_rect *rect, int color, int edit)
{
    swe_string *field = object;
    bitmap_clip_rect clip;

    if (rect != NULL && rect_intersect(&clip, &field->object.rect, rect) != 0) {
        return;
    }
    if (field->widget == NULL) {
        if (field->object.rect.width > 20 && field->object.rect.height > 20) {
            app_gui->create_string(&field->widget, GUI_TYPE_STRING, NULL, field->object.rect.x + 5,
                                   field->object.rect.y + 5, field->object.rect.width - 10,
                                   field->object.rect.height - 10, swe_StringWidgetProc, field, 0, NULL, "",
                                   field->max_character_count);
        }
        if (field->widget != NULL) {
            app_gui->winobj_draw(field->widget, NULL, 0);
        }
    } else if (field->widget != NULL) {   /* note: always true here */
        /* note: clip is not set where rect is NULL; and it is in the coordinates of the object's rectangle, while
           winobj_draw takes one in those of the widget's own bitmap */
        app_gui->winobj_draw(field->widget, &clip, 0);
    }
}

/* The widget's callback: on GUI_MSG_ACTION the object's rectangle is to be marked for drawing again. Returns 0.
   note: the string widget does not send that message; it reports a changed text with GUI_MSG_CHANGED (7) */
int __cdecl swe_StringWidgetProc(void *win, int event, int code, void *object, void *p5, int p6, int p7, int p8)
{
    if (event == GUI_MSG_ACTION) {
        swe_string *field = object;

        field->drawn = 0;
    }
    return 0;
}

/* The editor's Modify command: drops the widget, which the next draw makes again. */
void __cdecl swe_StringModify(void *object)
{
    swe_StringUpdate(object, 1);
}

/* The editor's Properties command: asks for the maximum character count, 1 to 50. */
void __cdecl swe_StringProperties(void *object)
{
    swe_string *field = object;
    int max_character_count = field->max_character_count;

    if (app_gui->dialog.get_values(NULL, "Field Properties", 1, "Max character count", &max_character_count, 1, 50)
        == 0) {
        field->max_character_count = max_character_count;
        swe_StringUpdate(field, 1);
    }
}

/* The object type imports nothing. */
void __cdecl swe_StringImport(void *object)
{
}

/* The object type exports nothing. */
void __cdecl swe_StringExport(void *object)
{
}

/* Does nothing; the 0 it returns has obj_ObjectDrag move or resize the object itself. */
int __cdecl swe_StringDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* Does nothing; after the 0 it returns obj_ObjectActivate goes on to the object's link or code. */
int __cdecl swe_StringActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* Sets nothing, whatever `what` is, and returns 0.
   note: the program gives its scripts a FIELD_SETVAL_text (1) too, which so has no effect */
int __cdecl swe_StringSetVal(void *object, int what, int p3, int p4, int p5, int p6)
{
    return 0;
}

/* FIELD_GETVAL_text: has the widget copy the field's text to p3, which needs room for max_character_count characters
   and the end; nothing is stored while there is no widget. Always returns 0. */
int __cdecl swe_StringGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    swe_string *field = object;

    switch (what) {
    case FIELD_GETVAL_text:
        if (p3 != NULL && field->widget != NULL) {
            winobj *widget = field->widget;

            if (widget->proc != NULL) {
                widget->proc(widget, GUI_MSG_GET, GUI_GET_STRING, NULL, p3, 0, 0, 0);
            }
        }
        break;
    }
    return 0;
}
