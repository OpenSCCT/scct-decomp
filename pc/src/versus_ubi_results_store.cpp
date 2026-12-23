// versus_ubi_results_store.cpp -- writes the results of a match as a list of data
//
// The compiler gives a clDataList more exception states in the first function of a file that destroys
// one. clMatchResults::Store is not that function in the image, so clPlayerResults::Store of
// versus_ubi_match_players.cpp is repeated here in front of it.

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_match_players.h"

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
