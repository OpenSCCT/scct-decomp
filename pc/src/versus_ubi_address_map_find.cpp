// versus_ubi_address_map_find.cpp -- the find of the map of named addresses, and the
// functions of its list of numbers

#include "versus_ubi_address_map.h"

typedef _STL::pair<const int, UbiAddress> UbiAddressEntry;

template class _STL::Rb_tree<int, UbiAddressEntry, _STL::Select1st<UbiAddressEntry, int>,
    _STL::less<int>, ExtAlloc::Allocator<UbiAddressEntry> >;
template class ExtAlloc::list<int>;

// distance: counts the elements between two positions of a list.
typedef _STL::List_iterator<int, _STL::Nonconst_traits<int> > UbiNumberIterator;
template int _STL::distance( const UbiNumberIterator& First, const UbiNumberIterator& Last );
