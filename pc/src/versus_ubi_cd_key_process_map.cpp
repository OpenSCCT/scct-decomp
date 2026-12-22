// versus_ubi_cd_key_process_map.cpp -- the map that owns every CCDKeyProcess
//
// clPointerMap<void*, CCDKeyProcess*> is named by the type information of the image. Its
// members' code is shared by every map with a pointer or a number as its key.

#include "versus_ubi_cd_key_client.h"
#include "versus_ubi_cd_key_process_map.h"

namespace _STL {
    // Rb_global::increment: the next node in order.
    template <class Dummy>
    Rb_tree_node_base* __cdecl Rb_global<Dummy>::increment( Rb_tree_node_base* Node )
    {
        if ( Node->Right != 0 ) {
            Node = Node->Right;
            while ( Node->Left != 0 ) {
                Node = Node->Left;
            }
        } else {
            Rb_tree_node_base* Parent = Node->Parent;

            while ( Node == Parent->Right ) {
                Node = Parent;
                Parent = Parent->Parent;
            }
            // A one-node tree whose root is the leftmost node has already come to the header.
            if ( Node->Right != Parent ) {
                Node = Parent;
            }
        }
        return Node;
    }
}

// clPointerMap::Erase: deletes one object, unlinks its element and gives the one behind it.
_STL::Rb_tree_iterator<_STL::pair<void* const, CCDKeyProcess*>,
    _STL::Nonconst_traits<_STL::pair<void* const, CCDKeyProcess*> > >
clPointerMap<void*, CCDKeyProcess*>::Erase( iterator Position )
{
    if ( Position != end() ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        erase( Position++ );
    }
    return Position;
}
