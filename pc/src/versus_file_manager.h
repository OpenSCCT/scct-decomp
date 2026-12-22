// versus_file_manager.h -- the engine's archive and file manager interfaces
#ifndef VERSUS_FILE_MANAGER_H
#define VERSUS_FILE_MANAGER_H

#include "versus_core_misc.h"

class FArchive {
public:
    virtual ~FArchive() = 0;
    virtual void Serialize(void *Data, INT Num) = 0;
    virtual void SerializeBits(void *Data, INT NumBits) = 0;
    virtual void SerializeInt(DWORD &Value, DWORD Max) = 0;
    virtual void Virtual4() = 0;
    virtual void CountBytes(DWORD Num, DWORD Max) = 0;
    virtual FArchive &operator<<(FName &Name) = 0;
    virtual FArchive &operator<<(class UObject *&Object) = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual INT Tell() = 0;
    virtual INT TotalSize() = 0;
    virtual void Virtual12() = 0;
    virtual void Seek(INT Position) = 0;
    virtual void Virtual14() = 0;
    virtual void Virtual15() = 0;
    virtual void Virtual16() = 0;
    virtual void Virtual17() = 0;
    virtual void Virtual18() = 0;
    virtual void Virtual19() = 0;
    virtual UBOOL Close() = 0;
    virtual void Virtual21() = 0;

    INT Ver() const { return ArVer; }
    INT NetVer() const { return ArNetVer; }
    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsSaving() const { return ArIsSaving; }
    FArchive &ByteOrderSerialize(void *Data, INT Num)
    {
        Serialize(Data, Num);
        return *this;
    }

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34;
    INT ArMaxSerializeSize;
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
};

#endif
