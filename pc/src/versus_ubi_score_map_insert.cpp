// versus_ubi_score_map_insert.cpp -- insertion near a position in a map from a number to a value

#include "versus_ubi_stl.h"

typedef _STL::map<unsigned int, int, _STL::less<unsigned int>,
    ExtAlloc::Allocator<_STL::pair<const unsigned int, int> > > ValueMap;

// Scaffolding, not part of the unit: a use of the map that makes the compiler emit
// Rb_tree::insert_unique( iterator, const V& ) from versus_ubi_stl.h. In the original that use
// is clPlayerResults::Set (0x26df30).
ValueMap::iterator Driver_InsertValue( ValueMap& Values, ValueMap::iterator Position,
    const ValueMap::value_type& Value )
{
    return Values.insert( Position, Value );
}
