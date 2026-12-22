// versus_mgm_link_maps.cpp -- the maps an area link keeps of the texts and images it replaces

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// std::map<MgmId, MagmaWideString> and std::map<MgmId, INT>: every member of their trees.
template class std::_Tree<std::_Tmap_traits<MgmId, MagmaWideString, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, MagmaWideString> >, false> >;
template class std::_Tree<std::_Tmap_traits<MgmId, INT, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, INT> >, false> >;
