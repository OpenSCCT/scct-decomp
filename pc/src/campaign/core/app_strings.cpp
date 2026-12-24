// app_strings.cpp -- the C runtime's string functions under the engine's names
#include "app_strings.h"
#include <string.h>

// appStrlen: the number of characters before the closing zero (wcslen). The name comes from the Versus executable.
INT appStrlen(const TCHAR *Text)
{
    return wcslen(Text);
}

// appStrstr: the first place of Pattern in Text, or 0 (wcsstr)
const TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Pattern)
{
    return wcsstr(Text, Pattern);
}

// appStrcat: appends Src to Dest (wcscat)
TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src)
{
    return wcscat(Dest, Src);
}

// appStrcmp: the order of two texts (wcscmp)
INT appStrcmp(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// appStricmp: the order of two texts without regard to capitals (_wcsicmp)
INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// appStricmp: the same for a narrow text (_stricmp)
INT appStricmp(const ANSICHAR *A, const ANSICHAR *B)
{
    return _stricmp(A, B);
}

// appStrcpy: copies Src to Dest with its closing zero (wcscpy)
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src)
{
    return wcscpy(Dest, Src);
}
