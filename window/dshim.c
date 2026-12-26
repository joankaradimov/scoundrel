/* dshim.c: a stand-in for ddraw.dll that shows the game in a window. It hands DirectDraw 6 through to Windows' own and changes
   only what needs the full screen or a 3D board: the flip chain is two plain surfaces, shown in the program's window; the display mode is
   never changed; where the display has no 3D, Direct3D's software device draws, out of system memory.
   The methods are replaced in place in ddraw's own tables, because ddraw tells its interfaces apart by the tables' addresses.
   dshim.log says what was asked and what failed. */
#define WIN32_LEAN_AND_MEAN
#define INITGUID
#define DIRECTDRAW_VERSION 0x0600
#define DIRECT3D_VERSION 0x0600
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

static HRESULT (WINAPI *real_create)(GUID *, LPDIRECTDRAW *, IUnknown *);
static HRESULT (WINAPI *real_enum)(LPDDENUMCALLBACKEXA, LPVOID, DWORD);
static HMODULE real;
static HWND window;
static int hardware = -1, width = 640, height = 480, depth = 16;
static int full = -1, out_x, out_y, out_w, out_h;       /* full: DSHIM_FULL; the others: where in the window the picture goes, and how large */
static LPDIRECTDRAWSURFACE4 front, back;
static unsigned flips, unlocks;

static void say(const char *f, ...)
{
    static CRITICAL_SECTION lock; static int ready; static int lines;
    va_list a; FILE *o;
    if (!ready) { InitializeCriticalSection(&lock); ready = 1; }
    if (lines > 4000) return;
    EnterCriticalSection(&lock);
    o = fopen("dshim.log", lines++ ? "a" : "w");
    if (o) { fprintf(o, "%lu ", GetTickCount()); va_start(a, f); vfprintf(o, f, a); va_end(a); fputc('\n', o); fclose(o); }
    LeaveCriticalSection(&lock);
}

/* puts new in a method table's slot, once; returns the method that was there */
static void *put(void *slot, void *new)
{
    void **s = slot, *old = *s; DWORD was;
    VirtualProtect(s, sizeof *s, PAGE_READWRITE, &was);
    *s = new;
    VirtualProtect(s, sizeof *s, was, &was);
    return old;
}
#define HOOK(table, method, keep, mine) do { if ((table)->method != mine) keep = put(&(table)->method, mine); } while (0)

static HRESULT (WINAPI *s_flip)(LPDIRECTDRAWSURFACE4, LPDIRECTDRAWSURFACE4, DWORD);
static HRESULT (WINAPI *s_unlock)(LPDIRECTDRAWSURFACE4, LPRECT);
static HRESULT (WINAPI *s_attached)(LPDIRECTDRAWSURFACE4, LPDDSCAPS2, LPDIRECTDRAWSURFACE4 *);
static ULONG (WINAPI *s_release)(LPDIRECTDRAWSURFACE4);
static HRESULT (WINAPI *d_caps)(LPDIRECTDRAW4, LPDDCAPS, LPDDCAPS);
static HRESULT (WINAPI *d1_caps)(LPDIRECTDRAW, LPDDCAPS, LPDDCAPS);
static HRESULT (WINAPI *d_level)(LPDIRECTDRAW4, HWND, DWORD);
static HRESULT (WINAPI *d_surface)(LPDIRECTDRAW4, LPDDSURFACEDESC2, LPDIRECTDRAWSURFACE4 *, IUnknown *);
static HRESULT (WINAPI *d_modes)(LPDIRECTDRAW4, DWORD, LPDDSURFACEDESC2, LPVOID, LPDDENUMMODESCALLBACK2);
static HRESULT (WINAPI *d_setmode)(LPDIRECTDRAW4, DWORD, DWORD, DWORD, DWORD, DWORD);
static HRESULT (WINAPI *d_restore)(LPDIRECTDRAW4);
static HRESULT (WINAPI *d_getmode)(LPDIRECTDRAW4, LPDDSURFACEDESC2);
static HRESULT (WINAPI *t_device)(LPDIRECT3D3, REFCLSID, LPDIRECTDRAWSURFACE4, LPDIRECT3DDEVICE3 *, LPUNKNOWN);
static HRESULT (WINAPI *t_z)(LPDIRECT3D3, REFCLSID, LPD3DENUMPIXELFORMATSCALLBACK, LPVOID);

static void present(void)
{
    HDC from, to;
    if (!front || !window || front->lpVtbl->GetDC(front, &from)) return;
    to = GetDC(window);
    if (out_w == width && out_h == height) BitBlt(to, out_x, out_y, width, height, from, 0, 0, SRCCOPY);
    else {      /* whole multiples stay sharp; anything else would get pixels of uneven size */
        SetStretchBltMode(to, out_w % width || out_h % height ? HALFTONE : COLORONCOLOR);
        StretchBlt(to, out_x, out_y, out_w, out_h, from, 0, 0, width, height, SRCCOPY);
    }
    if (full && (out_x || out_y)) {      /* the bars beside the picture, or above and below it */
        RECT all, r;
        GetClientRect(window, &all);
        r = all; r.right = out_x; FillRect(to, &r, GetStockObject(BLACK_BRUSH));
        r = all; r.left = out_x + out_w; FillRect(to, &r, GetStockObject(BLACK_BRUSH));
        r = all; r.bottom = out_y; FillRect(to, &r, GetStockObject(BLACK_BRUSH));
        r = all; r.top = out_y + out_h; FillRect(to, &r, GetStockObject(BLACK_BRUSH));
    }
    ReleaseDC(window, to);
    front->lpVtbl->ReleaseDC(front, from);
    if (GetForegroundWindow() == window) {      /* a click outside would take the keys away from the game */
        RECT at, now;
        GetWindowRect(window, &at); GetClipCursor(&now);
        if (!EqualRect(&at, &now)) ClipCursor(&at);
    }
}

static HRESULT WINAPI my_flip(LPDIRECTDRAWSURFACE4 s, LPDIRECTDRAWSURFACE4 to, DWORD flags)
{
    static LARGE_INTEGER next, second;
    static int hz;
    LARGE_INTEGER now;
    HRESULT hr;
    if (s != front) return s_flip(s, to, flags);
    if (!second.QuadPart) {
        const char *rate = getenv("DSHIM_RATE");             /* pictures a second, 60 unless it says so */
        hz = rate && atoi(rate) >= 10 ? atoi(rate) : 60;
        QueryPerformanceFrequency(&second); timeBeginPeriod(1);
    }
    hr = front->lpVtbl->Blt(front, NULL, back, NULL, DDBLT_WAIT, NULL);
    if (hr) say("flip's copy: 0x%lx", hr);
    present();
    if (!(flips++ % 300)) say("flip %u", flips);
    if (!(flags & DDFLIP_NOVSYNC)) {            /* a screen of hz pictures a second: each flip waits for the next one's time */
        QueryPerformanceCounter(&now);
        if (now.QuadPart > next.QuadPart + second.QuadPart / hz) next = now;     /* late: the count starts again here */
        while (now.QuadPart < next.QuadPart) {
            Sleep(next.QuadPart - now.QuadPart > second.QuadPart / 400 ? 1 : 0);
            QueryPerformanceCounter(&now);
        }
        next.QuadPart += second.QuadPart / hz;
        if (next.QuadPart - now.QuadPart < second.QuadPart / (2 * hz)) next.QuadPart = now.QuadPart + second.QuadPart / hz;
    }
    return hr;
}

static HRESULT WINAPI my_unlock(LPDIRECTDRAWSURFACE4 s, LPRECT r)
{
    HRESULT hr = s_unlock(s, r);
    if (s == front) { if (!(unlocks++ % 300)) say("screen written %u", unlocks); present(); }
    return hr;
}

static HRESULT WINAPI my_attached(LPDIRECTDRAWSURFACE4 s, LPDDSCAPS2 caps, LPDIRECTDRAWSURFACE4 *out)
{
    if (s != front || !(caps->dwCaps & (DDSCAPS_BACKBUFFER | DDSCAPS_FLIP))) return s_attached(s, caps, out);
    back->lpVtbl->AddRef(back);
    *out = back;
    return DD_OK;
}

static ULONG WINAPI my_release(LPDIRECTDRAWSURFACE4 s)
{
    ULONG left = s_release(s);
    if (s == front && !left) {          /* a flip chain's other surface goes with the first */
        LPDIRECTDRAWSURFACE4 b = back; int n = 0;
        front = back = NULL;
        while (b && s_release(b) && ++n < 16) ;
        say("flip chain released (%d more on the back buffer)", n);
    }
    return left;
}

static void hook_surface(LPDIRECTDRAWSURFACE4 s)
{
    IDirectDrawSurface4Vtbl *t = (void *)s->lpVtbl;
    HOOK(t, Flip, s_flip, my_flip); HOOK(t, Unlock, s_unlock, my_unlock);
    HOOK(t, GetAttachedSurface, s_attached, my_attached); HOOK(t, Release, s_release, my_release);
}

static void fake_caps(LPDDCAPS hw)
{
    if (!hw || hardware) return;
    hw->dwCaps |= DDCAPS_3D;
    if (hw->dwVidMemTotal < 0x20000000) hw->dwVidMemTotal = hw->dwVidMemFree = 0x20000000;     /* the game leaves out sizes that need more */
}
static HRESULT WINAPI my_caps(LPDIRECTDRAW4 d, LPDDCAPS hw, LPDDCAPS em) { HRESULT hr = d_caps(d, hw, em); if (!hr) fake_caps(hw); return hr; }
static HRESULT WINAPI my_caps1(LPDIRECTDRAW d, LPDDCAPS hw, LPDDCAPS em) { HRESULT hr = d1_caps(d, hw, em); if (!hr) fake_caps(hw); return hr; }

static HRESULT WINAPI my_level(LPDIRECTDRAW4 d, HWND w, DWORD flags)
{
    HRESULT hr = d_level(d, w, (flags & ~(DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX | DDSCL_ALLOWREBOOT | DDSCL_NOWINDOWCHANGES)) | DDSCL_NORMAL);
    window = w;
    say("cooperative level 0x%lx: 0x%lx", flags, hr);
    return hr;
}

static void format(DDPIXELFORMAT *f, int bits)
{
    memset(f, 0, sizeof *f);
    f->dwSize = sizeof *f; f->dwFlags = DDPF_RGB; f->dwRGBBitCount = bits;
    f->dwRBitMask = bits == 16 ? 0xf800 : 0xff0000; f->dwGBitMask = bits == 16 ? 0x7e0 : 0xff00; f->dwBBitMask = bits == 16 ? 0x1f : 0xff;
}

static HRESULT WINAPI my_surface(LPDIRECTDRAW4 d, LPDDSURFACEDESC2 want, LPDIRECTDRAWSURFACE4 *out, IUnknown *outer)
{
    static unsigned made;
    DDSURFACEDESC2 s = *want;
    HRESULT hr;
    if (want->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) {
        DDBLTFX fx = {sizeof fx};
        memset(&s, 0, sizeof s);
        s.dwSize = sizeof s; s.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT;
        s.dwWidth = width; s.dwHeight = height;
        s.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE | (hardware ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY);
        format(&s.ddpfPixelFormat, depth);
        hr = d_surface(d, &s, &front, outer);
        if (!hr) { hook_surface(front); hr = d_surface(d, &s, &back, outer); }
        say("flip chain %dx%dx%d: 0x%lx", width, height, depth, hr);
        if (hr) return hr;
        front->lpVtbl->Blt(front, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
        back->lpVtbl->Blt(back, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
        *out = front;
        return DD_OK;
    }
    if (!hardware) {
        s.ddsCaps.dwCaps = (s.ddsCaps.dwCaps & ~(DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM | DDSCAPS_NONLOCALVIDMEM)) | DDSCAPS_SYSTEMMEMORY;
        s.ddsCaps.dwCaps2 &= ~(DDSCAPS2_TEXTUREMANAGE | DDSCAPS2_HINTDYNAMIC | DDSCAPS2_HINTSTATIC | DDSCAPS2_OPAQUE);
    }
    hr = d_surface(d, &s, out, outer);
    if (hr || made++ < 6) say("surface %lux%lu caps 0x%lx/0x%lx bits %lu: 0x%lx", s.dwWidth, s.dwHeight, s.ddsCaps.dwCaps, s.ddsCaps.dwCaps2, s.ddpfPixelFormat.dwRGBBitCount, hr);
    if (!hr) hook_surface(*out);
    return hr;
}

/* The sizes the game is told of: the usual ones that fit the screen, the screen's own, and DSHIM_SIZE (such as 1720x720), which
   may be larger than the screen. */
static HRESULT WINAPI my_modes(LPDIRECTDRAW4 d, DWORD flags, LPDDSURFACEDESC2 like, LPVOID context, LPDDENUMMODESCALLBACK2 say_mode)
{
    static const int usual[][2] = {
        {640, 480}, {800, 600}, {1024, 768}, {1152, 864}, {1280, 720}, {1280, 800}, {1280, 960}, {1280, 1024}, {1366, 768},
        {1440, 900}, {1600, 900}, {1600, 1200}, {1680, 1050}, {1720, 720}, {1920, 1080}, {1920, 1200}, {1920, 1440}, {2048, 1152},
        {2048, 1536}, {2560, 1080}, {2560, 1440}, {2560, 1600}, {3440, 1440}, {3840, 1080}, {3840, 1600}, {3840, 2160},
        {5120, 1440}, {5120, 2160}};
    const int n = sizeof usual / sizeof *usual, screen_w = GetSystemMetrics(SM_CXSCREEN), screen_h = GetSystemMetrics(SM_CYSCREEN);
    const char *own = getenv("DSHIM_SIZE");
    int i, w, h;
    for (i = 0; i < n + 2; i++) {
        DDSURFACEDESC2 m = {sizeof m};
        if (i < n) {
            w = usual[i][0]; h = usual[i][1];
            if (i && (w > screen_w || h > screen_h || (w == screen_w && h == screen_h))) continue;
        } else if (i == n) { w = screen_w; h = screen_h; }
        else if (!own || sscanf(own, "%dx%d", &w, &h) != 2 || w < 320 || h < 200 || w > 8192 || h > 8192) break;
        m.dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT | DDSD_PITCH | DDSD_REFRESHRATE;
        m.dwWidth = w; m.dwHeight = h; m.lPitch = w * 2; m.dwRefreshRate = 60;
        format(&m.ddpfPixelFormat, 16);
        if (say_mode(&m, context) != DDENUMRET_OK) break;
    }
    return DD_OK;
}

/* The window gets the picture's size times DSHIM_SCALE, or as much of that as the screen has room for. With DSHIM_FULL it
   covers the screen, and the picture is made as large as fits, in the middle, without changing its shape. */
static HRESULT WINAPI my_setmode(LPDIRECTDRAW4 d, DWORD w, DWORD h, DWORD bits, DWORD rate, DWORD flags)
{
    const int screen_w = GetSystemMetrics(SM_CXSCREEN), screen_h = GetSystemMetrics(SM_CYSCREEN);
    int x = 0, y = 0, scale;
    width = w; height = h; depth = bits;
    if (full < 0) full = getenv("DSHIM_FULL") && atoi(getenv("DSHIM_FULL"));
    scale = getenv("DSHIM_SCALE") ? atoi(getenv("DSHIM_SCALE")) : 1;
    if (scale < 1 || scale > 8) scale = 1;
    while (scale > 1 && (width * scale > screen_w || height * scale > screen_h)) scale--;
    out_x = out_y = 0; out_w = width * scale; out_h = height * scale;
    if (full || out_w > screen_w || out_h > screen_h) {
        out_w = screen_w; out_h = MulDiv(height, screen_w, width);
        if (out_h > screen_h) { out_h = screen_h; out_w = MulDiv(width, screen_h, height); }
    }
    if (full) { out_x = (screen_w - out_w) / 2; out_y = (screen_h - out_h) / 2; }
    else if (getenv("DSHIM_SCALE") && atoi(getenv("DSHIM_SCALE")) > 1) { x = (screen_w - out_w) / 2; y = (screen_h - out_h) / 2; }
    if (window) SetWindowPos(window, NULL, x, y, full ? screen_w : out_w, full ? screen_h : out_h, SWP_NOZORDER | SWP_ASYNCWINDOWPOS);
    say("mode %lux%lux%lu, shown at %d,%d %dx%d", w, h, bits, x + out_x, y + out_y, out_w, out_h);
    return DD_OK;
}
/* The game asks for the screen's size before it sets one, and gives it to a new player. A window that covers the screen has the
   screen's; another window begins with 640x480. */
static HRESULT WINAPI my_getmode(LPDIRECTDRAW4 d, LPDDSURFACEDESC2 m)
{
    const int all = getenv("DSHIM_FULL") && atoi(getenv("DSHIM_FULL"));
    m->dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT | DDSD_PITCH | DDSD_REFRESHRATE;
    m->dwWidth = all ? GetSystemMetrics(SM_CXSCREEN) : width;
    m->dwHeight = all ? GetSystemMetrics(SM_CYSCREEN) : height;
    m->lPitch = m->dwWidth * 2; m->dwRefreshRate = 60;
    format(&m->ddpfPixelFormat, 16);
    return DD_OK;
}
static HRESULT WINAPI my_restore(LPDIRECTDRAW4 d) { say("mode restored"); return DD_OK; }

static HRESULT WINAPI my_device(LPDIRECT3D3 t, REFCLSID kind, LPDIRECTDRAWSURFACE4 on, LPDIRECT3DDEVICE3 *out, LPUNKNOWN outer)
{
    HRESULT hr = t_device(t, hardware ? kind : &IID_IDirect3DRGBDevice, on, out, outer);
    say("3D device on the %s buffer, %s: 0x%lx", on == front ? "front" : "back", hardware ? "hardware" : "software", hr);
    return hr;
}
static HRESULT WINAPI my_z(LPDIRECT3D3 t, REFCLSID kind, LPD3DENUMPIXELFORMATSCALLBACK f, LPVOID context)
{
    return t_z(t, hardware ? kind : &IID_IDirect3DRGBDevice, f, context);
}

static int load(void)
{
    char path[MAX_PATH];
    if (real) return 1;
    SetProcessDPIAware();
    GetSystemDirectoryA(path, sizeof path - 12);
    strcat(path, "\\ddraw.dll");
    real = LoadLibraryA(path);
    if (!real) { say("no ddraw.dll"); return 0; }
    real_create = (void *)GetProcAddress(real, "DirectDrawCreate");
    real_enum = (void *)GetProcAddress(real, "DirectDrawEnumerateExA");
    return real_create && real_enum;
}

/* Windows' compatibility layer writes its own methods into the tables again whenever an interface is asked for, so mine
   go back in after each such request */
static HRESULT (WINAPI *d_query)(LPDIRECTDRAW4, REFIID, LPVOID *);
static HRESULT (WINAPI *d1_query)(LPDIRECTDRAW, REFIID, LPVOID *);

static HRESULT WINAPI my_query(LPDIRECTDRAW4 d, REFIID id, LPVOID *out);
static void hook_draw(LPDIRECTDRAW4 d)
{
    IDirectDraw4Vtbl *v = (void *)d->lpVtbl;
    HOOK(v, QueryInterface, d_query, my_query);
    HOOK(v, GetCaps, d_caps, my_caps); HOOK(v, SetCooperativeLevel, d_level, my_level); HOOK(v, CreateSurface, d_surface, my_surface);
    HOOK(v, EnumDisplayModes, d_modes, my_modes); HOOK(v, SetDisplayMode, d_setmode, my_setmode); HOOK(v, RestoreDisplayMode, d_restore, my_restore);
    HOOK(v, GetDisplayMode, d_getmode, my_getmode);
}
static HRESULT WINAPI my_query(LPDIRECTDRAW4 d, REFIID id, LPVOID *out)
{
    HRESULT hr = d_query(d, id, out);
    if (!hr && IsEqualGUID(id, &IID_IDirect3D3)) {
        IDirect3D3Vtbl *w = (void *)((LPDIRECT3D3)*out)->lpVtbl;
        HOOK(w, CreateDevice, t_device, my_device); HOOK(w, EnumZBufferFormats, t_z, my_z);
    }
    hook_draw(d);
    return hr;
}
static HRESULT WINAPI my_query1(LPDIRECTDRAW d, REFIID id, LPVOID *out)
{
    HRESULT hr = d1_query(d, id, out);
    if (!hr && IsEqualGUID(id, &IID_IDirectDraw4)) hook_draw(*out);
    HOOK((IDirectDrawVtbl *)d->lpVtbl, GetCaps, d1_caps, my_caps1);
    return hr;
}

HRESULT WINAPI DirectDrawCreate(GUID *g, LPDIRECTDRAW *out, IUnknown *outer)
{
    DDCAPS hw = {sizeof hw}, em = {sizeof em};
    HRESULT hr;
    if (!load()) return DDERR_GENERIC;
    hr = real_create(g, out, outer);
    if (hr) { say("create: 0x%lx", hr); return hr; }
    if (hardware < 0) {
        (*out)->lpVtbl->GetCaps(*out, &hw, &em);
        hardware = getenv("DSHIM_SOFTWARE") ? 0 : (hw.dwCaps & DDCAPS_3D) != 0;
        say("the display %s 3D (caps 0x%lx)", hw.dwCaps & DDCAPS_3D ? "does" : "does no", hw.dwCaps);
    }
    HOOK((IDirectDrawVtbl *)(*out)->lpVtbl, QueryInterface, d1_query, my_query1);
    HOOK((IDirectDrawVtbl *)(*out)->lpVtbl, GetCaps, d1_caps, my_caps1);
    return DD_OK;
}

HRESULT WINAPI DirectDrawEnumerateExA(LPDDENUMCALLBACKEXA f, LPVOID context, DWORD flags)
{
    return load() ? real_enum(f, context, flags) : DDERR_GENERIC;
}
