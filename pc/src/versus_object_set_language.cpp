// versus_object_set_language.cpp -- changes the language of the engine's texts

#include "versus_core_objects.h"
#include "versus_localize_globals.h"

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src)
{
    return wcscpy(Dest, Src);
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// UObject::SetLanguage
void SetLanguage(const TCHAR *Language)
{
    if (appStricmp(Language, LocalizeDefaultLanguage) != 0) {
        appStrcpy(LocalizeDefaultLanguage, Language);
        appStrcpy(GTrue, L"True");
        appStrcpy(GFalse, L"False");
        for (FObjectIterator It; It; ++It)
            It->LanguageChange();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SetLanguage(const TCHAR *Language)
{
    SetLanguage(Language);
    SetLanguage(Language + 1);
}
