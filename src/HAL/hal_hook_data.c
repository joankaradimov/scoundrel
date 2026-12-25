/* hal_hook.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

HANDLE hal_hooklock_semaphore;
HANDLE hal_hookquit_event;
MMRESULT hal_hooktimer_id;
HANDLE hal_hookdone_event;
hal_hook hal_hooks[8];
