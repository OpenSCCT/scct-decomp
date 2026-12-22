// versus_ubi_match_results.h -- the results of a match in the ubi.com library
//
// clMatchResults, clPlayerResults and the containers are named by the program's type
// information; the names of their members are invented.

#ifndef VERSUS_UBI_MATCH_RESULTS_H
#define VERSUS_UBI_MATCH_RESULTS_H

#include "versus_ubi_group_stl.h"

namespace _STL {
    // string: as much of the library's string as a key needs.
    class string {
    public:
        ~string()
        {
            UbiRelease( Start );
        }

        char* Start;
        char* Finish;
        char* EndOfStorage;
    };

    bool operator<( const string& A, const string& B );
}

// clPlayerResults: the results of one player, each under its number.
class clPlayerResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clPlayerResults()
    {
    }

    ExtAlloc::map<int, int, _STL::less<int> > Values;
    char Name[0x10];
    int unk_28;
    int unk_2c;
    int unk_30;
};

// clMatchResults: the results of a match, player by player.
class clMatchResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clMatchResults( int InId )
        : Id( InId )
        , unk_1c( 0 )
    {
    }

    virtual ~clMatchResults()
    {
    }

    ExtAlloc::map<_STL::string, clPlayerResults, _STL::less<_STL::string> > Players;
    int Id;
    int unk_1c;
};

#endif
