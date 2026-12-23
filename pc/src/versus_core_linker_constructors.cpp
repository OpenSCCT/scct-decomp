// versus_core_linker_constructors.cpp -- constructors of the package linkers
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_app_memzero.h"
#include "versus_core_archive.h"

// An array that starts empty.
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    T   *Data;
    INT  ArrayNum;
    INT  ArrayMax;
};

typedef TArray<TCHAR> FString;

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
