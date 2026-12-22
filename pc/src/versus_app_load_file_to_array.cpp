// versus_app_load_file_to_array.cpp -- read a whole file into a byte array
#include "versus_core_misc.h"

// FArray::Empty, whose out-of-line copy is recorded elsewhere; the linker inlines it here.
inline void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

class FArchive {
public:
    virtual ~FArchive() = 0;
    virtual void Serialize(void *Data, INT Num) = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual INT TotalSize() = 0;
    virtual void Virtual12() = 0;
    virtual void Virtual13() = 0;
    virtual void Virtual14() = 0;
    virtual void Virtual15() = 0;
    virtual void Virtual16() = 0;
    virtual void Virtual17() = 0;
    virtual void Virtual18() = 0;
    virtual void Virtual19() = 0;
    virtual UBOOL Close() = 0;
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
};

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
