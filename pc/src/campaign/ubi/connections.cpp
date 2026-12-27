// connections.cpp -- the ubi.com library's messages and connections to its servers

#include <string.h>

#include "connection.h"
#include "connect_elem.h"
#include "link.h"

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

// CConnection::Connect: opens a new connection in place of the old one.
bool CConnection::Connect( const char* InAddress, unsigned short InPort, int Receiver,
    int KeepAliveTime, int InId, int InKind )
{
    if ( Element != 0 ) {
        delete Element;
        Element = 0;
    }
    Element = new clConnectElem( 0x22, KeepAliveTime, 4, Receiver, 0x69, 0, 0 );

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

// CConnection::Close
bool CConnection::Close()
{
    if ( Element ) {
        delete Element;
        Element = 0;
    }
    return true;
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
bool CConnectionList::AddConnection( const char* InAddress, unsigned short InPort, int Receiver,
    int KeepAliveTime, int Id, int Kind )
{
    CConnection* Connection = FindConnection( Id );

    if ( Connection == 0 ) {
        Connection = new CConnection;
        if ( Connection->Connect( InAddress, InPort, Receiver, KeepAliveTime, Id, Kind ) ) {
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

// clConnectElem::SendKeys: sends one step of the key exchange with its bytes.
void clConnectElem::SendKeys( unsigned int Step, const char* Bytes, unsigned int Size )
{
    clDataList Message;
    clDataList Body;
    int Version = 1;

    Message.Add( Version );
    Body.Add( Step );
    Body.Add( Size );
    Body.Add( Bytes, Size );
    Message.Add( Body );
    Send( MESSAGE_KEYS, 8, 2, &Message );
}

enum {
    MaxMessagesPerRead = 100
};

// DecodeMessage: decodes a message from its bytes. Releases both if that fails.
// The helper and its name are inferred: the compiler expanded it in both cases of the switch.
inline bool DecodeMessage( clMessage* Message, unsigned char* Data, int Size )
{
    if ( !Message->Decode( Data, Size ) ) {
        UbiDebugPrint( "Error decoding message\n" );
        delete Message;
        UbiRelease( Data );
        return false;
    }
    return true;
}

// clSRPGSConnect::ReceiveMessages: decodes the messages that arrived whole.
bool clSRPGSConnect::ReceiveMessages()
{
    unsigned char Header[8];
    unsigned int Count = 0;

    do {
        if ( !Link->Read( Header, UBI_GAME_HEADER_SIZE, true ) ) {
            return true;
        }

        int Size = UbiMessageHeader::GetSize( (UbiMessageHeader*)Header );
        unsigned char* Data = (unsigned char*)UbiAllocate( Size );

        if ( !Link->Read( Data, Size, false ) ) {
            UbiRelease( Data );
            return true;
        }
        ++Count;

        clMessage* Message;
        unsigned char Kind = GetMessageKind( Data );

        switch ( Kind ) {
        case clMessage::Service:
            Message = new clGSMessage( Keys );
            if ( !DecodeMessage( Message, Data, Size ) ) {
                return false;
            }
            break;
        case clMessage::Game:
            Message = new clGameMessage( Keys );
            if ( !DecodeMessage( Message, Data, Size ) ) {
                return false;
            }
            break;
        default:
            UbiRelease( Data );
            return false;
        }
        if ( !Incoming.Append( Message ) ) {
            UbiDebugPrint( "Error decoding message\n" );
            UbiRelease( Data );
            return false;
        }
        UbiRelease( Data );
    } while ( Count <= MaxMessagesPerRead );
    return true;
}

// CConnection::GetLocalAddress
bool CConnection::GetLocalAddress( char* Text )
{
    return Element->GetLocalAddress( Text );
}

// CConnectionList::RemoveAllConnections: closes and deletes every connection.
bool CConnectionList::RemoveAllConnections()
{
    iterator It = begin();

    while ( It != end() ) {
        ( *It )->Close();
        It = Erase( It );
    }
    return true;
}

// CConnectionList::GetLocalAddress: the address of this computer. The first connection tells it
// when the text is empty.
void CConnectionList::GetLocalAddress( char* Text )
{
    if ( strcmp( Text, GUbiEmptyText ) == 0 ) {
        iterator First = begin();

        if ( First != end() ) {
            ( *First )->GetLocalAddress( Address );
        }
    }
    UbiCopyText( Text, Address );
}
