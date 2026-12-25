#include "rs3d_decls.h"

/* dirty.c: Sweet's list of dirty rectangles, the parts of the display bitmap that have to be drawn again or
   copied to the screen: up to 50 of them in dirty_rects, those that overlap merged into one. The screen
   objects add theirs when they are animated, and the scripts' drawing natives what they drew. At the end of
   a frame obj_ObjectDrawAll has the objects drawn once for each rectangle; the next RunFrame gives the
   scripts their turn, copies the rectangles to the screen and empties the list. It registers with LecShare
   as "LECMODULE=swe_dirtyrect", with a debug interface whose flags have the list printed to the VIRTHERC
   console at each clear. */

/* Registers the module and its DEBUG interface with LecShare, keeping the service table and the
   configuration string; returns 0. */
int __cdecl swe_DirtyRectRegister(LecShare_ServiceTable *lecshare, char *config)
{
    swe_dirtyrect_lecshare = lecshare;
    swe_dirtyrect_module_config = config;
    swe_dirtyrect_lecshare->Register("LECMODULE=swe_dirtyrect", &swe_dirtyrect_lecmodule_interface);
    swe_dirtyrect_lecshare->Register("DEBUG=swe_dirtyrect_debug", &swe_dirtyrect_debug_interface);
    return 0;
}

/* Unregisters the DEBUG interface, then the module, the reverse of swe_DirtyRectRegister's order. */
void __cdecl swe_DirtyRectUnregister(void)
{
    swe_dirtyrect_lecshare->Unregister("DEBUG=swe_dirtyrect_debug");
    swe_dirtyrect_lecshare->Unregister("LECMODULE=swe_dirtyrect");
}

/* Startup slot: empties the list and subscribes the VIRTHERC console "VIRTHERC.dump_rects"; returns 0. */
int __cdecl swe_DirtyRectStartup(void)
{
    num_dirty_rects = 0;
    swe_dirtyrect_virtherc = swe_dirtyrect_lecshare->Subscribe("VIRTHERC.dump_rects", swe_dirtyrect_module_config);
    return 0;
}

/* Shutdown slot: unsubscribes the VIRTHERC console swe_DirtyRectStartup subscribed to, when there is one. */
void __cdecl swe_DirtyRectShutdown(void)
{
    if (swe_dirtyrect_virtherc != NULL) {
        /* note: swe_dirtyrect_virtherc keeps the unsubscribed interface: it is not set back to NULL */
        swe_dirtyrect_lecshare->Unsubscribe(swe_dirtyrect_virtherc);
    }
}

/* Empties the dirty-rectangle list for the next frame, after printing it to the VIRTHERC console when
   swe_dirtyrect_virtherc is set and either of the debug flags 0x80000000 and 0x40000000 is set. */
void __cdecl swe_DirtyRectClear(void)
{
    int height;
    int width;
    int i;

    if (swe_dirtyrect_virtherc != NULL && (swe_dirtyrect_debug_flags & 0xc0000000) != 0) {
        /* the original passes both sizes straight to fill_rect, whose arguments it evaluates right to left:
           get_height runs first */
        height = swe_dirtyrect_virtherc->get_height();
        width = swe_dirtyrect_virtherc->get_width();
        /* 0x20: a space, the text screen's blank */
        swe_dirtyrect_virtherc->fill_rect(0, 0, width, height, ' ');
        swe_dirtyrect_virtherc->set_cursor(0, 0);
        swe_dirtyrect_virtherc->printf("Dirty Rectangles\n");
        for (i = 0; i < num_dirty_rects; i++) {
            /* note: the rows go through app_virtherc, the application's "VIRTHERC.app" subscription, and not
               through swe_dirtyrect_virtherc, which the test above checked and the heading used; the program
               registers one VIRTHERC provider ("VIRTHERC=insane"), so both reach the same text screen when set,
               but app_virtherc is called without a test of its own */
            app_virtherc->printf("   (%d,%d,%d,%d)\n", dirty_rects[i].x, dirty_rects[i].y, dirty_rects[i].width,
                                 dirty_rects[i].height);
        }
    }
    num_dirty_rects = 0;
}

/* Marks the rectangle x, y, width, height dirty: builds it on the stack and hands it to
   swe_DirtyRectMerge. */
void __cdecl swe_DirtyRectAdd(int x, int y, int width, int height)
{
    bitmap_clip_rect rect;

    rect.x = x;
    rect.y = y;
    rect.width = width;
    rect.height = height;
    swe_DirtyRectMerge(&rect);
}

/* Adds a rectangle to the list, unioning it with an entry it overlaps and folding in every entry the
   union then reaches; at 50 entries it unions into entry 0 instead. */
void __cdecl swe_DirtyRectMerge(bitmap_clip_rect *rect)
{
    int index;
    bitmap_clip_rect overlap; /* rect_intersect's result, which nothing reads */
    int merged_index;

    if (rect->width <= 0 || rect->height <= 0)
        return;

    for (index = num_dirty_rects - 1; index >= 0; index--) {
        if (rect_intersect(&overlap, rect, &dirty_rects[index]) == 0) {
            /* rect overlaps this entry: the entry grows to cover both */
            merged_index = index;
            rect_union(&dirty_rects[merged_index], &dirty_rects[merged_index], rect);
            /* for each other entry the grown one overlaps: union the grown one into that entry, drop the grown
               one's old slot, and scan again from the top */
            for (index = num_dirty_rects - 1; index >= 0; index--) {
                if (index != merged_index
                    && rect_intersect(&overlap, &dirty_rects[merged_index], &dirty_rects[index]) == 0) {
                    rect_union(&dirty_rects[index], &dirty_rects[index], &dirty_rects[merged_index]);
                    memmove(&dirty_rects[merged_index], &dirty_rects[merged_index + 1],
                            (num_dirty_rects - merged_index - 1) * sizeof(bitmap_clip_rect));
                    /* the union moved down one slot when it was above the dropped one */
                    if (index > merged_index)
                        merged_index = index - 1;
                    else
                        merged_index = index;
                    num_dirty_rects--;
                    index = num_dirty_rects;
                }
            }
            return;
        }
    }

    if (num_dirty_rects < 50) {
        dirty_rects[num_dirty_rects] = *rect;
        num_dirty_rects++;
    } else {
        rect_union(&dirty_rects[0], &dirty_rects[0], rect);
    }
}

/* Returns the number of dirty rectangles in the list. */
int __cdecl swe_DirtyRectCount(void)
{
    return num_dirty_rects;
}

/* Returns the address of entry index of the list, after printing an error when index is out of range. */
bitmap_clip_rect * __cdecl swe_DirtyRectGet(int index)
{
    if (index < 0 || index >= num_dirty_rects) {
        /* note: the error is only printed: the out-of-range entry's address is returned all the same */
        native_printf("%s, line %d: Error, invalid index", "D:\\Scoundrel\\Code\\Fett\\source\\Dirty.c", 243);
    }
    return &dirty_rects[index];
}

/* DEBUG interface slot 0: the module's description strings for index 0, 1 and 2, "" for any other. */
char * __cdecl swe_DirtyRectDebugDescribe(int index)
{
    switch (index) {
    case 0:
        return "Dirty Rectangles";
    case 1:
        return "SWEET Dirty Rectangle System.";
    case 2:
        return "This is the debugging interface for the SWEET dirty-rectangles module.";
    default:
        return "";
    }
}

/* DEBUG interface slot 1: sets the debug flags. */
void __cdecl swe_DirtyRectDebugSetFlags(uint flags)
{
    swe_dirtyrect_debug_flags = flags;
}

/* DEBUG interface slot 2: returns the debug flags. */
uint __cdecl swe_DirtyRectDebugGetFlags(void)
{
    return swe_dirtyrect_debug_flags;
}
