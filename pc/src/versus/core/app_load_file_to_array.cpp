// app_load_file_to_array.cpp -- read a whole file into a byte array
#include "misc.h"
#include "archive.h"
#include "file_manager.h"
#include "array_empty.h"


// appLoadFileToArray
__declspec(noinline) UBOOL appLoadFileToArray(TArray<BYTE> &Result, const TCHAR *Filename,
    FFileManager *FileManager)
{
    FArchive *Reader = FileManager->CreateFileReader(Filename);
    if (!Reader)
        return 0;
    Result.Empty();
    Result.Add(Reader->TotalSize());
    Reader->Serialize(&Result(0), Result.Num());
    UBOOL bSuccess = Reader->Close();
    delete Reader;
    return bSuccess;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_Load(TArray<BYTE> &Result, const TCHAR *Filename, FFileManager *FileManager)
{
    return appLoadFileToArray(Result, Filename, FileManager)
        && appLoadFileToArray(Result, Filename + 1, FileManager);
}
