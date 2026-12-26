/* The platform's functions that the program calls. A source that calls one includes this header first. */
#ifndef RS3D_PLATFORM_H
#define RS3D_PLATFORM_H
#include "rs3d_types.h"

LSTATUS __stdcall RegCloseKey(HKEY hKey);   /* ADVAPI32.DLL::RegCloseKey */
LSTATUS __stdcall RegCreateKeyExA(HKEY hKey, LPCSTR lpSubKey, DWORD Reserved, LPSTR lpClass, DWORD dwOptions, REGSAM samDesired, LPSECURITY_ATTRIBUTES lpSecurityAttributes, PHKEY phkResult, LPDWORD lpdwDisposition);   /* ADVAPI32.DLL::RegCreateKeyExA */
LSTATUS __stdcall RegOpenKeyExA(HKEY hKey, LPCSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult);   /* ADVAPI32.DLL::RegOpenKeyExA */
LSTATUS __stdcall RegQueryValueExA(HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData);   /* ADVAPI32.DLL::RegQueryValueExA */
LSTATUS __stdcall RegSetValueExA(HKEY hKey, LPCSTR lpValueName, DWORD Reserved, DWORD dwType, BYTE *lpData, DWORD cbData);   /* ADVAPI32.DLL::RegSetValueExA */
HRESULT __stdcall DirectDrawCreate(GUID *lpGUID, LPDIRECTDRAW *lplpDD, IUnknown *pUnkOuter);   /* DDRAW.DLL::DirectDrawCreate */
HRESULT __stdcall DirectDrawEnumerateExA(LPDDENUMCALLBACKEXA lpCallback, LPVOID lpContext, DWORD dwFlags);   /* DDRAW.DLL::DirectDrawEnumerateExA */
HRESULT __stdcall DirectInputCreateA(HINSTANCE hInst, DWORD dwVersion, LPDIRECTINPUTA *ppDI, LPUNKNOWN pUnkOuter);   /* DINPUT.DLL::DirectInputCreateA */
HRESULT __stdcall DirectSoundCreate(LPCGUID lpGUID, LPDIRECTSOUND *ppDS, LPUNKNOWN pUnkOuter);   /* DSOUND.DLL::DirectSoundCreate */
HRESULT __stdcall DirectSoundEnumerateA(LPDSENUMCALLBACKA lpCallback, LPVOID lpContext);   /* DSOUND.DLL::DirectSoundEnumerateA */
HGDIOBJ __stdcall GetStockObject(int i);   /* GDI32.DLL::GetStockObject */
BOOL __stdcall GetTextMetricsA(HDC hdc, LPTEXTMETRICA lptm);   /* GDI32.DLL::GetTextMetricsA */
HGDIOBJ __stdcall SelectObject(HDC hdc, HGDIOBJ h);   /* GDI32.DLL::SelectObject */
BOOL __stdcall TextOutA(HDC hdc, int x, int y, LPCSTR lpString, int c);   /* GDI32.DLL::TextOutA */
IDirectInputEffect ** __stdcall IFCreateEffects(void *project, char *effect_name, int *num_effects);   /* IFORCE2.DLL::_IFCreateEffects@12 */
void * __stdcall IFLoadProjectFile(char *file_name, LPDIRECTINPUTDEVICE2A device);   /* IFORCE2.DLL::_IFLoadProjectFile@8 */
BOOL __stdcall IFReleaseEffects(void *project, IDirectInputEffect **effects);   /* IFORCE2.DLL::_IFReleaseEffects@8 */
BOOL __stdcall IFReleaseProject(void *project);   /* IFORCE2.DLL::_IFReleaseProject@4 */
BOOL __stdcall CloseHandle(HANDLE hObject);   /* KERNEL32.DLL::CloseHandle */
HANDLE __stdcall CreateEventA(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCSTR lpName);   /* KERNEL32.DLL::CreateEventA */
HANDLE __stdcall CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);   /* KERNEL32.DLL::CreateFileA */
HANDLE __stdcall CreateMutexA(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName);   /* KERNEL32.DLL::CreateMutexA */
HANDLE __stdcall CreateSemaphoreA(LPSECURITY_ATTRIBUTES lpSemaphoreAttributes, LONG lInitialCount, LONG lMaximumCount, LPCSTR lpName);   /* KERNEL32.DLL::CreateSemaphoreA */
HANDLE __stdcall CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);   /* KERNEL32.DLL::CreateThread */
void __stdcall DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);   /* KERNEL32.DLL::DeleteCriticalSection */
void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);   /* KERNEL32.DLL::EnterCriticalSection */
BOOL __stdcall FileTimeToDosDateTime(FILETIME *lpFileTime, LPWORD lpFatDate, LPWORD lpFatTime);   /* KERNEL32.DLL::FileTimeToDosDateTime */
HANDLE __stdcall FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);   /* KERNEL32.DLL::FindFirstFileA */
BOOL __stdcall FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);   /* KERNEL32.DLL::FindNextFileA */
BOOL __stdcall FreeLibrary(HMODULE hLibModule);   /* KERNEL32.DLL::FreeLibrary */
LPSTR __stdcall GetCommandLineA(void);   /* KERNEL32.DLL::GetCommandLineA */
int __stdcall GetDateFormatA(LCID Locale, DWORD dwFlags, SYSTEMTIME *lpDate, LPCSTR lpFormat, LPSTR lpDateStr, int cchDate);   /* KERNEL32.DLL::GetDateFormatA */
UINT __stdcall GetDriveTypeA(LPCSTR lpRootPathName);   /* KERNEL32.DLL::GetDriveTypeA */
DWORD __stdcall GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);   /* KERNEL32.DLL::GetFileSize */
BOOL __stdcall GetFileTime(HANDLE hFile, LPFILETIME lpCreationTime, LPFILETIME lpLastAccessTime, LPFILETIME lpLastWriteTime);   /* KERNEL32.DLL::GetFileTime */
DWORD __stdcall GetLastError(void);   /* KERNEL32.DLL::GetLastError */
void __stdcall GetLocalTime(LPSYSTEMTIME lpSystemTime);   /* KERNEL32.DLL::GetLocalTime */
FARPROC __stdcall GetProcAddress(HMODULE hModule, LPCSTR lpProcName);   /* KERNEL32.DLL::GetProcAddress */
void __stdcall GetSystemInfo(LPSYSTEM_INFO lpSystemInfo);   /* KERNEL32.DLL::GetSystemInfo */
int __stdcall GetTimeFormatA(LCID Locale, DWORD dwFlags, SYSTEMTIME *lpTime, LPCSTR lpFormat, LPSTR lpTimeStr, int cchTime);   /* KERNEL32.DLL::GetTimeFormatA */
BOOL __stdcall GetVersionExA(LPOSVERSIONINFOA lpVersionInformation);   /* KERNEL32.DLL::GetVersionExA */
BOOL __stdcall GetVolumeInformationA(LPCSTR lpRootPathName, LPSTR lpVolumeNameBuffer, DWORD nVolumeNameSize, LPDWORD lpVolumeSerialNumber, LPDWORD lpMaximumComponentLength, LPDWORD lpFileSystemFlags, LPSTR lpFileSystemNameBuffer, DWORD nFileSystemNameSize);   /* KERNEL32.DLL::GetVolumeInformationA */
HGLOBAL __stdcall GlobalAlloc(UINT uFlags, SIZE_T dwBytes);   /* KERNEL32.DLL::GlobalAlloc */
HGLOBAL __stdcall GlobalFree(HGLOBAL hMem);   /* KERNEL32.DLL::GlobalFree */
LPVOID __stdcall GlobalLock(HGLOBAL hMem);   /* KERNEL32.DLL::GlobalLock */
void __stdcall GlobalMemoryStatus(LPMEMORYSTATUS lpBuffer);   /* KERNEL32.DLL::GlobalMemoryStatus */
BOOL __stdcall GlobalUnlock(HGLOBAL hMem);   /* KERNEL32.DLL::GlobalUnlock */
void __stdcall InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);   /* KERNEL32.DLL::InitializeCriticalSection */
void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);   /* KERNEL32.DLL::LeaveCriticalSection */
HMODULE __stdcall LoadLibraryA(LPCSTR lpLibFileName);   /* KERNEL32.DLL::LoadLibraryA */
BOOL __stdcall QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount);   /* KERNEL32.DLL::QueryPerformanceCounter */
BOOL __stdcall ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);   /* KERNEL32.DLL::ReadFile */
BOOL __stdcall ReleaseMutex(HANDLE hMutex);   /* KERNEL32.DLL::ReleaseMutex */
BOOL __stdcall ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LPLONG lpPreviousCount);   /* KERNEL32.DLL::ReleaseSemaphore */
BOOL __stdcall ResetEvent(HANDLE hEvent);   /* KERNEL32.DLL::ResetEvent */
DWORD __stdcall ResumeThread(HANDLE hThread);   /* KERNEL32.DLL::ResumeThread */
DWORD __stdcall SearchPathA(LPCSTR lpPath, LPCSTR lpFileName, LPCSTR lpExtension, DWORD nBufferLength, LPSTR lpBuffer, LPSTR *lpFilePart);   /* KERNEL32.DLL::SearchPathA */
BOOL __stdcall SetEvent(HANDLE hEvent);   /* KERNEL32.DLL::SetEvent */
DWORD __stdcall SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);   /* KERNEL32.DLL::SetFilePointer */
BOOL __stdcall SetThreadPriority(HANDLE hThread, int nPriority);   /* KERNEL32.DLL::SetThreadPriority */
void __stdcall Sleep(DWORD dwMilliseconds);   /* KERNEL32.DLL::Sleep */
DWORD __stdcall SuspendThread(HANDLE hThread);   /* KERNEL32.DLL::SuspendThread */
BOOL __stdcall VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, LPDWORD lpflOldProtect);   /* not in the original: hal_d3d_AllowLargeScreens */
BOOL __stdcall TerminateThread(HANDLE hThread, DWORD dwExitCode);   /* KERNEL32.DLL::TerminateThread */
DWORD __stdcall WaitForMultipleObjects(DWORD nCount, HANDLE *lpHandles, BOOL bWaitAll, DWORD dwMilliseconds);   /* KERNEL32.DLL::WaitForMultipleObjects */
DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);   /* KERNEL32.DLL::WaitForSingleObject */
int __stdcall StringFromGUID2(GUID *rguid, LPOLESTR lpsz, int cchMax);   /* OLE32.DLL::StringFromGUID2 */
HDC __stdcall BeginPaint(HWND hWnd, LPPAINTSTRUCT lpPaint);   /* USER32.DLL::BeginPaint */
HWND __stdcall CreateWindowExA(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam);   /* USER32.DLL::CreateWindowExA */
LRESULT __stdcall DefMDIChildProcA(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   /* USER32.DLL::DefMDIChildProcA */
LRESULT __stdcall DefWindowProcA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);   /* USER32.DLL::DefWindowProcA */
LRESULT __stdcall DispatchMessageA(MSG *lpMsg);   /* USER32.DLL::DispatchMessageA */
BOOL __stdcall EndPaint(HWND hWnd, PAINTSTRUCT *lpPaint);   /* USER32.DLL::EndPaint */
HDC __stdcall GetDC(HWND hWnd);   /* USER32.DLL::GetDC */
BOOL __stdcall GetMessageA(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax);   /* USER32.DLL::GetMessageA */
int __stdcall GetSystemMetrics(int nIndex);   /* USER32.DLL::GetSystemMetrics */
WORD __stdcall GetWindowWord(HWND hWnd, int nIndex);   /* USER32.DLL::GetWindowWord */
HCURSOR __stdcall LoadCursorA(HINSTANCE hInstance, LPCSTR lpCursorName);   /* USER32.DLL::LoadCursorA */
HICON __stdcall LoadIconA(HINSTANCE hInstance, LPCSTR lpIconName);   /* USER32.DLL::LoadIconA */
int __stdcall MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);   /* USER32.DLL::MessageBoxA */
void __stdcall PostQuitMessage(int nExitCode);   /* USER32.DLL::PostQuitMessage */
ATOM __stdcall RegisterClassA(WNDCLASSA *lpWndClass);   /* USER32.DLL::RegisterClassA */
int __stdcall ReleaseDC(HWND hWnd, HDC hDC);   /* USER32.DLL::ReleaseDC */
LRESULT __stdcall SendMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);   /* USER32.DLL::SendMessageA */
HCURSOR __stdcall SetCursor(HCURSOR hCursor);   /* USER32.DLL::SetCursor */
int __stdcall SetScrollInfo(HWND hwnd, int nBar, LPCSCROLLINFO lpsi, BOOL redraw);   /* USER32.DLL::SetScrollInfo */
int __stdcall SetScrollPos(HWND hWnd, int nBar, int nPos, BOOL bRedraw);   /* USER32.DLL::SetScrollPos */
BOOL __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);   /* USER32.DLL::SetWindowPos */
WORD __stdcall SetWindowWord(HWND hWnd, int nIndex, WORD wNewWord);   /* USER32.DLL::SetWindowWord */
BOOL __stdcall ShowScrollBar(HWND hWnd, int wBar, BOOL bShow);   /* USER32.DLL::ShowScrollBar */
BOOL __stdcall ShowWindow(HWND hWnd, int nCmdShow);   /* USER32.DLL::ShowWindow */
int __stdcall ToAscii(UINT uVirtKey, UINT uScanCode, BYTE *lpKeyState, LPWORD lpChar, UINT uFlags);   /* USER32.DLL::ToAscii */
BOOL __stdcall TranslateMessage(MSG *lpMsg);   /* USER32.DLL::TranslateMessage */
BOOL __stdcall UpdateWindow(HWND hWnd);   /* USER32.DLL::UpdateWindow */
MMRESULT __stdcall timeBeginPeriod(UINT uPeriod);   /* WINMM.DLL::timeBeginPeriod */
MMRESULT __stdcall timeEndPeriod(UINT uPeriod);   /* WINMM.DLL::timeEndPeriod */
DWORD __stdcall timeGetTime(void);   /* WINMM.DLL::timeGetTime */
MMRESULT __stdcall timeKillEvent(UINT uTimerID);   /* WINMM.DLL::timeKillEvent */
MMRESULT __stdcall timeSetEvent(UINT uDelay, UINT uResolution, LPTIMECALLBACK fptc, DWORD_PTR dwUser, UINT fuEvent);   /* WINMM.DLL::timeSetEvent */

#endif
