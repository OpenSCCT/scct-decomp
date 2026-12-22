// versus_ubi_config_range_erase.cpp -- clPointerMap::Erase for a range of the settings maps

#include "versus_ubi_config_file.h"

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

template class clPointerMap<clDataText, clElement*>;
