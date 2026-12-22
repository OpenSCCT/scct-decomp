// versus_core_linker_constructors.cpp -- constructors of the package linkers
#include "versus_build.h"
#include "unreal_object.h"
#include "versus_app_memzero.h"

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

// The archive half of a linker. The names of the members are not recovered.
class FArchive {
public:
    FArchive()
        : unk_4(0xaf), unk_8(2000), unk_c(0), unk_10(0), unk_14(0), unk_18(0), unk_1c(0),
          unk_20(1), unk_24(1), unk_28(1), unk_2c(0), unk_30(0), unk_34(3), unk_38(0),
          unk_3c(-1)
    {
    }
    virtual ~FArchive() {}

    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
    INT unk_20;
    INT unk_24;
    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT unk_34;
    INT unk_38;
    INT unk_3c;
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
