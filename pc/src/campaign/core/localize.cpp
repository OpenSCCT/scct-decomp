// localize.cpp -- texts of the usual sections of the .int files; Localize itself is in app_text.cpp
#include "app_text.h"

// LocalizeError: a text of the section Errors. The name is that of the same function in Versus.
const TCHAR *LocalizeError(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"Errors", Key, Package, LangExt, 0, 0);
}

// LocalizeProgress: a text of the section Progress. The name is that of the same function in Versus.
const TCHAR *LocalizeProgress(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"Progress", Key, Package, LangExt, 0, 0);
}

// LocalizeQuery: a text of the section Query. The name is that of the same function in Versus.
const TCHAR *LocalizeQuery(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"Query", Key, Package, LangExt, 0, 0);
}

// LocalizeGeneral: a text of the section General. The name is that of the same function in Versus.
const TCHAR *LocalizeGeneral(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"General", Key, Package, LangExt, 0, 0);
}

// Localize: the text of a key. The name is that of the same function in Versus.
const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt,
                      UBOOL Optional, UBOOL bPlatformFolder)
{
    return Localize(appFromAnsi(Section), appFromAnsi(Key), Package, LangExt, Optional, bPlatformFolder);
}

// LocalizeError: a text of the section Errors. The name is that of the same function in Versus.
const TCHAR *LocalizeError(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return LocalizeError(appFromAnsi(Key), Package, LangExt);
}

// LocalizeProgress: a text of the section Progress. The name is that of the same function in Versus.
const TCHAR *LocalizeProgress(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return LocalizeProgress(appFromAnsi(Key), Package, LangExt);
}

// LocalizeQuery: a text of the section Query. The name is that of the same function in Versus.
const TCHAR *LocalizeQuery(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return LocalizeQuery(appFromAnsi(Key), Package, LangExt);
}

// LocalizeGeneral: a text of the section General. The name is that of the same function in Versus.
const TCHAR *LocalizeGeneral(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return LocalizeGeneral(appFromAnsi(Key), Package, LangExt);
}
