// versus_ubi_services.cpp -- the services client of the ubi.com library: its life and its proxy

#include "versus_ubi_services.h"

// ServiceClient::ServiceClient
ServiceClient::ServiceClient()
{
    LastRequestId = 0;
    Router = 0;
    Proxy = 0;
    Handler = 0;
    Message = 0;
    Request = 0;
    PersistentCallbacks = new clPersistentCB;
    LadderCallbacks = new clLadderQueryCB;
    bUserLadderCallbacks = false;
    bUserPersistentCallbacks = false;
    LastSendTime = 0;
    LadderState = 1;
    AlgorithmState = 0;
    NextAlgorithmId = 1;
    memset( AlgorithmName, 0, sizeof( AlgorithmName ) );
    LastCallTime = 0;
}

// ServiceClient::TakeMessage: makes the next message of a type the current one, or none.
void ServiceClient::TakeMessage( int MessageType )
{
    if ( Message != 0 ) {
        delete Message;
        Message = 0;
    }
    Message = Messages->Take( MessageType );
}

// ServiceClient::Open: makes the proxy unless there is one.
bool ServiceClient::Open( CConnection* InRouter, CMsgQueue* InMessages,
    clProxyHandler* InHandler, const char* Name, const char* Password )
{
    if ( InRouter == 0 ) {
        return false;
    }
    if ( Proxy == 0 ) {
        Router = InRouter;
        Messages = InMessages;
        Handler = InHandler;
        Proxy = new ServiceProxy( InRouter, InHandler, Name, Password );
    }
    return true;
}

// ServiceClient::Close: forgets the proxy and what it was made with.
void ServiceClient::Close()
{
    if ( Proxy != 0 ) {
        delete Proxy;
        Proxy = 0;
    }
    Router = 0;
    Messages = 0;
    Handler = 0;
}
