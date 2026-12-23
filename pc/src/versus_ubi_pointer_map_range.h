// versus_ubi_pointer_map_range.h -- clPointerMap::Erase for a range of elements
//
// It stands apart from versus_ubi_pointer_map.h: a source that reads it holds the function's
// code, the other sources only call it.

#ifndef VERSUS_UBI_POINTER_MAP_RANGE_H
#define VERSUS_UBI_POINTER_MAP_RANGE_H

#include "versus_ubi_pointer_map.h"

// clPointerMap::Erase: deletes the objects of a range, unlinks its elements and tells how many
// there were.
template <class K, class T>
int clPointerMap<K, T>::Erase( iterator First, iterator Last )
{
    int Count = 0;

    for ( iterator Position = First; Position != Last && Position != end(); ++Position ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        Count++;
    }
    erase( First, Last );
    return Count;
}

#endif
