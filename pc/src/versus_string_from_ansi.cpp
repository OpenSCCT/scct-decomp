// versus_string_from_ansi.cpp -- the constructor of a string from narrow text
#include "versus_ansi_fstring.h"

extern "C" {
void *__cdecl _alloca(unsigned int Size);
unsigned int __cdecl strlen(const char *Text);
__declspec(dllimport) INT __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD Flags,
    const ANSICHAR *Source, INT SourceLength, TCHAR *Dest, INT DestLength);
}
#pragma intrinsic(strlen)
void appMemcpy(void *Dest, const void *Source, INT Count);

// The engine's text conversion: a buffer on the caller's stack, filled by the system.
#define appAlloca(Size) (((Size) == 0) ? 0 : _alloca(((Size) + 7) & ~7))
inline INT winGetSizeUNICODE(const ANSICHAR *Source)
{
    return MultiByteToWideChar(0, 0, Source, -1, 0, 0);
}
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Source, INT Count)
{
    MultiByteToWideChar(0, 0, Source, -1, Dest, Count);
    return Dest;
}
#define ANSI_TO_TCHAR(Text) winToUNICODE( \
    (TCHAR *)appAlloca(winGetSizeUNICODE(Text) * sizeof(TCHAR)), Text, winGetSizeUNICODE(Text))

inline INT appStrlen(const ANSICHAR *Text) { return strlen(Text); }

// FString::FString: an empty text gives an empty string.
FString::FString(const ANSICHAR *In) : TArray<TCHAR>(*In ? appStrlen(In) + 1 : 0)
{
    if (ArrayNum)
        appMemcpy(&(*this)(0), ANSI_TO_TCHAR(In), ArrayNum * sizeof(TCHAR));
}
