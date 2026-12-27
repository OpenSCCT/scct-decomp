// player_results_read.cpp: reading the results of one player from a data list

#include "../lib/stlport/stlport_tree.h"
#include "debug_print.h"
#include "empty_text.h"
#include "message_data.h"
#include "match_players.h"
#include "player_results.h"

// clPlayerResults::Load: takes the player and the values the mask names from a message.
bool clPlayerResults::Load( const clDataList* Input )
{
    Values.clear();
    Input->GetText( Name, 0, sizeof( Name ) );
    Input->GetNumber( &LastId, 1 );
    Input->GetNumber( &Count, 2 );
    Input->GetNumber( &Mask, 3 );

    unsigned int Bits = Mask;
    int Index = 0;

    for ( unsigned int i = 0; i < 32; i++ ) {
        if ( Bits & 1 ) {
            int Value = 0;
            clDataList Row;

            Input->GetList( &Row, 4 );
            Row.GetNumber( &Value, Index );
            Values.insert( _STL::make_pair( i, Value ) );
            Index++;
        }
        Bits >>= 1;
    }
    return true;
}
