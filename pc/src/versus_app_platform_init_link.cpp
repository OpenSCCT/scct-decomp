// versus_app_platform_init_link.cpp -- small helpers of the start-up code, linked in as context
//
// The start-up function is unoptimised and calls these out of line. Never a unit of its own.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_globals.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

// appCmdLine
const TCHAR *appCmdLine()
{
    return GCmdLine;
}

// appStrcat
TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src)
{
    return wcscat(Dest, Src);
}

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) DOUBLE __cdecl atof(const char *Text);
char *appToAnsi(const TCHAR *Src, char *Dest);

extern "C" __declspec(dllimport) INT __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
                                                      unsigned int N);

// appStrfind: finds Find in Str at the start of a word, whatever the case
__declspec(noinline) const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find)
{
    UBOOL Alnum = 0;
    TCHAR First = (*Find < 'a' || *Find > 'z') ? *Find : (TCHAR)(*Find + 'A' - 'a');
    INT Length = (INT)wcslen(Find++) - 1;
    TCHAR Char = *Str++;
    while (Char) {
        if (Char >= 'a' && Char <= 'z')
            Char += 'A' - 'a';
        if (!Alnum && Char == First && !_wcsnicmp(Str, Find, Length))
            return Str - 1;
        Alnum = (Char >= 'A' && Char <= 'Z') || (Char >= '0' && Char <= '9');
        Char = *Str++;
    }
    return 0;
}

// ParseParam: whether Stream has the switch Param
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

// Parse: the number that follows Match in Stream
__declspec(noinline) UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found == 0)
        return 0;
    Found += wcslen(Match);
    Value = (FLOAT)atof(appToAnsi(Found, 0));
    return 1;
}

class FString {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const;
};

// FString::operator*
const TCHAR *FString::operator*() const
{
    return Num() ? (const TCHAR *)Data : L"";
}

extern "C" DOUBLE __cdecl sqrt(DOUBLE Value);
#pragma intrinsic(sqrt)

// appSqrt
FLOAT appSqrt(FLOAT Value)
{
    return (FLOAT)sqrt(Value);
}

// Min
DOUBLE Min(DOUBLE A, DOUBLE B)
{
    return A <= B ? A : B;
}

// The empty body that is left of a log line.
void NoLog()
{
}

// Scaffolding for the driver: three functions that keep a double local.
void Escape(DOUBLE *Value);
extern DOUBLE GSecondsPerCycle;

__declspec(noinline) void DoubleUser1()
{
    DOUBLE Value = 1.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 1.0;
}

__declspec(noinline) void DoubleUser2()
{
    DOUBLE Value = 2.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 2.0;
}

__declspec(noinline) void DoubleUser3()
{
    DOUBLE Value = 3.0;
    Escape(&Value);
    GSecondsPerCycle = Value + 3.0;
}
