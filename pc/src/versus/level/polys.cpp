// polys.cpp -- saving and loading a UPolys
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/app_memzero.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "poly.h"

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

FArchive &SerializeShape_1077c0(FArchive &Ar, FPoly *Shape);

class UPolys : public UObject {
public:
    void Serialize(FArchive &Ar);

    TArray<FPoly> Element;
    UObject *Owner;
};

// UPolys::Serialize
void UPolys::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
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
void Escape(void *);
void Driver_PolysSerialize(UPolys *Polys, FArchive &Ar)
{
    UPolys Object;                  // its virtual table refers to Serialize
    Escape(&Object);
}
