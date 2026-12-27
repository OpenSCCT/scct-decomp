// config_file_text.cpp -- FConfigFile as text: written to a string and saved to disk

#include "config_text_append.h"
#include "array_remove.h"
#include "file_manager.h"

// guess: appends every section and its values to a text
void FConfigFile::WriteToText(FString &Text)
{
    for (FConfigFile::TIterator It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]\r\n", *It.Key());
        for (FConfigSection::TIterator It2(It.Value()); It2; ++It2)
            Text += FString::Printf(L"%s=%s\r\n", *It2.Key(), *It2.Value());
        Text += FString::Printf(L"\r\n");
    }
}

UBOOL appSaveStringToFile(const FString &Text, const TCHAR *Filename, FFileManager *Manager);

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
            Text += FString::Printf(L"%s=%s%s%s%s", *It2.Key(), Quotes ? L"\"" : L"",
                                    *It2.Value(), Quotes ? L"\"" : L"", L"\r\n");
        Text += FString::Printf(L"\r\n");
    }
    return appSaveStringToFile(Text, Filename, GFileManager);
}

// Scaffolding for the link, not part of the units.
FString &GetText();
FConfigFile *GetFile();
void Escape(void *);
void Driver_fd50()
{
    Escape(&GMalloc);
    GetFile()->WriteToText(GetText());
}

const TCHAR *GetName();
UBOOL Driver_100e0() { return GetFile()->Write(GetName()); }
