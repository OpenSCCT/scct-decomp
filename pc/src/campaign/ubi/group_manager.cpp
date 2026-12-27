// group_manager.cpp -- the servers behind the ubi.com router and the services on them
//
// The class is not in the program's type information. Its name and the names of its members are
// invented, after what they do.
//
// RemoveService and RemoveAllServices, last here, sit between SetServiceReady and Send in the
// program. In front of OpenService they tell this compiler that clData's constructor throws nothing,
// which then leaves out a state store that OpenService has. The answer to a failed connection
// is in service_proxy_fail_server.cpp.
#include "service_proxy.h"

extern "C" char* __cdecl strncpy( char* To, const char* From, unsigned int Count );
extern "C" int __cdecl strcmp( const char* Kind, const char* Group );

// ServiceProxy::ServiceProxy: keeps the connection, the handler and the name and version the player logs in with
ServiceProxy::ServiceProxy( CConnection* InRouter, clProxyHandler* InHandler,
    const char* InName, const char* InVersion )
{
    Router = InRouter;
    Handler = InHandler;
    LastMember = 0;
    strncpy( Name, InName, 15 );
    Name[15] = 0;
    strncpy( Version, InVersion, 32 );
    Version[32] = 0;
}

// ServiceProxy::~ServiceProxy: closes every server and drops the waiting messages
ServiceProxy::~ServiceProxy()
{
    Clear();
}

// ServiceProxy::OnServerResult: a server that refuses fails.
void ServiceProxy::OnServerResult( unsigned short Server, unsigned short Result, int Error )
{
    if ( Result == MESSAGE_FAILURE ) {
        FailServer( Server, Error );
    }
}

// ServiceProxy::SetReady: marks a server as connected
void ServiceProxy::SetReady( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() ) {
        ( *Found ).second.State = 2;
    }
}

// ServiceProxy::IsReady: whether any server is connected
bool ServiceProxy::IsReady()
{
    for ( ServiceServerMap::iterator It = Servers.begin(); It != Servers.end(); ++It ) {
        if ( ( *It ).second.State == 2 ) {
            return true;
        }
    }
    return false;
}

// ServiceProxy::FindServerOf: the server a service is in, or zero
unsigned short ServiceProxy::FindServerOf( const char* Name, unsigned short Kind,
    unsigned short Group )
{
    ServiceServerMap::iterator Server = Servers.begin();

    while ( Server != Servers.end() ) {
        ServiceMemberMap::iterator Member = ( *Server ).second.Members.begin();

        while ( Member != ( *Server ).second.Members.end() ) {
            if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.Kind == Kind
                && ( *Member ).second.Group == Group ) {
                return ( *Server ).first;
            }
            ++Member;
        }
        ++Server;
    }
    return 0;
}

// ServiceProxy::FindActiveServerOf: the same, among connecting and connected servers
unsigned short ServiceProxy::FindActiveServerOf( const char* Name, unsigned short Kind,
    unsigned short Group )
{
    ServiceServerMap::iterator Server = Servers.begin();

    while ( Server != Servers.end() ) {
        if ( ( *Server ).second.State == 2 || ( *Server ).second.State == 1 ) {
            ServiceMemberMap::iterator Member = ( *Server ).second.Members.begin();

            while ( Member != ( *Server ).second.Members.end() ) {
                if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.Kind == Kind
                    && ( *Member ).second.Group == Group ) {
                    return ( *Server ).first;
                }
                ++Member;
            }
        }
        ++Server;
    }
    return 0;
}

// ServiceProxy::FindService: a service's number in its server, or zero
unsigned short ServiceProxy::FindService( unsigned short Server, const char* Name,
    unsigned short Kind, unsigned short Group )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() ) {
        ServiceMemberMap::iterator Member = ( *Found ).second.Members.begin();

        while ( Member != ( *Found ).second.Members.end() ) {
            if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.Kind == Kind
                && ( *Member ).second.Group == Group ) {
                return ( *Member ).first;
            }
            ++Member;
        }
    }
    return 0;
}

// ServiceProxy::GetServiceName: copies the name of the member that is this player
bool ServiceProxy::GetServiceName( unsigned short Server, char* Name )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }

    unsigned short OwnMember = ( *Found ).second.OwnMember;
    ServiceMemberMap::iterator Own = ( *Found ).second.Members.find( OwnMember );

    if ( Own == ( *Found ).second.Members.end() ) {
        return false;
    }
    strncpy( Name, ( *Own ).second.Name, 0x21 );
    return true;
}

// ServiceProxy::AddServer: adds a server, not connected yet, and keeps the numbers in order.
bool ServiceProxy::AddServer( unsigned short Server, const char* Address, unsigned short Port )
{
    if ( Servers.find( Server ) != Servers.end() ) {
        return true;
    }

    ServiceServerMap::iterator Position;

    Position = Servers.begin();
    while ( Position != Servers.end() && ( *Position ).first <= Server ) {
        Position++;
    }

    ServiceServer Added;

    strncpy( Added.Address, Address, 0x80 );
    Added.Address[0x80] = 0;
    Added.Port = Port;
    Added.State = 0;
    Added.Connection = new clProxyConnection( Address, Port, Handler, 0, Server );
    Added.Members.clear();
    Servers.insert( Position, ServiceServerMap::value_type( Server, Added ) );
    return true;
}

// ServiceProxy::RemoveServer: deletes a server's connection and forgets the server
bool ServiceProxy::RemoveServer( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    if ( ( *Found ).second.Connection != 0 ) {
        delete ( *Found ).second.Connection;
        ( *Found ).second.Connection = 0;
    }
    ( *Found ).second.Members.clear();
    Servers.erase( Found );
    return true;
}

// ServiceProxy::RemoveAllServers
bool ServiceProxy::RemoveAllServers()
{
    ServiceServerMap::iterator It = Servers.begin();

    while ( It != Servers.end() ) {
        RemoveServer( ( *It++ ).first );
    }
    Servers.clear();
    return true;
}

// ServiceProxy::AddService: gives a new service the next number; false when it is known
bool ServiceProxy::AddService( unsigned short Server, const char* Name, int, unsigned short Kind,
    unsigned short Group )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    if ( FindService( Server, Name, Kind, Group ) != 0 ) {
        return false;
    }

    unsigned short Member = ++LastMember;
    ServiceMember Added( Name, Kind, Group );

    ( *Found ).second.Members.insert( _STL::pair<const unsigned short, ServiceMember>( Member,
        Added ) );
    return true;
}

// ServiceProxy::IsConnected
bool ServiceProxy::IsConnected( const char* Name, unsigned short Kind, unsigned short Group )
{
    unsigned short Server = FindActiveServerOf( Name, Kind, Group );

    if ( Server == 0 ) {
        return false;
    }

    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }

    unsigned short Member = FindService( Server, Name, Kind, Group );

    if ( Member == 0 ) {
        return false;
    }

    ServiceMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

    if ( Entry == ( *Found ).second.Members.end() ) {
        return false;
    }
    return ( *Entry ).second.bReady;
}

// ServiceProxy::SetServiceReady
bool ServiceProxy::SetServiceReady( unsigned short Server, unsigned short Member )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }

    ServiceMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

    if ( Entry == ( *Found ).second.Members.end() ) {
        return false;
    }
    ( *Entry ).second.bReady = true;
    return true;
}

// ServiceProxy::Send: sends a message to the server a service is in
int ServiceProxy::Send( const char* Name, unsigned short Kind, unsigned short Group,
    unsigned short Type, clDataList* Data )
{
    unsigned short Server = FindActiveServerOf( Name, Kind, Group );

    if ( Server == 0 ) {
        return 0;
    }

    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return 0;
    }
    return ( *Found ).second.Connection->Request( Type, Data );
}

// ServiceProxy::Receive: runs the connection of a service's server and sends what waits
bool ServiceProxy::Receive( const char* Name, unsigned short Kind, unsigned short Group,
    int Milliseconds )
{
    unsigned short Server = FindActiveServerOf( Name, Kind, Group );

    if ( Server == 0 ) {
        return false;
    }

    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    if ( ( *Found ).second.State == 2 && ( *Found ).second.Connection->IsDisconnected() ) {
        Close( Server );
        RemoveServer( Server );
        return false;
    }
    if ( Outgoing.size() != 0 ) {
        SendQueued( Server );
    }
    ( *Found ).second.Connection->Tick( Milliseconds );
    return true;
}

// ServiceProxy::OpenService: asks for the server a service is in, or reports it when connected
bool ServiceProxy::OpenService( const char* Name, unsigned short Kind, unsigned short Group )
{
    unsigned short Server = FindServerOf( Name, Kind, Group );

    if ( Server == 0 ) {
        FailService( Name, Kind, Group );
        return false;
    }

    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    if ( ( *Found ).second.State == 0 ) {
        clDataList Details;
        clDataList Data;

        Details.Add( Server );
        Data.Add( 2 );
        Data.Add( Details );
        if ( !Router->Send( MESSAGE_SERVICE, 1, &Data ) ) {
            return false;
        }
        ( *Found ).second.State = 1;
    }
    ( *Found ).second.OwnMember = FindService( Server, Name, Kind, Group );
    SetServiceReady( Server, ( *Found ).second.OwnMember );
    if ( ( *Found ).second.State == 2 ) {
        clDataList Details;
        clDataList Reply;
        clDataList Data;

        Details.Add( Server );
        Reply.Add( MESSAGE_LOGIN_WAIT_MODULE );
        Reply.Add( Details );
        Data.Add( MESSAGE_SUCCESS );
        Data.Add( Reply );
        Queue( 2, Server, MESSAGE_SERVICE, Data );
    }
    return true;
}

// ServiceProxy::OpenServer: sends the name and version the player logs in with to a server
bool ServiceProxy::OpenServer( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    return ( *Found ).second.Connection->Login( Name, Version );
}

// ServiceProxy::FailService: queues the answer to a join no server fits
bool ServiceProxy::FailService( const char* Name, unsigned short Kind, unsigned short Group )
{
    clDataList Details;
    clDataList Data;

    Details.Add( Name );
    Details.Add( Kind );
    Details.Add( Group );
    Data.Add( MESSAGE_SERVICE_READY );
    Data.Add( Details );
    Queue( 2, 0, MESSAGE_SERVICE, Data );
    return true;
}

// ServiceProxy::ClearOutgoing
void ServiceProxy::ClearOutgoing()
{
    ServiceMessageList::iterator It = Outgoing.begin();

    while ( It != Outgoing.end() ) {
        delete ( *It )->Data;
        delete *It;
        It = Outgoing.erase( It );
    }
}

// ServiceProxy::ClearIncoming
void ServiceProxy::ClearIncoming()
{
    ServiceMessageList::iterator It = Incoming.begin();

    while ( It != Incoming.end() ) {
        delete ( *It )->Data;
        delete *It;
        It = Incoming.erase( It );
    }
}

// ServiceProxy::Queue: queues a copy of a message; bit 1 for received, bit 0 for sending
void ServiceProxy::Queue( int Flags, unsigned short Server, unsigned short Type,
    const clDataList& Data )
{
    ServiceMessage* Message = new ServiceMessage;

    clDataList* Copy = new clDataList( Data );

    Message->Server = Server;
    Message->Data = Copy;
    Message->Type = Type;
    if ( Flags & 2 ) {
        Incoming.push_back( Message );
    }
    if ( Flags & 1 ) {
        Outgoing.push_back( Message );
    }
}

// ServiceProxy::SendQueued: sends the messages that wait for a connected server
bool ServiceProxy::SendQueued( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }
    if ( ( *Found ).second.State != 2 ) {
        return false;
    }

    ServiceMessageList::iterator It = Outgoing.begin();

    while ( It != Outgoing.end() ) {
        ServiceMessageList::iterator Current = It++;

        if ( ( *Current )->Server == Server ) {
            ( *Found ).second.Connection->Request( ( *Current )->Type, ( *Current )->Data );
            delete ( *Current )->Data;
            delete *Current;
            It = Outgoing.erase( Current );
        }
    }
    return true;
}

// ServiceProxy::DropIncoming: drops the received messages of a server
void ServiceProxy::DropIncoming( unsigned short Server )
{
    ServiceMessageList::iterator It = Incoming.begin();

    while ( It != Incoming.end() ) {
        if ( ( *It )->Server == Server ) {
            delete ( *It )->Data;
            delete *It;
            It = Incoming.erase( It );
        } else {
            ++It;
        }
    }
}

// ServiceProxy::TakeMessage: the oldest received message, or null
CCurMessage* ServiceProxy::TakeMessage()
{
    if ( Incoming.size() != 0 ) {
        ServiceMessageList::iterator First = Incoming.begin();
        CCurMessage* Message = new CCurMessage( (unsigned char)( *First )->Type, ( *First )->Data,
            0 );

        delete ( *First )->Data;
        delete *First;
        Incoming.erase( First );
        return Message;
    }
    return 0;
}

// ServiceProxy::CloseService: removes a service and closes the server it leaves empty
void ServiceProxy::CloseService( const char* Name, unsigned short Kind, unsigned short Group )
{
    unsigned short Server = FindActiveServerOf( Name, Kind, Group );

    if ( Server != 0 ) {
        ServiceServerMap::iterator Found = Servers.find( Server );

        if ( Found != Servers.end() ) {
            unsigned short Member = FindService( Server, Name, Kind, Group );

            if ( Member != 0 ) {
                RemoveService( Server, Member, false );
                if ( ( *Found ).second.Members.size() == 0 ) {
                    Close( Server );
                    RemoveServer( Server );
                }
            }
        }
    }
}

// ServiceProxy::Close: closes the connection of a connected server
void ServiceProxy::Close( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() && ( *Found ).second.State == 2 ) {
        RemoveAllServices( Server, true );
        ( *Found ).second.Connection->Disconnect();
        ( *Found ).second.State = 0;
    }
}

// ServiceProxy::CloseAll
void ServiceProxy::CloseAll()
{
    for ( ServiceServerMap::iterator It = Servers.begin(); It != Servers.end(); ++It ) {
        Close( ( *It ).first );
    }
}

// ServiceProxy::RemoveService: forgets a service and, when asked, queues a notice of it
bool ServiceProxy::RemoveService( unsigned short Server, unsigned short Member, bool bNotify )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() ) {
        ServiceMemberMap::iterator Entry = ( *Found ).second.Members.find( Member );

        if ( Entry != ( *Found ).second.Members.end() ) {
            if ( bNotify == true && ( *Entry ).second.bReady ) {
                clDataList Details;
                clDataList Data;

                Details.Add( ( *Entry ).second.Name );
                Details.Add( ( *Entry ).second.Kind );
                Details.Add( ( *Entry ).second.Group );
                Data.Add( MESSAGE_SERVICE_LOST );
                Data.Add( Details );
                Queue( 2, Server, MESSAGE_SERVICE, Data );
            }
            ( *Found ).second.Members.erase( Entry );
            return true;
        }
    }
    return false;
}

// ServiceProxy::RemoveAllServices: the same for every service of a server
bool ServiceProxy::RemoveAllServices( unsigned short Server, bool bNotify )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return false;
    }

    ServiceMemberMap::iterator Entry = ( *Found ).second.Members.begin();

    while ( Entry != ( *Found ).second.Members.end() ) {
        if ( bNotify == true && ( *Entry ).second.bReady ) {
            clDataList Details;
            clDataList Data;

            Details.Add( ( *Entry ).second.Name );
            Details.Add( ( *Entry ).second.Kind );
            Details.Add( ( *Entry ).second.Group );
            Data.Add( MESSAGE_SERVICE_LOST );
            Data.Add( Details );
            Queue( 2, Server, MESSAGE_SERVICE, Data );
        }
        ( *Found ).second.Members.erase( Entry++ );
    }
    return true;
}

// ServiceProxy::RemoveService: forgets a service, found by its name, and queues a notice of it
// when asked.
bool ServiceProxy::RemoveService( unsigned short Server, const char* Name, unsigned short Kind,
    unsigned short Group, bool bNotify )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() ) {
        ServiceMemberMap::iterator Member = ( *Found ).second.Members.begin();

        while ( Member != ( *Found ).second.Members.end() ) {
            if ( strcmp( ( *Member ).second.Name, Name ) == 0 && ( *Member ).second.Kind == Kind
                && ( *Member ).second.Group == Group ) {
                if ( bNotify == true && ( *Member ).second.bReady ) {
                    clDataList Details;
                    clDataList Data;

                    Details.Add( ( *Member ).second.Name );
                    Details.Add( ( *Member ).second.Kind );
                    Details.Add( ( *Member ).second.Group );
                    Data.Add( MESSAGE_SERVICE_LOST );
                    Data.Add( Details );
                    Queue( QueueIncoming, Server, MESSAGE_SERVICE, Data );
                }
                ( *Found ).second.Members.erase( Member );
                return true;
            }
            ++Member;
        }
    }
    return false;
}

// ServiceProxy::HasServer
bool ServiceProxy::HasServer( unsigned short Server )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found != Servers.end() ) {
        return true;
    }
    return false;
}

// ServiceProxy::Request: sends a request to one server; 0 when the server is not connected.
int ServiceProxy::Request( unsigned short Server, unsigned short Type, clDataList* Data )
{
    ServiceServerMap::iterator Found = Servers.find( Server );

    if ( Found == Servers.end() ) {
        return 0;
    }
    if ( ( *Found ).second.State != 2 ) {
        return 0;
    }
    return ( *Found ).second.Connection->Request( Type, Data );
}

// ServiceProxy::RequestFromAll: sends a request to every connected server.
bool ServiceProxy::RequestFromAll( unsigned short Type, clDataList* Data )
{
    for ( ServiceServerMap::iterator It = Servers.begin(); It != Servers.end(); ++It ) {
        if ( ( *It ).second.State == 2 && ( *It ).second.Connection != 0 ) {
            ( *It ).second.Connection->Request( Type, Data );
        }
    }
    return true;
}
