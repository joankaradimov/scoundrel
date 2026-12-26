#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* timer: INSANE's timer module, a LecShare module: a clock, and up to 19 callbacks, each called when its
   period has gone by on that clock. A thread of the module moves the clock and makes the calls. Every 16 ms
   the clock gains a sixtieth of 1193180, the rate its users take it to have, so it runs about 4 percent
   fast; periods and waits are in its units. The movie player and the sprites of the video module have
   callbacks here, the front end takes its time from the clock, and FettMain_FruteLoop suspends the timer
   when it leaves the front end and resumes it when it comes back. */

#ifndef INFINITE
#define INFINITE 0xffffffff
#endif
#ifndef THREAD_PRIORITY_HIGHEST
#define THREAD_PRIORITY_HIGHEST 2
#endif

/* The rate the module's users take the clock to have, that of the PC timer's input. The clock itself moves on by a
   60th of it every 16 ms, which is about 4 percent faster. */
#ifndef TIMER_TICKS_PER_SECOND
#define TIMER_TICKS_PER_SECOND 1193180
#endif

/* A timer flag: the timer's period goes to 0 when it fires, so it stands still until the next set_period. */
#ifndef TIMER_ONE_SHOT
#define TIMER_ONE_SHOT 0x2
#endif

/* LECMODULE slot 0: keeps the LecShare service table and the config string, registers the module and its TIMER
   services, and sets the rate to 300; returns 0. */
int __cdecl timer_register(LecShare_ServiceTable *lecshare, char *config)
{
    timer_lecshare = lecshare;
    timer_module_config = config;
    timer_lecshare->Register("LECMODULE=insane_timer", &timer_lecmodule_interface);
    timer_lecshare->Register("TIMER=insane", &timer_interface);
    timer_rate = 300;
    return 0;
}

/* Sets module options from a zero-terminated list of (option, value) pairs; option 1 sets timer_rate, which has no
   effect on the clock: timer_open ignores the step timer_startup works out from it. Returns -1 on an unknown option,
   0 otherwise. */
int __cdecl timer_config(int option, ...)
{
    va_list args;

    va_start(args, option);
    while (option != 0) {
        switch (option) {
        case 1:
            timer_rate = va_arg(args, int);
            break;
        default:
            return -1; /* note: leaves without va_end, as the code does */
        }
        option = va_arg(args, int);
    }
    va_end(args);
    return 0;
}

/* LECMODULE slot 1: unregisters "TIMER=insane" and then "LECMODULE=insane_timer" through the LecShare service
   table. */
void __cdecl timer_unregister(void)
{
    timer_lecshare->Unregister("TIMER=insane");
    timer_lecshare->Unregister("LECMODULE=insane_timer");
}

/* LECMODULE slot 2: subscribes "MEMORY.workspace" with the module's config string; without it, prints a message and
   returns -1, and otherwise opens the timer and returns what timer_open returns. */
int __cdecl timer_startup(void)
{
    timer_memory = timer_lecshare->Subscribe("MEMORY.workspace", timer_module_config);
    if (timer_memory == NULL) {
        timer_lecshare->Printf("Timer Module: Cannot allocate memory services.");
        return -1;
    }
    /* note: timer_open ignores both arguments */
    return timer_open(TIMER_TICKS_PER_SECOND / timer_rate, 0x10000);
}

/* LECMODULE slot 3: unsubscribes the memory service and takes back one open of the timer (timer_close). */
void __cdecl timer_shutdown(void)
{
    timer_lecshare->Unsubscribe(timer_memory);
    timer_close();
}

/* Starts the timer thread on the first open and counts the opens; always returns 0. Both arguments are ignored: the
   time step it sets is the module's own constant. */
int __cdecl timer_open(int step, int unused)
{
    int timer;
    DWORD thread_id;

    step = TIMER_TICKS_PER_SECOND / 60; /* note: overwrites the caller's step, so timer_startup's division has no effect */
    if (timer_open_count++ != 0) {
        return 0;
    }
    for (timer = 1; timer < 20; timer++) {
        timer_entries[timer].callback = NULL;
    }
    timer_time_step = step;
    timer_mutex = CreateMutexA(NULL, 0, NULL);
    timer_thread = CreateThread(NULL, 0, timer_thread_proc, NULL, 0, &thread_id);
    SetThreadPriority(timer_thread, THREAD_PRIORITY_HIGHEST);
    INT_00639b24 = -1;
    return 0;
}

/* The timer thread: every 16 ms it takes the timer mutex, runs timer_tick and sleeps on its own event, until the open
   count reaches zero. */
DWORD __stdcall timer_thread_proc(LPVOID lpThreadParameter)
{
    int elapsed;
    int timeout;

    timer_event = CreateEventA(NULL, 1, 0, NULL); /* manual reset, not signalled */
    timer_last_ms = timeGetTime();
    while (timer_open_count != 0) {
        elapsed = timeGetTime() - timer_last_ms;
        if (elapsed > 16) {
            timer_last_ms += 16;
            WaitForSingleObject(timer_mutex, INFINITE);
            timer_tick();
            ReleaseMutex(timer_mutex);
            timeout = 10;
        } else {
            timeout = 16 - elapsed;
        }
        if (timeout == 0) {
            timeout = 1;
        }
        if (timeout > 10) {
            timeout = 10;
        }
        WaitForSingleObject(timer_event, timeout); /* note: nothing in the module signals the event: a 1-10 ms sleep */
    }
    return 0;
}

/* Takes back one open and, on the last one, closes the handles of the mutex, the thread and the event. It does not
   wait for the thread, which ends by itself when it next finds the open count at zero. */
void __cdecl timer_close(void)
{
    timer_open_count--;
    if (timer_open_count != 0) {
        return;
    }
    CloseHandle(timer_mutex);
    CloseHandle(timer_thread);
    CloseHandle(timer_event);
}

/* TIMER slot 2: suspends the timer thread (nested). */
void __cdecl timer_suspend(void)
{
    if (timer_suspend_count == 0) {
        /* not in the original: a tick that has begun ends first. It may hold the screen, which nobody else could get again
           while its thread stands still */
        WaitForSingleObject(timer_mutex, INFINITE);
        SuspendThread(timer_thread);
        ReleaseMutex(timer_mutex);
    }
    timer_suspend_count++;
}

/* TIMER slot 3: resumes the timer thread when the last suspend is undone. */
void __cdecl timer_resume(void)
{
    if (timer_suspend_count != 0) {
        timer_suspend_count--;
        if (timer_suspend_count == 0) {
            ResumeThread(timer_thread);
        }
    }
}

/* TIMER slot 0: installs a timer callback in the first free of the 19 records; returns its index, or 0. */
int __cdecl timer_add(insane_timer_callback callback, int period, uint flags, void *user)
{
    int timer;

    for (timer = 1; timer < 20; timer++) {
        if (timer_entries[timer].callback == NULL) {
            timer_entries[timer].busy = 0;
            timer_entries[timer].count = 0;
            timer_entries[timer].user = user;
            timer_entries[timer].flags = flags;
            timer_entries[timer].period = period;
            timer_entries[timer].callback = callback;
            timer_entries[timer].deferred_busy = 0;
            timer_entries[timer].ticked = 0;
            return timer;
        }
    }
    return 0;
}

/* TIMER slot 1: removes a timer. */
void __cdecl timer_remove(int timer)
{
    if (timer > 0 && timer < 20) {
        timer_entries[timer].callback = NULL;
    }
}

/* TIMER slot 4: changes a timer's period and restarts its count. */
void __cdecl timer_set_period(int timer, int period)
{
    if (timer > 0 && timer < 20) {
        timer_entries[timer].period = period;
        timer_entries[timer].count = 0;
    }
}

/* TIMER slot 5: busy-waits until the clock has advanced by time. */
void __cdecl timer_wait(int time)
{
    int start;

    start = timer_clock;
    /* note: the first test ends the wait when the clock wraps past INT_MAX between two reads (it steps 19886 a tick);
       the second test alone would hold until the clock came round again, about 58 minutes later. timer_clock is a
       plain int the timer thread writes: an optimizing build may read it once here and never leave the loop */
    while (timer_clock >= start && timer_clock < start + time) {
        timer_get_time(); /* note: its result is dropped; the timer thread advances timer_clock */
    }
}

/* TIMER slot 6: returns the timer clock, which timer_tick advances by the time step every tick. */
int __cdecl timer_get_time(void)
{
    return timer_clock;
}

/* TIMER slot 7: returns the clock step per tick. */
int __cdecl timer_get_time_step(void)
{
    return timer_time_step;
}

/* TIMER slot 8: corrects the counts of the timers flagged 8 to a real elapsed time, replacing what the tick
   accumulated for them since the last call. An elapsed of 0 or less leaves the counts as they are. */
void __cdecl timer_adjust(int elapsed)
{
    int timer;

    for (timer = 1; timer < 20; timer++) {
        if (timer_entries[timer].callback != NULL && (timer_entries[timer].flags & 8) != 0) {
            if (elapsed > 0) {
                timer_entries[timer].count += elapsed - timer_entries[timer].ticked;
            }
            timer_entries[timer].ticked = 0;
        }
    }
}

/* One tick of the timer clock: advances it by the time step and, unless the module is suspended, runs the timers that
   have come due: (flags & 5) == 1 first, then (flags & 5) == 0 guarded by busy, then the deferred pass for
   (flags & 5) == 4. */
void __cdecl timer_tick(void)
{
    int timer;
    int current;

    timer_clock += timer_time_step; /* note: passes INT_MAX after about 30 minutes and wraps (two's complement) */
    if (timer_suspend_count == 0) {
        timer_ticking = 1;
        INT_006cf9b4 = INT_006cf9ac;
        INT_006cf9ac = 0;
        for (timer = 1; timer < 20; timer++) {
            if (timer_entries[timer].callback != NULL) {
                timer_entries[timer].count += timer_time_step;
                timer_entries[timer].ticked += timer_time_step;
                if ((timer_entries[timer].flags & 5) == 1 && timer_entries[timer].period != 0) {
                    while (timer_entries[timer].count >= timer_entries[timer].period) {
                        timer_entries[timer].count -= timer_entries[timer].period;
                        if ((timer_entries[timer].flags & TIMER_ONE_SHOT) != 0) {
                            timer_entries[timer].period = 0;
                            timer_entries[timer].callback(timer, timer_entries[timer].user);
                            break;
                        }
                        timer_entries[timer].callback(timer, timer_entries[timer].user);
                    }
                }
            }
        }
        for (timer = 1; timer < 20; timer++) {
            if (timer_entries[timer].callback != NULL && (timer_entries[timer].flags & 5) == 0
                && timer_entries[timer].period != 0 && timer_entries[timer].busy == 0) {
                timer_entries[timer].busy = 1;
                current = timer; /* note: this pass runs its calls through a copy of the loop counter */
                while (timer_entries[current].count >= timer_entries[current].period) {
                    timer_entries[current].count -= timer_entries[current].period;
                    if ((timer_entries[current].flags & TIMER_ONE_SHOT) != 0) {
                        timer_entries[current].period = 0;
                        timer_entries[current].callback(current, timer_entries[current].user);
                        break;
                    }
                    timer_entries[current].callback(current, timer_entries[current].user);
                }
                timer_entries[timer].busy = 0;
            }
        }
        INT_006cf9ac = INT_006cf9b4;
        timer_ticking = 0;
        if (timer_deferred_busy == 0 && timer_deferred_disabled == 0) {
            timer_deferred_busy = 1;
            timer_run_deferred();
            timer_deferred_busy = 0;
        }
    }
}

/* Runs the deferred pass (timer_call_deferred) between a setjmp on timer_jmpbuf and its own longjmp back to it, then
   clears INT_006cf9ac; only when timer_deferred_countdown is 0 or its decrement brings it to 0. */
void __cdecl timer_run_deferred(void)
{
    if (timer_deferred_countdown != 0) {
        timer_deferred_countdown--;
        if (timer_deferred_countdown != 0) {
            return;
        }
    }
    if (_setjmp3(&timer_jmpbuf, 0) == 0) {
        if (INT_006cf9c8 != 0) {
            INT_006cf9c8 = 0;
            timer_calling_deferred = 1;
            longjmp(&timer_jmpbuf_2, 1); /* note: nothing in the program saves a context in timer_jmpbuf_2 */
        }
        INT_006cf9c8 = 0;
        timer_calling_deferred = 1;
        timer_call_deferred();
        timer_calling_deferred = 0;
        INT_006cf710 = INT_006cf714;
        longjmp(&timer_jmpbuf, 2);
    }
    INT_006cf9ac = 0;
}

/* Calls the due callbacks of the timers whose flags select the deferred pass ((flags & 5) == 4). */
void __cdecl timer_call_deferred(void)
{
    int timer;

    for (timer = 1; timer < 20; timer++) {
        timer_entries[timer].deferred_busy = 1;
        if (timer_entries[timer].callback != NULL && (timer_entries[timer].flags & 5) == 4
            && timer_entries[timer].period != 0) {
            while (timer_entries[timer].count >= timer_entries[timer].period) {
                timer_entries[timer].count -= timer_entries[timer].period;
                if ((timer_entries[timer].flags & TIMER_ONE_SHOT) != 0) {
                    timer_entries[timer].period = 0;
                    timer_entries[timer].callback(timer, timer_entries[timer].user);
                    break;
                }
                timer_entries[timer].callback(timer, timer_entries[timer].user);
            }
        }
        timer_entries[timer].deferred_busy = 0;
    }
}
