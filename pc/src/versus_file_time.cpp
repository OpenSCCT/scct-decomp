// versus_file_time.cpp -- the time at which a file was last written
#include "versus_build.h"
#include "unreal_types.h"

struct FILETIME {
    DWORD Low;
    DWORD High;
};
struct FILE_ATTRIBUTE_DATA {
    DWORD FileAttributes;
    FILETIME CreationTime;
    FILETIME LastAccessTime;
    FILETIME LastWriteTime;
    DWORD FileSizeHigh;
    DWORD FileSizeLow;
};
extern "C" __declspec(dllimport) INT __stdcall GetFileAttributesExW(const TCHAR *Filename,
    INT InfoLevel, void *Information);

// The Windows file manager; the slot is named from what it does.
class FFileManagerWindows {
public:
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename);
};

// FFileManagerWindows slot 8: the last write time, zero for a file that is not there
unsigned __int64 FFileManagerWindows::GetFileTime(const TCHAR *Filename)
{
    FILE_ATTRIBUTE_DATA Data;
    if (GetFileAttributesExW(Filename, 0, &Data))
        return *(unsigned __int64 *)&Data.LastWriteTime;
    return 0;
}
