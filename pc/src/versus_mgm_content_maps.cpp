// versus_mgm_content_maps.cpp -- the maps a Magma text content keeps

#include "versus_magma_library.h"
#include "versus_mgm_content_maps.h"

template class std::_Tree<std::_Tmap_traits<INT, MagmaWideString, std::less<INT>,
    MagmaAllocator<std::pair<const INT, MagmaWideString> >, false> >;
template class std::_Tree<std::_Tmap_traits<INT, INT, std::less<INT>,
    MagmaAllocator<std::pair<const INT, INT> >, false> >;
template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;
