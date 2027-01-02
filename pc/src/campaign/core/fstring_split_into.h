// fstring_split_into.h -- the bodies of FString::SplitInto and what it uses, which some source
// files saw
//
// The compiler then knows that they keep no pointer to their arguments. Proved for the settings
// that UnrealEd.ini keeps for building a level (0x210fc0).
#ifndef CAMPAIGN_CORE_FSTRING_SPLIT_INTO_H
#define CAMPAIGN_CORE_FSTRING_SPLIT_INTO_H

#include "app_strings.h"
#include "containers.h"

// FString::InStr: the position of the first or last copy of SubStr, or -1
inline INT FString::InStr(const TCHAR *SubStr, UBOOL Right) const
{
    if (!Right) {
        const TCHAR *Found = appStrstr(**this, SubStr);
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

// FString::Mid: the text from Start on, not more than Count characters
inline FString FString::Mid(INT Start, INT Count) const
{
    DWORD End = Start + Count;
    Start = Clamp((DWORD)Start, (DWORD)0, (DWORD)Len());
    End = Clamp(End, (DWORD)Start, (DWORD)Len());
    return FString(End - Start, **this + Start);
}

// FString::SplitInto: cuts the text at every separator and adds the parts to an array. A separator
// in front of the text or behind another one ends the work. What is left is the last part.
inline void FString::SplitInto(const TCHAR *Separator, TArray<FString> *Parts) const
{
    FString Rest(*this);
    INT Position = Rest.InStr(Separator);
    while (Position > 0) {
        new(*Parts) FString(Rest.Left(Position));
        Rest = Rest.Mid(Position + 1, Rest.Len());
        Position = Rest.InStr(Separator);
    }
    new(*Parts) FString(Rest);
}

#endif // CAMPAIGN_CORE_FSTRING_SPLIT_INTO_H
