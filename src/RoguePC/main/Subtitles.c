#include "rs3d_decls.h"

/* subtitles.c: the subtitle of the spoken line, one at a time, in the levels and the cut scenes. speech.c
   starts it with the text's number and the handle of the stream that speaks it; the text is broken into
   lines and shown in pages of up to three, each for its lines' share of the clip's length. The state is in
   sub, the text in the one layer of the font subtitles_font. Lines 546 and 547 are a special case: they do
   not wait for the voice, do not run out, and stand at the view's right edge. */

#ifndef SUBTITLE_NONE
#define SUBTITLE_NONE 0xffff
#endif
#ifndef SUBTITLE_FONT
#define SUBTITLE_FONT 11
#endif
#ifndef SUBTITLE_MAX_GLYPHS
#define SUBTITLE_MAX_GLYPHS 300
#endif
#ifndef SUBTITLE_PAGE_LINES
#define SUBTITLE_PAGE_LINES 3
#endif
#ifndef GLYPH_NONE
#define GLYPH_NONE 0xff
#endif
#ifndef FONTS_FORMAT_LEFT
#define FONTS_FORMAT_LEFT 0x1
#endif
#ifndef LAYER_POINT_SAMPLED
#define LAYER_POINT_SAMPLED 0x20
#endif

/* Loads the voice texts, allocates the subtitle state with no subtitle shown, loads the subtitle font
   with one text layer and its color, and measures the font's line height on a two-line text. */
void __cdecl Subtitles_Init(void)
{
    uchar color[4] = { 0xe1, 0xaf, 0x00, 0xff };
    layer *text_layer;

    TextResource_LoadVoice("voice_TXT");
    sub = gsys_malloc(sizeof(subtitle), 0);
    if (sub == NULL) {
        _assert("sub != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\Subtitles.c", 53);
    }
    sub->text_id = SUBTITLE_NONE;
    Subtitles_SetPosition(0, 0);
    subtitles_font = SUBTITLE_FONT;
    fonts_LoadFont(NULL, subtitles_font, 1, SUBTITLE_MAX_GLYPHS);
    fonts_SetFormat(FONTS_FORMAT_LEFT, 0, 0);
    fonts_SetLayerColor(subtitles_font, 0, color);
    fonts_Print(subtitles_font, "A\nA", 0, -100, 10);
    text_layer = fonts_GetLayer(subtitles_font, 0);
    text_layer->flags |= LAYER_POINT_SAMPLED;
    sub->line_height = (uchar)text_layer->offsets[1].y;
}

/* Sets where the subtitle is drawn and the widest line it may have, in pixels of a 640x480 screen,
   which Subtitles_Draw scales to the screen's size: x counts from 24 pixels right of the left edge, y from the
   bottom edge, and the lines may reach 296 pixels from the left edge. */
void __cdecl Subtitles_SetPosition(short x, short y)
{
    /* the original scales the three here and leaves the letters as they are, small on a large screen */
    sub->x = (short)(x + 24);
    sub->y = y;
    sub->width = (short)(296 - sub->x);
}

/* Unloads the subtitle font and frees the subtitle state. */
void __cdecl Subtitles_Exit(void)
{
    fonts_UnloadFont(subtitles_font);
    gsys_free(sub);
}

/* Starts the subtitle of a voice line: decodes its text and keeps the handle of the stream that speaks
   it. Subtitles_Update lays the text out and shows it once the stream plays. */
void __cdecl Subtitles_Start(ushort text_id, uint voice)
{
    sub->text_id = text_id;
    TextResource_DecodeVoiceText(text_id);
    sub->voice = voice;
    sub->page = 0;
    sub->laid_out = 0;
}

/* Hides the subtitle. */
void __cdecl Subtitles_Stop(void)
{
    sub->text_id = SUBTITLE_NONE;
}

/* Puts the subtitle's text layer at the head of the view's front layers and positions it, while a page
   of a subtitle is shown. Voice lines 546 and 547 are placed against the view's right edge. */
void __cdecl Subtitles_Draw(hal_view *ctx)
{
    layer *text_layer;
    float scale_x; /* the two are not in the original */
    float scale_y;

    if (sub->text_id != SUBTITLE_NONE && sub->page > 0) {
        text_layer = fonts_GetLayer(subtitles_font, 0);
        text_layer->next = ctx->front_layers;
        if (text_layer->next != NULL) {
            text_layer->next->prev = text_layer;
        }
        text_layer->prev = NULL;
        ctx->front_layers = text_layer;
        params_GetTextScale(&scale_x, &scale_y);
        text_layer->scale_x = scale_x;
        text_layer->scale_y = scale_y;
        if (scale_x != 1.0f) {
            text_layer->flags &= ~LAYER_POINT_SAMPLED; /* letters of uneven pixels otherwise */
        }
        text_layer->x = -ctx->width / 2 + sub->x * scale_x;
        text_layer->y = ctx->height / 2 + (sub->y + sub->scroll_y) * scale_y;
        if (sub->text_id == 546 || sub->text_id == 547) {
            text_layer->x = ctx->width / 2 - (text_layer->offsets[text_layer->width - 1].x
                                              + text_layer->offsets[1].x * 5) * scale_x;
        }
    }
}

/* Runs the subtitle for dt seconds. A new one is first laid out: its text is printed into the layer,
   and where a glyph would start more than sub->width from the line's start, the line is broken at the
   space before its word. Once the voice plays, the text is shown in pages of up to three lines, each
   for its lines' share of the voice's length; after the last page the subtitle is hidden. Voice lines
   546 and 547 do not wait for the voice and count as 2,000,000 seconds long. */
void __cdecl Subtitles_Update(float dt)
{
    int max_width;
    char *text;
    layer *text_layer;
    layer_pos *offsets;
    uchar *mapping;
    int shift_x;
    int line_y;
    int word_start;
    int glyph;
    int lines;
    int i;
    int j;
    float duration[2];
    float time;

    max_width = sub->width;
    if (sub->text_id == SUBTITLE_NONE) {
        return;
    }
    text = TextResource_GetVoiceText(sub->text_id);
    if (text == NULL) {
        return;
    }

    if (sub->laid_out == 0) {
        fonts_Print(subtitles_font, text, 0, (short)(params_GetScreenWidth() * -100 / 640), 10);
        text_layer = fonts_GetLayer(subtitles_font, 0);
        if (text_layer->width == 0) {
            sub->text_id = SUBTITLE_NONE;
            return;
        }
        sub->laid_out = 1;
        sub->chars_shown = 0;
        offsets = text_layer->offsets;
        /* note: never read, stream_get_time writes duration[0] only */
        duration[1] = 0.0f;
        shift_x = 0;
        line_y = 0;
        word_start = 0;
        glyph = 0;
        for (i = 0; text[i] != '\0'; i++) {
            if (text[i] == ' ') {
                word_start = glyph;
            }
            mapping = fonts_GetMapping((uchar)subtitles_font);
            if (mapping[(uchar)text[i]] != GLYPH_NONE) {
                offsets[glyph].x -= (short)shift_x;
                if (offsets[glyph].x > max_width) {
                    line_y += sub->line_height;
                    shift_x += offsets[word_start].x;
                    /* note: runs down to word_start, whose own x becomes 0 in the last round */
                    for (j = glyph; j >= word_start; j--) {
                        offsets[j].x -= offsets[word_start].x;
                        offsets[j].y = (short)line_y;
                    }
                }
                offsets[glyph].y = (short)line_y;
                glyph++;
            }
        }
        sub->num_lines = (uchar)(line_y / sub->line_height + 1);
        sub->num_chars = text_layer->width;
        sub->page = 0;
    }

    if (sub->page == 0) {
        if (sub->text_id == 546 || sub->text_id == 547) {
            sub->timer = 0.0f;
            sub->duration = 2000000.0f;
            sub->page = 1;
        } else {
            time = stream_get_time(sub->voice, duration);
            if (time > 0.0f) {
                sub->timer = 0.0f;
                sub->duration = duration[0];
                sub->page = 1;
            }
        }
    }

    if (sub->page > 0) {
        sub->timer -= dt;
        if (sub->timer <= 0.0f) {
            text_layer = fonts_GetLayer(subtitles_font, 0);
            if (sub->chars_shown >= sub->num_chars) {
                sub->text_id = SUBTITLE_NONE;
                text_layer = fonts_GetLayer(subtitles_font, 0);
            } else {
                if (sub->page > 1) {
                    /* step over the glyphs of the page before */
                    text_layer->map += text_layer->width;
                    text_layer->offsets += text_layer->width;
                }
                line_y = text_layer->offsets[0].y;
                lines = 1;
                for (i = 1; i + sub->chars_shown < sub->num_chars; i++) {
                    if (text_layer->offsets[i].y > line_y) {
                        if (lines >= SUBTITLE_PAGE_LINES) {
                            break;
                        }
                        line_y = text_layer->offsets[i].y;
                        lines++;
                    }
                }
                sub->chars_shown += (ushort)i;
                text_layer->width = (ushort)i;
                sub->scroll_y = (short)-(line_y + sub->line_height);
                if (sub->chars_shown >= sub->num_chars) {
                    /* note: lost, the timer is set anew below */
                    sub->timer += 0.5f;
                    i--;
                } else {
                    sub->page++;
                }
                sub->timer = lines * sub->duration / sub->num_lines;
            }
        }
    }
}
