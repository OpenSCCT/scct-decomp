// versus_ubi_match_results.cpp -- the ubi.com library: starting to collect a match's results

#include "versus_ubi_match_results.h"

// UbiClients: the object behind clGLClient, as much of it as this file uses; the whole class is
// in versus_ubi_clients.h, whose containers are written another way.
class UbiClients {
public:
    bool OpenResults( int Id );

    unsigned char unk_000[0x160];
    clMatchResults* MatchResults;
};

// UbiClients::OpenResults: starts to collect the results of a match.
bool UbiClients::OpenResults( int Id )
{
    if ( MatchResults != 0 ) {
        return false;
    }
    MatchResults = new clMatchResults( Id );
    return true;
}
