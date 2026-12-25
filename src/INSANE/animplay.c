#include "rs3d_decls.h"

/* animplay: the part of INSANE's animation player that reads the file: it takes the blocks of an animation
   from the streamer, or from animframe's preload buffer, handles the header (frame count, palette, rate) and
   has animframe draw each frame. The player's frame_header holds the tag of the block to handle next, or one
   of the states 'null' (a block's header comes next), 'paws', 'end ' and 'wait', so a read that finds the
   data not there yet is taken up again by the next call. It also changes over to a newly loaded file, passes
   over frames outside the range asked for, and pauses. pcplay.c opens the players and calls
   animplay_read_frame when a frame is due. */

/* The player's frame_header: the tag of the file's block to handle next, or a state of the player's own
   in lower case. */
#ifndef TAG_FLHD
#define TAG_FLHD 0x464c4844   /* 'FLHD' */
#endif
#ifndef TAG_ANNO
#define TAG_ANNO 0x414e4e4f   /* 'ANNO' */
#endif
#ifndef TAG_SHDR
#define TAG_SHDR 0x53484452   /* 'SHDR' */
#endif
#ifndef TAG_FRME
#define TAG_FRME 0x46524d45   /* 'FRME' */
#endif
#ifndef TAG_NULL
#define TAG_NULL 0x6e756c6c   /* 'null': the next block's header is still to be read */
#endif
#ifndef TAG_PAWS
#define TAG_PAWS 0x70617773   /* 'paws': paused, the last frame is drawn again */
#endif
#ifndef TAG_END
#define TAG_END 0x656e6420    /* 'end ': the last frame is out and no other file is ready */
#endif
#ifndef TAG_WAIT
#define TAG_WAIT 0x77616974   /* 'wait': the preload buffer has run out; the file, or another preload, is awaited */
#endif

/* What the player's block holds in place of an address. */
#ifndef BLOCK_NOT_READY
#define BLOCK_NOT_READY ((byte *)-1)
#endif
#ifndef BLOCK_INVALID
#define BLOCK_INVALID ((byte *)-2)
#endif

/* The results of animplay_read_frame. */
#ifndef READ_INVALID
#define READ_INVALID (-2)
#endif
#ifndef READ_ABORTED
#define READ_ABORTED (-1)
#endif
#ifndef READ_DRAWN
#define READ_DRAWN 0
#endif
#ifndef READ_DRAWN_EARLY
#define READ_DRAWN_EARLY 1
#endif
#ifndef READ_DRAWN_PRELOAD
#define READ_DRAWN_PRELOAD 2
#endif
#ifndef READ_PAUSED
#define READ_PAUSED 3
#endif
#ifndef READ_LAST
#define READ_LAST 4
#endif
#ifndef READ_WAITING
#define READ_WAITING 5
#endif

#ifndef PLAY_FLAG_NO_CLEAR
#define PLAY_FLAG_NO_CLEAR 0x4
#endif
#ifndef PLAY_FLAG_KEEP_RATE
#define PLAY_FLAG_KEEP_RATE 0x8
#endif
#ifndef PLAY_FLAG_NO_PALETTE
#define PLAY_FLAG_NO_PALETTE 0x2000
#endif

/* The palette flags animframe_display reads: show the palette, and blank the screen's first. */
#ifndef PALETTE_FLAG_SHOW
#define PALETTE_FLAG_SHOW 0x1
#endif
#ifndef PALETTE_FLAG_BLANK
#define PALETTE_FLAG_BLANK 0x2
#endif

#ifndef PARSE_ABORT
#define PARSE_ABORT 0x1
#endif
#ifndef PARSE_RESET_TIMER
#define PARSE_RESET_TIMER 0x2
#endif

/* The player's pause_state, and the requests animplay_set_state takes beside its values. */
#ifndef PAUSE_OFF
#define PAUSE_OFF 0
#endif
#ifndef PAUSE_ON
#define PAUSE_ON 1
#endif
#ifndef PAUSE_STEP
#define PAUSE_STEP 3
#endif
#ifndef PAUSE_REQUEST_TOGGLE
#define PAUSE_REQUEST_TOGGLE 2
#endif
#ifndef PAUSE_REQUEST_STEP
#define PAUSE_REQUEST_STEP 4
#endif
#ifndef PAUSE_REQUEST_QUERY
#define PAUSE_REQUEST_QUERY 5
#endif

#ifndef PALETTE_BYTES
#define PALETTE_BYTES 1024
#endif

/* Puts a player in its starting state: closes what its streamer had open and clears the header's flags,
   the frame number and the load, preload, abort and pause members; the frame count becomes 1 and a
   block header is to be read next. The range is left as it was. Always returns 0. */
int __cdecl animplay_init_player(animplay_player *anim)
{
    animplay_streamer->close(anim->streamer);
    anim->play_flags = 0;
    anim->frame = 0;
    anim->frame_header = TAG_NULL;
    anim->frame_count = 1;
    anim->load_pending = 0;
    anim->aborted = 0;
    anim->pause_state = PAUSE_OFF;
    anim->preload_pending = 0;
    anim->from_preload = 0;
    return 0;
}

/* The counterpart of animplay_init_player: it has nothing to undo. */
void __cdecl animplay_exit_player(animplay_player *anim)
{
}

/* Handles the stream's blocks up to and including the next frame to draw, and draws that into bitmap.
   Returns
     READ_DRAWN for a frame drawn, but READ_DRAWN_PRELOAD for one from the preload buffer, else
       READ_DRAWN_EARLY for one numbered below 10, else READ_LAST for the last the header counted;
     READ_LAST too for each call that finds the player in the 'end ' state;
     READ_PAUSED in the 'paws' state, where the frame before is drawn again: for each call while the
       player is paused, and for the first one after it was let run or step;
     READ_WAITING when the stream does not have the data yet, or in the 'wait' state: call again later;
     READ_ABORTED once after animplay_abort;
     READ_INVALID for a block the streamer refuses, or one whose tag is unknown.
   A SHDR block on the way writes palette and flags. The last two parameters only go to the decoders. */
int __cdecl animplay_read_frame(animplay_player *anim, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                                uint *palette, uint *blit_flags, uint *flags, uint read_flags, int decoder_arg1,
                                int decoder_arg2)
{
    if (anim->aborted) {
        anim->aborted = 0;
        return READ_ABORTED;
    }

    do {
        switch (anim->frame_header) {
        case TAG_NULL:
            if (anim->preload_pending) {
                anim->preload_pending = 0;
                anim->from_preload = 1;
            }
            animplay_read_block(anim, 8);
            if (anim->block == BLOCK_NOT_READY)
                return READ_WAITING;
            if (anim->block == BLOCK_INVALID)
                return READ_INVALID;
            if (anim->block == NULL)
                break;
            /* The tag and the size are big-endian; an odd size is padded to an even one. */
            anim->frame_header = (uint)anim->block[0] << 24 | anim->block[1] << 16 | anim->block[2] << 8 | anim->block[3];
            anim->block_size = (((uint)anim->block[4] << 24 | anim->block[5] << 16 | anim->block[6] << 8 | anim->block[7]) + 1) & ~1u;
            break;

        case TAG_SHDR:
            animplay_read_block(anim, anim->block_size);
            if (anim->block == BLOCK_NOT_READY)
                return READ_WAITING;
            if (anim->block == BLOCK_INVALID)
                return READ_INVALID;
            anim->frame_header = TAG_NULL;
            if (anim->block == NULL)
                break;
            animplay_handle_header(anim, anim->block, palette, flags);
            break;

        case TAG_FLHD:
            animplay_read_block(anim, anim->block_size);
            if (anim->block == BLOCK_NOT_READY)
                return READ_WAITING;
            if (anim->block == BLOCK_INVALID)
                return READ_INVALID;
            /* note: the one block handed on without a test for NULL */
            animplay_animframe->setup(anim->block, anim->block_size);
            anim->frame_header = TAG_NULL;
            break;

        case TAG_ANNO:
            animplay_read_block(anim, anim->block_size);
            if (anim->block == BLOCK_NOT_READY)
                return READ_WAITING;
            if (anim->block == BLOCK_INVALID)
                return READ_INVALID;
            anim->frame_header = TAG_NULL;
            break;

        case TAG_FRME:
            animplay_read_block(anim, anim->block_size);
            if (anim->block == BLOCK_NOT_READY)
                return READ_WAITING;
            if (anim->block == BLOCK_INVALID)
                return READ_INVALID;
            anim->frame_header = TAG_NULL;
            if (anim->block == NULL)
                break;
            anim->frame++;
            if (!anim->from_preload && animplay_skip_frame(anim)) {
                if (anim->frame >= anim->frame_count - 1) {
                    if (animplay_streamer->is_ready(anim->streamer) || anim->preload_pending)
                        anim->frame_header = TAG_NULL;
                    else
                        anim->frame_header = TAG_END;
                }
                break;
            }
            animplay_draw_frame(anim, bitmap, clip, x, y, palette, blit_flags, flags, read_flags, decoder_arg1, decoder_arg2);
            if (anim->frame >= anim->frame_count - 1 && !anim->from_preload) {
                if (animplay_streamer->is_ready(anim->streamer) || anim->preload_pending)
                    anim->frame_header = TAG_NULL;
                else
                    anim->frame_header = TAG_END;
            } else if (anim->pause_state == PAUSE_ON) {
                anim->frame_header = TAG_PAWS;
            } else if (anim->pause_state == PAUSE_STEP) {
                anim->pause_state = PAUSE_ON;
            }
            return anim->from_preload ? READ_DRAWN_PRELOAD
                 : anim->frame < 10 ? READ_DRAWN_EARLY
                 : anim->frame < anim->frame_count - 1 ? READ_DRAWN : READ_LAST;

        case TAG_PAWS:
            animplay_draw_frame(anim, bitmap, clip, x, y, palette, blit_flags, flags, read_flags, decoder_arg1, decoder_arg2);
            if (anim->pause_state != PAUSE_ON) {
                if (anim->pause_state == PAUSE_STEP)
                    anim->pause_state = PAUSE_ON;
                anim->frame_header = TAG_NULL;
            }
            return READ_PAUSED;

        case TAG_END:
            anim->frame++;
            if (!animplay_skip_frame(anim))
                animplay_draw_frame(anim, bitmap, clip, x, y, palette, blit_flags, flags, read_flags, decoder_arg1, decoder_arg2);
            /* A negative size looks ahead in the preload buffer: is there another block header? */
            if (animplay_streamer->is_ready(anim->streamer) || (anim->preload_pending && animplay_animframe->read_preload(-8) != NULL))
                anim->frame_header = TAG_NULL;
            return READ_LAST;

        case TAG_WAIT:
            if (animplay_streamer->is_ready(anim->streamer) || (anim->preload_pending && animplay_animframe->read_preload(-8) != NULL))
                anim->frame_header = TAG_NULL;
            return READ_WAITING;

        default:
            animplay_lecshare->Printf("Read invalid frame header %c%c%c%c -- CD may be dirty or damaged.", anim->frame_header >> 24, anim->frame_header >> 16, anim->frame_header >> 8, anim->frame_header);
            return READ_INVALID;
        }
    } while (true);
}

/* Takes the next size bytes of the animation and leaves their address in the player's block. They come
   from the streamer: BLOCK_NOT_READY or BLOCK_INVALID stand for its refusals, and NULL for its change to
   the file animplay_load asked for, which clears load_pending and makes the frame number -1. While
   from_preload is set they come from animframe's preload buffer: NULL at its end, which clears
   from_preload and the range's start and length and puts the player in the 'wait' state (a caller
   that was reading a block's body then sets TAG_NULL over it). */
void __cdecl animplay_read_block(animplay_player *anim, int size)
{
    if (anim->from_preload) {
        anim->block = animplay_animframe->read_preload(size);
        animplay_streamer->get_frame(anim->streamer, -1);
        if (anim->block == NULL) {
            anim->from_preload = 0;
            anim->range_frames = 0;
            anim->range_start = 0;
            anim->frame_header = TAG_WAIT;
        }
    } else {
        anim->block = (byte *)animplay_streamer->get_frame(anim->streamer, size);
        if (anim->block == BLOCK_NOT_READY)
            return;
        if (anim->block == NULL) {
            anim->frame = -1;
            anim->load_pending = 0;
        }
    }
}

/* Tells whether the player's current frame is to be passed over: while a load is pending, when the
   stream still gives the file before, one more than range_frames past range_start; afterwards one before
   seek_frame, which becomes -1 once it is reached. A negative range_frames or seek_frame passes over
   none. A frame from the preload buffer never is passed over; the number of any other frame that is not
   goes to animplay_last_frame. */
int __cdecl animplay_skip_frame(animplay_player *anim)
{
    if (anim->from_preload)
        return 0;
    if (anim->load_pending) {
        if (anim->range_frames >= 0 && anim->frame > anim->range_frames + anim->range_start)
            return 1;
    } else if (anim->seek_frame >= 0) {
        if (anim->frame < anim->seek_frame)
            return 1;
        anim->seek_frame = -1;
    }
    animplay_last_frame = anim->frame;
    return 0;
}

/* Draws the frame in the player's block into bitmap, which is cleared first unless read_flags or the
   player's play_flags hold PLAY_FLAG_NO_CLEAR. The result of the parse can abort the player or reset
   its timer (animframe's own parser never asks for the abort). Always returns 0. */
int __cdecl animplay_draw_frame(animplay_player *anim, bitmap *bitmap, bitmap_clip_rect *clip, int x, int y,
                                uint *palette, uint *blit_flags, uint *flags, uint read_flags, int decoder_arg1,
                                int decoder_arg2)
{
    int result;

    if (!((read_flags | anim->play_flags) & PLAY_FLAG_NO_CLEAR))
        bitmap_clear(bitmap, 0);
    result = animplay_animframe->parse_blocks(bitmap, clip, x, y, palette, blit_flags, flags, read_flags | anim->play_flags, decoder_arg1, decoder_arg2, anim->block, anim->block_size);
    if (result & PARSE_ABORT)
        animplay_abort(anim);
    if (result & PARSE_RESET_TIMER)
        animplay_interface.reset_timer(anim);
    return 0;
}

/* Handles a SHDR block: the frame count is the short at 2, the microseconds a frame lasts the int at 14,
   and the 256 palette entries start at 22. The palette is copied and flagged for display unless the
   player was loaded with PLAY_FLAG_NO_PALETTE; the rate is set, and the timer reset, unless the period
   is 0 or the player was loaded with PLAY_FLAG_KEEP_RATE. */
void __cdecl animplay_handle_header(animplay_player *anim, byte *header, uint *palette, uint *flags)
{
    anim->play_flags = anim->load_flags;
    if (!(anim->load_flags & PLAY_FLAG_NO_PALETTE)) {
        memory_copy(palette, header + 22, PALETTE_BYTES);
        *flags |= PALETTE_FLAG_SHOW | PALETTE_FLAG_BLANK;
    }
    anim->frame_count = *(short *)(header + 2);
    if (*(int *)(header + 14) != 0 && !(anim->play_flags & PLAY_FLAG_KEEP_RATE)) {
        animplay_interface.set_rate(anim, 1000000 / *(int *)(header + 14));
        animplay_interface.reset_timer(anim);
    }
}

/* Returns the player's load_pending: set by animplay_load, cleared when the streamer changes to the file. */
int __cdecl animplay_is_load_pending(animplay_player *anim)
{
    return anim->load_pending;
}

/* Stops the animation: resets animframe, and makes the next animplay_read_frame return READ_ABORTED. */
void __cdecl animplay_abort(animplay_player *anim)
{
    animplay_animframe->reset();
    anim->aborted = 1;
}

/* Has the player's streamer open filename, past the file's first 8 bytes, at its next fill. load_pending
   is set until the first block read from the streamer after that; a file played before goes on until
   then, but only frames more of its frames are drawn. The new one is drawn from its frame to_frame on
   (see animplay_set_range, also for negative values). preload other than 0 makes the player
   take its blocks from animframe's preload buffer from the next block header on. Returns 0, or -1 when
   the file does not open. */
int __cdecl animplay_load(animplay_player *anim, char *filename, int flags, int frames, int to_frame, int preload)
{
    anim->preload_pending = preload;
    anim->load_flags = flags;
    if (animplay_streamer->open(anim->streamer, filename, 8) != 0)
        return -1;
    anim->load_pending = 1;
    animplay_set_range(anim, frames, to_frame);
    return 0;
}

/* Sets which frames animplay_skip_frame passes over: while a load is pending, those more than frames past
   the current one; in the file loaded, those before to_frame. A negative value turns its half off. */
void __cdecl animplay_set_range(animplay_player *anim, int frames, int to_frame)
{
    anim->range_start = anim->frame;
    anim->seek_frame = to_frame;
    anim->range_frames = frames;
}

/* Changes the player's pause state and returns it. PAUSE_REQUEST_TOGGLE pauses a running player and lets
   any other run, PAUSE_REQUEST_STEP has a player that is not running advance one frame and pause again,
   PAUSE_REQUEST_QUERY changes nothing, and any other value becomes the state itself. */
int __cdecl animplay_set_state(animplay_player *anim, int state)
{
    if (state == PAUSE_REQUEST_TOGGLE) {
        if (anim->pause_state != PAUSE_OFF)
            anim->pause_state = PAUSE_OFF;
        else
            anim->pause_state = PAUSE_ON;
    } else if (state == PAUSE_REQUEST_STEP) {
        if (anim->pause_state != PAUSE_OFF)
            anim->pause_state = PAUSE_STEP;
    } else if (state != PAUSE_REQUEST_QUERY) {
        anim->pause_state = state;
    }
    return anim->pause_state;
}
