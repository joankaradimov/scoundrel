#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* hal_hook.c: the HAL's frame hooks: up to eight functions that a multimedia timer calls every 10 ms, one
   after the other, under a semaphore. hal_Init starts the timer and hal_Exit stops it. The one hook the
   program installs is the speech player's: stream_init adds the function that keeps the packed speech
   streams decoded, and stream_exit takes it out again. */

/* the source file each _assert call of this module names */
#ifndef HAL_HOOK_C_FILE
#define HAL_HOOK_C_FILE "hal_hook.c"
#endif

/* The platform's values the code passes and compares, as the platform documents them. */
#ifndef TRUE
#define TRUE 1              /* CreateEventA's bManualReset */
#endif
#ifndef FALSE
#define FALSE 0             /* CreateEventA's bInitialState */
#endif
#ifndef INFINITE
#define INFINITE 0xFFFFFFFF /* WaitForSingleObject's timeout */
#endif
#ifndef WAIT_OBJECT_0
#define WAIT_OBJECT_0 0     /* WaitForSingleObject's result for a signalled object */
#endif
#ifndef TIME_PERIODIC
#define TIME_PERIODIC 0x1   /* timeSetEvent's fuEvent (TIME_CALLBACK_FUNCTION is 0) */
#endif

/* Installs a frame hook in the first free one of the eight slots of hal_hooks; returns false when all eight are in use. */
bool __fastcall hal_AddHook(hal_hook hook)
{
    int index;

    /* note: no lock: hal_HookTimerProc holds hal_hooklock_semaphore while it calls the hooks, the slot functions
       take nothing */
    for (index = 0; index < 8; index++) {
        if (hal_hooks[index] == NULL) {
            hal_hooks[index] = hook;
            return true;
        }
    }
    return false;
}

/* Clears the frame-hook slot holding hook, and does nothing when none of the eight holds it. */
void __fastcall hal_RemoveHook(hal_hook hook)
{
    int index;

    /* note: no lock, as in hal_AddHook */
    for (index = 0; index < 8; index++) {
        if (hal_hooks[index] == hook) {
            hal_hooks[index] = NULL;
            return;
        }
    }
}

/* Empties all eight frame-hook slots. */
void __cdecl hal_ClearHooks(void)
{
    int index;

    /* the original has one REP STOSD here, which a compiler makes of this loop and of a memset alike */
    for (index = 0; index < 8; index++)
        hal_hooks[index] = NULL;
}

/* Creates the hooks' quit and done events and their lock, and starts the 10 ms periodic timer that calls them. */
void __cdecl hal_InitHook(void)
{
    hal_hookquit_event = CreateEventA(NULL, TRUE, FALSE, NULL);
    if (hal_hookquit_event == NULL)
        _assert("hal_hookquit_event!=NULL", HAL_HOOK_C_FILE, 108);
    hal_hookdone_event = CreateEventA(NULL, TRUE, FALSE, NULL);
    if (hal_hookdone_event == NULL)
        _assert("hal_hookdone_event!=NULL", HAL_HOOK_C_FILE, 111);
    hal_hooklock_semaphore = CreateSemaphoreA(NULL, 1, 1, NULL);
    timeBeginPeriod(10);
    hal_hooktimer_id = timeSetEvent(10, 0, hal_HookTimerProc, 0, TIME_PERIODIC);
}

/* The 10 ms timer callback: calls the installed hooks under the lock; on quit, stops the timer and signals done. */
void __stdcall hal_HookTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
    int index;
    hal_hook hook;

    if (WaitForSingleObject(hal_hookquit_event, 0) == WAIT_OBJECT_0) {
        CloseHandle(hal_hooklock_semaphore);
        timeKillEvent(hal_hooktimer_id);
        timeEndPeriod(10);
        SetEvent(hal_hookdone_event);
        return;
    }
    WaitForSingleObject(hal_hooklock_semaphore, INFINITE);
    for (index = 0; index < 8; index++) {
        hook = hal_hooks[index];    /* read once, then tested and called */
        if (hook != NULL)
            hook();
    }
    ReleaseSemaphore(hal_hooklock_semaphore, 1, NULL);
}

/* Signals the timer callback to quit, and waits until it has stopped the timer. */
void __cdecl hal_ExitHook(void)
{
    /* note: the assert's text is the call itself (assert(SetEvent(hal_hookquit_event)) in the original): a build
       without asserts would never signal the quit event, and the wait below would never end */
    if (!SetEvent(hal_hookquit_event))
        _assert("SetEvent(hal_hookquit_event)", HAL_HOOK_C_FILE, 122);
    WaitForSingleObject(hal_hookdone_event, INFINITE);
    /* note: neither event is ever closed: hal_InitHook, hal_HookTimerProc and this function are their only users */
}
