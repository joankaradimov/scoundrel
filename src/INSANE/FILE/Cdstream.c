#include "rs3d_decls.h"

/* cdstream.c: INSANE's file streamer, a LecShare module that offers the STREAMER service: it reads a file
   ahead into a ring buffer, in pieces, while the animation player takes the animation's blocks out of it one
   after another. A block that wraps is completed behind the ring's end, so the caller gets each one whole. A
   second file can be opened while the first is still played: the next fill puts its bytes behind those of
   the first, and the next streamer_get_frame drops what is left of the first and answers 0, once, for the
   change. Its files come from zfilio.c. */

/* 2 KB, a CD's sector: the ring buffer's size and the offset a file is read from are rounded down to
   it. */
#ifndef STREAMER_SECTOR
#define STREAMER_SECTOR 0x800
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Keeps the module manager's services and registers the module and its STREAMER interface. */
int __cdecl streamer_register(LecShare_ServiceTable *lecshare, char *config)
{
    streamer_lecshare = lecshare;
    streamer_module_config = config;
    lecshare->Register("LECMODULE=insane_streamer", &streamer_lecmodule_interface);
    streamer_lecshare->Register("STREAMER=insane_streamer", &streamer_interface);
    return 0;
}

/* Takes both registrations back. */
void __cdecl streamer_unregister(void)
{
    streamer_lecshare->Unregister("STREAMER=insane_streamer");
    streamer_lecshare->Unregister("LECMODULE=insane_streamer");
}

/* Subscribes the MEMORY and FILIO services the streamer needs and reports the first one missing; 0
   or -1. */
int __cdecl streamer_startup(void)
{
    streamer_memory = streamer_lecshare->Subscribe("MEMORY.workspace", streamer_module_config);
    streamer_filio = streamer_lecshare->Subscribe("FILIO.io", streamer_module_config);
    if (streamer_memory == NULL) {
        streamer_lecshare->Printf("Streamer Module: Cannot allocate memory services.");
        return -1;
    }
    if (streamer_filio == NULL) {
        streamer_lecshare->Printf("Streamer Module: Cannot allocate filio services.");
        return -1;
    }
    return 0;
}

/* Hands the memory and filio services streamer_startup subscribed back to the module manager. */
void __cdecl streamer_shutdown(void)
{
    streamer_lecshare->Unsubscribe(streamer_memory);
    streamer_lecshare->Unsubscribe(streamer_filio);
}

/* STREAMER slot 0: allocates a streamer with a ring buffer of buffer_size (rounded down to whole
   sectors) plus max_frame_size bytes, the room a frame that wraps is completed in; 0, or -1 with
   *streamer left as it was. The creator has to call streamer_close before the first fill. */
int __cdecl streamer_create(void **streamer, uint buffer_size, int max_frame_size)
{
    streamer_state *state;
    int err;

    /* note: the read and the write position, busy and the two flags keep what the allocator left in
       them: streamer_close sets them */
    state = streamer_memory->alloc(sizeof(streamer_state),
                                   "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cdstream.c", 195);
    err = state != NULL ? 0 : -1;
    if (err == 0) {
        state->error_callback = NULL;
        state->buffer = streamer_memory->alloc(buffer_size + (uint)max_frame_size,
                                               "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cdstream.c",
                                               199);
        err = state->buffer != NULL ? 0 : -1;
        if (err == 0) {
            state->buffer_size = (int)(buffer_size & ~(uint)(STREAMER_SECTOR - 1));
            state->max_frame_size = max_frame_size;
            state->buffer_end = state->buffer + state->buffer_size;
            state->file = NULL;
            state->open_offset = 0;
            state->open_pending = 0;
            memset(state->buffer, 0, (size_t)state->buffer_size);
            *streamer = state;
        } else {
            if (state != NULL) {
                streamer_memory->free(state, "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cdstream.c",
                                      214);
            }
            state = NULL;
        }
    }
    return err;
}

/* STREAMER slot 1: closes the file and frees the buffer and the streamer. */
void __cdecl streamer_destroy(void **streamer)
{
    streamer_state *state;

    if (streamer == NULL) {
        return;
    }
    state = *streamer;
    if (state->file != NULL) {
        streamer_filio->close(state->file);
        state->file = NULL;
    }
    if (state->buffer != NULL) {
        streamer_memory->free(state->buffer, "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cdstream.c",
                              239);
    }
    state->buffer = NULL;
    if (*streamer != NULL) {
        streamer_memory->free(*streamer, "D:\\Scoundrel\\Libs\\insane\\source\\FILE\\Cdstream.c", 240);
    }
    *streamer = NULL;
}

/* STREAMER slot 6: closes the file and resets the ring buffer. */
void __cdecl streamer_close(void *streamer)
{
    streamer_state *state = streamer;

    state->rewind_pending = 0;
    state->has_data = 0;
    state->write_pos = state->buffer;
    state->read_pos = state->buffer;
    state->frame_size = 0;
    state->start_skip = 0;
    if (state->file != NULL) {
        streamer_filio->close(state->file);
        state->file = NULL;
    }
    state->busy = 0;
}

/* STREAMER slot 4: opens the file when an open is pending and reads more of it into the ring
   buffer: at most max_bytes, or one largest frame right after the open. */
void __cdecl streamer_fill(void *streamer, int max_bytes)
{
    streamer_state *state = streamer;
    int just_opened;
    int fill_size;
    int read_size;
    int bytes_read;
    byte *write_pos;

    just_opened = streamer_open_file(streamer) == 0;
    if (state->file == NULL) {
        return;
    }
    if (state->file_pos >= state->file_size) {
        return;
    }

    if (state->read_pos <= state->write_pos && state->read_pos != state->buffer) {
        fill_size = state->buffer_end - state->write_pos;
    } else if (state->read_pos == state->buffer
               && state->buffer_end - state->write_pos > STREAMER_SECTOR) {
        fill_size = state->buffer_end - state->write_pos - STREAMER_SECTOR;
    } else {
        fill_size = (state->read_pos - state->write_pos - STREAMER_SECTOR) & ~(STREAMER_SECTOR - 1);
        if (fill_size < STREAMER_SECTOR) {
            return;
        }
    }

    if (!just_opened) {
        if (fill_size > max_bytes) {
            fill_size = max_bytes;
        }
    } else if (fill_size > state->max_frame_size) {
        fill_size = state->max_frame_size;
    }

    read_size = state->file_size - state->file_pos < fill_size ? state->file_size - state->file_pos
                                                               : fill_size;
    bytes_read = streamer_filio->read(state->file, state->write_pos, read_size);
    if (bytes_read == read_size) {
        /* note: both positions move by fill_size, past the end of a file whose rest was shorter */
        state->file_pos += fill_size;
        write_pos = state->write_pos + fill_size;
        if (write_pos >= state->buffer_end) {
            write_pos -= state->buffer_size;
        }
        state->write_pos = write_pos;
        if (state->rewind_pending != 0) {
            state->has_data = 1;
        }
    } else {
        streamer_filio->seek(state->file, state->file_pos, SEEK_SET);    /* from the start */
        if (state->error_callback != NULL) {
            state->error_callback(0, NULL);
        }
    }
}

/* STREAMER slot 2: sets the file to stream from (NULL: the one already open, which there has to be)
   and its start offset; the next fill opens it. 0, or -1, with nothing changed, when a trial open of
   it fails. */
int __cdecl streamer_open(void *streamer, char *name, int offset)
{
    streamer_state *state = streamer;
    void *file;

    if (name != NULL) {
        file = streamer_filio->open(name, "rb");
        if (file == NULL) {
            return -1;
        }
        streamer_filio->close(file);
        strcpy(state->file_name, name);
    } else {
        state->file_name[0] = '\0';
    }
    state->open_offset = offset;
    state->open_pending = 1;
    return 0;
}

/* Carries out a pending streamer_open: opens the file whose name the streamer holds (none: keeps the
   one it has), seeks to the pending offset rounded down to a sector and marks the write position as
   the place where the new bytes start. While the open fails the error callback is asked, with code 1
   and the name: 0 tries again. 0 when it did the work, -2 when the callback gave up or there is none
   (streamer_create sets NULL), the old file still open, -1 when nothing was pending. */
int __cdecl streamer_open_file(void *streamer)
{
    int err = -1;
    streamer_state *state = streamer;
    void *file;

    if (state->open_pending != 0) {
        if (state->file_name[0] != '\0') {
            for (;;) {
                file = streamer_filio->open(state->file_name, "rb");
                if (file != NULL) {
                    break;
                }
                if (state->error_callback == NULL
                    || state->error_callback(1, state->file_name) != 0) {
                    state->open_pending = 0;
                    return -2;
                }
            }
            if (state->file != NULL) {
                streamer_filio->close(state->file);
                state->file = NULL;
            }
            state->file = file;
            streamer_filio->seek(state->file, 0, SEEK_END);    /* to the end */
            state->file_size = streamer_filio->tell(state->file);
        }
        streamer_filio->seek(state->file, state->open_offset & ~(STREAMER_SECTOR - 1), SEEK_SET);
        state->file_pos = state->open_offset & ~(STREAMER_SECTOR - 1);
        state->busy++;
        state->start_pos = state->write_pos;
        state->start_skip = state->open_offset & (STREAMER_SECTOR - 1);
        state->rewind_pending = 1;
        state->has_data = 0;
        state->busy--;
        state->open_pending = 0;
        err = 0;
    }
    return err;
}

/* STREAMER slot 3: tells whether a newly opened file is waiting to be played: its first bytes are in
   the ring buffer, and streamer_get_frame, whose rewind clears both flags, has not gone over to it
   yet. */
int __cdecl streamer_is_ready(void *streamer)
{
    streamer_state *state = streamer;

    return state->has_data != 0 && state->rewind_pending != 0;
}

/* STREAMER slot 5: returns the buffer position of the next frame of frame_size bytes, 0 when it
   rewound to a newly opened file instead, -1 when the bytes are not there yet or no file is open, -2
   for a frame too large. A negative frame_size drops the frame in hand, and with a newly opened file
   what is left of the old one, and returns -1. */
int __cdecl streamer_get_frame(void *streamer, int frame_size)
{
    streamer_state *state = streamer;
    int overflow;
    byte *frame;

    if (state->busy != 0 || state->file == NULL) {
        return -1;
    }
    if (frame_size > state->max_frame_size) {
        streamer_lecshare->Printf("File Streamer:  Invalid frame size %ld", frame_size);
        return -2;
    }

    /* step over the last frame, once however often the next one is asked for
       note: the flag that says it is done is one global for all streamers */
    if (streamer_frame_pending == 0) {
        state->read_pos += state->frame_size;
        state->frame_size = 0;
        if (state->read_pos >= state->buffer_end) {
            state->read_pos -= state->buffer_size;
        }
        streamer_frame_pending = 1;
    }

    if (frame_size < 0) {
        if (state->rewind_pending != 0) {
            state->read_pos = state->start_pos;
            state->frame_size = 0;
        }
        streamer_frame_pending = 0;
        return -1;
    }
    if (state->rewind_pending != 0) {
        streamer_rewind(streamer);
        streamer_frame_pending = 0;
        return 0;
    }

    if (state->rewind_pending == 0 && state->start_skip != 0) {
        frame_size += state->start_skip;
    }
    if (streamer_has_bytes(streamer, frame_size) != 0) {
        streamer_frame_pending = 0;
        state->frame_size = frame_size;
        /* a frame that wraps is completed behind the ring's end */
        overflow = state->read_pos + frame_size - state->buffer_end;
        if (overflow > 0) {
            memory_copy(state->buffer_end, state->buffer, overflow);
        }
        if (state->rewind_pending == 0 && state->start_skip != 0) {
            frame = state->read_pos + state->start_skip;
            state->start_skip = 0;
            return (int)frame;
        }
        return (int)state->read_pos;
    }
    return -1;
}

/* Rewinds a streamer to the buffer position it was opened at and clears the rewind-pending flag;
   returns 0 when it rewound, -1 when the flag was clear. */
int __cdecl streamer_rewind(void *streamer)
{
    streamer_state *state = streamer;

    if (state->rewind_pending != 0) {
        state->rewind_pending = 0;
        state->has_data = 0;
        state->read_pos = state->start_pos;
        state->frame_size = 0;
        return 0;
    }
    return -1;
}

/* Tells whether size bytes are already buffered ahead of the streamer's read cursor, across the
   ring's wrap. */
int __cdecl streamer_has_bytes(void *streamer, int size)
{
    streamer_state *state = streamer;

    if (state->read_pos <= state->write_pos) {
        if (state->write_pos >= state->read_pos + size) {
            return 1;
        }
    } else if (state->write_pos + state->buffer_size >= state->read_pos + size) {
        return 1;
    }
    return 0;
}

/* STREAMER slot 7: how full the ring buffer is, in percent; 100 without a file and near its end. */
int __cdecl streamer_get_fill(void *streamer)
{
    streamer_state *state = streamer;

    if (state->file == NULL) {
        return 100;
    }
    if (state->file_pos >= state->file_size - STREAMER_SECTOR) {
        return 100;
    }
    if (state->read_pos <= state->write_pos) {
        return (state->write_pos - state->read_pos) * 100 / state->buffer_size;
    }
    return (state->write_pos - state->read_pos + state->buffer_size) * 100 / state->buffer_size;
}
