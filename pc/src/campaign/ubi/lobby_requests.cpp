// lobby_requests.cpp -- the lobby client of the ubi.com library: replies and requests
//
// The names are invented: a request is named after the number of its message type.

#include "lobby_client.h"

// LobbyClient::LobbyClient
LobbyClient::LobbyClient()
{
    Names.clear();
    Message = 0;
    Router = 0;
    Connection = 0;
    Callbacks = new clLobbyCB;
    bUserCallbacks = false;
    bConnected = false;
    Flag = 1;
    LocalPort = 0;
}

// LobbyClient::~LobbyClient
LobbyClient::~LobbyClient()
{
    if ( Message != 0 ) {
        delete Message;
        Message = 0;
    }
    if ( Connection != 0 ) {
        delete Connection;
        Connection = 0;
    }
    if ( !bUserCallbacks ) {
        if ( Callbacks != 0 ) {
            delete Callbacks;
        }
        Callbacks = 0;
    }
}

// LobbyClient::IsConnected: serves the connections, and says whether they still stand.
bool LobbyClient::IsConnected()
{
    if ( !Connection ) {
        return false;
    }
    return Connection->Tick() ? true : false;
}

// LobbyClient::WaitFor: makes the next message of a type the current one, or none.
void LobbyClient::WaitFor( int MessageType )
{
    if ( Message != 0 ) {
        delete Message;
        Message = 0;
    }
    Message = Messages->Take( MessageType );
}

// LobbyClient::CheckReply: whether the current message answers a request, with its result and
// the error number of a refusal.
bool LobbyClient::CheckReply( unsigned short MessageType, unsigned char* Result, int* Error )
{
    clDataList Values;
    unsigned short Kind;
    unsigned short AnsweredType;

    if ( Message == 0 ) {
        return false;
    }
    Kind = Message->Type;
    if ( Kind != MESSAGE_LOBBY ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Kind, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    *Result = (unsigned char)Kind;
    if ( !Values.GetNumber( &AnsweredType, 0 ) ) {
        return false;
    }
    if ( AnsweredType != MessageType ) {
        return false;
    }
    switch ( *Result ) {
    case MESSAGE_SUCCESS:
        break;
    case MESSAGE_FAILURE: {
        clDataList Answer;

        if ( !Values.GetList( &Answer, 1 ) ) {
            return false;
        }
        if ( !Answer.GetNumber( Error, 0 ) ) {
            return false;
        }
        break;
    }
    default:
        return false;
    }
    return true;
}

// LobbyClient::ReadJoined: takes a LOBBY_GROUP_INFO apart.
bool LobbyClient::ReadJoined( int* Parts, unsigned short* AnsweredKind, int* GroupId )
{
    clDataList Values;
    clDataList Answer;
    unsigned short MessageType;

    *AnsweredKind = 0;
    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return false;
    }
    if ( MessageType != LOBBY_GROUP_INFO ) {
        return false;
    }
    Values.GetNumber( GroupId, 0 );
    Values.GetNumber( Parts, 1 );
    Values.GetList( &Answer, 2 );
    Answer.GetNumber( AnsweredKind, 0 );
    return true;
}

// LobbyClient::ReadLeft: the kind of the group a LOBBY_GROUP_ADDED describes.
unsigned short LobbyClient::ReadLeft()
{
    clDataList Values;
    unsigned short MessageType;
    unsigned short Kind;

    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return 0;
    }
    if ( MessageType != LOBBY_GROUP_ADDED ) {
        return 0;
    }
    Values.GetNumber( &Kind, 0 );
    return Kind;
}

// LobbyClient::GetBlockSize: the size of the block a description of a room holds.
int LobbyClient::GetBlockSize( const clDataList* Data )
{
    clDataBin Block;

    if ( !Data->GetBinary( &Block, 10 ) ) {
        return 0;
    }
    return Block.size();
}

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

// LobbyClient::ReadRoom: takes the description of a room apart.
bool LobbyClient::ReadRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
    int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
    char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
    unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
    int* Port )
{
    if ( !Data->GetNumber( Kind, 0 ) ) {
        return false;
    }
    if ( !Data->GetText( Name, 1, 33 ) ) {
        return false;
    }
    if ( !Data->GetNumber( RoomId, 2 ) ) {
        return false;
    }
    if ( !Data->GetNumber( ServerId, 3 ) ) {
        return false;
    }
    if ( !Data->GetNumber( GroupId, 4 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Flags, 5 ) ) {
        return false;
    }
    if ( !Data->GetNumber( unk_a6, 6 ) ) {
        return false;
    }
    if ( !Data->GetText( Host, 7, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( unk_a8, 8, 132 ) ) {
        return false;
    }
    if ( !Data->GetText( unk_a9, 9, 99 ) ) {
        return false;
    }
    if ( InfoSize != 0 && !Data->GetBytes( Info, InfoSize, 10 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Port, 11 ) ) {
        return false;
    }
    if ( !Data->GetNumber( MaxPlayers, 12 ) ) {
        return false;
    }
    if ( !Data->GetNumber( NumPlayers, 13 ) ) {
        return false;
    }
    if ( !Data->GetNumber( MaxVisitors, 14 ) ) {
        return false;
    }
    if ( !Data->GetNumber( NumVisitors, 15 ) ) {
        return false;
    }
    if ( !Data->GetText( Version, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( Game, 17 ) ) {
        return false;
    }
    if ( !Data->GetText( Address, 18 ) ) {
        return false;
    }
    if ( !Data->GetText( LocalAddress, 19 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadRoom: takes the description of a room apart.
bool LobbyClient::ReadRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
    int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host,
    char* unk_a8, char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers,
    int* Port )
{
    if ( !Data->GetNumber( Kind, 0 ) ) {
        return false;
    }
    if ( !Data->GetText( Name, 1, 33 ) ) {
        return false;
    }
    if ( !Data->GetNumber( GroupId, 2 ) ) {
        return false;
    }
    if ( !Data->GetNumber( ServerId, 3 ) ) {
        return false;
    }
    if ( !Data->GetNumber( ParentId, 4 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Flags, 5 ) ) {
        return false;
    }
    if ( !Data->GetNumber( unk_a6, 6 ) ) {
        return false;
    }
    if ( !Data->GetText( Host, 7, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( unk_a8, 8, 132 ) ) {
        return false;
    }
    if ( !Data->GetText( unk_a9, 9, 99 ) ) {
        return false;
    }
    if ( InfoSize != 0 && !Data->GetBytes( Info, InfoSize, 10 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Port, 11 ) ) {
        return false;
    }
    if ( !Data->GetNumber( MaxPlayers, 12 ) ) {
        return false;
    }
    if ( !Data->GetNumber( NumPlayers, 13 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::OpenConnection: makes the connection to a lobby server, once.
bool LobbyClient::OpenConnection( CConnection* InRouter, CMsgQueue* InMessages,
    const char* Name, const char* LocalAddress, const char* LocalNetmask )
{
    if ( InRouter == 0 || Name == 0 ) {
        return false;
    }
    if ( Connection != 0 ) {
        return true;
    }
    Connection = new CLobbySrvConnectionList( InRouter );
    strncpy( Connection->UserName, Name, sizeof( Connection->UserName ) );
    strncpy( Connection->LocalAddress, LocalAddress, sizeof( Connection->LocalAddress ) );
    strncpy( Connection->LocalNetmask, LocalNetmask, sizeof( Connection->LocalNetmask ) );
    Router = InRouter;
    Messages = InMessages;
    return true;
}

// LobbyClient::CloseConnection
bool LobbyClient::CloseConnection()
{
    if ( Connection ) {
        delete Connection;
        Connection = 0;
    }
    Router = 0;
    Messages = 0;
    return true;
}

// LobbyClient::OnServerRemoved: the router dropped one of the lobby servers.
bool LobbyClient::OnServerRemoved()
{
    clDataList Values;
    int ServerId;

    if ( Connection == 0 ) {
        return false;
    }
    WaitFor( LOBBY_SERVER_REMOVED );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &ServerId, 0 ) ) {
        return false;
    }
    if ( Connection->RemoveServer( ServerId ) ) {
        return true;
    } else {
        return false;
    }
}

// LobbyClient::SendLogon: asks the router for the lobby servers of a game.
bool LobbyClient::SendLogon( const char* Name, signed char InFlag, unsigned short InLocalPort )
{
    clDataList Values;
    clDataList Data;

    if ( strlen( Name ) != 0 ) {
        SetNames( Name );
    }
    Flag = InFlag;
    LocalPort = InLocalPort;
    Values.Add( Name );
    Data.Add( LOBBY_LOGIN );
    Data.Add( Values );
    if ( Router->Send( MESSAGE_LOBBY, 1, &Data ) ) {
        return true;
    } else {
        return false;
    }
}

// LobbyClient::ConfirmServer
bool LobbyClient::ConfirmServer( int ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }
    Connection->RemoveServer( ServerId );
    return true;
}

// LobbyClient::OnRouterLost: leaves every lobby server.
bool LobbyClient::OnRouterLost()
{
    if ( !Connection ) {
        return false;
    }
    Connection->RemoveAllServers();
    return true;
}

// LobbyClient::SendJoinLobby
bool LobbyClient::SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( GroupId );
        Data.Add( Password );
        Data.Add( Flags );
        if ( Connection->Send( GroupId, ServerId, LOBBY_JOIN_LOBBY, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendJoinRoom
bool LobbyClient::SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
    const char* GameVersion, int Flags )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        Data.Add( Password );
        Data.Add( Flags );
        Data.Add( bFlag ? 1 : 0 );
        Data.Add( GameVersion );
        if ( Connection->Send( RoomId, ServerId, LOBBY_JOIN_ROOM, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendLeaveGroup
bool LobbyClient::SendLeaveGroup( int GroupId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( GroupId );
        if ( Connection->Send( GroupId, ServerId, LOBBY_LEAVE_GROUP, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendCreateRoom
bool LobbyClient::SendCreateRoom( int GroupId, int ServerId, const char* Name, const char* Game,
    unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors, const char* Info,
    int InfoSize, const char* SecondBlock, int SecondBlockSize, const char* Password,
    const char* Version, const char* GameVersion )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;
    clDataBin Bytes;
    clDataBin SecondBytes;

    Bytes.Set( Info, InfoSize );
    SecondBytes.Set( SecondBlock, SecondBlockSize );
    Data.Add( GroupId );
    Data.Add( Name );
    Data.Add( Game );
    Data.Add( Kind );
    Data.Add( MaxPlayers );
    Data.Add( MaxVisitors );
    Data.Add( Bytes );
    Data.Add( Password );
    Data.Add( Version );
    Data.Add( GameVersion );
    Data.Add( SecondBytes );
    return Connection->Send( GroupId, ServerId, LOBBY_CREATE_ROOM, 2, Data );
}

// LobbyClient::SendStartMatch
bool LobbyClient::SendStartMatch( int RoomId, int ServerId, unsigned int Number )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    Data.Add( Number );
    return Connection->Send( RoomId, ServerId, LOBBY_START_MATCH, 2, Data );
}

// LobbyClient::SendFinishMatch
bool LobbyClient::SendFinishMatch( int RoomId, int ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    return Connection->Send( RoomId, ServerId, LOBBY_FINISH_MATCH, 2, Data );
}

// LobbyClient::SendPlayerMatchStarted
bool LobbyClient::SendPlayerMatchStarted( int RoomId, int ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    return Connection->Send( RoomId, ServerId, LOBBY_PLAYER_MATCH_STARTED, 2, Data );
}

// LobbyClient::GetMessage
CCurMessage* LobbyClient::GetMessage()
{
    if ( Connection == 0 ) {
        return 0;
    }
    return Connection->GetMessage();
}

// Each builds a list of the request's values and sends it to a lobby server. The names are
// invented: a request is named after the number of its message type.

extern "C" unsigned int __cdecl strlen( const char* Text );

// LobbyClient::SendPlayerMatchFinished
bool LobbyClient::SendPlayerMatchFinished( int RoomId, int ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    return Connection->Send( RoomId, ServerId, LOBBY_PLAYER_MATCH_FINISHED, 2, Data );
}

// LobbyClient::SendKickPlayer
bool LobbyClient::SendKickPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        Data.Add( Name );
        Data.Add( Reason );
        if ( Connection->Send( RoomId, ServerId, LOBBY_KICK_PLAYER, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// guess: whether the caller of SendUpdateGroupSettings gives a flag; a negative one is left as it is.
inline bool IsGiven( signed char Flag )
{
    return Flag >= 0;
}

// LobbyClient::SendUpdateGroupSettings: sends the values that are given, with a mask of which they are.
bool LobbyClient::SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2,
    signed char unk_a3, signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password,
    const void* Info, int InfoSize, const void* SecondBlock, int SecondBlockSize )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;
    unsigned int Flags = 0;
    unsigned int Mask = 0;

    Data.Add( RoomId );
    if ( IsGiven( unk_a2 ) ) {
        if ( unk_a2 != 0 ) {
            Flags |= 0x4000;
        }
        Mask |= 0x200;
    }
    if ( IsGiven( unk_a3 ) ) {
        if ( unk_a3 != 0 ) {
            Flags |= 0x10;
        }
        Mask |= 2;
    }
    if ( IsGiven( unk_a4 ) ) {
        if ( unk_a4 != 0 ) {
            Flags |= 0x800;
        }
        Mask |= 4;
    }
    if ( MaxPlayers >= 0 ) {
        Mask |= 8;
    }
    if ( MaxVisitors >= 0 ) {
        Mask |= 0x10;
    }
    if ( Password != 0 ) {
        Mask |= 0x20;
    }
    if ( Info != 0 && InfoSize >= 0 ) {
        Mask |= 0x40;
    }
    if ( SecondBlock != 0 && SecondBlockSize >= 0 ) {
        Mask |= 0x400;
    }
    Data.Add( Mask );
    if ( Mask & ( 0x200 | 2 | 4 ) ) {
        Data.Add( Flags );
    }
    if ( Mask & 8 ) {
        Data.Add( MaxPlayers );
    }
    if ( Mask & 0x10 ) {
        Data.Add( MaxVisitors );
    }
    if ( Mask & 0x20 ) {
        Data.Add( Password );
    }
    if ( Mask & 0x40 ) {
        clDataBin Bytes;

        Bytes.Set( Info, InfoSize );
        Data.Add( Bytes );
    }
    if ( Mask & 0x400 ) {
        clDataBin Bytes;

        Bytes.Set( SecondBlock, SecondBlockSize );
        Data.Add( Bytes );
    }
    return Connection->Send( RoomId, ServerId, LOBBY_UPDATE_GROUP_SETTINGS, 2, Data );
}

// LobbyClient::SendSubmitMatchResults: sends a list the caller made.
bool LobbyClient::SendSubmitMatchResults( int RoomId, int ServerId, const clDataList* Data )
{
    if ( Connection == 0 ) {
        return false;
    }
    return Connection->Send( RoomId, ServerId, LOBBY_SUBMIT_MATCH_RESULTS, 2,
        *Data ) ? true : false;
}

// LobbyClient::SendGameReady
bool LobbyClient::SendGameReady( int RoomId, int ServerId, const void* Block, int BlockSize,
    const char* Text, unsigned short Number )
{
    if ( Connection != 0 ) {
        clDataList Data;
        clDataBin Bytes;

        Bytes.Set( Block, BlockSize );
        Data.Add( RoomId );
        Data.Add( Bytes );
        Data.Add( Number );
        Data.Add( Text );
        if ( Connection->Send( RoomId, ServerId, LOBBY_GAME_READY, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendGameFinished
bool LobbyClient::SendGameFinished( int RoomId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        if ( Connection->Send( RoomId, ServerId, LOBBY_GAME_FINISHED, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendGameConnected
bool LobbyClient::SendGameConnected( int RoomId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        if ( Connection->Send( RoomId, ServerId, LOBBY_GAME_CONNECTED, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendStartGame
bool LobbyClient::SendStartGame( int RoomId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        if ( Connection->Send( RoomId, ServerId, LOBBY_START_GAME, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendGetGroupInfo
bool LobbyClient::SendGetGroupInfo( int GroupId, int ServerId, int Number )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( GroupId );
    Data.Add( Number );
    return Connection->Send( GroupId, ServerId, LOBBY_GET_GROUP_INFO, 2, Data );
}

// LobbyClient::SendBanPlayer
bool LobbyClient::SendBanPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        Data.Add( Name );
        Data.Add( Reason );
        if ( Connection->Send( RoomId, ServerId, LOBBY_BAN_PLAYER, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendUnbanPlayer
bool LobbyClient::SendUnbanPlayer( int RoomId, int ServerId, const char* Name )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        Data.Add( Name );
        if ( Connection->Send( RoomId, ServerId, LOBBY_UNBAN_PLAYER, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendChangePlayerInfo
bool LobbyClient::SendChangePlayerInfo( const void* Info, int InfoSize )
{
    if ( Connection != 0 ) {
        clDataList Data;
        clDataBin Bytes;

        Bytes.Set( Info, InfoSize );
        Data.Add( Bytes );
        if ( Connection->SendToAllServers( LOBBY_CHANGE_PLAYER_INFO, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendGetPlayerGroup: sends one text through the router.
bool LobbyClient::SendGetPlayerGroup( const char* Name )
{
    clDataList Values;
    clDataList Request;

    Values.Add( Name );
    Request.Add( LOBBY_GET_PLAYER_GROUP );
    Request.Add( Values );
    if ( Router->Send( MESSAGE_LOBBY, 1, &Request ) ) {
        return true;
    } else {
        return false;
    }
}

// LobbyClient::SendRequest6d: the same with another request number, after forgetting the text.
bool LobbyClient::SendRequest6d( const char* Game )
{
    clDataList Values;
    clDataList Request;

    if ( strlen( Game ) != 0 ) {
        SetNames( Game );
    }
    Values.Add( Game );
    Request.Add( 0x6d );
    Request.Add( Values );
    if ( Router->Send( MESSAGE_LOBBY, 1, &Request ) ) {
        return true;
    } else {
        return false;
    }
}

extern "C" void* __cdecl memset( void* To, int Value, unsigned int Size );

// LobbyClient::SendNewMaster
bool LobbyClient::SendNewMaster( int RoomId, int ServerId, const char* Name )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    Data.Add( Name );
    return Connection->Send( RoomId, ServerId, LOBBY_NEW_MASTER, 2, Data );
}

// LobbyClient::SendSleep
bool LobbyClient::SendSleep()
{
    if ( Connection != 0 ) {
        clDataList Data;

        if ( Connection->SendToAllServers( LOBBY_SLEEP, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendWakeUp
bool LobbyClient::SendWakeUp()
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( (int)LOBBY_WAKE_UP );
        if ( Connection->SendToAllServers( LOBBY_WAKE_UP, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendGetParentGroupId
bool LobbyClient::SendGetParentGroupId( int GroupId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( GroupId );
        if ( Connection->Send( GroupId, ServerId, LOBBY_GET_PARENT_GROUP_ID, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendUpdatePing
bool LobbyClient::SendUpdatePing( int RoomId, int ServerId, unsigned short Ping )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        Data.Add( Ping );
        if ( Connection->Send( RoomId, ServerId, LOBBY_UPDATE_PING, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest2e
bool LobbyClient::SendRequest2e( int RoomId, int ServerId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( RoomId );
    return Connection->Send( RoomId, ServerId, LOBBY_REQUEST_2E, 2, Data );
}

// LobbyClient::SendRequest25
bool LobbyClient::SendRequest25( int RoomId, int ServerId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( RoomId );
        if ( Connection->Send( RoomId, ServerId, LOBBY_REQUEST_25, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendUpdateGameInfo
bool LobbyClient::SendUpdateGameInfo( int RoomId, int ServerId, const char* Info, int InfoSize,
    unsigned short Kind, const char* Text )
{
    if ( Connection != 0 ) {
        clDataList Data;
        clDataBin Block;

        Block.Set( Info, InfoSize );
        Data.Add( RoomId );
        Data.Add( Block );
        Data.Add( Kind );
        Data.Add( Text );
        if ( Connection->Send( RoomId, ServerId, LOBBY_UPDATE_GAME_INFO, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::OnGroupAdded: hands the description of a room to the game.
bool LobbyClient::OnGroupAdded()
{
    clDataList Values;
    char* GroupInfo = 0;
    int Port = 0;
    unsigned short MessageType;
    short Kind;
    char Name[33];
    int GroupId;
    int ServerId;
    int ParentId;
    int Flags;
    short unk_a6;
    char Host[16];
    char unk_a8[130];
    char unk_a9[99];
    unsigned int LobbyMaxPlayers;
    unsigned int LobbyNumPlayers;
    char Version[33];
    char Game[33];
    unsigned int MaxPlayers;
    unsigned int NumPlayers;
    unsigned int MaxVisitors;
    unsigned int NumVisitors;
    char Address[129];
    char LocalAddress[129];

    WaitFor( LOBBY_GROUP_ADDED );
    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return false;
    }
    if ( MessageType != LOBBY_GROUP_ADDED ) {
        return false;
    }

    int GroupInfoSize = GetBlockSize( &Values );

    if ( GroupInfoSize != 0 ) {
        GroupInfo = (char*)UbiAllocate( GroupInfoSize + 1 );
        memset( GroupInfo, 0, GroupInfoSize + 1 );
    }
    if ( ReadLeft() == 0 ) {
        if ( EnterAddedRoom( &Values, &Kind, Name, &GroupId, &ServerId, &ParentId, &Flags, &unk_a6, Host,
                unk_a8, unk_a9, GroupInfo, GroupInfoSize, &LobbyMaxPlayers, &LobbyNumPlayers,
                &Port ) ) {
            Callbacks->OnLobbyAdded( Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6,
                Host, unk_a8, unk_a9, GroupInfo, GroupInfoSize, LobbyMaxPlayers, LobbyNumPlayers,
                    Port );
        }
    } else {
        if ( EnterAddedRoom( &Values, &Kind, Name, &GroupId, &ServerId, &ParentId, &Flags, &unk_a6, Host,
                unk_a8, unk_a9, Version, Game, GroupInfo, GroupInfoSize, &MaxPlayers, &NumPlayers,
                &MaxVisitors, &NumVisitors, Address, LocalAddress, &Port ) && HasName( unk_a9 ) ) {
            Callbacks->OnRoomAdded( Kind, Name, GroupId, ServerId, ParentId, Flags, unk_a6,
                Host, unk_a8, unk_a9, Version, Game, GroupInfo, GroupInfoSize, MaxPlayers,
                NumPlayers, MaxVisitors, NumVisitors, Address, LocalAddress, Port );
        }
    }
    if ( GroupInfo != 0 ) {
        UbiRelease( GroupInfo );
    }
    return true;
}

// LobbyClient::HasName
bool LobbyClient::HasName( const char* Name )
{
    if ( Names.size() == 0 ) {
        return true;
    }

    clDataText Key( Name );
    ExtAlloc::set<clDataText>::iterator Found = Names.find( Key );

    if ( Found != Names.end() ) {
        return true;
    }
    return false;
}

// LobbyClient::SetNames
void LobbyClient::SetNames( const char* Text )
{
    char Copy[0x400];

    strncpy( Copy, Text, 0x3ff );
    Names.clear();

    char* Token = strtok( Copy, "|;, \t\n" );

    while ( Token != 0 ) {
        clDataText Name( Token );

        Names.insert( Name );
        Token = strtok( 0, "|;, \t\n" );
    }
}
