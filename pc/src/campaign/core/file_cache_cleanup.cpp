// file_cache_cleanup.cpp -- clearing old files out of the folder of the package cache
#include "ansi_inline.h"
#include "containers.h"
#include "file_manager.h"
#include "fstring_inline.h"
#include "../object/system_object.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define SECONDS_A_DAY (60.0 * 60.0 * 24.0)

// GetFileAgeDays (0x3d1cc0): the whole days since a file was changed, 0 without the file. The name is that of Versus.
static INT GetFileAgeDays(const TCHAR *Filename)
{
    struct _stat FileInfo;
    if (TCHAR_CALL_OS(_wstat(Filename, &FileInfo), _stat(TCHAR_TO_ANSI(Filename), &FileInfo)) == 0) {
        time_t FileTime = FileInfo.st_mtime;
        time_t CurrentTime;
        time(&CurrentTime);
        return (INT)(difftime(CurrentTime, FileTime) / SECONDS_A_DAY);
    }
    return 0;
}

// appCleanFileCache (0x3d3330): deletes the temporary files of the cache and the packages past their age. The name is
// that of Versus.
void appCleanFileCache()
{
    {
        FString Temp = FString::Printf(L"%s\\*.tmp", *GSys->CachePath);
        TArray<FString> Found = GFileManager->FindFiles(*Temp, 1, 0);
        for (INT i = 0; i < Found.Num(); i++) {
            Temp = FString::Printf(L"%s\\%s", *GSys->CachePath, *Found(i));
            GFileManager->Delete(*Temp);
        }
    }
    TArray<FString> Found = GFileManager->FindFiles(*(GSys->CachePath * L"*" + GSys->CacheExt), 1, 0);
    if (GSys->PurgeCacheDays) {
        for (INT i = 0; i < Found.Num(); i++) {
            FString Temp = FString::Printf(L"%s\\%s", *GSys->CachePath, *Found(i));
            if (GetFileAgeDays(*Temp) > GSys->PurgeCacheDays)
                GFileManager->Delete(*Temp);
        }
    }
}
