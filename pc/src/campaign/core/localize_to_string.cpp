// localize_to_string.cpp -- the texts of the .int files for a string that has no fixed size
#include "app_text.h"
#include "config_cache.h"
#include "containers.h"
#include "../object/object.h"

// Whether the program has come far enough to read its settings. The name is that of the same variable in Versus.
extern UBOOL GIsStarted;

// Localize (0x3cee70): the text of a key in the .int files of a language, or in those of the language "int". A LangExt of 0
// stands for the language that is set. The form for FString has the texts and the steps of the one for a buffer.
void Localize(const TCHAR *Section, const TCHAR *Key, FString &Result, const TCHAR *Package, const TCHAR *LangExt,
              UBOOL Optional, UBOOL bPlatformFolder)
{
    Result.Empty();
    if (!GIsStarted || !GConfig) {
        Result = Key;
        return;
    }
    if (!LangExt)
        LangExt = UObject::GetLanguage();
    TCHAR Filename[256];
TryAgain:
    if (bPlatformFolder == 1)
        appSprintf(Filename, L"..\\%sSystem\\%s.%s", appDataFolder(), Package, LangExt);
    else
        appSprintf(Filename, L"%s.%s", Package, LangExt);
    if (!GConfig->GetString(Section, Key, Result, Filename)) {
        if (appStricmp(LangExt, L"int") != 0) {
            LangExt = L"int";
            goto TryAgain;
        }
        if (!Optional)
            Result = FString::Printf(L"<?%s?%s.%s.%s?>", LangExt, Package, Section, Key);
    }
}
