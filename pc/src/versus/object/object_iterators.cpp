// object_iterators.cpp -- TObjectIterator: the walk over all live objects of one class
#include "objects.h"

class AActor;
class UEngine;
class UMaterial;
class UPolys;

// The class object of T.
template<class T> UClass *ClassOf();

extern UClass AActorClass;
extern UClass UEngineClass;
extern UClass UMaterialClass;
extern UClass UPolysClass;

template<> inline UClass *ClassOf<AActor>() { return &AActorClass; }
template<> inline UClass *ClassOf<UEngine>() { return &UEngineClass; }
template<> inline UClass *ClassOf<UMaterial>() { return &UMaterialClass; }
template<> inline UClass *ClassOf<UPolys>() { return &UPolysClass; }

template<class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
    operator UBOOL();
    T *operator*() { return (T *)(*Objects)(Index); }

    TArray<UObject *> *Objects;
    INT                Index;
};

// TObjectIterator<T>::TObjectIterator
template<class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// TObjectIterator<T>::operator++: on to the next object of the class or of one derived from it.
template<class T> __declspec(noinline) TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
           && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(ClassOf<T>())))
        ;
    return *this;
}

// TObjectIterator<T>::operator UBOOL
template<class T> __declspec(noinline) TObjectIterator<T>::operator UBOOL()
{
    return Index < Objects->Num();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
template<class T> __forceinline void Walk()
{
    for (TObjectIterator<T> It; It; ++It)
        Escape(*It);
    TObjectIterator<T> Other;
    ++Other;
    Escape(*Other);
}
void Driver_ObjectIterators()
{
    Walk<AActor>();
    Walk<UEngine>();
    Walk<UMaterial>();
    Walk<UPolys>();
}
