#include "rs3d_decls.h"

/* pcplay.c: INSANE's animation player, a LecShare module that offers the ANIMPLAY service. It opens an
   animation file in a player (animplay_player) and paces it with two timers: the one-shot sync timer says
   when the next frame is due, and the frame timer, at the rate the animation should play at, adds to
   sync_ticks, from which each paced read takes one, so that animplay_sync_frame can shorten the delay when
   the player falls behind and lengthen it when it gets ahead. The blocks of the file are read and drawn by
   the animplay module. Sweet's animation objects take their frames from it one at a time, and anm_AnimPlay
   plays a whole file with animplay_play. */

/* The rate the clock that timer periods count is taken to have; it runs about 4 percent faster (see
   timer_tick). A period is TIMER_TICKS_PER_SECOND / frame rate. */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif

/* The results of animplay_read_frame, which a player's state keeps. */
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
/* What animplay_sync_frame returns besides, when it has read nothing: the state stays as it was. */
#ifndef READ_NOT_DUE
#define READ_NOT_DUE 6
#endif

/* The bits of a player's flags read or set here; animplay_read_frame, the ANIMFRAME service and the
   decoders behind it read the others, and PLAY_FLAG_BEHIND. */
#ifndef PLAY_FLAG_SOUND
#define PLAY_FLAG_SOUND 0x1
#endif
#ifndef PLAY_FLAG_NEVER_BEHIND
#define PLAY_FLAG_NEVER_BEHIND 0x2
#endif
#ifndef PLAY_FLAG_BEHIND
#define PLAY_FLAG_BEHIND 0x8000
#endif

/* bitmap_services.alloc's type for the screen's own pixel size and format */
#ifndef BITMAP_TYPE_SCREEN
#define BITMAP_TYPE_SCREEN (-1)
#endif

/* A timer that fires once for each period it is given. */
#ifndef TIMER_ONE_SHOT
#define TIMER_ONE_SHOT 0x2
#endif
/* A timer whose count the TIMER service's adjust corrects to a real elapsed time. */
#ifndef TIMER_ADJUSTED
#define TIMER_ADJUSTED 0x8
#endif

/* Register entry of the insane_animplay LECMODULE: keeps the service table and the configuration
   string, and registers the module's three interfaces. Always 0. */
int __cdecl animplay_register(LecShare_ServiceTable *lecshare, char *config)
{
    animplay_lecshare = lecshare;
    animplay_module_config = config;
    animplay_lecshare->Register("LECMODULE=insane_animplay", &animplay_lecmodule_interface);
    animplay_lecshare->Register("ANIMPLAY=insane", &animplay_interface);
    animplay_lecshare->Register("DEBUG=insane_animplay", &animplay_debug_interface);
    INT_006b0f44 = 307200;
    INT_006b0f40 = 1000;
    return 0;
}

/* The module has no option to set: always -1. */
int __cdecl animplay_config(void)
{
    return -1;
}

/* Unregister entry of the LECMODULE: takes the three interfaces back out of the service table. */
void __cdecl animplay_unregister(void)
{
    animplay_lecshare->Unregister("ANIMPLAY=insane");
    animplay_lecshare->Unregister("LECMODULE=insane_animplay");
    animplay_lecshare->Unregister("DEBUG=insane_animplay");
}

/* Startup entry of the LECMODULE: subscribes the services the player uses. Returns 0, or -1 after
   reporting the first one missing; VIRTHERC and SOUND may be missing without an error. */
int __cdecl animplay_startup(void)
{
    animplay_memory = animplay_lecshare->Subscribe("MEMORY.workspace", animplay_module_config);
    animplay_virtherc = animplay_lecshare->Subscribe("VIRTHERC.debug", animplay_module_config);
    animplay_streamer = animplay_lecshare->Subscribe("STREAMER.spooler", animplay_module_config);
    animplay_animframe = animplay_lecshare->Subscribe("ANIMFRAME.render", animplay_module_config);
    animplay_bitmap = animplay_lecshare->Subscribe("BITMAP.buffers", animplay_module_config);
    animplay_timer = animplay_lecshare->Subscribe("TIMER.clocks", animplay_module_config);
    animplay_sound = animplay_lecshare->Subscribe("SOUND.lipsync", animplay_module_config);

    if (animplay_memory == NULL) {
        animplay_lecshare->Printf("AnimPlay Module: Cannot allocate memory services.");
        return -1;
    }
    if (animplay_streamer == NULL) {
        animplay_lecshare->Printf("AnimPlay Module: Cannot allocate streamer services.");
        return -1;
    }
    if (animplay_animframe == NULL) {
        animplay_lecshare->Printf("AnimPlay Module: Cannot allocate animframe services.");
        return -1;
    }
    if (animplay_bitmap == NULL) {
        animplay_lecshare->Printf("AnimPlay Module: Cannot allocate bitmap services.");
        return -1;
    }
    if (animplay_timer == NULL) {
        animplay_lecshare->Printf("AnimPlay Module: Cannot allocate timer services.");
        return -1;
    }
    return 0;
}

/* Shutdown entry of the LECMODULE: hands the subscribed services back. */
void __cdecl animplay_shutdown(void)
{
    animplay_lecshare->Unsubscribe(animplay_memory);
    animplay_lecshare->Unsubscribe(animplay_streamer);
    animplay_lecshare->Unsubscribe(animplay_animframe);
    animplay_lecshare->Unsubscribe(animplay_bitmap);
    animplay_lecshare->Unsubscribe(animplay_timer);
    if (animplay_virtherc != NULL) {
        animplay_lecshare->Unsubscribe(animplay_virtherc);
    }
    if (animplay_sound != NULL) {
        animplay_lecshare->Unsubscribe(animplay_sound);
    }
}

/* Plays an animation file loops times (0: without end) in a width x height bitmap of its own, shown
   at x, y, and returns when it is over. A rate of 0 is 15 frames a second. frame_proc, which may be
   NULL, is called with each frame before it is shown; when it aborts the player, that frame is not
   shown and no further loop is played. The frame that comes with READ_LAST is neither handed to it nor
   shown. Returns the last animplay_open's result, or -1 without the bitmap. */
int __cdecl animplay_play(char *filename, int rate, int flags, int x, int y, int width, int height, int decode_arg1,
                          int decode_arg2, animplay_frame_proc frame_proc, int loops, int buffer_size,
                          int max_frame_size)
{
    int was_aborted;
    int result;
    bitmap *render_bitmap;
    uint palette_flags = 0;
    uint blit_flags = 0;
    int state;
    animplay_player *anim;
    uint palette[256];
    int loops_left;

    if (rate == 0) {
        rate = 15;
    }
    if (animplay_bitmap->alloc(&render_bitmap, width, height, BITMAP_TYPE_SCREEN) != 0) {
        animplay_lecshare->Printf("Cannot allocate render bitmap.");
        return -1;
    }
    if (loops == 0) {
        loops = -1;
    }
    /* loops is not 0 now, so the loop runs at least once and sets result */
    loops_left = loops;
    /* note: a file that does not open is tried again for each loop, without end when loops is 0 */
    while (loops_left-- != 0) {
        result = animplay_open((void **)&anim, filename, rate, buffer_size, max_frame_size, flags);
        if (result == 0) {
            do {
                palette_flags = 0;
                blit_flags = 0;
                state = animplay_next_frame(anim, render_bitmap, NULL, 0, 0, palette, &blit_flags, &palette_flags,
                                            decode_arg1, decode_arg2);
                if (state == READ_DRAWN || state == READ_DRAWN_PRELOAD || state == READ_DRAWN_EARLY) {
                    if (frame_proc != NULL) {
                        was_aborted = anim->aborted;
                        frame_proc(anim, render_bitmap, palette, blit_flags, palette_flags);
                        if (was_aborted == 0 && anim->aborted != 0) {
                            loops_left = 0;
                            break;
                        }
                    }
                    animplay_display(anim, render_bitmap, NULL, x, y, palette, blit_flags, palette_flags, flags);
                }
            } while (state >= 0 && state != READ_LAST);
            animplay_close((void **)&anim);
        }
    }
    animplay_bitmap->free(&render_bitmap);
    return result;
}

/* Opens an animation file in a new player, stored through anim, and starts its two timers; rate is
   in frames a second and must not be 0. Of flags, PLAY_FLAG_SOUND lets the player start the sound,
   and PLAY_FLAG_NEVER_BEHIND keeps it from telling the decoders that it is behind (PLAY_FLAG_BEHIND);
   the rest is for animplay_load, animplay_read_frame and the decoders. Returns 0, or -1 with *anim
   NULL. */
int __cdecl animplay_open(void **anim, char *filename, int rate, int buffer_size, int max_frame_size, int flags)
{
    animplay_player *player;

    player = animplay_memory->alloc(sizeof(animplay_player), "F:\\btm\\INSANE\\source\\ANIMATE\\Pcplay.c", 317);
    if (player != NULL) {
        if (animplay_streamer->create(&player->streamer, buffer_size, max_frame_size) == 0) {
            player->open_flags = flags;
            player->target_delay = TIMER_TICKS_PER_SECOND / rate;
            player->frame_delay = TIMER_TICKS_PER_SECOND / rate;
            player->sync_ticks = 0;
            player->behind = 0;
            player->state = READ_DRAWN;
            player->count_ticks = 0;
            *anim = player;
            if (animplay_init_player(*anim) == 0) {
                if (animplay_load(*anim, filename, flags, -1, -1, 0) == 0) {
                    player->sync_timer = animplay_timer->add(animplay_sync_timer_proc, 1, TIMER_ONE_SHOT, player);
                    if (player->sync_timer != 0) {
                        player->frame_timer =
                            animplay_timer->add(animplay_frame_timer_proc, player->target_delay, TIMER_ADJUSTED, player);
                        if (player->frame_timer != 0) {
                            player->stopped = 0;
                            return 0;
                        }
                        if (animplay_virtherc != NULL && (animplay_debug_flags & 0x20000) != 0) {
                            animplay_virtherc->printf("AnimPlay Module: Cannot allocate frame timer");
                        }
                        animplay_timer->remove(player->sync_timer);
                    } else if (animplay_virtherc != NULL && (animplay_debug_flags & 0x20000) != 0) {
                        animplay_virtherc->printf("AnimPlay Module: Cannot allocate sync timer");
                    }
                } else {
                    /* note: animplay_virtherc is not checked for NULL here, nor for the message about the
                       animation module below; the other three check it */
                    animplay_virtherc->printf("AnimPlay Module: Cannot open file %s", filename);
                }
                animplay_exit_player(*anim);
            } else {
                animplay_virtherc->printf("AnimPlay Module: Cannot init Animation module");
            }
            animplay_streamer->destroy(&player->streamer);
        } else if (animplay_virtherc != NULL && (animplay_debug_flags & 0x20000) != 0) {
            animplay_virtherc->printf("AnimPlay Module: Cannot allocate streamer buffers");
        }
        if (player != NULL) {
            animplay_memory->free(player, "F:\\btm\\INSANE\\source\\ANIMATE\\Pcplay.c", 369);
        }
        player = NULL;
    }
    *anim = NULL;
    return -1;
}

/* Returns the player's current frame delay in milliseconds. */
int __cdecl animplay_get_frame_time(void *anim)
{
    animplay_player *player = anim;

    return player->frame_delay * 1000 / TIMER_TICKS_PER_SECOND;
}

/* Tops up the player's stream, by more 2048-byte blocks a call while the buffer is under 60 percent
   full and by fewer while it is over, then runs animplay_sync_frame and returns its state; -1, with
   nothing done, once the player has stopped. */
int __cdecl animplay_next_frame(void *anim, bitmap *target, bitmap_clip_rect *clip, int x, int y, uint *palette,
                                uint *blit_flags, uint *flags, int decode_arg1, int decode_arg2)
{
    animplay_player *player = anim;
    int buffer_fill;

    if (player->stopped != 0) {
        return -1;
    }
    buffer_fill = animplay_streamer->get_fill(player->streamer);
    if (buffer_fill > 60 && animplay_fill_blocks > 4) {
        animplay_fill_blocks--;
    } else if (buffer_fill < 60 && animplay_fill_blocks < 12) {
        animplay_fill_blocks++;
    }
    animplay_streamer->fill(player->streamer, animplay_fill_blocks << 11);
    return animplay_sync_frame(player, target, clip, x, y, palette, blit_flags, flags, decode_arg1, decode_arg2);
}

/* Shows a decoded frame through the ANIMFRAME service; the player itself is not used. */
void __cdecl animplay_display(void *anim, bitmap *frame, bitmap_clip_rect *rect, int x, int y, uint *palette,
                              uint blit_flags, uint palette_flags, uint flags)
{
    animplay_animframe->display(frame, rect, x, y, palette, blit_flags, palette_flags, flags);
}

/* Closes the player *anim, which must not be NULL: removes its timers, stops the sound if one was
   started, frees the streamer and the player, sets *anim to NULL and resets the ANIMFRAME service. */
void __cdecl animplay_close(void **anim)
{
    animplay_player *player = *anim;

    animplay_timer->remove(player->sync_timer);
    animplay_timer->remove(player->frame_timer);
    /* note: animplay_sound_started stays set, so the next player starts with it */
    if (animplay_sound_started != 0 && animplay_sound != NULL) {
        animplay_sound->stop();
    }
    animplay_exit_player(player);
    animplay_streamer->destroy(&player->streamer);
    if (*anim != NULL) {
        animplay_memory->free(*anim, "F:\\btm\\INSANE\\source\\ANIMATE\\Pcplay.c", 464);
    }
    *anim = NULL;
    animplay_animframe->reset();
}

/* Sets the player's rate, in frames a second and not 0, and the period of both its timers. */
void __cdecl animplay_set_rate(void *anim, int rate)
{
    animplay_player *player = anim;

    player->target_delay = TIMER_TICKS_PER_SECOND / rate;
    player->frame_delay = TIMER_TICKS_PER_SECOND / rate;
    animplay_timer->set_period(player->sync_timer, player->frame_delay);
    animplay_timer->set_period(player->frame_timer, player->target_delay);
}

/* Forgets the sync ticks counted so far and starts the sync timer, a one-shot, again with the frame
   delay as its period. */
void __cdecl animplay_reset_timer(void *anim)
{
    animplay_player *player = anim;

    player->sync_ticks = 0;
    animplay_timer->set_period(player->sync_timer, player->frame_delay);
}

/* Tells whether animplay_sync_frame would read now: 1 when the last read left READ_WAITING or the sync
   timer has fired since the last paced read, else 0. */
int __cdecl animplay_frame_due(void *anim)
{
    animplay_player *player = anim;

    return player->state == READ_WAITING || player->sync_pending != 0;
}

/* Reads the next frame when it is due and returns the player's new state; READ_NOT_DUE, with nothing
   read, when the sync timer has not fired since the last paced read. In state READ_WAITING it reads at
   once. Otherwise the read is paced: it takes one sync tick and first changes the frame delay. While
   ticks are left over, or the state is READ_DRAWN_PRELOAD, READ_PAUSED or READ_LAST, the delay is held
   to the target and each read makes it shorter by a sixteenth or an eighth of the target, down to 1;
   while the count is negative, each read makes it longer by as much, up to four thirds of the target; a
   count of 0 brings it back towards the target. A negative state stops the player. */
int __cdecl animplay_sync_frame(animplay_player *player, bitmap *target, bitmap_clip_rect *clip, int x, int y,
                                uint *palette, uint *blit_flags, uint *flags, int decode_arg1, int decode_arg2)
{
    int buffer_fill;

    if (player->state == READ_WAITING) {
        player->state = animplay_read_frame(player, target, clip, x, y, palette, blit_flags, flags, player->open_flags,
                                            decode_arg1, decode_arg2);
        if (player->state < 0) {
            player->stopped = 1;
        }
        return player->state;
    }
    if (player->sync_pending != 0) {
        buffer_fill = animplay_streamer->get_fill(player->streamer);
        player->sync_ticks--;
        player->sync_pending = 0;
        if (player->sync_ticks > 0 || player->state == READ_DRAWN_PRELOAD || player->state == READ_PAUSED ||
            player->state == READ_LAST) {
            if (player->frame_delay > player->target_delay) {
                player->frame_delay = player->target_delay;
            }
            if (player->sync_ticks == 1) {
                player->frame_delay -= player->target_delay / 16;
            } else {
                player->frame_delay -= player->target_delay / 8;
            }
            if (player->frame_delay < 1) {
                player->frame_delay = 1;
            }
        } else if (player->sync_ticks < 0) {
            if (player->frame_delay < player->target_delay) {
                player->frame_delay = player->target_delay;
            }
            if (player->sync_ticks == -1) {
                player->frame_delay += player->target_delay / 16;
            } else {
                player->frame_delay += player->target_delay / 8;
            }
            if (player->frame_delay > player->target_delay * 4 / 3) {
                player->frame_delay = player->target_delay * 4 / 3;
            }
        } else if (player->sync_ticks == 0) {
            player->frame_delay = (player->frame_delay + player->target_delay) >> 1;
            if (player->frame_delay > player->target_delay + player->target_delay / 8) {
                player->frame_delay -= player->target_delay / 8;
            } else if (player->frame_delay < player->target_delay - player->target_delay / 8) {
                player->frame_delay += player->target_delay / 8;
            } else {
                player->frame_delay = player->target_delay;
            }
        }
        animplay_timer->set_period(player->sync_timer, player->frame_delay);
        if (player->sync_ticks > 1) {
            player->behind = 1;
        } else if (player->sync_ticks < 0) {
            player->behind = 0;
        }
        player->state = animplay_read_frame(player, target, clip, x, y, palette, blit_flags, flags,
                                            player->behind != 0 && (player->open_flags & PLAY_FLAG_NEVER_BEHIND) == 0
                                                ? player->open_flags | PLAY_FLAG_BEHIND
                                                : player->open_flags,
                                            decode_arg1, decode_arg2);
        if (animplay_virtherc != NULL && (animplay_debug_flags & 0xc0000000) != 0) {
            animplay_virtherc->fill_rect(0, 10, animplay_virtherc->get_width(), 4, 0x20);
            animplay_virtherc->set_cursor(0, 10);
            animplay_virtherc->printf("Buffer:      %ld%%    \n", buffer_fill);
            animplay_virtherc->printf("Frame Delay: %ld (%ld target)     \n", player->frame_delay,
                                      player->target_delay);
            animplay_virtherc->printf("Sync Ticks:  %ld    \n", player->sync_ticks);
            animplay_virtherc->printf("State:       %d    \n", player->state);
        }
        if (player->state < 0) {
            player->stopped = 1;
        }
        if (player->state == READ_DRAWN_EARLY) {
            player->count_ticks = 1;
        }
        return player->state;
    }
    return READ_NOT_DUE;
}

/* Callback of the sync timer, with the player as its user pointer: a frame is due. The timer is a
   one-shot: it fires again only after the next set_period. */
void __cdecl animplay_sync_timer_proc(int timer, void *anim)
{
    animplay_player *player = anim;

    player->sync_pending++;
}

/* Callback of the frame timer, with the player as its user pointer. Nothing happens until a paced
   read has given READ_DRAWN_EARLY. Then, for a player opened with PLAY_FLAG_SOUND, it starts the sound
   once 7 sync ticks are counted; it stops a started sound when the count is negative; and while no
   sound is started it counts one more tick, up to 20. */
void __cdecl animplay_frame_timer_proc(int timer, void *anim)
{
    animplay_player *player = anim;

    if (player->count_ticks != 0) {
        if ((player->open_flags & PLAY_FLAG_SOUND) != 0 && animplay_sound_started == 0 && player->sync_ticks >= 7) {
            animplay_sound_started = 1;
            if (animplay_sound != NULL) {
                animplay_sound->start();
            }
        } else if (animplay_sound_started != 0 && player->sync_ticks < 0) {
            animplay_sound_started = 0;
            if (animplay_sound != NULL) {
                animplay_sound->stop();
            }
        }
        if (player->sync_ticks < 20 && animplay_sound_started == 0) {
            player->sync_ticks++;
        }
    }
}

/* Info slot of the DEBUG interface: the module's name (0), the interface's (1), its description (2),
   an empty string for any other index. */
char *__cdecl animplay_debug_info(int index)
{
    switch (index) {
    case 0:
        return "Insane AnimPlay";
    case 1:
        return "Insane AnimPlay Debug Interface";
    case 2:
        return "This is the debugging interface for the Insane Animation module.";
    default:
        return "";
    }
}

/* Setflags slot of the DEBUG interface: sets the module's debug flags. */
void __cdecl animplay_debug_setflags(uint flags)
{
    animplay_debug_flags = flags;
}

/* Getflags slot of the DEBUG interface: returns the module's debug flags. */
uint __cdecl animplay_debug_getflags(void)
{
    return animplay_debug_flags;
}
