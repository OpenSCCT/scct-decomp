// versus_ubi_lobby_connection.cpp -- the ubi.com library's connections to its lobby servers
#include "versus_ubi_lobby_connection.h"

// LobbyConnection::SetRoomServer: notes that a server has a room; an unknown server is added.
bool LobbyConnection::SetRoomServer( int RoomId, int ServerId )
{
    if ( !HasServer( ServerId ) ) {
        AddServerAddress( ServerId, unk_10c74eec, 0 );
    }

    UbiAddressMap::iterator Server = Servers.find( ServerId );

    if ( Server == Servers.end() ) {
        return false;
    }

    ExtAlloc::list<int>& Rooms = ( *Server ).second.Users;

    for ( ExtAlloc::list<int>::iterator Room = Rooms.begin(); Room != Rooms.end(); ++Room ) {
        if ( *Room == RoomId ) {
            return true;
        }
    }
    Rooms.push_back( RoomId );
    return true;
}

// LobbyConnection::SetLobbyServer: takes a room from a server.
bool LobbyConnection::SetLobbyServer( int RoomId, int ServerId )
{
    UbiAddressMap::iterator Server = Servers.find( ServerId );

    if ( Server != Servers.end() ) {
        for ( ExtAlloc::list<int>::iterator Room = ( *Server ).second.Users.begin();
              Room != ( *Server ).second.Users.end(); ++Room ) {
            if ( *Room == RoomId ) {
                ( *Server ).second.Users.erase( Room );
                return true;
            }
        }
    }
    return false;
}

// LobbyConnection::RemoveServer: guess: confirms a known server.
bool LobbyConnection::RemoveServer( int ServerId )
{
    UbiAddressMap::iterator Server = Servers.find( ServerId );

    if ( Server == Servers.end() ) {
        return false;
    }
    SendWaiting( ServerId );
    bServerConfirmed = true;
    ( *Server ).second.unk_84 = SERVER_CONFIRMED;
    return true;
}

// LobbyConnection::CloseServer: closes the connection to a known server.
bool LobbyConnection::CloseServer( int ServerId )
{
    UbiAddressMap::iterator Server = Servers.find( ServerId );

    if ( Server == Servers.end() ) {
        return false;
    }
    ( *Server ).second.unk_84 = SERVER_CLOSED;
    ( *Server ).second.unk_90 = 0;
    return RemoveConnection( ServerId );
}

// LobbyConnection::RemoveWaiting: deletes every message of the first list.
void LobbyConnection::RemoveWaiting()
{
    ServerMessageList::iterator Message = Waiting.begin();

    while ( Message != Waiting.end() ) {
        delete ( *Message )->Data;
        delete *Message;
        Message = Waiting.erase( Message );
    }
}

// LobbyConnection::RemoveReceived: deletes every message of the second list.
void LobbyConnection::RemoveReceived()
{
    ServerMessageList::iterator Message = Received.begin();

    while ( Message != Received.end() ) {
        delete ( *Message )->Data;
        delete *Message;
        Message = Received.erase( Message );
    }
}

// LobbyConnection::HasServer
bool LobbyConnection::HasServer( int ServerId )
{
    UbiAddressMap::iterator Server = Servers.find( ServerId );

    return Server != Servers.end() ? true : false;
}

// LobbyConnection::IsConfirmed
bool LobbyConnection::IsConfirmed( int ServerId )
{
    UbiAddressMap::iterator Server = Servers.find( ServerId );

    if ( Server != Servers.end() && ( *Server ).second.unk_84 == SERVER_CONFIRMED ) {
        return true;
    }
    return false;
}

// LobbyConnection::RemoveReceived: deletes the messages of one server.
void LobbyConnection::RemoveReceived( int ServerId )
{
    ServerMessageList::iterator Message = Received.begin();

    while ( Message != Received.end() ) {
        if ( ( *Message )->ServerId == ServerId ) {
            delete ( *Message )->Data;
            delete *Message;
            Message = Received.erase( Message );
        } else {
            ++Message;
        }
    }
}

// LobbyConnection::RemoveReceived: deletes the messages of one room of a server.
void LobbyConnection::RemoveReceived( int ServerId, int RoomId )
{
    ServerMessageList::iterator Message = Received.begin();

    while ( Message != Received.end() ) {
        ServerMessageList::iterator Current = Message++;

        if ( ( *Current )->ServerId == ServerId && ( *Current )->RoomId == RoomId ) {
            delete ( *Current )->Data;
            delete *Current;
            Message = Received.erase( Current );
        }
    }
}
