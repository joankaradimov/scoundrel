/* hal_window: the game in a window (not in the original). DirectDraw 6 is made for the full screen, and Direct3D 6 for a
   graphics card. This file stands between the game and DirectDraw where the environment variable SCOUNDREL_WINDOW asks for a
   window: 1 is a window as large as the picture, "full" one that covers the whole screen. Without the variable the game gets
   Windows' own DirectDraw, and nothing here has a part in it.
   In a window, DirectDraw still does the work, but what needs the full screen is done in another way:
   - the display mode is never changed; a new "mode" only changes the size of the picture and of the window
   - the screen and its back buffer are two plain surfaces. A flip copies the one to the other and shows it in the window
   - the video settings get a list of usual sizes that fit the screen
   - without a 3D graphics card, or where SCOUNDREL_SOFTWARE asks for it, Direct3D's own software draws, in main memory.
   Four more variables: SCOUNDREL_SCALE, SCOUNDREL_SIZE, SCOUNDREL_SOFTWARE and SCOUNDREL_RATE (see README.md).
   The methods are exchanged in DirectDraw's own tables, not in copies of them, because DirectDraw tells the kinds of its
   objects apart by the addresses of their tables. */
#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define DIRECTDRAW_VERSION 0x0600
#define DIRECT3D_VERSION 0x0600
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void __cdecl log_printf(char *format, ...);     /* boot.c: writes to the game's log */

#define LARGEST_SCALE 8
#define USUAL_RATE 60                   /* pictures a second */
#define LOWEST_RATE 10
#define ENOUGH_MEMORY 0x20000000        /* the game leaves out sizes that need more memory than the card says it has */

static BOOL settings_read;
static BOOL wanted;                     /* SCOUNDREL_WINDOW asks for a window */
static BOOL whole_screen;               /* the window covers the screen */
static int wanted_scale;
static int hardware = -1;               /* 1: the graphics card draws; 0: Direct3D's software does; -1: not known yet */

static HWND window;
static int width = 640, height = 480, depth = 16;       /* the picture's */
static int shown_x, shown_y, shown_w, shown_h;          /* where in the window the picture goes, and how large */
static LPDIRECTDRAWSURFACE4 front, back;                /* what the game takes for the screen, and its back buffer */

/* DirectDraw's own methods */
static HRESULT (WINAPI *surface_flip)(LPDIRECTDRAWSURFACE4, LPDIRECTDRAWSURFACE4, DWORD);
static HRESULT (WINAPI *surface_unlock)(LPDIRECTDRAWSURFACE4, LPRECT);
static HRESULT (WINAPI *surface_attached)(LPDIRECTDRAWSURFACE4, LPDDSCAPS2, LPDIRECTDRAWSURFACE4 *);
static ULONG (WINAPI *surface_release)(LPDIRECTDRAWSURFACE4);
static HRESULT (WINAPI *draw1_query)(LPDIRECTDRAW, REFIID, LPVOID *);
static HRESULT (WINAPI *draw1_caps)(LPDIRECTDRAW, LPDDCAPS, LPDDCAPS);
static HRESULT (WINAPI *draw_query)(LPDIRECTDRAW4, REFIID, LPVOID *);
static HRESULT (WINAPI *draw_caps)(LPDIRECTDRAW4, LPDDCAPS, LPDDCAPS);
static HRESULT (WINAPI *draw_level)(LPDIRECTDRAW4, HWND, DWORD);
static HRESULT (WINAPI *draw_surface)(LPDIRECTDRAW4, LPDDSURFACEDESC2, LPDIRECTDRAWSURFACE4 *, IUnknown *);
static HRESULT (WINAPI *draw_modes)(LPDIRECTDRAW4, DWORD, LPDDSURFACEDESC2, LPVOID, LPDDENUMMODESCALLBACK2);
static HRESULT (WINAPI *draw_setmode)(LPDIRECTDRAW4, DWORD, DWORD, DWORD, DWORD, DWORD);
static HRESULT (WINAPI *draw_getmode)(LPDIRECTDRAW4, LPDDSURFACEDESC2);
static HRESULT (WINAPI *draw_restore)(LPDIRECTDRAW4);
static HRESULT (WINAPI *d3d_device)(LPDIRECT3D3, REFCLSID, LPDIRECTDRAWSURFACE4, LPDIRECT3DDEVICE3 *, LPUNKNOWN);
static HRESULT (WINAPI *d3d_zformats)(LPDIRECT3D3, REFCLSID, LPD3DENUMPIXELFORMATSCALLBACK, LPVOID);

typedef void (WINAPI *any_method)(void);

/* Puts a method into a table's slot, and what was there into *old. Does nothing where the method is already there. */
static void exchange(void *slot, void *old, any_method method)
{
    any_method *s = slot;
    DWORD protection;

    if (*s == method) {
        return;
    }
    *(any_method *)old = *s;
    VirtualProtect(s, sizeof(*s), PAGE_READWRITE, &protection);
    *s = method;
    VirtualProtect(s, sizeof(*s), protection, &protection);
}
#define EXCHANGE(table, method, old, mine) exchange(&(table)->method, &(old), (any_method)(mine))

/* An environment variable's number, or `none` where it is not set. */
static int number(const char *name, int none)
{
    const char *text = getenv(name);

    return text != NULL && *text != '\0' ? atoi(text) : none;
}

static void read_settings(void)
{
    const char *mode = getenv("SCOUNDREL_WINDOW");

    if (settings_read) {
        return;
    }
    settings_read = TRUE;
    whole_screen = mode != NULL && _stricmp(mode, "full") == 0;
    wanted = whole_screen || number("SCOUNDREL_WINDOW", 0) != 0;
    wanted_scale = number("SCOUNDREL_SCALE", 1);
    if (wanted_scale < 1 || wanted_scale > LARGEST_SCALE) {
        wanted_scale = 1;
    }
}

/* Shows the front surface in the window, and black beside it where the window has another shape. */
static void show(void)
{
    HDC from, to;
    RECT all, bar, at, now;

    if (front == NULL || window == NULL || front->lpVtbl->GetDC(front, &from) != DD_OK) {
        return;
    }
    to = GetDC(window);
    if (shown_w == width && shown_h == height) {
        BitBlt(to, shown_x, shown_y, width, height, from, 0, 0, SRCCOPY);
    } else {
        /* whole multiples stay sharp; anything else would get pixels of uneven size */
        SetStretchBltMode(to, shown_w % width != 0 || shown_h % height != 0 ? HALFTONE : COLORONCOLOR);
        StretchBlt(to, shown_x, shown_y, shown_w, shown_h, from, 0, 0, width, height, SRCCOPY);
    }
    if (whole_screen && (shown_x != 0 || shown_y != 0)) {
        GetClientRect(window, &all);
        bar = all;
        bar.right = shown_x;
        FillRect(to, &bar, GetStockObject(BLACK_BRUSH));
        bar = all;
        bar.left = shown_x + shown_w;
        FillRect(to, &bar, GetStockObject(BLACK_BRUSH));
        bar = all;
        bar.bottom = shown_y;
        FillRect(to, &bar, GetStockObject(BLACK_BRUSH));
        bar = all;
        bar.top = shown_y + shown_h;
        FillRect(to, &bar, GetStockObject(BLACK_BRUSH));
    }
    ReleaseDC(window, to);
    front->lpVtbl->ReleaseDC(front, from);

    /* a click outside of the window would take the keys away from the game */
    if (GetForegroundWindow() == window) {
        GetWindowRect(window, &at);
        GetClipCursor(&now);
        if (!EqualRect(&at, &now)) {
            ClipCursor(&at);
        }
    }
}

/* Waits for the time of the next picture, as a flip waits for the screen in full-screen mode. */
static void wait_for_next(void)
{
    static LARGE_INTEGER next, second;
    static int rate;
    LARGE_INTEGER now;

    if (second.QuadPart == 0) {
        rate = number("SCOUNDREL_RATE", USUAL_RATE);
        if (rate < LOWEST_RATE) {
            rate = USUAL_RATE;
        }
        QueryPerformanceFrequency(&second);
        timeBeginPeriod(1);
    }
    QueryPerformanceCounter(&now);
    if (now.QuadPart > next.QuadPart + second.QuadPart / rate) {
        next = now;     /* late: the count starts again here */
    }
    while (now.QuadPart < next.QuadPart) {
        Sleep(next.QuadPart - now.QuadPart > second.QuadPart / 400 ? 1 : 0);
        QueryPerformanceCounter(&now);
    }
    next.QuadPart += second.QuadPart / rate;
    if (next.QuadPart - now.QuadPart < second.QuadPart / (2 * rate)) {
        next.QuadPart = now.QuadPart + second.QuadPart / rate;
    }
}

static HRESULT WINAPI my_flip(LPDIRECTDRAWSURFACE4 surface, LPDIRECTDRAWSURFACE4 to, DWORD flags)
{
    HRESULT hr;

    if (surface != front) {
        return surface_flip(surface, to, flags);
    }
    hr = front->lpVtbl->Blt(front, NULL, back, NULL, DDBLT_WAIT, NULL);
    show();
    if ((flags & DDFLIP_NOVSYNC) == 0) {
        wait_for_next();
    }
    return hr;
}

/* The menus and the videos write to the screen directly. */
static HRESULT WINAPI my_unlock(LPDIRECTDRAWSURFACE4 surface, LPRECT rect)
{
    HRESULT hr = surface_unlock(surface, rect);

    if (surface == front) {
        show();
    }
    return hr;
}

static HRESULT WINAPI my_attached(LPDIRECTDRAWSURFACE4 surface, LPDDSCAPS2 caps, LPDIRECTDRAWSURFACE4 *out)
{
    if (surface != front || (caps->dwCaps & (DDSCAPS_BACKBUFFER | DDSCAPS_FLIP)) == 0) {
        return surface_attached(surface, caps, out);
    }
    back->lpVtbl->AddRef(back);
    *out = back;
    return DD_OK;
}

/* The back buffer goes with the screen's surface, as it does in full-screen mode. */
static ULONG WINAPI my_release(LPDIRECTDRAWSURFACE4 surface)
{
    ULONG left = surface_release(surface);
    LPDIRECTDRAWSURFACE4 other;
    int tries;

    if (surface == front && left == 0) {
        other = back;
        front = NULL;
        back = NULL;
        for (tries = 0; other != NULL && tries < 16 && surface_release(other) != 0; tries++) {
        }
    }
    return left;
}

static void take_surface(LPDIRECTDRAWSURFACE4 surface)
{
    IDirectDrawSurface4Vtbl *table = (IDirectDrawSurface4Vtbl *)surface->lpVtbl;

    EXCHANGE(table, Flip, surface_flip, my_flip);
    EXCHANGE(table, Unlock, surface_unlock, my_unlock);
    EXCHANGE(table, GetAttachedSurface, surface_attached, my_attached);
    EXCHANGE(table, Release, surface_release, my_release);
}

/* Without a card that draws in 3D the game would not start, although Direct3D's software can draw for it. */
static void add_3d(LPDDCAPS caps)
{
    if (caps == NULL || hardware != 0) {
        return;
    }
    caps->dwCaps |= DDCAPS_3D;
    if (caps->dwVidMemTotal < ENOUGH_MEMORY) {
        caps->dwVidMemTotal = ENOUGH_MEMORY;
        caps->dwVidMemFree = ENOUGH_MEMORY;
    }
}

static HRESULT WINAPI my_caps(LPDIRECTDRAW4 draw, LPDDCAPS card, LPDDCAPS software)
{
    HRESULT hr = draw_caps(draw, card, software);

    if (hr == DD_OK) {
        add_3d(card);
    }
    return hr;
}

static HRESULT WINAPI my_caps1(LPDIRECTDRAW draw, LPDDCAPS card, LPDDCAPS software)
{
    HRESULT hr = draw1_caps(draw, card, software);

    if (hr == DD_OK) {
        add_3d(card);
    }
    return hr;
}

static HRESULT WINAPI my_level(LPDIRECTDRAW4 draw, HWND of, DWORD flags)
{
    window = of;
    flags &= ~(DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX | DDSCL_ALLOWREBOOT | DDSCL_NOWINDOWCHANGES);
    return draw_level(draw, of, flags | DDSCL_NORMAL);
}

static void set_format(DDPIXELFORMAT *format, int bits)
{
    memset(format, 0, sizeof(*format));
    format->dwSize = sizeof(*format);
    format->dwFlags = DDPF_RGB;
    format->dwRGBBitCount = bits;
    format->dwRBitMask = bits == 16 ? 0xf800 : 0xff0000;
    format->dwGBitMask = bits == 16 ? 0x7e0 : 0xff00;
    format->dwBBitMask = bits == 16 ? 0x1f : 0xff;
}

/* Makes the two surfaces that take the place of the screen and its back buffer, both black. */
static HRESULT make_screen(LPDIRECTDRAW4 draw, LPDIRECTDRAWSURFACE4 *out, IUnknown *outer)
{
    DDSURFACEDESC2 desc;
    DDBLTFX black;
    HRESULT hr;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT;
    desc.dwWidth = width;
    desc.dwHeight = height;
    desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE | (hardware ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY);
    set_format(&desc.ddpfPixelFormat, depth);
    hr = draw_surface(draw, &desc, &front, outer);
    if (hr == DD_OK) {
        take_surface(front);
        hr = draw_surface(draw, &desc, &back, outer);
    }
    if (hr != DD_OK) {
        log_printf("Window: no surfaces of %dx%dx%d: 0x%lx\n", width, height, depth, hr);
        return hr;
    }
    memset(&black, 0, sizeof(black));
    black.dwSize = sizeof(black);
    front->lpVtbl->Blt(front, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &black);
    back->lpVtbl->Blt(back, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &black);
    *out = front;
    return DD_OK;
}

static HRESULT WINAPI my_surface(LPDIRECTDRAW4 draw, LPDDSURFACEDESC2 wanted_desc, LPDIRECTDRAWSURFACE4 *out, IUnknown *outer)
{
    DDSURFACEDESC2 desc = *wanted_desc;
    HRESULT hr;

    if (desc.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) {
        return make_screen(draw, out, outer);
    }
    if (hardware == 0) {
        desc.ddsCaps.dwCaps &= ~(DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM | DDSCAPS_NONLOCALVIDMEM);
        desc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
        desc.ddsCaps.dwCaps2 &= ~(DDSCAPS2_TEXTUREMANAGE | DDSCAPS2_HINTDYNAMIC | DDSCAPS2_HINTSTATIC | DDSCAPS2_OPAQUE);
    }
    hr = draw_surface(draw, &desc, out, outer);
    if (hr == DD_OK) {
        take_surface(*out);
    }
    return hr;
}

/* The sizes for the video settings: the usual ones that fit the screen, the screen's own, and SCOUNDREL_SIZE (such as
   1720x720), which may be larger than the screen. */
static HRESULT WINAPI my_modes(LPDIRECTDRAW4 draw, DWORD flags, LPDDSURFACEDESC2 like, LPVOID context,
                               LPDDENUMMODESCALLBACK2 tell)
{
    static const int usual[][2] = {
        {640, 480},   {800, 600},   {1024, 768},  {1152, 864},  {1280, 720},  {1280, 800},  {1280, 960},
        {1280, 1024}, {1366, 768},  {1440, 900},  {1600, 900},  {1600, 1200}, {1680, 1050}, {1720, 720},
        {1920, 1080}, {1920, 1200}, {1920, 1440}, {2048, 1152}, {2048, 1536}, {2560, 1080}, {2560, 1440},
        {2560, 1600}, {3440, 1440}, {3840, 1080}, {3840, 1600}, {3840, 2160}, {5120, 1440}, {5120, 2160},
    };
    const int count = sizeof(usual) / sizeof(usual[0]);
    const int screen_w = GetSystemMetrics(SM_CXSCREEN), screen_h = GetSystemMetrics(SM_CYSCREEN);
    const char *own = getenv("SCOUNDREL_SIZE");
    DDSURFACEDESC2 desc;
    int i, w, h;

    for (i = 0; i < count + 2; i++) {
        if (i < count) {
            w = usual[i][0];
            h = usual[i][1];
            /* 640x480 is always there: the menus need it */
            if (i != 0 && (w > screen_w || h > screen_h || (w == screen_w && h == screen_h))) {
                continue;
            }
        } else if (i == count) {
            w = screen_w;
            h = screen_h;
        } else if (own == NULL || sscanf(own, "%dx%d", &w, &h) != 2 || w < 320 || h < 200 || w > 8192 || h > 8192) {
            break;
        }
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT | DDSD_PITCH | DDSD_REFRESHRATE;
        desc.dwWidth = w;
        desc.dwHeight = h;
        desc.lPitch = w * 2;
        desc.dwRefreshRate = USUAL_RATE;
        set_format(&desc.ddpfPixelFormat, 16);
        if (tell(&desc, context) != DDENUMRET_OK) {
            break;
        }
    }
    return DD_OK;
}

/* The window gets the picture's size times SCOUNDREL_SCALE, or as much of that as the screen has room for. A window that
   covers the screen shows the picture in its middle, as large as fits without changing its shape. */
static HRESULT WINAPI my_setmode(LPDIRECTDRAW4 draw, DWORD w, DWORD h, DWORD bits, DWORD rate, DWORD flags)
{
    const int screen_w = GetSystemMetrics(SM_CXSCREEN), screen_h = GetSystemMetrics(SM_CYSCREEN);
    int scale = wanted_scale, x = 0, y = 0;

    width = w;
    height = h;
    depth = bits;
    while (scale > 1 && (width * scale > screen_w || height * scale > screen_h)) {
        scale--;
    }
    shown_x = 0;
    shown_y = 0;
    shown_w = width * scale;
    shown_h = height * scale;
    if (whole_screen || shown_w > screen_w || shown_h > screen_h) {
        shown_w = screen_w;
        shown_h = MulDiv(height, screen_w, width);
        if (shown_h > screen_h) {
            shown_h = screen_h;
            shown_w = MulDiv(width, screen_h, height);
        }
    }
    if (whole_screen) {
        shown_x = (screen_w - shown_w) / 2;
        shown_y = (screen_h - shown_h) / 2;
    } else if (wanted_scale > 1) {
        x = (screen_w - shown_w) / 2;
        y = (screen_h - shown_h) / 2;
    }
    if (window != NULL) {
        SetWindowPos(window, NULL, x, y, whole_screen ? screen_w : shown_w, whole_screen ? screen_h : shown_h,
                     SWP_NOZORDER | SWP_ASYNCWINDOWPOS);
    }
    log_printf("Window: a picture of %dx%dx%d, shown at %d,%d with %dx%d\n", width, height, depth, x + shown_x, y + shown_y,
               shown_w, shown_h);
    return DD_OK;
}

/* The game asks for the screen's size before it sets one, and gives it to a new player. A window that covers the screen has
   the screen's; another window begins with 640x480. */
static HRESULT WINAPI my_getmode(LPDIRECTDRAW4 draw, LPDDSURFACEDESC2 desc)
{
    desc->dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT | DDSD_PITCH | DDSD_REFRESHRATE;
    desc->dwWidth = whole_screen ? GetSystemMetrics(SM_CXSCREEN) : width;
    desc->dwHeight = whole_screen ? GetSystemMetrics(SM_CYSCREEN) : height;
    desc->lPitch = desc->dwWidth * 2;
    desc->dwRefreshRate = USUAL_RATE;
    set_format(&desc->ddpfPixelFormat, 16);
    return DD_OK;
}

static HRESULT WINAPI my_restore(LPDIRECTDRAW4 draw)
{
    return DD_OK;
}

static HRESULT WINAPI my_device(LPDIRECT3D3 d3d, REFCLSID kind, LPDIRECTDRAWSURFACE4 on, LPDIRECT3DDEVICE3 *out,
                                LPUNKNOWN outer)
{
    HRESULT hr = d3d_device(d3d, hardware ? kind : &IID_IDirect3DRGBDevice, on, out, outer);

    log_printf("Window: %s draws: 0x%lx\n", hardware ? "the graphics card" : "Direct3D's software", hr);
    return hr;
}

static HRESULT WINAPI my_zformats(LPDIRECT3D3 d3d, REFCLSID kind, LPD3DENUMPIXELFORMATSCALLBACK tell, LPVOID context)
{
    return d3d_zformats(d3d, hardware ? kind : &IID_IDirect3DRGBDevice, tell, context);
}

/* Windows' compatibility layer writes its own methods into the tables again whenever an interface is asked for. So the ones
   above go back in after each such request. */
static HRESULT WINAPI my_query(LPDIRECTDRAW4 draw, REFIID id, LPVOID *out);

static void take_draw(LPDIRECTDRAW4 draw)
{
    IDirectDraw4Vtbl *table = (IDirectDraw4Vtbl *)draw->lpVtbl;

    EXCHANGE(table, QueryInterface, draw_query, my_query);
    EXCHANGE(table, GetCaps, draw_caps, my_caps);
    EXCHANGE(table, SetCooperativeLevel, draw_level, my_level);
    EXCHANGE(table, CreateSurface, draw_surface, my_surface);
    EXCHANGE(table, EnumDisplayModes, draw_modes, my_modes);
    EXCHANGE(table, SetDisplayMode, draw_setmode, my_setmode);
    EXCHANGE(table, GetDisplayMode, draw_getmode, my_getmode);
    EXCHANGE(table, RestoreDisplayMode, draw_restore, my_restore);
}

static HRESULT WINAPI my_query(LPDIRECTDRAW4 draw, REFIID id, LPVOID *out)
{
    HRESULT hr = draw_query(draw, id, out);
    IDirect3D3Vtbl *table;

    if (hr == DD_OK && IsEqualGUID(id, &IID_IDirect3D3)) {
        table = (IDirect3D3Vtbl *)((LPDIRECT3D3)*out)->lpVtbl;
        EXCHANGE(table, CreateDevice, d3d_device, my_device);
        EXCHANGE(table, EnumZBufferFormats, d3d_zformats, my_zformats);
    }
    take_draw(draw);
    return hr;
}

static HRESULT WINAPI my_query1(LPDIRECTDRAW draw, REFIID id, LPVOID *out)
{
    HRESULT hr = draw1_query(draw, id, out);

    if (hr == DD_OK && IsEqualGUID(id, &IID_IDirectDraw4)) {
        take_draw(*out);
    }
    EXCHANGE((IDirectDrawVtbl *)draw->lpVtbl, GetCaps, draw1_caps, my_caps1);
    return hr;
}

/* The game calls this instead of DirectDrawCreate. Without SCOUNDREL_WINDOW it is that function and nothing else. */
HRESULT __stdcall hal_window_DirectDrawCreate(GUID *guid, LPDIRECTDRAW *out, IUnknown *outer)
{
    HRESULT hr = DirectDrawCreate(guid, out, outer);
    IDirectDrawVtbl *table;
    DDCAPS card, software;

    read_settings();
    if (!wanted || hr != DD_OK) {
        return hr;
    }
    table = (IDirectDrawVtbl *)(*out)->lpVtbl;
    if (hardware < 0) {
        memset(&card, 0, sizeof(card));
        memset(&software, 0, sizeof(software));
        card.dwSize = sizeof(card);
        software.dwSize = sizeof(software);
        table->GetCaps(*out, &card, &software);
        hardware = (card.dwCaps & DDCAPS_3D) != 0 && number("SCOUNDREL_SOFTWARE", 0) == 0;
    }
    EXCHANGE(table, QueryInterface, draw1_query, my_query1);
    EXCHANGE(table, GetCaps, draw1_caps, my_caps1);
    return DD_OK;
}
