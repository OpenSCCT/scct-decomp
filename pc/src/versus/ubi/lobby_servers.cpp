// lobby_servers.cpp -- the ubi.com library's connections to the servers of its lobbies

#include "lobby_servers.h"
#include <string.h>

// CLobbySrvConnectionList::CLobbySrvConnectionList: no servers, no messages and no user yet.
CLobbySrvConnectionList::CLobbySrvConnectionList( CConnection* InRouter )
{
    Router = InRouter;
    bClosing = false;
    memset( UserName, 0, sizeof( UserName ) );
    memset( LocalAddress, 0, sizeof( LocalAddress ) );
    memset( LocalNetmask, 0, sizeof( LocalNetmask ) );
    EmptyTime = 0;
}

// CLobbySrvConnectionList::~CLobbySrvConnectionList: drops the waiting messages, then the
// connections.
CLobbySrvConnectionList::~CLobbySrvConnectionList()
{
    ClearSent();
    ClearReceived();
    RemoveAll();
}

extern "C" long __cdecl time( long* Out );
extern "C" double __cdecl difftime( long End, long Start );

// CLobbySrvConnectionList::Tick: removes the servers whose connection is lost and closes those
// that have been empty for 30 seconds. False once there has been nothing left for five seconds.
bool CLobbySrvConnectionList::Tick()
{
    int Lost;

    while ( ( Lost = Update() ) != 0 ) {
        if ( !RemoveServer( Lost ) ) {
            break;
        }
    }

    long Now = time( 0 );

    if ( Addresses.size() == 0 && Received.size() == 0 ) {
        if ( EmptyTime == 0 ) {
            EmptyTime = time( 0 );
        }
        if ( difftime( Now, EmptyTime ) > 5.0 ) {
            return false;
        }
        return true;
    }
    EmptyTime = 0;

    UbiAddressMap::iterator It = Addresses.begin();

    while ( It != Addresses.end() ) {
        if ( ( *It ).second.State == ServerClosing && ( *It ).second.Users.size() == 0 ) {
            if ( ( *It ).second.EmptySince == 0 ) {
                ( *It ).second.EmptySince = Now;
            } else if ( difftime( Now, ( *It ).second.EmptySince ) > 30.0 ) {
                Disconnect( ( *It ).first );
            }
        }
        ++It;
    }
    return true;
}

extern "C" char* __cdecl strncpy( char* Target, const char* Source, size_t Size );

// FailMessages: answers every message that waits for a server with an error.
void CLobbySrvConnectionList::FailMessages( int ServerId, int Error )
{
    int RoomId = 0;
    int Type = 0;
    clDataList Answer;
    clDataList Message;
    clDataList Values;
    UbiAddressMap::iterator Found;

    Found = Addresses.find( ServerId );
    if ( Found == Addresses.end() ) {
        return;
    }
    ( *Found ).second.State = ServerUnknown;

    PendingMessages::iterator It;

    It = Sent.begin();
    while ( It != Sent.end() ) {
        RoomId = ( *It )->RoomId;
        if ( ( *It )->ServerId == ServerId ) {
            int MessageServer = ( *It )->ServerId;

            RemoveReceived( ServerId );
            Values.Add( Error );
            Values.Add( RoomId );
            ( *It )->Data->GetNumber( &Type, 0 );
            Answer.Add( Type );
            Answer.Add( Values );
            Message.Add( MESSAGE_FAILURE );
            Message.Add( Answer );
            AddMessage( WaitsForGame, RoomId, MessageServer, MESSAGE_LOBBY,
                ( *It )->Priority, Message );

            PendingMessages::iterator Current = It;

            delete ( *Current )->Data;
            UbiRelease( *Current );
            It = Sent.erase( Current );
        } else {
            ++It;
        }
    }
}

// SendWaiting: sends the messages that wait for a server.
void CLobbySrvConnectionList::SendWaiting( int ServerId )
{
    PendingMessages::iterator It = Sent.begin();

    while ( It != Sent.end() ) {
        PendingMessages::iterator Current = It;

        ++It;
        if ( ( *Current )->ServerId == ServerId ) {
            CConnectionList::Send( ServerId, ( *Current )->Type, ( *Current )->Priority,
                ( *Current )->Data );
            delete ( *Current )->Data;
            delete *Current;
            It = Sent.erase( Current );
        }
    }
}

// Connect: connects to a server whose address was asked for, and logs in to it.
bool CLobbySrvConnectionList::Connect( int ServerId, const char* InAddress,
    unsigned short InPort, char Flag, unsigned short LocalPort )
{
    if ( !HasServer( ServerId ) ) {
        if ( !AddServer( ServerId, InAddress, InPort ) ) {
            return false;
        }
    } else {
        SetAddress( ServerId, InAddress, InPort );
    }

    UbiAddressMap::iterator Found = Addresses.find( ServerId );

    if ( Found == Addresses.end() || FindConnection( ServerId ) != 0
        || ( *Found ).second.State != ServerAsked ) {
        return false;
    }

    unsigned short Port = ( *Found ).second.Port;
    const char* Name = ( *Found ).second.Name;

    if ( !AddConnection( Name, Port, 2, 0x1e, ServerId, 0 ) ) {
        ( *Found ).second.State = ServerUnknown;
        FailMessages( ServerId, 0x10 );
        return false;
    }

    CConnection* Connection = FindConnection( ServerId );
    clDataList Data;
    clDataList Unused;   // NOTE: original constructs this and never uses it

    Data.Add( UserName );
    Data.Add( Flag != 0 );
    Data.Add( LocalAddress );
    Data.Add( LocalNetmask );
    Data.Add( LocalPort );
    if ( !Connection->Send( LOBBY_SERVER_LOGIN, 2, &Data ) ) {
        ( *Found ).second.State = ServerUnknown;
        FailMessages( ServerId, 0x11 );
        return false;
    }
    return true;
}

// AskAddress: asks the router for a server's address.
bool CLobbySrvConnectionList::AskAddress( int ServerId )
{
    UbiAddressMap::iterator Found = Addresses.find( ServerId );

    if ( Found == Addresses.end() ) {
        return false;
    }

    clDataList Values;
    clDataList Message;

    Values.Add( ServerId );
    Message.Add( 3 );
    Message.Add( Values );
    if ( !Router->Send( MESSAGE_LOBBY, 1, &Message ) ) {
        return false;
    }
    ( *Found ).second.State = ServerAsked;
    return true;
}

// GetMessage: the next message for the game; this list's own come before the received ones.
CCurMessage* CLobbySrvConnectionList::GetMessage()
{
    if ( Received.size() != 0 ) {
        PendingMessages::iterator It = Received.begin();
        int RoomId = ( *It )->RoomId;
        int ServerId = ( *It )->ServerId;
        CCurMessage* Message = new CCurMessage( ( *It )->Type, ( *It )->Data, 0 );

        Message->ServerId = ServerId;
        RemoveReceived( ServerId, RoomId );
        return Message;
    }
    return CConnectionList::GetMessage();
}

// RemoveAllServers: removes every server.
bool CLobbySrvConnectionList::RemoveAllServers()
{
    UbiAddressMap::iterator It = Addresses.begin();

    while ( It != Addresses.end() ) {
        RemoveServer( ( *It++ ).first );
    }
    return true;
}

// AddMessage: keeps a copy of a message for the game, for its server, or for both.
void CLobbySrvConnectionList::AddMessage( int Where, int RoomId, int ServerId,
    unsigned char Type, unsigned char Priority, clDataList Data )
{
    PendingMessage* Added = new PendingMessage;
    clDataList* Copy = new clDataList( Data );

    Added->RoomId = RoomId;
    Added->ServerId = ServerId;
    Added->Data = Copy;
    Added->Priority = Priority;
    Added->Type = Type;
    if ( Where & WaitsForGame ) {
        Received.insert( Received.end(), Added );
    }
    if ( Where & WaitsForServer ) {
        Sent.push_back( Added );
    }
}

// SendToAllServers: wraps a message in one of the lobby servers' type and sends it to every one of
// them.
bool CLobbySrvConnectionList::SendToAllServers( int Type, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( Type );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY, Priority, &Message );
}

// AddServer: adds a server's address, unless the server is known.
bool CLobbySrvConnectionList::AddServer( int ServerId, const char* InAddress,
    unsigned short InPort )
{
    if ( Addresses.find( ServerId ) != Addresses.end() ) {
        return false;
    }

    UbiAddressMap::iterator It;

    for ( It = Addresses.begin(); It != Addresses.end(); ++It ) {
        if ( ( *It ).first > ServerId ) {
            break;
        }
    }

    LobbyServerAddress Added;

    Added.State = ServerUnknown;
    strncpy( Added.Name, InAddress, 0x80 );
    Added.Name[0x80] = 0;
    Added.Port = InPort;
    Added.EmptySince = 0;
    Addresses.insert( It, _STL::pair<const int, LobbyServerAddress>( ServerId, Added ) );
    return true;
}
