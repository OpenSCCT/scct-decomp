// parse_2.cpp -- UnnamedStripPath_11ec0, appStrfind, Parse
//
// UE2 Core string helpers (UnMisc.cpp): appStrfind and Parse. The
// one-character strings live in writable .data in retail, so they are declared as externs named
// after their text; each literal is a separate copy, hence the numbered names.

#include "../build.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *, const TCHAR *, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *, const TCHAR *, unsigned int);
extern "C" __declspec(dllimport) TCHAR *__cdecl _itow(int, TCHAR *, int);
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)

inline TCHAR *appStrstr(const TCHAR *String, const TCHAR *Find) { return wcsstr(String, Find); }
inline INT appStrlen(const TCHAR *String) { return (INT)wcslen(String); }
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen) { return wcsncpy(Dest, Src, MaxLen); }
inline INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count) { return _wcsnicmp(A, B, Count); }

// UnnamedStripPath_11ec0: skips past a "xxx:" prefix, then past every '/' and '.'.
const TCHAR *UnnamedStripPath_11ec0(const TCHAR *Str)
{
    if (appStrstr(Str, L":"))
        Str = appStrstr(Str, L":") + 1;
    while (appStrstr(Str, L"/"))
        Str = appStrstr(Str, L"/") + 1;
    while (appStrstr(Str, L"."))
        Str = appStrstr(Str, L".") + 1;
    return Str;
}

// Formats an integer into a shared buffer.
extern TCHAR IntToStringBuffer[20];
inline void appMemzero(void *Dest, INT Count) { memset(Dest, 0, Count); }

void IntToString(INT Value)
{
    appMemzero(IntToStringBuffer, sizeof(IntToStringBuffer));
    _itow(Value, IntToStringBuffer, 10);
}

// appStrfind - case-insensitive search for Find at a word start.
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find)
{
    UBOOL Alnum  = 0;
    TCHAR f      = (*Find < 'a' || *Find > 'z') ? (*Find) : (*Find + 'A' - 'a');
    INT   Length = appStrlen(Find++) - 1;
    TCHAR c      = *Str++;
    while (c)
    {
        if (c >= 'a' && c <= 'z')
            c += 'A' - 'a';
        if (!Alnum && c == f && !appStrnicmp(Str, Find, Length))
            return Str - 1;
        Alnum = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        c = *Str++;
    }
    return 0;
}

// Parse a string value "Match=Value" from a stream.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    const TCHAR *Start;
    if (Found)
    {
        Start = Found + appStrlen(Match);
        if (*Start == '\x22')
        {
            // Quoted string with spaces.
            appStrncpy(Value, Start + 1, MaxLen);
            Value[MaxLen - 1] = 0;
            TCHAR *Temp = appStrstr(Value, L"\"");
            if (Temp != 0)
                *Temp = 0;
        }
        else
        {
            // Non-quoted string without spaces.
            appStrncpy(Value, Start, MaxLen);
            Value[MaxLen - 1] = 0;
            TCHAR *Temp;
            Temp = appStrstr(Value, L" "); if (Temp) *Temp = 0;
            Temp = appStrstr(Value, L"\r");    if (Temp) *Temp = 0;
            Temp = appStrstr(Value, L"\n");    if (Temp) *Temp = 0;
            Temp = appStrstr(Value, L"\t");   if (Temp) *Temp = 0;
            Temp = appStrstr(Value, L","); if (Temp) *Temp = 0;
        }
        return 1;
    }
    else return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_11ec0(const TCHAR *A, const TCHAR *B, const TCHAR **Out)
{
    Out[0] = UnnamedStripPath_11ec0(A);
    Out[1] = UnnamedStripPath_11ec0(B);
}
// Retail callers live in other objects; taking the address keeps it out of line.
void Driver_11f50(INT V)
{
    Escape((void *)&IntToString);
    IntToString(V);
}
UBOOL Driver_120e0(const TCHAR *S, const TCHAR *M, TCHAR *V, INT N, TCHAR *V2)
{
    return Parse(S, M, V, N) + Parse(S, M, V2, 64);
}
