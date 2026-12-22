// versus_array_iterator.h -- a loop over the items of an engine array
//
// The loop keeps the array and the index in an object. The compiled code shows it: the array's
// address is read once, while the item's address is worked out from the index on every pass.
// Names are ours.
#ifndef VERSUS_ARRAY_ITERATOR_H
#define VERSUS_ARRAY_ITERATOR_H

#include "versus_ubi_arrays.h"

template<class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    bool IsValid() const { return Index < Array.Num(); }
    void Next() { Index++; }
    INT GetIndex() const { return Index; }
    T &operator*() const { return Array(Index); }
    T *operator->() const { return &Array(Index); }

private:
    TArray<T> &Array;
    INT Index;
};

#endif
