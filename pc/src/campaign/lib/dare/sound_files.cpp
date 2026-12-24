// sound_files.cpp -- finds the files of the sound library in its directories

#include "sound_files.h"

extern "C" {
#include "options.h"
#include "snddata.h"
#include "snderr.h"
#include "sndfile.h"
#include "sndstr.h"
#include "sndthread.h"
#include "sound_win32.h"
}

#include "sound_library.h"

#include <stdio.h>
#include <string.h>

// SndToc is a word of the program's messages, the table of contents of the sound files. The other
// names are invented unless they are exports.

// The names of the numbers above 42 are not known.
#define ERROR_MASTER_DIRECTORY ((e_uwSndErrNumber)47)
#define PATH_SIZE 0x100
#define TOC_LIST_COUNT 256
#define TOC_NAME_SIZE 0x24
#define TOC_NO_KEY (-1)

// A file that the table of contents knows.
struct TocFile {
    char name[0x28];
    int is_localised;
};

// The files whose names have the same key.
struct TocList {
    long count;
    TocFile *items;
};

enum TocState {
    TOC_NONE = 0,                   // there is no table
    TOC_LOCALISED = 1,
    TOC_COMMON = 2,
    TOC_UNLISTED = 3
};

extern int GTocLoaded;
extern int GTocReady;
extern TocList GTocLists[TOC_LIST_COUNT];
extern const long GTocKeys[256];

// SND_fn_vSetMasterDirectory: sets the directory that holds the sound data
void __stdcall SND_fn_vSetMasterDirectory(const char *cszDir)
{
    char *directory = 0;
    long length;
    long i;

    if (!cszDir) {
        SND_fn_vDisplayError(ERROR_MASTER_DIRECTORY,
                             "Error in SND_fn_vSetMasterDirectory : Game send us a NULL pointer "
                             "string");
        return;
    }
    length = strlen(cszDir);
    directory = (char *)SND_fn_pvMallocSnd(length + 1);
    if (!directory) {
        SND_fn_vDisplayError(ERROR_MASTER_DIRECTORY,
                             "Error in SND_fn_vSetMasterDirectory : Memory Allocation failed");
        return;
    }
    strcpy(directory, cszDir);
    for (i = 0; i < length; i++) {
        if (directory[i] == '/' || directory[i] == '\\') {
            directory[i] = SND_fn_cGetDirectorySeparator();
        }
    }
    if (length > 0 && directory[length - 1] != SND_fn_cGetDirectorySeparator()) {
        SND_fn_vDisplayError(ERROR_MASTER_DIRECTORY,
                             "Error in SND_fn_vSetMasterDirectory : path string must include final "
                             "\\ or /.");
        SND_fn_vFreeSnd(directory);
        return;
    }
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDDATA_C_FILE, 117);
    SND_fn_vStrncpy(g_czSndMasterDirectory, directory, sizeof(g_czSndMasterDirectory));
    SND_fn_vQuitCriticalSectionThreadSnd();
    SND_fn_vFreeSnd(directory);
}

// ResolveMasterFileName: the path of a file in the master directory
void ResolveMasterFileName(const char *name, char *path, unsigned long size)
{
    char found[PATH_SIZE];
    char message[0x400];

    SND_fn_vMemsetSnd(path, 0, size);
    SND_fn_vStrncpy(found, g_czSndMasterDirectory, sizeof(found) - 1);
    strncat(found, name, sizeof(found) - 1 - strlen(found));
    if (SND_fn_bTestFileExistSnd(found)) {
        SND_fn_vStrncpy(path, found, size - 1);
    } else {
        sprintf(message, "File %s cannot be found in any DataDirectory", name);
        SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
        SND_fn_vStrncpy(path, name, size - 1);
    }
}

// SND_fn_lGenerateSndTocKey: the list of the table of contents that a file name belongs to
long __stdcall SND_fn_lGenerateSndTocKey(const char *szFileName)
{
    char name[0x28];
    char message[0x400];
    const char *next;
    long count = 0;
    long low;
    long high;

    if (!szFileName) {
        return TOC_NO_KEY;
    }
    SND_fn_vStrncpy(name, szFileName, TOC_NAME_SIZE + 1);
    SND_fn_lStrLwr(name);
    high = name[0];
    low = high + 1;
    next = name + 1;
    if (high < 0 || high > 0x7f) {
        sprintf(message, "Filename %s contains an invalid character for SNDTOC.", szFileName);
        SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
        return TOC_NO_KEY;
    }
    while (*next) {
        if (*next < 0 || *next > 0x7f) {
            sprintf(message, "Filename %s contains an invalid character for SNDTOC.", szFileName);
            SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
            return TOC_NO_KEY;
        }
        high = GTocKeys[*next ^ high];
        low = GTocKeys[*next ^ low];
        next++;
        count++;
        if (count == TOC_NAME_SIZE) {
            return TOC_NO_KEY;
        }
    }
    return ((high << 8) | low) % TOC_LIST_COUNT;
}

// InitFileTables: empties the table of contents
int InitFileTables()
{
    if (!GTocReady) {
        for (long i = 0; i < TOC_LIST_COUNT; i++) {
            GTocLists[i].count = 0;
            GTocLists[i].items = 0;
        }
        GTocReady = 1;
        GTocLoaded = 0;
    }
    return 1;
}

// FreeFileTables: frees the table of contents
void FreeFileTables()
{
    for (long i = 0; i < TOC_LIST_COUNT; i++) {
        GTocLists[i].count = 0;
        if (GTocLists[i].items) {
            SND_fn_vFreeSnd(GTocLists[i].items);
            GTocLists[i].items = 0;
        }
    }
    GTocLoaded = 0;
}

// SetSndToc: copies the table of contents of a project
void SetSndToc(const SndTocData *toc)
{
    unsigned char *data;

    if (!GTocReady) {
        return;
    }
    data = toc->data;
    for (long i = 0; i < TOC_LIST_COUNT; i++) {
        GTocLists[i].count = *(long *)data;
        data += sizeof(long);
        if (GTocLists[i].count) {
            unsigned long size = GTocLists[i].count * sizeof(TocFile);

            GTocLists[i].items = (TocFile *)SND_fn_pvMallocSnd(size);
            if (!GTocLists[i].items) {
                return;
            }
            SND_fn_vMemCopySnd(GTocLists[i].items, data, size);
            data += size;
        } else {
            GTocLists[i].items = 0;
        }
    }
    GTocLoaded = 1;
}

// GetTocState: what the table of contents says about a file
TocState GetTocState(const char *name)
{
    long key;
    long count;
    long i;

    if (!GTocLoaded || !GTocReady) {
        return TOC_NONE;
    }
    key = SND_fn_lGenerateSndTocKey(name);
    if (key == TOC_NO_KEY) {
        return TOC_NONE;
    }
    count = GTocLists[key].count;
    for (i = 0; i < count; i++) {
        if (SND_fn_lStriCmp(GTocLists[key].items[i].name, name) == 0) {
            return GTocLists[key].items[i].is_localised ? TOC_LOCALISED : TOC_COMMON;
        }
    }
    return TOC_UNLISTED;
}

// JoinFileName: the path of a file in a directory or in the one of the current language below it
int JoinFileName(const char *directory, const char *name, char *path, unsigned long size,
                 int localised)
{
    char language[0xc];

    if (!directory || !name || !path) {
        return 0;
    }
    SND_fn_vStrncpy(path, directory, PATH_SIZE);
    if (localised) {
        unsigned int length;

        SND_fn_vStrncpy(language, g_czCurrentLang, sizeof(language));
        length = strlen(language);
        language[length + 1] = 0;
        language[length] = SND_fn_cGetDirectorySeparator();
        if (strlen(path) + strlen(language) + 1 > size) {
            return 0;
        }
        strcat(path, language);
    }
    if (strlen(path) + strlen(name) + 1 > size) {
        return 0;
    }
    strcat(path, name);
    return 1;
}

// SND_fn_vResolveFileName: the path of a file in the first directory that holds it
void __stdcall SND_fn_vResolveFileName(const char *name, char *path, unsigned long size)
{
    char found[PATH_SIZE];
    char message[0x400];
    tdstDataRootDirectory *directory;
    int localised;

    SND_fn_vMemsetSnd(path, 0, size);
    switch (GetTocState(name)) {
    case TOC_NONE:
        goto not_found;
    case TOC_LOCALISED:
        localised = 1;
        goto listed;
    case TOC_COMMON:
        localised = 0;
    listed:
        for (directory = gs_stDataPartialDirectoryList.hFirstElementDyn; directory;
             directory = directory->hNextBrotherDyn) {
            if (!JoinFileName(directory->szDirectory, name, found, sizeof(found), localised)) {
                goto not_found;
            }
            if (SND_fn_bTestFileExistSnd(found)) {
                SND_fn_vStrncpy(path, found, size - 1);
                return;
            }
        }
        if (JoinFileName(g_czSndMasterDirectory, name, found, sizeof(found), localised)) {
            SND_fn_vStrncpy(path, found, size - 1);
            return;
        }
        break;
    case TOC_UNLISTED:
        for (directory = gs_stDataPartialDirectoryList.hFirstElementDyn; directory;
             directory = directory->hNextBrotherDyn) {
            if (!JoinFileName(directory->szDirectory, name, found, sizeof(found), 0)) {
                goto not_found;
            }
            if (SND_fn_bTestFileExistSnd(found)) {
                SND_fn_vStrncpy(path, found, size - 1);
                return;
            }
        }
        if (SND_fn_lStriCmp(g_czCurrentLang, "") != 0) {
            for (directory = gs_stDataPartialDirectoryList.hFirstElementDyn; directory;
                 directory = directory->hNextBrotherDyn) {
                if (!JoinFileName(directory->szDirectory, name, found, sizeof(found), 1)) {
                    goto not_found;
                }
                if (SND_fn_bTestFileExistSnd(found)) {
                    SND_fn_vStrncpy(path, found, size - 1);
                    return;
                }
            }
        }
        if (!JoinFileName(g_czSndMasterDirectory, name, found, sizeof(found), 0)) {
            goto not_found;
        }
        if (SND_fn_bTestFileExistSnd(found)) {
            SND_fn_vStrncpy(path, found, size - 1);
            return;
        }
        if (SND_fn_lStriCmp(g_czCurrentLang, "") != 0) {
            if (!JoinFileName(g_czSndMasterDirectory, name, found, sizeof(found), 1)) {
                goto not_found;
            }
            if (SND_fn_bTestFileExistSnd(found)) {
                SND_fn_vStrncpy(path, found, size - 1);
                return;
            }
        }
        break;
    }

not_found:
    sprintf(message, "File %s cannot be found in any DataDirectory", name);
    SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, 3);
    SND_fn_vStrncpy(path, name, size - 1);
}

// GetSign: 1 for a value that is not negative and -1 for any other
int GetSign(float value)
{
    return value < 0.0f ? -1 : 1;
}

// SND_fn_rGetCurrentTime: the seconds since a timer was started
SndReal __stdcall SND_fn_rGetCurrentTime(long lTimerId)
{
    tdstSndTimer *timer = (tdstSndTimer *)lTimerId;
    __int64 frequency;
    __int64 now;
    __int64 tick;
    __int64 time;

    if (!timer || lTimerId == SND_TIMER_NONE || !QueryPerformanceFrequency(&frequency)) {
        return 0;
    }
    if (timer->bPaused) {
        tick = timer->pauseTick;
    } else {
        if (!QueryPerformanceCounter(&now)) {
            return 0;
        }
        tick = now;
    }
    tick -= timer->initTick;
    time = tick / (frequency >> 16);
    if ((time & ~(__int64)0xffff) > 0x7fff0000) {
        return -2;
    }
    return (SndReal)time;
}
