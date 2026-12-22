// versus_object_resolve_name_text.cpp -- resolving the packages in an object's path text
//
// A path that starts with "ini:" or "usr:" names a configuration key whose value is the path.

#include "versus_core_objects.h"

// UObject::ResolveName
UBOOL UObject::ResolveName(UObject *&InPackage, const TCHAR *InName, TCHAR *OutName, UBOOL Create,
                           UBOOL Throw)
{
    TCHAR PartialName[256];
    UBOOL IsIni = _wcsnicmp(InName, L"ini:", 4) == 0;
    UBOOL IsUser = _wcsnicmp(InName, L"usr:", 4) == 0;
    if ((IsIni || IsUser) && (INT)wcslen(InName) < 1024 && wcsstr(InName, L".")) {
        // Split "Section.Key" at its last dot.
        wcsncpy(PartialName, InName + 4, 256);
        PartialName[255] = 0;
        TCHAR *Key = PartialName;
        while (wcsstr(Key, L"."))
            Key = wcsstr(Key, L".") + 1;
        Key[-1] = 0;
        const TCHAR *Value = GConfig->GetStr(PartialName, 0, Key, IsIni ? L"System" : L"User");
        if (!Value) {
            if (Throw)
                appThrowf(L"Can't find '%s' in configuration file", InName);
            return 0;
        }
        wcscpy(OutName, Value);
    } else
        wcscpy(OutName, InName);

    while (wcsstr(OutName, L".")) {
        wcsncpy(PartialName, OutName, 256);
        PartialName[255] = 0;
        *wcsstr(PartialName, L".") = 0;
        if (Create)
            InPackage = CreatePackage(InPackage, PartialName);
        else {
            UObject *Found = FindObject<UPackage>(InPackage, PartialName);
            if (!Found) {
                Found = FindObject<UObject>(InPackage, PartialName);
                if (!Found)
                    return 0;
            }
            InPackage = Found;
        }
        wcsncpy(PartialName, OutName, 256);
        PartialName[255] = 0;
        wcscpy(OutName, wcsstr(PartialName, L".") + 1);
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ResolveName(UObject *O, const TCHAR *A, TCHAR *B)
{
    UBOOL (*Resolve)(UObject *&, const TCHAR *, TCHAR *, UBOOL, UBOOL) = &UObject::ResolveName;
    Escape((void *)Resolve);
}
