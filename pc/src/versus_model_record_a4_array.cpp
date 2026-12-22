// versus_model_record_a4_array.cpp -- the serializer of a model's array of 0xa4-byte records
//
// The record is not identified; versus_vd5_item_0316.cpp serializes one and gives it the
// placeholder name used here.
#include "versus_build.h"
#include "unreal_types.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(class UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);

    UBOOL IsLoading() const { return ArIsLoading; }

    INT ArVer, ArNetVer, ArLicenseeVer;
    UBOOL ArIsLoading, ArIsSaving;
};

class FCompactIndex {
public:
    INT Value;
};
FArchive &operator<<(FArchive &Ar, FCompactIndex &Index);   // RVA 0x1ea40

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);                    // RVA 0x44e0
    void Empty(INT ElementSize, INT Slack);                 // RVA 0x4550
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty(INT Slack);
};

template<class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    return &Array(Array.Add());
}

template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) T;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

class FUnnamedRecord_109e80 {
public:
    FUnnamedRecord_109e80();                                // RVA 0x109e10
    ~FUnnamedRecord_109e80();

    BYTE unk_0[0x8c];
    void *unk_8c;
    INT unk_90;
    INT unk_94;
    BYTE unk_98[0xa4 - 0x98];
};
FArchive &operator<<(FArchive &Ar, FUnnamedRecord_109e80 &Record);      // RVA 0x109e80

// Scaffolding for the link, not part of the unit.
// The bodies of the functions at 0x1096f0 and 0x109e10, as far as their register use goes.
// FAKEMATCH: the original is TArray<T>::Empty, 0x1096f0, which destroys the elements
template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
// FAKEMATCH: the original is the record's constructor, 0x109e10
__declspec(noinline) FUnnamedRecord_109e80::FUnnamedRecord_109e80()
{
    unk_8c = 0;
    unk_90 = 0;
    unk_94 = 0;
}
void Driver_Records(FArchive *Ar, TArray<FUnnamedRecord_109e80> *Records)
{
    *Ar << Records[0];
    *Ar << Records[1];
}
