// versus_ubi_lobby_servers.cpp -- the ubi.com library's connections to the servers of its lobbies

#include "versus_ubi_lobby_servers.h"

extern "C" char* __cdecl strncpy( char* Target, const char* Source, size_t Size );

namespace _STL {
    // Rb_global::increment: the next node in order.
    template <class Dummy>
    Rb_tree_node_base* __cdecl Rb_global<Dummy>::increment( Rb_tree_node_base* Node )
    {
        if ( Node->Right != 0 ) {
            Node = Node->Right;
            while ( Node->Left != 0 ) {
                Node = Node->Left;
            }
        } else {
            Rb_tree_node_base* Parent = Node->Parent;

            while ( Node == Parent->Right ) {
                Node = Parent;
                Parent = Parent->Parent;
            }
            // A one-node tree whose root is the leftmost node has already come to the header.
            if ( Node->Right != Parent ) {
                Node = Parent;
            }
        }
        return Node;
    }
}

// SendToAllServers: sends a lobby message to every connected server. Its unit is recorded
// elsewhere; it is repeated here because the compiler treats the first function that destroys a
// list of data differently from those that follow it.
bool CLobbySrvConnectionList::SendToAllServers( int Type, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( Type );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY_SERVER, Priority, &Message );
}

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
    if ( Found == Addresses.Tree.end() ) {
        return;
    }
    ( *Found ).second.unk_84 = ServerUnknown;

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
            AddMessage( WaitsForGame, RoomId, MessageServer, MESSAGE_LOBBY_SERVER,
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

    UbiAddressMap::iterator Found = Addresses.Tree.find( ServerId );

    if ( Found == Addresses.end() || FindConnection( ServerId ) != 0
        || ( *Found ).second.unk_84 != ServerAsked ) {
        return false;
    }

    unsigned short Port = ( *Found ).second.Port;
    const char* Name = ( *Found ).second.Name;

    if ( !AddConnection( Name, Port, 2, 0x1e, ServerId, 0 ) ) {
        ( *Found ).second.unk_84 = ServerUnknown;
        FailMessages( ServerId, 0x10 );
        return false;
    }

    CConnection* Connection = FindConnection( ServerId );
    clDataList Data;
    clDataList Unused;

    Data.Add( UserName );
    Data.Add( Flag != 0 );
    Data.Add( Password );
    Data.Add( Version );
    Data.Add( LocalPort );
    if ( !Connection->Send( 0xd2, 2, &Data ) ) {
        ( *Found ).second.unk_84 = ServerUnknown;
        FailMessages( ServerId, 0x11 );
        return false;
    }
    return true;
}

// AskAddress: asks the router for a server's address.
bool CLobbySrvConnectionList::AskAddress( int ServerId )
{
    UbiAddressMap::iterator Found = Addresses.Tree.find( ServerId );

    if ( Found == Addresses.end() ) {
        return false;
    }

    clDataList Values;
    clDataList Message;

    Values.Add( ServerId );
    Message.Add( 3 );
    Message.Add( Values );
    if ( !Router->Send( MESSAGE_LOBBY_SERVER, 1, &Message ) ) {
        return false;
    }
    ( *Found ).second.unk_84 = ServerAsked;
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
        Received.push_back( Added );
    }
    if ( Where & WaitsForServer ) {
        Sent.push_back( Added );
    }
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

    UbiAddress Added;

    Added.unk_84 = ServerUnknown;
    strncpy( Added.Name, InAddress, 0x80 );
    Added.Name[0x80] = 0;
    Added.Port = InPort;
    Added.unk_90 = 0;
    Addresses.insert( It, _STL::pair<const int, UbiAddress>( ServerId, Added ) );
    return true;
}
