// services_client.cpp -- the services client of the ubi.com library: its life and its proxy

#include "services.h"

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
    clProxyHandler* InHandler, const char* Name, const char* Version )
{
    if ( InRouter == 0 ) {
        return false;
    }
    if ( Proxy == 0 ) {
        Router = InRouter;
        Messages = InMessages;
        Handler = InHandler;
        Proxy = new ServiceProxy( InRouter, InHandler, Name, Version );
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

// ServiceClient::~ServiceClient: deletes the proxy, the current message, the library's own
// callbacks and the ladder request; the two maps delete what they own.
ServiceClient::~ServiceClient()
{
    if ( Proxy != 0 ) {
        delete Proxy;
        Proxy = 0;
    }
    if ( Message != 0 ) {
        delete Message;
        Message = 0;
    }
    if ( !bUserPersistentCallbacks ) {
        delete PersistentCallbacks;
        PersistentCallbacks = 0;
    }
    if ( !bUserLadderCallbacks ) {
        delete LadderCallbacks;
        LadderCallbacks = 0;
    }
    delete Request;
    Results.RemoveAll();
    Waiting.RemoveAll();
}

// The names are invented, see ubi/services.h.

// ServiceClient::OnMessage: hands a message to the service it belongs to. One of any other type
// is dropped.
bool ServiceClient::OnMessage( unsigned short MessageType )
{
    switch ( MessageType ) {
    case MessagePersistentRead:
        return HandlePersistentStored();
    case MessagePersistentStored:
        return HandlePersistentRead();
    case MessageLadderAnswer:
        return HandleLadderAnswer();
    case MessageAlgorithmCall:
        return HandleAlgorithmAnswer();
    }
    TakeMessage( MessageType );
    return false;
}

// ServiceClient::OnMessage02: reads whether a server can be reached.
bool ServiceClient::OnMessage02( unsigned char* Result, int* Error )
{
    clDataList Answer;
    clDataList Values;
    clDataList UnusedServers;   // NOTE: original constructs this and never uses it
    clDataList UnusedServer;   // NOTE: original constructs this and never uses it
    unsigned short Id;

    TakeMessage( 0x02 );
    if ( !ReadResult( 0x02, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Answer.GetList( &Values, 1 ) ) {
        return false;
    }
    if ( *Result == MESSAGE_FAILURE ) {
        if ( Values.GetNumber( &Id, 1 ) ) {
            Proxy->FailServer( Id, *Error );
        }
    } else {
        if ( !Values.GetNumber( &Id, 0 ) ) {
            return false;
        }
        return Proxy->OpenServer( Id );
    }
    return false;
}

// ServiceClient::ReadResult: whether the current message answers a request, with its result and
// error.
bool ServiceClient::ReadResult( unsigned short MessageType, unsigned char* Result, int* Error )
{
    int Number = 0;
    clDataList Answer;
    unsigned short Type;
    unsigned short Request;

    if ( Message == 0 ) {
        return false;
    }
    Type = Message->Type;
    if ( Type != MESSAGE_SERVICE ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( Type != MESSAGE_SUCCESS && Type != MESSAGE_FAILURE ) {
        return false;
    }
    if ( !Message->Data->GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Answer.GetNumber( &Request, 0 ) ) {
        return false;
    }
    if ( Request != MessageType ) {
        return false;
    }
    if ( Type == MESSAGE_FAILURE ) {
        clDataList Details;

        if ( !Answer.GetList( &Details, 1 ) ) {
            return false;
        }
        if ( !Details.GetNumber( &Number, 0 ) ) {
            return false;
        }
    }
    *Result = (unsigned char)Type;
    *Error = Number;
    return true;
}

// ServiceClient::OnServiceReady: tells the client of a service that it cannot be reached.
bool ServiceClient::OnServiceReady()
{
    clDataList Values;

    TakeMessage( MESSAGE_SERVICE_READY );

    char Name[0x21];
    unsigned short Kind = 0;
    unsigned short Group = 0;

    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Kind, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Group, 2 ) ) {
        return false;
    }
    if ( strcmp( Name, "ladderquery" ) == 0 ) {
        OnLadderService( MESSAGE_FAILURE, ErrorDisconnected );
        return true;
    }
    if ( strcmp( Name, "persistantdata" ) == 0 ) {
        PersistentCallbacks->OnReady( MESSAGE_FAILURE, ErrorDisconnected );
        return true;
    }
    if ( strcmp( Name, "remotealgorithm" ) == 0 ) {
        OnAlgorithmService( MESSAGE_FAILURE, ErrorDisconnected );
        return true;
    }
    return false;
}

// ServiceClient::OnServiceLost: tells the client of a service that the service is gone.
bool ServiceClient::OnServiceLost()
{
    clDataList Values;
    char Name[0x21];
    unsigned short Type;
    unsigned short Kind;
    unsigned short Group;

    memset( Name, 0, sizeof( Name ) );
    TakeMessage( MESSAGE_SERVICE_LOST );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( Type != MESSAGE_SERVICE_LOST ) {
        return false;
    }
    if ( !Values.GetText( Name, 0 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Kind, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Group, 2 ) ) {
        return false;
    }
    if ( strcmp( Name, "ladderquery" ) == 0 ) {
        OnLadderServiceLost();
        return true;
    }
    if ( strcmp( Name, "persistantdata" ) == 0 ) {
        PersistentCallbacks->OnLost();
        return true;
    }
    if ( strcmp( Name, "remotealgorithm" ) == 0 ) {
        OnAlgorithmServiceLost();
        return true;
    }
    return false;
}

// ServiceClient::GetMessage
CCurMessage* ServiceClient::GetMessage()
{
    if ( Proxy != 0 ) {
        return Proxy->TakeMessage();
    }
    return 0;
}

// ServiceClient::OnRouterLost
void ServiceClient::OnRouterLost()
{
    if ( Proxy != 0 ) {
        Proxy->CloseAll();
    }
}

// ServiceClient::OnLogin
void ServiceClient::OnLogin()
{
    TakeMessage( MESSAGE_LOGIN );
}

// ServiceClient::OnJoinWaitModule
void ServiceClient::OnJoinWaitModule()
{
    TakeMessage( MESSAGE_JOIN_WAIT_MODULE );
}
