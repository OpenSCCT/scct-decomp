// text_files.cpp -- reading a text file into a string and writing a string to a file
#include "containers.h"
#include "file_manager.h"

#define UNICODE_MARK 0xfeff             // the first character of a file of 16-bit characters

// A character of the one-byte file that stands for Ch. The name is invented.
inline ANSICHAR ToAnsi(TCHAR Ch) { return Ch < 0x100 ? Ch : 0x7f; }
// A byte of a file as a character. The name is invented.
inline TCHAR FromAnsi(ANSICHAR Ch) { return (BYTE)Ch; }

// appLoadFileToString (0x3cefd0): reads a text file of bytes, or of 16-bit characters in either byte order. The name is
// that of Versus.
UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename, FFileManager *FileManager)
{
    FArchive *Reader = FileManager->CreateFileReader(Filename);
    if (!Reader)
        return 0;
    INT Size = Reader->TotalSize();
    TArray<ANSICHAR> Bytes(Size + 2);
    Reader->Serialize(&Bytes(0), Size);
    UBOOL bSuccess = Reader->Close();
    delete Reader;
    Bytes(Size) = 0;
    Bytes(Size + 1) = 0;
    Result.Empty();
    INT i;
    if (Size >= 2 && !(Size & 1) && (BYTE)Bytes(0) == 0xff && (BYTE)Bytes(1) == 0xfe) {
        // The low byte comes first.
        Result.Add(Size / sizeof(TCHAR));
        for (i = 0; i < Result.Num() - 1; i++)
            Result(i) = FromAnsi(Bytes(i * 2 + 2)) + FromAnsi(Bytes(i * 2 + 3)) * 256;
    } else if (Size >= 2 && !(Size & 1) && (BYTE)Bytes(0) == 0xfe && (BYTE)Bytes(1) == 0xff) {
        // The high byte comes first.
        Result.Add(Size / sizeof(TCHAR));
        for (i = 0; i < Result.Num() - 1; i++)
            Result(i) = FromAnsi(Bytes(i * 2 + 3)) + FromAnsi(Bytes(i * 2 + 2)) * 256;
    } else {
        Result.Add(Size + 1);
        for (i = 0; i < Result.Num() - 1; i++)
            Result(i) = FromAnsi(Bytes(i));
    }
    Result.Last() = 0;
    return bSuccess;
}

// appSaveStringToFile (0x3cf1a0): writes a text in bytes, or in 16-bit characters when it holds one that no byte stands
// for. The name is that of Versus.
UBOOL appSaveStringToFile(const FString &String, const TCHAR *Filename, FFileManager *FileManager)
{
    if (!String.Len())
        return 0;
    FArchive *Writer = FileManager->CreateFileWriter(Filename, FILEWRITE_EvenIfReadOnly);
    if (!Writer)
        return 0;
    UBOOL bUnicode = 0;
    INT i;
    for (i = 0; i < String.Len(); i++) {
        if ((*String)[i] != FromAnsi(ToAnsi((*String)[i]))) {
            _WORD Mark = UNICODE_MARK;
            Writer->Serialize(&Mark, sizeof(Mark));
            bUnicode = 1;
            break;
        }
    }
    if (!bUnicode) {
        TArray<ANSICHAR> Bytes(String.Len());
        for (INT i = 0; i < String.Len(); i++)
            Bytes(i) = ToAnsi((*String)[i]);
        Writer->Serialize(&Bytes(0), String.Len());
    } else
        Writer->Serialize((void *)*String, String.Len() * sizeof(TCHAR));
    delete Writer;
    return 1;
}
