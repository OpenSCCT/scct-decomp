// fstring_inline.h -- the bodies of four FString functions that some source files of the original saw
//
// They are too large to be copied into their callers. A file that sees them still differs: the compiler
// then knows that they keep no pointer to the string, and holds its data in a register across calls.
// Proved for script natives (0x3f5ec0, 0x3f6050) and menus (0x258b70). The file of the SCX materials calls the
// constructor where these bodies would be expanded (0x11a6b0, recorded with /Ob1).
#ifndef CAMPAIGN_CORE_FSTRING_INLINE_H
#define CAMPAIGN_CORE_FSTRING_INLINE_H

#include "containers.h"

// FString::FString: a copy of plain characters
inline FString::FString(const TCHAR *In) : TArray<TCHAR>(*In ? (appStrlen(In) + 1) : 0)
{
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

// FString::operator+=: adds a text at the end
inline FString &FString::operator+=(const TCHAR *Str)
{
    if (ArrayNum) {
        INT Index = ArrayNum - 1;
        Add(appStrlen(Str));
        appStrcpy(&(*this)(Index), Str);
    } else if (*Str) {
        Add(appStrlen(Str) + 1);
        appStrcpy(&(*this)(0), Str);
    }
    return *this;
}

// FString::operator+: this text and another one behind it
inline FString FString::operator+(const TCHAR *Str) const
{
    return FString(*this) += Str;
}
inline FString FString::operator+(const FString &Str) const
{
    return operator+(*Str);
}

#endif // CAMPAIGN_CORE_FSTRING_INLINE_H
