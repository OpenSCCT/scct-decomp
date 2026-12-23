// versus_windows_file_manager.h -- the file managers behind GFileManager: the part that any system
// can share, and the Windows one. The virtual functions follow the table at 0x10c0dd60.
#ifndef VERSUS_WINDOWS_FILE_MANAGER_H
#define VERSUS_WINDOWS_FILE_MANAGER_H

#include "versus_core_file_manager.h"

class FFileManagerGeneric : public FFileManager {
public:
    virtual DWORD Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1,
        UBOOL EvenIfReadOnly = 0, UBOOL Attributes = 0, UBOOL Unknown = 0,
        FCopyProgress *Progress = 0);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree = 0);                 // RVA 0x9160
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists = 0,
        UBOOL Tree = 0);                                                            // RVA 0x9210

    // Whether a path names a drive, a network share or a root.
    UBOOL IsDrive(const TCHAR *Path);
};

class FFileManagerWindows : public FFileManagerGeneric {
public:
    FFileManagerWindows() {}

    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, UBOOL Compressed = 0);
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, UBOOL Compressed = 0);
    virtual INT FileSize(const TCHAR *Filename);
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists = 0, UBOOL EvenReadOnly = 0);
    virtual DWORD Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1,
        UBOOL EvenIfReadOnly = 0, UBOOL Attributes = 0, UBOOL Unknown = 0,
        FCopyProgress *Progress = 0);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1,
        UBOOL EvenReadOnly = 0, UBOOL Attributes = 0);
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename);
    virtual INT VirtualSlot9(INT unk_0);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree = 0);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists = 0, UBOOL Tree = 0);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename);
    virtual FString &GetDefaultDirectory(FString &Result);
};

#endif
