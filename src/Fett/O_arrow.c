#include "rs3d_decls.h"

/* o_arrow.c: the arrow object of a Sweet view (tag ARRW): a line one pixel wide along one side of the
   object's rectangle, or along two that meet in a corner, with or without a head. Which sides, and in which
   direction, comes from its body type by swe_arrow_body_type_flags. With an animation mode set, the line
   grows along its way with the object's animation. It has no values of its own for scripts to set or read.
   It registers with LecShare as "LECMODULE=swe_arrow" and "SCROBJECT=arrow". */

/* the animation mode in the low bits of swe_arrow.arrow_flags, as the animation form's choices
   "None" (0), "Forward" and "Backward" name it */
#ifndef ARROW_MODE_MASK
#define ARROW_MODE_MASK 0x3
#endif
#ifndef ARROW_MODE_FORWARD
#define ARROW_MODE_FORWARD 1
#endif
#ifndef ARROW_MODE_BACKWARD
#define ARROW_MODE_BACKWARD 2
#endif

/* swe_arrow.head_type, as the properties form's choices "None" (0) and "Standard" name it */
#ifndef ARROW_HEAD_STANDARD
#define ARROW_HEAD_STANDARD 1
#endif

/* swe_arrow_body_type_flags: the side of the rectangle the column and the row lie on, with the
   direction each is drawn in, and which of the two is drawn first */
#ifndef ARROW_LEFT_COLUMN_UP
#define ARROW_LEFT_COLUMN_UP 0x1
#endif
#ifndef ARROW_LEFT_COLUMN_DOWN
#define ARROW_LEFT_COLUMN_DOWN 0x2
#endif
#ifndef ARROW_RIGHT_COLUMN_UP
#define ARROW_RIGHT_COLUMN_UP 0x4
#endif
#ifndef ARROW_RIGHT_COLUMN_DOWN
#define ARROW_RIGHT_COLUMN_DOWN 0x8
#endif
#ifndef ARROW_TOP_ROW_LEFTWARD
#define ARROW_TOP_ROW_LEFTWARD 0x10
#endif
#ifndef ARROW_TOP_ROW_RIGHTWARD
#define ARROW_TOP_ROW_RIGHTWARD 0x20
#endif
#ifndef ARROW_BOTTOM_ROW_LEFTWARD
#define ARROW_BOTTOM_ROW_LEFTWARD 0x40
#endif
#ifndef ARROW_BOTTOM_ROW_RIGHTWARD
#define ARROW_BOTTOM_ROW_RIGHTWARD 0x80
#endif
#ifndef ARROW_COLUMN_FIRST
#define ARROW_COLUMN_FIRST 0x100
#endif
#ifndef ARROW_ROW_FIRST
#define ARROW_ROW_FIRST 0x200
#endif
#ifndef ARROW_COLUMN_SECOND
#define ARROW_COLUMN_SECOND 0x400
#endif
#ifndef ARROW_ROW_SECOND
#define ARROW_ROW_SECOND 0x800
#endif

/* swe_object.flags: outside editing the mouse passes over the object (obj_ObjectHitTest,
   obj_ObjectHandleInput) */
#ifndef OBJECT_FLAG_NO_INPUT
#define OBJECT_FLAG_NO_INPUT 0x1
#endif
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

/* Register slot of the swe_arrow LecShare module: keeps the service table and the configuration
   string, and registers the module's interface and its screen object's. Returns 0. */
int __cdecl swe_ArrowRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_arrow_lecshare = lecshare;
    swe_arrow_module_config = config;
    lecshare->Register("LECMODULE=swe_arrow", &swe_arrow_lecmodule_interface);
    swe_arrow_lecshare->Register("SCROBJECT=arrow", &swe_arrow_interface);
    return 0;
}

/* Unregister slot of the swe_arrow LecShare module: takes back what swe_ArrowRegister registered,
   in the opposite order. */
void __cdecl swe_ArrowUnregister(void)
{
    swe_arrow_lecshare->Unregister("SCROBJECT=arrow");
    swe_arrow_lecshare->Unregister("LECMODULE=swe_arrow");
}

/* Startup slot of the swe_arrow LecShare module: nothing to do, returns 0. */
int __cdecl swe_ArrowStartup(void)
{
    return 0;
}

/* Shutdown slot of the swe_arrow LecShare module: nothing to do. */
void __cdecl swe_ArrowShutdown(void)
{
}

/* Returns one of the object type's strings: 0 its name, 1 and 2 a short and a long description,
   3 the token that marks it in a view file, 4 the name a new object gets, 5 the key that picks it in
   the editor's list of types; an empty string for any other number. */
char *__cdecl swe_ArrowDescribe(int what)
{
    switch (what) {
    case DESCRIBE_KEY:
        return "a";
    case DESCRIBE_NAME:
        return "Arrow";
    case DESCRIBE_SHORT_DESCRIPTION:
        return "Arrow Screen Object (Short description)";
    case DESCRIBE_LONG_DESCRIPTION:
        return "Arrow Screen Object (Long description)";
    case DESCRIBE_TAG:
        return "ARRW";
    case DESCRIBE_OBJECT_NAME:
        return "Arrow";
    default:
        return "";
    }
}

/* Allocates an arrow into *object and clears it, then gives it a white colour, OBJECT_FLAG_NO_INPUT, both
   opacities at 255 and the standard head. Returns 0, or -1 where the memory cannot be allocated. */
int __cdecl swe_ArrowAlloc(void **object)
{
    swe_arrow *arrow;
    int result;

    *object = app_memory->alloc(sizeof(swe_arrow), "D:\\Scoundrel\\Code\\Fett\\source\\O_arrow.c", 175);
    result = *object != NULL ? 0 : -1;
    if (result != 0) {
        return result;
    }

    arrow = *object;
    memory_fill(*object, 0, sizeof(swe_arrow));
    arrow->object.foreground_color = 0xffffffff;
    arrow->object.flags |= OBJECT_FLAG_NO_INPUT;
    arrow->final_opacity = 255;
    arrow->start_opacity = 255;
    arrow->head_type = ARROW_HEAD_STANDARD;
    return 0;
}

/* Frees the arrow *handle holds and clears *handle; prints a message instead where *handle is null. */
void __cdecl swe_ArrowFree(void **handle)
{
    swe_arrow *arrow = *handle; /* note: read before handle itself is checked, so a null handle faults here */

    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", "D:\\Scoundrel\\Code\\Fett\\source\\O_arrow.c", 202);
    } else if (arrow == NULL) {
        native_printf("%s line %d: Free Null object.", "D:\\Scoundrel\\Code\\Fett\\source\\O_arrow.c", 203);
    } else {
        if (*handle != NULL) {
            app_memory->free(*handle, "D:\\Scoundrel\\Code\\Fett\\source\\O_arrow.c", 205);
        }
        *handle = NULL;
    }
}

/* Reads the arrow's own four lines of a view file, as swe_ArrowSave writes them: a token, which is
   not checked, the flags with the head and body types, the two opacities, and a last line that is
   skipped. Always returns 0. */
int __cdecl swe_ArrowLoad(void *file, void *object)
{
    swe_arrow *arrow = object;

    app_file->gets(file, swe_arrow_line, 79);
    app_file->gets(file, swe_arrow_line, 199);
    sscanf(swe_arrow_line, "%ld %d %d", &arrow->arrow_flags, &arrow->head_type, &arrow->body_type);
    app_file->gets(file, swe_arrow_line, 79);
    sscanf(swe_arrow_line, "%d %d", &arrow->start_opacity, &arrow->final_opacity);
    app_file->gets(file, swe_arrow_line, 79);
    return 0;
}

/* Writes the arrow's own four lines to a view file, each behind `indent` spaces. Always returns 0. */
int __cdecl swe_ArrowSave(void *file, void *object, int indent)
{
    swe_arrow *arrow = object;
    char indent_text[80];
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    /* note: "AROW" here, where swe_ArrowDescribe calls the type "ARRW"; swe_ArrowLoad skips it */
    app_file->printf(file, "%sAROW\n", indent_text);
    app_file->printf(file, "%s   %ld %d %d\n", indent_text, arrow->arrow_flags, arrow->head_type,
                     arrow->body_type);
    app_file->printf(file, "%s   %d %d\n", indent_text, arrow->start_opacity, arrow->final_opacity);
    app_file->printf(file, "%s   0\n", indent_text);
    return 0;
}

/* BeginUpdateLinks slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowBeginUpdateLinks(void)
{
}

/* EndUpdateLinks slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowEndUpdateLinks(void)
{
}

/* UpdateLinks slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowUpdateLinks(void *object)
{
}

/* Update slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowUpdate(void *object, int flag)
{
}

/* Works out how much of the arrow's line is drawn, in pixels along the column and the row its body
   type has: all of it with no animation mode, else the part `progress` gives, where 0x10000 is the
   whole. Adds the arrow's rectangle to the dirty rectangles where that length changed, the arrow was
   not drawn yet, or `force` is set. */
void __cdecl swe_ArrowAnimate(void *object, int progress, int force, int time)
{
    swe_arrow *arrow = object;
    short type_flags = swe_arrow_body_type_flags[arrow->body_type];
    int length = 0;

    if ((type_flags & (ARROW_COLUMN_FIRST | ARROW_COLUMN_SECOND)) != 0) {
        length += arrow->object.rect.height - 4;
    }
    if ((type_flags & (ARROW_ROW_FIRST | ARROW_ROW_SECOND)) != 0) {
        length += arrow->object.rect.width - 4;
    }
    if ((arrow->arrow_flags & ARROW_MODE_MASK) != 0) {
        length = (length * progress) >> 16;
    }
    if (force != 0 || arrow->drawn == 0 || length != arrow->cur_length) {
        swe_DirtyRectMerge(&arrow->object.rect);
    }
    arrow->drawn = 1;
    arrow->cur_length = length;
}

/* Draws the arrow into the bitmap in its foreground colour, as far as the length swe_ArrowAnimate
   left: a line one pixel wide along one side of its rectangle, or along two that meet in a corner,
   and, unless its head type is None, the head at the end the line has reached. In backward mode the
   line grows from the arrow's point to its tail, and the head stands at the point as soon as there is
   any line. Nothing is clipped to `rect`; it, `color` and `edit` are not read. */
void __cdecl swe_ArrowDraw(void *object, bitmap *bitmap, bitmap_clip_rect *rect, int color, int edit)
{
    swe_arrow *arrow = object;
    short type_flags = swe_arrow_body_type_flags[arrow->body_type];
    int column_length;
    int row_length;

    column_length = (type_flags & ARROW_COLUMN_FIRST) != 0    ? arrow->cur_length
                    : (type_flags & ARROW_COLUMN_SECOND) != 0 ? arrow->cur_length - (arrow->object.rect.width - 4)
                                                              : 0;
    column_length = column_length > arrow->object.rect.height - 4 ? arrow->object.rect.height - 4
                    : column_length < 0                      ? 0
                                                             : column_length;
    row_length = (type_flags & ARROW_ROW_FIRST) != 0    ? arrow->cur_length
                 : (type_flags & ARROW_ROW_SECOND) != 0 ? arrow->cur_length - (arrow->object.rect.height - 4)
                                                        : 0;
    row_length = row_length > arrow->object.rect.width - 4 ? arrow->object.rect.width - 4
                 : row_length < 0                     ? 0
                                                      : row_length;

    if (arrow->head_type != 0) {
        if ((arrow->arrow_flags & ARROW_MODE_MASK) == ARROW_MODE_BACKWARD) {
            column_length = (type_flags & (ARROW_COLUMN_FIRST | ARROW_COLUMN_SECOND)) != 0 && arrow->cur_length != 0
                                ? arrow->object.rect.height - 4
                                : 0;
            row_length = (type_flags & (ARROW_ROW_FIRST | ARROW_ROW_SECOND)) != 0 && arrow->cur_length != 0
                             ? arrow->object.rect.width - 4
                             : 0;
        }

        /* the head at the row's end, where the line has not turned into the column */
        if (row_length != 0 && (column_length == 0 || (type_flags & ARROW_ROW_SECOND) != 0)) {
            if ((type_flags & ARROW_BOTTOM_ROW_RIGHTWARD) != 0) {
                bitmap_fill_column(
                    bitmap, NULL,
                    row_length - (arrow->object.rect.width - 4) + arrow->object.rect.x + arrow->object.rect.width - 5,
                    arrow->object.rect.y + arrow->object.rect.height - 5, 5, arrow->object.foreground_color);
                bitmap_fill_column(
                    bitmap, NULL,
                    row_length - (arrow->object.rect.width - 4) + arrow->object.rect.x + arrow->object.rect.width - 4,
                    arrow->object.rect.y + arrow->object.rect.height - 4, 3, arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_TOP_ROW_RIGHTWARD) != 0) {
                bitmap_fill_column(bitmap, NULL,
                                   row_length - (arrow->object.rect.width - 4) + arrow->object.rect.x
                                       + arrow->object.rect.width - 5,
                                   arrow->object.rect.y, 5, arrow->object.foreground_color);
                bitmap_fill_column(bitmap, NULL,
                                   row_length - (arrow->object.rect.width - 4) + arrow->object.rect.x
                                       + arrow->object.rect.width - 4,
                                   arrow->object.rect.y + 1, 3, arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_BOTTOM_ROW_LEFTWARD) != 0) {
                bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 4 - row_length + arrow->object.rect.width - 4,
                                   arrow->object.rect.y + arrow->object.rect.height - 5, 5,
                                   arrow->object.foreground_color);
                bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 3 - row_length + arrow->object.rect.width - 4,
                                   arrow->object.rect.y + arrow->object.rect.height - 4, 3,
                                   arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_TOP_ROW_LEFTWARD) != 0) {
                bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 4 - row_length + arrow->object.rect.width - 4,
                                   arrow->object.rect.y, 5, arrow->object.foreground_color);
                bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 3 - row_length + arrow->object.rect.width - 4,
                                   arrow->object.rect.y + 1, 3, arrow->object.foreground_color);
            }
        }

        /* the head at the column's end, where the line has not turned into the row */
        if (column_length != 0 && (row_length == 0 || (type_flags & ARROW_COLUMN_SECOND) != 0)) {
            if ((type_flags & ARROW_LEFT_COLUMN_UP) != 0) {
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x,
                                arrow->object.rect.y + 4 - column_length + arrow->object.rect.height - 4, 5,
                                arrow->object.foreground_color);
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + 1,
                                arrow->object.rect.y + 3 - column_length + arrow->object.rect.height - 4, 3,
                                arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_RIGHT_COLUMN_UP) != 0) {
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 5,
                                arrow->object.rect.y + 4 - column_length + arrow->object.rect.height - 4, 5,
                                arrow->object.foreground_color);
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 4,
                                arrow->object.rect.y + 3 - column_length + arrow->object.rect.height - 4, 3,
                                arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_LEFT_COLUMN_DOWN) != 0) {
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x,
                                arrow->object.rect.y + arrow->object.rect.height + column_length - 5
                                    - (arrow->object.rect.height - 4),
                                5, arrow->object.foreground_color);
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + 1,
                                arrow->object.rect.y + arrow->object.rect.height + column_length - 4
                                    - (arrow->object.rect.height - 4),
                                3, arrow->object.foreground_color);
            }
            if ((type_flags & ARROW_RIGHT_COLUMN_DOWN) != 0) {
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 5,
                                arrow->object.rect.y + arrow->object.rect.height + column_length - 5
                                    - (arrow->object.rect.height - 4),
                                5, arrow->object.foreground_color);
                bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 4,
                                arrow->object.rect.y + arrow->object.rect.height + column_length - 4
                                    - (arrow->object.rect.height - 4),
                                3, arrow->object.foreground_color);
            }
        }
    }

    /* backward: the same line drawn from its other end, each direction and the order turned round */
    if ((arrow->arrow_flags & ARROW_MODE_MASK) == ARROW_MODE_BACKWARD) {
        if ((type_flags & (ARROW_LEFT_COLUMN_UP | ARROW_LEFT_COLUMN_DOWN)) != 0) {
            type_flags ^= ARROW_LEFT_COLUMN_UP | ARROW_LEFT_COLUMN_DOWN;
        }
        if ((type_flags & (ARROW_RIGHT_COLUMN_UP | ARROW_RIGHT_COLUMN_DOWN)) != 0) {
            type_flags ^= ARROW_RIGHT_COLUMN_UP | ARROW_RIGHT_COLUMN_DOWN;
        }
        if ((type_flags & (ARROW_TOP_ROW_LEFTWARD | ARROW_TOP_ROW_RIGHTWARD)) != 0) {
            type_flags ^= ARROW_TOP_ROW_LEFTWARD | ARROW_TOP_ROW_RIGHTWARD;
        }
        if ((type_flags & (ARROW_BOTTOM_ROW_LEFTWARD | ARROW_BOTTOM_ROW_RIGHTWARD)) != 0) {
            type_flags ^= ARROW_BOTTOM_ROW_LEFTWARD | ARROW_BOTTOM_ROW_RIGHTWARD;
        }
        if ((type_flags & (ARROW_COLUMN_SECOND | ARROW_ROW_SECOND)) != 0) {
            type_flags ^= ARROW_COLUMN_FIRST | ARROW_ROW_FIRST | ARROW_COLUMN_SECOND | ARROW_ROW_SECOND;
        }

        column_length = (type_flags & ARROW_COLUMN_FIRST) != 0    ? arrow->cur_length
                        : (type_flags & ARROW_COLUMN_SECOND) != 0 ? arrow->cur_length - (arrow->object.rect.width - 4)
                                                                  : 0;
        column_length = column_length > arrow->object.rect.height - 4 ? arrow->object.rect.height - 4
                        : column_length < 0                      ? 0
                                                                 : column_length;
        row_length = (type_flags & ARROW_ROW_FIRST) != 0    ? arrow->cur_length
                     : (type_flags & ARROW_ROW_SECOND) != 0 ? arrow->cur_length - (arrow->object.rect.height - 4)
                                                            : 0;
        row_length = row_length > arrow->object.rect.width - 4 ? arrow->object.rect.width - 4
                     : row_length < 0                     ? 0
                                                          : row_length;
    }

    if (column_length != 0) {
        if ((type_flags & ARROW_LEFT_COLUMN_DOWN) != 0) {
            bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 2, arrow->object.rect.y + 2, column_length,
                               arrow->object.foreground_color);
        } else if ((type_flags & ARROW_LEFT_COLUMN_UP) != 0) {
            bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + 2,
                               arrow->object.rect.y + arrow->object.rect.height - 2 - column_length, column_length,
                               arrow->object.foreground_color);
        } else if ((type_flags & ARROW_RIGHT_COLUMN_DOWN) != 0) {
            bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 3,
                               arrow->object.rect.y + 2, column_length, arrow->object.foreground_color);
        } else if ((type_flags & ARROW_RIGHT_COLUMN_UP) != 0) {
            bitmap_fill_column(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 3,
                               arrow->object.rect.y + arrow->object.rect.height - 2 - column_length, column_length,
                               arrow->object.foreground_color);
        }
    }
    if (row_length != 0) {
        if ((type_flags & ARROW_TOP_ROW_RIGHTWARD) != 0) {
            bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + 2, arrow->object.rect.y + 2, row_length,
                            arrow->object.foreground_color);
        } else if ((type_flags & ARROW_TOP_ROW_LEFTWARD) != 0) {
            bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 2 - row_length,
                            arrow->object.rect.y + 2, row_length, arrow->object.foreground_color);
        } else if ((type_flags & ARROW_BOTTOM_ROW_RIGHTWARD) != 0) {
            bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + 2,
                            arrow->object.rect.y + arrow->object.rect.height - 3, row_length,
                            arrow->object.foreground_color);
        } else if ((type_flags & ARROW_BOTTOM_ROW_LEFTWARD) != 0) {
            bitmap_fill_row(bitmap, NULL, arrow->object.rect.x + arrow->object.rect.width - 2 - row_length,
                            arrow->object.rect.y + arrow->object.rect.height - 3, row_length,
                            arrow->object.foreground_color);
        }
    }
}

/* Modify slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowModify(void *object)
{
}

/* Edits the arrow's body type, head type and colour with the "Arrow Properties" form, and stores them
   when the form is confirmed (it returns 0), not when it is cancelled. The form's Animation button
   works on the arrow through swe_arrow_properties_object. */
void __cdecl swe_ArrowProperties(void *object)
{
    swe_arrow *arrow = object;
    uint color_r;
    uint color_g;
    uint color_b;
    uint background_r;
    uint background_g;
    uint background_b;
    int body_type;
    int head_type;

    swe_arrow_properties_object = arrow;
    swe_arrow_properties_form.proc = swe_ArrowPropertiesProc;

    color_r = arrow->object.foreground_color & 0xff;
    color_g = (arrow->object.foreground_color >> 8) & 0xff;
    color_b = (arrow->object.foreground_color >> 16) & 0xff;
    /* note: the background colour is taken apart, but the form has no item for it */
    background_r = arrow->object.background_color & 0xff;
    background_g = (arrow->object.background_color >> 8) & 0xff;
    background_b = (arrow->object.background_color >> 16) & 0xff;
    body_type = arrow->body_type;
    head_type = arrow->head_type;

    swe_arrow_properties_items[0].value = &body_type;
    swe_arrow_properties_items[1].value = &head_type;
    swe_arrow_properties_items[4].value = &color_r;
    swe_arrow_properties_items[5].value = &color_g;
    swe_arrow_properties_items[6].value = &color_b;

    if (app_gui->dialog.form(NULL, &swe_arrow_properties_form) == 0) {
        arrow->body_type = body_type;
        arrow->head_type = head_type;
        arrow->object.foreground_color =
            (color_r & 0xff) | ((color_g & 0xff) << 8) | ((color_b & 0xff) << 16) | 0xff000000;
    }
}

/* Callback of the "Arrow Properties" form: item 7, the Animation button, opens the animation form on
   the arrow being edited; every other item is ignored. Returns 0. */
int __cdecl swe_ArrowPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case 7:
        swe_ArrowAnimation(swe_arrow_properties_object);
        break;
    }
    return 0;
}

/* Edits the arrow's animation start, duration, opacities, easing and mode with the "Arrow Animation
   Properties" form, and stores them when the form is confirmed (it returns 0), not when it is
   cancelled. */
void __cdecl swe_ArrowAnimation(void *object)
{
    swe_arrow *arrow = object;
    int mode;
    int anim_start;
    int anim_duration;
    int ease_in;
    int ease_out;
    int start_opacity;
    int final_opacity;

    mode = (arrow->arrow_flags & ARROW_MODE_MASK) == ARROW_MODE_FORWARD    ? 1
           : (arrow->arrow_flags & ARROW_MODE_MASK) == ARROW_MODE_BACKWARD ? 2
                                                                           : 0;
    anim_start = arrow->object.anim_start;
    anim_duration = arrow->object.anim_duration;
    ease_in = arrow->object.ease_in;
    ease_out = arrow->object.ease_out;
    start_opacity = arrow->start_opacity;
    final_opacity = arrow->final_opacity;

    swe_arrow_animation_items[0].value = &anim_start;
    swe_arrow_animation_items[1].value = &anim_duration;
    swe_arrow_animation_items[7].value = &ease_out;
    swe_arrow_animation_items[6].value = &ease_in;
    swe_arrow_animation_items[3].value = &start_opacity;
    swe_arrow_animation_items[4].value = &final_opacity;
    swe_arrow_animation_items[9].value = &mode;

    if (app_gui->dialog.form(NULL, &swe_arrow_animation_form) == 0) {
        arrow->object.anim_start = anim_start;
        arrow->object.anim_duration = anim_duration;
        arrow->object.ease_out = ease_out;
        arrow->object.ease_in = ease_in;
        arrow->start_opacity = start_opacity;
        arrow->final_opacity = final_opacity;
        arrow->arrow_flags &= ~ARROW_MODE_MASK;
        if (mode == 1) {
            arrow->arrow_flags |= ARROW_MODE_FORWARD;
        } else if (mode == 2) {
            arrow->arrow_flags |= ARROW_MODE_BACKWARD;
        }
    }
}

/* Import slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowImport(void *object)
{
}

/* Export slot of the SCROBJECT=arrow table: nothing to do. */
void __cdecl swe_ArrowExport(void *object)
{
}

/* Drag slot of the SCROBJECT=arrow table: nothing to do, returns 0. */
int __cdecl swe_ArrowDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* Activate slot of the SCROBJECT=arrow table: nothing to do, returns 0. */
int __cdecl swe_ArrowActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* SetVal slot of the SCROBJECT=arrow table: the arrow has no values of its own to set, returns 0. */
int __cdecl swe_ArrowSetVal(void *object, int what, int p3, int p4, int p5, int p6)
{
    return 0;
}

/* GetVal slot of the SCROBJECT=arrow table: the arrow has no values of its own to give; it stores
   nothing and returns 0. */
int __cdecl swe_ArrowGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    return 0;
}
