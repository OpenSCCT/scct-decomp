// versus_app_small_helpers.cpp -- small text, number and vector helpers of the core
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl _wstrdate(TCHAR *Dest);
__declspec(dllimport) TCHAR *__cdecl _wstrtime(TCHAR *Dest);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl rand();
}
#define RAND_MAX 0x7fff

extern const TCHAR TimestampSeparator[];
extern "C" __declspec(dllimport) INT __stdcall GetComputerNameW(TCHAR *Buffer, DWORD *Size);

// appTimestamp: the date and the time in a buffer of its own.
const TCHAR *appTimestamp()
{
    static TCHAR Result[1024];
    *Result = 0;
    _wstrdate(Result);
    wcscat(Result, TimestampSeparator);
    _wstrtime(Result + wcslen(Result));
    return Result;
}

// appFrand: a random number from 0 to 1.
FLOAT appFrand()
{
    return rand() * (1.0f / (RAND_MAX + 1));
}

// appComputerName: the computer's name, reduced to its letters and digits.
const TCHAR *appComputerName()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        DWORD Size = 256;
        GetComputerNameW(Result, &Size);
        TCHAR *c, *d;
        for (c = Result, d = Result; *c != 0; c++)
            if ((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9'))
                *d++ = *c;
        *d++ = 0;
    }
    return Result;
}
