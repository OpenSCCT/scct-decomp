// config_file_save.cpp -- how the settings of one .ini file are written
#include "config_file_save_views.h"

// Puts the sections into a file if something was changed. The name is that of Versus.
UBOOL FConfigFile::Write(const TCHAR *Filename)
{
    if (!Dirty || NoSave)
        return 1;
    Dirty = 0;
    FString Text;
    for (TMapIterator<FString, FConfigSection> It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]\r\n", *It.Key());
        for (TMapIterator<FString, FString> ValueIt(It.Value()); ValueIt; ++ValueIt)
            Text += FString::Printf(L"%s=%s\r\n", *ValueIt.Key(), *ValueIt.Value());
        Text += FString::Printf(L"\r\n");
    }
    return appSaveStringToFile(Text, Filename);
}
