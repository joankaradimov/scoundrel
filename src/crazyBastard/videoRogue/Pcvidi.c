#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* pcvidi.c: the rogue_video module, the front end's screen: INSANE's VIDEO services on the frame buffer of
   the game's own HAL, which is locked for each blit and grab. The screen is described as 640 by 480 in the
   pixel format the first lock reports, and bitmaps of another format are converted row by row. A mutex
   guards that lock, which the thread that holds it can take again. The palette it keeps serves bitmaps of
   one byte a pixel that have none of their own; nothing reads its gamma ramp. video_useBuffer keeps blits
   and sprites off the screen during the first frame each time FettMain_FruteLoop runs. */

/* The platform's wait without a time limit. */
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif

/* hal_texform.flags, named by the assert in video_Initialize. */
#ifndef HAL_TEXFORM_RGBA
#define HAL_TEXFORM_RGBA 0x4
#endif
#ifndef HAL_TEXFORM_GRAY
#define HAL_TEXFORM_GRAY 0x8
#endif

/* The one option key video_config knows: the start-up video mode. */
#ifndef VIDEO_CONFIG_MODE
#define VIDEO_CONFIG_MODE 1
#endif

/* Register slot of the rogue_video module: keeps the service table and the configuration string, and
   registers the module, video and sprite interfaces. Always returns 0. */
int __cdecl video_Register(LecShare_ServiceTable *lecshare, char *config)
{
    rogue_video_lecshare = lecshare;
    rogue_video_module_config = config;
    rogue_video_lecshare->Register("LECMODULE=rogue_video", &rogue_video_lecmodule_interface);
    rogue_video_lecshare->Register("VIDEO=rogue", &rogue_video_interface);
    rogue_video_lecshare->Register("SPRITE=rogue", &rogue_video_sprite_interface);
    return 0;
}

/* Takes the module's options as pairs of a key and an int value, ended by key 0. Returns 0 at the end
   of the list and -1 at a key it does not know; the pairs before that one have taken effect. */
int __cdecl video_config(int key, ...)
{
    va_list args;

    va_start(args, key);
    while (key != 0) {
        switch (key) {
        case VIDEO_CONFIG_MODE:
            video_mode = va_arg(args, int);
            break;
        default:
            return -1;
        }
        key = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* Unregister slot of the module: takes the three interfaces back out, in the reverse order. */
void __cdecl video_Unregister(void)
{
    rogue_video_lecshare->Unregister("SPRITE=rogue");
    rogue_video_lecshare->Unregister("VIDEO=rogue");
    rogue_video_lecshare->Unregister("LECMODULE=rogue_video");
}

/* Startup slot of the module: subscribes to the memory, timer and bitmap services, then starts the
   screen and the sprites up. Returns 0, or what failed: -1 for a missing service, else the result of
   video_Initialize or vid_sprite_Startup. */
int __cdecl video_Startup(void)
{
    int result;

    rogue_video_memory = rogue_video_lecshare->Subscribe("MEMORY.workspace", rogue_video_module_config);
    rogue_video_timer = rogue_video_lecshare->Subscribe("TIMER.sprite_thread", rogue_video_module_config);
    rogue_video_bitmap = rogue_video_lecshare->Subscribe("BITMAP.workspace", rogue_video_module_config);

    if (rogue_video_memory == NULL) {
        rogue_video_lecshare->Printf("Video Module: Cannot allocate memory services.");
        return -1;
    }
    if (rogue_video_timer == NULL) {
        rogue_video_lecshare->Printf("Video Module: Cannot allocate timer services.");
        return -1;
    }
    if (rogue_video_bitmap == NULL) {
        rogue_video_lecshare->Printf("Video Module: Cannot allocate bitmap services.");
        return -1;
    }

    result = video_Initialize(video_mode);
    if (result != 0) {
        return result;
    }
    result = vid_sprite_Startup();
    if (result != 0) {
        rogue_video_lecshare->Printf("Cannot allocate sprite timer");
    }
    return result;
}

/* Shutdown slot of the module: gives the three services back, then shuts the sprites down and frees
   the tile table.
   note: both of the last calls come after the services they use were given back. */
void __cdecl video_Shutdown(void)
{
    rogue_video_lecshare->Unsubscribe(rogue_video_memory);
    rogue_video_lecshare->Unsubscribe(rogue_video_timer);
    rogue_video_lecshare->Unsubscribe(rogue_video_bitmap);
    vid_sprite_Shutdown();
    video_FreeTiles();
}

/* Takes the video mutex, waiting for it, and locks the frame buffer when no lock is held yet. Returns
   false when that fails: the mutex is held even then, so the caller calls vid_video_Unlock either way.
   caller, the name of the calling function, is not read.
   note: success is the low byte of the lock count, not a plain true. */
bool __cdecl vid_video_Lock(char *caller)
{
    WaitForSingleObject(video_lock_mutex, INFINITE);
    if (video_lock_count == 0 && vid_video_LockFrameBuffer() != 0) {
        return false;
    }
    video_lock_count++;
    return (bool)video_lock_count;
}

/* Drops one level of the video lock, unlocks the frame buffer with the last one, and releases the
   video mutex once. caller is not read. */
void __cdecl vid_video_Unlock(char *caller)
{
    if (video_lock_count != 0) {
        video_lock_count--;
        if (video_lock_count == 0) {
            vid_video_UnlockFrameBuffer();
        }
    }
    ReleaseMutex(video_lock_mutex);
}

/* Returns 1 while the frame buffer is locked, else 0. */
int __cdecl vid_video_IsFrameBufferLocked(void)
{
    return video_fb_locked;
}

/* Locks the HAL's frame buffer into lockInfo and keeps its width and height, unless it is locked
   already. Returns 0, or 1 when the lock fails.
   Not in the original: base goes back to the screen's first line. The HAL gives the first line below the
   top border, but the bitmaps here are for the whole screen of 640 by 480. When a mission ends, the front
   end starts again under the mission choice, which has a border of 70 lines; its first picture then
   reached 70 lines past the end of the screen's memory, and the program crashed.
   video_bitmap.pitch is not set here in the original either, only by video_Initialize. That is not enough where the
   mission choice has another size than the menus. */
int __cdecl vid_video_LockFrameBuffer(void)
{
    if (video_fb_locked != 0) {
        return 0;
    }
    if (!hal_LockFrameBuffer(0, &lockInfo)) {
        return 1;
    }
    lockInfo.base -= hal_border_top * lockInfo.pitch; /* not in the original */
    video_fb_width = lockInfo.width;
    video_fb_height = lockInfo.height;
    video_bitmap.pitch = lockInfo.pitch; /* not in the original */
    video_fb_locked = 1;
    return 0;
}

/* Unlocks the HAL's frame buffer when it is locked. Always returns 0. */
int __cdecl vid_video_UnlockFrameBuffer(void)
{
    if (video_fb_locked != 0) {
        hal_UnlockFrameBuffer(lockInfo.base);
        video_fb_locked = 0;
    }
    return 0;
}

/* Creates the video mutex, describes the screen in video_bitmap from a first lock of the frame buffer
   (640 by 480, with the pixel format the lock reports), and sets the palette gamma to 128, which
   changes nothing. When the lock fails video_bitmap stays as it was. Always returns 0; mode is not
   read. */
int __cdecl video_Initialize(int mode)
{
    video_lock_mutex = CreateMutexA(NULL, 0, NULL);
    if (vid_video_Lock("video_Initialize")) {
        video_bitmap.width = 640;
        video_bitmap.height = 480;
        video_bitmap.bytes_per_pixel = (lockInfo.format.bpp + 7) / 8;
        video_bitmap.pitch = lockInfo.pitch;
        video_bitmap.bits_per_pixel = lockInfo.format.bpp;
        if (lockInfo.format.flags != HAL_TEXFORM_RGBA && lockInfo.format.flags != HAL_TEXFORM_GRAY) {
            _assert("lockInfo.format.flags == HAL_TEXFORM_RGBA || lockInfo.format.flags == HAL_TEXFORM_GRAY",
                    "D:\\Scoundrel\\Libs\\crazyBastard\\source\\videoRogue\\Pcvidi.c", 686);
        }
        INT_007085e4 = 0xfff;
        INT_007085e0 = INT_007085e4;
        video_bitmap.field_0x1c = 0;
        video_bitmap.field_0x18 = 0;
        video_bitmap.format = 1;
        video_bitmap.desc.rgba.red_bits = lockInfo.format.r_bits;
        video_bitmap.desc.rgba.green_bits = lockInfo.format.g_bits;
        video_bitmap.desc.rgba.blue_bits = lockInfo.format.b_bits;
        video_bitmap.desc.rgba.alpha_bits = lockInfo.format.a_bits;
        video_bitmap.desc.rgba.red_shift = lockInfo.format.r_shift;
        video_bitmap.desc.rgba.green_shift = lockInfo.format.g_shift;
        video_bitmap.desc.rgba.blue_shift = lockInfo.format.b_shift;
        video_bitmap.desc.rgba.alpha_shift = lockInfo.format.a_shift;
        video_bitmap.desc.rgba.red_loss = 8 - lockInfo.format.r_bits;
        video_bitmap.desc.rgba.green_loss = 8 - lockInfo.format.g_bits;
        video_bitmap.desc.rgba.blue_loss = 8 - lockInfo.format.b_bits;
        video_bitmap.desc.rgba.alpha_loss = 8 - lockInfo.format.a_bits;
        video_bitmap_valid = 1;
    }
    vid_video_Unlock("video_Initialize");
    vid_PaletteSetGamma(128);
    INT_00609aa0 = FUN_004e8039();
    video_blit_count = 0;
    video_sprite_busy = 0;
    return 0;
}

/* Frees the video tile table, when there is one, and clears its pointer. */
void __cdecl video_FreeTiles(void)
{
    if (video_tiles != NULL) {
        rogue_video_memory->free(video_tiles,
                                 "D:\\Scoundrel\\Libs\\crazyBastard\\source\\videoRogue\\Pcvidi.c", 838);
    }
    video_tiles = NULL;
}

/* GetSize slot: gives the screen's width and height, each only where its pointer is not NULL. */
void __cdecl vid_video_GetSize(int *width, int *height)
{
    if (width != NULL) {
        *width = video_bitmap.width;
    }
    if (height != NULL) {
        *height = video_bitmap.height;
    }
}

/* GetBitmap slot: returns the record that describes the screen. Nothing here sets its data pointer:
   the pixels are reached through lockInfo.base, under the video lock. */
bitmap *__cdecl vid_video_GetBitmap(void)
{
    return &video_bitmap;
}

/* Blit slot: vid_video_BlitLookup without a color table. */
void __cdecl vid_video_Blit(bitmap *bitmap, int x, int y, bitmap_clip_rect *rect)
{
    vid_video_BlitLookup(bitmap, x, y, rect, NULL);
}

/* BlitLookup slot: draws bitmap on the screen with its corner at x, y, clipped to the screen and, when
   rect is not NULL, to rect (on the screen too). table maps the bitmap's
   pixels to the screen's; NULL for none. Unless video_sprite_busy is set, the sprites over the area
   are kept: for a bitmap of format 0 they are taken off the screen before and drawn again later, for
   any other they are drawn into bitmap itself before and taken out of it after. */
void __cdecl vid_video_BlitLookup(bitmap *bitmap, int x, int y, bitmap_clip_rect *rect, void *table)
{
    bitmap_clip_rect clip;
    bitmap_clip_rect screen;

    screen.x = 0;
    screen.y = 0;
    screen.width = video_bitmap.width;
    screen.height = video_bitmap.height;
    clip.x = x;
    clip.y = y;
    clip.width = bitmap->width;
    clip.height = bitmap->height;
    if (rect_intersect(&clip, &clip, &screen) != 0) {
        return;
    }
    if (rect != NULL && rect_intersect(&clip, &clip, rect) != 0) {
        return;
    }

    if (vid_video_Lock("vid_video_BlitLookup")) {
        video_blit_count++;
        if (video_sprite_busy == 0) {
            vid_sprite_EraseInRect(bitmap, x, y, &clip);
        }
        vid_video_BlitLines(bitmap, clip.x, clip.y, clip.x - x, clip.y - y, clip.width, clip.height, table);
        if (video_sprite_busy == 0) {
            vid_sprite_GrabInRect(bitmap, x, y);
        }
        video_blit_count--;
    }
    vid_video_Unlock("vid_video_BlitLookup");
}

/* Grab slot: the other direction, copies the screen under bitmap, placed with its corner at x, y, into
   bitmap, clipped to the screen and, when rect is not NULL, to rect (on the screen too). Unless
   video_sprite_busy is set, the sprites are then taken out of the copy. */
void __cdecl vid_video_Grab(bitmap *bitmap, int x, int y, bitmap_clip_rect *rect)
{
    bitmap_clip_rect clip;
    bitmap_clip_rect screen;

    screen.x = 0;
    screen.y = 0;
    screen.width = video_bitmap.width;
    screen.height = video_bitmap.height;
    clip.x = x;
    clip.y = y;
    clip.width = bitmap->width;
    clip.height = bitmap->height;
    if (rect_intersect(&clip, &clip, &screen) != 0) {
        return;
    }
    if (rect != NULL && rect_intersect(&clip, &clip, rect) != 0) {
        return;
    }

    if (vid_video_Lock("vid_video_Grab")) {
        video_blit_count++;
        vid_video_GrabLines(bitmap, clip.x - x, clip.y - y, clip.x, clip.y, clip.width, clip.height);
        if (video_sprite_busy == 0) {
            vid_sprite_EraseFromBitmap(bitmap, x, y, &clip);
        }
        video_blit_count--;
    }
    vid_video_Unlock("vid_video_Grab");
}

/* PaletteShow slot: vid_PaletteShowRange for all 256 entries. NULL stands for the current palette. */
void __cdecl vid_PaletteShow(uint *palette)
{
    vid_PaletteShowRange(palette, 0, 256);
}

/* PaletteShowRange slot: copies the first count colors of palette into the current palette from entry
   start on, with the top byte 0xff, but 0 in entry 0, and passes the range to vid_PaletteUpload. With
   palette NULL the current palette stays and is passed on itself. A range outside the 256 entries is
   only reported. */
void __cdecl vid_PaletteShowRange(uint *palette, int start, int count)
{
    int i;

    if (start < 0 || start + count > 256) {
        native_printf("%s, %d:  vid_PaletteShowRange() index out of range.",
                      "D:\\Scoundrel\\Libs\\crazyBastard\\source\\videoRogue\\Pcvidi.c", 1036);
        return;
    }
    if (palette == NULL) {
        palette = video_palette;
    } else {
        for (i = 0; i < count; i++) {
            video_palette[i + start] = palette[i];
            video_palette[i + start] = (video_palette[i + start] & 0xffffff) | 0xff000000;
        }
        video_palette[0] &= 0xffffff;
    }
    vid_PaletteUpload(palette, start, count);
}

/* Where a paletted display would be given a range of colors: does nothing and returns 0. */
int __cdecl vid_PaletteUpload(uint *palette, int start, int count)
{
    return 0;
}

/* PaletteFillRange slot: fills entries start to start + count - 1 of a palette of its own with one
   color and passes it to vid_PaletteUpload, which does nothing; the current palette stays as it is.
   note: the first entry gets color as given; the top byte is set for the next entry from the index of
   the one before, so entry 1 gets 0 there when the range starts at 0. The range is not checked. */
void __cdecl vid_PaletteFillRange(uint color, int start, int count)
{
    uint palette[256];
    int num;
    int first;

    num = count;
    first = start;
    while (count-- != 0) {
        palette[start] = color;
        color = (color & 0xffffff) | ((start != 0 ? 0xffu : 0u) << 24);
        start++;
    }
    vid_PaletteUpload(palette, first, num);
}

/* PaletteGet slot: returns the current palette, 256 colors. */
uint *__cdecl vid_PaletteGet(void)
{
    return video_palette;
}

/* PaletteSetGamma slot: keeps gamma, fills the 256-entry ramp for it and shows the current palette
   again. 128 gives the ramp that changes nothing, less a darker one in proportion, more a curve that
   brightens and still ends at 255.
   note: no function reads the ramp. */
void __cdecl vid_PaletteSetGamma(int gamma)
{
    int i;

    video_gamma = gamma;
    if (gamma > 128) {
        for (i = 0; i < 256; i++) {
            video_gamma_ramp[i] = (byte)(gamma * 255 * i / ((gamma - 128) * i + 255 * 128));
        }
    } else {
        for (i = 0; i < 256; i++) {
            video_gamma_ramp[i] = (byte)((i * gamma) >> 7);
        }
    }
    vid_PaletteShow(NULL);
}

/* PaletteGetGamma slot: returns the value vid_PaletteSetGamma was last given. */
int __cdecl vid_PaletteGetGamma(void)
{
    return video_gamma;
}

/* Returns 1. video_Initialize keeps the result in INT_00609aa0, which nothing reads. */
int __cdecl FUN_004e8039(void)
{
    return 1;
}

/* Draws width by height pixels of bitmap, from src_x, src_y on, into the frame buffer at dst_x, dst_y,
   converted row by row to the screen's pixel format until a row fails. For a bitmap of one byte per
   pixel without a table it builds one from the bitmap's own palette, or from the current one when it
   has none. Nothing is clipped here, and the frame buffer has to be locked. Draws nothing while
   video_buffer_in_use is set.
   note: with INT_007085e0 below 256 the rows are copied as they are, and only from a bitmap of one
   byte per pixel; video_Initialize, its only writer, sets it to 0xfff. */
void __cdecl vid_video_BlitLines(bitmap *bitmap, int dst_x, int dst_y, int src_x, int src_y, int width,
                                 int height, void *table)
{
    byte *src_row;
    int dst_offset;
    byte palette_table[1024];

    if (video_buffer_in_use == 1) {
        return;
    }
    if (INT_007085e0 < 256) {
        if (bitmap->bytes_per_pixel == 1) {
            memory_copy_rect(lockInfo.base, bitmap->data, dst_x, dst_y, src_x, src_y, width, height,
                             video_bitmap.width, bitmap->pitch);
        }
        return;
    }

    src_row = bitmap->data + src_y * bitmap->pitch + src_x * bitmap->bytes_per_pixel;
    dst_offset = dst_y * video_bitmap.pitch + dst_x * video_bitmap.bytes_per_pixel;
    if (table == NULL && bitmap->bytes_per_pixel == 1) {
        bitmap_build_palette_table(bitmap, &video_bitmap, palette_table, video_palette);
        table = palette_table;
    }
    while (height-- != 0) {
        if (bitmap_convert_pixels(src_row, bitmap, width, video_palette, lockInfo.base + dst_offset,
                                  &video_bitmap, table) != 0) {
            break;
        }
        src_row += bitmap->pitch;
        dst_offset += video_bitmap.pitch;
    }
}

/* Copies width by height pixels of the frame buffer, from src_x, src_y on, into bitmap at dst_x, dst_y,
   converted row by row to the bitmap's pixel format. Nothing is clipped here, and the frame buffer has
   to be locked.
   note: for a screen of one byte per pixel it asks for a table made from the current palette, but
   bitmap_build_palette_table makes none, since video_Initialize sets the screen's format to 1, not to
   that of a palette.
   note: with INT_007085e0 below 256 the rows are copied as they are, and only into a bitmap of one byte
   per pixel; video_Initialize, its only writer, sets it to 0xfff. */
void __cdecl vid_video_GrabLines(bitmap *bitmap, int dst_x, int dst_y, int src_x, int src_y, int width,
                                 int height)
{
    byte *dst_row;
    int src_offset;
    byte *table;
    byte palette_table[1024];

    table = NULL;
    if (INT_007085e0 < 256) {
        if (bitmap->bytes_per_pixel == 1) {
            memory_copy_rect(bitmap->data, lockInfo.base, dst_x, dst_y, src_x, src_y, width, height,
                             bitmap->pitch, lockInfo.width);
        }
        return;
    }

    dst_row = bitmap->data + dst_y * bitmap->pitch + dst_x * bitmap->bytes_per_pixel;
    src_offset = src_y * video_bitmap.pitch + src_x * video_bitmap.bytes_per_pixel;
    if (video_bitmap.bytes_per_pixel == 1) {
        bitmap_build_palette_table(&video_bitmap, bitmap, palette_table, video_palette);
        table = palette_table;
    }
    while (height-- != 0) {
        bitmap_convert_pixels(lockInfo.base + src_offset, &video_bitmap, width, video_palette, dst_row,
                              bitmap, table);
        dst_row += bitmap->pitch;
        src_offset += video_bitmap.pitch;
    }
}

/* Sets the display's gamma, given in tenths, under the video lock; nothing when the lock fails. */
void __cdecl video_SetGamma(int gamma)
{
    if (vid_video_Lock("video_SetGamma")) {
        hal_SetGamma((float)gamma / 10.0f);
    }
    vid_video_Unlock("video_SetGamma");
}

/* Sets or clears video_buffer_in_use under the video lock; nothing when the lock fails. While it is set
   vid_video_BlitLines draws nothing and vid_sprite_handler leaves the sprites as they are. */
void __cdecl video_useBuffer(bool on)
{
    if (vid_video_Lock("video_useBuffer")) {
        video_buffer_in_use = on;
    }
    vid_video_Unlock("video_useBuffer");
}
