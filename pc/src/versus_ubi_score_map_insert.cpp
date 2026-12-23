// versus_ubi_score_map_insert.cpp -- insertion near a position in a map from a number to a value

#include "versus_stlport_tree.h"

typedef _STL::map<unsigned int, int, _STL::less<unsigned int>,
    ExtAlloc::Allocator<_STL::pair<const unsigned int, int> > > ValueMap;

// Scaffolding, not part of the unit: a use of the map that makes the compiler emit
// _Rb_tree::insert_unique( iterator, const V& ) from versus_stlport_tree.h. In the original that use
// is clPlayerResults::Set (0x26df30).
ValueMap::iterator Driver_InsertValue( ValueMap& Values, ValueMap::iterator Position,
    const ValueMap::value_type& Value )
{
    return Values.insert( Position, Value );
}
