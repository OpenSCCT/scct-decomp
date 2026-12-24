// app_strings.h -- the engine's names for the C runtime's text functions
#ifndef CAMPAIGN_CORE_APP_STRINGS_H
#define CAMPAIGN_CORE_APP_STRINGS_H

#include "../../unreal_types.h"

INT appStrlen(const TCHAR *Text);                               // 0x3cadc0
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src);                    // 0x3cae50
TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count);    // 0x3cad70: always ends the text
TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src);                // 0x3cae10
INT appStrcmp(const TCHAR *A, const TCHAR *B);
INT appStricmp(const TCHAR *A, const TCHAR *B);
const TCHAR *appStrstr(const TCHAR *String, const TCHAR *Find);
INT appAtoi(const TCHAR *Str);
FLOAT appAtof(const TCHAR *Str);
INT appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);             // 0x3cb0d0
INT appGetVarArgs(TCHAR *Dest, INT Count, const TCHAR *&Fmt);
TCHAR *appFromAnsi(const ANSICHAR *Str);
TCHAR *appFromUnicode(const TCHAR *Str);
void appClipboardCopy(const TCHAR *Str);

// appToUpper: the capital form of a character of the Latin-1 range
inline TCHAR appToUpper(TCHAR Ch)
{
    return Ch >= 'a' && (Ch <= 'z' || Ch >= 0xe0) && Ch <= 0xfd ? Ch - ('a' - 'A') : Ch;
}

// Texts of one-byte characters. The names repeat those of the wide functions, apart from the last two.
INT appStrlen(const ANSICHAR *Text);                            // 0x3cadd0
ANSICHAR *appStrcpy(ANSICHAR *Dest, const ANSICHAR *Src);       // 0x3cae60
INT appStricmp(const ANSICHAR *A, const ANSICHAR *B);           // 0x3cae40
// Widens Src into Dest and returns Dest. The name is invented.
TCHAR *CopyAnsiToUnicode(TCHAR *Dest, const ANSICHAR *Src);     // 0x3ccde0
// Narrows Src into Dest and returns Dest. The name is invented.
ANSICHAR *CopyUnicodeToAnsi(ANSICHAR *Dest, const TCHAR *Src);  // 0x3cce20

extern DWORD GCRCTable[256];                                    // 0x11252b30

#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

// Formats an error. In this build it goes no further than the buffer of the last error.
void appThrowf(const TCHAR *Fmt, ...);                          // 0x3cb9d0

#define GET_VARARGS(Msg, Len, Fmt) appGetVarArgs(Msg, Len, Fmt)

extern TCHAR GTrue[];           // "True"
extern TCHAR GFalse[];          // "False"

#endif // CAMPAIGN_CORE_APP_STRINGS_H
