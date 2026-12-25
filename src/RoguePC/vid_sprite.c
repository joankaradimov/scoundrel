#include "rs3d_decls.h"

/* vid_sprite: the software sprites of the rogue_video module, small pictures that stay in front of what the
   front end draws on the screen. The mouse pointer is the only use made of them (rogue_mouse). Each of the
   ten slots of video_sprites keeps its image and the piece of screen under it, which is put back when the
   sprite moves or hides. Changes are only marked, and a timer of about 30 runs a second brings the screen up
   to date; the video module's blits and grabs call in here so that a sprite is neither overwritten nor
   copied along. A sprite's handle is its slot's index plus one, 0 for none. */

/* The number of slots of video_sprites. A sprite's handle is its slot's index plus one; 0 is none. */
#ifndef SPRITE_COUNT
#define SPRITE_COUNT 10
#endif

/* The palette index of a transparent pixel, unless the palette a bitmap brings says otherwise. */
#ifndef SPRITE_TRANSPARENT_INDEX
#define SPRITE_TRANSPARENT_INDEX 255
#endif

/* bitmap_blit_alpha's alpha argument with which a sprite is drawn. */
#ifndef SPRITE_ALPHA
#define SPRITE_ALPHA 0xff
#endif

#ifndef PALETTE_COLORS
#define PALETTE_COLORS 256
#endif

#ifndef PALETTE_BYTES
#define PALETTE_BYTES 1024
#endif

#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* Pixel types of the bitmap service's alloc: the screen's own, and 32 bits with alpha in the lowest byte. */
#ifndef BITMAP_TYPE_SCREEN
#define BITMAP_TYPE_SCREEN (-1)
#endif
#ifndef BITMAP_TYPE_RGBA8888
#define BITMAP_TYPE_RGBA8888 12
#endif

/* The rate this module takes the clock that timer periods count to have; it runs about 4 percent faster (see
   timer_tick). */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif

/* A timer flag: the timer's period goes to 0 when it fires, so it stands still until the next set_period. */
#ifndef TIMER_ONE_SHOT
#define TIMER_ONE_SHOT 0x2
#endif

/* Periods of the sprite timer: between two runs of its handler, before the first one, and to have it run
   soon: after a vid_sprite_Show, a vid_sprite_Hide or a vid_sprite_Move that changes the position, and
   while a blit holds an update up. */
#ifndef SPRITE_PERIOD_IDLE
#define SPRITE_PERIOD_IDLE (TIMER_TICKS_PER_SECOND / 30)
#endif
#ifndef SPRITE_PERIOD_FIRST
#define SPRITE_PERIOD_FIRST (TIMER_TICKS_PER_SECOND / 60)
#endif
#ifndef SPRITE_PERIOD_SOON
#define SPRITE_PERIOD_SOON (TIMER_TICKS_PER_SECOND / 300)
#endif

/* Takes the first sprite slot without an image, allocates its image, composite and background
   bitmaps of width by height pixels, and stores its handle through sprite. The sprite starts hidden,
   at 0, 0. Returns 0, -1 when every slot is taken, or -101 when a bitmap cannot be allocated, after
   freeing those it got; sprite is written only on success. flags is kept, and nothing reads it. */
int __cdecl vid_sprite_Alloc(int *sprite, int width, int height, int flags)
{
    bitmap *screen;
    int slot;

    screen = rogue_video_interface.GetBitmap();
    for (slot = 0; slot < SPRITE_COUNT; slot++) {
        if (video_sprites[slot].image == NULL) {
            if (rogue_video_bitmap->alloc(&video_sprites[slot].image, width, height,
                                          screen->format != BITMAP_FORMAT_PALETTE ? BITMAP_TYPE_RGBA8888
                                                                                  : BITMAP_TYPE_SCREEN) == 0) {
                if (rogue_video_bitmap->alloc(&video_sprites[slot].composite, width, height, BITMAP_TYPE_SCREEN) == 0) {
                    if (rogue_video_bitmap->alloc(&video_sprites[slot].background, width, height,
                                                  BITMAP_TYPE_SCREEN) == 0) {
                        video_sprites[slot].on_screen = 0;
                        video_sprites[slot].shown = 0;
                        video_sprites[slot].dirty = 0;
                        video_sprites[slot].lock = 0;
                        video_sprites[slot].flags = flags;
                        video_sprites[slot].rect.x = 0;
                        video_sprites[slot].rect.y = 0;
                        video_sprites[slot].rect.width = 1;
                        video_sprites[slot].rect.height = 1;
                        video_sprites[slot].move_x = 0;
                        video_sprites[slot].move_y = 0;
                        *sprite = slot + 1;
                        return 0;
                    }
                    rogue_video_bitmap->free(&video_sprites[slot].composite);
                }
                rogue_video_bitmap->free(&video_sprites[slot].image);
            }
            return -101;
        }
    }
    return -1;
}

/* Frees the sprite whose handle *sprite holds and sets the handle to 0; a handle of 0 stays as it is.
   A sprite on the screen is first taken off it by putting its saved background back, unless a blit is
   under way: then its picture stays on the screen. */
void __cdecl vid_sprite_Free(int *sprite)
{
    if (*sprite != 0) {
        if (video_blit_count == 0) {
            video_blit_count++;
            video_sprite_busy = 1;
            if (video_sprites[*sprite - 1].on_screen != 0) {
                rogue_video_interface.Blit(video_sprites[*sprite - 1].background, video_sprites[*sprite - 1].drawn.x,
                                           video_sprites[*sprite - 1].drawn.y, &video_sprites[*sprite - 1].drawn);
            }
            video_sprite_busy = 0;
            video_blit_count--;
        }
        rogue_video_bitmap->free(&video_sprites[*sprite - 1].image);
        rogue_video_bitmap->free(&video_sprites[*sprite - 1].composite);
        rogue_video_bitmap->free(&video_sprites[*sprite - 1].background);
    }
    *sprite = 0;
}

/* Takes one off rect's height for each transparent row at the bottom of bitmap, and one off its width
   for each transparent column at the right, up to the first pixel that is not transparent. In a
   bitmap of one byte a pixel the transparent pixels are those of index 255; any other bitmap is read
   as four bytes a pixel, transparent where the last byte is 0, and its columns are scanned wrongly (see
   the note), so that its width comes out right only by chance. The rows of bitmap must have no
   padding. Nothing calls it. */
void __cdecl vid_sprite_TrimRect(bitmap_clip_rect *rect, bitmap *bitmap)
{
    hal_rgba *pixel32;
    byte *pixel8;
    uint row;
    uint col;

    if (bitmap->bytes_per_pixel == 1) {
        pixel8 = bitmap->data + bitmap->pitch * bitmap->height - 1;
        for (row = 0; row < bitmap->height; row++) {
            for (col = 0; col < bitmap->width; col++) {
                if (*pixel8 != SPRITE_TRANSPARENT_INDEX) {
                    goto columns8;
                }
                pixel8--;
            }
            rect->height--;
        }
    columns8:
        pixel8 = bitmap->data + bitmap->pitch - 1;
        for (col = 0; col < bitmap->width; col++) {
            for (row = 0; row < bitmap->height; row++) {
                if (*pixel8 != SPRITE_TRANSPARENT_INDEX) {
                    return;
                }
                pixel8 += bitmap->pitch;
            }
            pixel8 -= bitmap->pitch * bitmap->height + 1;
            rect->width--;
        }
    } else {
        pixel32 = (hal_rgba *)(bitmap->data + bitmap->pitch * bitmap->height) - 1;
        for (row = 0; row < bitmap->height; row++) {
            for (col = 0; col < bitmap->width; col++) {
                if (pixel32->a != 0) {
                    goto columns32;
                }
                pixel32--;
            }
            rect->height--;
        }
    columns32:
        pixel32 = (hal_rgba *)(bitmap->data + bitmap->pitch) - 1;
        for (col = 0; col < bitmap->width; col++) {
            for (row = 0; row < bitmap->height; row++) {
                if (pixel32->a != 0) {
                    return;
                }
                /* note: pitch counts bytes, but this steps by pitch pixels, four rows at a time, and so
                   reads past the end of the bitmap */
                pixel32 += bitmap->pitch;
            }
            pixel32 -= bitmap->pitch * bitmap->height + 1;
            rect->width--;
        }
    }
}

/* Makes bitmap, or the part of it that rect names (all of it when NULL), the sprite's image, and its
   size the sprite's; it does not check that the size is within what the sprite was allocated with.
   The sprite takes the bitmap's own palette, or, when it has none, the screen's with every color but
   index 255 made opaque. The screen follows at the next vid_sprite_Update; the timer is not hurried. */
void __cdecl vid_sprite_SetImage(int sprite, bitmap *bitmap, bitmap_clip_rect *rect)
{
    bitmap_clip_rect clip;
    int color;

    video_sprites[sprite - 1].lock++;
    if (bitmap->format == BITMAP_FORMAT_PALETTE && bitmap->desc.palette.colors != NULL) {
        memory_copy(video_sprites[sprite - 1].palette, bitmap->desc.palette.colors, PALETTE_BYTES);
    } else {
        memory_copy(video_sprites[sprite - 1].palette, rogue_video_interface.PaletteGet(), PALETTE_BYTES);
        for (color = 0; color < PALETTE_COLORS; color++) {
            video_sprites[sprite - 1].palette[color] = (video_sprites[sprite - 1].palette[color] & 0xffffff) |
                                                       (color != SPRITE_TRANSPARENT_INDEX ? 0xffu : 0u) << 24;
        }
    }
    if (bitmap->format == BITMAP_FORMAT_PALETTE) {
        bitmap_clear(video_sprites[sprite - 1].image, SPRITE_TRANSPARENT_INDEX);
    } else {
        bitmap_clear(video_sprites[sprite - 1].image, 0);
    }
    if (rect != NULL) {
        clip = *rect;
        clip.x = clip.y = 0;
        bitmap_blit(video_sprites[sprite - 1].image, &clip, -rect->x, -rect->y, bitmap,
                    video_sprites[sprite - 1].palette);
    } else {
        bitmap_blit(video_sprites[sprite - 1].image, NULL, 0, 0, bitmap, video_sprites[sprite - 1].palette);
    }
    video_sprites[sprite - 1].rect.width = rect != NULL ? rect->width : bitmap->width;
    video_sprites[sprite - 1].rect.height = rect != NULL ? rect->height : bitmap->height;
    video_sprites[sprite - 1].lock--;
    video_sprites[sprite - 1].dirty++;
    video_sprites_dirty = 1;
}

/* Returns the sprite's image bitmap, which stays the sprite's. */
bitmap *__cdecl vid_sprite_GetBitmap(int sprite)
{
    return video_sprites[sprite - 1].image;
}

/* Marks the sprite as shown and hurries the sprite timer, whose vid_sprite_Update draws it. */
void __cdecl vid_sprite_Show(int sprite)
{
    video_sprites[sprite - 1].shown = 1;
    video_sprites_dirty = 1;
    rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_SOON);
}

/* Marks the sprite as hidden and hurries the sprite timer, whose vid_sprite_Update takes it off the screen. */
void __cdecl vid_sprite_Hide(int sprite)
{
    video_sprites[sprite - 1].shown = 0;
    video_sprites_dirty = 1;
    rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_SOON);
}

/* Asks for the sprite to be moved to x, y on the screen, which the next vid_sprite_Update does, and
   hurries the sprite timer. Does nothing, and does not keep flags, when the sprite's rectangle is
   already there. Nothing reads flags. */
void __cdecl vid_sprite_Move(int sprite, int x, int y, int flags)
{
    if (video_sprites[sprite - 1].rect.x != x || video_sprites[sprite - 1].rect.y != y) {
        video_sprites[sprite - 1].lock++;
        video_sprites[sprite - 1].move_x = x;
        video_sprites[sprite - 1].move_y = y;
        video_sprites[sprite - 1].flags = flags;
        video_sprites[sprite - 1].lock--;
        video_sprites[sprite - 1].dirty++;
        video_sprites_dirty = 1;
        rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_SOON);
    }
}

/* Counts one more user of the sprites and, for the first, adds the timer that runs
   vid_sprite_handler. Returns 0, or -1 when that timer cannot be added; the user stays counted then,
   so that a second call returns 0 without a timer. */
int __cdecl vid_sprite_Startup(void)
{
    if (video_sprite_startups++ != 0) {
        return 0;
    }
    /* the handler takes none of a timer callback's two arguments */
    video_sprite_timer = rogue_video_timer->add((insane_timer_callback)vid_sprite_handler, SPRITE_PERIOD_IDLE,
                                                TIMER_ONE_SHOT, NULL);
    if (video_sprite_timer != 0) {
        rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_FIRST);
    } else {
        return -1;
    }
    return 0;
}

/* Takes one user off the count and removes the sprite timer, if there is one, when none is left. The
   sprites themselves stay allocated. */
void __cdecl vid_sprite_Shutdown(void)
{
    video_sprite_startups--;
    if (video_sprite_startups == 0 && video_sprite_timer != 0) {
        rogue_video_timer->remove(video_sprite_timer);
    }
}

/* Brings the screen up to date with every sprite that is allocated and not locked: takes a hidden one
   off by putting its saved background back, draws one that is newly shown, after saving the screen
   under it, and moves or redraws one that is on the screen and marked dirty. Blits and grabs made
   here leave the sprites alone, since video_sprite_busy is set meanwhile. */
void __cdecl vid_sprite_Update(void)
{
    int overlaps;
    bitmap_clip_rect overlap;
    int slot;

    video_sprites_dirty = 0;
    video_sprite_busy = 1;
    for (slot = 0; slot < SPRITE_COUNT; slot++) {
        if (video_sprites[slot].image != NULL && video_sprites[slot].lock == 0) {
            video_sprites[slot].rect.x = video_sprites[slot].move_x;
            video_sprites[slot].rect.y = video_sprites[slot].move_y;
            if (video_sprites[slot].on_screen != 0 && video_sprites[slot].shown == 0) {
                rogue_video_interface.Blit(video_sprites[slot].background, video_sprites[slot].drawn.x,
                                           video_sprites[slot].drawn.y, &video_sprites[slot].drawn);
                video_sprites[slot].on_screen = 0;
                video_sprites[slot].dirty = 0;
            } else if (video_sprites[slot].on_screen == 0 && video_sprites[slot].shown != 0) {
                rogue_video_interface.Grab(video_sprites[slot].background, video_sprites[slot].rect.x,
                                           video_sprites[slot].rect.y, &video_sprites[slot].rect);
                video_sprites[slot].drawn = video_sprites[slot].rect;
                /* note: rect, now the clip inside the composite, keeps 0, 0 until the next update, so
                   that a vid_sprite_Move to 0, 0 before it is ignored */
                video_sprites[slot].rect.x = 0;
                video_sprites[slot].rect.y = 0;
                bitmap_blit(video_sprites[slot].composite, &video_sprites[slot].rect, 0, 0,
                            video_sprites[slot].background, NULL);
                bitmap_blit_alpha(video_sprites[slot].composite, &video_sprites[slot].rect, 0, 0,
                                  video_sprites[slot].image, video_sprites[slot].palette, SPRITE_ALPHA);
                rogue_video_interface.Blit(video_sprites[slot].composite, video_sprites[slot].drawn.x,
                                           video_sprites[slot].drawn.y, &video_sprites[slot].drawn);
                video_sprites[slot].on_screen = 1;
            } else if (video_sprites[slot].dirty != 0 && video_sprites[slot].on_screen != 0) {
                video_sprites[slot].dirty = 0;
                overlaps = rect_intersect(&overlap, &video_sprites[slot].drawn, &video_sprites[slot].rect) == 0;
                /* where the old and the new place overlap, the composite keeps the clean background
                   and the background gets the new picture, so that putting the background back does
                   not blank the sprite there */
                if (overlaps) {
                    overlap.x -= video_sprites[slot].drawn.x;
                    overlap.y -= video_sprites[slot].drawn.y;
                    bitmap_blit(video_sprites[slot].composite, &overlap, 0, 0, video_sprites[slot].background, NULL);
                    bitmap_blit_alpha(video_sprites[slot].background, &overlap,
                                      video_sprites[slot].rect.x - video_sprites[slot].drawn.x,
                                      video_sprites[slot].rect.y - video_sprites[slot].drawn.y,
                                      video_sprites[slot].image, video_sprites[slot].palette, SPRITE_ALPHA);
                    overlap.x += video_sprites[slot].drawn.x;
                    overlap.y += video_sprites[slot].drawn.y;
                }
                rogue_video_interface.Blit(video_sprites[slot].background, video_sprites[slot].drawn.x,
                                           video_sprites[slot].drawn.y, &video_sprites[slot].drawn);
                rogue_video_interface.Grab(video_sprites[slot].background, video_sprites[slot].rect.x,
                                           video_sprites[slot].rect.y, &video_sprites[slot].rect);
                /* the grab took the new picture along: the clean background goes over it */
                if (overlaps) {
                    overlap.x -= video_sprites[slot].rect.x;
                    overlap.y -= video_sprites[slot].rect.y;
                    bitmap_blit(video_sprites[slot].background, &overlap,
                                video_sprites[slot].drawn.x - video_sprites[slot].rect.x,
                                video_sprites[slot].drawn.y - video_sprites[slot].rect.y,
                                video_sprites[slot].composite, NULL);
                }
                video_sprites[slot].drawn = video_sprites[slot].rect;
                bitmap_blit(video_sprites[slot].composite, NULL, 0, 0, video_sprites[slot].background, NULL);
                bitmap_blit_alpha(video_sprites[slot].composite, NULL, 0, 0, video_sprites[slot].image,
                                  video_sprites[slot].palette, SPRITE_ALPHA);
                rogue_video_interface.Blit(video_sprites[slot].composite, video_sprites[slot].rect.x,
                                           video_sprites[slot].rect.y, &video_sprites[slot].rect);
                video_sprites[slot].on_screen = 1;
            }
        }
    }
    video_sprite_busy = 0;
}

/* The sprite timer's callback, which FettMain_FruteLoop calls too: runs vid_sprite_Update under the
   video lock when a sprite has changed and video_useBuffer has not claimed the frame buffer, and sets
   the timer again. While a blit is under way a change waits, and the timer is set to come back soon. */
void __cdecl vid_sprite_handler(void)
{
    if (video_sprites_dirty != 0) {
        if (video_blit_count != 0) {
            rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_SOON);
            return;
        }
        if (video_buffer_in_use == 0) {
            /* note: the result is not tested, so the update runs, and the unlock follows, when the lock
               failed too. The program passes a second argument here, 0, which vid_video_Lock does not
               take */
            vid_video_Lock("vid_sprite_handler");
            vid_sprite_Update();
            vid_video_Unlock("vid_sprite_handler");
        }
    }
    rogue_video_timer->set_period(video_sprite_timer, SPRITE_PERIOD_IDLE);
}

/* Prepares the sprites on the screen for a blit of bitmap to x, y there, of which rect is the part
   that will show. For a palette bitmap on a screen of another format, each sprite that meets rect is
   taken off the screen. Otherwise the part of bitmap that covers a sprite becomes the sprite's saved
   background there, and the sprite is drawn into bitmap, so that the blit carries it. The part of a
   sprite that meets rect stays in its clip, on the screen in the first case and in bitmap in the
   second, for vid_sprite_GrabInRect, which has to follow the blit; its width is 0 where they do not
   meet. */
void __cdecl vid_sprite_EraseInRect(bitmap *bitmap, int x, int y, bitmap_clip_rect *rect)
{
    int slot;

    if (bitmap->format == BITMAP_FORMAT_PALETTE && video_bitmap.format != BITMAP_FORMAT_PALETTE) {
        for (slot = 0; slot < SPRITE_COUNT; slot++) {
            if (video_sprites[slot].image != NULL && video_sprites[slot].on_screen != 0) {
                if (rect_intersect(&video_sprites[slot].clip, &video_sprites[slot].drawn, rect) == 0) {
                    video_sprite_busy++;
                    rogue_video_interface.Blit(video_sprites[slot].background, video_sprites[slot].drawn.x,
                                               video_sprites[slot].drawn.y, &video_sprites[slot].drawn);
                    video_sprite_busy--;
                } else {
                    video_sprites[slot].clip.width = 0;
                }
            }
        }
    } else {
        for (slot = 0; slot < SPRITE_COUNT; slot++) {
            if (video_sprites[slot].image != NULL && video_sprites[slot].on_screen != 0) {
                if (rect_intersect(&video_sprites[slot].clip, &video_sprites[slot].drawn, rect) == 0) {
                    video_sprites[slot].clip.x -= video_sprites[slot].drawn.x;
                    video_sprites[slot].clip.y -= video_sprites[slot].drawn.y;
                    bitmap_blit(video_sprites[slot].background, &video_sprites[slot].clip,
                                x - video_sprites[slot].drawn.x, y - video_sprites[slot].drawn.y, bitmap, NULL);
                    video_sprites[slot].clip.x += video_sprites[slot].drawn.x;
                    video_sprites[slot].clip.y += video_sprites[slot].drawn.y;
                    video_sprites[slot].clip.x -= x;
                    video_sprites[slot].clip.y -= y;
                    bitmap_blit_alpha(bitmap, &video_sprites[slot].clip, video_sprites[slot].drawn.x - x,
                                      video_sprites[slot].drawn.y - y, video_sprites[slot].image,
                                      video_sprites[slot].palette, SPRITE_ALPHA);
                } else {
                    video_sprites[slot].clip.width = 0;
                }
            }
        }
    }
}

/* Finishes the blit of bitmap to x, y on the screen that vid_sprite_EraseInRect prepared, for the
   sprites it found there. For a palette bitmap on a screen of another format it saves the new screen
   under each and marks the sprite dirty, so that a later vid_sprite_Update draws it again. Otherwise
   it takes the sprites back out of bitmap by copying their saved background into it, last slot
   first, and runs vid_sprite_Update when a sprite has changed. */
void __cdecl vid_sprite_GrabInRect(bitmap *bitmap, int x, int y)
{
    int slot;

    if (bitmap->format == BITMAP_FORMAT_PALETTE && video_bitmap.format != BITMAP_FORMAT_PALETTE) {
        slot = SPRITE_COUNT;
        while (slot-- != 0) {
            if (video_sprites[slot].image != NULL && video_sprites[slot].on_screen != 0 &&
                video_sprites[slot].clip.width != 0) {
                video_sprite_busy++;
                rogue_video_interface.Grab(video_sprites[slot].background, video_sprites[slot].drawn.x,
                                           video_sprites[slot].drawn.y, &video_sprites[slot].drawn);
                video_sprite_busy--;
                video_sprites[slot].dirty++;
                video_sprites_dirty = 1;
            }
        }
    } else {
        slot = SPRITE_COUNT;
        while (slot-- != 0) {
            if (video_sprites[slot].image != NULL && video_sprites[slot].on_screen != 0 &&
                video_sprites[slot].clip.width != 0) {
                bitmap_blit(bitmap, &video_sprites[slot].clip, video_sprites[slot].drawn.x - x,
                            video_sprites[slot].drawn.y - y, video_sprites[slot].background, NULL);
            }
        }
        if (video_sprites_dirty != 0) {
            vid_sprite_Update();
        }
    }
}

/* Takes the sprites out of bitmap, which was just grabbed from the screen at x, y: copies into it the
   saved background of each sprite on the screen, where that meets rect, the part of the screen that
   was grabbed. */
void __cdecl vid_sprite_EraseFromBitmap(bitmap *bitmap, int x, int y, bitmap_clip_rect *rect)
{
    bitmap_clip_rect clip;
    int slot;

    for (slot = 0; slot < SPRITE_COUNT; slot++) {
        if (video_sprites[slot].image != NULL && video_sprites[slot].on_screen != 0) {
            if (rect_intersect(&clip, &video_sprites[slot].drawn, rect) == 0) {
                clip.x -= x;
                clip.y -= y;
                bitmap_blit(bitmap, &clip, video_sprites[slot].drawn.x - x, video_sprites[slot].drawn.y - y,
                            video_sprites[slot].background, NULL);
            }
        }
    }
}

/* Fills the image, the composite and the saved background of every sprite with color 0. It marks
   nothing dirty and leaves the screen as it is. */
void __cdecl vid_sprite_ClearAll(void)
{
    int slot;

    for (slot = 0; slot < SPRITE_COUNT; slot++) {
        if (video_sprites[slot].image != NULL) {
            bitmap_clear(video_sprites[slot].image, 0);
        }
        if (video_sprites[slot].composite != NULL) {
            bitmap_clear(video_sprites[slot].composite, 0);
        }
        if (video_sprites[slot].background != NULL) {
            bitmap_clear(video_sprites[slot].background, 0);
        }
    }
}
