// lobby_messages.cpp -- the lobby client of the ubi.com library: messages for the game
//
// Each waits for a message type, takes the message apart and calls the callback for it. The names
// are invented, see ubi/lobby_events.h.

#include "lobby_events.h"

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

// FAKEMATCH: the originals are earlier functions of the lobby client that own clDataLists and
// clDataBins. The compiler keeps more exception states until it has compiled the constructors and
// destructors they call. These empty ones take that place, with enough objects that the calls are
// not expanded.
void UseDataLists()
{
    clDataList First;
    clDataList Second;
    clDataList Third;
    clDataList Fourth;
    clDataList Fifth;
    clDataList Sixth;
}

void UseDataBins()
{
    clDataBin First;
    clDataBin Second;
}

// LobbyClient::OnJoinRoom
bool LobbyClient::OnJoinRoom()
{
    unsigned char Result;
    int Error;
    char Name[0x81];
    int RoomId;
    int ServerId;

    memset( Name, 0, sizeof( Name ) );
    if ( ReadJoinRoom( &Result, &Error, Name, &RoomId, &ServerId ) ) {
        Callbacks->OnJoinRoom( Result, Error, Name, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnJoinLobby
bool LobbyClient::OnJoinLobby()
{
    unsigned char Result;
    int Error;
    char Name[0x81];
    int GroupId;
    int ServerId;

    memset( Name, 0, sizeof( Name ) );
    if ( ReadJoinLobby( &Result, &Error, Name, &GroupId, &ServerId ) ) {
        Callbacks->OnJoinLobby( Result, Error, Name, GroupId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnPlayerJoined: somebody joined a room, with a block of bytes about him.
bool LobbyClient::OnPlayerJoined()
{
    clDataList Values;
    unsigned short Flags = 0;
    clDataBin Bytes;
    unsigned short Type;
    char Name[0x21];
    unsigned char Flag;
    int RoomId;
    char Address[0x81];
    char LocalAddress[0x81];

    WaitFor( LOBBY_PLAYER_JOINED );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != LOBBY_PLAYER_JOINED ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Flag, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &RoomId, 2 ) ) {
        return false;
    }
    if ( !Values.GetText( Address, 3 ) ) {
        return false;
    }
    if ( !Values.GetText( LocalAddress, 4 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Bytes, 5 ) ) {
        return false;
    }

    char* Info;
    int InfoSize = Bytes.size();

    if ( InfoSize != 0 ) {
        Info = (char*)UbiAllocate( InfoSize + 1 );
        _STL::uninitialized_copy( Bytes.begin(), Bytes.end(), Info );
        Info[InfoSize] = 0;
    } else {
        Info = 0;
    }
    Values.GetNumber( &Flags, 6 );
    Callbacks->OnPlayerJoined( Name, Flag != 0, &RoomId, 1, ServerId, Address, LocalAddress,
        0xffff, Info, InfoSize, true, Flags );
    UbiRelease( Info );
    return true;
}

// LobbyClient::OnPlayerLeft: somebody left rooms.
bool LobbyClient::OnPlayerLeft()
{
    int GroupId;
    clDataList Values;
    clDataList Unused;   // NOTE: original constructs this and never uses it
    char Name[0x21];

    WaitFor( LOBBY_PLAYER_LEFT );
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

    while ( Values.GetNumber( &GroupId, Index++ ) ) {
        Callbacks->OnPlayerLeft( Name, GroupId, ServerId );
    }
    return true;
}

// LobbyClient::OnMasterChanged
bool LobbyClient::OnMasterChanged()
{
    int RoomId;
    int ServerId;
    char Name[0x10];
    char Address[0x81];
    char LocalAddress[0x81];

    memset( Address, 0, sizeof( Address ) );
    memset( LocalAddress, 0, sizeof( LocalAddress ) );
    if ( ReadMasterChanged( &RoomId, &ServerId, Name, Address, LocalAddress ) ) {
        Callbacks->OnMasterChanged( RoomId, ServerId, Name, Address, LocalAddress );
        return true;
    }
    return false;
}

// LobbyClient::OnPlayerStatusChanged
bool LobbyClient::OnPlayerStatusChanged()
{
    clDataList* Values;
    char Name[0x10];
    unsigned short Flags;

    WaitFor( LOBBY_PLAYER_STATUS_CHANGED );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values->GetText( Name, 0, 0x10 ) ) {
        return false;
    }
    if ( !Values->GetNumber( &Flags, 1 ) ) {
        return false;
    }
    Callbacks->OnPlayerStatusChanged( Name, Flags );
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
    Callbacks->OnMessage2e( Result, First, Block, BlockSize, Second, Message->ServerId );
    UbiRelease( Block );
    return true;
}

// LobbyClient::OnMemberList: the flags of the members of a room.
bool LobbyClient::OnMemberList()
{
    int RoomId;
    clDataList Values;
    clDataList Item;
    unsigned short Type;
    char Name[0x21];
    unsigned char Flag;

    WaitFor( LOBBY_MEMBER_LIST );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != LOBBY_MEMBER_LIST ) {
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

        Callbacks->OnMemberList( RoomId, ServerId, Name, bFlag );
        bFound = Values.GetList( &Item, Index++ );
    }
    return true;
}

// LobbyClient::OnBannedPlayerList: the names of the members of a room.
bool LobbyClient::OnBannedPlayerList()
{
    int RoomId;
    clDataList Values;
    unsigned short Type;
    char Name[0x10];
    // The stack slots of the unwind code leave room for one more local here. Nothing reads it.
    // Its type is a guess.
    int Unused;

    memset( Name, 0, sizeof( Name ) );
    WaitFor( LOBBY_BANNED_PLAYER_LIST );
    if ( Message == 0 ) {
        return false;
    }
    Message->Data->GetNumber( &Type, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Type != LOBBY_BANNED_PLAYER_LIST ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }

    int Index = 1;
    bool bFound = Values.GetText( Name, Index++ );

    while ( bFound ) {
        Callbacks->OnBannedPlayerList( RoomId, ServerId, Name );
        bFound = Values.GetText( Name, Index++ );
    }
    return true;
}

// LobbyClient::OnRoomClosed
bool LobbyClient::OnRoomClosed()
{
    int RoomId;
    int ServerId;
    char Text[0x81];

    memset( Text, 0, sizeof( Text ) );
    if ( ReadRoomClosed( &RoomId, &ServerId, Text ) ) {
        Callbacks->OnRoomClosed( RoomId, ServerId, Text );
        return true;
    }
    return false;
}

// LobbyClient::OnPlayerInfoChanged
bool LobbyClient::OnPlayerInfoChanged()
{
    clDataBin Bytes;
    clDataList Values;
    char Name[0x10];

    WaitFor( LOBBY_PLAYER_INFO_CHANGED );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Bytes, 1 ) ) {
        return false;
    }

    char* Info = 0;
    int InfoSize = Bytes.size();

    if ( InfoSize != 0 ) {
        Info = (char*)UbiAllocate( InfoSize + 1 );
        memset( Info, 0, InfoSize + 1 );
        if ( !Values.GetBytes( Info, InfoSize, 1 ) ) {
            return false;
        }
    }
    Callbacks->OnPlayerInfoChanged( Name, Info, InfoSize );
    if ( Info != 0 ) {
        UbiRelease( Info );
    }
    return true;
}

// LobbyClient::OnGetPlayerGroup: pairs of numbers under a name; a pair of zeros ends them.
bool LobbyClient::OnGetPlayerGroup()
{
    int GroupId;
    clDataList Values;
    clDataList Item;
    char Name[0x10];
    int ServerId;

    WaitFor( LOBBY_GET_PLAYER_GROUP );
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
        Item.GetNumber( &ServerId, 0 );
        Item.GetNumber( &GroupId, 1 );
        Callbacks->OnGetPlayerGroup( Name, GroupId, ServerId );
    }
    Callbacks->OnGetPlayerGroup( Name, 0, 0 );
    return true;
}

// LobbyClient::OnMatchResults: lists of numbers, each under a name, or the error of the request.
bool LobbyClient::OnMatchResults()
{
    clDataList Values;
    clDataList Answer;
    unsigned char Result = MESSAGE_FAILURE;
    unsigned int MatchId = 0;
    int Error;
    unsigned Count;
    LobbyNumberList* Results = 0;

    WaitFor( LOBBY_MATCH_RESULTS );
    if ( Message == 0 || !Message->Data->GetList( &Values, 1 ) || !Values.GetNumber( &MatchId, 0 )
        || !Values.GetNumber( &Result, 1 ) || !Values.GetList( &Answer, 2 ) ) {
        return false;
    }
    Error = 0;
    if ( Result == MESSAGE_SUCCESS ) {
        Count = Answer.Count();
        if ( Count == 0 ) {
            Result = MESSAGE_FAILURE;
            Error = 0x41;
        } else {
            Results = (LobbyNumberList*)UbiAllocate( Count * sizeof( LobbyNumberList ) );
            for ( unsigned i = 0; i != Count; i++ ) {
                clDataList Item;
                clDataList Numbers;
                LobbyNumberList* List = &Results[i];

                if ( !Answer.GetList( &Item, i ) || !Item.GetText( List->Name, 0, 0x21 )
                    || !Item.GetList( &Numbers, 1 ) ) {
                    UbiRelease( Results );
                    Results = 0;
                    Count = 0;
                    Result = MESSAGE_FAILURE;
                    Error = 0x41;
                    break;
                } else {
                    List->Count = Numbers.Count();
                    List->Numbers = (int*)UbiAllocate( List->Count * sizeof( int ) );
                    for ( int k = 0; k != List->Count; k++ ) {
                        Numbers.GetNumber( &List->Numbers[k], k );
                    }
                }
            }
        }
        Callbacks->OnMatchResults( MatchId, Result, Error, Results, Count );
        if ( Results != 0 ) {
            for ( unsigned i = 0; i != Count; i++ ) {
                UbiRelease( Results[i].Numbers );
            }
            UbiRelease( Results );
        }
    } else {
        Answer.GetNumber( &Error, 0 );
        Callbacks->OnMatchResults( MatchId, Result, Error, 0, 0 );
    }
    return true;
}
