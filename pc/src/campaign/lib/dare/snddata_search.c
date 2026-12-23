/* snddata_search.c -- functions at file offsets 0x746620 to 0x746ac0. */

#include "snddata.h"
#include "sndfile.h"
#include "sndstr.h"
#include "snderr.h"
#include "sndthread.h"

/* Searches the master and partial directories for a file (snddata.c) */

/* SND_fn_bFileNameExist */
int __stdcall SND_fn_bFileNameExist(const char *filename)
{
    char path[256];
    SndFile file;
    tdstDataRootDirectory *directory;
    SND_fn_vStrncpy(path, g_czSndMasterDirectory, sizeof(path));
    strcat(path, filename);
    file = SND_fn_hOpenFileReadSnd(path);
    if (file != SND_FILE_INVALID) {
        SND_fn_vCloseFileSnd(file);
        return 1;
    }
    directory = gs_stDataPartialDirectoryList.hFirstElementDyn;
    if (gs_stDataPartialDirectoryList.hFirstElementDyn) {
        do {
            SND_fn_vStrncpy(path, directory->szDirectory, sizeof(path));
            strcat(path, filename);
            file = SND_fn_hOpenFileReadSnd(path);
            if (file != SND_FILE_INVALID) {
                SND_fn_vCloseFileSnd(file);
                return 1;
            }
            directory = directory->hNextBrotherDyn;
        } while (directory);
    }
    return 0;
}

/* Tells whether a directory is one the library reads data from (snddata.c) */

/* SND_fn_bIsDataDirectory: true for the master directory, a partial directory, or the
   current language's subdirectory of either */
int __stdcall SND_fn_bIsDataDirectory(const char *cszDir)
{
    char szTempDir[256];
    unsigned int length;
    tdstDataRootDirectory *pstDataRootDir;
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 390);
    if (!SND_fn_lStriCmp(g_czSndMasterDirectory, cszDir)) {
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 1;
    }
    if (SND_fn_lStriCmp(g_czCurrentLang, "")) {
        SND_fn_vStrncpy(szTempDir, g_czSndMasterDirectory, sizeof(szTempDir));
        if (strlen(szTempDir) + 12 < sizeof(szTempDir)) {
            strcat(szTempDir, g_czCurrentLang);
            length = strlen(szTempDir);
            szTempDir[length] = SND_fn_cGetDirectorySeparator();
            szTempDir[length + 1] = 0;
            if (!SND_fn_lStriCmp(szTempDir, cszDir)) {
                SND_fn_vQuitCriticalSectionThreadSnd();
                return 1;
            }
        } else {
            SND_fn_vQuitCriticalSectionThreadSnd();
            SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Invalid size of path.");
            return 0;
        }
    }

    pstDataRootDir = gs_stDataPartialDirectoryList.hFirstElementDyn;
    if (gs_stDataPartialDirectoryList.hFirstElementDyn) {
        do {
            if (!SND_fn_lStriCmp(pstDataRootDir->szDirectory, cszDir)) {
                SND_fn_vQuitCriticalSectionThreadSnd();
                return 1;
            }
            if (SND_fn_lStriCmp(g_czCurrentLang, "")) {
                SND_fn_vStrncpy(szTempDir, pstDataRootDir->szDirectory, sizeof(szTempDir));
                if (strlen(szTempDir) + 12 < sizeof(szTempDir)) {
                    strcat(szTempDir, g_czCurrentLang);
                    length = strlen(szTempDir);
                    szTempDir[length] = SND_fn_cGetDirectorySeparator();
                    szTempDir[length + 1] = 0;
                    if (!SND_fn_lStriCmp(szTempDir, cszDir)) {
                        SND_fn_vQuitCriticalSectionThreadSnd();
                        return 1;
                    }
                } else {
                    SND_fn_vQuitCriticalSectionThreadSnd();
                    SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Invalid size of path.");
                    return 0;
                }
            }
            pstDataRootDir = pstDataRootDir->hNextBrotherDyn;
        } while (pstDataRootDir);
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return 0;
}
