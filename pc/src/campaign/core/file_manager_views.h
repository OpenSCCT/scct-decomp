// file_manager_views.h -- FFileManager with the parameters that the file manager of Windows reads
// VIEW: part of FFileManager and FFileManagerGeneric, to be joined with file_manager.h, which keeps an INT for the
// parameters of most of these slots
#ifndef CAMPAIGN_CORE_FILE_MANAGER_VIEWS_H
#define CAMPAIGN_CORE_FILE_MANAGER_VIEWS_H

#include "archive.h"
#include "containers.h"
#include "output_device.h"

// How a file is opened for writing. The names of the flags are those of file_manager.h, the last two are invented.
enum {
    FILEWRITE_NoReplaceExisting = 0x02,
    FILEWRITE_EvenIfReadOnly = 0x04,
    FILEWRITE_Append = 0x10,
    FILEWRITE_AllowRead = 0x20
};

// Hears how much of a file has been copied, from 0 to 1. The name is invented.
typedef void (*FileCopyProgress)(FLOAT Fraction);

// The names of the slots behind FileExists are invented after what the functions of Windows do there.
class FFileManager {
public:
    virtual void Init(UBOOL Startup) {}
    virtual void Shutdown() {}
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly) = 0;
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused) = 0;
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                       UBOOL Attributes) = 0;
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename) = 0;
    virtual INT VirtualSlot9(INT) = 0;
    virtual INT FindNewestFile(const TArray<FString> &Files, UBOOL Written) = 0;
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree) = 0;
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree) = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename) = 0;
    virtual FString GetDefaultDirectory() = 0;
    virtual void RunProgram(TCHAR *CommandLine) {}
    virtual UBOOL IsReadOnly(const TCHAR *Filename) { return 0; }
    virtual FString ConvertFilename(const TCHAR *Filename, INT, INT) { return FString(Filename); }
    virtual UBOOL FileExists(const TCHAR *Filename, UBOOL *IsDirectory) { return FileSize(Filename) >= 0; }
    virtual INT VirtualSlot20(INT, INT) { return 0; }
    virtual UBOOL FindFileOwner(const TCHAR *Filename, INT *Owner, INT) { return 0; }
    virtual UBOOL FindSave(const TCHAR *Name, TCHAR *Path) { return 0; }
    virtual UBOOL FindSaves(TArray<FString> &Names) { return 0; }
    virtual UBOOL FindSavesOf(TArray<FString> &Names, INT) { return 0; }
    virtual UBOOL MakeSave(const TCHAR *Name, TCHAR *Path) { return 0; }
    virtual UBOOL DeleteSave(const TCHAR *Name) { return 0; }
    virtual UBOOL HasRoomForSave(unsigned __int64 Needed, unsigned __int64 *Free) { return 0; }
    virtual INT VirtualSlot28(INT, INT) { return 0; }
    virtual INT VirtualSlot29(INT, INT) { return 0; }
    virtual INT VirtualSlot30(INT, INT) { return 0; }
    virtual INT VirtualSlot31(INT, INT) { return 0; }
    virtual UBOOL EnsureDirectory(const TCHAR *Path) { return 0; }
    virtual UBOOL SortFilesByTime(const TArray<FString> &Files, TArray<FString> &Sorted) { return 0; }
    virtual UBOOL GetFileDate(const TCHAR *Filename, FString &Year, FString &Month, FString &Day, FString &Hour,
                              FString &Minute) { return 0; }
    virtual void AllowEverybody(const TCHAR *Filename) {}
};

// The functions that need nothing but the other functions.
class FFileManagerGeneric : public FFileManager {
public:
    virtual INT FileSize(const TCHAR *Filename);
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual UBOOL FileExists(const TCHAR *Filename, UBOOL *IsDirectory) { return FileSize(Filename) >= 0; }
    virtual INT VirtualSlot20(INT, INT) { return 1; }
};

#endif // CAMPAIGN_CORE_FILE_MANAGER_VIEWS_H
