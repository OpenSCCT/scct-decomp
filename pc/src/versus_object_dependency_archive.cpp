// versus_object_dependency_archive.cpp -- listing the objects that an object needs from elsewhere
#include "versus_object_archives.h"

// Texts that retail keeps in writable data.
extern const TCHAR ReferencesFormatText[];      // "   %s references:"
extern const TCHAR ReferenceFormatText[];       // "      %s"

extern const TCHAR FullNameClassFormat[];       // "%s "
extern const TCHAR FullNameNone[];              // "None"
extern TCHAR PathResult[];

// UObject::GetFullName, expanded in place here; its own copy is another unit.
inline const TCHAR *UObject::GetFullName(TCHAR *Text) const
{
    TCHAR *Result = Text ? Text : PathResult;
    if (this) {
        appSprintf(Result, FullNameClassFormat, GetClass()->GetName());
        GetPathName(0, Result + wcslen(Result));
    } else
        wcscpy(Result, FullNameNone);
    return Result;
}

// FDependencyArchive::operator<<
FArchive &FDependencyArchive::operator<<(UObject *&Object)
{
    if (Object && Object->GetOuter() != Package) {
        INT i;
        for (i = 0; i < Excluded.Num(); i++)
            if (Excluded(i) == Object->GetOuter())
                break;
        if (i == Excluded.Num()) {
            if (!bListed)
                Output.Logf(ReferencesFormatText, Object->GetFullName());
            Output.Logf(ReferenceFormatText, Object->GetFullName());
            bListed = 1;
        }
    }
    return *this;
}
