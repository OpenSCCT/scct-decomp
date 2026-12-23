// linker_constructors.cpp -- constructors of the package linkers
#include "../build.h"
#include "object_unmerged.h"
#include "../core/app_memzero.h"
#include "../core/archive.h"
#include "../core/containers.h"

// The header of a package file. Its last array is constructed before the whole is cleared.
struct FPackageFileSummary {
    BYTE        unk_0[0x34];
    TArray<INT> unk_34;

    FPackageFileSummary() { appMemzero(this, sizeof(*this)); }
};

class ULinker : public UObject {
public:
    ULinker() {}

    INT                 unk_28;
    FPackageFileSummary Summary;
    TArray<INT>         unk_6c;
    TArray<INT>         unk_78;
    TArray<INT>         unk_84;
    INT                 unk_90;
    FString             unk_94;
    INT                 unk_a0;
};

class ULinkerSave : public ULinker, public FArchive {
public:
    ULinkerSave() {}

    INT         unk_e4;
    TArray<INT> unk_e8;
    TArray<INT> unk_f4;
};

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

void Driver_ULinker(void *X) { new((EInternal *)X) ULinker; }
void Driver_ULinkerSave(void *X) { new((EInternal *)X) ULinkerSave; }
