// runtime_text.cpp -- the engine's names for functions of the C runtime that take text, and small conversions

#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "app_memory.h"
#include "app_text.h"

// appStrchr: the first Ch in a text. The name is that of the same function in Versus.
const TCHAR *appStrchr(const TCHAR *Text, TCHAR Ch)
{
    return wcschr(Text, Ch);
}

// appStrupr: turns a text into capitals. The name is that of the same function in Versus.
TCHAR *appStrupr(TCHAR *Text)
{
    return _wcsupr(Text);
}

// appStrupr: the same for one-byte characters. The name repeats that of the wide function.
ANSICHAR *appStrupr(ANSICHAR *Text)
{
    return _strupr(Text);
}

// appAtoi64: the number of 64 bits at the start of a text. The name is invented after _wtoi64.
__int64 appAtoi64(const TCHAR *Str)
{
    return _wtoi64(Str);
}

// appStrtoi: the number at the start of a text in a given base.
// The name is that of the same function in Versus.
INT appStrtoi(const TCHAR *Start, TCHAR **End, INT Base)
{
    return wcstoul(Start, End, Base);
}

// appStrncmp: compares at most Count characters. The name is that of the same function in Versus.
INT appStrncmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return wcsncmp(A, B, Count);
}

// appStrnicmp: the same without regard to capitals. The name is that of the same function in Versus.
INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return _wcsnicmp(A, B, Count);
}

// appQsort: sorts Num elements of Width bytes. The name is that of the same function in Versus.
void appQsort(void *Base, INT Num, INT Width, int(__cdecl *Compare)(const void *A, const void *B))
{
    qsort(Base, Num, Width, Compare);
}

// FromAnsi: one character as a wide one. The name is invented.
TCHAR FromAnsi(BYTE In)
{
    return In;
}

// FromUnicode: one wide character as it is. The name is invented.
TCHAR FromUnicode(TCHAR In)
{
    return In;
}

// ToUnicode: one wide character as it is. The name is invented.
TCHAR ToUnicode(TCHAR In)
{
    return In;
}

// appToAnsi: a text that has one-byte characters already. The name repeats that of the wide function.
const ANSICHAR *appToAnsi(const ANSICHAR *Str)
{
    return Str;
}

// appFromUnicode: a wide text as it is. The name is that of the same function in Versus.
TCHAR *appFromUnicode(const TCHAR *Str)
{
    return (TCHAR *)Str;
}
