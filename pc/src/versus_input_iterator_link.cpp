// versus_input_iterator_link.cpp -- the iterator over input objects, linked in as context
//
// Never a unit of its own: the bodies give the link the conventions these have in retail
// (0x1937c0 and the destructor at 0x4a550).
#include "versus_player_profile_keyboard.h"

template <class T> TObjectIterator<T>::TObjectIterator() : FObjectIterator(-1)
{
    ++*this;
}
template class TObjectIterator<UInput>;

void IteratorDestroyed(INT);

// FAKEMATCH: the original destructor (0x4a550) is empty. This stand-in keeps the call and the
// caller's store of Index.
__declspec(noinline) inline FObjectIterator::~FObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}
