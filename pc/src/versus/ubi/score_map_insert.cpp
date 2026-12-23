// score_map_insert.cpp -- insertion near a position in a map from a number to a value

#include "../lib/stlport/stlport_tree.h"
#include "message_data.h"
#include "player_results.h"

// Scaffolding, not part of the unit: a use of the map that makes the compiler emit
// _Rb_tree::insert_unique( iterator, const V& ) from lib/stlport/stlport_tree.h. In the original
// that use is clPlayerResults::Set (0x26df30).
clPlayerResults::ValueMap::iterator Driver_InsertValue( clPlayerResults::ValueMap& Values,
    clPlayerResults::ValueMap::iterator Position, const clPlayerResults::ValueMap::value_type& Value )
{
    return Values.insert( Position, Value );
}
