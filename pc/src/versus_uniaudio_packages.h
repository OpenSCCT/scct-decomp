// versus_uniaudio_packages.h -- what the UNIAudio subsystem uses of strings and sound packages
//
// The offsets are those of versus_sound_package_files.h, whose own basic types do not go with the
// subsystem's header. The class and member names are invented there.
#ifndef VERSUS_UNIAUDIO_PACKAGES_H
#define VERSUS_UNIAUDIO_PACKAGES_H

#include "versus_uniaudio_playback.h"

class FString : public FArray {
public:
    FString(const TCHAR *In);                           // RVA 0x46c0
    FString(const FString &Other);
    ~FString();                                         // RVA 0x48b0
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

// One package of the file: its name, where its table is and whether the table was read.
struct FSoundPackage {
    BYTE  unk_0[0x44];
    UBOOL bLoaded;                                      // +0x44
    BYTE  unk_48[0x4];
};

struct FPackagedSound;

// The files that hold the streamed sounds of each package.
class FSoundPackageFiles {
public:
    FArray                 Path;
    void                  *SoundFile;
    void                  *HeaderFile;
    FArray                 Folders;                     // +0x14
    TArray<FPackagedSound *> Sounds;                    // +0x20
    TArray<FSoundPackage>  Packages;                    // +0x2c

    UBOOL ReadPackages();                               // RVA 0x20d970
    void AddFolder(FString Folder);                     // RVA 0x20ddc0
    UBOOL LoadPackage(const FString &Name);             // RVA 0x20de30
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
extern FSoundPackageFiles GSoundPackageFiles;           // RVA 0x397bf0

#endif
