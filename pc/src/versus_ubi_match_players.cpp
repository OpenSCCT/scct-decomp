// versus_ubi_match_players.cpp -- the results of a match by player in the ubi.com library

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_match_players.h"

template class ExtAlloc::Allocator<_STL::pair<const unsigned int, int> >;

// FAKEMATCH: the original is code earlier in the same file that destroys an
// OverrideAllocOperators and the allocator above; 0x26D6C0 and 0x26DA00 shows it by not
// unwinding them. Not found yet.
void DestroyDataList()
{
    clDataList Unused;
}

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

    for ( PlayerMap::iterator Position = Players.begin(); Position != Players.end(); ++Position ) {
        ( *Position ).second.Store( &Row );
        Output->Add( Row );
    }
    return Output;
}
