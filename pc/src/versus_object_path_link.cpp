// versus_object_path_link.cpp -- formatting and path helpers, linked in as context
//
// Never a unit of its own: units name it as ltcg_context so that the link can see that these
// helpers throw nothing. The bodies are those of the units recorded at 0xf4f0 and 0x15d90.

#include "versus_core_objects.h"

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                                         const TCHAR *Format, char *Args);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

extern TCHAR PathSeparator[];           // "."
extern TCHAR PathNone[];                // "None"

// appSprintf
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...)
{
    return _vsnwprintf(Dest, 1024, Format, (char *)(&Format + 1));
}

// UObject::GetPathName
const TCHAR *UObject::GetPathName(UObject *StopOuter, TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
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

// Scaffolding for the link, not part of any unit.
void Escape(void *);
void Driver_ObjectPath(UObject *Object, TCHAR *Text)
{
    const TCHAR *(UObject::*Path)(UObject *, TCHAR *) const = &UObject::GetPathName;
    Escape(*(void **)&Path);
    INT (*Sprintf)(TCHAR *, const TCHAR *, ...) = &appSprintf;
    Escape((void *)Sprintf);
}
