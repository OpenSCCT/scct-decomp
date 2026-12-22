// versus_object_iterator.h -- walks over every live object, or every one of a class
#ifndef VERSUS_OBJECT_ITERATOR_H
#define VERSUS_OBJECT_ITERATOR_H

#include "versus_core_class.h"

class FObjectIterator {
public:
    FObjectIterator();
    ~FObjectIterator();
    void operator++()
    {
        while (++Index < Objects->Num() && !(*Objects)(Index))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    UObject *operator*() { return (*Objects)(Index); }
    UObject *operator->() { return (*Objects)(Index); }

protected:
    FObjectIterator(INT InIndex) : Objects(&UObject::GObjObjects), Index(InIndex) {}

    TArray<UObject *> *Objects;
    INT Index;
};

template <class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator();
    void operator++()
    {
        while (++Index < Objects->Num()
            && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
            ;
    }
    T *operator*() { return static_cast<T *>((*Objects)(Index)); }
    T *operator->() { return static_cast<T *>((*Objects)(Index)); }
};

#endif
