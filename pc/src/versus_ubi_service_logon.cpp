// versus_ubi_service_logon.cpp -- what a server answers to the log-on to its service
//
// The names are invented, see versus_ubi_service_replies.h.

#include "versus_ubi_service_replies.h"

// CCurMessage::CCurMessage: recorded from versus_ubi_connection.cpp. The bytes of the functions
// below show that the compiler had seen a constructor like it before them.
CCurMessage::CCurMessage( unsigned char InType, const clDataList* InData, int InSource )
{
    Type = InType;
    Data = new clDataList( *InData );
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    Source = InSource;
}

// ServiceClient::ReadResult: recorded from versus_ubi_service_replies.cpp. It and the next function
// stand here as well because the stack and the exception states of the last one depend on what is compiled before them.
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

// ServiceClient::OnMessagec8: recorded from versus_ubi_service_replies.cpp.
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

// ServiceClient::OnMessage4d: reads the answer of a server to the log-on, confirms it and tells
// the client of the service.
bool ServiceClient::OnMessage4d()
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
    TakeMessage( 0x4d );
    if ( Message == 0 ) {
        return false;
    }
    if ( !Message->Data->GetNumber( &Type, 0 ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( Type != ResultOk && Type != ResultFailed ) {
        return false;
    }
    if ( ReadResult( 0x4d, &Result, &Error ) ) {
        Answer.GetList( &Values, 1 );

        unsigned Index = Result == ResultOk ? 0 : 1;

        if ( !Values.GetNumber( &Id, Index ) ) {
            return false;
        }
        Proxy->GetServiceName( Id, Name );
        if ( Result == ResultOk ) {
            Proxy->SetReady( Id );
            Request.Add( 3 );
        } else {
            Request.Add( 4 );
        }
        Request.Add( (int)Id );
        Packet.Add( Request );
        Router->SendSecure( MessageService, 1, &Packet );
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
