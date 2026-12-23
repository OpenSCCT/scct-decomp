// array_wrapper_destructors.cpp -- destructors of array wrappers and of records with an array
//
// Each function here only destroys one TArray. TTransArray and TArrayOwner are invented names: the
// executable does not name the classes.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../level/poly.h"
#include "../core/mesh_records.h"
#include "../core/sized_elements.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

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

// Array destructor
struct UnnamedElement_a28e0 {
    BYTE unk_0[0x8];
};

// Array destructor

// Array destructor
#include "../core/string_entry.h"

template<> inline TArray<FUnnamedEntry_14>::~TArray() { Remove(0, ArrayNum); }

// Array destructor
struct Element_a36e0 {
    BYTE unk_0[0x24];
};

// Array destructor
struct FModelElement2C {
    BYTE unk_0[0x2c];
};
template<> inline TArray<FModelElement2C>::~TArray() { Remove(0, ArrayNum); }

// Array destructor
struct FModelRecord_5c {
    BYTE unk_0[0x5c];
};
template<> inline TArray<FModelRecord_5c>::~TArray() { Remove(0, ArrayNum); }

// Array destructor
struct FElement_28 {
    BYTE unk_0[0x28];
};

// Array destructor
struct FElement_14 {
    BYTE unk_0[0x14];
};

// Array destructor
struct FServiceRecord_1C {
    BYTE unk_0[0x1c];
};

#include "../particles/particle_data.h"

// Array destructor
class AActor;

// Scaffolding for the link, not part of the unit.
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
