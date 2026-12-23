// string_in_str.h -- FString::InStr for the functions that have it in line
#ifndef VERSUS_CORE_STRING_IN_STR_H
#define VERSUS_CORE_STRING_IN_STR_H

#include "containers.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);

inline INT FString::InStr(const TCHAR *SubStr, UBOOL Right) const
{
    if (!Right) {
        const TCHAR *Found = wcsstr(**this, SubStr);
        return Found ? Found - **this : -1;
    }
    for (INT i = Len() - 1; i >= 0; i--) {
        INT j;
        for (j = 0; SubStr[j]; j++)
            if ((*this)(i + j) != SubStr[j])
                break;
        if (!SubStr[j])
            return i;
    }
    return -1;
}

#endif
