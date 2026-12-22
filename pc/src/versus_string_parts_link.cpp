// versus_string_parts_link.cpp -- FString::Left, Mid and InStr, linked in as context
//
// The bodies follow the units versus-vd-f7d0, versus-vd-f820 and versus-vd-f890. Never a unit of
// its own; noinline stands for the callers this link does not have.
#include "versus_core_text.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
    unsigned int Count);

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

// FString::FString
__declspec(noinline) FString::FString(INT InCount, const TCHAR *InSrc)
{
    ArrayMax = ArrayNum = InCount ? InCount + 1 : 0;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appStrncpy(static_cast<TCHAR *>(Data), InSrc, InCount + 1);
}

// FString::Left
__declspec(noinline) FString FString::Left(INT Count) const
{
    return FString(Clamp(Count, 0, Len()), **this);
}

// FString::Mid
__declspec(noinline) FString FString::Mid(INT Start, INT Count) const
{
    DWORD End = Start + Count;
    Start = Clamp(DWORD(Start), DWORD(0), DWORD(Len()));
    End = Clamp(End, DWORD(Start), DWORD(Len()));
    return FString(End - Start, **this + Start);
}

// FString::InStr
__declspec(noinline) INT FString::InStr(const TCHAR *Find, UBOOL bRight) const
{
    if (!bRight) {
        const TCHAR *Found = wcsstr(**this, Find);
        return Found ? Found - **this : -1;
    }
    for (INT i = Len() - 1; i >= 0; i--) {
        INT j;
        for (j = 0; Find[j]; j++)
            if (static_cast<const TCHAR *>(Data)[i + j] != Find[j])
                break;
        if (!Find[j])
            return i;
    }
    return -1;
}
