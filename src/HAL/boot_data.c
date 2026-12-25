/* boot.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

HANDLE hal_done_event;
uint hal_timer_id;
HANDLE hal_quit_event;
char boot_log_buffer[256];
uint boot_fpu_cw;
bool boot_sound_enabled;
HANDLE hal_timer_sem;
float boot_cpu_clock_mhz;
int hal_thread_id;
bool boot_running;
char boot_app_name_buffer[256];
HANDLE ev_handle;
boot_device_list boot_devices;
HANDLE hal_timerdone_event;
char boot_log_path[256];
ulonglong boot_clock_stamp;
bool boot_quitting;
LPSTR boot_cmdline;
HWND boot_hWnd;
ushort boot_log_window_id;
DWORD boot_win_minor;
DWORD boot_win_major;
DWORD boot_win_build;
DWORD boot_page_size;
DWORD boot_alloc_granularity;
DWORD boot_num_processors;
DWORD boot_processor_mask;
uchar boot_win_version;
uchar boot_cpu_type;
ushort boot_cpu_mhz;
bool boot_app_active;
bool boot_log_window;
bool boot_log_file;
WNDCLASSA boot_wndclass;
