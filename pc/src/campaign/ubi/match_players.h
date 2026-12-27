// match_players.h -- the results of a match by player in the ubi.com library
//
// clMatchResults is named by the type information of the image; the names of its members are
// invented. Include one of the headers with the library's containers and its text first.

#ifndef CAMPAIGN_UBI_MATCH_PLAYERS_H
#define CAMPAIGN_UBI_MATCH_PLAYERS_H

#include "player_results.h"

// clMatchResults: the results of a match, by the name of the player.
class clMatchResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    typedef ExtAlloc::map<clDataText, clPlayerResults, _STL::less<clDataText> > PlayerMap;

    clMatchResults( int InMatchId )
        : MatchId( InMatchId )
        , unk_1c( 0 )
    {
    }

    virtual ~clMatchResults()
    {
    }

    void Set( const char* Player, unsigned int ValueId, int Value );
    clDataList* Store( clDataList* Output );
    bool Load( const clDataList* Input );
    void Print();

    void Clear()
    {
        Players.clear();
    }

    PlayerMap Players;
    int MatchId;
    int unk_1c;
};

#endif
