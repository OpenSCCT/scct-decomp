// match_results_read.cpp -- the results of a match in the ubi.com library: reading them from a message

#include "../lib/stlport/stlport_tree.h"
#include "debug_print.h"
#include "empty_text.h"
#include "message_data.h"
#include "match_players.h"
#include "player_results.h"

// clMatchResults::Load: takes the match and its players from a message.
bool clMatchResults::Load( const clDataList* Input )
{
    Players.clear();
    Input->GetNumber( &MatchId, 0 );
    Input->GetNumber( &unk_1c, 1 );

    clPlayerResults Player;
    clDataList Row;
    int i = 2;

    while ( Input->GetList( &Row, i++ ) ) {
        Player.Load( &Row );
        Players.insert( _STL::make_pair( (const char*)Player.Name, Player ) );
    }
    return true;
}

// clMatchResults::Print
void clMatchResults::Print()
{
    PlayerMap::iterator Position;

    UbiDebugPrint( "*****************\n" );
    UbiDebugPrint( "Match ID: %d\n", MatchId );
    UbiDebugPrint( "Match State: %d\n", unk_1c );
    for ( Position = Players.begin(); Position != Players.end(); ++Position ) {
        ( *Position ).second.Print();
    }
}

// clPlayerResults::Compare: which parts of two results differ, one bit for each.
int clPlayerResults::Compare( const clPlayerResults* Other ) const
{
    int Differences = 0;

    if ( LastId != Other->LastId ) {
        Differences |= 1;
    }
    if ( Count != Other->Count ) {
        Differences |= 2;
    }
    if ( Mask != Other->Mask ) {
        Differences |= 4;
    }

    ValueMap::const_iterator Position = Values.begin();
    ValueMap::const_iterator OtherPosition = Other->Values.begin();

    for ( ; Position != Values.end() && OtherPosition != Other->Values.end();
          ++Position, ++OtherPosition ) {
        if ( ( *Position ).second != ( *OtherPosition ).second ) {
            return Differences | 8;
        }
    }
    return Differences;
}

// clPlayerResults::Print
void clPlayerResults::Print()
{
    ValueMap::iterator Position;

    UbiDebugPrint( "_____________\n" );
    UbiDebugPrint( "Player Name: %s\n", Name );
    UbiDebugPrint( "Max Field ID: %d\n", LastId );
    UbiDebugPrint( "Nb Fields Set: %d\n", Count );
    UbiDebugPrint( "Field Mask: %x\n", Mask );
    for ( Position = Values.begin(); Position != Values.end(); ++Position ) {
        UbiDebugPrint( "\t%d\t%d\n", ( *Position ).first, ( *Position ).second );
    }
}
