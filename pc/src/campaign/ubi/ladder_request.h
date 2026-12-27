// ladder_request.h -- a request for part of a ladder of the ubi.com service

#ifndef CAMPAIGN_UBI_LADDER_REQUEST_H
#define CAMPAIGN_UBI_LADDER_REQUEST_H

#include "allocation.h"

extern "C" char* __cdecl strncpy( char* Target, const char* Source, size_t Size );

// CLadderCondition: a condition the entries of a ladder must meet. What is in it is unknown.
struct CLadderCondition {
    unsigned char unk_0[0x8c];
};

// The class name is in the program's type information; the names of the members are invented.
class CLadderRequest : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { NameSize = 0x20, TextSize = 0x80 };

    // Kind: which places are asked for. guess: read off what each request carries.
    enum { FromPlace = 0, AroundPlayer = 1, OfPlayers = 2, OfRange = 3, OfExactPlayers = 4 };

    // Flags: which limits were set. guess: read off SetConditions.
    enum { HasGroup = 1, HasConditions = 2, HasFields = 4 };

    CLadderRequest( const char* InName, int In2c, int In30 );
    virtual ~CLadderRequest();

    void SetLadder( const char* InName, int In2c, int In30 );
    bool AskPlaces( int InFirst, int InCount );
    bool AskPlayer( const char* PlayerName, int InCount );
    bool AskPlayers( const char** PlayerNames, unsigned int InCount, bool bExact );
    bool AskRange( int InFirst, int InCount );
    bool SetGroup( const char* InGroup, bool InC9 );
    bool SetConditions( const CLadderCondition** NewConditions, unsigned int InCount );
    bool SetFields( const char** FieldNames, unsigned int InCount );
    void GetName( char* Target );
    void GetGroup( char* Target );
    void Clear();

    // Empties the request without freeing anything.
    void Init()
    {
        Flags = 0;
        Count = 0;
        First = 0;
        Players = 0;
        unk_c9 = false;
        Conditions = 0;
        ConditionCount = 0;
        Fields = 0;
        FieldCount = 0;
        AskRange( 0, 10 );
    }

    // Frees the list of player names, which ends with a null pointer.
    void FreePlayers()
    {
        if ( Players != 0 ) {
            for ( int i = 0; Players[i] != 0; i++ ) {
                UbiRelease( Players[i] );
            }
            UbiRelease( Players );
        }
    }

    char Name[NameSize + 1];
    unsigned int unk_2c;
    unsigned int unk_30;
    int Kind;
    unsigned int Flags;
    unsigned int Count;
    unsigned int First;
    char** Players;
    char Group[TextSize + 1];
    bool unk_c9;
    CLadderCondition** Conditions;
    unsigned int ConditionCount;
    char** Fields;
    unsigned int FieldCount;
};

#endif
