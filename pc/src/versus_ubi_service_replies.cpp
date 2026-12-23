// versus_ubi_service_replies.cpp -- what the services behind the ubi.com router answer
//
// The names are invented, see versus_ubi_services.h.

#include "versus_ubi_services.h"

// CCurMessage::CCurMessage: recorded from versus_ubi_connection.cpp. The bytes of the functions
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
    if ( *Result == ResultFailed ) {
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
    if ( Type != MessageService ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( Type != ResultOk && Type != ResultFailed ) {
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
    if ( Type == ResultFailed ) {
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

// ServiceClient::OnMessagec8: tells the client of a service that it cannot be reached.
bool ServiceClient::OnMessagec8()
{
    clDataList Values;

    TakeMessage( 0xc8 );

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
        OnLadderService( ResultFailed, ErrorDisconnected );
        return true;
    }
    if ( strcmp( Name, "persistantdata" ) == 0 ) {
        PersistentCallbacks->OnReady( ResultFailed, ErrorDisconnected );
        return true;
    }
    if ( strcmp( Name, "remotealgorithm" ) == 0 ) {
        OnAlgorithmService( ResultFailed, ErrorDisconnected );
        return true;
    }
    return false;
}

// ServiceClient::OnMessagec9: tells the client of a service that the service is gone.
bool ServiceClient::OnMessagec9()
{
    clDataList Values;
    char Name[0x21];
    unsigned short Type;
    unsigned short Kind;
    unsigned short Group;

    memset( Name, 0, sizeof( Name ) );
    TakeMessage( 0xc9 );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( Type != 0xc9 ) {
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
