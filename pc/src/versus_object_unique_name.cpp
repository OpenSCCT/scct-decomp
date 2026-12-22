// versus_object_unique_name.cpp -- a name for an object that was given none

#include "versus_core_objects.h"

enum { NAME_SIZE = 64 };

// The engine's names for the C runtime's string functions, inline in retail.
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}
inline UBOOL appIsDigit(TCHAR Char) { return Char >= '0' && Char <= '9'; }

extern INT GUniqueNameCount;    // name invented; at 0x10c92588

// MakeUniqueObjectName, name invented; the object's owner is not looked at
FName MakeUniqueObjectName(UObject *Outer, UClass *Class)
{
    // The class's name without the digits at its end.
    TCHAR BaseName[NAME_SIZE];
    TCHAR UniqueName[NAME_SIZE];
    TCHAR Suffix[NAME_SIZE];
    appStrcpy(BaseName, Class->GetName());
    TCHAR *End = BaseName + appStrlen(BaseName);
    while (End > BaseName && appIsDigit(End[-1]))
        End--;
    *End = 0;

    // A number that no other object got goes in front.
    appSprintf(UniqueName, L"%i_", GUniqueNameCount++);
    appStrncpy(Suffix, BaseName, NAME_SIZE - 1 - appStrlen(UniqueName));
    appStrcat(UniqueName, Suffix);
    FName Name(UniqueName);
    return Name;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_MakeUniqueObjectName(UClass *Class)
{
    FName Name = MakeUniqueObjectName(Class->GetOuter(), Class);
    Escape(&Name);
}
