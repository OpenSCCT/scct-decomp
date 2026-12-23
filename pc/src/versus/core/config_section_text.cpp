// config_section_text.cpp -- a configuration file as one text
#include "config_text_append.h"
#include "array_remove.h"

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

// Scaffolding for the link, not part of the units.
FString &GetText();
FConfigFile *GetFile();
void Escape(void *);
void Driver_fd50()
{
    Escape(&GMalloc);
    GetFile()->WriteToText(GetText());
}
