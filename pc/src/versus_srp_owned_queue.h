// versus_srp_owned_queue.h -- a queue of the ubi.com library that owns its objects

#ifndef VERSUS_SRP_OWNED_QUEUE_H
#define VERSUS_SRP_OWNED_QUEUE_H

#include "versus_stlport_deque.h"

namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* operator new( size_t Size ) throw()
        {
            return UbiAllocate( Size );
        }

        static void operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

    protected:
        ~OverrideAllocOperators()
        {
        }
    };
}

// The deque with the library's allocation operators. The run-time type information names
// this layer ExtAlloc::deque; the name here is invented.
template <class T>
class TSrpQueue : public _STL::deque<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
};

// guess: the queue counterpart of the library's list of owned objects. The class and
// member names are descriptive and invented.
template <class T>
class TUbiOwnedQueue : public TSrpQueue<T*> {
public:
    typedef _STL::deque_iterator<T*> iterator;

    // Deletes every queued object; the base frees the blocks.
    virtual ~TUbiOwnedQueue()
    {
        RemoveAll();
    }

    void RemoveAll()
    {
        Erase( begin(), end() );
    }

    iterator Erase( iterator First, iterator Last );
};

// TUbiOwnedQueue::Erase: deletes the objects of a range and removes the range.
template <class T>
_STL::deque_iterator<T*> TUbiOwnedQueue<T>::Erase( iterator First, iterator Last )
{
    iterator Position = First;

    while ( Position != Last && Position != end() ) {
        delete *Position;
        ++Position;
    }
    return erase( First, Last );
}

#endif
