// lobby_connection.cpp -- the ubi.com library's connections to its lobby servers

#include "connection.h"
#include "lobby_servers.h"
#include "message_data.h"

// ExtAlloc::vector<char>::vector: a vector with no storage yet.
template class ExtAlloc::vector<char>;

// CLobbySrvConnectionList::AddRoom: notes that a server has a room; an unknown server is added.
bool CLobbySrvConnectionList::AddRoom( int RoomId, int ServerId )
{
    if ( !HasServer( ServerId ) ) {
        AddServer( ServerId, GUbiEmptyText, 0 );
    }

    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server == Addresses.end() ) {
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

// CLobbySrvConnectionList::RemoveRoom: takes a room from a server.
bool CLobbySrvConnectionList::RemoveRoom( int RoomId, int ServerId )
{
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server != Addresses.end() ) {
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

// CLobbySrvConnectionList::CloseWhenEmpty: a known server is to be closed once its rooms are gone.
bool CLobbySrvConnectionList::CloseWhenEmpty( int ServerId )
{
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server == Addresses.end() ) {
        return false;
    }
    SendWaiting( ServerId );
    bClosing = true;
    ( *Server ).second.State = ServerClosing;
    return true;
}

// CLobbySrvConnectionList::Disconnect: closes the connection to a known server.
bool CLobbySrvConnectionList::Disconnect( int ServerId )
{
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server == Addresses.end() ) {
        return false;
    }
    ( *Server ).second.State = ServerUnknown;
    ( *Server ).second.EmptySince = 0;
    return RemoveConnection( ServerId );
}

// CLobbySrvConnectionList::ClearSent: deletes every message of the first list.
void CLobbySrvConnectionList::ClearSent()
{
    PendingMessages::iterator Message = Sent.begin();

    while ( Message != Sent.end() ) {
        delete ( *Message )->Data;
        delete *Message;
        Message = Sent.erase( Message );
    }
}

// CLobbySrvConnectionList::ClearReceived: deletes every message of the second list.
void CLobbySrvConnectionList::ClearReceived()
{
    PendingMessages::iterator Message = Received.begin();

    while ( Message != Received.end() ) {
        delete ( *Message )->Data;
        delete *Message;
        Message = Received.erase( Message );
    }
}

// CLobbySrvConnectionList::HasServer
bool CLobbySrvConnectionList::HasServer( int ServerId )
{
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    return Server != Addresses.end() ? true : false;
}

// CLobbySrvConnectionList::IsClosing
bool CLobbySrvConnectionList::IsClosing( int ServerId )
{
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server != Addresses.end() && ( *Server ).second.State == ServerClosing ) {
        return true;
    }
    return false;
}

// CLobbySrvConnectionList::RemoveReceived: deletes the messages of one server.
void CLobbySrvConnectionList::RemoveReceived( int ServerId )
{
    PendingMessages::iterator Message = Received.begin();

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

// CLobbySrvConnectionList::RemoveReceived: deletes the messages of one room of a server.
void CLobbySrvConnectionList::RemoveReceived( int ServerId, int RoomId )
{
    PendingMessages::iterator Message = Received.begin();

    while ( Message != Received.end() ) {
        PendingMessages::iterator Current = Message++;

        if ( ( *Current )->ServerId == ServerId && ( *Current )->RoomId == RoomId ) {
            delete ( *Current )->Data;
            delete *Current;
            Message = Received.erase( Current );
        }
    }
}

// FAKEMATCH: the original is CLobbySrvConnectionList::AddMessage, which stands before
// SendToAllServers in the program. The first function of a file that destroys a clDataList numbers
// its exception states differently.
bool HasData( clDataList Data )
{
    clDataList Message;

    Message.Add( Data );
    return Message.Count() != 0;
}

// CLobbySrvConnectionList::SendTo: the same for the one server with a number, when it is known.
bool CLobbySrvConnectionList::SendTo( int ServerId, int Type, int Priority, clDataList Data )
{
    clDataList Message;
    UbiAddressMap::iterator Server = Addresses.find( ServerId );

    if ( Server == Addresses.end() ) {
        return false;
    }
    Message.Add( Type );
    Message.Add( Data );
    return CConnectionList::Send( ServerId, MESSAGE_LOBBY, Priority, &Message );
}

// CLobbySrvConnectionList::SendToAllServers: wraps a message in one of the lobby servers' type and sends it
// to every one of them.
bool CLobbySrvConnectionList::SendToAllServers( int Type, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( Type );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY, Priority, &Message );
}

// CLobbySrvConnectionList::DisconnectAll
void CLobbySrvConnectionList::DisconnectAll()
{
    for ( UbiAddressMap::iterator It = Addresses.begin(); It != Addresses.end(); ++It ) {
        Disconnect( ( *It ).first );
    }
}

// CLobbySrvConnectionList::Clear: closes the connections and forgets the servers and the messages
// to them.
void CLobbySrvConnectionList::Clear()
{
    DisconnectAll();
    Addresses.clear();
    EmptyTime = 0;
    ClearSent();
}
