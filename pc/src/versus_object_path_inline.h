// versus_object_path_inline.h -- UObject::GetPathName where the object loaders expand it inline
#ifndef VERSUS_OBJECT_PATH_INLINE_H
#define VERSUS_OBJECT_PATH_INLINE_H

#include "versus_core_objects.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern TCHAR PathSeparator[];           // "."
extern TCHAR PathNone[];                // "None"

// appStrcat
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }

// UObject::GetPathName
inline const TCHAR *UObject::GetPathName(UObject *StopOuter, TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this != StopOuter) {
        *Result = 0;
        if (Outer != StopOuter) {
            Outer->GetPathName(StopOuter, Result);
            appStrcat(Result, PathSeparator);
        }
        appStrcat(Result, GetName());
    } else
        appSprintf(Result, PathNone);
    return Result;
}

#endif // VERSUS_OBJECT_PATH_INLINE_H
