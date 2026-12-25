#include "rs3d_decls.h"

/* o_anim.c: the animation object of a Sweet view (tag ANIM), which plays an animation file with INSANE's
   player, a frame whenever the player has one due. A normal animation is drawn into the view's bitmap with
   the other objects; a direct blit or sound animation is played by swe_AnimAnimate, its frames going
   straight to the screen. Scripts set the file and the frame rate with swe_AnimSetVal and ask with
   swe_AnimGetVal whether it is still playing. It registers with LecShare as "LECMODULE=swe_anim" and
   "SCROBJECT=anim". */

/* swe_anim.anim_flags; an object with neither is a normal one */
#ifndef SWE_ANIM_DIRECT_BLIT
#define SWE_ANIM_DIRECT_BLIT 0x1u
#endif
#ifndef SWE_ANIM_SOUND
#define SWE_ANIM_SOUND 0x2u
#endif

/* the values swe_AnimSetVal and swe_AnimGetVal know, by the names the program gives its scripts */
#ifndef ANIM_SETVAL_source_anim
#define ANIM_SETVAL_source_anim 1
#endif
#ifndef ANIM_GETVAL_stream_status
#define ANIM_GETVAL_stream_status 2
#endif
#ifndef ANIM_SETVAL_framerate
#define ANIM_SETVAL_framerate 3
#endif

/* the flags swe_AnimUpdate opens a player with: the bitmap is not cleared before a frame is drawn, and the
   rate stays the one given, whatever the file's header says */
#ifndef PLAY_FLAG_NO_CLEAR
#define PLAY_FLAG_NO_CLEAR 0x4
#endif
#ifndef PLAY_FLAG_KEEP_RATE
#define PLAY_FLAG_KEEP_RATE 0x8
#endif

/* what next_frame returns, among others: a frame drawn, one drawn that is numbered below 10, the last one, no
   data yet */
#ifndef READ_DRAWN
#define READ_DRAWN 0
#endif
#ifndef READ_DRAWN_EARLY
#define READ_DRAWN_EARLY 1
#endif
#ifndef READ_LAST
#define READ_LAST 4
#endif
#ifndef READ_WAITING
#define READ_WAITING 5
#endif

/* the tags of blocky16_config's list */
#ifndef BLOCKY16_TAG_END
#define BLOCKY16_TAG_END 0
#endif
#ifndef BLOCKY16_TAG_SET_BLIT_HOOK
#define BLOCKY16_TAG_SET_BLIT_HOOK 1
#endif
#ifndef BLOCKY16_TAG_GET_FRAME_BITMAP
#define BLOCKY16_TAG_GET_FRAME_BITMAP 3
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

/* Keeps the LecShare service table and the config string, and registers the module's own interface
   and its screen object type, "anim". Returns 0. */
int __cdecl swe_AnimRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_anim_lecshare = lecshare;
    swe_anim_module_config = config;
    swe_anim_lecshare->Register("LECMODULE=swe_anim", &swe_anim_lecmodule_interface);
    swe_anim_lecshare->Register("SCROBJECT=anim", &swe_anim_interface);
    return 0;
}

/* Takes back the two interfaces swe_AnimRegister registered, the last one first. */
void __cdecl swe_AnimUnregister(void)
{
    swe_anim_lecshare->Unregister("SCROBJECT=anim");
    swe_anim_lecshare->Unregister("LECMODULE=swe_anim");
}

/* The module's Startup slot: nothing to do. Returns 0. */
int __cdecl swe_AnimStartup(void)
{
    return 0;
}

/* The module's Shutdown slot: nothing to do. */
void __cdecl swe_AnimShutdown(void)
{
}

/* Returns one of the texts that describe the object type, by number; an empty string for a number
   it does not know. */
char * __cdecl swe_AnimDescribe(int what)
{
    switch (what) {
    case DESCRIBE_NAME:
        return "Animation";
    case DESCRIBE_SHORT_DESCRIPTION:
        return "Animation Screen Object (Short description)";
    case DESCRIBE_LONG_DESCRIPTION:
        return "Animation Screen Object (Long description)";
    case DESCRIBE_TAG:
        return "ANIM";
    case DESCRIBE_OBJECT_NAME:
        return "Animation";
    case DESCRIBE_KEY:
        return "a";
    default:
        return "";
    }
}

/* Allocates an anim object, cleared but for its frame rate and its two buffer sizes, and stores it
   through object. Returns 0, or -1 when there is no memory; *object is NULL then. */
int __cdecl swe_AnimAlloc(swe_anim **object)
{
    swe_anim *anim;
    int result;

    *object = app_memory->alloc(sizeof(swe_anim), "D:\\Scoundrel\\Code\\Fett\\source\\O_anim.c", 176);
    result = *object != NULL ? 0 : -1;
    if (result != 0) {
        return result;
    }
    anim = *object;
    memory_fill(*object, 0, sizeof(swe_anim));
    anim->frame_rate = 12;
    anim->spool_size = 512000;
    anim->max_frame_size = 512000;
    return 0;
}

/* Closes the object's animation, frees the object and clears the caller's pointer to it. A NULL
   object is only reported. */
void __cdecl swe_AnimFree(swe_anim **handle)
{
    /* note: reads through handle before the test for a NULL handle below */
    swe_anim *anim = *handle;

    FUN_004f39cc();
    if (handle == NULL) {
        native_printf("%s line %d: Free Null handle.", "D:\\Scoundrel\\Code\\Fett\\source\\O_anim.c", 215);
        return;
    }
    if (anim == NULL) {
        native_printf("%s line %d: Free Null object.", "D:\\Scoundrel\\Code\\Fett\\source\\O_anim.c", 216);
        return;
    }
    if (anim->anim != NULL) {
        app_animplay->close((void **)&anim->anim);
    }
    if (*handle != NULL) {
        app_memory->free(*handle, "D:\\Scoundrel\\Code\\Fett\\source\\O_anim.c", 226);
    }
    *handle = NULL;
}

/* Reads the object's own part of a view file, the six lines swe_AnimSave writes, and makes the
   animation it names the current one; swe_AnimUpdate is what opens it. Returns 0. */
int __cdecl swe_AnimLoad(void *file, swe_anim *object)
{
    swe_anim *anim = object;

    /* the "ANIM" line, read over by the next */
    app_file->gets(file, swe_anim_line, 199);
    app_file->gets(file, swe_anim_line, 199);
    sscanf(swe_anim_line, "%lx %d %d", &anim->anim_flags, &anim->frame_rate, &anim->field_0x3f4);
    app_file->gets(file, swe_anim_line, 79);
    sscanf(swe_anim_line, "%ld %ld %d %d %d", &anim->max_frame_size, &anim->spool_size, &anim->xshift,
           &anim->yshift, &anim->once);
    /* a line without a value, read over by the next */
    app_file->gets(file, swe_anim_line, 79);
    app_file->gets(file, swe_anim_line, 79);
    str_CopyLine(anim->anim_dir, str_SkipTokens(swe_anim_line, 0));
    app_file->gets(file, swe_anim_line, 79);
    str_CopyLine(anim->anim_file, str_SkipTokens(swe_anim_line, 0));
    strcpy(anim->cur_anim_dir, anim->anim_dir);
    strcpy(anim->cur_anim_file, anim->anim_file);
    return 0;
}

/* Writes the object's own part of a view file, each line indented by indent spaces: the word ANIM,
   the flags, the frame rate and field_0x3f4, the buffer sizes, the shifts and once, an empty line, and the
   directory and the file of the animation. Returns 0. */
int __cdecl swe_AnimSave(void *file, swe_anim *object, int indent)
{
    swe_anim *anim = object;
    char indent_text[80];
    int i;

    indent_text[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_text, " ");
    }
    app_file->printf(file, "%sANIM\n", indent_text);
    app_file->printf(file, "%s   %lx %d %d\n", indent_text, anim->anim_flags, anim->frame_rate,
                     anim->field_0x3f4);
    app_file->printf(file, "%s   %ld %ld %d %d %d\n", indent_text, anim->max_frame_size,
                     anim->spool_size, anim->xshift, anim->yshift, anim->once);
    app_file->printf(file, "%s   \n", indent_text);
    app_file->printf(file, "%s   %s\n", indent_text, anim->anim_dir);
    app_file->printf(file, "%s   %s\n", indent_text, anim->anim_file);
    return 0;
}

/* The object type's BeginUpdateLinks slot: nothing to do. */
void __cdecl swe_AnimBeginUpdateLinks(void)
{
}

/* The object type's EndUpdateLinks slot: nothing to do. */
void __cdecl swe_AnimEndUpdateLinks(void)
{
}

/* The object type's UpdateLinks slot: an anim object has no links to update. */
void __cdecl swe_AnimUpdateLinks(void *object)
{
}

/* Closes the object's animation and opens the current one, cur_anim_dir and cur_anim_file, from its
   start; with an empty cur_anim_file none is open afterwards. The object counts as not drawn yet.
   flag is not read. */
void __cdecl swe_AnimUpdate(swe_anim *object, int flag)
{
    swe_anim *anim = object;
    char path[264];

    if (anim->anim != NULL) {
        app_animplay->close((void **)&anim->anim);
    }
    FUN_004f39cc();
    if (anim->cur_anim_file[0] != '\0') {
        sprintf(path, "%s%s", anim->cur_anim_dir, anim->cur_anim_file);
        if (app_animplay->open((void **)&anim->anim, path, anim->frame_rate != 0 ? anim->frame_rate : 1,
                               anim->spool_size, anim->max_frame_size,
                               PLAY_FLAG_NO_CLEAR | PLAY_FLAG_KEEP_RATE) == 0) {
            anim->done = 0;
            if ((anim->anim_flags & SWE_ANIM_SOUND) == 0) {
                FUN_004f39cc();
            }
        }
    }
    anim->drawn = 0;
}

/* The object type's Animate slot. A normal animation is only marked for drawing here, by merging its
   rectangle into the dirty rectangles, when it was not drawn yet or its player is ready for a
   frame (frame_due returns nonzero while the player waits for data or a tick of its timer is pending).
   A direct blit or sound animation plays from here instead, its frames going to the screen through
   swe_AnimBlitVideo, until it is done. progress, force and time are not read. */
void __cdecl swe_AnimAnimate(swe_anim *object, int progress, int force, int time)
{
    int dirty = 0;
    swe_anim *anim = object;
    uint blit_flags;
    uint frame_flags;
    int tries;
    int state;
    uint *palette;
    bitmap *screen;
    int x;
    int y;

    if (anim->drawn == 0) {
        dirty = 1;
    } else if (anim->anim != NULL) {
        if ((anim->anim_flags & (SWE_ANIM_DIRECT_BLIT | SWE_ANIM_SOUND)) != 0) {
            if (app_animplay->frame_due(anim->anim) != 0 && anim->done == 0) {
                blit_flags = 0;
                frame_flags = 0;
                tries = 4;
                blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, swe_AnimBlitVideo, BLOCKY16_TAG_END);
                do {
                    palette = app_video->PaletteGet();
                    y = anim->object.rect.y - anim->yshift;
                    x = anim->object.rect.x - anim->xshift;
                    screen = app_video->GetBitmap();
                    state = app_animplay->next_frame(anim->anim, screen, &anim->object.rect, x, y, palette,
                                                     &blit_flags, &frame_flags, 1, 0);
                } while (tries-- != 0 && blit_flags == 0 && app_animplay->frame_due(anim->anim) != 0 &&
                         (state == READ_WAITING || state == READ_DRAWN ||
                          state == READ_DRAWN_EARLY));
                blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, NULL, BLOCKY16_TAG_END);
                if (state == READ_LAST) {
                    /* note: both branches are the same, so a loop ends like the others */
                    if (anim->once == 0) {
                        anim->done = 1;
                    } else {
                        anim->done = 1;
                    }
                }
                if (state < 0 || anim->frame_rate == 0) {
                    FUN_004f39cc();
                    anim->done = 1;
                }
            }
        } else {
            dirty = app_animplay->frame_due(anim->anim);
        }
    }
    if (dirty != 0) {
        if ((anim->anim_flags & SWE_ANIM_SOUND) == 0 && (anim->anim_flags & SWE_ANIM_DIRECT_BLIT) == 0) {
            swe_DirtyRectMerge(&anim->object.rect);
        }
        anim->drawn = 1;
    }
}

/* The object type's Draw slot: asks the player for the animation's next frame, drawn into bitmap and
   clipped to the part of the object inside rect; when the animation is done, or next_frame leaves
   its blit flags at 0, it blits the decoder's last frame again. Without an open animation it does
   that only for a frame rate of 0. A sound animation draws nothing, nor does an object outside
   rect. color and edit are not read. */
void __cdecl swe_AnimDraw(swe_anim *object, bitmap *bitmap, bitmap_clip_rect *rect, int color, int edit)
{
    swe_anim *anim = object;
    bitmap_clip_rect clip;
    uint palette[256];
    uint blit_flags;
    uint frame_flags;
    int state;

    swe_anim_draw_bitmap = bitmap;
    if ((anim->anim_flags & SWE_ANIM_SOUND) != 0) {
        return;
    }
    /* note: without a rect, clip is used below without a value */
    if (rect != NULL && rect_intersect(&clip, &anim->object.rect, rect) != 0) {
        return;
    }
    if (anim->anim != NULL) {
        blit_flags = 0;
        frame_flags = 0;
        if (anim->done == 0) {
            blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, swe_AnimBlit, BLOCKY16_TAG_END);
            state = app_animplay->next_frame(anim->anim, bitmap, &clip, anim->object.rect.x - anim->xshift,
                                             anim->object.rect.y - anim->yshift, palette, &blit_flags,
                                             &frame_flags, 1, 0);
            blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, NULL, BLOCKY16_TAG_END);
        }
        if (blit_flags == 0) {
            swe_AnimBlit(bitmap, &clip, anim->object.rect.x - anim->xshift, anim->object.rect.y - anim->yshift, NULL,
                         NULL, NULL);
        }
        /* note: state has no value here when the animation was done already; all it can do then is
           set done again */
        if (state == READ_LAST) {
            /* note: both branches are the same, so a loop ends like the others */
            if (anim->once == 0) {
                anim->done = 1;
            } else {
                anim->done = 1;
            }
        }
        if (state < 0 || anim->frame_rate == 0) {
            FUN_004f39cc();
            anim->done = 1;
        }
    } else if (anim->frame_rate == 0) {
        swe_AnimBlit(bitmap, &clip, anim->object.rect.x, anim->object.rect.y, NULL, NULL, NULL);
    }
}

/* The object type's Modify slot: opens the object's animation again from its start. */
void __cdecl swe_AnimModify(swe_anim *object)
{
    swe_AnimUpdate(object, 1);
}

/* The object type's Properties slot: asks for the kind of animation, the vertical shift, the frame
   rate and the two buffer sizes in a dialog and, when it returns 0, stores them and opens the
   animation again. */
void __cdecl swe_AnimProperties(swe_anim *object)
{
    swe_anim *anim = object;
    int max_frame_size = anim->max_frame_size;
    int spool_size = anim->spool_size;
    int frame_rate = anim->frame_rate;
    /* the choice's index: normal, direct blit and sound, each as a loop, then each played once */
    int type = ((anim->anim_flags & SWE_ANIM_SOUND) != 0 ? 2 : (anim->anim_flags & SWE_ANIM_DIRECT_BLIT) != 0) +
               (anim->once != 0 ? 3 : 0);
    int yshift = anim->yshift;

    if (app_gui->dialog.get_values(NULL, "Anim Properties", 5,
                                   "Type\tNormal Loop\tDirect Blit Loop\tSound Loop\tNormal Once\tDirect Once\tSound Once",
                                   &type, 0, -5,
                                   "YShift", &yshift, 0, 100,
                                   "Frame Rate", &frame_rate, 0, 50,
                                   "Spool Size", &spool_size, 64000, 2000000,
                                   "Max Frame Size", &max_frame_size, 64000, 2000000) == 0) {
        anim->yshift = yshift;
        anim->max_frame_size = max_frame_size;
        anim->spool_size = spool_size;
        anim->frame_rate = frame_rate;
        anim->anim_flags &= ~SWE_ANIM_DIRECT_BLIT;
        anim->anim_flags &= ~SWE_ANIM_SOUND;
        if (type % 3 == 2) {
            anim->anim_flags |= SWE_ANIM_SOUND;
        } else if (type % 3 == 1) {
            anim->anim_flags |= SWE_ANIM_DIRECT_BLIT;
        }
        if (type >= 3) {
            anim->once = 1;
        } else {
            anim->once = 0;
        }
        swe_AnimUpdate(anim, 1);
    }
}

/* The object type's Import slot: asks for an animation file and, when the dialog returns 0, makes it
   the object's animation and opens it. */
void __cdecl swe_AnimImportBackgroundAnimation(swe_anim *object)
{
    swe_anim *anim = object;

    if (app_gui->dialog.get_file(NULL, "^f02Import Background Animation...", anim->anim_dir, anim->anim_file,
                                 &swe_anim_import_filter, anim->anim_dir, anim->anim_file) == 0) {
        strcpy(anim->cur_anim_dir, anim->anim_dir);
        strcpy(anim->cur_anim_file, anim->anim_file);
        swe_AnimUpdate(anim, 1);
    }
}

/* The object type's Export slot: nothing to do. */
void __cdecl swe_AnimExport(void *object)
{
}

/* The object type's Drag slot: nothing to do. Returns 0. */
int __cdecl swe_AnimDrag(void *object, int handle, int *x, int *y, int width, int height, int begin)
{
    return 0;
}

/* The object type's Activate slot: nothing to do. Returns 0. */
int __cdecl swe_AnimActivate(void *object, int x, int y, int buttons)
{
    return 0;
}

/* The object type's SetVal slot. ANIM_SETVAL_source_anim: p3 and p4 are the strings of the directory and
   the file to play; nothing happens when either is 0, or when both are the current ones and p5 is 0.
   ANIM_SETVAL_framerate: p3 is the frame rate. Both open the animation again. Any other id is
   ignored. Returns 0. */
int __cdecl swe_AnimSetVal(swe_anim *object, int what, int p3, int p4, int p5, int p6)
{
    swe_anim *anim = object;

    switch (what) {
    case ANIM_SETVAL_source_anim:
        if (p3 != 0 && p4 != 0 &&
            (_strcmpi((char *)p3, anim->cur_anim_dir) != 0 || _strcmpi((char *)p4, anim->cur_anim_file) != 0 ||
             p5 != 0)) {
            strcpy(anim->cur_anim_dir, (char *)p3);
            strcpy(anim->cur_anim_file, (char *)p4);
            swe_AnimUpdate(object, 1);
        }
        break;
    case ANIM_SETVAL_framerate:
        anim->frame_rate = p3;
        swe_AnimUpdate(object, 1);
        break;
    }
    return 0;
}

/* The object type's GetVal slot. ANIM_GETVAL_stream_status: stores through p3, unless it is NULL, 1 while
   an animation is open and not done, else 0. Any other id is ignored. Returns 0. */
int __cdecl swe_AnimGetVal(swe_anim *object, int what, void *p3, void *p4, void *p5, void *p6)
{
    swe_anim *anim = object;

    switch (what) {
    case ANIM_GETVAL_stream_status:
        if (p3 != NULL) {
            *(int *)p3 = anim->anim != NULL && anim->done == 0;
        }
        break;
    }
    return 0;
}

/* Does nothing. swe_AnimFree calls it first, swe_AnimUpdate after closing the old animation and again
   when a new one that is not a sound animation has opened, and swe_AnimAnimate and swe_AnimDraw where
   next_frame failed or the frame rate is 0, but not for the last frame. */
void __cdecl FUN_004f39cc(void)
{
}

/* The blit hook swe_AnimDraw gives the blocky16 decoder: blits the decoded frame src into dst and
   keeps its table. swe_AnimDraw also calls it itself, without a src, to blit the decoder's last
   frame again, if it has one, through the table kept last; table is not read then. Returns 1. */
int __cdecl swe_AnimBlit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table)
{
    bitmap *frame;

    if (src != NULL) {
        swe_anim_blit_table = table;
        bitmap_blit_table(dst, clip, x, y, src, palette, table);
    } else {
        frame = NULL;
        blocky16_config(BLOCKY16_TAG_GET_FRAME_BITMAP, &frame, BLOCKY16_TAG_END);
        if (frame != NULL) {
            bitmap_blit_table(dst, clip, x, y, frame, palette, swe_anim_blit_table);
        }
    }
    return 1;
}

/* The blit hook swe_AnimAnimate gives the blocky16 decoder: blits the decoded frame src straight to
   the screen and keeps its table. While swe_anim_blit_skip is not 0 it counts that down instead of
   blitting; it starts at 1, so the first frame of all is left out. dst and palette are not read.
   Returns 0. */
int __cdecl swe_AnimBlitVideo(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette,
                              void *table)
{
    if (src != NULL) {
        swe_anim_blit_table = table;
        swe_anim_blitting = 1;
        if (swe_anim_blit_skip == 0) {
            app_video->BlitLookup(src, x, y, clip, table);
        } else {
            swe_anim_blit_skip--;
        }
        swe_anim_blitting = 0;
    }
    return 0;
}
