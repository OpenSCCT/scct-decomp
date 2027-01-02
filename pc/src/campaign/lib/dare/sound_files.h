// sound_files.h -- finds the files of the sound library in its directories
#ifndef CAMPAIGN_LIB_DARE_SOUND_FILES_H
#define CAMPAIGN_LIB_DARE_SOUND_FILES_H

// All names are invented unless they are exports.

// The table of contents of the sound files as the project file holds it.
struct SndTocData {
    long size;
    unsigned char *data;
};

#define TOC_LIST_COUNT 256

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

int InitFileTables();
void FreeFileTables();
void SetSndToc(const SndTocData *toc);
void ResolveMasterFileName(const char *name, char *path, unsigned long size);
int JoinFileName(const char *directory, const char *name, char *path, unsigned long size,
                 int localised);

extern "C" {
void __stdcall SND_fn_vResolveFileName(const char *name, char *path, unsigned long size);
long __stdcall SND_fn_lGenerateSndTocKey(const char *szFileName);
}

#endif
