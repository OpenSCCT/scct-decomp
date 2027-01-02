// ansi_inline.h -- the bodies of the functions that make one-byte texts, for the files that expand them
// VIEW: part of platform_windows.h, where the two are calls
#ifndef CAMPAIGN_CORE_ANSI_INLINE_H
#define CAMPAIGN_CORE_ANSI_INLINE_H

#include <string.h>
#include "app_memory.h"
#include "app_strings.h"

extern UBOOL GUnicodeOS;        // 0x112327f8: Windows takes wide characters

// winGetSizeANSI (0x3d0d50): the bytes that a text takes in the characters of Windows, its end included
inline INT winGetSizeANSI(const TCHAR *Str)
{
    if (Str)
        return wcslen(Str) + 1;
    return 1;
}

// winToANSI (0x3d0d10): the same text in one-byte characters
inline ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Src, INT Count)
{
    if (Src) {
        for (INT i = 0; i < Count; i++)
            Dest[i] = (ANSICHAR)Src[i];
        return Dest;
    }
    *Dest = 0;
    return Dest;
}

// A text for the functions of Windows that end in A, on the stack of the calling function.
#define TCHAR_TO_ANSI(Str) winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(Str)), Str, winGetSizeANSI(Str))
#define TCHAR_CALL_OS(FuncW, FuncA) (GUnicodeOS ? (FuncW) : (FuncA))

#endif // CAMPAIGN_CORE_ANSI_INLINE_H
