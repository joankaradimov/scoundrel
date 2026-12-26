#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* hal_directdraw: the HAL's DirectDraw objects. WinMain has them created before hal_Init, on the display
   driver of the device the configuration has, which is found by counting the 3D drivers DirectDraw
   enumerates, and released after hal_Exit. hal_d3d makes its surfaces through hal_d3d_ddraw; the card's
   identity and capabilities are kept beside it. Under Glide nothing is created and the interface pointers
   are only cleared. */

/* The driver level the HAL runs on, as hal_Init takes it too. */
#ifndef HAL_DRIVER_GLIDE
#define HAL_DRIVER_GLIDE 0
#endif
#ifndef HAL_DRIVER_D3D
#define HAL_DRIVER_D3D 1
#endif

/* The platform's values the code passes and compares, as DirectDraw's header (ddraw.h) documents them. */
#ifndef DD_OK
#define DD_OK 0                         /* the result of a DirectDraw call that succeeded */
#endif
#ifndef DDENUM_NONDISPLAYDEVICES
#define DDENUM_NONDISPLAYDEVICES 0x4    /* DirectDrawEnumerateExA's dwFlags */
#endif
#ifndef DDSCL_FULLSCREEN                /* SetCooperativeLevel's dwFlags, these four together */
#define DDSCL_FULLSCREEN 0x1
#endif
#ifndef DDSCL_EXCLUSIVE
#define DDSCL_EXCLUSIVE 0x10
#endif
#ifndef DDSCL_MULTITHREADED
#define DDSCL_MULTITHREADED 0x400
#endif
#ifndef DDSCL_FPUSETUP
#define DDSCL_FPUSETUP 0x800
#endif
#ifndef DDCAPS_3D
#define DDCAPS_3D 0x1                   /* DDCAPS.dwCaps: the driver does 3D */
#endif
#ifndef DDENUMRET_CANCEL
#define DDENUMRET_CANCEL 0              /* an enumeration callback's "stop" */
#endif
#ifndef DDENUMRET_OK
#define DDENUMRET_OK 1                  /* an enumeration callback's "go on" */
#endif

/* Opens DirectDraw for the HAL under HAL_DRIVER_D3D, on the 3D driver numbered driver_index as
   hal_d3d_EnumDriverGuidCallback counts them; HAL_DRIVER_GLIDE only clears the interface pointers. Returns false when a
   call fails, and for any other driver. */
/* note: a failure after the creation releases what it got (hal_d3d_ddraw1, and hal_d3d_ddraw once queried) but leaves the pointers set; WinMain does not call hal_ExitDirectDraw after this function fails, so nothing releases them twice. The second parameter is never read; WinMain passes the top bit of the configuration's hal.flags2 in it. */
bool __fastcall hal_InitDirectDraw(uchar driver, bool unused, uchar driver_index)
{
    HRESULT hr;
    DDSURFACEDESC2 desktop;

    switch (driver) {
    case HAL_DRIVER_GLIDE:
        hal_d3d_ddraw1 = NULL;
        PTR_0072b584 = NULL;
        hal_d3d_ddraw = NULL;
        return true;
    case HAL_DRIVER_D3D:
        hal_d3d_driver_num = 0;
        hr = DirectDrawEnumerateExA(hal_d3d_EnumDriverGuidCallback, &driver_index, DDENUM_NONDISPLAYDEVICES);
        if (hr != DD_OK)
            break;
        /* the GUID the callback picked, or none (the primary display driver). Not in the original, which calls
           DirectDrawCreate: hal_window does that too, and where the user wants a window it puts its own methods in */
        hr = hal_window_DirectDrawCreate(hal_d3d_ddraw_guid_set ? &hal_d3d_ddraw_guid : NULL, &hal_d3d_ddraw1, NULL);
        if (hr != DD_OK)
            break;
        PTR_0072b584 = NULL;
        /* the cast: QueryInterface takes the address of any interface pointer as a void ** */
        hr = hal_d3d_ddraw1->lpVtbl->QueryInterface(hal_d3d_ddraw1, &IID_IDirectDraw4, (void **)&hal_d3d_ddraw);
        if (hr == DD_OK) {
            /* not in the original: FindResModes makes this size the one that a new player starts with */
            memset(&desktop, 0, sizeof(desktop));
            desktop.dwSize = sizeof(desktop);
            if (hal_d3d_ddraw->lpVtbl->GetDisplayMode(hal_d3d_ddraw, &desktop) == DD_OK) {
                hal_d3d_desktop_width = (ushort)desktop.dwWidth;
                hal_d3d_desktop_height = (ushort)desktop.dwHeight;
                log_printf("The screen has %dx%d pixels.\n", hal_d3d_desktop_width, hal_d3d_desktop_height);
            }
            hr = hal_d3d_ddraw->lpVtbl->GetDeviceIdentifier(hal_d3d_ddraw, &hal_d3d_device_identifier, 0);
            if (hr == DD_OK) {
                hal_d3d_ddhwcaps.dwSize = sizeof(DDCAPS);
                hal_d3d_ddhelcaps.dwSize = sizeof(DDCAPS);
                hr = hal_d3d_ddraw1->lpVtbl->GetCaps(hal_d3d_ddraw1, &hal_d3d_ddhwcaps, &hal_d3d_ddhelcaps);
                if (hr == DD_OK) {
                    hr = hal_d3d_ddraw->lpVtbl->SetCooperativeLevel(
                        hal_d3d_ddraw, boot_hWnd, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_MULTITHREADED | DDSCL_FPUSETUP);
                    if (hr == DD_OK)
                        return true;
                }
            }
            hal_d3d_ddraw->lpVtbl->Release(hal_d3d_ddraw);
        }
        hal_d3d_ddraw1->lpVtbl->Release(hal_d3d_ddraw1);
        break;
    }
    return false;
}

/* The DirectDrawEnumerateExA callback hal_InitDirectDraw uses to find the GUID of the 3D driver whose index *context
   holds: it counts the 3D drivers with no monitor handle, and stops the enumeration on that one. */
WINBOOL __stdcall hal_d3d_EnumDriverGuidCallback(GUID *guid, LPSTR driver_desc, LPSTR driver_name, LPVOID context,
                                                 HMONITOR monitor)
{
    HRESULT hr;
    LPDIRECTDRAW ddraw1;
    LPDIRECTDRAW4 ddraw4;
    DDCAPS hw_caps;
    DDCAPS hel_caps;

    /* only a driver with no monitor handle: the primary display driver, or a non-display device */
    if (monitor == NULL) {
        hw_caps.dwCaps = 0;
        hr = hal_window_DirectDrawCreate(guid, &ddraw1, NULL);   /* not in the original, see hal_InitDirectDraw */
        if (hr == DD_OK) {
            /* the cast: QueryInterface takes the address of any interface pointer as a void ** */
            hr = ddraw1->lpVtbl->QueryInterface(ddraw1, &IID_IDirectDraw4, (void **)&ddraw4);
            if (hr == DD_OK) {
                hw_caps.dwSize = sizeof(DDCAPS);
                hel_caps.dwSize = sizeof(DDCAPS);
                hr = ddraw4->lpVtbl->GetCaps(ddraw4, &hw_caps, &hel_caps);
                if (hr != DD_OK)
                    hw_caps.dwCaps = 0;
                ddraw4->lpVtbl->Release(ddraw4);
            }
            ddraw1->lpVtbl->Release(ddraw1);
        }
        if (hw_caps.dwCaps & DDCAPS_3D) {
            /* the cast: the context is hal_InitDirectDraw's driver_index, handed through DirectDraw as an LPVOID */
            if (hal_d3d_driver_num == *(uchar *)context) {
                if (guid == NULL) {
                    hal_d3d_ddraw_guid_set = false;
                    return DDENUMRET_CANCEL;
                }
                hal_d3d_ddraw_guid = *guid;
                hal_d3d_ddraw_guid_set = true;
                return DDENUMRET_CANCEL;
            }
            hal_d3d_driver_num++;
        }
    }
    return DDENUMRET_OK;
}

/* Releases the DirectDraw interfaces hal_InitDirectDraw created, each if it is set. */
/* note: the pointers stay set after the releases. */
void __cdecl hal_ExitDirectDraw(void)
{
    if (hal_d3d_ddraw != NULL)
        hal_d3d_ddraw->lpVtbl->Release(hal_d3d_ddraw);
    if (PTR_0072b584 != NULL)
        PTR_0072b584->lpVtbl->Release(PTR_0072b584);
    if (hal_d3d_ddraw1 != NULL)
        hal_d3d_ddraw1->lpVtbl->Release(hal_d3d_ddraw1);
}
