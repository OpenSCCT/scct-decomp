// versus_ubi_pointer_map.h -- the ubi.com library's map that owns the objects it holds

#ifndef VERSUS_UBI_POINTER_MAP_H
#define VERSUS_UBI_POINTER_MAP_H

#include "versus_ubi_stl.h"

// clPointerMap: a map from a key to an object it deletes. The class name comes from the type
// information; the names of its members are invented.
template <class K, class T>
class clPointerMap : public ExtAlloc::map<K, T, _STL::less<K> > {
public:
    typedef typename ExtAlloc::map<K, T, _STL::less<K> >::iterator iterator;

    clPointerMap()
    {
    }

    virtual ~clPointerMap();
    virtual void RemoveAll();
    virtual void EraseKey( K Key );
    virtual int EraseRange( iterator First, iterator Last );
    virtual iterator Erase( iterator Position );
};

// clPointerMap::EraseKey: removes the object with this key, if there is one.
template <class K, class T>
void clPointerMap<K, T>::EraseKey( K Key )
{
    Erase( find( Key ) );
}

#endif
