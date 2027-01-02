// object_iterator.h -- FObjectIterator, which goes through all objects of a class
#ifndef CAMPAIGN_OBJECT_OBJECT_ITERATOR_H
#define CAMPAIGN_OBJECT_OBJECT_ITERATOR_H

#include "class.h"

// The names are invented, the layout is that of the code at 0x8050 and 0x1338f0.
class FObjectIterator {
public:
    FObjectIterator(UClass *InClass) : Class(InClass), Index(-1) { ++*this; }
    // Goes on to the next object of the class. 0x8050
    void operator++()
    {
        while (++Index < UObject::GObjObjects.Num()
               && (!UObject::GObjObjects(Index) || !UObject::GObjObjects(Index)->IsA(Class))) {
        }
    }
    UObject *operator*() const { return UObject::GObjObjects(Index); }
    operator UBOOL() const { return Index < UObject::GObjObjects.Num(); }

protected:
    UClass *Class;                  // 0x0
    INT     Index;                  // 0x4, in GObjObjects
};

// Goes through the objects of class T.
template<class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator() : FObjectIterator(T::StaticClass()) {}
    T *operator*() const { return (T *)FObjectIterator::operator*(); }
    T *operator->() const { return (T *)FObjectIterator::operator*(); }
};

#endif // CAMPAIGN_OBJECT_OBJECT_ITERATOR_H
