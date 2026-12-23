// versus_object_iterators.cpp -- iterators over all objects of one class
#include "versus_build.h"
#include "versus_unreal_object.h"

template<class T> class TObjectArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};
extern TObjectArray<UObject *> GObjObjects;

class UFilterClass : public UObject {
public:
    UFilterClass *SuperField;
};

// The class objects the two iterators look for; not identified.
extern UFilterClass FilterClass_10cc4d30;
extern UFilterClass FilterClass_10cc52a8;

inline UBOOL IsA(UObject *Object, UFilterClass *Base)
{
    for (UFilterClass *Class = (UFilterClass *)Object->Class; Class; Class = Class->SuperField)
        if (Class == Base)
            return 1;
    return 0;
}

// Walks the object table and stops at each object of the class or of one derived from it.
template<class T> class TObjectIterator {
public:
    __declspec(noinline) TObjectIterator() : Array(&GObjObjects), Index(-1) { ++*this; }
    __declspec(noinline) TObjectIterator &operator++()
    {
        while (++Index < Array->Num() &&
               (!(*Array)(Index) || !IsA((*Array)(Index), T::FilterClass())))
            ;
        return *this;
    }
    __declspec(noinline) operator UBOOL() { return Index < Array->Num(); }
    UObject *operator*() { return (*Array)(Index); }

    TObjectArray<UObject *> *Array;
    INT Index;
};

class UObject_10cc4d30 {
public:
    static UFilterClass *FilterClass() { return &FilterClass_10cc4d30; }
};
class UObject_10cc52a8 {
public:
    static UFilterClass *FilterClass() { return &FilterClass_10cc52a8; }
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c730()
{
    Escape(&FilterClass_10cc4d30);
    Escape(&FilterClass_10cc52a8);
    for (TObjectIterator<UObject_10cc4d30> A; A; ++A)
        Escape(*A);
    for (TObjectIterator<UObject_10cc52a8> B; B; ++B)
        Escape(*B);
}
void Driver_c730_2()
{
    for (TObjectIterator<UObject_10cc4d30> A; A; ++A)
        Escape(*A);
    for (TObjectIterator<UObject_10cc52a8> B; B; ++B)
        Escape(*B);
}
