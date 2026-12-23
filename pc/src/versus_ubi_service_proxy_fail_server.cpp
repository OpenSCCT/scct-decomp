// versus_ubi_service_proxy_fail_server.cpp -- the ubi.com library's answer to a server it cannot
// reach
//
// The names are invented, see versus_ubi_service_proxy.h.

#include "versus_ubi_service_proxy.h"

extern "C" char* __cdecl strncpy( char* To, const char* From, unsigned int Count );

// ServiceProxy::ServiceProxy: recorded, like the destructor, from versus_ubi_group_manager.cpp and
// repeated here. The exception states and the stack of FailServer show that the compiler had seen
// functions like them before, but none that makes a clDataList.
ServiceProxy::ServiceProxy( CConnection* InRouter, clProxyHandler* InHandler, const char* InName,
    const char* InPassword )
{
    Router = InRouter;
    Handler = InHandler;
    LastMember = 0;
    strncpy( Name, InName, 15 );
    Name[15] = 0;
    strncpy( Password, InPassword, 32 );
    Password[32] = 0;
}

// ServiceProxy::~ServiceProxy
ServiceProxy::~ServiceProxy()
{
    Clear();
}

// ServiceProxy::FailServer: marks a server as not connected and answers every message that waits
// for it with the error
bool ServiceProxy::FailServer( unsigned short Id, int Error )
{
    clDataList Reply;
    clDataList Data;
    clDataList Details;
    int Request;
    ServiceServerMap::iterator Found;
    ServiceMessageList::iterator It;

    Found = Servers.find( Id );
    if ( Found == Servers.end() ) {
        return false;
    }
    ( *Found ).second.State = 0;

    It = Outgoing.begin();
    while ( It != Outgoing.end() ) {
        unsigned short Server = ( *It )->Server;

        if ( Server == Id ) {
            DropIncoming( Id );
            Details.Add( Error );
            ( *It )->Data->GetNumber( &Request, 0 );
            Reply.Add( Request );
            Reply.Add( Details );
            Data.Add( ResultFailed );
            Data.Add( Reply );
            Queue( QueueIncoming, Server, MessageService, Data );
            if ( ( *It )->Data != 0 ) {
                delete ( *It )->Data;
            }
            UbiRelease( *It );
            It = Outgoing.erase( It );
        } else {
            ++It;
        }
    }
    return true;
}
