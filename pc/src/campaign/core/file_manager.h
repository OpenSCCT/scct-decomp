// file_manager.h -- FFileManager, the way to every file, and the part of it that any system can share
//
// The virtual functions are in the order of the table at 0x110b79e0. Those that do nothing here keep a slot number:
// no code of the program that has been read says what they are for.
#ifndef CAMPAIGN_CORE_FILE_MANAGER_H
#define CAMPAIGN_CORE_FILE_MANAGER_H

#include "archive.h"
#include "containers.h"
#include "output_device.h"

// How a file is opened for writing. The names of the first two repeat those of Versus, the last is invented.
enum {
    FILEWRITE_NoReplaceExisting = 0x02,
    FILEWRITE_EvenIfReadOnly = 0x04,
    FILEWRITE_NoError = 0x10
};

// Hears how much of a file has been copied, from 0 to 1. The name is invented.
typedef void (*FileCopyProgress)(FLOAT Fraction);

class FFileManager {
public:
    virtual void Init(UBOOL Startup) {}
    virtual void Shutdown() {}
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0, FOutputDevice *Error = GNull) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0, FOutputDevice *Error = GNull) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists = 0, UBOOL EvenReadOnly = 0) = 0;
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1, UBOOL EvenIfReadOnly = 0,
                       UBOOL Attributes = 0, FileCopyProgress Progress = 0, INT Unused = 0) = 0;
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace = 1, UBOOL EvenIfReadOnly = 0,
                       UBOOL Attributes = 0) = 0;
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename) = 0;
    virtual INT VirtualSlot9(INT) = 0;
    virtual INT VirtualSlot10(INT, INT) = 0;
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree = 0) = 0;
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists = 0, UBOOL Tree = 0) = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename) = 0;
    virtual FString GetDefaultDirectory() = 0;
    virtual void VirtualSlot16(INT) {}
    virtual INT VirtualSlot17(INT) { return 0; }
    virtual FString VirtualSlot18(const TCHAR *Text, INT, INT) { return FString(Text); }
    // The name is invented.
    virtual UBOOL FileExists(const TCHAR *Filename, INT) { return FileSize(Filename) >= 0; }
    virtual INT VirtualSlot20(INT, INT) { return 0; }
    virtual INT VirtualSlot21(INT, INT, INT) { return 0; }
    virtual INT VirtualSlot22(INT, INT) { return 0; }
    virtual INT VirtualSlot23(INT) { return 0; }
    virtual INT VirtualSlot24(INT, INT) { return 0; }
    virtual INT VirtualSlot25(INT, INT) { return 0; }
    virtual INT VirtualSlot26(INT) { return 0; }
    virtual INT VirtualSlot27(INT, INT, INT) { return 0; }
    virtual INT VirtualSlot28(INT, INT) { return 0; }
    virtual INT VirtualSlot29(INT, INT) { return 0; }
    virtual INT VirtualSlot30(INT, INT) { return 0; }
    virtual INT VirtualSlot31(INT, INT) { return 0; }
    // These three serve the profiles of the players. The names are invented.
    virtual UBOOL EnsureDirectory(const TCHAR *Path) { return 0; }
    virtual UBOOL SortFilesByTime(const TArray<FString> &Files, TArray<FString> &Sorted) { return 0; }
    virtual UBOOL GetFileDate(const TCHAR *Filename, FString &Year, FString &Month, FString &Day, FString &Hour,
                              FString &Minute) { return 0; }
    virtual void VirtualSlot35(INT) {}
};

extern FFileManager *GFileManager;      // 0x111c88a4

// The functions that need nothing but the other functions. The class name is that of the Versus records.
class FFileManagerGeneric : public FFileManager {
public:
    virtual INT FileSize(const TCHAR *Filename);
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual UBOOL FileExists(const TCHAR *Filename, INT Unused) { return FileSize(Filename) >= 0; }
    virtual INT VirtualSlot20(INT, INT) { return 0; }
    virtual INT VirtualSlot21(INT, INT, INT) { return 0; }
    virtual INT VirtualSlot27(INT, INT, INT) { return 0; }

    // Whether a path names a drive, a network share or a root.
    UBOOL IsDrive(const TCHAR *Path);
};

#endif // CAMPAIGN_CORE_FILE_MANAGER_H
