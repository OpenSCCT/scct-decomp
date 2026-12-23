// versus_ubi_cd_key_process_map.cpp -- the map that owns every CCDKeyProcess
//
// clPointerMap<void*, CCDKeyProcess*> is named by the type information of the image. Its
// members' code is shared by every map with a pointer or a number as its key.

#include "versus_ubi_cd_key_client.h"
#include "versus_ubi_cd_key_process_map.h"

// clPointerMap::Erase: deletes one object, unlinks its element and gives the one behind it.
_STL::_Rb_tree_iterator<_STL::pair<void* const, CCDKeyProcess*>,
    _STL::_Nonconst_traits<_STL::pair<void* const, CCDKeyProcess*> > >
clPointerMap<void*, CCDKeyProcess*>::Erase( iterator Position )
{
    if ( Position != end() ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        erase( Position++ );
    }
    return Position;
}
