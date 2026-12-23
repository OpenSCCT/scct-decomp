// versus_ubi_score_map_insert.cpp -- insertion near a position in a map from a number to a value

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_player_results.h"

// Scaffolding, not part of the unit: a use of the map that makes the compiler emit
// _Rb_tree::insert_unique( iterator, const V& ) from versus_stlport_tree.h. In the original that use
// is clPlayerResults::Set (0x26df30).
clPlayerResults::ValueMap::iterator Driver_InsertValue( clPlayerResults::ValueMap& Values,
    clPlayerResults::ValueMap::iterator Position, const clPlayerResults::ValueMap::value_type& Value )
{
    return Values.insert( Position, Value );
}
