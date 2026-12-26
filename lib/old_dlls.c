/* old_dlls.c: the functions of two DLLs that the Windows SDK has no import library for any more. They are looked up when they
   are called for the first time; without the DLL there is no force feedback, or no DirectInput. Not in the original, which
   does not start without the DLLs. */
#include "rs3d_platform.h"

static FARPROC old_dll_function(char *dll, char *name)
{
    HMODULE module = LoadLibraryA(dll);

    return module != NULL ? GetProcAddress(module, name) : NULL;
}

HRESULT __stdcall DirectInputCreateA(HINSTANCE instance, DWORD version, LPDIRECTINPUTA *made, LPUNKNOWN outer)
{
    typedef HRESULT __stdcall function(HINSTANCE, DWORD, LPDIRECTINPUTA *, LPUNKNOWN);
    function *f = (function *)old_dll_function("DINPUT.DLL", "DirectInputCreateA");

    return f != NULL ? f(instance, version, made, outer) : (HRESULT)0x80004005; /* E_FAIL */
}

void *__stdcall IFLoadProjectFile(char *file_name, LPDIRECTINPUTDEVICE2A device)
{
    typedef void *__stdcall function(char *, LPDIRECTINPUTDEVICE2A);
    function *f = (function *)old_dll_function("IFORCE2.DLL", "_IFLoadProjectFile@8");

    return f != NULL ? f(file_name, device) : NULL;
}

BOOL __stdcall IFReleaseProject(void *project)
{
    typedef BOOL __stdcall function(void *);
    function *f = (function *)old_dll_function("IFORCE2.DLL", "_IFReleaseProject@4");

    return f != NULL && f(project);
}

IDirectInputEffect **__stdcall IFCreateEffects(void *project, char *effect_name, int *num_effects)
{
    typedef IDirectInputEffect **__stdcall function(void *, char *, int *);
    function *f = (function *)old_dll_function("IFORCE2.DLL", "_IFCreateEffects@12");

    return f != NULL ? f(project, effect_name, num_effects) : NULL;
}

BOOL __stdcall IFReleaseEffects(void *project, IDirectInputEffect **effects)
{
    typedef BOOL __stdcall function(void *, IDirectInputEffect **);
    function *f = (function *)old_dll_function("IFORCE2.DLL", "_IFReleaseEffects@8");

    return f != NULL && f(project, effects);
}
