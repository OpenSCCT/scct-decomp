// versus_ubi_lobby_room_members.cpp -- the lobby client of the ubi.com library: who is in a room
//
// The unwind section of OnMessage40 is recorded from this file. OnMessage40 has a record from
// versus_ubi_lobby_events.cpp too, without the local that only the unwind code shows.
// OnMessage33 stands in front of it in the image; it is repeated here because the compiler lays
// out the first function of a file that destroys a clDataList differently from all later ones.

#include "versus_ubi_lobby_events.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

// LobbyClient::OnMessage33: the numbers of the groups somebody is a member of.
bool LobbyClient::OnMessage33()
{
    int RoomId;
    clDataList Values;
    clDataList Unused;   // NOTE: original constructs this and never uses it
    char Name[0x21];

    WaitFor( 0x33 );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0, 0x21 ) ) {
        return false;
    }

    int Index = 1;

    while ( Values.GetNumber( &RoomId, Index++ ) ) {
        Callbacks->OnMember( Name, RoomId, ServerId );
    }
    return true;
}

// LobbyClient::OnMessage40: the names of the members of a room.
bool LobbyClient::OnMessage40()
{
    int RoomId;
    clDataList Values;
    unsigned short Type;
    char Name[0x10];
    // The stack slots of the unwind code leave room for one more local here. Nothing reads it.
    // Its type is a guess.
    int Unused;

    memset( Name, 0, sizeof( Name ) );
    WaitFor( 0x40 );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x40 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }

    int Index = 1;
    bool bFound = Values.GetText( Name, Index++ );

    while ( bFound ) {
        Callbacks->OnMemberName( RoomId, ServerId, Name );
        bFound = Values.GetText( Name, Index++ );
    }
    return true;
}
