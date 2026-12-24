// ansi_strings.cpp -- text of one-byte characters: the engine's calls and the widening to UTF-16

#include "../../unreal_types.h"

extern "C" unsigned int __cdecl strlen(const char *Text);
extern "C" char *__cdecl strcpy(char *Dest, const char *Src);
#pragma intrinsic(strlen, strcpy)

// Length of an ANSI text without its terminator. The name is invented after appStrlen, the engine's wide form.
INT appStrlen(const ANSICHAR *Text)
{
    return strlen(Text);
}

// Copies an ANSI text with its terminator. The name is invented after appStrcpy, the engine's wide form.
ANSICHAR *appStrcpy(ANSICHAR *Dest, const ANSICHAR *Src)
{
    return strcpy(Dest, Src);
}

// Widens an ANSI text, terminator included, into Dest; a null text gives an empty one. The name is invented.
TCHAR *CopyAnsiToUnicode(TCHAR *Dest, const ANSICHAR *Src)
{
    if (Src) {
        INT Count = strlen(Src) + 1;
        for (INT i = 0; i < Count; i++)
            Dest[i] = Src[i];
    } else {
        Dest[0] = 0;
    }
    return Dest;
}

// Bytes that the widened copy of an ANSI text needs, terminator included. The name is invented.
INT GetAnsiToUnicodeSize(const ANSICHAR *Src)
{
    return Src ? (strlen(Src) + 1) * 2 : 2;
}
