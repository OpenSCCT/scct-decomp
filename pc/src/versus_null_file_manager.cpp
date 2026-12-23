// versus_null_file_manager.cpp -- the file manager in place until the program installs its own
//
// GFileManager points at the one object of this class when the program starts. Every request fails.
// The class name is invented. Its virtual functions are the table at 0x10c0d948; the ones that
// are not here share their code with functions of other classes.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_canvas_string_array.h"
#include "versus_core_file_manager.h"

class FNullFileManager : public FFileManager {
public:
    virtual INT FileSize(const TCHAR *Filename);
    virtual DWORD Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                       UBOOL Attributes, UBOOL Unknown, FCopyProgress *Progress);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenReadOnly,
                       UBOOL Attributes);
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
};

// FNullFileManager::FileSize: there is no such file.
INT FNullFileManager::FileSize(const TCHAR *Filename)
{
    return -1;
}

// FNullFileManager::Copy
DWORD FNullFileManager::Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace,
                             UBOOL EvenIfReadOnly, UBOOL Attributes, UBOOL Unknown,
                             FCopyProgress *Progress)
{
    return 1;
}

// FNullFileManager::Move
UBOOL FNullFileManager::Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace,
                             UBOOL EvenReadOnly, UBOOL Attributes)
{
    return 0;
}

// FNullFileManager::GetFileTime
unsigned __int64 FNullFileManager::GetFileTime(const TCHAR *Filename)
{
    return 0;
}

// FNullFileManager::FindFiles
TArray<FString> FNullFileManager::FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories)
{
    return TArray<FString>();
}
