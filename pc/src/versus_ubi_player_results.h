// versus_ubi_player_results.h -- what the ubi.com library sends of one player at the end of a match
//
// clPlayerResults is named by the type information of the image; the names of its members are
// invented. Include one of the headers with the library's containers first.

#ifndef VERSUS_UBI_PLAYER_RESULTS_H
#define VERSUS_UBI_PLAYER_RESULTS_H

class clDataList;

// clPlayerResults: numbered values of one player.
class clPlayerResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    typedef ExtAlloc::map<unsigned int, int, _STL::less<unsigned int> > ValueMap;

    clPlayerResults();

    virtual ~clPlayerResults()
    {
    }

    void SetName( const char* InName )
    {
        strncpy( Name, InName, sizeof( Name ) );
    }

    void Set( unsigned int ValueId, int Value );
    clDataList* Store( clDataList* Output );

    ValueMap Values;
    char Name[16];
    int LastId;
    int Count;
    int Mask;
};

#endif
