// app_runtime.cpp -- random numbers, rounding, time stamps and formatted text on the C runtime

#include "../math/random.h"
#include "misc.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) TCHAR* __cdecl _wstrdate(TCHAR*);
extern "C" __declspec(dllimport) TCHAR* __cdecl _wstrtime(TCHAR*);
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscat(TCHAR*, const TCHAR*);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR*);
extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR*, unsigned int, const TCHAR*, va_list);

inline INT appTrunc(double F) { return (INT)F; }
inline INT appFloorInline(FLOAT F) { return appTrunc(floor(F)); }
inline FLOAT appFractional(FLOAT Value) { return Value - appFloorInline(Value); }

// appTimestamp
const TCHAR* appTimestamp()
{
    static TCHAR Result[1024];
    *Result = 0;
    _wstrdate(Result);
    wcscat(Result, (const TCHAR*)L" ");
    _wstrtime(Result + wcslen(Result));
    return Result;
}

// appSRand
FLOAT appSRand()
{
    GSRandSeed = (GSRandSeed * 196314165) + 907633515;
    union { FLOAT f; INT i; } Result;
    Result.i = (*(INT*)&GSRandTemp & 0xff800000) | (GSRandSeed & 0x007fffff);
    return appFractional(Result.f);
}

// appFloor
INT appFloor(FLOAT F)
{
    return appTrunc(floor(F));
}

// appRound
INT appRound(FLOAT F)
{
    return appFloor(F + 0.5f);
}

// appSprintf
INT appSprintf(TCHAR* Dest, const TCHAR* Fmt, ...)
{
    return _vsnwprintf(Dest, 1024, Fmt, (va_list)(&Fmt + 1));
}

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
