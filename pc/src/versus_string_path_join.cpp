// versus_string_path_join.cpp -- FString::operator*, which joins two path parts
#include "versus_build.h"
#include "unreal_types.h"

#ifndef TEXT
#define TEXT(s) L##s
#endif

class FString {
public:
    FString(const FString &Other);
    ~FString();
    FString &operator+=(const TCHAR *Str);
    FString &operator*=(const TCHAR *Str)
    {
        if (ArrayNum > 1 && Data[ArrayNum - 2] != '\\')
            *this += TEXT("\\");
        return *this += Str;
    }
    FString operator*(const TCHAR *Str) const;
    FString operator*(const FString &Str) const;

    const TCHAR *operator*() const { return ArrayNum ? Data : TEXT(""); }

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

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

// Scaffolding for the link, not part of the unit.
void Driver_4ab0(FString *Out, const FString &A, const FString &B)
{
    Out[0] += *(A * B);
    Out[1] += *(B * A);
}
