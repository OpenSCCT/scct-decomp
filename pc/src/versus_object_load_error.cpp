// versus_object_load_error.cpp -- reporting a failure to load an object
//
// The catch blocks of the loading functions call this. The load flags choose between throwing the
// error on and writing a warning.

#include <stdarg.h>
#include "versus_core_objects.h"

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);

// SafeLoadError
void SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Text, 4096, Format, Args);
    va_end(Args);

    if (LoadFlags & LOAD_Throw)
        appThrowf(L"%s", Error);
    if (!(LoadFlags & LOAD_NoWarn))
        GWarn->Logf(L"%s", Text);
}

// Scaffolding for the link, not part of the unit.
void Driver_SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Name)
{
    SafeLoadError(LoadFlags, Error, Error);
    SafeLoadError(LoadFlags, Error, Name, Name, Error);
}
