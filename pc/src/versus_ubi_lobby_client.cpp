// versus_ubi_lobby_client.cpp -- the lobby client of the ubi.com library: replies and requests
//
// The names are invented: a request is named after the number of its message type.

#include "versus_ubi_lobby_client.h"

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
    if ( Kind != 0xd1 ) {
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
    case 0x26:
        break;
    case 0x27: {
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

// LobbyClient::ReadJoined: takes message 0x35 apart.
bool LobbyClient::ReadJoined( int* ServerId, unsigned short* Kind, int* LobbyId )
{
    clDataList Values;
    clDataList Answer;
    unsigned short MessageType;

    *Kind = 0;
    Message->Data->GetNumber( &MessageType, 0 );
    Message->Data->GetList( &Values, 1 );
    if ( Message == 0 ) {
        return false;
    }
    if ( MessageType != 0x35 ) {
        return false;
    }
    Values.GetNumber( LobbyId, 0 );
    Values.GetNumber( ServerId, 1 );
    Values.GetList( &Answer, 2 );
    Answer.GetNumber( Kind, 0 );
    return true;
}

// LobbyClient::ReadLeft: takes message 0x36 apart.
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
    if ( MessageType != 0x36 ) {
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

// LobbyClient::ReadBlockSize: the size of the block of message 0x38.
bool LobbyClient::ReadBlockSize( int* Size )
{
    clDataBin Block;
    clDataList Values;

    WaitFor( 0x38 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetBinary( &Block, 1 ) ) {
        return false;
    }
    *Size = Block.size();
    return true;
}


// LobbyClient::ReadRoom: takes the description of a room apart.
bool LobbyClient::ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
    int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
    char* Field_8, char* Field_9, char* Field_10, char* Field_11, void* Block,
    int BlockSize, int* Field_c, int* Field_d, int* Field_e, int* Field_f, char* Field_12,
    char* Field_13, int* Field_b )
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
    if ( !Data->GetNumber( Field_4, 4 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_5, 5 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_6, 6 ) ) {
        return false;
    }
    if ( !Data->GetText( Address, 7, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_8, 8, 132 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_9, 9, 99 ) ) {
        return false;
    }
    if ( BlockSize != 0 && !Data->GetBytes( Block, BlockSize, 10 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_b, 11 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_c, 12 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_d, 13 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_e, 14 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_f, 15 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_10, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_11, 17 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_12, 18 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_13, 19 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::ReadRoom: takes the description of a room apart.
bool LobbyClient::ReadRoom( const clDataList* Data, unsigned short* Kind, char* Name, int* RoomId,
    int* ServerId, int* Field_4, int* Field_5, unsigned short* Field_6, char* Address,
    char* Field_8, char* Field_9, void* Block, int BlockSize, int* Field_b, int* Field_c,
    int* Field_d )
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
    if ( !Data->GetNumber( Field_4, 4 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_5, 5 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_6, 6 ) ) {
        return false;
    }
    if ( !Data->GetText( Address, 7, 16 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_8, 8, 132 ) ) {
        return false;
    }
    if ( !Data->GetText( Field_9, 9, 99 ) ) {
        return false;
    }
    if ( BlockSize != 0 && !Data->GetBytes( Block, BlockSize, 10 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_d, 11 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_b, 12 ) ) {
        return false;
    }
    if ( !Data->GetNumber( Field_c, 13 ) ) {
        return false;
    }
    return true;
}

// LobbyClient::OpenConnection: makes the connection to a lobby server, once.
bool LobbyClient::OpenConnection( CConnection* InRouter, CMsgQueue* InMessages,
    const char* Name, const char* Password, const char* Version )
{
    if ( InRouter == 0 || Name == 0 ) {
        return false;
    }
    if ( Connection != 0 ) {
        return true;
    }
    Connection = new LobbyConnection( InRouter );
    strncpy( Connection->Name, Name, sizeof( Connection->Name ) );
    strncpy( Connection->Password, Password, sizeof( Connection->Password ) );
    strncpy( Connection->Version, Version, sizeof( Connection->Version ) );
    Router = InRouter;
    Messages = InMessages;
    return true;
}

// LobbyClient::ReadConfirmation: message 0x13 names the server that let the client in.
bool LobbyClient::ReadConfirmation()
{
    clDataList Values;
    int ServerId;

    if ( Connection == 0 ) {
        return false;
    }
    WaitFor( 0x13 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &ServerId, 0 ) ) {
        return false;
    }
    if ( Connection->ConfirmServer( ServerId ) ) {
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
        ForgetName( Name );
    }
    Flag = InFlag;
    LocalPort = InLocalPort;
    Values.Add( Name );
    Data.Add( 0x15 );
    Data.Add( Values );
    if ( Router->Send( 0xd1, 1, &Data ) ) {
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
    Connection->ConfirmServer( ServerId );
    return true;
}

// LobbyClient::SendRequest17
bool LobbyClient::SendRequest17( int ServerId, int RoomId, const char* Text, int Number )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        Data.Add( Text );
        Data.Add( Number );
        if ( Connection->Send( ServerId, RoomId, 0x17, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest18
bool LobbyClient::SendRequest18( int ServerId, int RoomId, const char* Text, bool bFlag,
    const char* Second, int Number )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        Data.Add( Text );
        Data.Add( Number );
        Data.Add( bFlag ? 1 : 0 );
        Data.Add( Second );
        if ( Connection->Send( ServerId, RoomId, 0x18, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest08
bool LobbyClient::SendRequest08( int ServerId, int RoomId )
{
    if ( Connection != 0 ) {
        clDataList Data;

        Data.Add( ServerId );
        if ( Connection->Send( ServerId, RoomId, 8, 2, Data ) ) {
            return true;
        } else {
            return false;
        }
    }
    return false;
}

// LobbyClient::SendRequest0c
bool LobbyClient::SendRequest0c( int ServerId, int RoomId, const char* Name,
    const char* Password, unsigned short Kind, unsigned short First, unsigned short Second,
    const char* Block, int BlockSize, const char* SecondBlock, int SecondBlockSize,
    const char* Third, const char* Fourth, const char* Fifth )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;
    clDataBin Bytes;
    clDataBin SecondBytes;

    Bytes.Set( Block, BlockSize );
    SecondBytes.Set( SecondBlock, SecondBlockSize );
    Data.Add( ServerId );
    Data.Add( Name );
    Data.Add( Password );
    Data.Add( Kind );
    Data.Add( First );
    Data.Add( Second );
    Data.Add( Bytes );
    Data.Add( Third );
    Data.Add( Fourth );
    Data.Add( Fifth );
    Data.Add( SecondBytes );
    return Connection->Send( ServerId, RoomId, 0xc, 2, Data );
}

// LobbyClient::SendRequest11
bool LobbyClient::SendRequest11( int ServerId, int RoomId, int Number )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    Data.Add( Number );
    return Connection->Send( ServerId, RoomId, 0x11, 2, Data );
}

// LobbyClient::SendRequest2d
bool LobbyClient::SendRequest2d( int ServerId, int RoomId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    return Connection->Send( ServerId, RoomId, 0x2d, 2, Data );
}

// LobbyClient::SendRequest2c
bool LobbyClient::SendRequest2c( int ServerId, int RoomId )
{
    if ( Connection == 0 ) {
        return false;
    }

    clDataList Data;

    Data.Add( ServerId );
    return Connection->Send( ServerId, RoomId, 0x2c, 2, Data );
}
