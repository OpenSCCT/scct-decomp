// sound_packages.h -- the files that hold the streamed sounds of each package (Versus)
#ifndef VERSUS_SOUND_SOUND_PACKAGES_H
#define VERSUS_SOUND_SOUND_PACKAGES_H

// One object (0x10c97bf0) opens the .uas or .hds file, reads its table of packages and hands out
// 13 readers. No string or symbol names the classes: every name here is invented. The includer
// brings TArray and FString.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/windows_critical_section.h"
#include "../engine/engine_globals.h"

class USound;
struct OggVorbis_File;

extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
int ov_clear(OggVorbis_File *File);
}
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((void *)-1)
#endif

// Where one sound lies in the file, and whether it is Vorbis data.
struct FPackagedSound {
    USound *Sound;
    DWORD Start;
    DWORD DataStart;
    DWORD DataEnd;
    INT Format;
};
enum { SOUNDFORMAT_Vorbis = 1 };

// One package of the file: its name, where its table is and whether the table was read.
struct FSoundPackage {
    ANSICHAR Name[0x40];
    DWORD Offset;
    UBOOL bLoaded;
    UBOOL bHeaderFile;
};

// The part of the file one Vorbis decoder reads.
struct FVorbisSource {
    void *File;
    DWORD Start;
    DWORD End;
    DWORD Position;
};

struct FSoundReader {
    UBOOL bFree;
    DWORD Position;
    INT SoundIndex;
    OggVorbis_File *Decoder;
    FVorbisSource *Source;
};

// A reader is known by its number from 1, a sound's own .wav file by its handle plus 14.
enum { NUM_READERS = 13, FIRST_FILE_ID = NUM_READERS + 1 };

class FSoundPackageFiles {
public:
    FSoundPackageFiles();
    ~FSoundPackageFiles();

    FString Path;
    void *SoundFile;
    void *HeaderFile;
    TArray<FString> Folders;
    TArray<FPackagedSound> Sounds;
    TArray<FSoundPackage> Packages;
    FSoundReader Readers[NUM_READERS];
    CRITICAL_SECTION Section;

    UBOOL ReadPackages();
    UBOOL OpenFile(void **File, UBOOL bHeader);
    UBOOL SetPath(FString InPath);
    void AddFolder(FString Folder);
    UBOOL LoadPackage(const FString &Name);
    INT Open(USound *Sound);
    DWORD Seek(INT Id, DWORD Offset);
    DWORD ReadHeader(INT Id, TArray<BYTE> &Data);
    void GetInfo(INT Id, _WORD *Channels, DWORD *Rate, FLOAT *Duration);
    DWORD Read(INT Id, BYTE *Buffer, DWORD Count, BYTE Part, BYTE Parts);
    // The number of a free reader, from 0, or -1.
    INT FindFreeReader()
    {
        for (INT i = 0; i < NUM_READERS; i++) {
            if (Readers[i].bFree)
                return i;
        }
        return -1;
    }
    UBOOL IsVorbis(INT Id)
    {
        if (Id > NUM_READERS)
            return 0;
        return Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis;
    }
    void Close(INT Id)
    {
        if (Id > NUM_READERS) {
            CloseHandle((void *)(Id - FIRST_FILE_ID));
        } else {
            if (Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis) {
                ov_clear(Readers[Id - 1].Decoder);
                GMalloc->Free(Readers[Id - 1].Decoder);
                GMalloc->Free(Readers[Id - 1].Source);
            }
            Readers[Id - 1].bFree = 1;
        }
    }
    // Closes both files of the packages.
    void Close()
    {
        if (HeaderFile != INVALID_HANDLE_VALUE)
            CloseHandle(HeaderFile);
        HeaderFile = INVALID_HANDLE_VALUE;
        if (SoundFile != INVALID_HANDLE_VALUE)
            CloseHandle(SoundFile);
        SoundFile = INVALID_HANDLE_VALUE;
    }
    // Forgets the tables of all packages, so that they are read again.
    void UnloadPackages()
    {
        Sounds.ArrayNum = 0;
        if (Sounds.Data) {
            GMalloc->Free(Sounds.Data);
            Sounds.Data = 0;
            Sounds.ArrayMax = 0;
        }
        for (INT i = 0; i < Packages.Num(); i++)
            Packages(i).bLoaded = 0;
    }
};

#endif
