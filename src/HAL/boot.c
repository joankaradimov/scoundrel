#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* boot.c: the program's start and end, and its log. WinMain creates the main window, reads the configuration
   from the command line, brings up GSYS, sound, DirectDraw and the HAL, and then only handles the window's
   messages: the game runs in a second thread, the HAL thread, until hal_quit_event is set. When the user
   switches to another program, the window procedure pauses the sound and gives up the display. Before the
   front end, a cut scene or a level, boot_ResetHALAndSound restarts the display and the sound. The log goes
   to a window and a file where the environment variables <program>_ENABLE_LOG and <program>_ENABLE_LOGFILE
   ask for them. boot_app_config is the configuration all of this follows. */

/* the platform's constants */
#ifndef TIMERR_NOERROR
#define TIMERR_NOERROR 0
#endif
#ifndef WM_CREATE
#define WM_CREATE 0x0001
#endif
#ifndef WM_DESTROY
#define WM_DESTROY 0x0002
#endif
#ifndef WM_ACTIVATEAPP
#define WM_ACTIVATEAPP 0x001c
#endif
#ifndef WM_SETCURSOR
#define WM_SETCURSOR 0x0020
#endif
#ifndef WM_KEYDOWN
#define WM_KEYDOWN 0x0100
#endif
#ifndef WM_KEYUP
#define WM_KEYUP 0x0101
#endif
#ifndef WM_SYSKEYDOWN
#define WM_SYSKEYDOWN 0x0104
#endif
#ifndef WM_SYSKEYUP
#define WM_SYSKEYUP 0x0105
#endif
#ifndef WM_SYSCOMMAND
#define WM_SYSCOMMAND 0x0112
#endif
#ifndef SC_MINIMIZE
#define SC_MINIMIZE 0xf020
#endif
#ifndef SC_NEXTWINDOW
#define SC_NEXTWINDOW 0xf040
#endif
#ifndef SC_PREVWINDOW
#define SC_PREVWINDOW 0xf050
#endif
#ifndef SC_TASKLIST
#define SC_TASKLIST 0xf130
#endif
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif
/* boot_device_list.driver and boot_display_config.driver */
#ifndef DEVICE_DRIVER_AUTO
#define DEVICE_DRIVER_AUTO 0
#endif
#ifndef DEVICE_DRIVER_GLIDE
#define DEVICE_DRIVER_GLIDE 1
#endif
#ifndef DEVICE_DRIVER_D3D
#define DEVICE_DRIVER_D3D 2
#endif
/* boot_hal_config.device: no device of boot_devices is selected */
#ifndef NO_DEVICE
#define NO_DEVICE 0xff
#endif
#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
/* the memory GSYS may hand out, in bytes */
#ifndef GSYS_MEMORY_SIZE
#define GSYS_MEMORY_SIZE 0x4000000
#endif
#ifndef IDI_APPLICATION
#define IDI_APPLICATION ((LPCSTR)32512)
#endif
#ifndef IDC_ARROW
#define IDC_ARROW ((LPCSTR)32512)
#endif
#ifndef WS_EX_APPWINDOW
#define WS_EX_APPWINDOW 0x00040000
#endif
#ifndef SW_SHOWNORMAL
#define SW_SHOWNORMAL 1
#endif
#ifndef TIME_PERIODIC
#define TIME_PERIODIC 0x1
#endif
#ifndef WAIT_OBJECT_0
#define WAIT_OBJECT_0 0
#endif

/* Shows a 'Fatal Error' message box. */
void __fastcall boot_FatalError(char *message)
{
    MessageBoxA(boot_hWnd, message, "Fatal Error", 0x1010);     /* MB_ICONHAND | MB_SYSTEMMODAL */
}

/* Empty. This build keeps one copy of five empty functions, which version 1.0 has apart: the Direct3D driver's
   parts of hal_BeginFrame and hal_WaitIdle, one that gsys_res calls after it frees blocks of the resource cache,
   and two of this file, one for the window just made and one for the window destroyed. */
void __cdecl FUN_00587660(void)
{
}

/* Window procedure of the 'HALClass' main window: suspends and resumes graphics and sound with the application, queues
   the keys, hides the cursor and swallows the minimise and task-switch commands. */
LRESULT __stdcall boot_MainWindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_CREATE:
        return 0;

    case WM_DESTROY:
        if (boot_running) {
            FUN_00587660();
            hal_WaitRenderSemaphore();
            boot_quitting = true;
            boot_app_active = false;
            hal_ReleaseRenderSemaphore();
            PostQuitMessage(0);
        }
        return 0;

    case WM_ACTIVATEAPP:
        if (boot_running && !boot_quitting) {
            if (wParam != 0) {
                hal_WaitRenderSemaphore();
                boot_app_active = true;
                boot_ShowMainWindow();
                hal_ActivateDisplay();
                if (hal_driver == HAL_DRIVER_GLIDE)
                    hal_glide_ResetTextures();
                hal_ReleaseRenderSemaphore();
                sndSetPaused(0);
            } else {
                sndSetPaused(1);
                hal_WaitRenderSemaphore();
                boot_app_active = false;
                if (hal_driver == HAL_DRIVER_GLIDE)
                    ShowWindow(boot_hWnd, 6);   /* SW_MINIMIZE */
                hal_DeactivateDisplay();
                hal_ReleaseRenderSemaphore();
            }
            return 1;
        }
        break;

    case WM_SETCURSOR:
        if (boot_running)
            SetCursor(NULL);
        return 1;

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (boot_running) {
            gsys_QueueKeyEvent(wParam, (lParam >> 16) & 0x1ff, true);
            return 0;
        }
        break;

    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (boot_running) {
            gsys_QueueKeyEvent(wParam, (lParam >> 16) & 0x1ff, false);
            return 0;
        }
        break;

    case WM_SYSCOMMAND:
        switch (wParam) {
        case SC_MINIMIZE:
        case SC_NEXTWINDOW:
        case SC_PREVWINDOW:
        case SC_TASKLIST:
            return 0;
        }
        break;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

/* Registers 'HALClass' and creates the full-screen popup main window. */
bool __fastcall boot_CreateMainWindow(char *title)
{
    boot_wndclass.style = 0;
    boot_wndclass.lpfnWndProc = boot_MainWindowProc;
    boot_wndclass.cbClsExtra = 0;
    boot_wndclass.cbWndExtra = 0;
    boot_wndclass.hInstance = boot_hInstance;
    boot_wndclass.hIcon = LoadIconA(NULL, IDI_APPLICATION);
    boot_wndclass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    boot_wndclass.hbrBackground = GetStockObject(4);            /* BLACK_BRUSH */
    boot_wndclass.lpszMenuName = NULL;
    boot_wndclass.lpszClassName = "HALClass";
    if (RegisterClassA(&boot_wndclass) == 0)
        return false;

    /* WS_EX_APPWINDOW, WS_POPUP, SM_CXSCREEN and SM_CYSCREEN */
    boot_hWnd = CreateWindowExA(WS_EX_APPWINDOW, "HALClass", title, 0x80000000, 0, 0, GetSystemMetrics(0), GetSystemMetrics(1),
                                NULL, NULL, boot_hInstance, NULL);
    if (boot_hWnd == NULL)
        return false;
    FUN_00587660();
    return true;
}

/* Shows the main window and has it painted. */
void __cdecl boot_ShowMainWindow(void)
{
    ShowWindow(boot_hWnd, SW_SHOWNORMAL);
    UpdateWindow(boot_hWnd);
}

/* Sets the log file's name and starts the file with 'Log starts here'. */
void __fastcall log_OpenFile(char *path)
{
    FILE *file;

    strcpy(boot_log_path, path);
    file = fopen(boot_log_path, "w");
    if (file != NULL) {
        fprintf(file, "Log starts here:\n-----------------\n");
        fclose(file);
    }
}

/* Appends text to the log file when logging to a file is on. */
void __fastcall log_WriteFile(char *text)
{
    FILE *file;

    if (boot_log_file) {
        file = fopen(boot_log_path, "a");
        if (file != NULL) {
            fprintf(file, "%s", text);
            fclose(file);
        }
    }
}

/* Logs a line to the log window (when on) and the log file. */
void __fastcall log_Print(char *text)
{
    if (boot_log_window) {
        shell_Print(boot_log_window_id, text);
        shell_Print(boot_log_window_id, "\n");
    }
    log_WriteFile(text);
    log_WriteFile("\n");
}

/* Logs a formatted text to the log window (when on) and the log file; it adds no line end. */
void __cdecl log_printf(char *format, ...)
{
    va_list args;

    va_start(args, format);
    /* note: vsprintf has no limit: a text of 256 characters or more runs on past boot_log_buffer */
    vsprintf(boot_log_buffer, format, args);
    va_end(args);
    if (boot_log_window)
        shell_Print(boot_log_window_id, boot_log_buffer);
    log_WriteFile(boot_log_buffer);
}

/* Resets the FPU and loads a control word with single (24-bit) precision and the zero-divide and overflow exceptions
   unmasked. */
void __cdecl boot_InitFpu(void)
{
    __asm {
        finit
        wait
        fstcw word ptr [boot_fpu_cw]
        wait
    }
    boot_fpu_cw &= 0xfffffcf3;
    __asm {
        fldcw word ptr [boot_fpu_cw]
        wait
    }
}

/* Multimedia timer callback of boot_MeasureCpuClock: adds the cycles since the time stamp, each 1/50, to the clock's
   sum and signals the event. */
void __stdcall boot_CpuClockTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
    boot_cpu_clock_mhz += (float)hal_ElapsedCycles(&boot_clock_stamp) * 0.02f;
    SetEvent(ev_handle);
}

/* Times 20 multimedia-timer periods of 50 ms against the cycle counter and returns the clock in MHz, a multiple of 5. */
int __cdecl boot_MeasureCpuClock(void)
{
    MMRESULT time_id;
    int round;

    if (timeBeginPeriod(1) != TIMERR_NOERROR)
        _assert("timeBeginPeriod(1)==TIMERR_NOERROR", "boot.c", 328);
    ev_handle = CreateEventA(NULL, 0, 0, NULL);
    if (ev_handle == NULL)
        _assert("ev_handle!=NULL", "boot.c", 331);

    for (round = 20; round != 0; round--) {
        hal_ReadTimeStamp(&boot_clock_stamp);
        time_id = timeSetEvent(50, 0, boot_CpuClockTimerProc, 0, 0);
        if (time_id == 0)
            _assert("time_id!=NULL", "boot.c", 338);
        WaitForSingleObject(ev_handle, INFINITE);
        timeKillEvent(time_id);
        ResetEvent(ev_handle);
    }

    CloseHandle(ev_handle);
    timeEndPeriod(1);
    boot_cpu_clock_mhz *= 5e-05f;
    return (int)(boot_cpu_clock_mhz * 0.2f) * 5;
}

/* Reads the Windows version and the processor information into globals and measures the clock, but for a 386 or a 486,
   whose clock is given as 0. Returns false on Win32s, before it has set anything; true on any other system. */
bool __cdecl boot_GetSystemInfo(void)
{
    _OSVERSIONINFOA osvi;
    _SYSTEM_INFO si;

    memset(&osvi, 0, sizeof(osvi));
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    GetVersionExA(&osvi);
    switch (osvi.dwPlatformId) {
    case 0:     /* VER_PLATFORM_WIN32s */
        return false;
    case 1:     /* VER_PLATFORM_WIN32_WINDOWS: 0 for Windows 95, 1 for 98 */
        boot_win_minor = osvi.dwMinorVersion;
        boot_win_version = osvi.dwMinorVersion == 10;
        boot_win_major = osvi.dwMajorVersion;
        boot_win_build = osvi.dwBuildNumber & 0xffff;
        break;
    case 2:     /* VER_PLATFORM_WIN32_NT */
        boot_win_version = 2;
        boot_win_minor = osvi.dwMinorVersion;
        boot_win_major = osvi.dwMajorVersion;
        boot_win_build = osvi.dwBuildNumber & 0xffff;
        break;
    }

    GetSystemInfo(&si);
    boot_alloc_granularity = si.dwAllocationGranularity;
    boot_page_size = si.dwPageSize;
    boot_processor_mask = si.dwActiveProcessorMask;
    boot_num_processors = si.dwNumberOfProcessors;
    switch (si.dwProcessorType) {
    case 386:
        boot_cpu_type = 0;
        boot_cpu_mhz = 0;
        break;
    case 486:
        boot_cpu_type = 1;
        boot_cpu_mhz = 0;
        break;
    case 586:
        boot_cpu_type = 2;
        boot_cpu_mhz = (ushort)boot_MeasureCpuClock();
        break;
    default:
        boot_cpu_type = 0xff;
        boot_cpu_mhz = (ushort)boot_MeasureCpuClock();
        break;
    }
    return true;
}

/* Fills boot_devices with the Glide boards and then the Direct3D-capable DirectDraw devices. */
void __cdecl boot_EnumDisplayDevices(void)
{
    boot_devices.count = 0;
    hal_glide_EnumDevices(&boot_devices);
    hal_d3d_EnumDevices(&boot_devices);
}

/* Start routine of the HAL thread: sets up the FPU, loads the debug font, routes GSYS errors to the log and runs the
   game's main function. */
DWORD __stdcall boot_HALThreadProc(LPVOID param)
{
    gsys_thread *thread = param;

    boot_InitFpu();
    hal_LoadDebugFont(thread->id);
    gsys_EnableErrorLog(1);
    return boot_app_config->main(thread);
}

/* Marks the application active, starts the periodic HAL timer when the game has a timer function, and creates the quit
   and done events and starts the HAL thread when it has a main function. */
void __cdecl boot_StartHAL(void)
{
    boot_app_active = true;
    if (boot_app_config->timer != NULL) {
        hal_timerdone_event = CreateEventA(NULL, 1, 0, NULL);
        if (hal_timerdone_event == NULL)
            _assert("hal_timerdone_event!=NULL", "boot.c", 510);
        hal_timer_sem = CreateSemaphoreA(NULL, 1, 1, NULL);
        timeBeginPeriod(boot_app_config->timer_period);
        hal_timer_id = timeSetEvent(boot_app_config->timer_period, 0, boot_HALTimerProc, 0, TIME_PERIODIC);
    }
    if (boot_app_config->main != NULL) {
        hal_quit_event = CreateEventA(NULL, 1, 0, NULL);
        if (hal_quit_event == NULL)
            _assert("hal_quit_event!=NULL", "boot.c", 521);
        hal_done_event = CreateEventA(NULL, 1, 0, NULL);
        if (hal_done_event == NULL)
            _assert("hal_done_event!=NULL", "boot.c", 523);
        hal_thread_id = gsys_CreateThread(8, 0x2000, 10, boot_HALThreadProc);
        gsys_StartThread(hal_thread_id);
    }
}

/* Multimedia-timer callback: calls the game's timer function under hal_timer_sem; once hal_quit_event is set it stops
   the timer and signals hal_timerdone_event. */
void __stdcall boot_HALTimerProc(UINT uTimerID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
{
    if (WaitForSingleObject(hal_quit_event, 0) == WAIT_OBJECT_0) {
        CloseHandle(hal_timer_sem);
        timeKillEvent(hal_timer_id);
        timeEndPeriod(boot_app_config->timer_period);
        SetEvent(hal_timerdone_event);
    } else {
        WaitForSingleObject(hal_timer_sem, INFINITE);
        boot_app_config->timer();
        ReleaseSemaphore(hal_timer_sem, 1, NULL);
    }
}

/* Sets hal_quit_event, waits for the HAL thread and the timer to finish, and closes the events. Does nothing when the
   game has no main function. */
void __cdecl boot_StopHAL(void)
{
    HANDLE events[2];
    ushort event_count;

    if (boot_app_config->main != NULL) {
        event_count = 1;
        events[0] = hal_done_event;
        if (boot_app_config->timer != NULL) {
            event_count = 2;
            events[1] = hal_timerdone_event;
        }
        if (!SetEvent(hal_quit_event))
            _assert("SetEvent(hal_quit_event)", "boot.c", 545);
        WaitForMultipleObjects(event_count, events, 1, INFINITE);
        CloseHandle(hal_done_event);
        CloseHandle(hal_quit_event);
        if (boot_app_config->timer != NULL)
            CloseHandle(hal_timerdone_event);
    }
}

/* Returns whether hal_quit_event is set, without waiting. */
bool __cdecl boot_IsHALQuitRequested(void)
{
    return WaitForSingleObject(hal_quit_event, 0) == WAIT_OBJECT_0;
}

/* Signals hal_done_event and suspends the calling (HAL) thread for good. */
void __cdecl boot_EndHALThread(void)
{
    if (!SetEvent(hal_done_event))
        _assert("SetEvent(hal_done_event)", "boot.c", 568);
    /* note: an INFINITE Sleep does not come back, so the function never returns */
    Sleep(INFINITE);
}

/* Ends the program from the HAL thread: sends the main window WM_DESTROY, whose handler posts WM_QUIT (the window itself
   is not destroyed), waits until the main thread sets hal_quit_event, then ends the HAL thread. */
void __cdecl boot_Quit(void)
{
    SendMessageA(boot_hWnd, WM_DESTROY, 0, 0);
    WaitForSingleObject(hal_quit_event, INFINITE);
    boot_EndHALThread();
}

/* Shuts sound down, deletes the materials but mat_default, frees all temporary memory (every gsys_malloc block without a
   persistent flag), restarts the HAL with new display settings and loads the debug font again, then restarts sound with
   the new sound settings and, when that succeeds, stores all three in boot_app_config. Returns false when a step fails;
   what was shut down before it stays down. */
bool __fastcall boot_ResetHALAndSound(boot_display_config *display, boot_hal_config *hal, boot_sound_config *sound)
{
    sndShutdown();
    hal_FreeListsAndMaterials();
    if (!gsys_FreeTemporaryMemory())
        return false;
    if (!hal_SetResolution(display->width, display->height, display->depth, hal->border_top, hal->border_bottom, 0,
                           display->field9_0x9, hal_driver, hal->flags))
        return false;
    hal_LoadDebugFont(hal_thread_id);
    if (!boot_sound_enabled)
        return true;
    /* note: without sound voices the new settings are not stored */
    if (sound->voices != 0) {
        if (sndReInit(sound->frequency, sound->voices, sound->music, sound->sfx, sound->maxdelay, sound->flags) != 0)
            return false;
        boot_app_config->display = *display;
        boot_app_config->hal = *hal;
        boot_app_config->sound = *sound;
    }
    return true;
}

/* Returns the executable's base name in upper case, from the command line. */
char * __cdecl boot_GetAppName(void)
{
    char *cmdline;
    char *base;
    char *end;

    cmdline = GetCommandLineA();
    if (cmdline == NULL)
        return "HAL";
    strcpy(boot_app_name_buffer, cmdline);
    base = strrchr(boot_app_name_buffer, '\\');
    if (base == NULL)
        base = boot_app_name_buffer;
    else
        base++;
    end = strrchr(boot_app_name_buffer, '.');
    if (end != NULL)
        *end = '\0';
    end = strchr(boot_app_name_buffer, ' ');
    if (end != NULL)
        *end = '\0';
    _strupr(base);
    return base;
}

/* Not in the original. Tells Windows that the program draws for the screen's own pixels. Without this, where the display
   settings enlarge everything, say to 125%, Windows enlarges the full-screen picture too, and its right and lower parts are
   not on the screen. The program says it for every screen on its own (-3, DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE), since
   the scale changes with the display mode: the menus' 640x480 has 100%. Windows before 10 only has the older call. */
void __cdecl boot_HandleScaling(void)
{
    HMODULE user32 = LoadLibraryA("user32.dll");
    BOOL(__stdcall *set_context)(HANDLE context);
    BOOL(__stdcall *set_aware)(void);

    set_context = (BOOL(__stdcall *)(HANDLE))GetProcAddress(user32, "SetProcessDpiAwarenessContext");
    set_aware = (BOOL(__stdcall *)(void))GetProcAddress(user32, "SetProcessDPIAware");
    if (set_context != NULL && set_context((HANDLE)-3)) {
        return;
    }
    if (set_aware != NULL) {
        set_aware();
    }
}

/* HAL/GSYS entry point: logging, system info, game configuration, then memory, thread, file, resource, input, sound,
   DirectDraw and HAL initialisation, the message loop, and shutdown in reverse order. */
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    char name_buf[640];
    char app_name[512];
    MSG msg;
    char *cpu_name;
    char *win_name;
    bool driver;

    boot_hInstance = hInstance;
    boot_cmdline = lpCmdLine;
    strcpy(app_name, boot_GetAppName());
    hal_driver = 0xff;
    boot_running = false;
    boot_log_window = false;
    sprintf(name_buf, "%s_ENABLE_LOG", app_name);
    if (getenv(name_buf) != NULL && shell_RegisterClass())
        boot_log_window = true;
    boot_HandleScaling();   /* not in the original; before the window, whose size is the screen's */
    if (!boot_CreateMainWindow(app_name))
        return 0;

    sprintf(name_buf, "%s_ENABLE_LOGFILE", app_name);
    if (getenv(name_buf) != NULL || boot_log_window) {
        boot_log_file = true;
        sprintf(name_buf, "%s.LOG", app_name);
        log_OpenFile(name_buf);
        if (boot_log_window)
            boot_log_window_id = shell_CreateWindow("Main log", 0, 0, 80, 30, 120, 200, true);
    } else {
        boot_log_file = false;
    }
    log_Print("HAL/GSYS - Windows95/98 0.342 - Fri Nov 13 12:19:41 1998\n");

    boot_GetSystemInfo();
    if (boot_cpu_type == 0)
        cpu_name = "386";
    else if (boot_cpu_type == 1)
        cpu_name = "486";
    else if (boot_cpu_type == 2)
        cpu_name = "Pentium";
    else
        cpu_name = "unknown";
    if (boot_win_version == 0)
        win_name = "95";
    else if (boot_win_version == 1)
        win_name = "98";
    else
        win_name = "NT";
    log_printf("System information:\nWindows %s Version %d.%d Build %d\n%d processor(s) (%s,%dMhz)\n\n", win_name,
               boot_win_major, boot_win_minor, boot_win_build, boot_num_processors, cpu_name, boot_cpu_mhz);

    boot_app_config = ParseCommandLine(boot_cmdline);
    if (boot_app_config->select_device != NULL) {
        boot_EnumDisplayDevices();
        boot_app_config->select_device(&boot_devices);
    }

    if (gsys_SetupMemoryManager(GSYS_MEMORY_SIZE)) {
        log_Print("Memory manager initialized.");
        if (gsys_SetupThreadManager()) {
            log_Print("Thread manager initialized.");
            if (gsys_SetupFileSystem(boot_app_config->data_dir)) {
                log_Print("Filesystem initialized.");
                if (gsys_SetupPCResourceManager(boot_app_config->cache_size, 0, boot_app_config->resource_hdr,
                                                boot_app_config->resource_dat)) {
                    log_Print("Resource manager initialized.");
                    if (gsys_InitInputManager()) {
                        log_Print("GSYS input system initialized.");
                        if (boot_app_config->sound.voices != 0) {
                            boot_sound_enabled = true;
                            if (sndInit(boot_app_config->sound.frequency, boot_app_config->sound.voices,
                                        boot_app_config->sound.music, boot_app_config->sound.sfx, 1,
                                        boot_app_config->sound.maxdelay, boot_app_config->sound.flags,
                                        boot_hWnd) != 0) {
                                boot_FatalError("Could not initialize SAL/MOSysFX.");
                                gsys_ExitInputManager();
                                gsys_ExitResourceManager();
                                gsys_ExitFileSystem();
                                gsys_ExitThreadManager();
                                gsys_ExitMemoryManager();
                                goto done;
                            }
                            log_Print("SAL/MOSysFX initialized.");
                        } else {
                            boot_sound_enabled = false;
                        }
                        boot_ShowMainWindow();
                        driver = boot_UseDirectDraw();
                        if (hal_InitDirectDraw(driver, (boot_app_config->hal.flags2 >> 31) & 1,
                                               boot_app_config->hal.device == NO_DEVICE
                                                   ? 0 : boot_devices.driver_index[boot_app_config->hal.device])) {
                            log_Print("DirectDraw initialized.");
                            if (hal_Init(boot_app_config->display.width, boot_app_config->display.height,
                                         boot_app_config->display.depth, boot_app_config->hal.border_top,
                                         boot_app_config->hal.border_bottom, 0, boot_app_config->display.field9_0x9,
                                         driver, boot_app_config->hal.flags,
                                         boot_app_config->hal.device == NO_DEVICE
                                             ? 0 : boot_devices.driver_index[boot_app_config->hal.device])) {
                                log_Print("HAL initialized.");
                                boot_StartHAL();
                                boot_running = true;
                                while (GetMessageA(&msg, NULL, 0, 0)) {
                                    TranslateMessage(&msg);
                                    DispatchMessageA(&msg);
                                }
                                boot_StopHAL();
                                hal_Exit();
                                hal_ExitDirectDraw();
                                sndQuit();
                                gsys_ExitInputManager();
                                gsys_ExitResourceManager();
                                gsys_ExitFileSystem();
                                gsys_ExitThreadManager();
                                gsys_ExitMemoryManager();
                            } else {
                                hal_ExitDirectDraw();
                                boot_FatalError("Could not initialize HAL.");
                                sndQuit();
                                gsys_ExitInputManager();
                                gsys_ExitResourceManager();
                                gsys_ExitFileSystem();
                                gsys_ExitThreadManager();
                                gsys_ExitMemoryManager();
                            }
                        } else {
                            /* note: sound stays initialized here: this arm does not call sndQuit */
                            boot_FatalError("Could not initialize DirectDraw.");
                            gsys_ExitInputManager();
                            gsys_ExitResourceManager();
                            gsys_ExitFileSystem();
                            gsys_ExitThreadManager();
                            gsys_ExitMemoryManager();
                        }
                    } else {
                        boot_FatalError("Could not initialize GSYS input manager.");
                        gsys_ExitResourceManager();
                        gsys_ExitFileSystem();
                        gsys_ExitThreadManager();
                        gsys_ExitMemoryManager();
                    }
                } else {
                    boot_FatalError("Could not initialize GSYS resource manager.");
                    gsys_ExitFileSystem();
                    gsys_ExitThreadManager();
                    gsys_ExitMemoryManager();
                }
            } else {
                boot_FatalError("Could not initialize GSYS file system.");
                gsys_ExitThreadManager();
                gsys_ExitMemoryManager();
            }
        } else {
            boot_FatalError("Could not initialize GSYS thread manager.");
            gsys_ExitMemoryManager();
        }
    } else {
        boot_FatalError("Could not initialize GSYS memory manager.");
    }

done:
    if (boot_log_window)
        shell_DestroyWindows();
    /* note: after a failed initialisation no message was ever read, and msg is not initialised */
    return msg.wParam;
}

/* Returns whether the HAL runs on DirectDraw/Direct3D (true) or Glide (false): the selected device's driver, else the
   configured one, where 0 ('auto') means Direct3D only when glide2x.dll is not found. */
bool __cdecl boot_UseDirectDraw(void)
{
    uchar driver;

    if (boot_app_config->hal.device == NO_DEVICE)
        driver = boot_app_config->display.driver;
    else
        driver = boot_devices.driver[boot_app_config->hal.device];
    switch (driver) {
    case DEVICE_DRIVER_AUTO:
        return !hal_glide_FindDll();
    case DEVICE_DRIVER_GLIDE:
        return false;
    case DEVICE_DRIVER_D3D:
        return true;
    }
    /* note: the original most likely has no return here, and AL still holds the driver */
    return driver;
}
