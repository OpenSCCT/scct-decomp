// versus_sound_package_files_global.cpp -- the sound package files, constructed at startup
//
// The members are named in versus_sound_package_files.h; the sizes here are those the constructor
// at RVA 0x2086a0 shows.
#include "versus_static_mesh_arrays.h"

class FString : public TArray<TCHAR> {
public:
    FString() {}
    ~FString();                         // RVA 0x48b0
};

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};

struct FElement_14 { BYTE unk_0[0x14]; };
struct FElement_4c { BYTE unk_0[0x4c]; };

class FUnnamedWorker_397bf0 {
public:
    FUnnamedWorker_397bf0();            // RVA 0x2086a0
    ~FUnnamedWorker_397bf0();           // RVA 0x208590

    FString             unk_0;
    void               *unk_c;
    void               *unk_10;
    TArray<FString>     unk_14;
    TArray<FElement_14> unk_20;
    TArray<FElement_4c> unk_2c;
    BYTE                unk_38[0x13c - 0x38];
    CRITICAL_SECTION    unk_13c;
};

FUnnamedWorker_397bf0 GSoundPackageFiles;       // RVA 0x397bf0
