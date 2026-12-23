// name_map.cpp -- the name-to-object map of the Magma library

#include "heap.h"
#include "contents.h"

class MgmObject;

typedef std::pair<const MagmaString, MgmObject *> MgmNamePair;

// std::map<MagmaString, MgmObject *>: every member of its tree.
template class std::_Tree<std::_Tmap_traits<MagmaString, MgmObject *, std::less<MagmaString>,
    MagmaAllocator<MgmNamePair>, false> >;
