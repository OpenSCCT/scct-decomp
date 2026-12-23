// path_name_link.cpp -- UObject::GetPathName, linked in as context
//
// Its callers inline one level of it and call the rest. The function is a unit of
// object/uobject_path_name.cpp.
#include "../object/class_core.h"
#include "../classes/object_globals.h"

TCHAR PathSeparator[] = L".";
TCHAR PathNone[] = L"None";

// UObject::GetPathName
const TCHAR *UObject::GetPathName(UObject *StopOuter, TCHAR *Text) const
{
    TCHAR *Result = Text ? Text : PathResult;
    if (this != StopOuter) {
        *Result = 0;
        if (Outer != StopOuter) {
            Outer->GetPathName(StopOuter, Result);
            wcscat(Result, PathSeparator);
        }
        const TCHAR *OwnName = GetName();
        wcscat(Result, OwnName);
    } else
        appSprintf(Result, PathNone);
    return Result;
}
