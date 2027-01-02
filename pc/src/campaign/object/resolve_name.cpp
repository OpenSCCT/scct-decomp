// resolve_name.cpp -- names with points in them: the packages in front of an object
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "class.h"
#include "package.h"

// UObject::ResolveName (0x3dfa10): takes the packages off the front of a name with points in it. They must exist unless
// Create is set. A name that starts with ini: or usr: stands for the text of that entry in a file of settings.
UBOOL ResolveName(UObject *&Outer, const TCHAR *&Name, UBOOL Create, UBOOL Throw)
{
    UBOOL IsSystem = appStrnicmp(Name, L"ini:", 4) == 0;
    UBOOL IsUser = appStrnicmp(Name, L"usr:", 4) == 0;
    TCHAR Partial[256];
    if ((IsSystem || IsUser) && appStrlen(Name) < 1024 && appStrstr(Name, L".")) {
        appStrcpy(Partial, Name + 4);
        TCHAR *Key = Partial;
        while (appStrstr(Key, L"."))
            Key = (TCHAR *)appStrstr(Key, L".") + 1;
        Key[-1] = 0;
        TCHAR *Value = appStaticString1024();
        if (!GConfig->GetString(Partial, Key, Value, 1024, IsSystem ? L"System" : L"User")) {
            if (Throw)
                appThrowf(LocalizeError(L"ConfigNotFound", L"Core", 0), Name);
            return 0;
        }
        Name = Value;
    }
    while (appStrstr(Name, L".")) {
        appStrcpy(Partial, Name);
        *(TCHAR *)appStrstr(Partial, L".") = 0;
        if (Create) {
            Outer = UObject::CreatePackage(Outer, Partial);
        } else {
            UObject *Inner = FindObject<UPackage>(Outer, Partial);
            if (!Inner)
                Inner = FindObject<UObject>(Outer, Partial);
            if (!Inner)
                return 0;
            Outer = Inner;
        }
        Name = appStrstr(Name, L".") + 1;
    }
    return 1;
}
