// object_iterator.cpp -- the iterator over an array of objects that may have empty entries

#include "../build.h"
#include "../../unreal_types.h"
#include "containers.h"

class FPointerArray : public FArray {
public:
    void *&operator()(INT Index) const { return ((void **)Data)[Index]; }
};

// Walks an array of pointers and skips the empty entries.
class FObjectIterator {
public:
    FPointerArray *Array;
    INT Index;
    FObjectIterator &operator++();
};

// FObjectIterator::operator++
FObjectIterator &FObjectIterator::operator++()
{
    while (++Index < Array->Num() && (*Array)(Index) == 0)
        ;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Driver_15590(FObjectIterator *It) { ++*It; }
