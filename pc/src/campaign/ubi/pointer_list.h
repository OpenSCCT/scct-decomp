// pointer_list.h -- the ubi.com library's list of owned objects

#ifndef CAMPAIGN_UBI_POINTER_LIST_H
#define CAMPAIGN_UBI_POINTER_LIST_H

#include "../lib/stlport/stlport_list.h"

// clPointerList: a list that owns the objects its elements point at. The class name comes from
// the type information; the names of its members are invented.
template <class T>
class clPointerList : public ExtAlloc::list<T> {
public:
    typedef typename ExtAlloc::list<T>::iterator iterator;

    clPointerList()
    {
    }

    virtual ~clPointerList()
    {
        RemoveAll();
    }

    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();
    virtual iterator Erase( iterator Position );
    virtual iterator Erase( iterator First, iterator Last );
};

// clPointerList::RemoveAll: deletes every owned object and unlinks every element.
template <class T>
void clPointerList<T>::RemoveAll()
{
    Erase( begin(), end() );
}

// clPointerList::RemoveFirst: deletes the first element's object and unlinks the element.
template <class T>
void clPointerList<T>::RemoveFirst()
{
    if ( !empty() ) {
        delete front();
        pop_front();
    }
}

// clPointerList::RemoveLast: deletes the last element's object and unlinks the element.
template <class T>
void clPointerList<T>::RemoveLast()
{
    if ( begin() != end() ) {
        delete back();
        pop_back();
    }
}

// clPointerList::Erase: deletes one element's object and unlinks the element.
template <class T>
clPointerList<T>::iterator clPointerList<T>::Erase( iterator Position )
{
    if ( Position != end() ) {
        delete *Position;
    }
    return erase( Position );
}

// clPointerList::Erase: deletes the objects of a range of elements and unlinks the range.
template <class T>
clPointerList<T>::iterator clPointerList<T>::Erase( iterator First, iterator Last )
{
    for ( iterator Position = First; Position != Last && Position != end(); ++Position ) {
        delete *Position;
    }
    return erase( First, Last );
}

#endif
