// versus_iterator_call_link.cpp -- the object iterator's constructor and destructor as context
//
// The constructor follows the unit object-iterator-constructor; noinline stands for the callers
// this link does not have.
#include "versus_object_iterator.h"

// FObjectIterator::FObjectIterator
__declspec(noinline) FObjectIterator::FObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// FObjectIterator::~FObjectIterator
// FAKEMATCH: the original destructor is empty (0x4a550). This stand-in keeps the call, `this` on
// the stack, and the caller's store of Index.
void IteratorDestroyed(INT);
__declspec(noinline) __stdcall FObjectIterator::~FObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}
