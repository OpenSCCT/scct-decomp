// service_logon.cpp -- what a server answers to the log-on to its service
//
// The names are invented, see ubi/services.h.

#include "services.h"

// CCurMessage::CCurMessage: the same as in connection.cpp. The bytes of the functions
// below show that the compiler had seen a constructor like it before them.
CCurMessage::CCurMessage( unsigned char InType, const clDataList* InData, int InServerId )
{
    Type = InType;
    Data = new clDataList( *InData );
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    ServerId = InServerId;
}

// ServiceClient::ReadResult: the same as in service_client.cpp. It and the next function
// stand here as well because the stack and the exception states of the last one depend on what is
// compiled before them.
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

// ServiceClient::OnServiceReady: the same as in service_client.cpp.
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

// ServiceClient::OnLoginWaitModule: reads the answer of a server to the log-on, confirms it and tells
// the client of the service.
bool ServiceClient::OnLoginWaitModule()
{
    clDataList Answer;
    clDataList Request;
    clDataList Packet;
    clDataList Values;
    char Name[0x21];
    unsigned short Id = 0;
    unsigned short Type;
    unsigned char Result;
    int Error = 0;

    memset( Name, 0, sizeof( Name ) );
    TakeMessage( MESSAGE_LOGIN_WAIT_MODULE );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( Type != MESSAGE_SUCCESS && Type != MESSAGE_FAILURE ) {
        return false;
    }
    if ( ReadResult( MESSAGE_LOGIN_WAIT_MODULE, &Result, &Error ) ) {
        Answer.GetList( &Values, 1 );

        unsigned Index = Result == MESSAGE_SUCCESS ? 0 : 1;

        if ( !Values.GetNumber( &Id, Index ) ) {
            return false;
        }
        Proxy->GetServiceName( Id, Name );
        if ( Result == MESSAGE_SUCCESS ) {
            Proxy->SetReady( Id );
            Request.Add( 3 );
        } else {
            Request.Add( 4 );
        }
        Request.Add( (int)Id );
        Packet.Add( Request );
        Router->Send( MESSAGE_SERVICE, 1, &Packet );
        if ( strcmp( Name, "ladderquery" ) == 0 ) {
            OnLadderService( Result, Error );
            return true;
        }
        if ( strcmp( Name, "persistantdata" ) == 0 ) {
            PersistentCallbacks->OnReady( Result, Error );
            return true;
        }
        if ( strcmp( Name, "remotealgorithm" ) == 0 ) {
            OnAlgorithmService( Result, Error );
            return true;
        }
    }
    return false;
}
