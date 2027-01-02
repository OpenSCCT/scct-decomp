// packed_name.cpp -- how the names under which files are packed behind another one are compared. All names here are
// invented.
#include "../../unreal_types.h"

TCHAR appToUpper(TCHAR Ch);                                 // 0x13c0, a call in this file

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
