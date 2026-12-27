// lobby_answers.cpp -- the lobby answers of the ubi.com library
//
// Each waits for a message type, takes the answer apart and gives its values back. The names are
// invented: a reader is named after the number of its message type.

#include "empty_text.h"
#include "lobby_client.h"
#include "../lib/stlport/vector_members.h"

extern "C" char* __cdecl strcpy( char* To, const char* From );

// LobbyClient::CheckReply: the same as in lobby_client.cpp. The compiler lays out the exception
// states of a clDataList differently in the first function of a file that destroys one.
bool LobbyClient::CheckReply( unsigned short MessageType, unsigned char* Result, int* Error )
{
    clDataList Values;
    unsigned short Kind;
    unsigned short AnsweredType;

    if ( Message == 0 || Message->Type != MESSAGE_LOBBY ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Kind, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *Result = (unsigned char)Kind;
    if ( !Values.GetNumber( &AnsweredType, 0 ) || AnsweredType != MessageType ) {
        return false;
    }
    switch ( *Result ) {
    case MESSAGE_SUCCESS:
        return true;
    case MESSAGE_FAILURE: {
        clDataList Answer;

        if ( !Values.GetList( &Answer, 1 ) ) {
            return false;
        }
        return Answer.GetNumber( Error, 0 );
    }
    }
    return false;
}

// LobbyClient::ReadLobbyLogin
bool LobbyClient::ReadLobbyLogin( unsigned char* Result, int* Error )
{
    WaitFor( LOBBY_LOGIN );
    return CheckReply( LOBBY_LOGIN, Result, Error ) ? true : false;
}

// LobbyClient::EnterAddedRoom
bool LobbyClient::EnterAddedRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
    int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host,
    char* unk_a8, char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers,
    int* Port )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Info, InfoSize, MaxPlayers, NumPlayers, Port ) ) {
        return false;
    }
    Connection->AddRoom( *GroupId, *ServerId );
    return true;
}

// LobbyClient::EnterAddedRoom
bool LobbyClient::EnterAddedRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
    int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
    char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
    unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
    int* Port )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, RoomId, ServerId, GroupId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers, MaxVisitors, NumVisitors,
            Address, LocalAddress, Port ) ) {
        return false;
    }
    Connection->AddRoom( *RoomId, *ServerId );
    return true;
}

// LobbyClient::EnterRoom
bool LobbyClient::EnterRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
    int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host,
    char* unk_a8, char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers,
    int* Port )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Info, InfoSize, MaxPlayers, NumPlayers, Port ) ) {
        return false;
    }
    Connection->AddRoom( *GroupId, *ServerId );
    return true;
}

// LobbyClient::EnterRoom
bool LobbyClient::EnterRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
    int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
    char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
    unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
    int* Port )
{
    if ( Connection == 0 ) {
        return false;
    }
    if ( !ReadRoom( Data, Kind, Name, RoomId, ServerId, GroupId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers, MaxVisitors, NumVisitors,
            Address, LocalAddress, Port ) ) {
        return false;
    }
    Connection->AddRoom( *RoomId, *ServerId );
    return true;
}

// LobbyClient::ReadGetGroupInfo
bool LobbyClient::ReadGetGroupInfo( unsigned char* Result, int* Error, int* GroupId )
{
    clDataList Values;
    clDataList Answer;

    if ( Connection == 0 ) {
        return false;
    }
    WaitFor( LOBBY_GET_GROUP_INFO );
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *Result = MESSAGE_FAILURE;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Answer.GetNumber( Error, 0 ) ) {
        return false;
    }
    if ( !Answer.GetNumber( GroupId, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadJoinLobby
bool LobbyClient::ReadJoinLobby( unsigned char* Result, int* Error, char* Name, int* GroupId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_JOIN_LOBBY );
    if ( !CheckReply( LOBBY_JOIN_LOBBY, Result, Error ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( GroupId, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Name, Index ) ) {
        strcpy( Name, GUbiEmptyText );
    }
    return true;
}

// LobbyClient::ReadJoinRoom
bool LobbyClient::ReadJoinRoom( unsigned char* Result, int* Error, char* Name, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_JOIN_ROOM );
    if ( !CheckReply( LOBBY_JOIN_ROOM, Result, Error ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Name, Index ) ) {
        strcpy( Name, GUbiEmptyText );
    }
    return true;
}

// LobbyClient::OnLobbyServerLogin: the answer of a lobby server the client logged on to.
bool LobbyClient::OnLobbyServerLogin()
{
    WaitFor( LOBBY_SERVER_LOGIN );
    if ( Message == 0 ) {
        return false;
    }

    clDataList Values;
    int ServerId;
    int LobbyId;

    Message->Data->GetList( &Values, 1 );
    switch ( Message->Type ) {
    case MESSAGE_SUCCESS:
        if ( !Values.GetNumber( &LobbyId, 0 ) ) {
            return false;
        }
        Connection->CloseWhenEmpty( LobbyId );
        SetConnected( true );
        break;
    case MESSAGE_FAILURE:
        if ( !Values.GetNumber( &ServerId, 0 ) ) {
            return false;
        }
        if ( !Values.GetNumber( &LobbyId, 1 ) ) {
            return false;
        }
        Connection->FailMessages( LobbyId, ServerId );
        break;
    }
    return true;
}

// LobbyClient::ReadJoinLobbyServer
bool LobbyClient::ReadJoinLobbyServer( unsigned char* Result, int* Error )
{
    clDataList Values;
    clDataList Answer;
    char Address[132];
    int Port;
    int LobbyId;

    WaitFor( LOBBY_JOIN_LOBBY_SERVER );
    if ( !CheckReply( LOBBY_JOIN_LOBBY_SERVER, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        if ( !Answer.GetNumber( &LobbyId, 1 ) ) {
            return false;
        }
        Connection->FailMessages( LobbyId, *Error );
    } else {
        if ( !Answer.GetNumber( &LobbyId, 0 ) ) {
            return false;
        }
        if ( !Answer.GetText( Address, 1 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( &Port, 2 ) ) {
            return false;
        }
        Connection->Connect( LobbyId, Address, Port, Flag, LocalPort );
    }
    return true;
}

// LobbyClient::ReadGroupRemoved
bool LobbyClient::ReadGroupRemoved( int* GroupId, int* ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Values;

    WaitFor( LOBBY_GROUP_REMOVED );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( GroupId, 0 ) ) {
        return false;
    }
    Connection->RemoveRoom( *GroupId, Message->ServerId );
    return true;
}

// LobbyClient::ReadPlayerLeft
bool LobbyClient::ReadPlayerLeft( char* Name, int* GroupId, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_PLAYER_LEFT );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0, 0x21 ) ) {
        return false;
    }
    if ( !Values.GetNumber( GroupId, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadCreateRoom
bool LobbyClient::ReadCreateRoom( unsigned char* Result, int* Error, char* Name, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_CREATE_ROOM );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( LOBBY_CREATE_ROOM, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        if ( !Answer.GetText( Name, 1 ) ) {
            return false;
        }
    } else {
        if ( !Answer.GetNumber( RoomId, 0 ) ) {
            return false;
        }
        if ( !Answer.GetText( Name, 1 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( ServerId, 2 ) ) {
            return false;
        }
        Connection->AddRoom( *RoomId, *ServerId );
    }
    return true;
}

// LobbyClient::ReadStartMatch
bool LobbyClient::ReadStartMatch( unsigned char* Result, int* Error, int* RoomId, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_START_MATCH );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_START_MATCH, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadMasterChanged
bool LobbyClient::ReadMasterChanged( int* RoomId, int* ServerId, char* First, char* Second,
    char* Third )
{
    clDataList Values;

    WaitFor( LOBBY_MASTER_CHANGED );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( First, 1 ) ) {
        return false;
    }
    Values.GetText( Second, 2 );
    Values.GetText( Third, 3 );
    return true;
}

// LobbyClient::ReadNewMaster
bool LobbyClient::ReadNewMaster( unsigned char* Result, int* Error, char* Name, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_NEW_MASTER );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( LOBBY_NEW_MASTER, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetText( Name, Index ) ) {
        return false;
    }
    if ( !Answer.GetNumber( RoomId, Index + 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadKickPlayer
bool LobbyClient::ReadKickPlayer( unsigned char* Result, int* Error, char* Name, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_KICK_PLAYER );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( LOBBY_KICK_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    if ( !Answer.GetText( Name, Index + 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadKicked
bool LobbyClient::ReadKicked( int* RoomId, int* ServerId, char* Reason )
{
    clDataList Values;

    WaitFor( LOBBY_KICKED );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( Reason, 1, 0x81 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadGroupConfigUpdate
bool LobbyClient::ReadGroupConfigUpdate( int* RoomId, int* ServerId, int* Flags )
{
    clDataList Values;

    WaitFor( LOBBY_GROUP_CONFIG_UPDATE );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( Flags, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadGetParentGroupId
bool LobbyClient::ReadGetParentGroupId( unsigned char* Result, int* Error, int* GroupId,
    int* ServerId, int* ParentId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_GET_PARENT_GROUP_ID );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_GET_PARENT_GROUP_ID, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        if ( !Answer.GetNumber( GroupId, 1 ) ) {
            return false;
        }
    } else {
        if ( !Answer.GetNumber( GroupId, 0 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( ParentId, 1 ) ) {
            return false;
        }
    }
    return true;
}

// LobbyClient::ReadLeaveGroup
bool LobbyClient::ReadLeaveGroup( unsigned char* Result, int* Error, int* GroupId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_LEAVE_GROUP );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_LEAVE_GROUP, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( GroupId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadMatchStarted
bool LobbyClient::ReadMatchStarted( int* RoomId, int* ServerId, unsigned int* MatchId )
{
    clDataList Values;

    WaitFor( LOBBY_MATCH_STARTED );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( MatchId, 1 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadUpdateGroupSettings
bool LobbyClient::ReadUpdateGroupSettings( unsigned char* Result, int* Error, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_UPDATE_GROUP_SETTINGS );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_UPDATE_GROUP_SETTINGS, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadSubmitMatchResults
bool LobbyClient::ReadSubmitMatchResults( unsigned char* Result, int* Error, int* MatchId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_SUBMIT_MATCH_RESULTS );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( LOBBY_SUBMIT_MATCH_RESULTS, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( MatchId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadUpdatePing: tells the game the address and port of every peer in the answer.
bool LobbyClient::ReadUpdatePing()
{
    clDataList Values;
    clDataList Peer;
    char Address[16];
    unsigned short Port = 0;
    int Index = 1;
    int RoomId;

    WaitFor( LOBBY_UPDATE_PING );
    if ( Message == 0 ) {
        return false;
    }

    int ServerId = Message->ServerId;

    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &RoomId, 0 ) ) {
        return false;
    }
    while ( Values.GetList( &Peer, Index ) ) {
        if ( !Peer.GetText( Address, 0 ) ) {
            return false;
        }
        if ( !Peer.GetNumber( &Port, 1 ) ) {
            return false;
        }
        Callbacks->OnUpdatePing( RoomId, ServerId, Address, Port );
        ++Index;
    }
    return true;
}

// LobbyClient::ReadStartGame
bool LobbyClient::ReadStartGame( unsigned char* Result, int* Error, int* RoomId, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_START_GAME );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_START_GAME, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadGameReady
bool LobbyClient::ReadGameReady( unsigned char* Result, int* Error, int* RoomId, int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_GAME_READY );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_GAME_READY, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadBinary: reads a number, a block of bytes, a short and two texts out of the
// current message. The size is not limited to what the block holds.
bool LobbyClient::ReadBinary( int* RoomId, int* ServerId, char* Info, const int* InfoSize,
    char* First, char* Second, unsigned short* Kind )
{
    clDataBin Block;
    clDataList Values;
    clDataList Answer;   // NOTE: original constructs this and never uses it

    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Block, 1 ) ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( *InfoSize != 0 ) {
        _STL::copy( Block.begin(), Block.begin() + *InfoSize, Info );
    }
    if ( !Values.GetNumber( Kind, 2 ) ) {
        return false;
    }
    if ( !Values.GetText( First, 3 ) ) {
        return false;
    }
    if ( !Values.GetText( Second, 4 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadUpdateGameInfo
bool LobbyClient::ReadUpdateGameInfo( unsigned char* Result, int* Error, int* RoomId,
    int* ServerId )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_UPDATE_GAME_INFO );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_UPDATE_GAME_INFO, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadBanPlayer
bool LobbyClient::ReadBanPlayer( unsigned char* Result, int* Error, int* RoomId, int* ServerId,
    char* Name )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_BAN_PLAYER );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_BAN_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Name, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadUnbanPlayer
bool LobbyClient::ReadUnbanPlayer( unsigned char* Result, int* Error, int* RoomId, int* ServerId,
    char* Name )
{
    clDataList Values;
    clDataList Answer;

    WaitFor( LOBBY_UNBAN_PLAYER );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !CheckReply( LOBBY_UNBAN_PLAYER, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }

    int Index = *Result != MESSAGE_SUCCESS;

    if ( !Answer.GetNumber( RoomId, Index++ ) ) {
        return false;
    }
    if ( !Answer.GetText( Name, Index ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadRoomClosed
bool LobbyClient::ReadRoomClosed( int* RoomId, int* ServerId, char* Text )
{
    clDataList Values;

    WaitFor( LOBBY_ROOM_CLOSED );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    if ( !Values.GetText( Text, 1, 0x81 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadMatchReady
bool LobbyClient::ReadMatchReady( int* RoomId, int* ServerId )
{
    clDataList Values;

    WaitFor( LOBBY_MATCH_READY );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( RoomId, 0 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadLobbyServerLeft
bool LobbyClient::ReadLobbyServerLeft( int* ServerId )
{
    WaitFor( LOBBY_SERVER_LEFT );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    return true;
}

// LobbyClient::ReadWakeUp
bool LobbyClient::ReadWakeUp( int* ServerId )
{
    WaitFor( LOBBY_WAKE_UP );
    if ( Message == 0 ) {
        return false;
    }
    *ServerId = Message->ServerId;
    return true;
}

// LobbyClient::ReadChangePlayerInfo
bool LobbyClient::ReadChangePlayerInfo( unsigned char* Result, int* Error )
{
    WaitFor( LOBBY_CHANGE_PLAYER_INFO );
    if ( Message == 0 ) {
        return false;
    }
    if ( !CheckReply( LOBBY_CHANGE_PLAYER_INFO, Result, Error ) ) {
        return false;
    }
    return true;
}

// LobbyClient::SetCallbacks: the game's callbacks replace the ones the library made.
bool LobbyClient::SetCallbacks( clLobbyCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
    return true;
}

// LobbyClient::CheckIdle: tells the game when the last lobby server is gone.
bool LobbyClient::CheckIdle()
{
    if ( Connection != 0 && Connection->Received.size() == 0 && Connection->Addresses.size() == 0 ) {
        Callbacks->OnDisconnected();
        SetConnected( false );
    }
    return true;
}

// LobbyClient::OnLobbyServerLeft
bool LobbyClient::OnLobbyServerLeft()
{
    int ServerId;

    if ( ReadLobbyServerLeft( &ServerId ) && bConnected ) {
        Callbacks->OnLobbyServerLeft( ServerId );
    }
    return true;
}

// LobbyClient::OnConnectionLost
bool LobbyClient::OnConnectionLost()
{
    if ( !bConnected ) {
        return false;
    }
    WaitFor( -3 );
    CheckIdle();
    return true;
}

// LobbyClient::OnLobbyLogin
bool LobbyClient::OnLobbyLogin()
{
    unsigned char Result;
    int Error;

    if ( ReadLobbyLogin( &Result, &Error ) ) {
        Callbacks->OnLobbyLogin( Result, Error );
        return true;
    }
    return false;
}

// LobbyClient::OnGetGroupInfo
bool LobbyClient::OnGetGroupInfo()
{
    unsigned char Result;
    int Error;
    int GroupId;

    if ( ReadGetGroupInfo( &Result, &Error, &GroupId ) ) {
        Callbacks->OnGetGroupInfo( Result, Error, GroupId );
        return true;
    }
    return false;
}

// LobbyClient::OnCreateRoom
bool LobbyClient::OnCreateRoom()
{
    unsigned char Result;
    int Error;
    char Name[0x21];
    int RoomId;
    int ServerId;

    if ( ReadCreateRoom( &Result, &Error, Name, &RoomId, &ServerId ) ) {
        Callbacks->OnCreateRoom( Result, Error, Name, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnGroupRemoved
bool LobbyClient::OnGroupRemoved()
{
    int GroupId;
    int ServerId;

    if ( ReadGroupRemoved( &GroupId, &ServerId ) ) {
        Callbacks->OnGroupRemoved( GroupId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnStartMatch
bool LobbyClient::OnStartMatch()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;

    if ( ReadStartMatch( &Result, &Error, &RoomId, &ServerId ) ) {
        Callbacks->OnStartMatch( Result, Error, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnNewMaster
bool LobbyClient::OnNewMaster()
{
    unsigned char Result;
    int Error;
    char Name[0x10];
    int RoomId;
    int ServerId;

    if ( ReadNewMaster( &Result, &Error, Name, &RoomId, &ServerId ) ) {
        Callbacks->OnNewMaster( Result, Error, Name, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnKickPlayer
bool LobbyClient::OnKickPlayer()
{
    unsigned char Result;
    int Error;
    char Name[0x10];
    int RoomId;
    int ServerId;

    if ( ReadKickPlayer( &Result, &Error, Name, &RoomId, &ServerId ) ) {
        Callbacks->OnKickPlayer( Result, Error, Name, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnKicked
bool LobbyClient::OnKicked()
{
    int RoomId;
    int ServerId;
    char Reason[0x401];

    if ( ReadKicked( &RoomId, &ServerId, Reason ) ) {
        Callbacks->OnKicked( RoomId, ServerId, Reason );
        return true;
    }
    return false;
}

// LobbyClient::OnGetParentGroupId
bool LobbyClient::OnGetParentGroupId()
{
    unsigned char Result;
    int Error;
    int GroupId;
    int ServerId;
    int ParentId;

    if ( ReadGetParentGroupId( &Result, &Error, &GroupId, &ServerId, &ParentId ) ) {
        Callbacks->OnGetParentGroupId( Result, Error, GroupId, ServerId, ParentId );
        return true;
    }
    return false;
}

// LobbyClient::OnLeaveGroup
bool LobbyClient::OnLeaveGroup()
{
    unsigned char Result;
    int Error;
    int GroupId;
    int ServerId;

    if ( ReadLeaveGroup( &Result, &Error, &GroupId, &ServerId ) ) {
        Callbacks->OnLeaveGroup( Result, Error, GroupId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnGroupConfigUpdate
bool LobbyClient::OnGroupConfigUpdate()
{
    int RoomId;
    int ServerId;
    int Flags;

    if ( ReadGroupConfigUpdate( &RoomId, &ServerId, &Flags ) ) {
        Callbacks->OnGroupConfigUpdate( RoomId, ServerId, Flags );
        return true;
    }
    return false;
}

// LobbyClient::OnMatchStarted
bool LobbyClient::OnMatchStarted()
{
    int RoomId;
    int ServerId;
    unsigned int MatchId = 0;

    if ( ReadMatchStarted( &RoomId, &ServerId, &MatchId ) ) {
        Callbacks->OnMatchStarted( RoomId, ServerId, MatchId );
        return true;
    }
    return false;
}

// LobbyClient::OnUpdateGroupSettings
bool LobbyClient::OnUpdateGroupSettings()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;

    if ( ReadUpdateGroupSettings( &Result, &Error, &RoomId, &ServerId ) ) {
        Callbacks->OnUpdateGroupSettings( Result, Error, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnSubmitMatchResults
bool LobbyClient::OnSubmitMatchResults()
{
    unsigned char Result;
    int Error;
    int MatchId;

    if ( ReadSubmitMatchResults( &Result, &Error, &MatchId ) ) {
        Callbacks->OnSubmitMatchResults( Result, Error, MatchId );
        return true;
    }
    return false;
}

// LobbyClient::OnUpdatePing
bool LobbyClient::OnUpdatePing()
{
    return ReadUpdatePing();
}

// LobbyClient::OnStartGame
bool LobbyClient::OnStartGame()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;

    if ( ReadStartGame( &Result, &Error, &RoomId, &ServerId ) ) {
        Callbacks->OnStartGame( Result, Error, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnGameReady
bool LobbyClient::OnGameReady()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;

    if ( ReadGameReady( &Result, &Error, &RoomId, &ServerId ) ) {
        Callbacks->OnGameReady( Result, Error, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnUpdateGameInfo
bool LobbyClient::OnUpdateGameInfo()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;

    if ( ReadUpdateGameInfo( &Result, &Error, &RoomId, &ServerId ) ) {
        Callbacks->OnUpdateGameInfo( Result, Error, RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnBanPlayer
bool LobbyClient::OnBanPlayer()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;
    char Name[0x10];

    if ( ReadBanPlayer( &Result, &Error, &RoomId, &ServerId, Name ) ) {
        Callbacks->OnBanPlayer( Result, Error, RoomId, ServerId, Name );
        return true;
    }
    return false;
}

// LobbyClient::OnUnbanPlayer
bool LobbyClient::OnUnbanPlayer()
{
    unsigned char Result;
    int Error;
    int RoomId;
    int ServerId;
    char Name[0x10];

    if ( ReadUnbanPlayer( &Result, &Error, &RoomId, &ServerId, Name ) ) {
        Callbacks->OnUnbanPlayer( Result, Error, RoomId, ServerId, Name );
        return true;
    }
    return false;
}

// LobbyClient::OnMatchReady
bool LobbyClient::OnMatchReady()
{
    int RoomId;
    int ServerId;

    if ( ReadMatchReady( &RoomId, &ServerId ) ) {
        Callbacks->OnMatchReady( RoomId, ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnWakeUp
bool LobbyClient::OnWakeUp()
{
    int ServerId = 0;

    if ( ReadWakeUp( &ServerId ) ) {
        Callbacks->OnWakeUp( ServerId );
        return true;
    }
    return false;
}

// LobbyClient::OnChangePlayerInfo
bool LobbyClient::OnChangePlayerInfo()
{
    unsigned char Result;
    int Error;

    if ( ReadChangePlayerInfo( &Result, &Error ) ) {
        Callbacks->OnChangePlayerInfo( Result, Error );
        return true;
    }
    return false;
}

// The two readers come first, as in the original: the compiler has seen them when it reaches
// OnGameStarted, and then keeps the block size in a register across the calls.

extern "C" void* __cdecl memset( void* Target, int Value, unsigned int Size );
#pragma intrinsic( memset )

// LobbyClient::ReadBlockSize: the size of the block of a LOBBY_GAME_STARTED.
bool LobbyClient::ReadBlockSize( int* InfoSize )
{
    clDataBin Block;
    clDataList Values;

    WaitFor( LOBBY_GAME_STARTED );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Block, 1 ) ) {
        return false;
    }
    *InfoSize = Block.size();
    return true;
}

// NewBlock: a block of zeros with room for a terminator.
inline char* NewBlock( int Size )
{
    char* Block = (char*)UbiAllocate( Size + 1 );

    memset( Block, 0, Size + 1 );
    return Block;
}

// LobbyClient::OnGameStarted: a block of bytes with two texts.
bool LobbyClient::OnGameStarted()
{
    int InfoSize;
    char* Info = 0;
    unsigned short Port = 0;
    int RoomId;
    int ServerId;
    char Address[0x81];
    char LocalAddress[0x81];

    if ( !ReadBlockSize( &InfoSize ) ) {
        return false;
    }
    if ( InfoSize != 0 ) {
        Info = NewBlock( InfoSize );
    }
    if ( ReadBinary( &RoomId, &ServerId, Info, &InfoSize, Address, LocalAddress, &Port ) ) {
        Callbacks->OnGameStarted( RoomId, ServerId, Info, InfoSize, Address, LocalAddress, Port );
        if ( Info != 0 ) {
            UbiRelease( Info );
        }
        return true;
    }
    if ( Info != 0 ) {
        UbiRelease( Info );
    }
    return false;
}
