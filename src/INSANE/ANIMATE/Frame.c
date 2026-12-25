#include "rs3d_decls.h"

/* frame.c: INSANE's frame decoder for animation files, the LecShare service "ANIMFRAME=insane" that the
   animation player (pcplay.c, animplay) uses. It splits a frame into its tagged blocks and hands each to the
   decoder registered for its tag as FLOBDEC, of which this program has one, blocky16; a palette block it
   handles itself, at once or as a fade over several frames. It can also keep a block in an overlay buffer to
   decode it again later, and collect data in a preload buffer for the player to read in place of the file,
   but the sizes of both come from animframe_config, which this program never calls: there are no such
   buffers, and the blocks for them do nothing. animframe_display shows the picture and the palette on the
   screen, as far as the player's flags allow. */

#ifndef PALETTE_BYTES
#define PALETTE_BYTES 1024
#endif
#ifndef BITMAP_FORMAT_PALETTE
#define BITMAP_FORMAT_PALETTE 0
#endif

/* The bits of the player's flags read here: no palette and no picture to the screen, and playback is late. */
#ifndef PLAY_FLAG_NO_PALETTE
#define PLAY_FLAG_NO_PALETTE 0x2000
#endif
#ifndef PLAY_FLAG_NO_BLIT
#define PLAY_FLAG_NO_BLIT 0x4000
#endif
#ifndef PLAY_FLAG_BEHIND
#define PLAY_FLAG_BEHIND 0x8000
#endif

/* What a frame leaves in palette_flags: show the palette, and blank the screen's first. */
#ifndef PALETTE_FLAG_SHOW
#define PALETTE_FLAG_SHOW 0x1
#endif
#ifndef PALETTE_FLAG_BLANK
#define PALETTE_FLAG_BLANK 0x2
#endif

/* A bit of animframe_parse_blocks' result: a decoder asked for the player's timer to be reset. */
#ifndef PARSE_RESET_TIMER
#define PARSE_RESET_TIMER 0x2
#endif

/* Registers the module's three interfaces with the service manager. */
int __cdecl animframe_register(LecShare_ServiceTable *lecshare, char *config)
{
    animframe_lecshare = lecshare;
    animframe_module_config = config;
    animframe_lecshare->Register("LECMODULE=insane_animframe", &animframe_lecmodule_interface);
    animframe_lecshare->Register("ANIMFRAME=insane", &animframe_interface);
    animframe_lecshare->Register("DEBUG=animframe", &animframe_debug_interface);
    return 0;
}

/* Takes option and value pairs up to an option of 0: 1 is the overlay buffer's size, 2 the preload buffer's.
   Returns -1 at an unknown option. */
int __cdecl animframe_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    while (option != 0) {
        switch (option) {
        case 1:
            animframe_overlay_size = va_arg(args, int);
            break;
        case 2:
            animframe_preload_size = va_arg(args, int);
            break;
        default:
            return -1;
        }
        option = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* Takes the module's three interfaces back from the service manager. */
void __cdecl animframe_unregister(void)
{
    animframe_lecshare->Unregister("ANIMFRAME=insane");
    animframe_lecshare->Unregister("LECMODULE=insane_animframe");
    animframe_lecshare->Unregister("DEBUG=animframe");
}

/* Subscribes to the services the module uses, allocates the overlay and preload buffers and subscribes to every
   FLOBDEC decoder, up to 100, keeping its id and flags. Returns 0 or -1. */
int __cdecl animframe_startup(void)
{
    int i;
    int err;
    char *config;

    animframe_bitmap = animframe_lecshare->Subscribe("BITMAP.buffers", animframe_module_config);
    animframe_memory = animframe_lecshare->Subscribe("MEMORY.workspace", animframe_module_config);
    if (animframe_bitmap == NULL) {
        animframe_lecshare->Printf("AnimFrame Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (animframe_memory == NULL) {
        animframe_lecshare->Printf("AnimFrame Module: Cannot allocate memory services.");
        return -1;
    }
    animframe_virtherc = animframe_lecshare->Subscribe("VIRTHERC.debug", animframe_module_config);
    animframe_video = animframe_lecshare->Subscribe("VIDEO.display", animframe_module_config);

    if (animframe_overlay_size != 0) {
        animframe_overlay_buffer =
            animframe_memory->alloc(animframe_overlay_size, "F:\\btm\\INSANE\\source\\ANIMATE\\Frame.c", 205);
        err = (animframe_overlay_buffer != NULL) - 1;
        if (err != 0) {
            animframe_lecshare->Printf("AnimFrame Module: Can't allocate overlay buffer (%ld bytes)",
                                       animframe_overlay_size);
            return err;
        }
    }
    if (animframe_preload_size != 0) {
        animframe_preload_buffer =
            animframe_memory->alloc(animframe_preload_size, "F:\\btm\\INSANE\\source\\ANIMATE\\Frame.c", 206);
        err = (animframe_preload_buffer != NULL) - 1;
        if (err != 0) {
            animframe_lecshare->Printf("AnimFrame Module: Can't allocate preload buffer (%ld bytes)",
                                       animframe_preload_size);
            return err;
        }
    }

    for (i = 0; i < 100; i++) {
        animframe_flobdec[i] = NULL;
    }
    animframe_num_flobdec = animframe_lecshare->GetNumEntries("FLOBDEC");
    if (animframe_num_flobdec > 100) {
        animframe_num_flobdec = 100;
    }
    for (i = 0; i < animframe_num_flobdec; i++) {
        config = animframe_lecshare->GetEntry("FLOBDEC", i);
        if (config != NULL) {
            animframe_flobdec[i] = animframe_lecshare->Subscribe("FLOBDEC.temp", config);
            animframe_flobdec_ids[i] = animframe_flobdec[i]->get_id();
            animframe_flobdec_flags[i] = animframe_flobdec[i]->get_flags();
        }
    }
    return 0;
}

/* Hands every service and decoder back to the service manager and frees the two buffers. */
void __cdecl animframe_shutdown(void)
{
    int i;

    animframe_lecshare->Unsubscribe(animframe_bitmap);
    /* note: the memory service is handed back before its last two uses below */
    animframe_lecshare->Unsubscribe(animframe_memory);
    if (animframe_video != NULL) {
        animframe_lecshare->Unsubscribe(animframe_video);
    }
    if (animframe_virtherc != NULL) {
        animframe_lecshare->Unsubscribe(animframe_virtherc);
    }
    if (animframe_overlay_buffer != NULL) {
        if (animframe_overlay_buffer != NULL) {
            animframe_memory->free(animframe_overlay_buffer, "F:\\btm\\INSANE\\source\\ANIMATE\\Frame.c", 256);
        }
        animframe_overlay_buffer = NULL;
    }
    if (animframe_preload_buffer != NULL) {
        if (animframe_preload_buffer != NULL) {
            animframe_memory->free(animframe_preload_buffer, "F:\\btm\\INSANE\\source\\ANIMATE\\Frame.c", 257);
        }
        animframe_preload_buffer = NULL;
    }
    for (i = 0; i < animframe_num_flobdec; i++) {
        if (animframe_flobdec[i] != NULL) {
            animframe_lecshare->Unsubscribe(animframe_flobdec[i]);
        }
        animframe_flobdec[i] = NULL;
    }
    animframe_num_flobdec = 0;
}

/* Resets every subscribed decoder. */
void __cdecl animframe_reset(void)
{
    int i;

    for (i = 0; i < animframe_num_flobdec; i++) {
        if (animframe_flobdec[i] != NULL) {
            animframe_flobdec[i]->reset();
        }
    }
}

/* Passes each setup chunk to the decoders whose id is its tag. A chunk is a big-endian tag and size and its data,
   padded to an even length. */
int __cdecl animframe_setup(byte *chunks, int size)
{
    uint tag;
    uint chunk_size;
    int i;

    while (size > 4) {
        tag = (chunks[0] << 24) | (chunks[1] << 16) | (chunks[2] << 8) | chunks[3];
        chunk_size = (chunks[4] << 24) | (chunks[5] << 16) | (chunks[6] << 8) | chunks[7];
        for (i = 0; i < animframe_num_flobdec; i++) {
            if (tag != 0 && tag == animframe_flobdec_ids[i] && animframe_flobdec[i] != NULL) {
                animframe_flobdec[i]->setup(chunks + 8, chunk_size);
            }
        }
        chunks += chunk_size + 8;
        size -= chunk_size + 8;
        if (chunk_size & 1) {
            chunks++;
            size--;
        }
    }
    return 0;
}

/* Parses one frame's blocks, each a big-endian tag and size and its data, padded to an even length. A block whose tag
   is a decoder's id goes to that decoder; the module handles 'load', 'stor', 'ftch' and 'npal' itself. The parts that
   changed are flagged in *blit_flags and *palette_flags. After the last block it takes one step of a palette fade.
   The result has PARSE_RESET_TIMER where a decoder asked for it, and bit 0x8000 at a tag that is none, which ends the
   parse there and then. */
int __cdecl animframe_parse_blocks(bitmap *bitmap, bitmap_clip_rect *clip, int x, int y, uint *palette, uint *blit_flags,
                                   uint *palette_flags, int play_flags, int decoder_arg1, int decoder_arg2,
                                   byte *block, int size)
{
    int flags;
    uint block_size;
    int store_overlay = 0;
    uint tag;
    int decode_result;
    int i;
    int result = 0;
    animframe_palette_block *npal;
    int color;
    uint channel0;
    uint channel1;
    uint channel2;
    uint channel3;

    flags = ((play_flags & PLAY_FLAG_BEHIND) ? 4 : 0) | ((play_flags & 0x10) ? 0x10 : 0) | ((play_flags & 0x20) ? 0x20 : 0);

    while (size > 4) {
        tag = (block[0] << 24) | (block[1] << 16) | (block[2] << 8) | block[3];
        block_size = (block[4] << 24) | (block[5] << 16) | (block[6] << 8) | block[7];
        if (animframe_virtherc != NULL && (animframe_debug_flags & 0x80000)) {
            animframe_virtherc->printf("Parsing Block '%c%c%c%c' (%ld)\n", block[0], block[1], block[2], block[3],
                                       block_size);
        }

        for (i = 0; i < animframe_num_flobdec; i++) {
            if (tag != 0 && tag == animframe_flobdec_ids[i] && animframe_flobdec[i] != NULL) {
                if (store_overlay && animframe_overlay_buffer != NULL && (animframe_flobdec_flags[i] & 0x10)) {
                    if (block_size + 8 < (uint)animframe_overlay_size) {
                        memory_copy(animframe_overlay_buffer, block, block_size + 8);
                        animframe_overlay_index = i;
                    } else {
                        animframe_overlay_index = -1;
                    }
                    store_overlay = 0;
                }
                decode_result = animframe_flobdec[i]->decode(bitmap, clip, x, y, palette, block + 8, block_size, flags,
                                                             decoder_arg1, decoder_arg2);
                if (decode_result & 1) {
                    *blit_flags |= 1;
                }
                if (decode_result & 2) {
                    *palette_flags |= PALETTE_FLAG_SHOW;
                }
                if (decode_result & 4) {
                    *palette_flags |= PALETTE_FLAG_BLANK;
                }
                if (decode_result & 0x80) {
                    result |= PARSE_RESET_TIMER;
                }
                break;
            }
        }

        block += 8;
        if (i >= animframe_num_flobdec) {
            switch (tag) {
            case 0x6c6f6164: /* 'load' */
                animframe_preload((short *)block, block_size);
                break;

            case 0x73746f72: /* 'stor': the next block of a decoder that allows it is kept for 'ftch' */
                store_overlay = 1;
                break;

            case 0x66746368: /* 'ftch': decode the kept block again */
                if (animframe_overlay_buffer != NULL && animframe_overlay_index >= 0) {
                    decode_result = animframe_flobdec[animframe_overlay_index]->decode(
                        bitmap, clip, x, y, palette, animframe_overlay_buffer + 8,
                        (animframe_overlay_buffer[4] << 24) | (animframe_overlay_buffer[5] << 16)
                            | (animframe_overlay_buffer[6] << 8) | animframe_overlay_buffer[7],
                        flags, decoder_arg1, decoder_arg2);
                    if (decode_result & 1) {
                        *blit_flags |= 1;
                    }
                    if (decode_result & 2) {
                        *palette_flags |= PALETTE_FLAG_SHOW;
                    }
                    if (decode_result & 4) {
                        *palette_flags |= PALETTE_FLAG_BLANK;
                    }
                }
                break;

            case 0x6e70616c: /* 'npal': a new palette, at once or faded in */
                npal = (animframe_palette_block *)block;
                /* note: first is scaled by a color's 4 bytes twice, right only for 0 */
                if (npal->fade_steps == 0) {
                    memory_copy(palette + npal->first * 4, npal->colors, npal->count * 4);
                    *palette_flags |= npal->palette_flags;
                    animframe_fade_steps = 0;
                } else {
                    memory_copy(animframe_fade_palette, palette, PALETTE_BYTES);
                    memory_copy(animframe_fade_palette + npal->first * 4, npal->colors, npal->count * 4);
                    animframe_fade_steps = npal->fade_steps;
                }
                break;

            default:
                /* note: block is past the header here, so both messages print the size's four bytes, not the tag's */
                if (animframe_virtherc != NULL && (animframe_debug_flags & 0x40000)) {
                    animframe_virtherc->printf("Found Unknown Block '%c%c%c%c'\n", block[-4], block[-3], block[-2],
                                               block[-1]);
                }
                if ((uchar)tag < '0' || (uchar)tag > 'z'
                    || (uchar)(tag >> 8) < '0' || (uchar)(tag >> 8) > 'z'
                    || (uchar)(tag >> 16) < '0' || (uchar)(tag >> 16) > 'z'
                    || (uchar)(tag >> 24) < '0' || (uchar)(tag >> 24) > 'z') {
                    if (animframe_virtherc != NULL && (animframe_debug_flags & 0x20000)) {
                        animframe_virtherc->printf("Bad Header Found '%c%c%c%c'\n", block[-4], block[-3], block[-2],
                                                   block[-1]);
                    }
                    return result | 0x8000;
                }
                break;
            }
        }

        block += block_size;
        size -= block_size + 8;
        if (block_size & 1) {
            block++;
            size--;
        }
    }

    if (animframe_fade_steps != 0) {
        *palette_flags |= PALETTE_FLAG_SHOW;
        for (color = 0; color < 256; color++) {
            channel0 = palette[color] & 0xff;
            channel1 = palette[color] >> 8 & 0xff;
            channel2 = palette[color] >> 16 & 0xff;
            channel3 = palette[color] >> 24 & 0xff;
            /* note: the divisions are unsigned, so a channel that falls does not step evenly */
            palette[color] =
                ((channel0 + ((animframe_fade_palette[color] & 0xff) - channel0) / animframe_fade_steps) & 0xff)
                | ((channel1 + ((animframe_fade_palette[color] >> 8 & 0xff) - channel1) / animframe_fade_steps) & 0xff)
                      << 8
                | ((channel2 + ((animframe_fade_palette[color] >> 16 & 0xff) - channel2) / animframe_fade_steps) & 0xff)
                      << 16
                | ((channel3 + ((animframe_fade_palette[color] >> 24 & 0xff) - channel3) / animframe_fade_steps) & 0xff)
                      << 24;
        }
        animframe_fade_steps--;
    }
    return result;
}

/* Appends a numbered 'load' chunk's data, which starts at its byte 10, to the preload buffer; chunk 0 starts the buffer
   again, and a chunk out of order is ignored. Data that does not fit is dropped, and the next chunk is still taken. */
void __cdecl animframe_preload(short *chunk, int size)
{
    int first_word = chunk[0];
    int chunk_num = chunk[1];

    if (chunk_num == 0) {
        animframe_preload_used = 0;
        animframe_preload_pos = 8;
        animframe_preload_last_chunk = chunk_num - 1;
        animframe_preload_first_word = first_word;
    }
    if (chunk_num == animframe_preload_last_chunk + 1) {
        if (animframe_preload_used + size < animframe_preload_size) {
            memory_copy(animframe_preload_buffer + animframe_preload_used, chunk + 5, size - 10);
            animframe_preload_used += size - 10;
        }
        animframe_preload_last_chunk = chunk_num;
    }
}

/* Returns the next size bytes of the preload buffer and moves past them; past the end it starts again and returns NULL.
   A negative size only looks: it returns the address -size bytes ahead. */
void *__cdecl animframe_read_preload(int size)
{
    if (size < 0) {
        if (animframe_preload_pos - size <= animframe_preload_used) {
            return animframe_preload_buffer + animframe_preload_pos - size;
        }
        return NULL;
    }
    if (animframe_preload_pos + size <= animframe_preload_used) {
        animframe_preload_pos += size;
        return animframe_preload_buffer + animframe_preload_pos - size;
    }
    animframe_preload_pos = 8;
    return NULL;
}

/* Shows a decoded frame and its palette through the video service. */
void __cdecl animframe_display(bitmap *bitmap, bitmap_clip_rect *rect, int x, int y, uint *palette, uint blit_flags,
                               uint palette_flags, uint flags)
{
    if (animframe_video != NULL && (palette_flags & PALETTE_FLAG_BLANK)
        && (bitmap == NULL || animframe_video->GetBitmap()->format == BITMAP_FORMAT_PALETTE) && !(flags & PLAY_FLAG_NO_PALETTE)) {
        animframe_video->PaletteFillRange(0, 0, 256);
    }
    if ((blit_flags & 1) && !(flags & PLAY_FLAG_NO_BLIT) && animframe_video != NULL) {
        animframe_video->Blit(bitmap, x, y, rect);
    }
    if ((palette_flags & PALETTE_FLAG_SHOW) && !(flags & PLAY_FLAG_NO_PALETTE) && animframe_video != NULL) {
        animframe_video->PaletteShow(palette);
    }
}

/* DEBUG interface: the module's name, the interface's name and its description. */
char *__cdecl animframe_debug_info(int index)
{
    switch (index) {
    case 0:
        return "Insane AnimFrame";
    case 1:
        return "Insane AnimFrame Debug Interface";
    case 2:
        return "This is the debugging interface for the Insane Animation Frame module.";
    default:
        return "";
    }
}

/* DEBUG interface: sets the debug flags. */
void __cdecl animframe_debug_setflags(uint flags)
{
    animframe_debug_flags = flags;
}

/* DEBUG interface: returns the debug flags. */
uint __cdecl animframe_debug_getflags(void)
{
    return animframe_debug_flags;
}
