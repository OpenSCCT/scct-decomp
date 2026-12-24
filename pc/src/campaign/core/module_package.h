// module_package.h -- files that are packed behind the end of another file, such as the program itself
#ifndef CAMPAIGN_CORE_MODULE_PACKAGE_H
#define CAMPAIGN_CORE_MODULE_PACKAGE_H

#include "file_manager.h"

// One packed file. The names in this file are invented.
struct FPackedFile {
    FString Filename;
    INT Offset;
    INT Size;
    DWORD Flags;

    friend FArchive &operator<<(FArchive &Ar, FPackedFile &File);                   // 0x3d0600
};

// The table of packed files. All but the array are the last bytes of the file that carries them.
struct FPackedFileTable {
    DWORD Tag;
    INT TableOffset;
    INT FileSize;
    INT Version;
    DWORD Crc;
    TArray<FPackedFile> Files;

    FPackedFileTable() : Tag(0x9fe3c5a3), TableOffset(-1), FileSize(0), Version(1), Crc(0) {}
    friend FArchive &operator<<(FArchive &Ar, FPackedFileTable &Table);             // 0x3d0480
};

// A file manager that looks into the packed files first and gives everything else to another one.
class FFileManagerPacked : public FFileManager {
public:
    FFileManagerPacked(FFileManager *InNext, const TCHAR *InFilename, UBOOL bInCheckProgram);   // 0x3cfca0
    virtual void Init(UBOOL Startup);
    virtual void Shutdown();
    virtual FArchive *CreateFileReader(const TCHAR *Name, DWORD Flags, FOutputDevice *Error);
    virtual FArchive *CreateFileWriter(const TCHAR *Name, DWORD Flags, FOutputDevice *Error);
    virtual INT FileSize(const TCHAR *Name);
    virtual UBOOL Delete(const TCHAR *Name, UBOOL RequireExists, UBOOL EvenReadOnly);
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       FileCopyProgress Progress, INT Unused);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes);
    virtual unsigned __int64 GetFileTime(const TCHAR *Name);
    virtual INT VirtualSlot9(INT A);
    virtual INT VirtualSlot10(INT A, INT B);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual TArray<FString> FindFiles(const TCHAR *Name, UBOOL Files, UBOOL Directories);
    virtual UBOOL SetDefaultDirectory(const TCHAR *Path);
    virtual FString GetDefaultDirectory();
    virtual UBOOL FileExists(const TCHAR *Name, INT A);
    virtual INT VirtualSlot20(INT A, INT B);
    virtual INT VirtualSlot21(INT A, INT B, INT C);
    virtual INT VirtualSlot27(INT A, INT B, INT C);

    FPackedFile *FindPackedFile(const TCHAR *Name);                                 // 0x3cff60

    FFileManager *Next;
    const TCHAR *Filename;
    FPackedFileTable Table;
    FArchive *Reader;           // the file that carries the others
    FArchive *Current;          // the packed file whose position the reader has
    UBOOL bCheckProgram;        // reads the whole file at the start when it is a program
};

// Reads one packed file.
class FArchivePackedReader : public FArchive {
public:
    FArchivePackedReader(FFileManagerPacked *InManager, INT InOffset, INT InSize)
        : Manager(InManager), Offset(InOffset), Size(InSize), Pos(0)
    {
        ArIsLoading = ArIsPersistent = 1;
    }
    virtual ~FArchivePackedReader()
    {
        if (Manager && Manager->Current == this)
            Manager->Current = 0;
    }
    virtual void Serialize(void *Data, INT Num);
    virtual INT Tell();
    virtual INT TotalSize();
    virtual void Seek(INT Position);

    FFileManagerPacked *Manager;
    INT Offset;
    INT Size;
    INT Pos;
};

#endif // CAMPAIGN_CORE_MODULE_PACKAGE_H
