// versus_object_iterator_link.cpp -- the object iterator's constructor, linked in as context
//
// The body follows the unit object-iterator-constructor. Never a unit of its own; noinline stands
// for the callers this link does not have.

#include "versus_core_objects.h"

// FObjectIterator::FObjectIterator
__declspec(noinline) FObjectIterator::FObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// FObjectIterator::~FObjectIterator
// FAKEMATCH: the original destructor is empty. This stand-in keeps the call, `this` on the
// stack, and the caller's store of Index.
void IteratorDestroyed(INT);
__declspec(noinline) __stdcall FObjectIterator::~FObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}
