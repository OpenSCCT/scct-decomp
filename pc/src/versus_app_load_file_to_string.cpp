// versus_app_load_file_to_string.cpp -- read a text file, narrow or UTF-16, into a string
#include "versus_file_manager.h"

// A byte buffer of a given size. Retail keeps its destructor out of line.
class TByteArray : public FArray {
public:
    TByteArray(INT InNum)
    {
        ArrayMax = ArrayNum = InNum;
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax, L"Farray::protectedcstor");
    }
    ~TByteArray();
    BYTE &operator()(INT Index) { return static_cast<BYTE *>(Data)[Index]; }
};

inline void EmptyString(FString &Text)
{
    Text.ArrayNum = 0;
    if (Text.Data) {
        GMalloc->Free(Text.Data);
        Text.Data = 0;
        Text.ArrayMax = 0;
    }
}
inline TCHAR &CharOf(FString &Text, INT Index) { return static_cast<TCHAR *>(Text.Data)[Index]; }

// appLoadFileToString
__declspec(noinline) UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename,
    FFileManager *FileManager)
{
    FArchive *Reader = FileManager->CreateFileReader(Filename);
    if (!Reader)
        return 0;
    INT Size = Reader->TotalSize();
    TByteArray Bytes(Size + 2);
    Reader->Serialize(&Bytes(0), Size);
    UBOOL bSuccess = Reader->Close();
    delete Reader;
    Bytes(Size) = 0;
    Bytes(Size + 1) = 0;
    EmptyString(Result);
    INT i;
    if (Size >= 2 && !(Size & 1) && Bytes(0) == 0xff && Bytes(1) == 0xfe) {
        // Little-endian UTF-16.
        Result.Add(Size / sizeof(TCHAR), sizeof(TCHAR));
        for (i = 0; i < Result.Num() - 1; i++)
            CharOf(Result, i) = Bytes(i * 2 + 2) + Bytes(i * 2 + 3) * 256;
    } else if (Size >= 2 && !(Size & 1) && Bytes(0) == 0xfe && Bytes(1) == 0xff) {
        // Big-endian UTF-16.
        Result.Add(Size / sizeof(TCHAR), sizeof(TCHAR));
        for (i = 0; i < Result.Num() - 1; i++)
            CharOf(Result, i) = Bytes(i * 2 + 3) + Bytes(i * 2 + 2) * 256;
    } else {
        Result.Add(Size + 1, sizeof(TCHAR));
        for (i = 0; i < Result.Num() - 1; i++)
            CharOf(Result, i) = Bytes(i);
    }
    CharOf(Result, Result.Num() - 1) = 0;
    return bSuccess;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_Load(FString &Result, const TCHAR *Filename, FFileManager *Files)
{
    return appLoadFileToString(Result, Filename, Files)
        && appLoadFileToString((&Result)[1], Filename + 1, Files);
}
