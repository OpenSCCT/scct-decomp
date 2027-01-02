// packed_name.cpp -- the names under which files are packed behind another one, and how they are compared. All names here are invented.
#include "../../unreal_types.h"

TCHAR appToUpper(TCHAR Ch);                                 // 0x13c0, a call in this file

// A string whose functions are all calls in this file.
// VIEW: part of FString, to be joined with containers.h
class FString {
public:
    FString(const TCHAR *In);                               // 0xba00
    FString(const FString &Other);                          // 0xb9a0
    ~FString();                                             // 0xba70
    FString &operator*=(const TCHAR *Str);                  // 0x1c190
    FString operator*(const TCHAR *Str) const { return FString(*this) *= Str; }

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// NormalizePackedName (0x3d0120): a name without the step out of the folder of the program, or with that folder in front
FString NormalizePackedName(const TCHAR *Name)
{
    return Name[0] == '.' && Name[1] == '.' && (Name[2] == '\\' || Name[2] == '/')
        ? FString(Name + 3)
        : FString(L"System") * Name;
}

// NormalizePackedCharacter: capital letters and slashes, so that the forms of a name compare equal
inline TCHAR NormalizePackedCharacter(TCHAR Ch)
{
    return Ch == '\\' ? '/' : appToUpper(Ch);
}

// MatchPackedName (0x3d0080): whether a name fits a pattern with stars. Case and the kind of slash make no difference.
UBOOL MatchPackedName(const TCHAR *Pattern, const TCHAR *Name)
{
    TCHAR Ch;
    while ((Ch = *Pattern) != '*') {
        if (NormalizePackedCharacter(*Name) != NormalizePackedCharacter(Ch))
            return 0;
        if (!Ch)
            return 1;
        Pattern++;
        Name++;
    }
    do {
        if (MatchPackedName(Pattern + 1, Name))
            return 1;
    } while (*Name++);
    return 0;
}
