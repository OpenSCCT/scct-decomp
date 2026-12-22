// versus_particle_array_add.cpp -- growing an emitter's array of particles
#include "versus_build.h"
#include "versus_malloc.h"

extern const TCHAR FSArrayAddTag[];     // "FSArray::Add"
extern const TCHAR FSArray_Tag[];       // "FSArray"

// One particle: 200 bytes. No member is needed here.
struct FParticle {
    BYTE unk_0[0xc8];
};

// An array without a separate capacity: every change of the count reallocates it.
template<class T> class TSArray {
public:
    T *Data;
    INT Num;

    INT Add(INT Count);
};

// TSArray::Add. Too many callers in retail to be inlined; noinline stands for them.
template<class T> __declspec(noinline) INT TSArray<T>::Add(INT Count)
{
    INT Index = Num;
    Num += Count;
    INT Bytes = Num * sizeof(T);
    if (!Data)
        Data = Bytes > 0 ? (T *)GMalloc->Malloc(Bytes, FSArrayAddTag) : 0;
    else
        Data = (T *)GMalloc->Realloc(Data, Bytes, FSArray_Tag);
    return Index;
}

// Scaffolding for the link, not part of the unit.
void Driver_ParticleAdd(TSArray<FParticle> *Array, INT *Values)
{
    Values[0] = Array->Add(Values[1]);
    Values[3] = Array[1].Add(Values[4]);
}
