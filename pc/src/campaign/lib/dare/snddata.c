/* snddata.c -- functions at file offsets 0x746330 to 0x794650. */

#include "snddata.h"
#include "snderr.h"
#include "sndstr.h"
#include "sndthread.h"
#include "../../../sound_memory.h"
#include "sndfile.h"

/* Reads the master directory and the partial directories (snddata.c) */

/* SND_fn_bGetMasterDirectory */
int __stdcall SND_fn_bGetMasterDirectory(char *szDir, unsigned int size)
{
    if (!szDir) {
        SND_fn_vDisplayError(47, "Error in SND_fn_vGetMasterDirectory : the function receive a NULL pointer string");
        return 0;
    }
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 146);
    SND_fn_vStrncpy(szDir, g_czSndMasterDirectory, size);
    SND_fn_vQuitCriticalSectionThreadSnd();
    return 1;
}

/* SND_fn_bGetOnePartialDirectory */
int __stdcall SND_fn_bGetOnePartialDirectory(long index, char *szDir, unsigned int size)
{
    tdstDataRootDirectory *pstDataRootDir;
    if (!szDir) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid string pointer.");
        return 0;
    }
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 257);
    if ((unsigned long)index < (unsigned long)gs_stDataPartialDirectoryList.lNumberOfElementsDyn) {
        pstDataRootDir = gs_stDataPartialDirectoryList.hFirstElementDyn;
        while (index > 0) {
            --index;
            pstDataRootDir = pstDataRootDir->hNextBrotherDyn;
        }
        SND_fn_vStrncpy(szDir, pstDataRootDir->szDirectory, size);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 1;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning,
                         "Partial directory element number is bigger than current number of PArtial directories.");
    SND_fn_vQuitCriticalSectionThreadSnd();
    return 0;
}

/* Removes partial directories (snddata.c) */

/* Takes a directory out of its list and frees it. */
static __forceinline void remove_data_root_directory(tdstDataRootDirectory *pstDataRootDir)
{
    if (pstDataRootDir->hNextBrotherDyn)
        pstDataRootDir->hNextBrotherDyn->hPrevBrotherDyn = pstDataRootDir->hPrevBrotherDyn;
    if (pstDataRootDir->hPrevBrotherDyn)
        pstDataRootDir->hPrevBrotherDyn->hNextBrotherDyn = pstDataRootDir->hNextBrotherDyn;
    if (pstDataRootDir->hFatherDyn) {
        --pstDataRootDir->hFatherDyn->lNumberOfElementsDyn;
        if (pstDataRootDir->hFatherDyn->hFirstElementDyn == pstDataRootDir)
            pstDataRootDir->hFatherDyn->hFirstElementDyn = pstDataRootDir->hNextBrotherDyn;
        if (pstDataRootDir->hFatherDyn->hLastElementDyn == pstDataRootDir)
            pstDataRootDir->hFatherDyn->hLastElementDyn = pstDataRootDir->hPrevBrotherDyn;
    }
    pstDataRootDir->hNextBrotherDyn = 0;
    pstDataRootDir->hPrevBrotherDyn = 0;
    pstDataRootDir->hFatherDyn = 0;
    SND_fn_vFreeSnd(pstDataRootDir);
}

/* SND_fn_vRemovePartialDirectory: removes the first directory of that name */
void __stdcall SND_fn_vRemovePartialDirectory(const char *cszDir)
{
    tdstDataRootDirectory *pstDataRootDir;
    tdstDataRootDirectory *pstNext;
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 297);
    pstDataRootDir = gs_stDataPartialDirectoryList.hFirstElementDyn;
    if (pstDataRootDir)
        pstNext = pstDataRootDir->hNextBrotherDyn;
    while (pstDataRootDir) {
        if (!SND_fn_lStriCmp(pstDataRootDir->szDirectory, cszDir)) {
            remove_data_root_directory(pstDataRootDir);
            break;
        }
        pstDataRootDir = pstNext;
        if (pstDataRootDir)
            pstNext = pstDataRootDir->hNextBrotherDyn;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}

/* SND_fn_vPurgeAllDirectories: forgets the master directory and every partial directory */
void __stdcall SND_fn_vPurgeAllDirectories(void)
{
    tdstDataRootDirectory *pstDataRootDir;
    tdstDataRootDirectory *pstNext;
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 328);
    SND_fn_vMemsetSnd(g_czSndMasterDirectory, 0, sizeof(g_czSndMasterDirectory));
    pstDataRootDir = gs_stDataPartialDirectoryList.hFirstElementDyn;
    if (pstDataRootDir)
        pstNext = pstDataRootDir->hNextBrotherDyn;
    while (pstDataRootDir) {
        remove_data_root_directory(pstDataRootDir);
        pstDataRootDir = pstNext;
        if (pstDataRootDir)
            pstNext = pstDataRootDir->hNextBrotherDyn;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}

/* The directory count and the soft and language directories (snddata.c) */

/* SND_fn_ulGetNumberOfPartialDirectory: the partial directories and the master directory */
unsigned long __stdcall SND_fn_ulGetNumberOfPartialDirectory(void)
{
    unsigned long total;
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 363);
    total = gs_stDataPartialDirectoryList.lNumberOfElementsDyn + 1;
    SND_fn_vQuitCriticalSectionThreadSnd();
    return total;
}

/* SND_fn_vSetSoftDirectory */
void __stdcall SND_fn_vSetSoftDirectory(const char *cszDir)
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 496);
    SND_fn_vStrncpy(g_czSoundSoftDirectory, cszDir, sizeof(g_czSoundSoftDirectory));
    SND_fn_vQuitCriticalSectionThreadSnd();
}

/* SND_fn_vSetCurrentLangDirectory */
void __stdcall SND_fn_vSetCurrentLangDirectory(const char *cszLanguage)
{
    SND_fn_vStrncpy(g_czCurrentLang, cszLanguage, sizeof(g_czCurrentLang));
}

/* Directory getters (snddata.c) and the path separator (sndfile.c) */

/* SND_fn_szGetSoftDirectory */
char *__stdcall SND_fn_szGetSoftDirectory(void)
{
    return g_czSoundSoftDirectory;
}

/* SND_fn_szGetCurrentLangDirectory */
char *__stdcall SND_fn_szGetCurrentLangDirectory(void)
{
    return g_czCurrentLang;
}

/* SND_fn_cGetDirectorySeparator */
char __stdcall SND_fn_cGetDirectorySeparator(void)
{
    return '\\';
}

/* Reads part of a file into memory (snddata.c) */

/* SND_fn_bLoadDataInMem: true when all ulSize bytes at lOffset were read */
int __stdcall SND_fn_bLoadDataInMem(void *pvDest, unsigned long ulSize, const char *szFileName,
                                    long lOffset)
{
    unsigned long count;
    SndFile hFile = SND_fn_hOpenFileReadSnd(szFileName);
    if (hFile != SND_FILE_INVALID) {
        SND_fn_ulSeekFileSnd(hFile, lOffset, 0);
        count = SND_fn_ulReadFileSnd(hFile, ulSize, pvDest);
        SND_fn_vCloseFileSnd(hFile);
        if (count == ulSize)
            return 1;
    }
    return 0;
}

/* Sets the current language (snddata.c) */

/* SND_fn_vSetCurrentLanguage: a change from one language to another also calls
   sound_on_language_changed */
void __stdcall SND_fn_vSetCurrentLanguage(const char *cszLanguage)
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 516);
    if (SND_fn_lStriCmp(g_czCurrentLang, cszLanguage)) {
        if (strcmp(g_czCurrentLang, "") == 0) {
            SND_fn_vStrncpy(g_czCurrentLang, cszLanguage, sizeof(g_czCurrentLang));
        } else {
            SND_fn_vStrncpy(g_czCurrentLang, cszLanguage, sizeof(g_czCurrentLang));
            sound_on_language_changed();
        }
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}
