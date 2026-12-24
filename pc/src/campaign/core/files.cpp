// files.cpp -- whole files in memory, and the names of files that the engine makes up
#include "app_text.h"
#include "config_cache.h"
#include "files.h"

// appIsFileWritable: whether a file can be opened to add to it. The name is invented.
UBOOL appIsFileWritable(const TCHAR *Filename)
{
    FArchive *File = GFileManager->CreateFileWriter(Filename, FILEWRITE_NoError, GNull);
    if (File) {
        delete File;
        return 1;
    }
    return 0;
}

// GetDefaultUserIni: the settings that a new user starts with, by the layout of the keyboard. The name is invented.
const TCHAR *GetDefaultUserIni()
{
    TCHAR Keyboard[256];
    if (GConfig && GConfig->GetString(L"Localization", L"Keyboard", Keyboard, 256, L"Settings.ini")
        && appStricmp(L"Azerty", Keyboard) == 0)
        return L"SplinterCell3DefaultUser_azerty.ini";
    return L"SplinterCell3DefaultUser.ini";
}

// appCreateTempFilename: a name in Path that no file has. The name is that of the same function in Versus.
void appCreateTempFilename(const TCHAR *Path, TCHAR *Result)
{
    static INT Unique = 0;
    do
        appSprintf(Result, L"%s%04X.tmp", Path, Unique++);
    while (GFileManager->FileSize(Result) > 0);
}

// appSaveArrayToFile: writes bytes into a file. The name is that of the same function in Versus.
UBOOL appSaveArrayToFile(const TArray<BYTE> &Array, const TCHAR *Filename, FFileManager *FileManager)
{
    FArchive *File = FileManager->CreateFileWriter(Filename, 0, GNull);
    if (!File)
        return 0;
    File->Serialize(const_cast<BYTE *>(&Array(0)), Array.Num());
    delete File;
    return 1;
}

// appLoadFileToArray: reads a file. The name is that of the same function in Versus.
UBOOL appLoadFileToArray(TArray<BYTE> &Result, const TCHAR *Filename, FFileManager *FileManager)
{
    FArchive *File = FileManager->CreateFileReader(Filename, 0, GNull);
    if (!File)
        return 0;
    Result.Empty(File->TotalSize());
    Result.Add(File->TotalSize());
    File->Serialize(&Result(0), Result.Num());
    UBOOL Success = File->Close();
    delete File;
    return Success;
}
