// linker_load_lifetime.cpp -- constructing and destroying a ULinkerLoad (0x3e6b0)
#include "object.h"
#include "object_destroy.h"
#include "../core/archive.h"

// The constructor is a unit of object/linker_constructors.cpp.
class ULinker : public UObject {
public:
    ULinker();
    virtual ~ULinker();

    BYTE unk_28[0xa4 - 0x28];
};

// An array that starts empty.
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~TArray();

    T   *Data;
    INT  ArrayNum;
    INT  ArrayMax;
};

class ULinkerLoad : public ULinker, public FArchive {
public:
    ULinkerLoad();
    virtual ~ULinkerLoad();

    BYTE         unk_e4[0x4ec - 0xe4];
    TArray<BYTE> unk_4ec;
};

// ULinkerLoad::~ULinkerLoad (0x3e600)
ULinkerLoad::~ULinkerLoad()
{
    ConditionalDestroy();
}

// ULinkerLoad::ULinkerLoad
ULinkerLoad::ULinkerLoad()
{
}

// Scaffolding for the link, not part of the unit: the InternalConstructor (0x3e6a0) calls it.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Memory) { return Memory; }
void Driver_3e6b0(void *Memory) { new((EInternal *)Memory) ULinkerLoad; }
