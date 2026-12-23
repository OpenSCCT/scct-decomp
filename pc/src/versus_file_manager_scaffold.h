// versus_file_manager_scaffold.h -- a file manager that only the links construct
//
// Scaffolding, not part of any unit: its table takes the address of the members of
// FFileManagerGeneric, as the table of the Windows file manager does in retail. TArray and FString
// must be complete before it.
#ifndef VERSUS_FILE_MANAGER_SCAFFOLD_H
#define VERSUS_FILE_MANAGER_SCAFFOLD_H

#include "versus_windows_file_manager.h"

void FFileManager::Init(UBOOL Startup) {}
void FFileManager::Shutdown() {}

class FScaffoldFileManager : public FFileManagerGeneric {
public:
    virtual FArchive *CreateFileReader(const TCHAR *, DWORD, FOutputDevice *, UBOOL) { return 0; }
    virtual FArchive *CreateFileWriter(const TCHAR *, DWORD, FOutputDevice *, UBOOL) { return 0; }
    virtual INT FileSize(const TCHAR *) { return 0; }
    virtual UBOOL Delete(const TCHAR *, UBOOL, UBOOL) { return 0; }
    virtual DWORD Copy(const TCHAR *, const TCHAR *, UBOOL, UBOOL, UBOOL, UBOOL, FCopyProgress *)
    {
        return 0;
    }
    virtual UBOOL Move(const TCHAR *, const TCHAR *, UBOOL, UBOOL, UBOOL) { return 0; }
    virtual unsigned __int64 GetFileTime(const TCHAR *) { return 0; }
    virtual INT VirtualSlot9(INT) { return 0; }
    virtual TArray<FString> FindFiles(const TCHAR *, UBOOL, UBOOL) { return TArray<FString>(); }
    virtual UBOOL SetDefaultDirectory(const TCHAR *) { return 0; }
    virtual FString &GetDefaultDirectory(FString &Result) { return Result; }
};

#endif
