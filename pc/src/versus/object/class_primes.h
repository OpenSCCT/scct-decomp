// class_primes.h -- the part of UClass that numbers the classes; the names are invented
#ifndef VERSUS_OBJECT_CLASS_PRIMES_H
#define VERSUS_OBJECT_CLASS_PRIMES_H

#include "../core/array_storage.h"
#include "../classes/object_globals.h"
#include "object.h"
#include "../core/containers.h"
#include "../core/array_destroy.h"
#include "uclass.h"
#include "struct_is_child_of.h"

// FAKEMATCH: the original has no __forceinline; the link expands FArray::Add here in retail.
template<class T> __forceinline INT TArray<T>::AddItem(const T &Item)
{
    INT Index = ArrayNum;
    if (++ArrayNum > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
    (*this)(Index) = Item;
    return Index;
}

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

// Walks the classes in the object table.
class FClassObjectIterator {
public:
    FClassObjectIterator() : Array(&UObject::GObjObjects), Index(-1) { ++*this; }
    FClassObjectIterator &operator++()
    {
        while (++Index < Array->Num()
               && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
            ;
        return *this;
    }
    UClass *operator*() { return (UClass *)(*Array)(Index); }
    UClass *operator->() { return (UClass *)(*Array)(Index); }
    operator UBOOL() { return Index < Array->Num(); }

    TArray<UObject *> *Array;
    INT                Index;
};

extern const short *GClassPrimeCursor;      // the next unused number

#endif
