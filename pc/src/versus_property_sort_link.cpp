// versus_property_sort_link.cpp -- the class iterator's first step, linked in as context
//
// The body follows the unit versus-vd-1f430. Never a unit of its own; noinline stands for the
// callers this link does not have.
#include "versus_property_sort.h"

// TObjectIterator<UClass>::operator++
template <> __declspec(noinline) TObjectIterator<UClass> &TObjectIterator<UClass>::First()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(UClass::StaticClass())))
        ;
    return *this;
}
