// localize_optional.cpp -- Localize
//
// core/localize.cpp -- look a text up in the localization files without a stand-in

#include "misc.h"
#include "core_globals.h"

extern TCHAR GLanguage[];

// Retail keeps each use of these texts in its own writable copy.
TCHAR LocalizeFilenameFormat[] = L"%s.%s";
TCHAR LocalizeDefaultLanguage[] = L"int";
TCHAR LocalizeLastLanguage[] = L"int";
TCHAR LocalizeFallbackLanguage[] = L"int";

// Localize
__declspec(noinline) const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key,
    const TCHAR *Package)
{
    if (!GIsStarted || !GConfig)
        return Key;
    const TCHAR *LangExt = LocalizeDefaultLanguage;
    for (;;) {
        TCHAR Filename[256];
        appSprintf(Filename, LocalizeFilenameFormat, Package, LangExt);
        const TCHAR *Result = GConfig->GetStr(Section, 0, Key, Filename);
        if (Result)
            return Result;
        if (!_wcsicmp(LangExt, LocalizeLastLanguage))
            return 0;
        LangExt = LocalizeFallbackLanguage;
    }
}

// Scaffolding for the link, not part of the units.
const TCHAR *Driver_Localize(const TCHAR *A, const TCHAR *B, const TCHAR *C)
{
    return Localize(A, B, C) == Localize(A + 1, B, C) ? A : B;
}
