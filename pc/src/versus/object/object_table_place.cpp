// object_table_place.cpp -- the table of all objects, a place in it and the access to an element
//
// The function and class names are invented from their use in the object iterators.
#include "../core/containers.h"

typedef int INT;

class UObject;

extern TArray<UObject *> GObjObjects;

// GetObjectArray
__declspec(noinline) TArray<UObject *> *GetObjectArray()
{
    return &GObjObjects;
}

class FObjectIteratorBase {
public:
    void Init(TArray<UObject *> *InObjects, INT InIndex);

    TArray<UObject *> *Objects;
    INT                Index;
};

// FObjectIteratorBase::Init
__declspec(noinline) void FObjectIteratorBase::Init(TArray<UObject *> *InObjects, INT InIndex)
{
    Objects = InObjects;
    Index = InIndex;
}

// TArray<UObject *>::operator()
template<> __declspec(noinline) UObject *&TArray<UObject *>::operator()(INT Index)
{
    return ((UObject **)Data)[Index];
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Place(TArray<UObject *> *Other)
{
    FObjectIteratorBase It;
    It.Init(GetObjectArray(), -1);
    Escape(&It);
    It.Init(Other, Other->ArrayNum);
    Escape(&It);
    Escape(GetObjectArray());
}

UObject *Driver_ObjectArrayIndex(TArray<UObject *> *Array, INT Index)
{
    return (*Array)(Index);
}
