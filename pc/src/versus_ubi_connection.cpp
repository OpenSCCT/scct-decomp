// versus_ubi_connection.cpp -- the ubi.com library's messages and connections to its servers

#include <string.h>

#include "versus_ubi_connection.h"

// CCurMessage::CCurMessage: keeps a copy of the data.
CCurMessage::CCurMessage( unsigned char InType, const clDataList* InData, int InServerId )
{
    Type = InType;
    Data = new clDataList( *InData );
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    ServerId = InServerId;
}

// CCurMessage::~CCurMessage
CCurMessage::~CCurMessage()
{
    delete Data;
}

// CConnection::CConnection
CConnection::CConnection()
{
    Element = 0;
    UbiCopyText( Address, GUbiEmptyText );
    Port = 0;
    Id = 0;
    Kind = 0;
}

// CConnection::~CConnection
CConnection::~CConnection()
{
    if ( Element != 0 ) {
        delete Element;
        Element = 0;
    }
}

// CConnection::Connect: opens a new connection in place of the old one.
bool CConnection::Connect( const char* InAddress, unsigned short InPort, int unk_a2, int unk_a3,
    int InId, int InKind )
{
    if ( Element != 0 ) {
        delete Element;
        Element = 0;
    }
    Element = new clConnectElem( 0x22, unk_a3, 4, unk_a2, 0x69, 0, 0 );

    bool bConnected;

    if ( Element == 0 ) {
        bConnected = false;
    } else {
        bConnected = Element->Connect( InAddress, InPort, 0 );
        if ( bConnected ) {
            UbiCopyText( Address, InAddress );
            Port = InPort;
            Id = InId;
            Kind = InKind;
        }
    }
    return bConnected;
}

// CConnection::Update
bool CConnection::Update()
{
    if ( Element != 0 ) {
        bool bConnected = Element->Update() == true;

        return bConnected;
    }
    return false;
}

// CConnection::Send
bool CConnection::Send( unsigned char Type, unsigned char Priority,
    const clDataList* Data )
{
    if ( Element == 0 || Data == 0 ) {
        return false;
    }
    return Element->Send( Type, 4, Priority, Data );
}

// CConnection::SendSecure
bool CConnection::SendSecure( unsigned char Type, unsigned char Priority,
    const clDataList* Data )
{
    if ( Element == 0 || Data == 0 || !Element->IsSecure() ) {
        return false;
    }
    return Element->SendSecure( Type, 4, Priority, Data );
}

// CConnection::GetMessage: the next message received, with the number of this server.
CCurMessage* CConnection::GetMessage()
{
    if ( Element != 0 ) {
        clGSMessage* Received = (clGSMessage*)Element->TakeServiceMessage();

        if ( Received != 0 ) {
            CCurMessage* Message = new CCurMessage( Received->Type, Received->Data, GetId() );

            delete Received;
            return Message;
        }
    }
    return 0;
}

// CConnectionList::~CConnectionList
CConnectionList::~CConnectionList()
{
    UbiCopyText( Address, GUbiEmptyText );
    RemoveAll();
}

// CConnectionList::CConnectionList
CConnectionList::CConnectionList()
{
}

// CConnectionList::AddConnection: connects to a server that is not in the list yet.
bool CConnectionList::AddConnection( const char* InAddress, unsigned short InPort, int unk_a2,
    int unk_a3, int Id, int Kind )
{
    CConnection* Connection = FindConnection( Id );

    if ( Connection == 0 ) {
        Connection = new CConnection;
        if ( Connection->Connect( InAddress, InPort, unk_a2, unk_a3, Id, Kind ) ) {
            iterator It = begin();

            while ( It != end() && Id >= ( *It )->Id ) {
                ++It;
            }
            insert( It, Connection );
            return true;
        }
        delete Connection;
    }
    return false;
}

// CConnectionList::RemoveConnection
bool CConnectionList::RemoveConnection( int Id )
{
    iterator It;

    for ( It = begin(); It != end(); ++It ) {
        if ( ( *It )->Id == Id ) {
            break;
        }
        if ( ( *It )->Id > Id ) {
            return false;
        }
    }
    if ( It == end() ) {
        return false;
    }
    Erase( It );
    return true;
}

// CConnectionList::Update: the number of the first server whose connection is lost, 0 when none is.
int CConnectionList::Update()
{
    for ( iterator It = begin(); It != end(); ++It ) {
        if ( !( *It )->Update() ) {
            return ( *It )->Id;
        }
    }
    return 0;
}

// CConnectionList::Send: sends data to one server.
bool CConnectionList::Send( int Id, unsigned char Type, unsigned char Priority,
    const clDataList* Data )
{
    CConnection* Connection = FindConnection( Id );

    if ( Connection != 0 ) {
        return Connection->Send( Type, Priority, Data );
    }
    return false;
}

// CConnectionList::SendToAll: sends data to every server until one refuses it.
bool CConnectionList::SendToAll( unsigned char Type, unsigned char Priority,
    const clDataList* Data )
{
    for ( iterator It = begin(); It != end(); ++It ) {
        if ( !( *It )->Send( Type, Priority, Data ) ) {
            return false;
        }
    }
    return true;
}

// CConnectionList::GetMessage: collects a message from every server and gives the oldest.
CCurMessage* CConnectionList::GetMessage()
{
    CCurMessage* Message;

    for ( iterator It = begin(); It != end(); ++It ) {
        Message = ( *It )->GetMessage();
        if ( Message != 0 ) {
            Messages.push_back( Message );
        }
    }
    if ( Messages.size() > 0 ) {
        Message = new CCurMessage( **Messages.begin() );
        Messages.RemoveFirst();
        return Message;
    }
    return 0;
}

// CConnectionList::FindConnection: the connection to a server, null when there is none.
CConnection* CConnectionList::FindConnection( int Id )
{
    for ( iterator It = begin(); It != end(); ++It ) {
        if ( ( *It )->Id == Id ) {
            return *It;
        }
        if ( ( *It )->Id > Id ) {
            return 0;
        }
    }
    return 0;
}
