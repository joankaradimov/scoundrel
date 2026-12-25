#include "rs3d_decls.h"

/* obj@0x5036f0: the front end's general script natives: waiting and the script clock (in hundredths of a
   second), playing an animation file, asking whether a key is down, reading and writing the registry,
   drawing lines, boxes and text into the script's bitmap, and a search in a string without regard to case.
   What the drawing natives touch goes to the dirty rectangles. Beside them stands the prompt for the
   program's disk, wor_InsertDisk, which the bundle module and CheckCD call and whose text, DiskMessage, a
   script can replace. */

/* the rate the users of the timer service's clock take it to have, that of the PC timer chip; the clock
   itself moves on by a 60th of it every 16 ms, about 4 percent faster */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif
/* the unit of the scripts' Delay and GetTicks, a hundredth of a second at that rate */
#ifndef SCRIPT_TICK
#define SCRIPT_TICK (TIMER_TICKS_PER_SECOND / 100)
#endif
/* how long a paused animation waits between two looks at the keyboard */
#ifndef PAUSE_POLL_TIME
#define PAUSE_POLL_TIME (TIMER_TICKS_PER_SECOND / 30)
#endif

#ifndef KEY_ESCAPE
#define KEY_ESCAPE 0x1b
#endif
#ifndef KEY_SPACE
#define KEY_SPACE 0x20
#endif

#ifndef CURSOR_BUSY
#define CURSOR_BUSY 2
#endif

#ifndef BLOCKY16_TAG_SET_BLIT_HOOK
#define BLOCKY16_TAG_SET_BLIT_HOOK 1
#endif
#ifndef BLOCKY16_TAG_END
#define BLOCKY16_TAG_END 0
#endif

#ifndef PLAY_FLAG_SOUND
#define PLAY_FLAG_SOUND 0x1
#endif
#ifndef PLAY_FLAG_NO_CLEAR
#define PLAY_FLAG_NO_CLEAR 0x4
#endif
#ifndef PLAY_FLAG_KEEP_RATE
#define PLAY_FLAG_KEEP_RATE 0x8
#endif
/* the player does not blit the frames itself */
#ifndef PLAY_FLAG_NO_BLIT
#define PLAY_FLAG_NO_BLIT 0x4000
#endif

#ifndef TEXT_DEFAULT_FONT
#define TEXT_DEFAULT_FONT ((void *)-1)
#endif

#ifndef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))
#endif
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

/* The bundle module's disk prompt (main and fett_main hand it to bundle_config), which CheckCD calls
   too. Shows DiskMessage, translated and with the disk's number (disk counts from 0, the message from 1),
   and waits for a key that is pressed after the call; keys queued before it are thrown away. ESC ends
   the program; any other key closes the message and returns 0, which tells the bundle module to look for
   the disk again. retry, the number of attempts so far, is not read. */
int __cdecl wor_InsertDisk(int disk, int retry)
{
    void *win;
    int key;

    while (app_keyboard->Read(1) != 0)
        ;

    win = wor_MessageOpen(app_polyglot->translate(NULL, DiskMessage), disk + 1);
    do {
        gsys_ReadInput();
        rogue_keyboard_Update();
        key = app_keyboard->Read(1);
    } while (key == 0);
    wor_MessageClose(win);

    if (key == KEY_ESCAPE)
        exit(0);
    return 0;
}

/* Script native: replaces the message wor_InsertDisk shows, a printf format that is given the disk's
   number. NULL and a text of 200 characters or more change nothing. Returns 0 in every case. */
int __cdecl wor_SetDiskMessage(char *message)
{
    if (message != NULL && strlen(message) < sizeof(DiskMessage))
        strcpy(DiskMessage, message);
    return 0;
}

/* Script native: makes the script's thread yield for the rest of this time slice. Returns 0. */
int __cdecl Sleep(clami_native_context *ctx)
{
    ctx->yield = 1;
    return 0;
}

/* Script native: waits for delay hundredths of a second. From 0 up only the script waits: the thread
   yields and the interpreter calls this again, with the start time kept in the context, until the
   time has passed. Below 0 the whole program waits here for -delay, under the busy cursor.
   Returns 0. */
int __cdecl Delay(clami_native_context *ctx, int delay)
{
    int time;
    int old_frame;

    time = app_timer->get_time();
    if (delay < 0) {
        old_frame = wor_CursorSet(CURSOR_BUSY);
        app_timer->wait(-delay * SCRIPT_TICK);
        wor_CursorSet(old_frame);
    } else if (ctx->delay_start == 0) {
        /* note: a delay that starts while the clock is at 0 starts again on the next call */
        ctx->delay_start = time;
        ctx->yield = 1;
        ctx->call_again = 1;
    } else if (time >= ctx->delay_start && time < ctx->delay_start + delay * SCRIPT_TICK) {
        ctx->yield = 1;
        ctx->call_again = 1;
    } else {
        ctx->delay_start = 0;
    }
    return 0;
}

/* Script native: returns the timer service's clock in hundredths of a second, the unit of Delay. */
int __cdecl GetTicks(void)
{
    int time;

    time = app_timer->get_time();
    return time / SCRIPT_TICK;
}

/* Script native: puts the script's thread into the thread group priority. The script service's
   code_run_threads runs only the root threads of the group it is given, and all its callers in the
   program give it group 0: a root thread in another group is not run again, and in a thread that another
   one called the group has no effect. Returns 0. */
int __cdecl Priority(clami_native_context *ctx, int priority)
{
    ctx->group = (short)priority;
    return 0;
}

/* Script native: plays the animation file dir + file with its corner at x, y and returns when it is
   over, with the player's result. rate is in frames a second (0 for 15) and goes before the file's own;
   width and height are the size of the player's bitmap, not of what is shown. loops is the number of
   times it plays, 0 for without end; below 0 it plays -loops times and the screen is not marked dirty
   afterwards. The mouse pointer is hidden meanwhile. The decoder's blit hook draws the frames
   (anm_AnimBlit), not the player. */
int __cdecl anm_AnimPlay(char *dir, char *file, int rate, int x, int y, int width, int height, int loops)
{
    int result;
    char path[200];
    bitmap *screen;

    sprintf(path, "%s%s", dir, file);
    app_mouse->Hide();
    anm_blit_x = x;
    anm_blit_y = y;
    blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, anm_AnimBlit, BLOCKY16_TAG_END);
    result = app_animplay->play(path, rate,
                                PLAY_FLAG_SOUND | PLAY_FLAG_NO_CLEAR | PLAY_FLAG_KEEP_RATE | PLAY_FLAG_NO_BLIT,
                                x, y, width, height, -1, 0, anm_AnimPlayProc, ABS(loops), 1000000, 1000000);
    blocky16_config(BLOCKY16_TAG_SET_BLIT_HOOK, NULL, BLOCKY16_TAG_END);
    app_mouse->Restore();

    if (loops >= 0) {
        screen = app_video->GetBitmap();
        if (screen != NULL)
            swe_DirtyRectAdd(0, 0, screen->width, screen->height);
    }
    return result;
}

/* The player's callback while anm_AnimPlay runs, called once each frame but an animation's last is
   decoded: takes one key from the keyboard service's queue. ESC aborts the animation; SPACE empties the
   queue, waits until it holds a key again and then resets the player's timer. Returns 0. */
int __cdecl anm_AnimPlayProc(void *anim, bitmap *frame, uint *palette, uint blit_flags, uint palette_flags)
{
    int key;

    key = app_keyboard->Read(1);
    if (key == KEY_ESCAPE)
        app_animplay->abort(anim);
    if (key == KEY_SPACE) {
        while (app_keyboard->Read(1) != 0)
            app_timer->wait(PAUSE_POLL_TIME);
        /* note: rogue_keyboard_Update, which fills the queue, runs only in FettMain_FruteLoop and
           wor_InsertDisk, and so not while an animation plays: this wait does not end */
        while (app_keyboard->Read(1) == 0)
            app_timer->wait(PAUSE_POLL_TIME);
        app_animplay->reset_timer(anim);
    }
    return 0;
}

/* The blocky16 decoder's blit hook while anm_AnimPlay runs: blits the decoded frame src to the
   screen at anm_blit_x, anm_blit_y, with the decoder's clip rectangle, and ignores where the decoder
   would have put it. Returns 0, which tells the player that its own bitmap holds nothing to show. */
int __cdecl anm_AnimBlit(bitmap *dst, bitmap_clip_rect *clip, int x, int y, bitmap *src, void *palette, void *table)
{
    app_video->Blit(src, anm_blit_x, anm_blit_y, clip);
    return 0;
}

/* Script native without a body: sets no rate and returns 0. */
int __cdecl anm_AnimSetRate(int rate)
{
    return 0;
}

/* Script native: returns the keyboard service's key-down byte, 0 when the key is up. key is a scan code,
   not the key code that the natives which read keys return, except for the codes the service tests by name
   (0x145 num lock, 0x164 to 0x168 shift, alt and control); 0x4000 and 0x2000 added to it ask for alt and
   control to be down too. */
int __cdecl ctl_KeyboardQuery(int key)
{
    return app_keyboard->Query(key);
}

/* Script native: sets the registry key, by the four parts of its path, that the natives below read
   and write. */
void __cdecl reg_RegistrySetEntry(char *software, char *company, char *product, char *version)
{
    app_registry->set_entry(software, company, product, version);
}

/* Script native: writes a 4-byte value; returns 0, or -1 when that fails. */
int __cdecl reg_RegistryWriteValue(char *name, int value)
{
    return app_registry->write_value(name, value);
}

/* Script native: returns a 4-byte value, or -1 when it cannot be read. */
int __cdecl reg_RegistryReadValue(char *name)
{
    return app_registry->read_value(name);
}

/* Script native: writes size bytes of data as a value; returns 0, or -1 when that fails. */
int __cdecl reg_RegistryWriteData(char *name, void *data, int size)
{
    return app_registry->write_data(name, data, size);
}

/* Script native: reads a value of at most size bytes into data; returns 0, or -1 when that fails.
   The native table runs it for reg_RegistryReadString too. */
int __cdecl reg_RegistryReadData(char *name, void *data, int size)
{
    return app_registry->read_data(name, data, size);
}

/* Script native: writes a string as a value, its closing zero with it; returns 0, or -1 when that
   fails. */
int __cdecl reg_RegistryWriteString(char *name, char *str)
{
    return app_registry->write_string(name, str);
}

/* Script native: draws the one-pixel outline of a rectangle into the script's bitmap and marks the
   rectangle dirty. Returns 0. The native table runs it for gra_DrawRectAlpha too, whose sixth
   argument, the alpha, it does not read. */
int __cdecl gra_DrawRect(clami_native_context *ctx, int x, int y, int width, int height, uint color)
{
    swe_DirtyRectAdd(x, y, width, height);
    bitmap_draw_rect(ctx->user->bitmap, ctx->user->clip, x, y, width, height, color);
    return 0;
}

/* Draws the one-pixel outline of a rectangle into the script's bitmap, blended with alpha, and marks
   the rectangle dirty. Returns 0. Nothing in the program refers to it: the native table's entry of
   this name runs gra_DrawRect. */
int __cdecl gra_DrawRectAlpha(clami_native_context *ctx, int x, int y, int width, int height, uint color, int alpha)
{
    swe_DirtyRectAdd(x, y, width, height);
    bitmap_fill_rect_alpha(ctx->user->bitmap, ctx->user->clip, x, y, width, 1, color, alpha);
    bitmap_fill_rect_alpha(ctx->user->bitmap, ctx->user->clip, x, y + height - 1, width, 1, color, alpha);
    bitmap_fill_rect_alpha(ctx->user->bitmap, ctx->user->clip, x, y + 1, 1, height - 2, color, alpha);
    bitmap_fill_rect_alpha(ctx->user->bitmap, ctx->user->clip, x + width - 1, y + 1, 1, height - 2, color, alpha);
    /* note: the opaque outline goes over the blended one and hides it */
    bitmap_draw_rect(ctx->user->bitmap, ctx->user->clip, x, y, width, height, color);
    return 0;
}

/* Script native: fills a rectangle of the script's bitmap with one color and marks it dirty.
   Returns 0. */
int __cdecl gra_DrawBox(clami_native_context *ctx, int x, int y, int width, int height, uint color)
{
    swe_DirtyRectAdd(x, y, width, height);
    bitmap_fill_rect(ctx->user->bitmap, ctx->user->clip, x, y, width, height, color);
    return 0;
}

/* Script native: fills a rectangle of the script's bitmap with one color, blended with alpha over
   what is there, and marks it dirty. Returns 0. */
int __cdecl gra_DrawBoxAlpha(clami_native_context *ctx, int x, int y, int width, int height, uint color, int alpha)
{
    swe_DirtyRectAdd(x, y, width, height);
    bitmap_fill_rect_alpha(ctx->user->bitmap, ctx->user->clip, x, y, width, height, color, alpha);
    return 0;
}

/* Script native: draws a line between two points into the script's bitmap and marks the rectangle
   around it dirty. Returns 0. */
int __cdecl gra_DrawLine(clami_native_context *ctx, int x0, int y0, int x1, int y1, uint color)
{
    int dy;
    int dx;
    int min_y;
    int min_x;

    dy = ABS(y0 - y1);
    dx = ABS(x0 - x1);
    min_y = MIN(y0, y1);
    min_x = MIN(x0, x1);
    swe_DirtyRectAdd(min_x, min_y, dx + 1, dy + 1);
    bitmap_draw_line(ctx->user->bitmap, ctx->user->clip, x0, y0, x1, y1, color);
    return 0;
}

/* Script native without a body: draws nothing and returns -1. */
int __cdecl gra_XYPrintTres(clami_native_context *ctx, int p2, int p3, int p4, int p5, int p6, int p7)
{
    return -1;
}

/* Script native: prints a formatted text in the default font into the script's bitmap, inside its
   clip rectangle, and marks the bitmap's rows from y to the one the text service returns dirty, over
   their whole width. The six arguments go to the format whether it uses them or not. Returns 0. */
int __cdecl gra_XYPrintf(clami_native_context *ctx, int x, int y, int default_color, int back_color, uint flags,
                         char *format, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    int end_y;

    end_y = app_text->printf(TEXT_DEFAULT_FONT, ctx->user->bitmap, ctx->user->clip, x, y, default_color, back_color,
                             flags, ctx->user->clip, format, arg1, arg2, arg3, arg4, arg5, arg6);
    swe_DirtyRectAdd(0, y, ctx->user->bitmap->width, end_y - y + 1);
    return 0;
}

/* Script native: strstr without regard to case. Returns the first place in string where str stands,
   or NULL where there is none, and for an empty string whatever str is. */
char *__cdecl strstri(char *string, char *str)
{
    int len;
    int i;
    int c;
    int str_c;

    len = strlen(str);
    for (; *string != '\0'; string++) {
        for (i = 0; i < len; i++) {
            c = toupper(string[i]);
            str_c = toupper(str[i]);
            if (c != str_c)
                goto next;
        }
        return string;
    next:;
    }
    return NULL;
}
