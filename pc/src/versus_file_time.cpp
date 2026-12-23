// versus_file_time.cpp -- the time at which a file was last written
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_windows_system_types.h"
#include "versus_windows_file_manager.h"

struct WIN32_FILE_ATTRIBUTE_DATA {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
};
extern "C" __declspec(dllimport) INT __stdcall GetFileAttributesExW(const TCHAR *Filename,
    INT InfoLevel, void *Information);

// FFileManagerWindows slot 8: the last write time, zero for a file that is not there
unsigned __int64 FFileManagerWindows::GetFileTime(const TCHAR *Filename)
{
    WIN32_FILE_ATTRIBUTE_DATA Data;
    if (GetFileAttributesExW(Filename, 0, &Data))
        return *(unsigned __int64 *)&Data.ftLastWriteTime;
    return 0;
}
