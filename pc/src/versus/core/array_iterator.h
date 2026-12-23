// array_iterator.h -- a loop over the items of an engine array
#ifndef VERSUS_CORE_ARRAY_ITERATOR_H
#define VERSUS_CORE_ARRAY_ITERATOR_H

#include "containers.h"

// Walks an array from its first item to its last. The compiled code shows the object: the index and
// the array's address lie together in the frame, and an item's address is worked out from the index
// on every pass. The class and member names are invented.
template <class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Array.Num(); }
    T &operator*() const { return Array(Index); }
    T *operator->() const { return &Array(Index); }
    INT GetIndex() const { return Index; }
    UBOOL IsLast() const { return Index == Array.Num() - 1; }
    // The item after this one, or the first item after the last.
    T &GetNext() const { return Array(Index < Array.Num() - 1 ? Index + 1 : 0); }

private:
    TArray<T> &Array;
    INT Index;
};

#endif
