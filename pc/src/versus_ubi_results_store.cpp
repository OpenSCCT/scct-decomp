// versus_ubi_results_store.cpp -- writes the results of a match and of a player as lists of data

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_match_players.h"

typedef ExtAlloc::map<unsigned int, int> ValueMap;

// FAKEMATCH: the original is code earlier in the same file that destroys an
// OverrideAllocOperators; 0x26d6c0 and 0x26e090 show it by not unwinding the one of their list.
// Not found yet.
void DestroyDataList()
{
    clDataList Unused;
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
