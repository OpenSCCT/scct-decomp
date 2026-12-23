// fstring_split.cpp -- cut a string in two at a separator
#include "text.h"
#include "array_destroy.h"

// FString::Split
UBOOL FString::Split(const FString &Separator, FString *LeftPart, FString *RightPart,
    UBOOL bRight) const
{
    INT Position = InStr(*Separator, bRight);
    if (Position < 0)
        return 0;
    if (LeftPart)
        *LeftPart = Left(Position);
    if (RightPart)
        *RightPart = Mid(Position + Separator.Len());
    return 1;
}

// Scaffolding for the link, not part of the units.
void Driver_Split(FString &A, FString &B, FString *C, FString *D)
{
    A.Split(B, C, D, 0);
    A.Split(B, C, D, 1);
    B.Split(A, D, C, 1);
}
