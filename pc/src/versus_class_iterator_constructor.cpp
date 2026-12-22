// versus_class_iterator_constructor.cpp -- the start of a walk over every class object

#include "versus_core_objects.h"

// Walks the live objects of one class.
template<class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

// TObjectIterator<T>::TObjectIterator
template<class T> TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// TObjectIterator<T>::operator++, a unit of its own
template<class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
           && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ClassIterator()
{
    for (TObjectIterator<UClass> It; It; ++It)
        Escape(*It);
    TObjectIterator<UClass> Other;
    ++Other;
    Escape(*Other);
}
