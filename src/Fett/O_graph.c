#include "rs3d_decls.h"

/* o_graph.c: the graphic object of a Sweet view (tag GRPH): an image from a file, scaled to the object's
   rectangle, that can be cropped, mirrored, turned, brightened or made transparent, flip through its frames,
   slide and fade, and look different while it is selected or pressed. swe_graphic_cache keeps the frames of
   up to 200 image files as they were read, for all graphic objects, until the module shuts down; each object
   holds its own scaled copy. It registers with LecShare as "LECMODULE=swe_graphic" and "SCROBJECT=graphic". */

/* The file name the program's messages and allocations carry. */
#ifndef O_GRAPH_FILE
#define O_GRAPH_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_graph.c"
#endif

/* What a Describe service is asked for. */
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

/* readanim_services.Info: the file extension of image reader n is asked for as 100 + n */
#ifndef READANIM_INFO_EXTENSION
#define READANIM_INFO_EXTENSION 100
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
#ifndef OBJECT_BORDER_BUTTON
#define OBJECT_BORDER_BUTTON 0x600
#endif
#ifndef OBJECT_BORDER_HILITE
#define OBJECT_BORDER_HILITE 0x800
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

/* swe_graphic.image_flags, by the choices of the forms that set them */
#ifndef GRAPHIC_FLAG_FAST_SCALE
#define GRAPHIC_FLAG_FAST_SCALE 0x1 /* "Integer (Fast)" scaling, not "Smooth (Slow)" */
#endif
#ifndef GRAPHIC_FLAG_TRANSPARENT_COLOR
#define GRAPHIC_FLAG_TRANSPARENT_COLOR 0x4 /* "Simple": the palette entry transparent_color is clear */
#endif
#ifndef GRAPHIC_FLAG_MIRROR
#define GRAPHIC_FLAG_MIRROR 0x8 /* left to right, after the rotations */
#endif
#ifndef GRAPHIC_FLAG_ROTATE_90
#define GRAPHIC_FLAG_ROTATE_90 0x10
#endif
#ifndef GRAPHIC_FLAG_ROTATE_180
#define GRAPHIC_FLAG_ROTATE_180 0x20 /* adds to GRAPHIC_FLAG_ROTATE_90 */
#endif
#ifndef GRAPHIC_FLAG_ROLLOVER_IMAGE
#define GRAPHIC_FLAG_ROLLOVER_IMAGE 0x80
#endif
#ifndef GRAPHIC_FLAG_ROLLOVER_BRIGHTEN
#define GRAPHIC_FLAG_ROLLOVER_BRIGHTEN 0x100
#endif
#ifndef GRAPHIC_FLAG_ACTIVATION_IMAGE
#define GRAPHIC_FLAG_ACTIVATION_IMAGE 0x400
#endif
#ifndef GRAPHIC_FLAG_ACTIVATION_BRIGHTEN
#define GRAPHIC_FLAG_ACTIVATION_BRIGHTEN 0x800
#endif
#ifndef GRAPHIC_FLAG_EMBEDDED_ALPHA
#define GRAPHIC_FLAG_EMBEDDED_ALPHA 0x1000 /* the alpha of the image's own palette */
#endif
#ifndef GRAPHIC_FLAG_PREMULTIPLIED
#define GRAPHIC_FLAG_PREMULTIPLIED 0x2000 /* the palette's colors are premultiplied by it */
#endif
#ifndef GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE
#define GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE 0x4000 /* on white, not on black */
#endif
#ifndef GRAPHIC_FLAG_ROLLOVER_ANIMATE
#define GRAPHIC_FLAG_ROLLOVER_ANIMATE 0x8000
#endif
#ifndef GRAPHIC_FLAG_ACTIVATION_ANIMATE
#define GRAPHIC_FLAG_ACTIVATION_ANIMATE 0x10000
#endif

/* swe_graphic.cur_state */
#ifndef GRAPHIC_STATE_SELECTED
#define GRAPHIC_STATE_SELECTED 0x1
#endif
#ifndef GRAPHIC_STATE_PRESSED
#define GRAPHIC_STATE_PRESSED 0x2
#endif

/* swe_graphic.pageflip, the choices of "Pageflip Mode" */
#ifndef GRAPHIC_PAGEFLIP_FORWARD
#define GRAPHIC_PAGEFLIP_FORWARD 1
#endif
#ifndef GRAPHIC_PAGEFLIP_BACKWARD
#define GRAPHIC_PAGEFLIP_BACKWARD 2
#endif
#ifndef GRAPHIC_PAGEFLIP_PONG
#define GRAPHIC_PAGEFLIP_PONG 3
#endif
#ifndef GRAPHIC_PAGEFLIP_RANDOM
#define GRAPHIC_PAGEFLIP_RANDOM 4
#endif

/* What the object's state means to the page flipping, where a rollover or an activation animates it */
#ifndef GRAPHIC_TRIGGER_NONE
#define GRAPHIC_TRIGGER_NONE 0 /* neither does: the pages always flip */
#endif
#ifndef GRAPHIC_TRIGGER_OFF
#define GRAPHIC_TRIGGER_OFF 1
#endif
#ifndef GRAPHIC_TRIGGER_ON
#define GRAPHIC_TRIGGER_ON 2
#endif

/* The items of the properties form that swe_GraphicPropertiesProc knows */
#ifndef GRAPHIC_ITEM_ACTION
#define GRAPHIC_ITEM_ACTION 4
#endif
#ifndef GRAPHIC_ITEM_SET_ACTION
#define GRAPHIC_ITEM_SET_ACTION 5
#endif
#ifndef GRAPHIC_ITEM_APPEARANCE
#define GRAPHIC_ITEM_APPEARANCE 6
#endif
#ifndef GRAPHIC_ITEM_ANIMATION
#define GRAPHIC_ITEM_ANIMATION 7
#endif
#ifndef GRAPHIC_ITEM_IMPORT_IMAGE
#define GRAPHIC_ITEM_IMPORT_IMAGE 8
#endif
#ifndef GRAPHIC_ITEM_MODIFY_IMAGE
#define GRAPHIC_ITEM_MODIFY_IMAGE 9
#endif

/* The choices of "Action"; obj_ObjectSetAction knows the first three */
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

/* The choices of "Hotspot" */
#ifndef HOTSPOT_BOX
#define HOTSPOT_BOX 0
#endif
#ifndef HOTSPOT_POLY
#define HOTSPOT_POLY 1
#endif
#ifndef HOTSPOT_NONE
#define HOTSPOT_NONE 2
#endif

/* The choices of "Rollover" and of "Activation" */
#ifndef GRAPHIC_EFFECT_NONE
#define GRAPHIC_EFFECT_NONE 0
#endif
#ifndef GRAPHIC_EFFECT_ALT_IMAGE
#define GRAPHIC_EFFECT_ALT_IMAGE 1
#endif
#ifndef GRAPHIC_EFFECT_BRIGHTEN
#define GRAPHIC_EFFECT_BRIGHTEN 2
#endif
#ifndef GRAPHIC_EFFECT_ANIMATE
#define GRAPHIC_EFFECT_ANIMATE 3
#endif

/* The choices of "Transparency" */
#ifndef GRAPHIC_TRANSPARENCY_NONE
#define GRAPHIC_TRANSPARENCY_NONE 0
#endif
#ifndef GRAPHIC_TRANSPARENCY_SIMPLE
#define GRAPHIC_TRANSPARENCY_SIMPLE 1
#endif
#ifndef GRAPHIC_TRANSPARENCY_EMBEDDED
#define GRAPHIC_TRANSPARENCY_EMBEDDED 2
#endif
#ifndef GRAPHIC_TRANSPARENCY_ON_BLACK
#define GRAPHIC_TRANSPARENCY_ON_BLACK 3
#endif
#ifndef GRAPHIC_TRANSPARENCY_ON_WHITE
#define GRAPHIC_TRANSPARENCY_ON_WHITE 4
#endif

/* The choices of "Scaling" */
#ifndef GRAPHIC_SCALING_NONE
#define GRAPHIC_SCALING_NONE 0
#endif
#ifndef GRAPHIC_SCALING_FAST
#define GRAPHIC_SCALING_FAST 1
#endif
#ifndef GRAPHIC_SCALING_SMOOTH
#define GRAPHIC_SCALING_SMOOTH 2
#endif

/* imagebank_services.get_bitmap's flags */
#ifndef IMAGEBANK_LOAD
#define IMAGEBANK_LOAD 0x1
#endif
#ifndef IMAGEBANK_MODIFY
#define IMAGEBANK_MODIFY 0x2
#endif
#ifndef IMAGEBANK_KEEP
#define IMAGEBANK_KEEP 0x4
#endif

#ifndef COLOR_R
#define COLOR_R(color) ((color) & 0xff)
#endif
#ifndef COLOR_G
#define COLOR_G(color) (((color) >> 8) & 0xff)
#endif
#ifndef COLOR_B
#define COLOR_B(color) (((color) >> 16) & 0xff)
#endif
#ifndef COLOR_A
#define COLOR_A(color) (((color) >> 24) & 0xff)
#endif
#ifndef COLOR_RGBA
#define COLOR_RGBA(r, g, b, a) \
    (((r) & 0xff) | (((g) & 0xff) << 8) | (((b) & 0xff) << 16) | (((a) & 0xff) << 24))
#endif

#ifndef CLAMP
#define CLAMP(value, low, high) ((value) > (high) ? (high) : (value) < (low) ? (low) : (value))
#endif

#ifndef SWAP_INT
#define SWAP_INT(a, b) \
    do {               \
        int swap = a;  \
        a = b;         \
        b = swap;      \
    } while (0)
#endif

#ifndef O_GRAPH_C_FILE
#define O_GRAPH_C_FILE "D:\\Scoundrel\\Code\\Fett\\source\\O_graph.c"
#endif

/* the values swe_GraphicSetVal and swe_GraphicGetVal know, by the names the program gives its scripts */
#ifndef GRAPHIC_SETVAL_source_image
#define GRAPHIC_SETVAL_source_image 1
#endif
#ifndef GRAPHIC_GETVAL_source_image
#define GRAPHIC_GETVAL_source_image 1
#endif
#ifndef GRAPHIC_SETVAL_bricon
#define GRAPHIC_SETVAL_bricon 2
#endif
#ifndef GRAPHIC_GETVAL_bricon
#define GRAPHIC_GETVAL_bricon 2
#endif
#ifndef GRAPHIC_SETVAL_render_frame
#define GRAPHIC_SETVAL_render_frame 3
#endif
#ifndef GRAPHIC_GETVAL_render_frame
#define GRAPHIC_GETVAL_render_frame 3
#endif
#ifndef GRAPHIC_SETVAL_clear
#define GRAPHIC_SETVAL_clear 4
#endif
#ifndef GRAPHIC_SETVAL_final_opacity
#define GRAPHIC_SETVAL_final_opacity 5
#endif
#ifndef GRAPHIC_GETVAL_final_opacity
#define GRAPHIC_GETVAL_final_opacity 5
#endif
#ifndef GRAPHIC_SETVAL_rotate_flip
#define GRAPHIC_SETVAL_rotate_flip 6
#endif
#ifndef GRAPHIC_GETVAL_rotate_flip
#define GRAPHIC_GETVAL_rotate_flip 6
#endif
#ifndef GRAPHIC_SETVAL_clone
#define GRAPHIC_SETVAL_clone 7
#endif
#ifndef GRAPHIC_SETVAL_source_cr
#define GRAPHIC_SETVAL_source_cr 8
#endif
#ifndef GRAPHIC_GETVAL_source_cr
#define GRAPHIC_GETVAL_source_cr 8
#endif
#ifndef OBJECT_SETVAL_slide
#define OBJECT_SETVAL_slide 0x10c
#endif

/* the bits of GRAPHIC_SETVAL_rotate_flip and GRAPHIC_GETVAL_rotate_flip */
#ifndef ORIENTATION_MIRROR
#define ORIENTATION_MIRROR 0x1
#endif
#ifndef ORIENTATION_TURN_90
#define ORIENTATION_TURN_90 0x2
#endif
#ifndef ORIENTATION_TURN_180
#define ORIENTATION_TURN_180 0x4
#endif

#ifndef OBJECT_HANDLE_TOP_LEFT
#define OBJECT_HANDLE_TOP_LEFT 1
#endif
#ifndef OBJECT_HANDLE_TOP_RIGHT
#define OBJECT_HANDLE_TOP_RIGHT 2
#endif
#ifndef OBJECT_HANDLE_BOTTOM_RIGHT
#define OBJECT_HANDLE_BOTTOM_RIGHT 3
#endif
#ifndef OBJECT_HANDLE_BOTTOM_LEFT
#define OBJECT_HANDLE_BOTTOM_LEFT 4
#endif

#ifndef KEY_LEFT_ALT
#define KEY_LEFT_ALT 0x166
#endif

#ifndef BITMAP_TYPE_SCREEN
#define BITMAP_TYPE_SCREEN (-1) /* the screen's own pixel size and format */
#endif

/* imagebank_services.create's flag */
#ifndef IMAGEBANK_CACHE_ALL_RAW
#define IMAGEBANK_CACHE_ALL_RAW 0x1
#endif

#ifndef PALETTE_COLORS
#define PALETTE_COLORS 256
#endif
#ifndef PALETTE_BYTES
#define PALETTE_BYTES 1024
#endif

#ifndef GRAPHIC_CACHE_SIZE
#define GRAPHIC_CACHE_SIZE 200 /* the entries of swe_graphic_cache */
#endif

/* Register entry of the module: keeps lecshare and config, and registers the module and its object
   type under their names. Always returns 0. */
int __cdecl swe_GraphicRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_graphic_lecshare = lecshare;
    swe_graphic_module_config = config;
    swe_graphic_lecshare->Register("LECMODULE=swe_graphic", &swe_graphic_lecmodule_interface);
    swe_graphic_lecshare->Register("SCROBJECT=graphic", &swe_graphic_interface);
    return 0;
}

/* Unregister entry of the module: takes back what swe_GraphicRegister registered. */
void __cdecl swe_GraphicUnregister(void)
{
    swe_graphic_lecshare->Unregister("SCROBJECT=graphic");
    swe_graphic_lecshare->Unregister("LECMODULE=swe_graphic");
}

/* Startup entry of the module: builds the file patterns of the import dialog, one for each extension
   the image reader tells, up to 19, and "*.*", which becomes the current one. Always returns 0. */
int __cdecl swe_GraphicStartup(void)
{
    char *ext;

    for (swe_graphic_import_filter.count = 0; swe_graphic_import_filter.count < 19;
         swe_graphic_import_filter.count++) {
        ext = app_readanim->Info(swe_graphic_import_filter.count + READANIM_INFO_EXTENSION);
        if (ext == NULL || *ext == '\0') {
            break;
        }
        sprintf(swe_graphic_import_pattern_text[swe_graphic_import_filter.count], "*%s", ext);
        swe_graphic_import_filter.patterns[swe_graphic_import_filter.count] =
            swe_graphic_import_pattern_text[swe_graphic_import_filter.count];
    }
    swe_graphic_import_filter.patterns[swe_graphic_import_filter.count] =
        swe_graphic_import_pattern_text[swe_graphic_import_filter.count];
    strcpy(swe_graphic_import_pattern_text[swe_graphic_import_filter.count++], "*.*");
    swe_graphic_import_filter.current = swe_graphic_import_filter.count - 1;
    return 0;
}

/* Shutdown entry of the module: frees the image cache. */
void __cdecl swe_GraphicShutdown(void)
{
    swe_GraphicCacheFree();
}

/* Describe service of the graphic object: returns the text that what asks for, one of the DESCRIBE_
   values, and an empty one for any other. */
char *__cdecl swe_GraphicDescribe(int what)
{
    char *text;

    switch (what) {
    case DESCRIBE_NAME:
        text = "Graphic";
        break;
    case DESCRIBE_SHORT_DESCRIPTION:
        text = "Graphic Screen Object (Short description)";
        break;
    case DESCRIBE_LONG_DESCRIPTION:
        text = "Graphic Screen Object (Long description)";
        break;
    case DESCRIBE_TAG:
        text = "GRPH";
        break;
    case DESCRIBE_OBJECT_NAME:
        text = "Graphic";
        break;
    case DESCRIBE_KEY:
        text = "g";
        break;
    default:
        text = "";
        break;
    }
    return text;
}

/* Alloc service of the graphic object: allocates a cleared one without an image, opaque and with fast
   scaling, and stores it through object. Returns 0, or -1 when there is no memory, with NULL
   stored. */
int __cdecl swe_GraphicAlloc(swe_graphic **object)
{
    swe_graphic *graphic;
    int result;

    *object = app_memory->alloc(sizeof(swe_graphic), O_GRAPH_FILE, 225);
    result = *object != NULL ? 0 : -1;
    if (result == 0) {
        graphic = *object;
        memory_fill(*object, 0, sizeof(swe_graphic));
        graphic->image_flags = GRAPHIC_FLAG_FAST_SCALE;
        graphic->cur_slide_x = -1;
        graphic->cur_slide_y = -1;
        graphic->start_opacity = 255;
        graphic->final_opacity = 255;
        graphic->num_frames = 1;
        return 0;
    }
    return result;
}

/* Free service of the graphic object: frees its images and the object itself, and stores NULL through
   handle. A handle that holds NULL only has a message printed. handle itself has to point at
   something: it is read before the test for a NULL one. */
void __cdecl swe_GraphicFree(swe_graphic **handle)
{
    swe_graphic *object;

    object = *handle; /* note: read before handle is tested */
    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", O_GRAPH_FILE, 253);
    } else if (object == NULL) {
        native_printf("%s line %d: Free Null object.", O_GRAPH_FILE, 254);
    } else {
        if (object->images != NULL) {
            app_imagebank->free(&object->images);
        }
        if (*handle != NULL) {
            app_memory->free(*handle, O_GRAPH_FILE, 258);
        }
        *handle = NULL;
    }
}

/* Load service of the graphic object: reads the ten lines swe_GraphicSave writes from a view file
   into the object's fields. The first, the seventh and the eighth line are skipped. The image itself
   is not loaded here. A field whose number is missing in its line keeps its value; where the file ends
   before the line, the line read last is taken again for it. Always returns 0.
   note: a line is read up to 79 characters, tabs included, while swe_GraphicSave writes all of
   image_dir, however long: a longer line is cut without a terminating zero, and its rest is taken for
   the next line. */
int __cdecl swe_GraphicLoad(void *file, swe_graphic *object)
{
    swe_graphic *graphic = object;
    char line[80];

    app_file->gets(file, line, sizeof(line) - 1);
    app_file->gets(file, line, sizeof(line) - 1);
    sscanf(line, "%d %d %d %d", &graphic->src.x, &graphic->src.y, &graphic->src.width,
           &graphic->src.height);
    app_file->gets(file, line, sizeof(line) - 1);
    sscanf(line, "%d %d %d %d", &graphic->slide_x, &graphic->slide_y, &graphic->start_opacity,
           &graphic->final_opacity);
    app_file->gets(file, line, sizeof(line) - 1);
    sscanf(line, "%d %d", &graphic->brightness, &graphic->contrast);
    app_file->gets(file, line, sizeof(line) - 1);
    sscanf(line, "%d %ld", &graphic->transparent_color, &graphic->image_flags);
    app_file->gets(file, line, sizeof(line) - 1);
    sscanf(line, "%d %d %d %d", &graphic->pageflip, &graphic->frame_rate, &graphic->end_hold,
           &graphic->start_hold);
    app_file->gets(file, line, sizeof(line) - 1);
    app_file->gets(file, line, sizeof(line) - 1);
    app_file->gets(file, line, sizeof(line) - 1);
    str_CopyLine(graphic->image_dir, str_SkipTokens(line, 0));
    app_file->gets(file, line, sizeof(line) - 1);
    str_CopyLine(graphic->image_file, str_SkipTokens(line, 0));
    return 0;
}

/* Save service of the graphic object: writes its ten lines to a view file, all but the two empty ones
   behind indent tabs, and all but the first of those behind one more. indent has to be below 80.
   Always returns 0. */
int __cdecl swe_GraphicSave(void *file, swe_graphic *object, int indent)
{
    swe_graphic *graphic = object;
    char indent_text[80];
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, "\t");
    }
    app_file->printf(file, "%sGRAPHIC\n", indent_text);
    app_file->printf(file, "%s\t%d %d %d %d\n", indent_text, graphic->src.x, graphic->src.y,
                     graphic->src.width, graphic->src.height);
    app_file->printf(file, "%s\t%d %d %d %d\n", indent_text, graphic->slide_x, graphic->slide_y,
                     graphic->start_opacity, graphic->final_opacity);
    app_file->printf(file, "%s\t%d %d\n", indent_text, graphic->brightness, graphic->contrast);
    app_file->printf(file, "%s\t%d %ld\n", indent_text, graphic->transparent_color,
                     graphic->image_flags);
    app_file->printf(file, "%s\t%d %d %d %d\n", indent_text, graphic->pageflip, graphic->frame_rate,
                     graphic->end_hold, graphic->start_hold);
    app_file->printf(file, "\n");
    app_file->printf(file, "\n");
    app_file->printf(file, "%s\t%s\n", indent_text, graphic->image_dir);
    app_file->printf(file, "%s\t%s\n", indent_text, graphic->image_file);
    return 0;
}

/* BeginUpdateLinks service of the graphic object: nothing to do. */
void __cdecl swe_GraphicBeginUpdateLinks(void)
{
}

/* EndUpdateLinks service of the graphic object: nothing to do. */
void __cdecl swe_GraphicEndUpdateLinks(void)
{
}

/* UpdateLinks service of the graphic object: nothing to do. */
void __cdecl swe_GraphicUpdateLinks(void *object)
{
}

/* Update service of the graphic object: loads its image again at the object's present size and marks
   it as not drawn, whether or not the image could be loaded. flag is not read. */
void __cdecl swe_GraphicUpdate(swe_graphic *object, int flag)
{
    swe_graphic *graphic = object;

    swe_GraphicLoadImage(graphic, graphic->image_dir, graphic->image_file, 0);
    graphic->drawn = 0;
}

/* Animate service of the graphic object. Flips the pages of an image with a page flip mode and a frame
   rate, at most once a call, from time in milliseconds; where a rollover or an activation animates
   the object, its state decides when they run. Then takes progress, 0 to 0x10000, to the opacity,
   from start_opacity to final_opacity, and to the offset, from the slide distances to 0. Where
   something visible has changed, the object is marked as not drawn or force is set, its old and new
   place are added to the dirty rectangles. At 0x10000 the slide and the animation's span are cleared. */
void __cdecl swe_GraphicAnimate(swe_graphic *object, int progress, int force, int time)
{
    swe_graphic *graphic = object;
    uint state;
    int trigger;
    int old_frame;
    int frame_period;
    int elapsed;
    uchar opacity;
    int slide_x;
    int slide_y;

    state = ((graphic->object.flags & OBJECT_FLAG_SELECTED) ? GRAPHIC_STATE_SELECTED : 0) |
            ((graphic->object.flags & OBJECT_FLAG_PRESSED) ? GRAPHIC_STATE_PRESSED : 0);
    /* note: with a rollover the trigger can also be 3 or 4, for an object that is pressed: not
       GRAPHIC_TRIGGER_ON, which only matters to the pong mode. With an activation alone an object
       that is both pressed and selected counts as off. */
    trigger = (graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_ANIMATE) ? state + GRAPHIC_TRIGGER_OFF
              : (graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_ANIMATE)
                  ? (state == GRAPHIC_STATE_PRESSED ? GRAPHIC_TRIGGER_ON : GRAPHIC_TRIGGER_OFF)
                  : GRAPHIC_TRIGGER_NONE;
    old_frame = graphic->frame;

    if (graphic->pageflip != 0 && graphic->frame_rate != 0) {
        frame_period = 1000 / graphic->frame_rate;
        elapsed = time - graphic->last_time + graphic->frame_time;
        if (elapsed < 0) {
            graphic->frame_time = 0;
        } else if (elapsed >= frame_period) {
            graphic->frame_time = elapsed - frame_period;
            graphic->frame_time = CLAMP(graphic->frame_time, 0, 100);

            switch (graphic->pageflip) {
            case GRAPHIC_PAGEFLIP_FORWARD:
                /* switched off, it runs on to the end and stops at the first frame */
                if (trigger == GRAPHIC_TRIGGER_OFF && graphic->frame == 0) {
                    break;
                }
                if (graphic->frame < graphic->num_frames - 1) {
                    graphic->frame++;
                    graphic->hold = 0;
                } else {
                    graphic->hold++;
                    if (graphic->hold >= graphic->end_hold) {
                        graphic->frame = 0;
                    }
                }
                break;
            case GRAPHIC_PAGEFLIP_BACKWARD:
                if (graphic->frame > 0) {
                    graphic->frame--;
                    graphic->hold = 0;
                } else if (trigger != GRAPHIC_TRIGGER_OFF) {
                    graphic->hold++;
                    if (graphic->hold >= graphic->start_hold) {
                        graphic->frame = graphic->num_frames - 1;
                    }
                }
                break;
            case GRAPHIC_PAGEFLIP_PONG:
                /* on, it runs to the last frame and stays there; off, back to the first */
                if (trigger != GRAPHIC_TRIGGER_NONE) {
                    if (trigger == GRAPHIC_TRIGGER_OFF) {
                        graphic->reverse = 1;
                    } else if (trigger == GRAPHIC_TRIGGER_ON) {
                        graphic->reverse = 0;
                    }
                }
                if (graphic->reverse == 0) {
                    if (graphic->frame < graphic->num_frames - 1) {
                        graphic->frame++;
                        graphic->hold = 0;
                    } else if (trigger != GRAPHIC_TRIGGER_ON) {
                        graphic->hold++;
                        if (graphic->hold >= graphic->end_hold) {
                            graphic->reverse = 1;
                        }
                    }
                } else {
                    if (graphic->frame > 0) {
                        graphic->frame--;
                        graphic->hold = 0;
                    } else if (trigger != GRAPHIC_TRIGGER_OFF) {
                        graphic->hold++;
                        if (graphic->hold >= graphic->start_hold) {
                            graphic->reverse = 0;
                        }
                    }
                }
                break;
            case GRAPHIC_PAGEFLIP_RANDOM:
                if (trigger != GRAPHIC_TRIGGER_OFF) {
                    graphic->frame = Random(graphic->num_frames);
                }
                break;
            }
        } else {
            graphic->frame_time = elapsed;
        }
        graphic->last_time = time;
    }

    opacity = (uchar)(graphic->start_opacity +
                      (progress * (graphic->final_opacity - graphic->start_opacity) >> 16));
    slide_x = graphic->slide_x - (progress * graphic->slide_x >> 16);
    slide_y = graphic->slide_y - (progress * graphic->slide_y >> 16);

    if (graphic->drawn == 0 || slide_x != graphic->cur_slide_x || slide_y != graphic->cur_slide_y ||
        opacity != graphic->cur_opacity ||
        ((state & (GRAPHIC_STATE_SELECTED | GRAPHIC_STATE_PRESSED)) !=
             (graphic->cur_state & (GRAPHIC_STATE_SELECTED | GRAPHIC_STATE_PRESSED)) &&
         ((graphic->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_BUTTON ||
          (graphic->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_HILITE)) ||
        ((state & GRAPHIC_STATE_SELECTED) != (graphic->cur_state & GRAPHIC_STATE_SELECTED) &&
         (graphic->image_flags & (GRAPHIC_FLAG_ROLLOVER_IMAGE | GRAPHIC_FLAG_ROLLOVER_BRIGHTEN)) != 0) ||
        ((state & GRAPHIC_STATE_PRESSED) != (graphic->cur_state & GRAPHIC_STATE_PRESSED) &&
         (graphic->image_flags & (GRAPHIC_FLAG_ACTIVATION_IMAGE | GRAPHIC_FLAG_ACTIVATION_BRIGHTEN)) !=
             0) ||
        graphic->frame != old_frame || force != 0) {
        swe_DirtyRectMerge(&graphic->dirty_rect);
        graphic->dirty_rect.x = graphic->object.rect.x - graphic->object.border_thickness -
                                graphic->object.border_spacing + slide_x;
        graphic->dirty_rect.y = graphic->object.rect.y - graphic->object.border_thickness -
                                graphic->object.border_spacing + slide_y;
        graphic->dirty_rect.width = graphic->object.rect.width + graphic->object.border_thickness +
                                    graphic->object.border_spacing + graphic->object.border_thickness +
                                    graphic->object.border_spacing;
        graphic->dirty_rect.height = graphic->object.rect.height + graphic->object.border_thickness +
                                     graphic->object.border_spacing + graphic->object.border_thickness +
                                     graphic->object.border_spacing;
        swe_DirtyRectMerge(&graphic->dirty_rect);
    }

    if (progress == 0x10000) {
        graphic->slide_x = 0;
        graphic->slide_y = 0;
        object->object.anim_start = 0;
        object->object.anim_duration = 0;
        graphic->drawn = 0; /* note: without effect, it is set right below */
    }
    graphic->drawn = 1;
    graphic->cur_slide_x = slide_x;
    graphic->cur_slide_y = slide_y;
    graphic->cur_opacity = opacity;
    graphic->cur_state = state;
}

/* Draw service of the graphic object: draws the part of it that lies in rect, at the offset and with
   the opacity swe_GraphicAnimate left: background, border and the image's current frame, for which a
   selected or a pressed object can have an image of its own or a brighter palette. Nothing where rect
   does not meet the object with its border; a selected object of the hilite border style is drawn
   without its image. color and edit are not read. */
void __cdecl swe_GraphicDraw(swe_graphic *object, bitmap *bitmap, bitmap_clip_rect *rect, int color,
                             int edit)
{
    swe_graphic *graphic = object;
    bitmap_clip_rect clip;
    int frame_offset;
    struct bitmap *frame_bitmap;

    /* note: without a rect the clip rectangle is never set; obj_ObjectDraw always gives one */
    if (rect != NULL) {
        clip.x = graphic->object.rect.x - graphic->object.border_spacing -
                 graphic->object.border_thickness + graphic->cur_slide_x;
        clip.y = graphic->object.rect.y - graphic->object.border_spacing -
                 graphic->object.border_thickness + graphic->cur_slide_y;
        clip.width = graphic->object.rect.width +
                     (graphic->object.border_spacing + graphic->object.border_thickness) * 2;
        clip.height = graphic->object.rect.height +
                      (graphic->object.border_spacing + graphic->object.border_thickness) * 2;
        if (rect_intersect(&clip, &clip, rect) != 0) {
            return;
        }
    }

    obj_ObjectDrawBackground(&graphic->object, bitmap, &clip,
                             graphic->object.rect.x + graphic->cur_slide_x,
                             graphic->object.rect.y + graphic->cur_slide_y, graphic->object.rect.width,
                             graphic->object.rect.height,
                             graphic->cur_opacity * COLOR_A(graphic->object.background_color) >> 8);
    obj_ObjectDrawBorder(&graphic->object, bitmap, &clip,
                         graphic->object.rect.x + graphic->cur_slide_x,
                         graphic->object.rect.y + graphic->cur_slide_y, graphic->object.rect.width,
                         graphic->object.rect.height,
                         graphic->cur_opacity * COLOR_A(graphic->object.border_color) >> 8);

    rect = &clip;
    if ((graphic->object.flags & OBJECT_BORDER_MASK) == OBJECT_BORDER_HILITE &&
        (graphic->object.flags & OBJECT_FLAG_SELECTED) != 0) {
        return;
    }

    if (graphic->images != NULL) {
        /* the bank holds num_frames frames for each state that has images of its own */
        frame_offset = 0;
        if ((graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_IMAGE) != 0 &&
            (graphic->cur_state & GRAPHIC_STATE_SELECTED) != 0) {
            frame_offset += graphic->num_frames;
        }
        if ((graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_IMAGE) != 0 &&
            (graphic->cur_state & GRAPHIC_STATE_PRESSED) != 0) {
            frame_offset += graphic->num_frames;
        }
        frame_bitmap = app_imagebank->get_bitmap(graphic->images, graphic->frame + frame_offset,
                                                 IMAGEBANK_LOAD | IMAGEBANK_KEEP);
        if (frame_bitmap != NULL) {
            if (graphic->cur_opacity < 254 ||
                (graphic->image_flags &
                 (GRAPHIC_FLAG_TRANSPARENT_COLOR | GRAPHIC_FLAG_EMBEDDED_ALPHA)) != 0) {
                bitmap_blit_alpha(bitmap, rect, graphic->object.rect.x + graphic->cur_slide_x,
                                  graphic->object.rect.y + graphic->cur_slide_y, frame_bitmap,
                                  ((graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_BRIGHTEN) != 0 &&
                                   (graphic->cur_state & GRAPHIC_STATE_SELECTED) != 0) ||
                                          ((graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_BRIGHTEN) != 0 &&
                                           (graphic->cur_state & GRAPHIC_STATE_PRESSED) != 0)
                                      ? graphic->hilite_palette
                                      : graphic->palette,
                                  (ushort)graphic->cur_opacity);
            } else {
                bitmap_blit(bitmap, rect, graphic->object.rect.x + graphic->cur_slide_x,
                            graphic->object.rect.y + graphic->cur_slide_y, frame_bitmap,
                            ((graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_BRIGHTEN) != 0 &&
                             (graphic->cur_state & GRAPHIC_STATE_SELECTED) != 0) ||
                                    ((graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_BRIGHTEN) != 0 &&
                                     (graphic->cur_state & GRAPHIC_STATE_PRESSED) != 0)
                                ? graphic->hilite_palette
                                : graphic->palette);
            }
        }
    }
}

/* Modify service of the graphic object: asks how to mirror or turn the image, changes the object's
   flags for it, and for a turn the source rectangle and the image's size too, and updates the object.
   The object's own rectangle stays as it is. Nothing happens for an object without an image or when
   the dialog is cancelled.
   note: swe_GraphicLoadImage mirrors after it turns, so an object that is mirrored already turns the
   other way than the choice says, while the source rectangle is worked out for the way it says. */
void __cdecl swe_GraphicManipulate(swe_graphic *object)
{
    swe_graphic *graphic = object;

    if (graphic->images == NULL) {
        return;
    }

    switch (app_gui->dialog.get_choice(NULL, "^f02Manipulate Graphic", 5, swe_graphic_manipulate_choices,
                                       NULL)) {
    case 0: /* "Mirror Object Horizontally" */
        graphic->image_flags ^= GRAPHIC_FLAG_MIRROR;
        break;
    case 1: /* "Mirror Object Vertically" */
        graphic->image_flags ^= GRAPHIC_FLAG_MIRROR;
        graphic->image_flags ^= GRAPHIC_FLAG_ROTATE_180;
        break;
    case 2: /* "Rotate Object 90 deg CW" */
        if ((graphic->image_flags & GRAPHIC_FLAG_ROTATE_90) != 0) {
            graphic->image_flags ^= GRAPHIC_FLAG_ROTATE_180;
        }
        graphic->image_flags ^= GRAPHIC_FLAG_ROTATE_90;
        SWAP_INT(graphic->src.width, graphic->src.height);
        SWAP_INT(graphic->src.x, graphic->src.y);
        SWAP_INT(graphic->image_width, graphic->image_height);
        graphic->src.x = graphic->image_width - graphic->src.x - graphic->src.width;
        break;
    case 3: /* "Rotate Object 90 deg CCW" */
        if ((graphic->image_flags & GRAPHIC_FLAG_ROTATE_90) == 0) {
            graphic->image_flags ^= GRAPHIC_FLAG_ROTATE_180;
        }
        graphic->image_flags ^= GRAPHIC_FLAG_ROTATE_90;
        SWAP_INT(graphic->src.width, graphic->src.height);
        SWAP_INT(graphic->src.x, graphic->src.y);
        SWAP_INT(graphic->image_width, graphic->image_height);
        graphic->src.y = graphic->image_height - graphic->src.y - graphic->src.height;
        break;
    default:
        return;
    }
    swe_GraphicUpdate(graphic, 1);
}

/* Properties service of the graphic object: runs its properties form over copies of the pointer, the
   hotspot, the effects of a rollover and of an activation, the action, the border and the background,
   and stores them back when the form returns 0. What the form's buttons change
   (swe_GraphicPropertiesProc) is not taken back when it is cancelled. */
void __cdecl swe_GraphicProperties(swe_graphic *object)
{
    swe_graphic *graphic = object;
    int pointer;
    int hotspot;
    int rollover;
    int activation;
    int action;
    uint border_style;
    int border_thickness;
    int border_spacing;
    uint border_r, border_g, border_b, border_a;
    uint background_r, background_g, background_b, background_a;

    swe_graphic_properties_object = graphic;
    swe_graphic_properties_form.proc = swe_GraphicPropertiesProc;

    pointer = graphic->object.pointer;
    action = (graphic->object.flags & OBJECT_FLAG_LINK) != 0 &&
                     (graphic->object.flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) != 0
                 ? OBJECT_ACTION_LINK_IMMEDIATE
             : (graphic->object.flags & OBJECT_FLAG_RUN_CODE) != 0 &&
                     (graphic->object.flags & OBJECT_FLAG_ACTIVATE_ON_PRESS) != 0
                 ? OBJECT_ACTION_CODE_IMMEDIATE
             : (graphic->object.flags & OBJECT_FLAG_LINK) != 0     ? OBJECT_ACTION_LINK
             : (graphic->object.flags & OBJECT_FLAG_RUN_CODE) != 0 ? OBJECT_ACTION_CODE
                                                                   : OBJECT_ACTION_NONE;
    hotspot = (graphic->object.flags & OBJECT_FLAG_NO_INPUT) != 0  ? HOTSPOT_NONE
              : (graphic->object.flags & OBJECT_FLAG_HITPOLY) != 0 ? HOTSPOT_POLY
                                                                   : HOTSPOT_BOX;
    rollover = (graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_IMAGE) != 0      ? GRAPHIC_EFFECT_ALT_IMAGE
               : (graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_BRIGHTEN) != 0 ? GRAPHIC_EFFECT_BRIGHTEN
               : (graphic->image_flags & GRAPHIC_FLAG_ROLLOVER_ANIMATE) != 0  ? GRAPHIC_EFFECT_ANIMATE
                                                                              : GRAPHIC_EFFECT_NONE;
    activation = (graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_IMAGE) != 0 ? GRAPHIC_EFFECT_ALT_IMAGE
                 : (graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_BRIGHTEN) != 0
                     ? GRAPHIC_EFFECT_BRIGHTEN
                 : (graphic->image_flags & GRAPHIC_FLAG_ACTIVATION_ANIMATE) != 0
                     ? GRAPHIC_EFFECT_ANIMATE
                     : GRAPHIC_EFFECT_NONE;
    border_style = (graphic->object.flags & OBJECT_BORDER_MASK) >> OBJECT_BORDER_SHIFT;
    border_thickness = graphic->object.border_thickness;
    border_spacing = graphic->object.border_spacing;
    border_r = COLOR_R(graphic->object.border_color);
    border_g = COLOR_G(graphic->object.border_color);
    border_b = COLOR_B(graphic->object.border_color);
    border_a = COLOR_A(graphic->object.border_color);
    background_r = COLOR_R(graphic->object.background_color);
    background_g = COLOR_G(graphic->object.background_color);
    background_b = COLOR_B(graphic->object.background_color);
    background_a = COLOR_A(graphic->object.background_color);

    swe_graphic_properties_items[0].value = &pointer;
    swe_graphic_properties_items[1].value = &hotspot;
    swe_graphic_properties_items[2].value = &rollover;
    swe_graphic_properties_items[GRAPHIC_ITEM_ACTION].value = &action;
    swe_graphic_properties_items[3].value = &activation;
    swe_graphic_properties_items[12].value = &border_style;
    swe_graphic_properties_items[13].value = &border_thickness;
    swe_graphic_properties_items[14].value = &border_spacing;
    swe_graphic_properties_items[15].value = &border_r;
    swe_graphic_properties_items[16].value = &border_g;
    swe_graphic_properties_items[17].value = &border_b;
    swe_graphic_properties_items[18].value = &border_a;
    swe_graphic_properties_items[21].value = &background_r;
    swe_graphic_properties_items[22].value = &background_g;
    swe_graphic_properties_items[23].value = &background_b;
    swe_graphic_properties_items[24].value = &background_a;

    if (app_gui->dialog.form(NULL, &swe_graphic_properties_form) == 0) {
        graphic->object.pointer = pointer;

        /* note: OBJECT_FLAG_ACTIVATE_ON_PRESS is never cleared, so an immediate action stays
           immediate when its plain form is chosen */
        graphic->object.flags &= ~(OBJECT_FLAG_LINK | OBJECT_FLAG_RUN_CODE);
        if (action == OBJECT_ACTION_LINK) {
            graphic->object.flags |= OBJECT_FLAG_LINK;
        } else if (action == OBJECT_ACTION_CODE) {
            graphic->object.flags |= OBJECT_FLAG_RUN_CODE;
        } else if (action == OBJECT_ACTION_LINK_IMMEDIATE) {
            graphic->object.flags |= OBJECT_FLAG_LINK | OBJECT_FLAG_ACTIVATE_ON_PRESS;
        } else if (action == OBJECT_ACTION_CODE_IMMEDIATE) {
            graphic->object.flags |= OBJECT_FLAG_RUN_CODE | OBJECT_FLAG_ACTIVATE_ON_PRESS;
        }

        graphic->object.flags &= ~(OBJECT_FLAG_NO_INPUT | OBJECT_FLAG_HITPOLY);
        if (hotspot == HOTSPOT_POLY) {
            graphic->object.flags |= OBJECT_FLAG_HITPOLY;
        } else if (hotspot == HOTSPOT_NONE) {
            graphic->object.flags |= OBJECT_FLAG_NO_INPUT;
        }

        graphic->image_flags &= ~(GRAPHIC_FLAG_ROLLOVER_IMAGE | GRAPHIC_FLAG_ROLLOVER_BRIGHTEN |
                                  GRAPHIC_FLAG_ROLLOVER_ANIMATE);
        if (rollover == GRAPHIC_EFFECT_ALT_IMAGE) {
            graphic->image_flags |= GRAPHIC_FLAG_ROLLOVER_IMAGE;
        }
        if (rollover == GRAPHIC_EFFECT_BRIGHTEN) {
            graphic->image_flags |= GRAPHIC_FLAG_ROLLOVER_BRIGHTEN;
        }
        if (rollover == GRAPHIC_EFFECT_ANIMATE) {
            graphic->image_flags |= GRAPHIC_FLAG_ROLLOVER_ANIMATE;
        }

        graphic->image_flags &= ~(GRAPHIC_FLAG_ACTIVATION_IMAGE | GRAPHIC_FLAG_ACTIVATION_BRIGHTEN |
                                  GRAPHIC_FLAG_ACTIVATION_ANIMATE);
        if (activation == GRAPHIC_EFFECT_ALT_IMAGE) {
            graphic->image_flags |= GRAPHIC_FLAG_ACTIVATION_IMAGE;
        }
        if (activation == GRAPHIC_EFFECT_BRIGHTEN) {
            graphic->image_flags |= GRAPHIC_FLAG_ACTIVATION_BRIGHTEN;
        }
        if (activation == GRAPHIC_EFFECT_ANIMATE) {
            graphic->image_flags |= GRAPHIC_FLAG_ACTIVATION_ANIMATE;
        }

        graphic->object.flags &= ~OBJECT_BORDER_MASK;
        graphic->object.flags |= (border_style << OBJECT_BORDER_SHIFT) & OBJECT_BORDER_MASK;
        graphic->object.border_thickness = border_thickness;
        graphic->object.border_spacing = border_spacing;
        graphic->object.border_color = COLOR_RGBA(border_r, border_g, border_b, border_a);
        graphic->object.background_color =
            COLOR_RGBA(background_r, background_g, background_b, background_a);
    }
}

/* The proc of the properties form: item is the form's item that was used, of which the five buttons act
   at once on swe_graphic_properties_object: Set Action, with the action the form shows, and the
   dialogs for its appearance, its animation, another image and turning the image. bitmap and rect are
   not read. Always returns 0. */
int __cdecl swe_GraphicPropertiesProc(bitmap *bitmap, bitmap_clip_rect *rect, int item)
{
    switch (item) {
    case GRAPHIC_ITEM_SET_ACTION:
        /* note: obj_ObjectSetAction does not know the two immediate actions, and takes a selected
           object's action away for them */
        obj_ObjectSetAction(*(int *)swe_graphic_properties_items[GRAPHIC_ITEM_ACTION].value,
                            &swe_graphic_properties_object->object);
        break;
    case GRAPHIC_ITEM_APPEARANCE:
        swe_GraphicAppearance(swe_graphic_properties_object);
        break;
    case GRAPHIC_ITEM_ANIMATION:
        swe_GraphicAnimation(swe_graphic_properties_object);
        break;
    case GRAPHIC_ITEM_IMPORT_IMAGE:
        swe_GraphicImportBitmapImage(swe_graphic_properties_object);
        break;
    case GRAPHIC_ITEM_MODIFY_IMAGE:
        swe_GraphicManipulate(swe_graphic_properties_object);
        break;
    }
    return 0;
}

/* Runs the appearance form over copies of the object's transparency, scaling, final opacity,
   transparent color, brightness and contrast, and when it returns 0 stores them back and updates the
   object. For an object with an image, no scaling gives the source rectangle the size of the object,
   and where it then reaches past the image both are cut off there. */
void __cdecl swe_GraphicAppearance(swe_graphic *object)
{
    swe_graphic *graphic = object;
    int transparency;
    int scaling;
    int opacity;
    int transparent_color;
    int brightness;
    int contrast;

    transparency = (graphic->image_flags & GRAPHIC_FLAG_EMBEDDED_ALPHA) != 0 &&
                           (graphic->image_flags & GRAPHIC_FLAG_PREMULTIPLIED) != 0 &&
                           (graphic->image_flags & GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE) != 0
                       ? GRAPHIC_TRANSPARENCY_ON_WHITE
                   : (graphic->image_flags & GRAPHIC_FLAG_EMBEDDED_ALPHA) != 0 &&
                           (graphic->image_flags & GRAPHIC_FLAG_PREMULTIPLIED) != 0
                       ? GRAPHIC_TRANSPARENCY_ON_BLACK
                   : (graphic->image_flags & GRAPHIC_FLAG_EMBEDDED_ALPHA) != 0
                       ? GRAPHIC_TRANSPARENCY_EMBEDDED
                   : (graphic->image_flags & GRAPHIC_FLAG_TRANSPARENT_COLOR) != 0
                       ? GRAPHIC_TRANSPARENCY_SIMPLE
                       : GRAPHIC_TRANSPARENCY_NONE;
    transparent_color = graphic->transparent_color;
    brightness = graphic->brightness;
    contrast = graphic->contrast;
    opacity = graphic->final_opacity;
    scaling = graphic->images != NULL && graphic->src.width == graphic->object.rect.width &&
                      graphic->src.height == graphic->object.rect.height
                  ? GRAPHIC_SCALING_NONE
              : (graphic->image_flags & GRAPHIC_FLAG_FAST_SCALE) != 0 ? GRAPHIC_SCALING_FAST
                                                                      : GRAPHIC_SCALING_SMOOTH;

    swe_graphic_appearance_items[0].value = &transparency;
    swe_graphic_appearance_items[3].value = &transparent_color;
    swe_graphic_appearance_items[4].value = &brightness;
    swe_graphic_appearance_items[5].value = &contrast;
    swe_graphic_appearance_items[1].value = &scaling;
    swe_graphic_appearance_items[2].value = &opacity;

    if (app_gui->dialog.form(NULL, &swe_graphic_appearance_form) == 0) {
        graphic->image_flags &= ~(GRAPHIC_FLAG_TRANSPARENT_COLOR | GRAPHIC_FLAG_EMBEDDED_ALPHA |
                                  GRAPHIC_FLAG_PREMULTIPLIED | GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE);
        switch (transparency) {
        case GRAPHIC_TRANSPARENCY_SIMPLE:
            graphic->image_flags |= GRAPHIC_FLAG_TRANSPARENT_COLOR;
            break;
        case GRAPHIC_TRANSPARENCY_EMBEDDED:
            graphic->image_flags |= GRAPHIC_FLAG_EMBEDDED_ALPHA;
            break;
        case GRAPHIC_TRANSPARENCY_ON_BLACK:
            graphic->image_flags |= GRAPHIC_FLAG_EMBEDDED_ALPHA | GRAPHIC_FLAG_PREMULTIPLIED;
            break;
        case GRAPHIC_TRANSPARENCY_ON_WHITE:
            graphic->image_flags |= GRAPHIC_FLAG_EMBEDDED_ALPHA | GRAPHIC_FLAG_PREMULTIPLIED |
                                    GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE;
            break;
        }
        graphic->transparent_color = transparent_color;
        graphic->brightness = brightness;
        graphic->contrast = contrast;
        graphic->final_opacity = opacity;

        if (scaling == GRAPHIC_SCALING_NONE && graphic->images != NULL) {
            graphic->src.width = graphic->object.rect.width;
            graphic->src.height = graphic->object.rect.height;
            if (graphic->src.x + graphic->src.width > graphic->image_width) {
                graphic->src.width = graphic->image_width - graphic->src.x;
                graphic->object.rect.width = graphic->src.width;
            }
            if (graphic->src.y + graphic->src.height > graphic->image_height) {
                graphic->src.height = graphic->image_height - graphic->src.y;
                graphic->object.rect.height = graphic->src.height;
            }
        } else if (scaling == GRAPHIC_SCALING_FAST) {
            graphic->image_flags |= GRAPHIC_FLAG_FAST_SCALE;
        } else {
            graphic->image_flags &= ~GRAPHIC_FLAG_FAST_SCALE;
        }
        swe_GraphicUpdate(graphic, 1);
    }
}

/* Runs the animation form over copies of the object's animation span, easing, slide distances,
   opacities and page flipping, and stores them back when it returns 0. */
void __cdecl swe_GraphicAnimation(swe_graphic *object)
{
    swe_graphic *graphic = object;
    int anim_start;
    int anim_duration;
    int ease_in;
    int ease_out;
    int slide_x;
    int slide_y;
    int start_opacity;
    int final_opacity;
    int pageflip;
    int frame_rate;
    int end_hold;
    int start_hold;

    anim_start = graphic->object.anim_start;
    anim_duration = graphic->object.anim_duration;
    ease_in = graphic->object.ease_in;
    ease_out = graphic->object.ease_out;
    slide_x = graphic->slide_x;
    slide_y = graphic->slide_y;
    start_opacity = graphic->start_opacity;
    final_opacity = graphic->final_opacity;
    pageflip = graphic->pageflip;
    frame_rate = graphic->frame_rate;
    end_hold = graphic->end_hold;
    start_hold = graphic->start_hold;

    swe_graphic_animation_items[0].value = &anim_start;
    swe_graphic_animation_items[1].value = &anim_duration;
    swe_graphic_animation_items[7].value = &ease_out;
    swe_graphic_animation_items[6].value = &ease_in;
    swe_graphic_animation_items[9].value = &slide_x;
    swe_graphic_animation_items[10].value = &slide_y;
    swe_graphic_animation_items[3].value = &start_opacity;
    swe_graphic_animation_items[4].value = &final_opacity;
    swe_graphic_animation_items[12].value = &pageflip;
    swe_graphic_animation_items[13].value = &frame_rate;
    swe_graphic_animation_items[15].value = &end_hold;
    swe_graphic_animation_items[16].value = &start_hold;

    if (app_gui->dialog.form(NULL, &swe_graphic_animation_form) == 0) {
        graphic->object.anim_start = anim_start;
        graphic->object.anim_duration = anim_duration;
        graphic->object.ease_out = ease_out;
        graphic->object.ease_in = ease_in;
        graphic->pageflip = pageflip;
        graphic->frame_rate = frame_rate;
        graphic->end_hold = end_hold;
        graphic->start_hold = start_hold;
        graphic->slide_x = slide_x;
        graphic->slide_y = slide_y;
        graphic->start_opacity = start_opacity;
        graphic->final_opacity = final_opacity;
    }
}

/* The object type's Import slot: asks for an image file, stores its directory and name in the object
   and loads it, and the object takes the image's size. Nothing happens when the user cancels. */
void __cdecl swe_GraphicImportBitmapImage(swe_graphic *object)
{
    swe_graphic *graphic = object;

    if (app_gui->dialog.get_file(NULL, "^f02Import Bitmap Image...", swe_graphic_import_dir, swe_graphic_import_file,
                                 &swe_graphic_import_filter, swe_graphic_import_dir, swe_graphic_import_file) == 0) {
        strcpy(graphic->image_dir, swe_graphic_import_dir);
        strcpy(graphic->image_file, swe_graphic_import_file);
        swe_GraphicLoadImage(graphic, graphic->image_dir, graphic->image_file, 1);
        graphic->drawn = 0;
    }
}

/* The object type's Export slot. Does nothing. */
void __cdecl swe_GraphicExport(void *object)
{
}

/* The object type's Drag slot: makes the drag of a corner crop the image instead of scaling it. With
   begin set it saves the image's source rectangle, the object's rectangle and the position *x, *y.
   Later calls, with begin clear, move the dragged corner of the source rectangle by the distance from
   the saved position, at the scale the object had then. The source rectangle stays inside the image and at
   least 1 by 1; where that stops it, *x or *y is set to the position that belongs to the limit. With
   the left alt key down, no image loaded or another handle, the saved source rectangle is put back.
   width and height are not read. Returns 0, so that the caller goes on with the object's own rectangle. */
int __cdecl swe_GraphicDrag(swe_graphic *object, int handle, int *x, int *y, int width, int height, int begin)
{
    swe_graphic *graphic = object;
    int image_width;
    int image_height;
    int asked_dx;
    int asked_dy;
    int dx;
    int dy;

    swe_graphic_drag_x = *x;
    swe_graphic_drag_y = *y;

    if (begin != 0) {
        swe_graphic_drag_src = graphic->src;
        swe_graphic_drag_object = graphic->object.rect;
        swe_graphic_drag_start_x = swe_graphic_drag_x;
        swe_graphic_drag_start_y = swe_graphic_drag_y;
        return 0;
    }

    if (app_keyboard->Query(KEY_LEFT_ALT) == 0 && graphic->images != NULL && handle >= OBJECT_HANDLE_TOP_LEFT &&
        handle <= OBJECT_HANDLE_BOTTOM_LEFT) {
        image_width = graphic->image_width;
        image_height = graphic->image_height;
        asked_dx = (swe_graphic_drag_x - swe_graphic_drag_start_x) * swe_graphic_drag_src.width /
                   swe_graphic_drag_object.width;
        dx = asked_dx;
        asked_dy = (swe_graphic_drag_y - swe_graphic_drag_start_y) * swe_graphic_drag_src.height /
                   swe_graphic_drag_object.height;
        dy = asked_dy;

        switch (handle) {
        case OBJECT_HANDLE_TOP_LEFT:
            if (swe_graphic_drag_src.x + dx < 0) {
                dx = -swe_graphic_drag_src.x;
            }
            if (swe_graphic_drag_src.width - dx < 1) {
                dx = swe_graphic_drag_src.width - 1;
            }
            if (swe_graphic_drag_src.y + dy < 0) {
                dy = -swe_graphic_drag_src.y;
            }
            if (swe_graphic_drag_src.height - dy < 1) {
                dy = swe_graphic_drag_src.height - 1;
            }
            graphic->src.x = swe_graphic_drag_src.x + dx;
            graphic->src.y = swe_graphic_drag_src.y + dy;
            graphic->src.width = swe_graphic_drag_src.width - dx;
            graphic->src.height = swe_graphic_drag_src.height - dy;
            break;

        case OBJECT_HANDLE_TOP_RIGHT:
            if (swe_graphic_drag_src.x + swe_graphic_drag_src.width + dx > image_width) {
                dx = image_width - swe_graphic_drag_src.x - swe_graphic_drag_src.width;
            }
            if (swe_graphic_drag_src.width + dx < 1) {
                dx = 1 - swe_graphic_drag_src.width;
            }
            if (swe_graphic_drag_src.y + dy < 0) {
                dy = -swe_graphic_drag_src.y;
            }
            if (swe_graphic_drag_src.height - dy < 1) {
                dy = swe_graphic_drag_src.height - 1;
            }
            graphic->src.width = swe_graphic_drag_src.width + dx;
            graphic->src.y = swe_graphic_drag_src.y + dy;
            graphic->src.height = swe_graphic_drag_src.height - dy;
            break;

        case OBJECT_HANDLE_BOTTOM_RIGHT:
            if (swe_graphic_drag_src.x + swe_graphic_drag_src.width + dx > image_width) {
                dx = image_width - swe_graphic_drag_src.x - swe_graphic_drag_src.width;
            }
            if (swe_graphic_drag_src.width + dx < 1) {
                dx = 1 - swe_graphic_drag_src.width;
            }
            if (swe_graphic_drag_src.y + swe_graphic_drag_src.height + dy > image_height) {
                dy = image_height - swe_graphic_drag_src.y - swe_graphic_drag_src.height;
            }
            if (swe_graphic_drag_src.height + dy < 1) {
                dy = 1 - swe_graphic_drag_src.height;
            }
            graphic->src.width = swe_graphic_drag_src.width + dx;
            graphic->src.height = swe_graphic_drag_src.height + dy;
            break;

        case OBJECT_HANDLE_BOTTOM_LEFT:
            if (swe_graphic_drag_src.x + dx < 0) {
                dx = -swe_graphic_drag_src.x;
            }
            if (swe_graphic_drag_src.width - dx < 1) {
                dx = swe_graphic_drag_src.width - 1;
            }
            if (swe_graphic_drag_src.y + swe_graphic_drag_src.height + dy > image_height) {
                dy = image_height - swe_graphic_drag_src.y - swe_graphic_drag_src.height;
            }
            if (swe_graphic_drag_src.height + dy < 1) {
                dy = 1 - swe_graphic_drag_src.height;
            }
            graphic->src.x = swe_graphic_drag_src.x + dx;
            graphic->src.width = swe_graphic_drag_src.width - dx;
            graphic->src.height = swe_graphic_drag_src.height + dy;
            break;
        }

        if (dx != asked_dx) {
            *x = swe_graphic_drag_object.width * dx / swe_graphic_drag_src.width + swe_graphic_drag_start_x;
        }
        if (dy != asked_dy) {
            *y = swe_graphic_drag_object.height * dy / swe_graphic_drag_src.height + swe_graphic_drag_start_y;
        }
    } else {
        graphic->src = swe_graphic_drag_src;
    }
    return 0;
}

/* The colour search bitmap_scale_8 calls. While swe_graphic_color_table is set it returns the palette
   index of the table's first box that holds (r, g, b), 0 when none does, and does not read palette,
   first and count. */
int __cdecl swe_GraphicFindColor(uint *palette, int first, int count, int r, int g, int b)
{
    if (swe_graphic_color_table != NULL) {
        return bitmap_find_color_box(swe_graphic_color_table, PALETTE_COLORS, (byte)r, (byte)g, (byte)b);
    }
    /* note: palette_find_color_wrapper only calls this function again, so without a table this never ends */
    return palette_find_color_wrapper(palette, first, count, r, g, b);
}

/* Empties the image cache: frees each entry's file name, frame bitmaps and bitmap array. */
void __cdecl swe_GraphicCacheFree(void)
{
    int index;
    int frame;

    for (index = 0; index < swe_graphic_cache_count; index++) {
        if (swe_graphic_cache[index].filename != NULL) {
            app_memory->free(swe_graphic_cache[index].filename, O_GRAPH_C_FILE, 1203);
        }
        swe_graphic_cache[index].filename = NULL;
        for (frame = 0; frame < swe_graphic_cache[index].frames; frame++) {
            if (swe_graphic_cache[index].bitmaps[frame] != NULL) {
                app_bitmap->free(&swe_graphic_cache[index].bitmaps[frame]);
            }
        }
        if (swe_graphic_cache[index].bitmaps != NULL) {
            app_memory->free(swe_graphic_cache[index].bitmaps, O_GRAPH_C_FILE, 1207);
        }
        swe_graphic_cache[index].bitmaps = NULL;
    }
    swe_graphic_cache_count = 0;
}

/* Loads the frames of an image file into object->images, each drawn at the object's size, and sets the
   object's palettes, format, image size and number of frames. The frames come from the image cache when it
   has all of the file's, else from the file, and then go into the cache. dir and file are put together as they are,
   and are not stored in the object.
   resize 0 keeps the object's source rectangle; any other value sets it to the whole image, cut where it
   would pass the screen's right or bottom edge from the object's place, and takes the transparent
   color from the first pixel of the last frame loaded; 1 also gives the object that size and clears the mirror and turn flags.
   Returns 0, also when file is empty (nothing is loaded then) and when a frame cannot be read (the frames
   from it on are not drawn); else the error of the file's opening, of its GetInfo, of the bitmap
   or of the image bank, or -1 when the bank gives no bitmap for a frame. */
int __cdecl swe_GraphicLoadImage(swe_graphic *object, char *dir, char *file, int resize)
{
    int format;
    int frames;
    bitmap *image; /* with from_file it is set before the loop over the frames, else in each turn of it */
    swe_graphic_cache_entry *entry;
    int width;
    int height;
    int from_file;
    int frame;
    int index;
    int display_width;
    int display_height;
    bitmap *frame_bitmap;
    int err;
    char path[264];
    void *anim; /* set, and read, only with from_file */
    int states;
    bitmap *screen;
    int swap;
    bitmap_color_box_entry color_table[PALETTE_COLORS];
    byte *colors;

    err = 0;
    object->num_frames = 1;
    if (file[0] == '\0') {
        return 0;
    }

    app_video->GetSize(&display_width, &display_height);
    sprintf(path, "%s%s", dir, file);
    entry = swe_GraphicCacheFind(path);
    if (entry == NULL) {
        from_file = 1;
        err = app_readanim->Open(&anim, path);
    } else {
        from_file = 0;
        err = 0;
    }
    if (err != 0) {
        return err;
    }

    if (from_file != 0) {
        err = app_readanim->GetInfo(anim, &width, &height, NULL, &format, &frames);
    } else {
        swe_GraphicCacheGetInfo(entry, &width, &height, &format, &frames);
        err = 0;
    }
    if (err == 0) {
        states = 1;
        if (from_file != 0) {
            entry = swe_GraphicCacheAdd(path, width, height, format, frames);
        }
        if ((object->image_flags & GRAPHIC_FLAG_ROLLOVER_IMAGE) != 0) {
            states++;
        }
        if ((object->image_flags & GRAPHIC_FLAG_ACTIVATION_IMAGE) != 0) {
            states++;
        }
        object->num_frames = (frames + states - 1) / states;

        if (object->images != NULL) {
            app_imagebank->free(&object->images);
        }

        if (resize != 0) {
            if (width > display_width - object->object.rect.x) {
                width = display_width - object->object.rect.x;
            }
            if (height > display_height - object->object.rect.y) {
                height = display_height - object->object.rect.y;
            }
            object->src.x = 0;
            object->src.y = 0;
            object->src.width = width;
            object->src.height = height;
            if (resize == 1) {
                object->object.rect.width = width;
                object->object.rect.height = height;
                object->image_flags &= ~(GRAPHIC_FLAG_MIRROR | GRAPHIC_FLAG_ROTATE_90 | GRAPHIC_FLAG_ROTATE_180);
            }
        }

        object->format = format;
        screen = app_video->GetBitmap();
        switch (format) {
        case 2: /* the types of two bytes a pixel without alpha */
        case 3:
        case 7:
        case 8:
            if (screen->bytes_per_pixel == 2) {
                format = BITMAP_TYPE_SCREEN;
            }
            break;
        case 4: /* the types of three bytes a pixel */
        case 9:
            if (screen->bytes_per_pixel >= 3) {
                format = BITMAP_TYPE_SCREEN;
            }
            break;
        }

        object->image_width = width;
        object->image_height = height;
        if ((object->image_flags & GRAPHIC_FLAG_ROTATE_90) != 0) {
            swap = object->image_width;
            object->image_width = object->image_height;
            object->image_height = swap;
        }

        if (from_file != 0) {
            err = app_bitmap->alloc(&image, width, height, format);
        } else {
            err = 0;
        }
        if (err == 0) {
            err = app_imagebank->create(&object->images, object->object.rect.width, object->object.rect.height, frames,
                                        1, format, IMAGEBANK_CACHE_ALL_RAW);
            if (err == 0) {
                for (frame = 0; frame < frames; frame++) {
                    frame_bitmap = app_imagebank->get_bitmap(object->images, frame, IMAGEBANK_MODIFY | IMAGEBANK_KEEP);
                    if (frame_bitmap == NULL) {
                        native_printf("%s line %d: Not enough memory to load all images frames.", O_GRAPH_C_FILE, 1489);
                        err = -1;
                        break;
                    }

                    if (from_file != 0) {
                        /* note: from the second frame on, image is the bitmap the turns and mirrors below left:
                           with GRAPHIC_FLAG_ROTATE_90 every second frame is read into a bitmap whose width and
                           height are exchanged, which has no room for the whole of a frame that is not square */
                        if (app_readanim->GetFrame(anim, image, object->palette) != 0) {
                            break;
                        }
                        swe_GraphicCachePutFrame(entry, frame, image, object->palette);
                    } else {
                        /* note: the copy made for the frame before is not freed; and a copy that cannot be
                           allocated is NULL, which nothing below tests */
                        image = swe_GraphicCopyBitmap(swe_GraphicCacheGetFrame(entry, frame, object->palette), format,
                                                      object->palette);
                    }

                    if (resize != 0) {
                        object->transparent_color = image->data[0];
                    }

                    /* the palette's entries, four bytes each: red, green, blue, alpha */
                    colors = (byte *)object->palette;
                    if ((object->image_flags & GRAPHIC_FLAG_EMBEDDED_ALPHA) == 0) {
                        for (index = 0; index < PALETTE_COLORS; index++) {
                            colors[index * 4 + 3] = (object->image_flags & GRAPHIC_FLAG_TRANSPARENT_COLOR) != 0 &&
                                                            index == object->transparent_color
                                                        ? 0
                                                        : 255;
                        }
                    } else if ((object->image_flags & GRAPHIC_FLAG_PREMULTIPLIED) != 0) {
                        if ((object->image_flags & GRAPHIC_FLAG_PREMULTIPLIED_ON_WHITE) != 0) {
                            for (index = 0; index < PALETTE_COLORS; index++) {
                                if (colors[index * 4 + 3] != 0) {
                                    colors[index * 4] =
                                        (byte)(255 - (255 - colors[index * 4]) * 255 / colors[index * 4 + 3]);
                                    colors[index * 4 + 1] =
                                        (byte)(255 - (255 - colors[index * 4 + 1]) * 255 / colors[index * 4 + 3]);
                                    colors[index * 4 + 2] =
                                        (byte)(255 - (255 - colors[index * 4 + 2]) * 255 / colors[index * 4 + 3]);
                                }
                            }
                        } else {
                            for (index = 0; index < PALETTE_COLORS; index++) {
                                if (colors[index * 4 + 3] != 0) {
                                    colors[index * 4] = (byte)(colors[index * 4] * 255 / colors[index * 4 + 3]);
                                    colors[index * 4 + 1] = (byte)(colors[index * 4 + 1] * 255 / colors[index * 4 + 3]);
                                    colors[index * 4 + 2] = (byte)(colors[index * 4 + 2] * 255 / colors[index * 4 + 3]);
                                }
                            }
                        }
                    }
                    palette_apply_contrast(colors, PALETTE_COLORS, object->contrast, object->brightness, colors);

                    for (index = 0; index < PALETTE_COLORS; index++) {
                        object->hilite_palette[index] = object->palette[index];
                    }
                    colors = (byte *)object->hilite_palette;
                    palette_apply_contrast(colors, PALETTE_COLORS, 45, 45, colors);

                    if ((object->image_flags & GRAPHIC_FLAG_ROTATE_90) != 0) {
                        swe_GraphicRotateImage90(&image, format);
                    }
                    if ((object->image_flags & GRAPHIC_FLAG_ROTATE_180) != 0 &&
                        (object->image_flags & GRAPHIC_FLAG_MIRROR) == 0) {
                        swe_GraphicMirrorImageVertically(&image, format);
                        swe_GraphicMirrorImage(&image, format);
                    } else if ((object->image_flags & GRAPHIC_FLAG_ROTATE_180) != 0) {
                        /* half a turn and a mirroring left to right come to a mirroring top to bottom */
                        swe_GraphicMirrorImageVertically(&image, format);
                    } else if ((object->image_flags & GRAPHIC_FLAG_MIRROR) != 0) {
                        swe_GraphicMirrorImage(&image, format);
                    }

                    if (object->object.rect.width == object->src.width &&
                        object->object.rect.height == object->src.height) {
                        bitmap_blit(frame_bitmap, NULL, -object->src.x, -object->src.y, image, object->palette);
                    } else if ((object->image_flags & GRAPHIC_FLAG_FAST_SCALE) != 0) {
                        bitmap_stretch_blit(frame_bitmap, NULL, 0, 0, object->object.rect.width,
                                            object->object.rect.height, image, object->src.x, object->src.y,
                                            object->src.width, object->src.height);
                    } else {
                        bitmap_build_color_boxes(color_table, object->palette, 0, PALETTE_COLORS);
                        swe_graphic_color_table = color_table;
                        bitmap_scale_8(frame_bitmap, image, 0, 0, frame_bitmap->width, frame_bitmap->height,
                                       object->src.x, object->src.y, object->src.width, object->src.height,
                                       object->palette, 0, PALETTE_COLORS);
                        swe_graphic_color_table = NULL;
                    }
                }
            } else {
                native_printf("%s line %d: Can't allocate bitmaps.", O_GRAPH_C_FILE, 1607);
            }
            /* note: for a cached file image has no value yet when the bank or its first bitmap failed */
            app_bitmap->free(&image);
        } else {
            native_printf("%s line %d: Can't allocate bitmap.", O_GRAPH_C_FILE, 1611);
        }
    } else {
        native_printf("%s line %d: Image file is mangled.", O_GRAPH_C_FILE, 1612);
    }
    if (from_file != 0) {
        app_readanim->Close(&anim);
    }
    return err;
}

/* Returns a new bitmap of the given type with a copy of image, whose pixels are converted through
   palette where they are indexes and the types differ, or NULL when it cannot be allocated. */
bitmap * __cdecl swe_GraphicCopyBitmap(bitmap *image, int format, uint *palette)
{
    bitmap *copy;

    if (app_bitmap->alloc(&copy, image->width, image->height, format) != 0) {
        return NULL;
    }
    bitmap_blit(copy, NULL, 0, 0, image, palette);
    return copy;
}

/* Returns the first image cache entry with the file's name, compared without case, or NULL when there is
   none or one of its frames is missing. */
swe_graphic_cache_entry * __cdecl swe_GraphicCacheFind(char *filename)
{
    int index;
    int frame;

    for (index = 0; index < swe_graphic_cache_count; index++) {
        /* note: an entry swe_GraphicCacheAdd failed to fill is counted, and its name can be NULL here */
        if (_strcmpi(swe_graphic_cache[index].filename, filename) == 0) {
            for (frame = 0; frame < swe_graphic_cache[index].frames; frame++) {
                if (swe_graphic_cache[index].bitmaps[frame] == NULL) {
                    return NULL;
                }
            }
            return &swe_graphic_cache[index];
        }
    }
    return NULL;
}

/* Returns a cache entry's bitmap of a frame, which stays the cache's, and copies the entry's palette to
   palette unless that is NULL. Returns NULL without an entry. */
bitmap * __cdecl swe_GraphicCacheGetFrame(swe_graphic_cache_entry *entry, int frame, uint *palette)
{
    if (entry == NULL) {
        return NULL;
    }
    if (palette != NULL) {
        memcpy(palette, entry->palette, PALETTE_BYTES);
    }
    return entry->bitmaps[frame];
}

/* Stores a copy of a frame's bitmap, in the entry's format, and of its palette in a cache entry; the
   entry has one palette, the last one stored. Nothing happens without an entry; when the copy cannot be
   allocated the frame stays missing and the palette as it was. */
void __cdecl swe_GraphicCachePutFrame(swe_graphic_cache_entry *entry, int frame, bitmap *image, uint *palette)
{
    if (entry == NULL) {
        return;
    }
    entry->bitmaps[frame] = swe_GraphicCopyBitmap(image, entry->format, palette);
    if (entry->bitmaps[frame] == NULL) {
        return;
    }
    memcpy(entry->palette, palette, PALETTE_BYTES);
}

/* Takes the next free image cache entry for a file and gives it an array of frames, all missing yet.
   Returns NULL when the cache is full or out of memory. */
swe_graphic_cache_entry * __cdecl swe_GraphicCacheAdd(char *filename, int width, int height, int format, int frames)
{
    swe_graphic_cache_entry *entry;
    int frame;

    if (swe_graphic_cache_count == GRAPHIC_CACHE_SIZE) {
        return NULL;
    }
    /* note: the entry stays counted when an allocation below fails, with NULL for its name */
    entry = &swe_graphic_cache[swe_graphic_cache_count];
    swe_graphic_cache_count++;

    entry->filename = app_memory->alloc(strlen(filename) + 1, O_GRAPH_C_FILE, 1255);
    if (entry->filename == NULL) {
        return NULL;
    }
    strcpy(entry->filename, filename);
    entry->bitmaps = app_memory->alloc(frames * sizeof(bitmap *), O_GRAPH_C_FILE, 1258);
    if (entry->bitmaps == NULL) {
        if (entry->filename != NULL) {
            app_memory->free(entry->filename, O_GRAPH_C_FILE, 1260);
        }
        entry->filename = NULL;
        return NULL;
    }
    entry->width = width;
    entry->height = height;
    entry->format = format;
    entry->frames = frames;
    for (frame = 0; frame < frames; frame++) {
        entry->bitmaps[frame] = NULL;
    }
    return entry;
}

/* Gives a cache entry's width, height, format and number of frames, each only where its pointer is not
   NULL. Nothing is written without an entry. */
void __cdecl swe_GraphicCacheGetInfo(swe_graphic_cache_entry *entry, int *width, int *height, int *format, int *frames)
{
    if (entry == NULL) {
        return;
    }
    if (width != NULL) {
        *width = entry->width;
    }
    if (height != NULL) {
        *height = entry->height;
    }
    if (format != NULL) {
        *format = entry->format;
    }
    if (frames != NULL) {
        *frames = entry->frames;
    }
}

/* Replaces *image by a copy of the given type mirrored left to right, and frees the old bitmap. Returns
   0, or -1 with *image unchanged when the copy cannot be allocated. */
int __cdecl swe_GraphicMirrorImage(bitmap **image, int format)
{
    bitmap *work;
    bitmap *mirrored;

    if (app_bitmap->alloc(&work, (*image)->width, (*image)->height, format) == 0) {
        bitmap_blit_flip_x(work, NULL, 0, 0, *image, NULL);
        mirrored = work;
        work = *image;
        *image = mirrored;
        app_bitmap->free(&work);
        return 0;
    }
    native_printf("%s line %d: Can't alloc work bitmap.", O_GRAPH_C_FILE, 1643);
    return -1;
}

/* Replaces *image by a copy of the given type mirrored top to bottom, and frees the old bitmap. Returns
   0, or -1 with *image unchanged when the copy cannot be allocated. */
int __cdecl swe_GraphicMirrorImageVertically(bitmap **image, int format)
{
    bitmap *work;
    bitmap *mirrored;

    if (app_bitmap->alloc(&work, (*image)->width, (*image)->height, format) == 0) {
        bitmap_blit_flip_y(work, NULL, 0, 0, *image, NULL);
        mirrored = work;
        work = *image;
        *image = mirrored;
        app_bitmap->free(&work);
        return 0;
    }
    native_printf("%s line %d: Can't alloc work bitmap.", O_GRAPH_C_FILE, 1667);
    return -1;
}

/* Replaces *image by a copy of the given type turned 90 degrees clockwise, its width and height
   exchanged, and frees the old bitmap. Returns 0, or -1 with *image unchanged when the copy cannot be
   allocated. */
int __cdecl swe_GraphicRotateImage90(bitmap **image, int format)
{
    bitmap *work;
    bitmap *turned;

    if (app_bitmap->alloc(&work, (*image)->height, (*image)->width, format) == 0) {
        bitmap_blit_rotate_90(work, NULL, 0, 0, *image, NULL);
        turned = work;
        work = *image;
        *image = turned;
        app_bitmap->free(&work);
        return 0;
    }
    native_printf("%s line %d: Can't alloc work bitmap.", O_GRAPH_C_FILE, 1691);
    return -1;
}

/* The object type's Activate slot. Does nothing and returns 0. */
int __cdecl swe_GraphicActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* The object type's SetVal slot; any id not listed is ignored. Returns 0.
   GRAPHIC_SETVAL_source_image: p3 and p4 are the strings of the directory and the file to load, unless they are the
   object's own; with p5 the object takes the image's size, without it the image is scaled to the object's.
   GRAPHIC_SETVAL_clone: p3 is the graphic object to take the image and the settings from, or 0.
   GRAPHIC_SETVAL_render_frame: p3 is the frame to show.
   GRAPHIC_SETVAL_clear: frees the images.
   GRAPHIC_SETVAL_bricon: p3 is the brightness, p4 the contrast; the image is loaded again.
   GRAPHIC_SETVAL_final_opacity: p3 is the final opacity.
   GRAPHIC_SETVAL_rotate_flip: p3 has the ORIENTATION_ bits; the image is loaded again if they change.
   GRAPHIC_SETVAL_source_cr: p3 and p4 are the source rectangle's x and y, p5 and p6 its width and height,
   each kept where not above 0; the image is not loaded again.
   OBJECT_SETVAL_slide: moves the object to p3, p4, where it slides from its old place, starting p5
   milliseconds from now and taking p6. */
int __cdecl swe_GraphicSetVal(swe_graphic *object, int what, int p3, int p4, int p5, int p6)
{
    swe_graphic *graphic = object;
    swe_graphic *from;
    uint old_flags;

    switch (what) {
    case GRAPHIC_SETVAL_source_image:
        /* note: the new names are not stored in the object, so the next reload takes the old file */
        if (_strcmpi((char *)p3, graphic->image_dir) != 0 || _strcmpi((char *)p4, graphic->image_file) != 0) {
            swe_GraphicLoadImage(graphic, (char *)p3, (char *)p4, p5 != 0 ? 1 : 2);
        }
        graphic->drawn = 0;
        break;

    case GRAPHIC_SETVAL_clone:
        if (p3 != 0) {
            from = (swe_graphic *)p3;
            graphic->object.rect.width = from->object.rect.width;
            graphic->object.rect.height = from->object.rect.height;
            graphic->object.hitpoly[0] = from->object.hitpoly[0] + graphic->object.rect.x - from->object.rect.x;
            graphic->object.hitpoly[2] = from->object.hitpoly[2] + graphic->object.rect.x - from->object.rect.x;
            graphic->object.hitpoly[4] = from->object.hitpoly[4] + graphic->object.rect.x - from->object.rect.x;
            graphic->object.hitpoly[6] = from->object.hitpoly[6] + graphic->object.rect.x - from->object.rect.x;
            graphic->object.hitpoly[1] = from->object.hitpoly[1] + graphic->object.rect.y - from->object.rect.y;
            graphic->object.hitpoly[3] = from->object.hitpoly[3] + graphic->object.rect.y - from->object.rect.y;
            graphic->object.hitpoly[5] = from->object.hitpoly[5] + graphic->object.rect.y - from->object.rect.y;
            graphic->object.hitpoly[7] = from->object.hitpoly[7] + graphic->object.rect.y - from->object.rect.y;
            graphic->object.border_thickness = from->object.border_thickness;
            graphic->object.border_spacing = from->object.border_spacing;
            graphic->object.border_color = from->object.border_color;
            graphic->object.foreground_color = from->object.foreground_color;
            graphic->object.background_color = from->object.background_color;
            graphic->object.anim_start = from->object.anim_start;
            graphic->object.anim_duration = from->object.anim_duration;
            graphic->object.ease_out = from->object.ease_out;
            graphic->object.ease_in = from->object.ease_in;
            graphic->object.activate_sound = from->object.activate_sound;
            graphic->object.rollover_sound = from->object.rollover_sound;
            graphic->object.unrollover_sound = from->object.unrollover_sound;
            graphic->src = from->src;
            graphic->image_width = from->image_width;
            graphic->image_height = from->image_height;
            strcpy(graphic->image_dir, from->image_dir);
            strcpy(graphic->image_file, from->image_file);
            graphic->frame = from->frame;
            graphic->reverse = from->reverse;
            graphic->hold = from->hold;
            graphic->last_time = from->last_time;
            graphic->frame_time = from->frame_time;
            graphic->pageflip = from->pageflip;
            graphic->frame_rate = from->frame_rate;
            graphic->end_hold = from->end_hold;
            graphic->start_hold = from->start_hold;
            graphic->slide_x = from->slide_x;
            graphic->slide_y = from->slide_y;
            graphic->start_opacity = from->start_opacity;
            graphic->final_opacity = from->final_opacity;
            graphic->brightness = from->brightness;
            graphic->contrast = from->contrast;
            graphic->transparent_color = from->transparent_color;
            graphic->image_flags = from->image_flags;
            swe_GraphicLoadImage(graphic, graphic->image_dir, graphic->image_file, 0);
        }
        graphic->drawn = 0;
        break;

    case GRAPHIC_SETVAL_render_frame:
        if (graphic->frame != p3) {
            graphic->frame = p3;
            graphic->drawn = 0;
        }
        break;

    case GRAPHIC_SETVAL_clear:
        if (graphic->images != NULL) {
            app_imagebank->free(&graphic->images);
        }
        graphic->drawn = 0;
        break;

    case GRAPHIC_SETVAL_bricon:
        graphic->brightness = p3;
        graphic->contrast = p4;
        swe_GraphicUpdate(graphic, 1);
        break;

    case GRAPHIC_SETVAL_final_opacity:
        graphic->final_opacity = p3;
        graphic->drawn = 0;
        break;

    case GRAPHIC_SETVAL_rotate_flip:
        old_flags = graphic->image_flags;
        if ((p3 & ORIENTATION_MIRROR) != 0) {
            graphic->image_flags |= GRAPHIC_FLAG_MIRROR;
        } else {
            graphic->image_flags &= ~GRAPHIC_FLAG_MIRROR;
        }
        if ((p3 & ORIENTATION_TURN_90) != 0) {
            graphic->image_flags |= GRAPHIC_FLAG_ROTATE_90;
        } else {
            graphic->image_flags &= ~GRAPHIC_FLAG_ROTATE_90;
        }
        if ((p3 & ORIENTATION_TURN_180) != 0) {
            graphic->image_flags |= GRAPHIC_FLAG_ROTATE_180;
        } else {
            graphic->image_flags &= ~GRAPHIC_FLAG_ROTATE_180;
        }
        if (old_flags != graphic->image_flags) {
            swe_GraphicUpdate(graphic, 1);
        }
        break;

    case GRAPHIC_SETVAL_source_cr:
        graphic->src.x = p3;
        graphic->src.y = p4;
        if (p5 > 0) {
            graphic->src.width = p5;
        }
        if (p6 > 0) {
            graphic->src.height = p6;
        }
        graphic->drawn = 0;
        break;

    case OBJECT_SETVAL_slide:
        graphic->slide_x = object->object.rect.x - p3;
        graphic->slide_y = object->object.rect.y - p4;
        object->object.rect.x = p3;
        object->object.rect.y = p4;
        object->object.anim_start = GetTime() + p5;
        object->object.anim_duration = p6;
        graphic->drawn = 0;
        break;
    }
    return 0;
}

/* The object type's GetVal slot: stores a value's parts through the pointers that are not NULL; any id
   not listed is ignored. Returns 0.
   GRAPHIC_GETVAL_source_image: p3 and p4 take the addresses of the object's own directory and file strings.
   GRAPHIC_GETVAL_render_frame: p3 takes the frame, p4 the number of frames.
   GRAPHIC_GETVAL_bricon: p3 takes the brightness, p4 the contrast.
   GRAPHIC_GETVAL_final_opacity: p3 takes the final opacity.
   GRAPHIC_GETVAL_rotate_flip: p3 takes the ORIENTATION_ bits.
   GRAPHIC_GETVAL_source_cr: p3 to p6 take the source rectangle's x, y, width and height. */
int __cdecl swe_GraphicGetVal(void *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    swe_graphic *graphic = object;

    switch (what) {
    case GRAPHIC_GETVAL_source_image:
        if (p3 != NULL) {
            *(char **)p3 = graphic->image_dir;
        }
        if (p4 != NULL) {
            *(char **)p4 = graphic->image_file;
        }
        break;
    case GRAPHIC_GETVAL_render_frame:
        if (p3 != NULL) {
            *(int *)p3 = graphic->frame;
        }
        if (p4 != NULL) {
            *(int *)p4 = graphic->num_frames;
        }
        break;
    case GRAPHIC_GETVAL_bricon:
        if (p3 != NULL) {
            *(int *)p3 = graphic->brightness;
        }
        if (p4 != NULL) {
            *(int *)p4 = graphic->contrast;
        }
        break;
    case GRAPHIC_GETVAL_final_opacity:
        if (p3 != NULL) {
            *(int *)p3 = graphic->final_opacity;
        }
        break;
    case GRAPHIC_GETVAL_rotate_flip:
        if (p3 != NULL) {
            *(int *)p3 = ((graphic->image_flags & GRAPHIC_FLAG_MIRROR) != 0 ? ORIENTATION_MIRROR : 0) |
                         ((graphic->image_flags & GRAPHIC_FLAG_ROTATE_90) != 0 ? ORIENTATION_TURN_90 : 0) |
                         ((graphic->image_flags & GRAPHIC_FLAG_ROTATE_180) != 0 ? ORIENTATION_TURN_180 : 0);
        }
        break;
    case GRAPHIC_GETVAL_source_cr:
        if (p3 != NULL) {
            *(int *)p3 = graphic->src.x;
        }
        if (p4 != NULL) {
            *(int *)p4 = graphic->src.y;
        }
        if (p5 != NULL) {
            *(int *)p5 = graphic->src.width;
        }
        if (p6 != NULL) {
            *(int *)p6 = graphic->src.height;
        }
        break;
    }
    return 0;
}
