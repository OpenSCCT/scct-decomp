// versus_uobject_path_name.cpp -- an object's path and full name as text
#include "versus_core_object.h"
#include "versus_object_globals.h"

TCHAR PathSeparator[] = L".";
TCHAR PathNone[] = L"None";
TCHAR FullNameClassFormat[] = L"%s ";
TCHAR FullNameNone[] = L"None";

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
        wcscat(Result, GetName());
    } else
        appSprintf(Result, PathNone);
    return Result;
}

// UObject::GetFullName
__declspec(noinline) const TCHAR *UObject::GetFullName(TCHAR *Text) const
{
    TCHAR *Result = Text ? Text : PathResult;
    if (this) {
        appSprintf(Result, FullNameClassFormat, GetClass()->GetName());
        GetPathName(0, Result + wcslen(Result));
    } else
        wcscpy(Result, FullNameNone);
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Value);
void Driver_FullName(UObject *Object, TCHAR *Text)
{
    Escape(Object->GetFullName(Text));
    Escape(Object[1].GetFullName(0));
}
