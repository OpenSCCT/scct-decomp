// versus_static_lod_model_destructor.cpp -- the destructor of one level of detail of a
// skeletal mesh
#include "versus_archive.h"
#include "versus_member_array_types.h"

// The part of a lazy array that remembers where its data is in the package file.
class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;
    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    virtual void Load();
    virtual void Unload();
    ~TLazyArray();
};

template<class T> TLazyArray<T>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

struct FElement_a { BYTE unk_0[0xa]; };

// The class is named by the shipped editor; the members are not identified.
class FStaticLODModel {
public:
    ~FStaticLODModel();

    TArray<FElement_4> unk_0;
    TArray<FElement_10> unk_c;
    BYTE unk_18[0x4];
    TArray<FElement_14> unk_1c;
    TArray<FElement_14> unk_28;
    BYTE unk_34[0x4];
    TArray<_WORD> unk_38;
    BYTE unk_44[0x10];
    TArray<_WORD> unk_54;
    BYTE unk_60[0x2c];
    TArray<FElement_20> unk_8c;
    TLazyArray<FElement_8> unk_98;
    TLazyArray<FElement_c> unk_b0;
    TLazyArray<FElement_a> unk_c8;
    TLazyArray<FVector> unk_e0;
    BYTE unk_f8[0x18];
};

// FStaticLODModel::~FStaticLODModel
FStaticLODModel::~FStaticLODModel()
{
}

// Scaffolding for the link, not part of the unit.
void Driver_StaticLODModel(FStaticLODModel *First, FStaticLODModel *Second)
{
    First->~FStaticLODModel();
    Second->~FStaticLODModel();
}
void Driver_LazyArrays(FStaticLODModel *Model)
{
    Model->unk_98.~TLazyArray();
    Model->unk_b0.~TLazyArray();
    Model->unk_c8.~TLazyArray();
    Model->unk_e0.~TLazyArray();
}
