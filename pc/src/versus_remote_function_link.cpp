// versus_remote_function_link.cpp -- callees of the functions that send a script function call
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_remote_function.h"

// FClassNetCache::GetFromField, 0xe1b50. The object's index is its hash.
__declspec(noinline) FFieldNetCache *FClassNetCache::GetFromField(UObject *Field)
{
    FFieldNetCache *Result = 0;
    for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super) {
        Result = Cache->FieldMap.FindRef(Field);
        if (Result)
            break;
    }
    return Result;
}

// The copy of an array of pointers, 0x1100b0
__declspec(noinline) TArray<UNetConnection *> &TArray<UNetConnection *>::operator=(
    const TArray<UNetConnection *> &Other)
{
    if (this != &Other) {
        Empty(sizeof(UNetConnection *), Other.ArrayNum);
        appMemcpy(Data, Other.Data, sizeof(UNetConnection *) * Other.ArrayNum);
        ArrayNum = Other.ArrayNum;
    }
    return *this;
}

// TArray::~TArray for pointers, 0x17bf30
__declspec(noinline) TArray<UNetConnection *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UNetConnection *));
}

// TArray::AddItem for pointers, 0x1efa0
__declspec(noinline) INT TArray<UNetConnection *>::AddItem(UNetConnection *const &Item)
{
    INT Index = FArray::Add(1, sizeof(UNetConnection *));
    (*this)(Index) = Item;
    return Index;
}

// Scaffolding for the link, not part of the unit.
void *Driver_remote_function_callees(FClassNetCache *Cache, UObject *Field)
{
    return Cache->GetFromField(Field);
}
