// fstring_split.h -- the body of FString::Split, which some source files of the original saw
//
// The compiler then knows that it keeps no pointer to its arguments and holds the text of a temporary in a register.
// Proved for UInput::DirectAxis (0x137d60).
#ifndef CAMPAIGN_CORE_FSTRING_SPLIT_H
#define CAMPAIGN_CORE_FSTRING_SPLIT_H

#include "containers.h"

// FString::Split: cuts this string at the first or last copy of InStr into the part before it and the part behind it
inline UBOOL FString::Split(const FString &InStr, FString *LeftPart, FString *RightPart, UBOOL bFromRight) const
{
    INT Position = FString::InStr(*InStr, bFromRight);
    if (Position < 0) {
        return 0;
    }
    if (LeftPart) {
        *LeftPart = Left(Position);
    }
    if (RightPart) {
        *RightPart = Mid(Position + InStr.Len());
    }
    return 1;
}

#endif // CAMPAIGN_CORE_FSTRING_SPLIT_H
