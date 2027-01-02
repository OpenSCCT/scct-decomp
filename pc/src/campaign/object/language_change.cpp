// language_change.cpp -- another language for the texts of the program
#include "../core/app_strings.h"
#include "class.h"
#include "object_iterator.h"

extern TCHAR GLanguage[64];             // 0x111c8dc8: "int" by default

// UObject::SetLanguage (0x3d9c10): tells every object when the language really changes. The name is invented, the
// counterpart is GetLanguage at 0x3d7250.
void SetObjectLanguage(const TCHAR *LanguageExt)
{
    if (appStricmp(LanguageExt, GLanguage) != 0) {
        appStrcpy(GLanguage, LanguageExt);
        for (TObjectIterator<UObject> It; It; ++It)
            It->LanguageChange();
    }
}
