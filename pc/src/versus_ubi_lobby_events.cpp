// versus_ubi_lobby_events.cpp -- the lobby client of the ubi.com library: messages for the game
//
// Each waits for a message type, takes the message apart and calls the callback for it. The names
// are invented, see versus_ubi_lobby_events.h.

#include "versus_ubi_lobby_events.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

namespace _STL {
    // copy: moves bytes and gives back the end of the copy.
    inline char* copy( const char* First, const char* Last, char* Result )
    {
        return (char*)copy_trivial( First, Last, Result );
    }
}

// FAKEMATCH: the original is an earlier function of the lobby client that owns clDataLists. The
// compiler lays out the first function of a file that destroys them differently from all later
// ones. This empty one takes that place, with
// enough lists that a destructor is called and not expanded. No unit is recorded from it.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
    clDataList Third;
}

// LobbyClient::OnMessage33: somebody left rooms.
bool LobbyClient::OnMessage33()
{
    int RoomId;
    clDataList Values;
    clDataList Unused;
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

// LobbyClient::OnMessage45
bool LobbyClient::OnMessage45()
{
    clDataList* Values;
    char Name[0x10];
    unsigned short Number;

    WaitFor( 0x45 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetText( Name, 0, 0x10 ) ) {
        return false;
    }
    if ( !Values->GetNumber( &Number, 1 ) ) {
        return false;
    }
    Callbacks->OnNameNumber( Name, Number );
    return true;
}

// LobbyClient::OnMessage2e
bool LobbyClient::OnMessage2e()
{
    char* Block = 0;
    int BlockSize = 0;
    unsigned short Result;
    clDataList* Values;
    clDataList* Answer;
    clDataBin* Bytes;
    int First;
    int Second;

    WaitFor( 0x2e );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Result, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetList( &Answer, 1 ) ) {
        return false;
    }
    switch ( Result ) {
    case MESSAGE_SUCCESS:
        First = 0;
        if ( !Answer->GetNumber( &Second, 0 ) ) {
            return false;
        }
        if ( !Answer->GetBinary( &Bytes, 1 ) ) {
            return false;
        }
        BlockSize = Bytes->ByteSize();
        Block = (char*)UbiAllocate( BlockSize + 1 );
        _STL::copy( Bytes->begin(), Bytes->end(), Block );
        Block[BlockSize] = 0;
        break;
    case MESSAGE_FAILURE:
        if ( !Answer->GetNumber( &First, 0 ) ) {
            return false;
        }
        if ( !Answer->GetNumber( &Second, 1 ) ) {
            return false;
        }
        break;
    default:
        return false;
    }
    Callbacks->OnAnswer2e( Result, First, Block, BlockSize, Second, Message->ServerId );
    UbiRelease( Block );
    return true;
}

// LobbyClient::OnMessage97: the flags of the members of a room.
bool LobbyClient::OnMessage97()
{
    int RoomId;
    clDataList Values;
    clDataList Item;
    unsigned short Type;
    char Name[0x21];
    unsigned char Flag;

    WaitFor( 0x97 );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != 0x97 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }

    int Index = 1;
    bool bFound = Values.GetList( &Item, Index++ );

    while ( bFound ) {
        if ( !Item.GetText( Name, 0 ) ) {
            return false;
        }
        if ( !Item.GetNumber( &Flag, 1 ) ) {
            return false;
        }

        bool bFlag = Flag != 0;

        Callbacks->OnMemberFlag( RoomId, ServerId, Name, bFlag );
        bFound = Values.GetList( &Item, Index++ );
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

// LobbyClient::OnMessage6a: pairs of numbers under a name; a pair of zeros ends them.
bool LobbyClient::OnMessage6a()
{
    int Second;
    clDataList Values;
    clDataList Item;
    char Name[0x10];
    int First;

    WaitFor( 0x6a );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }

    int Index = 1;

    while ( Values.GetList( &Item, Index++ ) ) {
        Item.GetNumber( &First, 0 );
        Item.GetNumber( &Second, 1 );
        Callbacks->OnNameEntry( Name, Second, First );
    }
    Callbacks->OnNameEntry( Name, 0, 0 );
    return true;
}
