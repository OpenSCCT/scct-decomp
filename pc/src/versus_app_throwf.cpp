// versus_app_throwf.cpp -- throw a formatted error text
#include "versus_core_misc.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
    const TCHAR *Format, va_list Args);

// appThrowf
void __cdecl appThrowf(const TCHAR *Format, ...)
{
    static TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, 4096, Format, Args);
    va_end(Args);
    throw static_cast<TCHAR *>(Buffer);
}
