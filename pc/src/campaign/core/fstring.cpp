// fstring.cpp -- FString: searching, copying in capitals and joining
#include "containers.h"

// FString::InStr: the position of the first or last copy of SubStr, or -1
INT FString::InStr(const TCHAR *SubStr, UBOOL Right) const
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

// FString::operator+=: adds a text at the end
FString &FString::operator+=(const TCHAR *Str)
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
FString FString::operator+(const TCHAR *Str) const
{
    return FString(*this) += Str;
}

// FString::operator+: this text and another one behind it
FString FString::operator+(const FString &Str) const
{
    return operator+(*Str);
}

// FString::Mid: Count characters from Start on
FString FString::Mid(INT Start, INT Count) const
{
    DWORD End = Start + Count;
    Start = Clamp((DWORD)Start, (DWORD)0, (DWORD)Len());
    End = Clamp((DWORD)End, (DWORD)Start, (DWORD)Len());
    return FString(End - Start, **this + Start);
}

// FString::operator*: the path of Str inside the folder this text names
FString FString::operator*(const TCHAR *Str) const
{
    return FString(*this) *= Str;
}

// FString::operator*=: adds a part of a path, behind a backslash unless one stands there already
FString &FString::operator*=(const TCHAR *Str)
{
    if (ArrayNum > 1 && (*this)(ArrayNum - 2) != '\\')
        *this += L"\\";
    return *this += Str;
}

// FString::operator*: the path of Str inside the folder this text names
FString FString::operator*(const FString &Str) const
{
    return operator*(*Str);
}
