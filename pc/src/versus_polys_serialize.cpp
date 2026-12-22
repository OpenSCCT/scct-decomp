// versus_polys_serialize.cpp -- saving and loading a UPolys
#include "versus_build.h"
#include "unreal_object.h"
#include "versus_app_memzero.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);

    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsTrans() const { return ArIsTrans; }

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
};

inline FArchive &operator<<(FArchive &Ar, INT &I)
{
    Ar.Serialize(&I, 4);
    return Ar;
}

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
    INT Num() const { return ArrayNum; }
    INT AddZeroed(INT Count);
    void Empty(INT Slack) { FArray::Empty(sizeof(T), Slack); }
    void CountBytes(FArchive &Ar)
    {
        Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T));
    }
};

// TArray::AddZeroed
template<class T> INT TArray<T>::AddZeroed(INT Count)
{
    INT Index = Add(Count, sizeof(T));
    appMemzero(&(*this)(Index), Count * sizeof(T));
    return Index;
}

// A polygon as it is saved; its serializer is at RVA 0x1077c0.
struct FUnnamedShape_1077c0 {
    BYTE unk_0[0xe4];
};
FArchive &SerializeShape_1077c0(FArchive &Ar, FUnnamedShape_1077c0 *Shape);

// The root's Serialize, which every class calls first (RVA 0x15f50).
class UObject_15f50 : public UObject {
public:
    void SerializeObject(FArchive &Ar);
};

class UPolys : public UObject_15f50 {
public:
    void Serialize(FArchive &Ar);

    TArray<FUnnamedShape_1077c0> Element;
    UObject *Owner;
};

// UPolys::Serialize
void UPolys::Serialize(FArchive &Ar)
{
    SerializeObject(Ar);
    if (!Ar.IsTrans()) {
        Element.CountBytes(Ar);
        INT Count = Element.Num();
        INT Room = Count;
        Ar << Count << Room;
        if (Ar.IsLoading()) {
            Element.Empty(Count);
            Element.AddZeroed(Count);
        }
        for (INT i = 0; i < Element.Num(); i++)
            SerializeShape_1077c0(Ar, &Element(i));
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_PolysSerialize(UPolys *Polys, FArchive &Ar)
{
    Polys->Serialize(Ar);
}
