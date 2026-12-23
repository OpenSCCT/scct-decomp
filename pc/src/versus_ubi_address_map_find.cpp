// versus_ubi_address_map_find.cpp -- the find of the map of named addresses, and the
// functions of its list of numbers

#include "versus_ubi_address_map.h"

typedef _STL::pair<const int, LobbyServerAddress> UbiAddressEntry;

template class _STL::_Rb_tree<int, UbiAddressEntry, _STL::_Select1st<UbiAddressEntry>,
    _STL::less<int>, ExtAlloc::Allocator<UbiAddressEntry> >;
template class ExtAlloc::list<int>;

// distance: counts the elements between two positions of a list.
typedef _STL::_List_iterator<int, _STL::_Nonconst_traits<int> > UbiNumberIterator;
template int __cdecl _STL::distance( const UbiNumberIterator& First, const UbiNumberIterator& Last );
