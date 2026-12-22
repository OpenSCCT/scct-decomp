// versus_array_wrapper_destructors.cpp -- destructors of array wrappers and of records with an array
//
// Each function here only destroys one TArray. The array's own destructor takes its object on the
// stack and is recorded in a unit of its own, at the RVA given with the element type. Element
// types keep the names those units use. TTransArray and TArrayOwner are invented names: the
// executable does not name the classes.
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

// An array without its capacity.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;

    FSimpleArray() : Data(0), ArrayNum(0) {}
    ~FSimpleArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    void Remove(INT Index, INT Count);
};

// Adds nothing to the array it derives from but its own destructor.
template<class T> class TTransArray : public TArray<T> {
public:
    TTransArray() {}
    ~TTransArray() {}
};

// A record whose last member is an array.
template<class T, INT Offset> class TArrayOwner {
public:
    BYTE unk_0[Offset];
    TArray<T> Items;

    TArrayOwner() {}
    ~TArrayOwner() {}
};

// Array destructor at 0xa28e0
struct UnnamedElement_a28e0 {
    BYTE unk_0[0x8];
};
template<> class TArray<UnnamedElement_a28e0> : public FSimpleArray {
public:
    TArray() {}
    ~TArray() { FSimpleArray::Remove(0, ArrayNum, sizeof(UnnamedElement_a28e0)); }
};

// Array destructor at 0xa2960
struct UnnamedElement_a2960 {
    BYTE unk_0[0xc8];
};
template<> class TArray<UnnamedElement_a2960> : public FSimpleArray {
public:
    TArray() {}
    ~TArray() { FSimpleArray::Remove(0, ArrayNum, sizeof(UnnamedElement_a2960)); }
};

// Array destructor at 0xa32b0
struct FUnnamedEntry_14 {
    BYTE unk_0[0x14];
};
template<> inline TArray<FUnnamedEntry_14>::~TArray() { Remove(0, ArrayNum); }

// Array destructor at 0xa36e0
struct Element_a36e0 {
    BYTE unk_0[0x24];
};

// Array destructor at 0xa8ae0
struct FModelElement2C {
    BYTE unk_0[0x2c];
};
template<> inline TArray<FModelElement2C>::~TArray() { Remove(0, ArrayNum); }

// Array destructor at 0xa8980
struct FModelRecord_5c {
    BYTE unk_0[0x5c];
};
template<> inline TArray<FModelRecord_5c>::~TArray() { Remove(0, ArrayNum); }

// Array destructor at 0xab9d0
class FPoly {
public:
    BYTE unk_0[0xe4];
};

// Array destructor at 0xc0e20
struct FElement_28 {
    BYTE unk_0[0x28];
};

// Array destructor at 0x1f20d0
struct FElement_14 {
    BYTE unk_0[0x14];
};

// Array destructor at 0x179600
struct FServiceRecord_1C {
    BYTE unk_0[0x1c];
};

// Array destructor at 0x1ee510
struct FParticleSparkData {
    BYTE unk_0[0x20];
};

// Array destructor at 0x1fb4d0
struct FParticleBeamData {
    BYTE unk_0[0x10];
};

// Array destructor at 0x17f6a0
struct FSkeletalVertexInfluence {
    BYTE unk_0[0x8];
};

// Array destructor at 0x17bf30
class AActor;

// Scaffolding for the link, not part of the unit.
// An object on the stack, destroyed when an exception passes, is what calls each destructor.
void MayThrow(void *);
template<class T> void Destroy(T *)
{
    T Object;
    MayThrow(&Object);
}
void Driver_Destructors()
{
    Destroy((TTransArray<UnnamedElement_a28e0> *)0);
    Destroy((TTransArray<UnnamedElement_a2960> *)0);
    Destroy((TTransArray<FUnnamedEntry_14> *)0);
    Destroy((TTransArray<Element_a36e0> *)0);
    Destroy((TTransArray<FElement_14> *)0);
    Destroy((TTransArray<FServiceRecord_1C> *)0);
    Destroy((TTransArray<_WORD> *)0);
    Destroy((TTransArray<FModelElement2C> *)0);
    Destroy((TTransArray<FModelRecord_5c> *)0);
    Destroy((TTransArray<AActor *> *)0);
    Destroy((TTransArray<FElement_28> *)0);
    Destroy((TTransArray<FPoly> *)0);
    Destroy((TTransArray<FParticleSparkData> *)0);
    Destroy((TTransArray<FParticleBeamData> *)0);
    Destroy((TTransArray<FSkeletalVertexInfluence> *)0);
    Destroy((TArrayOwner<AActor *, 0x4> *)0);
    Destroy((TArrayOwner<FElement_28, 0x4> *)0);
    Destroy((TArrayOwner<FParticleSparkData, 0x20> *)0);
    Destroy((TArrayOwner<AActor *, 0x40> *)0);
    Destroy((TArrayOwner<FElement_14, 0x8> *)0);
}
