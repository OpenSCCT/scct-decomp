// polys_object.cpp -- UPolys, the polygons of a brush as an object of their own
#include "model.h"

// Adds elements to an array of the editor and fills them with zero. The name is invented.
template<class T> __forceinline INT AddZeroedItems(TTransArray<T> &Array, INT Count)
{
    INT Index = Array.Add(Count);
    appMemzero(&Array(Index), Count * sizeof(T));
    return Index;
}

// UPolys::Serialize: the polygons. The undo buffer saves them by itself.
void UPolys::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (Ar.IsTrans())
        return;
    Element.CountBytes(Ar);
    INT Num = Element.ArrayNum;
    INT Max = Num;
    Ar.Serialize(&Num, sizeof(Num));
    Ar.Serialize(&Max, sizeof(Max));
    if (Ar.IsLoading()) {
        Element.Empty(Num);
        AddZeroedItems(Element, Num);
    }
    for (INT i = 0; i < Element.ArrayNum; i++)
        Ar << Element(i);
}

// UPolys::InternalConstructor: constructs an empty list over memory that holds its defaults. The class registration
// names it.
void ConstructPolys(void *Place)
{
    new(Place) UPolys;
}

// The arrays of polygons as retail keeps them: with a given size, and with the object that owns them.
template TArray<FPoly>::TArray(INT InNum);
template TTransArray<FPoly>::TTransArray(UObject *InOwner, INT InNum);
