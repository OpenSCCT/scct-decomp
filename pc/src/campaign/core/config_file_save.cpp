// config_file_save.cpp -- how the settings of one .ini file are written
#include "compiled_out_check.h"
#include "config_cache_ini.h"

UBOOL appSaveStringToFile(const FString &Text, const TCHAR *Filename, FFileManager *FileManager = GFileManager);

// Puts the sections into a file if something was changed. The name is that of Versus. The assertions are inferred:
// with them the compiler leaves the destructors of the strings as calls, as retail has them.
UBOOL FConfigFile::Write(const TCHAR *Filename)
{
    if (!Dirty || NoSave)
        return 1;
    Dirty = 0;
    FString Text;
    for (TMapIterator<FString, FConfigSection> It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]\r\n", *It.Key());
        for (TMapIterator<FString, FString> ValueIt(It.Value()); ValueIt; ++ValueIt) {
            check(ValueIt);
            check(ValueIt);
            Text += FString::Printf(L"%s=%s\r\n", *ValueIt.Key(), *ValueIt.Value());
        }
        check(It);
        check(It);
        Text += FString::Printf(L"\r\n");
    }
    return appSaveStringToFile(Text, Filename);
}
