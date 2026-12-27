// ladder_request.cpp -- a request for part of a ladder of the ubi.com service

#include "ladder_request.h"

// CLadderRequest::CLadderRequest: asks for the first ten places of a ladder.
CLadderRequest::CLadderRequest( const char* InName, int In2c, int In30 )
{
    strncpy( Name, InName, NameSize );
    Name[NameSize] = 0;
    unk_2c = In2c;
    unk_30 = In30;
    Init();
}

// CLadderRequest::~CLadderRequest
CLadderRequest::~CLadderRequest()
{
    Clear();
}

// CLadderRequest::SetLadder: names another ladder.
void CLadderRequest::SetLadder( const char* InName, int In2c, int In30 )
{
    strncpy( Name, InName, NameSize );
    Name[NameSize] = 0;
    unk_2c = In2c;
    unk_30 = In30;
}

// CLadderRequest::AskPlayer: asks for the places around one player.
bool CLadderRequest::AskPlayer( const char* PlayerName, int InCount )
{
    if ( InCount == 0 ) {
        return false;
    }
    Kind = AroundPlayer;
    FreePlayers();
    Players = (char**)UbiAllocate( 2 * sizeof( char* ) );
    Players[0] = (char*)UbiAllocate( TextSize + 1 );
    Players[1] = 0;
    strncpy( Players[0], PlayerName, TextSize );
    Players[0][TextSize] = 0;
    Count = InCount;
    return true;
}

// CLadderRequest::AskPlayers: asks for the places of the players named.
bool CLadderRequest::AskPlayers( const char** PlayerNames, unsigned int InCount, bool bExact )
{
    if ( InCount == 0 ) {
        return false;
    }
    Kind = bExact ? OfExactPlayers : OfPlayers;
    FreePlayers();
    Players = (char**)UbiAllocate( ( InCount + 1 ) * sizeof( char* ) );
    for ( unsigned int i = 0; i < InCount; i++ ) {
        Players[i] = (char*)UbiAllocate( TextSize + 1 );
        strncpy( Players[i], PlayerNames[i], TextSize );
        Players[i][TextSize] = 0;
    }
    Players[InCount] = 0;
    Count = InCount;
    return true;
}

// CLadderRequest::AskRange: asks for a number of places from one on.
bool CLadderRequest::AskRange( int InFirst, int InCount )
{
    if ( InCount == 0 ) {
        return false;
    }
    Kind = OfRange;
    First = InFirst;
    Count = InCount;
    return true;
}

// CLadderRequest::SetGroup: limits the request to one group.
bool CLadderRequest::SetGroup( const char* InGroup, bool InC9 )
{
    Flags |= HasGroup;
    strncpy( Group, InGroup, TextSize );
    Group[TextSize] = 0;
    unk_c9 = InC9;
    return true;
}

// CLadderRequest::SetFields: names the fields the answer should hold.
bool CLadderRequest::SetFields( const char** FieldNames, unsigned int InCount )
{
    if ( InCount == 0 ) {
        return false;
    }
    Flags |= HasFields;
    Fields = (char**)UbiAllocate( InCount * sizeof( char* ) );
    for ( unsigned int i = 0; i < InCount; i++ ) {
        Fields[i] = (char*)UbiAllocate( TextSize + 1 );
        strncpy( Fields[i], FieldNames[i], TextSize );
        Fields[i][TextSize] = 0;
    }
    FieldCount = InCount;
    return true;
}

// CLadderRequest::GetName: copies the ladder's name.
void CLadderRequest::GetName( char* Target )
{
    strncpy( Target, Name, NameSize );
}

// CLadderRequest::GetGroup: copies the group's name.
void CLadderRequest::GetGroup( char* Target )
{
    strncpy( Target, Group, TextSize );
}

// CLadderRequest::Clear: frees every list and starts again with the first ten places.
void CLadderRequest::Clear()
{
    unsigned int i;

    if ( Players != 0 ) {
        FreePlayers();
        Players = 0;
    }
    if ( Conditions != 0 ) {
        for ( i = 0; i < ConditionCount; i++ ) {
            UbiRelease( Conditions[i] );
        }
        UbiRelease( Conditions );
        Conditions = 0;
    }
    if ( Fields != 0 ) {
        for ( i = 0; i < FieldCount; i++ ) {
            UbiRelease( Fields[i] );
        }
        UbiRelease( Fields );
        Fields = 0;
    }
    Init();
}

// CLadderRequest::AskPlaces: asks for a number of places from one on.
bool CLadderRequest::AskPlaces( int InFirst, int InCount )
{
    if ( InCount == 0 ) {
        return false;
    }
    Kind = FromPlace;
    First = InFirst;
    Count = InCount;
    return true;
}

// CLadderRequest::SetConditions: names what the entries must meet.
bool CLadderRequest::SetConditions( const CLadderCondition** NewConditions, unsigned int InCount )
{
    if ( InCount == 0 ) {
        return false;
    }
    Flags |= HasConditions;
    Conditions = (CLadderCondition**)UbiAllocate( InCount * sizeof( CLadderCondition ) );
    for ( unsigned int i = 0; i < InCount; i++ ) {
        Conditions[i] = (CLadderCondition*)UbiAllocate( sizeof( CLadderCondition ) );
        *Conditions[i] = *NewConditions[i];
    }
    ConditionCount = InCount;
    return true;
}
