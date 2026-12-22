// versus_object_set_language.cpp -- changes the language of the engine's texts

#include "versus_core_objects.h"

extern TCHAR GTrue[];
extern TCHAR GFalse[];
extern TCHAR LocalizeDefaultLanguage[];     // UObject::GLanguage by its use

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
