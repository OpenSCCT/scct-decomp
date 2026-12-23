// versus_ubi_pointer_map.h -- the ubi.com library's map that owns the objects it holds

#ifndef VERSUS_UBI_POINTER_MAP_H
#define VERSUS_UBI_POINTER_MAP_H

#include "versus_ubi_stl.h"

// clPointerMap: a map from a key to an object it deletes. The class name comes from the type
// information; the names of its members are invented. The overloads of Erase stand here in the
// opposite order to the slots of the image: the compiler numbers a group of them backwards.
template <class K, class T>
class clPointerMap : public ExtAlloc::map<K, T, _STL::less<K> > {
public:
    typedef typename ExtAlloc::map<K, T, _STL::less<K> >::iterator iterator;

    clPointerMap()
    {
    }

    virtual ~clPointerMap()
    {
        RemoveAll();
    }

    virtual void RemoveAll();
    virtual iterator Erase( iterator Position );
    virtual int Erase( iterator First, iterator Last );
    virtual void Erase( K Key );
};

// clPointerMap::RemoveAll: deletes every object and empties the map.
template <class K, class T>
void clPointerMap<K, T>::RemoveAll()
{
    Erase( begin(), end() );
}

// clPointerMap::Erase: deletes one object, unlinks its element and gives the one behind it.
template <class K, class T>
clPointerMap<K, T>::iterator clPointerMap<K, T>::Erase( iterator Position )
{
    if ( Position != end() ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        erase( Position++ );
    }
    return Position;
}

// clPointerMap::Erase: the same for the element with a key.
template <class K, class T>
void clPointerMap<K, T>::Erase( K Key )
{
    Erase( find( Key ) );
}

#endif
