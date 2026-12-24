// sound_files.h -- finds the files of the sound library in its directories
#ifndef CAMPAIGN_LIB_DARE_SOUND_FILES_H
#define CAMPAIGN_LIB_DARE_SOUND_FILES_H

// All names are invented unless they are exports.

// The table of contents of the sound files as the project file holds it.
struct SndTocData {
    long size;
    unsigned char *data;
};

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
