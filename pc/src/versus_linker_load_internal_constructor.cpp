// versus_linker_load_internal_constructor.cpp -- constructing ULinkerLoad's default object in place
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_core_archive.h"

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
