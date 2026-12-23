// versus_config_file_write.cpp -- writing a configuration file back to disk
#include "versus_config_text.h"
#include "versus_core_file_manager.h"

class FFileManager;

UBOOL appSaveStringToFile(const FString &Text, const TCHAR *Filename, FFileManager *Manager);

// FAKEMATCH: the original is FString::operator+=. Retail expands it at the second and third append
// and calls it at the first; this build would treat all three alike.
__forceinline void AppendExpanded(FString &Text, const FString &Other)
{
    const TCHAR *Str = *Other;
    if (*Str) {
        if (Text.Num()) {
            INT Index = Text.Num() - 1;
            Text.Add(appStrlen(Str));
            appStrcpy(&Text(Index), Str);
        } else {
            Text.Add(appStrlen(Str) + 1);
            appStrcpy(&Text(0), Str);
        }
    }
}

// FConfigFile::Write: writes every section and its values when something changed.
UBOOL FConfigFile::Write(const TCHAR *Filename)
{
    if (!Dirty || NoSave)
        return 1;
    Dirty = 0;
    FString Text;
    for (TIterator It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]%s", *It.Key(), L"\r\n");
        for (FConfigSection::TIterator It2(It.Value()); It2; ++It2)
            AppendExpanded(Text, FString::Printf(L"%s=%s%s%s%s", *It2.Key(), Quotes ? L"\"" : L"",
                                                 *It2.Value(), Quotes ? L"\"" : L"",
                                                 L"\r\n"));
        AppendExpanded(Text, FString::Printf(L"\r\n"));
    }
    return appSaveStringToFile(Text, Filename, GFileManager);
}

// Scaffolding for the link, not part of the unit.
FConfigFile *GetFile();
const TCHAR *GetName();
UBOOL Driver_100e0() { return GetFile()->Write(GetName()); }
