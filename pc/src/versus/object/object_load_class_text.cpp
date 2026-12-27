// object_load_class_text.cpp -- loading a class by its path text

#include "objects.h"
#include "object_text_globals.h"

// UObject::StaticLoadClass
UClass *UObject::StaticLoadClass(UClass *BaseClass, UObject *InOuter, const TCHAR *InName,
                                 const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox)
{
    try {
        UClass *Class = (UClass *)StaticLoadObject(UClass::StaticClass(), InOuter, InName, Filename,
                                                   LoadFlags | LOAD_Throw, Sandbox);
        // The format has a third conversion that no argument supplies.
        if (Class && !Class->IsChildOf(BaseClass))
            appThrowf(L"%s is not a child class of %s.%s", Class->GetFullName(),
                      BaseClass->GetFullName());
        return Class;
    } catch (const TCHAR *Error) {
        SafeLoadError(LoadFlags, Error, Error);
        return 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LoadClass(UClass *C, UObject *O, const TCHAR *A, const TCHAR *F, UPackageMap *S)
{
    Escape(UObject::StaticLoadClass(C, O, A, F, 0, S));
    Escape(UObject::StaticLoadClass(UClass::StaticClass(), 0, A, 0, 2, 0));
}

// Never a unit of its own: units name it as ltcg_context so that the link can see that these
// helpers throw nothing. The bodies are those of the units recorded at 0xf4f0 and 0x15d90.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                                         const TCHAR *Format, char *Args);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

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
            wcscat(Result, L".");
        }
        wcscat(Result, GetName());
    } else
        appSprintf(Result, PathNone);
    return Result;
}

void Driver_ObjectPath(UObject *Object, TCHAR *Text)
{
    const TCHAR *(UObject::*Path)(UObject *, TCHAR *) const = &UObject::GetPathName;
    Escape(*(void **)&Path);
    INT (*Sprintf)(TCHAR *, const TCHAR *, ...) = &appSprintf;
    Escape((void *)Sprintf);
}
