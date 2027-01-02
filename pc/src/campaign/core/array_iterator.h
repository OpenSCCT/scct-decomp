// array_iterator.h -- TArrayIterator, a walk over an array during which elements can be removed
//
// The class and its names are invented. Its small functions stand beside the code of every file that uses it.
#ifndef CAMPAIGN_CORE_ARRAY_ITERATOR_H
#define CAMPAIGN_CORE_ARRAY_ITERATOR_H

#include "containers.h"

template<class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { Index++; }
    operator UBOOL() const { return Index < Array.Num(); }
    T &operator*() const { return Array(Index); }
    T *operator->() const { return &Array(Index); }
    INT GetIndex() const { return Index; }
    // Takes the current element away. The next step then goes to the one that has moved into its place.
    void RemoveCurrent() { Array.Remove(Index--); }

private:
    TArray<T> &Array;
    INT        Index;
};

#endif // CAMPAIGN_CORE_ARRAY_ITERATOR_H
