// versus_linker_load_internal_constructor.cpp -- constructing ULinkerLoad's default object in place
#include "versus_build.h"
#include "unreal_object.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Memory) { return Memory; }

// An array that starts empty.
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    T   *Data;
    INT  ArrayNum;
    INT  ArrayMax;
};

// The archive half of a linker. The members are named in versus_archive_slots.h.
class FArchive {
public:
    FArchive()
        : ArVer(0xaf), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), unk_34(3), unk_38(0), Limit(-1)
    {
    }
    virtual ~FArchive() {}

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34;
    INT unk_38;
    INT Limit;
};

// The constructor is a unit of versus_core_linker_constructors.cpp.
class ULinker : public UObject {
public:
    ULinker();

    BYTE unk_28[0xa4 - 0x28];
};

class ULinkerLoad : public ULinker, public FArchive {
public:
    ULinkerLoad() {}
    static void InternalConstructor(void *Memory);

    BYTE         unk_e4[0x4ec - 0xe4];
    TArray<BYTE> unk_4ec;
};

// ULinkerLoad::InternalConstructor
void ULinkerLoad::InternalConstructor(void *Memory)
{
    new((EInternal *)Memory) ULinkerLoad;
}

// Scaffolding for the link, not part of the unit: the registration keeps the function's address.
typedef void (*FConstructor)(void *);
void RegisterConstructor(FConstructor Constructor);
void Driver_RegisterConstructor()
{
    RegisterConstructor(&ULinkerLoad::InternalConstructor);
}
