// srp_owned_queue.h -- a queue of the ubi.com library that owns its objects

#ifndef CAMPAIGN_UBI_SRP_OWNED_QUEUE_H
#define CAMPAIGN_UBI_SRP_OWNED_QUEUE_H

#include "../lib/stlport/stlport_deque.h"
#include "allocation.h"

// guess: the queue counterpart of the library's list of owned objects. The class and
// member names are descriptive and invented.
template <class T>
class clPointerDeque : public ExtAlloc::deque<T*> {
public:
    typedef _STL::deque_iterator<T*> iterator;

    // Deletes every queued object; the base frees the blocks.
    virtual ~clPointerDeque()
    {
        RemoveAll();
    }

    void RemoveAll()
    {
        Erase( begin(), end() );
    }

    // RemoveFirst: deletes the first object.
    void RemoveFirst()
    {
        if ( !empty() ) {
            delete *begin();
            pop_front();
        }
    }

    iterator Erase( iterator First, iterator Last );
};

// clPointerDeque::Erase: deletes the objects of a range and removes the range.
template <class T>
_STL::deque_iterator<T*> clPointerDeque<T>::Erase( iterator First, iterator Last )
{
    iterator Position = First;

    while ( Position != Last && Position != end() ) {
        delete *Position;
        ++Position;
    }
    return erase( First, Last );
}

#endif
