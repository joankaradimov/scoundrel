#include "rs3d_decls.h"

/* native_printf: where the messages of the front end's code, its scripts and LecShare go: a queue of the
   last 19 messages, in which a new one pushes out the oldest. The front end takes up to nine of them out
   each frame, for its debug box; what is left when the program's main ends goes to standard output. */

/* The script native printf: formats its arguments into native_printf_queue's next slot, advances native_printf_write (19 back to 0) and counts native_printf_pending up to 19. */
void __cdecl native_printf(char *format, ...)
{
    va_list args;

    va_start(args, format);
    /* note: vsprintf has no limit: a message of 200 characters or more runs on into the next slot, and from the
       last slot past the queue into native_printf_write and native_printf_pending */
    vsprintf(native_printf_queue[native_printf_write], format, args);
    va_end(args);
    if (native_printf_write == 19) {
        native_printf_write = 0;
    } else {
        native_printf_write++;
    }
    if (native_printf_pending < 19) {
        native_printf_pending++;
    }
}

/* Returns the oldest message native_printf has queued, or NULL when nothing is queued; takes that one off the queue, or every message when clear_all is non-zero. */
char * __cdecl native_printf_next(int clear_all)
{
    int slot;

    if (native_printf_pending != 0) {
        slot = native_printf_write - native_printf_pending;
        while (slot < 0) {
            slot += 20;   /* back around the queue's 20 slots */
        }
        if (clear_all) {
            native_printf_pending = 0;
        } else {
            native_printf_pending--;
        }
        return native_printf_queue[slot];
    }
    return NULL;
}
