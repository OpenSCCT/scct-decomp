// match_results.cpp -- the results of a match, by player, in the ubi.com library

#include "../lib/stlport/stlport_tree.h"
#include "../service/ubi_empty_text.h"
#include "message_data.h"
#include "match_players.h"
#include "player_results.h"

template class ExtAlloc::Allocator<_STL::pair<const unsigned int, int> >;

// clMatchResults::Set: keeps a value of a player, who is added when not known yet.
void clMatchResults::Set( const char* Player, unsigned int ValueId, int Value )
{
    PlayerMap::iterator Position;

    if ( ( Position = Players.find( clDataText( Player ) ) ) != Players.end() ) {
        ( *Position ).second.Set( ValueId, Value );
    } else {
        _STL::pair<PlayerMap::iterator, bool> Added
            = Players.insert( _STL::make_pair( Player, clPlayerResults() ) );

        ( *Added.first ).second.SetName( Player );
        ( *Added.first ).second.Set( ValueId, Value );
    }
}

// clMatchResults::Store: fills a list with the match and with a list for each player.
clDataList* clMatchResults::Store( clDataList* Output )
{
    if ( Output == 0 ) {
        return 0;
    }
    Output->RemoveAll();
    Output->Add( MatchId );
    Output->Add( unk_1c );

    clDataList Row;
    PlayerMap::iterator Position;

    for ( Position = Players.begin(); Position != Players.end(); ++Position ) {
        ( *Position ).second.Store( &Row );
        Output->Add( Row );
    }
    return Output;
}

// clPlayerResults::clPlayerResults
clPlayerResults::clPlayerResults()
    : LastId( 0 )
    , Count( 0 )
{
    strcpy( Name, GUbiEmptyText );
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

// clPlayerResults::Store: fills a list with the player and with a list of the values.
clDataList* clPlayerResults::Store( clDataList* Output )
{
    if ( Output == 0 ) {
        return 0;
    }
    Output->RemoveAll();
    Output->Add( Name );
    Output->Add( LastId );
    Output->Add( Count );
    Output->Add( Mask );

    clDataList Row;
    ValueMap::iterator Position;

    for ( Position = Values.begin(); Position != Values.end(); ++Position ) {
        Row.Add( ( *Position ).second );
    }
    Output->Add( Row );
    return Output;
}

