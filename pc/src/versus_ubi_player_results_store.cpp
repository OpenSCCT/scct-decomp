// versus_ubi_player_results_store.cpp -- writes the results of a player as a list of data

#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_player_results.h"

typedef ExtAlloc::map<unsigned int, int> ValueMap;

// FAKEMATCH: the original is code earlier in the same file that destroys an
// OverrideAllocOperators; 0x26E090 shows it by not
// unwinding the one of its list. Not found yet.
void DestroyDataList()
{
    clDataList Unused;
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

    for ( ValueMap::iterator Position = Values.begin(); Position != Values.end(); ++Position ) {
        Row.Add( ( *Position ).second );
    }
    Output->Add( Row );
    return Output;
}
