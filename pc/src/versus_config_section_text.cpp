// versus_config_section_text.cpp -- a configuration file as one text
#include "versus_config_text_append.h"

// guess: appends every section and its values to a text
// FAKEMATCH: the original's reason for these expansions is not known. The checks here emit nothing,
// their tests are invented, and they stand where they make the link expand the calls retail does.
void FConfigFile::WriteToText(FString &Text)
{
    check(Text.Num() >= 0);
    check(Pairs.Num() >= 0);
    for (FConfigFile::TIterator It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]\r\n", *It.Key());
        for (FConfigSection::TIterator It2(It.Value()); It2; ++It2)
            Text += FString::Printf(L"%s=%s\r\n", *It2.Key(), *It2.Value());
        Text += FString::Printf(LineTerminator);
    }
}

// Scaffolding for the link, not part of the unit.
FString &GetText();
FConfigFile *GetFile();
void Escape(void *);
void Driver_fd50()
{
    Escape(&GMalloc);
    GetFile()->WriteToText(GetText());
}
