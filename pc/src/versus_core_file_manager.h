// versus_core_file_manager.h -- FFileManager, the engine's way to files and folders
#ifndef VERSUS_CORE_FILE_MANAGER_H
#define VERSUS_CORE_FILE_MANAGER_H

#include "versus_core_output_device.h"

class FArchive;
class FCopyProgress;
class FString;
template<class T> class TArray;

// The virtual functions are in the order of the table of FFileManagerWindows at 0x10c0dd60, where
// Shutdown is empty and slot 9 returns 0.
class FFileManager {
public:
    virtual void Init(UBOOL Startup);
    virtual void Shutdown();
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, UBOOL Compressed = 0) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, UBOOL Compressed = 0) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists = 0,
        UBOOL EvenReadOnly = 0) = 0;
    virtual DWORD Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1,
        UBOOL EvenIfReadOnly = 0, UBOOL Attributes = 0, UBOOL Unknown = 0,
        FCopyProgress *Progress = 0) = 0;
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1,
        UBOOL EvenReadOnly = 0, UBOOL Attributes = 0) = 0;
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename) = 0;
    virtual INT VirtualSlot9(INT unk_0) = 0;
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree = 0) = 0;
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists = 0, UBOOL Tree = 0) = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename) = 0;
    virtual FString &GetDefaultDirectory(FString &Result) = 0;
};

extern FFileManager *GFileManager;

#endif // VERSUS_CORE_FILE_MANAGER_H
