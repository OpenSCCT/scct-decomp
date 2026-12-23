// string_path_join.cpp -- FString::operator*, which joins two path parts
#include "../build.h"
#include "../../unreal_types.h"
#include "containers.h"

#ifndef TEXT
#define TEXT(s) L##s
#endif

inline FString &FString::operator*=(const TCHAR *Str)
{
    if (ArrayNum > 1 && (*this)(ArrayNum - 2) != '\\')
        *this += TEXT("\\");
    return *this += Str;
}

// FString::operator*: a copy of this string, a backslash if it lacks one, then Str.
FString FString::operator*(const TCHAR *Str) const
{
    return FString(*this) *= Str;
}

// FString::operator*: the same for a string.
FString FString::operator*(const FString &Str) const
{
    return operator*(*Str);
}

// Scaffolding for the link, not part of the units.
void Driver_4ab0(FString *Out, const FString &A, const FString &B)
{
    Out[0] += *(A * B);
    Out[1] += *(B * A);
}
