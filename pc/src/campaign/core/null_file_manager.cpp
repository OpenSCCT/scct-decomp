// null_file_manager.cpp -- the file manager in place until the program installs its own
//
// GFileManager points at the one object of this class when the program starts. Every request fails.
#include "file_manager.h"

// The class name is invented.
class FNullFileManager : public FFileManager {
public:
    // Fails: opens nothing.
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error) { return 0; }
    // Fails: opens nothing.
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error) { return 0; }
    virtual INT FileSize(const TCHAR *Filename) { return -1; }
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly) { return 0; }
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused)
    {
        return 0;
    }
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes)
    {
        return 0;
    }
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename) { return 0; }
    virtual INT VirtualSlot9(INT) { return 0; }
    virtual INT VirtualSlot10(INT, INT) { return 0; }
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree) { return 0; }
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree) { return 0; }
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories)
    {
        return TArray<FString>();
    }
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename) { return 0; }
    virtual FString GetDefaultDirectory() { return FString(L""); }
};

// The name is invented.
FNullFileManager GNullFileManager;      // 0x111c8bfc
