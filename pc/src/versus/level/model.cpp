// model.cpp -- the UModel destructor and the element arrays it owns
//
// The record types are not identified. Each is named after its size; its members are the ones
// its destructor destroys.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// An array without a capacity field.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;
    ~FSimpleArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x11aa0
};

template<class T> class TSimpleArray : public FSimpleArray {
public:
    ~TSimpleArray() { Remove(0, ArrayNum, sizeof(T)); }
};

template<> class TSimpleArray<BYTE> : public FSimpleArray {
public:
    ~TSimpleArray();                                        // RVA 0xf2c0
};

// An array that also records the object it belongs to.
template<class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
};

struct FModelRecord_5c {
    BYTE unk_0[0x40];
    TArray<FElement_4> unk_40;
    BYTE unk_4c[0x10];
};

// Storage that is freed directly.
struct FModelBuffer {
    void *Data;
    ~FModelBuffer()
    {
        if (Data)
            GMalloc->Free(Data);
    }
};

struct FModelRecord_2c {
    BYTE unk_0[0x20];
    FModelBuffer unk_20;
    BYTE unk_24[0x8];
};

struct FModelRecord_38 {
    BYTE unk_0[0x4];
    TArray<FElement_28> unk_4;
    BYTE unk_10[0x20];
    TSimpleArray<BYTE> unk_30;
};

// An element with a destructor of its own at RVA 0xa8df0.
struct FModelLazyBytes {
    ~FModelLazyBytes();
    BYTE unk_0[0x18];
};

struct FModelRecord_70 {
    BYTE unk_0[0x8];
    TArray<FName> unk_8;
    BYTE unk_14[0x4];
    FModelLazyBytes unk_18[2];
    BYTE unk_48[0x28];
};

struct FModelRecord_34 {
    BYTE unk_0[0x4];
    TArray<BYTE> unk_4;
    BYTE unk_10[0x24];
};

struct FModelRecord_a4 {
    BYTE unk_0[0x8c];
    TArray<FModelRecord_34> unk_8c;
    TArray<FElement_4> unk_98;
};

class UModel : public UPrimitive {
public:
    virtual ~UModel();

    class UPolys *Polys;
    TTransArray<FModelRecord_5c> unk_54;
    TTransArray<FElement_2> unk_64;
    TTransArray<FVector> unk_74;
    TTransArray<FVector> unk_84;
    TTransArray<FModelRecord_2c> unk_94;
    TArray<FElement_18> unk_a4;
    TArray<FName> unk_b0;
    TArray<FElement_4> unk_bc;
    TArray<FElement_4> unk_c8;
    TArray<FModelRecord_38> unk_d4;
    TArray<FModelRecord_70> unk_e0;
    TArray<FModelRecord_a4> unk_ec;
    TArray<FName> unk_f8;
    BYTE unk_104[0x10];
    TSimpleArray<FElement_10> unk_114;
};

// UModel::~UModel
UModel::~UModel()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_ModelDestructor(UModel *Model)
{
    Model->UModel::~UModel();
}
void Driver_ModelArrays(UModel *Model)
{
    Model->unk_54.TArray<FModelRecord_5c>::~TArray();
    Model->unk_d4.~TArray();
    Model->unk_e0.~TArray();
    Model->unk_ec.~TArray();
    Model->unk_ec(0).unk_8c.~TArray();
    Model->unk_54(0).~FModelRecord_5c();
    Model->unk_d4(0).~FModelRecord_38();
    Model->unk_e0(0).~FModelRecord_70();
    Model->unk_ec(0).~FModelRecord_a4();
}
