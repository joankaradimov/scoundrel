/* timer.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

LecShare_ModuleInterface timer_lecmodule_interface = {
    .Register = timer_register,
    .Unregister = timer_unregister,
    .Startup = timer_startup,
    .Shutdown = timer_shutdown
};
timer_services timer_interface = {
    .add = timer_add,
    .remove = timer_remove,
    .suspend = timer_suspend,
    .resume = timer_resume,
    .set_period = timer_set_period,
    .wait = timer_wait,
    .get_time = timer_get_time,
    .get_time_step = timer_get_time_step,
    .adjust = timer_adjust
};
int INT_00639b24 = -1;
memory_services *timer_memory;
int timer_rate;
HANDLE timer_event;
_JMP_BUF timer_jmpbuf;
_JMP_BUF timer_jmpbuf_2;
int timer_clock;
LecShare_ServiceTable *timer_lecshare;
int INT_006cf710;
int INT_006cf714;
timer_entry timer_entries[20];
HANDLE timer_thread;
char *timer_module_config;
HANDLE timer_mutex;
int timer_time_step;
DWORD timer_last_ms;
int INT_006cf9ac;
int timer_ticking;
int INT_006cf9b4;
int timer_open_count;
int timer_suspend_count;
int timer_deferred_disabled;
int timer_deferred_busy;
int INT_006cf9c8;
int timer_calling_deferred;
int timer_deferred_countdown;
