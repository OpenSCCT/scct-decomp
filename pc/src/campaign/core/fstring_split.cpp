// fstring_split.cpp -- FString::Split, which cuts a string in two
#include "containers.h"

// FAKEMATCH: the functions of the launcher that stand in front of this one and use strings. The compiler leaves
// Left, the assignment and the destructor of FString as calls once it has met them outside. The name is invented.
#pragma inline_depth(0)
FString CopyBeginning(const FString &Text, INT Count)
{
    FString Result(Text);
    Result = Text.Left(Count);
    return Result;
}
#pragma inline_depth()

// FString::Split: looks for a text in this string and gives what stands in front of it and behind it. The name is that
// of containers.h.
UBOOL FString::Split(const FString &InStr, FString *LeftPart, FString *RightPart, UBOOL bFromRight) const
{
    INT Position = this->InStr(*InStr, bFromRight);
    if (Position < 0)
        return 0;
    if (LeftPart)
        *LeftPart = Left(Position);
    if (RightPart)
        *RightPart = Mid(Position + InStr.Len());
    return 1;
}
