// versus_ubi_player_results.cpp -- the numbered values of a player in the ubi.com library

#include <string.h>

#include "versus_ubi_result_stl.h"
#include "versus_ubi_player_results.h"

typedef ExtAlloc::map<unsigned int, int, _STL::less<unsigned int> > ValueMap;

// The library's empty string.
extern char EmptyText[];

// clPlayerResults::clPlayerResults
clPlayerResults::clPlayerResults()
    : LastId( 0 )
    , Count( 0 )
{
    strcpy( Name, EmptyText );
    Mask = 0;
}

// clPlayerResults::Set: keeps a value and notes its number.
void clPlayerResults::Set( unsigned int ValueId, int Value )
{
    if ( ValueId > LastId ) {
        LastId = ValueId;
    }
    if ( ( Mask & ( 1 << ValueId ) ) == 0 ) {
        Count++;
    }
    Mask |= 1 << ValueId;
    if ( !Values.insert( _STL::pair<const unsigned int, int>( ValueId, Value ) ).second ) {
        Values[ValueId] = Value;
    }
}
